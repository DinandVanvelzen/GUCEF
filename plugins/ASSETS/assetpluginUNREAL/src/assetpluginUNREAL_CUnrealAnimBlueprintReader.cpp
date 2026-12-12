/*
 *  assetpluginUNREAL: Reads an AnimBlueprint export of an editor package
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealAnimBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#include "assetpluginUNREAL_CUnrealEdGraphPins.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H
#include "assetpluginUNREAL_CUnrealEdGraphPinsLegacy.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 MAX_MACHINE_DEPTH = 16;

typedef CUnrealAnimBlueprint::SPoseNode TNode;

/** The state of one read: the package, the result and the graphs that were visited */
class CAnimBlueprintContext
{
    public:

    CAnimBlueprintContext( CUnrealPackage& package, CUnrealAnimBlueprint& out, CORE::CString::StringVector& notes )
        : m_package( package )
        , m_out( out )
        , m_notes( notes )
        , m_cache()
        , m_visitedGraphs()
    {GUCEF_TRACE;
    }

    /** The export index a reference property points to, -1 for a null reference or an import */
    static Int32 ExportOfReference( const CORE::CDataNode* node )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == node )
            return -1;
        return ExportOfPackageIndex( node->GetValue().AsInt32( 0 ) );
    }

    static Int32 ExportOfPackageIndex( Int32 index )
    {GUCEF_TRACE;

        const CUnrealPackageIndex packageIndex( index );
        return packageIndex.IsExport() ? (Int32) packageIndex.ToExportIndex() : -1;
    }

    /** The name of an enum value without its enum prefix */
    static CORE::CString EnumValue( const CORE::CString& text )
    {GUCEF_TRACE;

        const Int32 colons = text.HasSubstr( "::", true );
        return colons >= 0 ? text.SubstrToIndex( (UInt32) colons + 2, false ) : text;
    }

    /** The path of the object a package index refers to, empty for none */
    CORE::CString ObjectPath( Int32 index ) const
    {GUCEF_TRACE;

        const CUnrealPackageIndex packageIndex( index );
        if ( packageIndex.IsImport() && packageIndex.ToImportIndex() < m_package.GetImports().size() )
            return m_package.GetImportPath( packageIndex.ToImportIndex() );
        if ( packageIndex.IsExport() && packageIndex.ToExportIndex() < m_package.GetExports().size() )
            return m_package.GetExportPath( packageIndex.ToExportIndex() );
        return CORE::CString::Empty;
    }

    const CORE::CDataNode* Properties( Int32 exportIndex )
    {GUCEF_TRACE;

        return m_cache.Get( m_package, exportIndex );
    }

    CORE::CString ObjectName( Int32 exportIndex ) const
    {GUCEF_TRACE;

        if ( exportIndex < 0 || (UInt32) exportIndex >= m_package.GetExports().size() )
            return CORE::CString::Empty;
        return m_package.GetExports()[ exportIndex ].objectName;
    }

    CORE::CString ClassName( Int32 exportIndex ) const
    {GUCEF_TRACE;

        if ( exportIndex < 0 || (UInt32) exportIndex >= m_package.GetExports().size() )
            return CORE::CString::Empty;
        return m_package.GetClassName( m_package.GetExports()[ exportIndex ] );
    }

    void Note( const CORE::CString& text )
    {GUCEF_TRACE;

        m_notes.push_back( text );
    }

    /** The export indices a tagged array or set of references holds */
    void ReferencesOf( const CORE::CDataNode* list, GUCEF::vector< Int32 >& indices ) const
    {GUCEF_TRACE;

        if ( GUCEF_NULL == list )
            return;
        for ( const CORE::CDataNode* child = list->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        {
            const Int32 index = ExportOfReference( child );
            if ( index >= 0 )
                indices.push_back( index );
        }
    }

    /** Reads the properties and the pins of a node export into 'node' */
    bool ReadNode( Int32 exportIndex, TNode& node )
    {GUCEF_TRACE;

        node = TNode();
        node.exportIndex = exportIndex;
        node.className = ClassName( exportIndex );
        CUnrealEdGraphPins pinReader;
        if ( !pinReader.Read( m_package, (UInt32) exportIndex, node.pins, &node.node ) )
        {
            // the properties are kept when they were read; the pins are the part that failed
            Note( "The pins of the node " + ObjectName( exportIndex ) + " cannot be read: " + pinReader.GetError() );
            return node.node.GetNrOfDirectChildNodes() > 0;
        }
        if ( CUnrealEdGraphPinsLegacy::HasLegacyPins( node.node ) )
        {
            CUnrealEdGraphPinsLegacy legacy;
            if ( !legacy.Read( m_package, (UInt32) exportIndex, node.pins ) )
                Note( "The pins of the node " + ObjectName( exportIndex ) + " cannot be read: " + legacy.GetError() );
        }
        return true;
    }

    /** The pin of a node by name, NULL when there is none */
    static const CUnrealEdGraphPin* FindPin( const TNode& node, const char* name )
    {GUCEF_TRACE;

        for ( size_t p=0; p<node.pins.size(); ++p )
            if ( node.pins[ p ].name == name )
                return &node.pins[ p ];
        return GUCEF_NULL;
    }

    /** The node a pin is linked to first, as an export index; -1 when the pin is not linked */
    static Int32 FirstLinkedNode( const TNode& node, const char* pinName )
    {GUCEF_TRACE;

        const CUnrealEdGraphPin* pin = FindPin( node, pinName );
        if ( GUCEF_NULL == pin || pin->linkedTo.empty() )
            return -1;
        return ExportOfPackageIndex( pin->linkedTo[ 0 ].owningNode );
    }

    /**
     *  Reads the nodes of a graph into the node map; the state machines the nodes hold are read as machines. The nodes
     *  of a state machine graph are handled by ReadMachine().
     */
    void ReadGraphNodes( Int32 graphIndex, UInt32 depth )
    {GUCEF_TRACE;

        if ( graphIndex < 0 || m_visitedGraphs.find( graphIndex ) != m_visitedGraphs.end() )
            return;
        m_visitedGraphs[ graphIndex ] = true;
        const CORE::CDataNode* graph = Properties( graphIndex );
        if ( GUCEF_NULL == graph )
        {
            Note( "The graph " + ObjectName( graphIndex ) + " cannot be read: " + m_cache.GetError() );
            return;
        }
        GUCEF::vector< Int32 > nodes;
        ReferencesOf( graph->FindChild( "Nodes" ), nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            if ( m_out.nodes.find( nodes[ n ] ) != m_out.nodes.end() )
                continue;
            TNode node;
            if ( !ReadNode( nodes[ n ], node ) )
                continue;
            if ( "AnimGraphNode_Root" == node.className && m_out.rootNode < 0 )
                m_out.rootNode = nodes[ n ];
            m_out.nodes[ nodes[ n ] ] = node;
            if ( "AnimGraphNode_StateMachine" == node.className )
            {
                const CORE::CDataNode* machineGraph = node.node.FindChild( "EditorStateMachineGraph" );
                if ( GUCEF_NULL != machineGraph )
                    ReadMachine( ExportOfReference( machineGraph ), depth + 1 );
            }
        }
    }

    void ReadMachine( Int32 graphIndex, UInt32 depth )
    {GUCEF_TRACE;

        if ( graphIndex < 0 || m_visitedGraphs.find( graphIndex ) != m_visitedGraphs.end() )
            return;
        if ( depth > MAX_MACHINE_DEPTH )
        {
            Note( "The state machines nest deeper than " + CORE::UInt32ToString( MAX_MACHINE_DEPTH ) + " levels: " + ObjectName( graphIndex ) + " is not read" );
            return;
        }
        m_visitedGraphs[ graphIndex ] = true;
        const CORE::CDataNode* graph = Properties( graphIndex );
        if ( GUCEF_NULL == graph )
        {
            Note( "The state machine graph " + ObjectName( graphIndex ) + " cannot be read: " + m_cache.GetError() );
            return;
        }

        CUnrealAnimBlueprint::SStateMachine machine;
        machine.name = ObjectName( graphIndex );
        machine.exportIndex = graphIndex;

        GUCEF::vector< Int32 > nodeIndices;
        ReferencesOf( graph->FindChild( "Nodes" ), nodeIndices );
        GUCEF::vector< TNode > stateNodes;
        GUCEF::vector< TNode > transitionNodes;
        Int32 entryNode = -1;
        for ( size_t n=0; n<nodeIndices.size(); ++n )
        {
            TNode node;
            if ( !ReadNode( nodeIndices[ n ], node ) )
                continue;
            if ( "AnimStateEntryNode" == node.className )
                entryNode = FirstLinkedNode( node, "Entry" );
            else
            if ( "AnimStateNode" == node.className || "AnimStateConduitNode" == node.className || "AnimStateAliasNode" == node.className )
                stateNodes.push_back( node );
            else
            if ( "AnimStateTransitionNode" == node.className )
                transitionNodes.push_back( node );
        }

        GUCEF::map< Int32, Int32 > stateOfNode;
        for ( size_t s=0; s<stateNodes.size(); ++s )
        {
            const TNode& node = stateNodes[ s ];
            CUnrealAnimBlueprint::SState state;
            state.exportIndex = node.exportIndex;
            state.conduit = "AnimStateConduitNode" == node.className;
            state.alias = "AnimStateAliasNode" == node.className;
            const CUnrealObjectProperties values( node.node );
            state.globalAlias = values.GetBool( "bGlobalAlias", false );
            state.alwaysResetOnEntry = values.GetBool( "bAlwaysResetOnEntry", false );
            const Int32 bound = ExportOfReference( node.node.FindChild( "BoundGraph" ) );
            state.name = state.alias ? values.GetString( "StateAliasName" ) : ObjectName( bound );
            if ( state.name.IsNULLOrEmpty() )
                state.name = node.className + "_" + CORE::UInt32ToString( (UInt32) s );
            if ( bound >= 0 )
            {
                const CORE::CDataNode* boundProperties = Properties( bound );
                state.resultNode = ExportOfReference( GUCEF_NULL == boundProperties ? GUCEF_NULL : boundProperties->FindChild( "MyResultNode" ) );
                ReadGraphNodes( bound, depth );
            }
            stateOfNode[ node.exportIndex ] = (Int32) machine.states.size();
            machine.states.push_back( state );
        }
        for ( size_t s=0; s<stateNodes.size(); ++s )
        {
            if ( !machine.states[ s ].alias )
                continue;
            GUCEF::vector< Int32 > aliased;
            ReferencesOf( stateNodes[ s ].node.FindChild( "AliasedStateNodes" ), aliased );
            for ( size_t a=0; a<aliased.size(); ++a )
            {
                GUCEF::map< Int32, Int32 >::const_iterator it = stateOfNode.find( aliased[ a ] );
                if ( it != stateOfNode.end() )
                    machine.states[ s ].aliasedStates.push_back( it->second );
            }
        }
        {
            GUCEF::map< Int32, Int32 >::const_iterator it = stateOfNode.find( entryNode );
            machine.entryState = it == stateOfNode.end() ? -1 : it->second;
            if ( machine.entryState < 0 )
                Note( "The state machine " + machine.name + " has no entry state" );
        }

        UInt32 unconnected = 0;
        for ( size_t t=0; t<transitionNodes.size(); ++t )
        {
            const TNode& node = transitionNodes[ t ];
            GUCEF::map< Int32, Int32 >::const_iterator from = stateOfNode.find( FirstLinkedNode( node, "In" ) );
            GUCEF::map< Int32, Int32 >::const_iterator to = stateOfNode.find( FirstLinkedNode( node, "Out" ) );
            if ( from == stateOfNode.end() || to == stateOfNode.end() )
            {
                ++unconnected;
                continue;
            }
            CUnrealAnimBlueprint::STransition transition;
            transition.exportIndex = node.exportIndex;
            transition.fromState = from->second;
            transition.toState = to->second;
            const CUnrealObjectProperties values( node.node );
            transition.crossfade = values.GetDouble( "CrossfadeDuration", 0.2 );
            transition.blendMode = EnumValue( values.GetString( "BlendMode", m_package.GetVersions().GetUe5Version() > 0 ? "HermiteCubic" : "TBM_Cubic" ) );
            transition.logicType = EnumValue( values.GetString( "LogicType", "TLT_StandardBlend" ) );
            transition.priority = values.GetInt32( "PriorityOrder", 1 );
            transition.automaticRule = values.GetBool( "bAutomaticRuleBasedOnSequencePlayerInState", false );
            transition.bidirectional = values.GetBool( "bBidirectional", false );
            transition.automaticRuleTime = values.GetDouble( "AutomaticRuleTriggerTime", -1.0 );
            const Int32 bound = ExportOfReference( node.node.FindChild( "BoundGraph" ) );
            if ( bound >= 0 )
            {
                const CORE::CDataNode* boundProperties = Properties( bound );
                transition.ruleResultNode = ExportOfReference( GUCEF_NULL == boundProperties ? GUCEF_NULL : boundProperties->FindChild( "MyResultNode" ) );
                ReadGraphNodes( bound, depth );
            }
            machine.transitions.push_back( transition );
        }
        if ( unconnected > 0 )
            Note( CORE::UInt32ToString( unconnected ) + " transitions of the state machine " + machine.name + " are not connected to two states and are skipped" );
        m_out.machines.push_back( machine );
    }

    void ReadVariables( const CORE::CDataNode& root, const CORE::CDataNode* defaults )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( root );
        const UInt32 count = values.GetCount( "NewVariables" );
        for ( UInt32 v=0; v<count; ++v )
        {
            const CORE::CString base = "NewVariables/" + CORE::UInt32ToString( v );
            CUnrealAnimBlueprint::SVariable variable;
            variable.name = values.GetString( base + "/VarName" );
            if ( variable.name.IsNULLOrEmpty() )
                continue;
            variable.category = values.GetString( base + "/VarType/PinCategory" );
            variable.subCategory = values.GetString( base + "/VarType/PinSubCategory" );
            variable.subCategoryObject = ObjectPath( values.GetInt32( base + "/VarType/PinSubCategoryObject", 0 ) );
            variable.defaultText = values.GetString( base + "/DefaultValue" );
            if ( GUCEF_NULL != defaults )
            {
                const CORE::CDataNode* value = defaults->FindChild( variable.name );
                if ( GUCEF_NULL != value )
                {
                    variable.hasCdoValue = true;
                    variable.cdoValue = *value;
                }
            }
            m_out.variables.push_back( variable );
        }
    }

    /** Adds the variables that the K2Node_VariableSet nodes of a graph write */
    void ReadVariableWrites( Int32 graphIndex )
    {GUCEF_TRACE;

        const CORE::CDataNode* graph = Properties( graphIndex );
        if ( GUCEF_NULL == graph )
            return;
        GUCEF::vector< Int32 > nodes;
        ReferencesOf( graph->FindChild( "Nodes" ), nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            if ( "K2Node_VariableSet" != ClassName( nodes[ n ] ) )
                continue;
            const CORE::CDataNode* properties = Properties( nodes[ n ] );
            if ( GUCEF_NULL == properties )
                continue;
            const CUnrealObjectProperties values( *properties );
            const CORE::CString name = values.GetString( "VariableReference/MemberName" );
            if ( name.IsNULLOrEmpty() )
                continue;
            bool known = false;
            for ( size_t w=0; w<m_out.variablesWrittenByLogic.size() && !known; ++w )
                known = m_out.variablesWrittenByLogic[ w ] == name;
            if ( !known )
                m_out.variablesWrittenByLogic.push_back( name );
        }
    }

    /** The compiled state machines of the generated class are compared with the machines of the editor graph */
    void CrossCheckBaked( Int32 classIndex )
    {GUCEF_TRACE;

        const CORE::CDataNode* root = Properties( classIndex );
        if ( GUCEF_NULL == root )
            return;
        const CORE::CDataNode* baked = root->FindChild( "BakedStateMachines" );
        if ( GUCEF_NULL == baked )
            return;
        m_out.baked = *baked;
        const CUnrealObjectProperties values( *root );
        const UInt32 bakedMachines = values.GetCount( "BakedStateMachines" );
        if ( bakedMachines != m_out.machines.size() )
        {
            Note( "The editor graph holds " + CORE::UInt32ToString( (UInt32) m_out.machines.size() ) + " state machines, the compiled class " +
                  CORE::UInt32ToString( bakedMachines ) );
            return;
        }
        UInt32 bakedStates = 0, editorStates = 0;
        for ( UInt32 m=0; m<bakedMachines; ++m )
            bakedStates += values.GetCount( "BakedStateMachines/" + CORE::UInt32ToString( m ) + "/States" );
        for ( size_t m=0; m<m_out.machines.size(); ++m )
            for ( size_t s=0; s<m_out.machines[ m ].states.size(); ++s )
                if ( !m_out.machines[ m ].states[ s ].alias )
                    ++editorStates;
        if ( bakedStates != editorStates )
            Note( "The editor graph holds " + CORE::UInt32ToString( editorStates ) + " states, the compiled class " + CORE::UInt32ToString( bakedStates ) );
    }

    CUnrealPackage& m_package;
    CUnrealAnimBlueprint& m_out;
    CORE::CString::StringVector& m_notes;
    CUnrealExportPropertyCache m_cache;
    GUCEF::map< Int32, bool > m_visitedGraphs;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealAnimBlueprintReader::CUnrealAnimBlueprintReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealAnimBlueprintReader::Read( CUnrealPackage& package, UInt32 animBlueprintExport, CUnrealAnimBlueprint& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error = CORE::CString::Empty;
    out = CUnrealAnimBlueprint();

    if ( animBlueprintExport >= package.GetExports().size() )
    {
        m_error = "The export " + CORE::UInt32ToString( animBlueprintExport ) + " does not exist";
        return false;
    }

    CAnimBlueprintContext context( package, out, m_notes );
    const CORE::CDataNode* root = context.Properties( (Int32) animBlueprintExport );
    if ( GUCEF_NULL == root )
    {
        m_error = "The properties of the AnimBlueprint cannot be read";
        return false;
    }
    out.name = package.GetExports()[ animBlueprintExport ].objectName;
    const CUnrealObjectProperties values( *root );
    out.skeletonPath = values.GetString( "TargetSkeleton" );

    // the class default object holds the values of the variables that differ from the default of their type
    const Int32 defaultsIndex = package.FindExport( "Default__" + out.name + "_C" );
    context.ReadVariables( *root, defaultsIndex >= 0 ? context.Properties( defaultsIndex ) : GUCEF_NULL );

    GUCEF::vector< Int32 > functionGraphs;
    GUCEF::vector< Int32 > eventGraphs;
    context.ReferencesOf( root->FindChild( "FunctionGraphs" ), functionGraphs );
    context.ReferencesOf( root->FindChild( "UbergraphPages" ), eventGraphs );

    Int32 animGraph = -1;
    for ( size_t g=0; g<functionGraphs.size() && animGraph < 0; ++g )
        if ( "AnimGraph" == context.ObjectName( functionGraphs[ g ] ) || "AnimationGraph" == context.ClassName( functionGraphs[ g ] ) )
            animGraph = functionGraphs[ g ];
    if ( animGraph < 0 )
    {
        // a cooked package has no editor graphs: what the variables say is all there is
        m_notes.push_back( "The AnimBlueprint holds no AnimGraph: the editor data is not in the package" );
        return true;
    }

    context.ReadGraphNodes( animGraph, 0 );
    for ( size_t g=0; g<functionGraphs.size(); ++g )
        context.ReadVariableWrites( functionGraphs[ g ] );
    for ( size_t g=0; g<eventGraphs.size(); ++g )
        context.ReadVariableWrites( eventGraphs[ g ] );

    const Int32 classIndex = package.FindExport( out.name + "_C" );
    if ( classIndex >= 0 )
        context.CrossCheckBaked( classIndex );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealAnimBlueprintReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealAnimBlueprintReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
