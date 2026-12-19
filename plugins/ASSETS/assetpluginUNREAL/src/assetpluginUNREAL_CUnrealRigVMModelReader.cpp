/*
 *  assetpluginUNREAL: Reads the RigVM model of a ControlRigBlueprint export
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H
#include "assetpluginUNREAL_CUnrealRigHierarchyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H
#include "assetpluginUNREAL_CUnrealRigVMModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H
#include "assetpluginUNREAL_CUnrealRigVMLinkReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMLINKREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

static const UInt32 MAX_GRAPH_DEPTH = 64;
static const UInt32 MAX_PIN_DEPTH = 16;
static const UInt32 MAX_NODES = 1000000;

typedef CUnrealRigVMModel::SNode TNode;
typedef CUnrealRigVMModel::SPin TPin;

/** The state of one read: the package, the model and the graphs and nodes that were visited */
class CModelContext
{
    public:

    CModelContext( CUnrealPackage& package, CUnrealRigVMModel& out, CORE::CString::StringVector& notes )
        : m_package( package )
        , m_out( out )
        , m_notes( notes )
        , m_cache()
        , m_graphOfExport()
        , m_functionGraphs()
        , m_linkFailures( 0 )
        , m_pinFailures( 0 )
    {GUCEF_TRACE;
    }

    ~CModelContext()
    {GUCEF_TRACE;

        m_cache.Clear();
    }

    static Int32 ExportOfReference( const CORE::CDataNode* node )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == node )
            return -1;
        const CUnrealPackageIndex packageIndex( node->GetValue().AsInt32( 0 ) );
        return packageIndex.IsExport() ? (Int32) packageIndex.ToExportIndex() : -1;
    }

    /** The export indices of an array of references */
    static void ReferencesOf( const CORE::CDataNode* list, GUCEF::vector< Int32 >& indices )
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

    /** The text after the last "::" of an enumerator text */
    static CORE::CString EnumValue( const CORE::CString& text )
    {GUCEF_TRACE;

        const Int32 colons = text.HasSubstr( "::", false );
        return colons >= 0 ? text.SubstrToIndex( (UInt32) colons + 2, false ) : text;
    }

    CORE::CString ObjectName( Int32 exportIndex ) const
    {GUCEF_TRACE;

        if ( exportIndex < 0 || (UInt32) exportIndex >= m_package.GetExports().size() )
            return CORE::CString::Empty;
        return m_package.GetExports()[ (size_t) exportIndex ].objectName;
    }

    CORE::CString ClassName( Int32 exportIndex ) const
    {GUCEF_TRACE;

        if ( exportIndex < 0 || (UInt32) exportIndex >= m_package.GetExports().size() )
            return CORE::CString::Empty;
        return m_package.GetClassName( m_package.GetExports()[ (size_t) exportIndex ] );
    }

    Int32 OuterOf( Int32 exportIndex ) const
    {GUCEF_TRACE;

        if ( exportIndex < 0 || (UInt32) exportIndex >= m_package.GetExports().size() )
            return -1;
        const CUnrealPackageIndex& outer = m_package.GetExports()[ (size_t) exportIndex ].outerIndex;
        return outer.IsExport() ? (Int32) outer.ToExportIndex() : -1;
    }

    /** The names of the objects from the export up to, not including, the node: the path of a pin within its node */
    CORE::CString PathWithin( Int32 exportIndex, Int32 nodeExport ) const
    {GUCEF_TRACE;

        CORE::CString::StringVector names;
        Int32 current = exportIndex;
        for ( UInt32 depth=0; current >= 0 && current != nodeExport && depth < MAX_PIN_DEPTH * 4; ++depth )
        {
            names.push_back( ObjectName( current ) );
            current = OuterOf( current );
        }
        CORE::CString path;
        for ( size_t n=names.size(); n>0; --n )
            path += ( n == names.size() ? CORE::CString::Empty : CORE::CString( "." ) ) + names[ n - 1 ];
        return path;
    }

    const CORE::CDataNode* Properties( Int32 exportIndex )
    {GUCEF_TRACE;

        return m_cache.Get( m_package, exportIndex );
    }

    void Note( const CORE::CString& text )
    {GUCEF_TRACE;

        m_notes.push_back( text );
    }

    // --- the blueprint level

    void ReadVariables( const CORE::CDataNode& root )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( root );
        const UInt32 count = values.GetCount( "NewVariables" );
        for ( UInt32 v=0; v<count; ++v )
        {
            const CORE::CString base = "NewVariables/" + CORE::UInt32ToString( v );
            CUnrealRigVMModel::SVariable variable;
            variable.name = values.GetString( base + "/VarName" );
            if ( variable.name.IsNULLOrEmpty() )
                continue;
            variable.typeCategory = values.GetString( base + "/VarType/PinCategory" );
            variable.typeSubCategory = values.GetString( base + "/VarType/PinSubCategory" );
            if ( "None" == variable.typeSubCategory )
                variable.typeSubCategory = CORE::CString::Empty;
            variable.typeObject = ObjectPathOf( values.Find( base + "/VarType/PinSubCategoryObject" ) );
            variable.isArray = values.GetInt32( base + "/VarType/ContainerType", 0 ) == 1 || values.GetString( base + "/VarType/ContainerType" ).HasSubstr( "Array" ) >= 0;
            variable.defaultValue = values.GetString( base + "/DefaultValue" );
            m_out.variables.push_back( variable );
        }
    }

    /** The object path of a reference property, the text of other properties; empty for a null reference */
    CORE::CString ObjectPathOf( const CORE::CDataNode* node ) const
    {GUCEF_TRACE;

        if ( GUCEF_NULL == node )
            return CORE::CString::Empty;
        const CUnrealPackageIndex index( node->GetValue().AsInt32( 0 ) );
        if ( index.IsImport() && index.ToImportIndex() < m_package.GetImports().size() )
            return m_package.GetImportPath( index.ToImportIndex() );
        if ( index.IsExport() && index.ToExportIndex() < m_package.GetExports().size() )
            return m_package.GetExportPath( index.ToExportIndex() );
        return CORE::CString::Empty;
    }

    // --- the graphs

    /** Reads the local variables of a graph */
    void ReadLocalVariables( const CORE::CDataNode& graphProperties, CUnrealRigVMModel::SGraph& graph )
    {GUCEF_TRACE;

        const CUnrealObjectProperties values( graphProperties );
        const UInt32 count = values.GetCount( "LocalVariables" );
        for ( UInt32 v=0; v<count; ++v )
        {
            const CORE::CString base = "LocalVariables/" + CORE::UInt32ToString( v );
            CUnrealRigVMModel::SVariable variable;
            variable.name = values.GetString( base + "/Name" );
            if ( variable.name.IsNULLOrEmpty() )
                continue;
            variable.cppType = values.GetString( base + "/CPPType" );
            variable.typeObject = ObjectPathOf( values.Find( base + "/CPPTypeObject" ) );
            if ( variable.typeObject.IsNULLOrEmpty() )
                variable.typeObject = values.GetString( base + "/CPPTypeObjectPath" );
            variable.isArray = variable.cppType.StartsWith( "TArray" );
            variable.defaultValue = values.GetString( base + "/DefaultValue" );
            graph.localVariables.push_back( variable );
        }
    }

    /**
     *  Reads a graph with its nodes and links; returns the index of the graph, -1 when it cannot be read. A graph that was read
     *  before is not read again and keeps its index.
     */
    Int32 ReadGraph( Int32 graphExport, Int32 parentGraph, Int32 ownerNode, bool isFunction, UInt32 depth )
    {GUCEF_TRACE;

        if ( graphExport < 0 )
            return -1;
        GUCEF::map< Int32, Int32 >::const_iterator known = m_graphOfExport.find( graphExport );
        if ( known != m_graphOfExport.end() )
            return known->second;
        if ( depth > MAX_GRAPH_DEPTH )
        {
            Note( "The graphs nest deeper than " + CORE::UInt32ToString( MAX_GRAPH_DEPTH ) + " levels: " + ObjectName( graphExport ) + " is not read" );
            return -1;
        }
        const CORE::CDataNode* properties = Properties( graphExport );
        if ( GUCEF_NULL == properties )
        {
            Note( "The graph " + ObjectName( graphExport ) + " cannot be read: " + m_cache.GetError() );
            return -1;
        }

        const Int32 graphIndex = (Int32) m_out.graphs.size();
        m_graphOfExport[ graphExport ] = graphIndex;
        CUnrealRigVMModel::SGraph graph;
        graph.name = ObjectName( graphExport );
        graph.parentGraph = parentGraph;
        graph.ownerNode = ownerNode;
        graph.isFunction = isFunction;
        ReadLocalVariables( *properties, graph );
        m_out.graphs.push_back( graph );

        GUCEF::vector< Int32 > nodes;
        ReferencesOf( properties->FindChild( "Nodes" ), nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
            ReadNode( nodes[ n ], graphIndex, -1, CORE::CString::Empty, depth );

        GUCEF::vector< Int32 > links;
        ReferencesOf( properties->FindChild( "Links" ), links );
        for ( size_t l=0; l<links.size(); ++l )
        {
            CUnrealRigVMModel::SLink link;
            link.graph = graphIndex;
            if ( CUnrealRigVMLinkReader::Read( m_package, (UInt32) links[ l ], link.sourcePinPath, link.targetPinPath ) )
                m_out.links.push_back( link );
            else
                ++m_linkFailures;
        }
        return graphIndex;
    }

    /** Reads a node with its pins; returns its index in the model, -1 for a node that is not kept */
    Int32 ReadNode( Int32 nodeExport, Int32 graphIndex, Int32 injectedOnNode, const CORE::CString& injectedOnPin, UInt32 depth )
    {GUCEF_TRACE;

        if ( m_out.nodes.size() >= MAX_NODES )
            return -1;
        const CORE::CString className = ClassName( nodeExport );
        if ( className.IsNULLOrEmpty() || "RigVMCommentNode" == className || !className.StartsWith( "RigVM" ) )
            return -1;
        const CORE::CDataNode* properties = Properties( nodeExport );
        if ( GUCEF_NULL == properties )
        {
            Note( "The node " + ObjectName( nodeExport ) + " cannot be read: " + m_cache.GetError() );
            return -1;
        }
        const CUnrealObjectProperties values( *properties );

        const Int32 nodeIndex = (Int32) m_out.nodes.size();
        TNode node;
        node.objectName = ObjectName( nodeExport );
        node.className = className;
        node.unitName = values.GetString( "ResolvedFunctionName" );
        node.templateNotation = values.GetString( "TemplateNotation" );
        node.nodeTitle = values.GetString( "NodeTitle" );
        node.opCode = EnumValue( values.GetString( "OpCode" ) );
        node.graph = graphIndex;
        node.injectedOnNode = injectedOnNode;
        node.injectedOnPin = injectedOnPin;
        const UInt32 permutations = values.GetCount( "PreferredPermutationPairs" );
        for ( UInt32 p=0; p<permutations; ++p )
        {
            const CORE::CString base = "PreferredPermutationPairs/" + CORE::UInt32ToString( p );
            const CORE::CString argument = values.GetString( base + "/Argument" );
            if ( !argument.IsNULLOrEmpty() )
                node.preferredTypes.push_back( argument + "=" + values.GetString( base + "/TypeString" ) );
        }
        if ( "RigVMFunctionReferenceNode" == className )
        {
            CORE::CString function = values.GetString( "ReferencedFunctionHeader/LibraryPointer/LibraryNodePath" );
            if ( function.IsNULLOrEmpty() )
                function = values.GetString( "ReferencedNodePtr" );
            const Int32 dot = function.HasChar( '.', false );
            node.referencedFunction = dot >= 0 ? function.SubstrToIndex( (UInt32) dot + 1, false ) : function;
        }
        m_out.nodes.push_back( node );

        GUCEF::vector< Int32 > pins;
        ReferencesOf( properties->FindChild( "Pins" ), pins );
        for ( size_t p=0; p<pins.size(); ++p )
            ReadPin( pins[ p ], nodeIndex, nodeExport, -1, 0, depth );

        // a collapse node (and an aggregate node, which is one) holds a graph of its own
        if ( "RigVMCollapseNode" == className || "RigVMAggregateNode" == className )
        {
            const Int32 contained = ReadGraph( ExportOfReference( properties->FindChild( "ContainedGraph" ) ), graphIndex, nodeIndex, false, depth + 1 );
            m_out.nodes[ (size_t) nodeIndex ].containedGraph = contained;
        }
        return nodeIndex;
    }

    /** Reads a pin with its sub pins and the nodes injected on it */
    void ReadPin( Int32 pinExport, Int32 nodeIndex, Int32 nodeExport, Int32 parentPin, UInt32 pinDepth, UInt32 graphDepth )
    {GUCEF_TRACE;

        if ( pinDepth > MAX_PIN_DEPTH )
            return;
        const CORE::CDataNode* properties = Properties( pinExport );
        if ( GUCEF_NULL == properties )
        {
            ++m_pinFailures;
            return;
        }
        const CUnrealObjectProperties values( *properties );
        TPin pin;
        pin.name = ObjectName( pinExport );
        pin.direction = EnumValue( values.GetString( "Direction" ) );
        pin.cppType = values.GetString( "CPPType" );
        pin.defaultValue = values.GetString( "DefaultValue" );
        pin.boundVariablePath = values.GetString( "BoundVariablePath" );
        pin.parent = parentPin;
        const Int32 pinIndex = (Int32) m_out.nodes[ (size_t) nodeIndex ].pins.size();
        m_out.nodes[ (size_t) nodeIndex ].pins.push_back( pin );

        GUCEF::vector< Int32 > subPins;
        ReferencesOf( properties->FindChild( "SubPins" ), subPins );
        for ( size_t s=0; s<subPins.size(); ++s )
            ReadPin( subPins[ s ], nodeIndex, nodeExport, pinIndex, pinDepth + 1, graphDepth );

        // the node injected on the pin: its info names the pins of the injected node that take and give the value
        GUCEF::vector< Int32 > injections;
        ReferencesOf( properties->FindChild( "InjectionInfos" ), injections );
        for ( size_t i=0; i<injections.size(); ++i )
        {
            const CORE::CDataNode* info = Properties( injections[ i ] );
            if ( GUCEF_NULL == info )
                continue;
            const Int32 injectedExport = ExportOfReference( info->FindChild( "Node" ) );
            const Int32 graphIndex = m_out.nodes[ (size_t) nodeIndex ].graph;
            const CORE::CString hostPin = PathWithin( pinExport, nodeExport );
            const Int32 injectedIndex = ReadNode( injectedExport, graphIndex, nodeIndex, hostPin, graphDepth );
            if ( injectedIndex < 0 )
                continue;
            TPin& stored = m_out.nodes[ (size_t) nodeIndex ].pins[ (size_t) pinIndex ];
            stored.injectedNode = injectedIndex;
            stored.injectionInputPin = PathWithin( ExportOfReference( info->FindChild( "InputPin" ) ), injectedExport );
            stored.injectionOutputPin = PathWithin( ExportOfReference( info->FindChild( "OutputPin" ) ), injectedExport );
        }
    }

    /** Reads the functions of the function library as graphs and notes their names */
    void ReadFunctionLibrary( Int32 libraryExport )
    {GUCEF_TRACE;

        const CORE::CDataNode* properties = Properties( libraryExport );
        if ( GUCEF_NULL == properties )
            return;
        GUCEF::vector< Int32 > functions;
        ReferencesOf( properties->FindChild( "Nodes" ), functions );
        for ( size_t f=0; f<functions.size(); ++f )
        {
            const CORE::CDataNode* function = Properties( functions[ f ] );
            if ( GUCEF_NULL == function )
                continue;
            const Int32 graphIndex = ReadGraph( ExportOfReference( function->FindChild( "ContainedGraph" ) ), -1, -1, true, 0 );
            if ( graphIndex >= 0 )
                m_functionGraphs[ ObjectName( functions[ f ] ) ] = graphIndex;
        }
    }

    /** Gives the function reference nodes the graph of their function */
    void ResolveFunctionReferences( void )
    {GUCEF_TRACE;

        for ( size_t n=0; n<m_out.nodes.size(); ++n )
        {
            TNode& node = m_out.nodes[ n ];
            if ( "RigVMFunctionReferenceNode" != node.className )
                continue;
            GUCEF::map< CORE::CString, Int32 >::const_iterator function = m_functionGraphs.find( node.referencedFunction );
            if ( function != m_functionGraphs.end() )
                node.containedGraph = function->second;
            else
                Note( "The function " + node.referencedFunction + " of the node " + node.objectName + " is not in the function library" );
        }
    }

    void ReportFailures( void )
    {GUCEF_TRACE;

        if ( m_linkFailures > 0 )
            Note( CORE::UInt32ToString( m_linkFailures ) + " links of the model cannot be read" );
        if ( m_pinFailures > 0 )
            Note( CORE::UInt32ToString( m_pinFailures ) + " pins of the model cannot be read" );
    }

    private:

    CUnrealPackage& m_package;
    CUnrealRigVMModel& m_out;
    CORE::CString::StringVector& m_notes;
    CUnrealExportPropertyCache m_cache;
    GUCEF::map< Int32, Int32 > m_graphOfExport;
    GUCEF::map< CORE::CString, Int32 > m_functionGraphs;
    UInt32 m_linkFailures;
    UInt32 m_pinFailures;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealRigVMModelReader::CUnrealRigVMModelReader( void )
    : m_error()
    , m_notes()
    , m_oodle( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealRigVMModelReader::SetOodleProvider( CIUnrealOodleProvider* provider )
{GUCEF_TRACE;

    m_oodle = provider;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigVMModelReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealRigVMModel& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error.Clear();
    out = CUnrealRigVMModel();
    if ( exportIndex >= package.GetExports().size() )
    {
        m_error = "The export " + CORE::UInt32ToString( exportIndex ) + " is not in the package";
        return false;
    }

    CModelContext context( package, out, m_notes );
    const CORE::CDataNode* root = context.Properties( (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_error = "The properties of the Control Rig cannot be read";
        return false;
    }
    const CUnrealObjectProperties values( *root );
    out.name = context.ObjectName( (Int32) exportIndex );
    out.generatedClassPath = context.ObjectPathOf( root->FindChild( "GeneratedClass" ) );
    out.previewMeshPath = values.GetString( "PreviewSkeletalMesh" );
    context.ReadVariables( *root );

    // the model graphs and the function library: the client of UE 5.1 and later, else the properties of the blueprint
    GUCEF::vector< Int32 > models;
    Int32 library = -1;
    const CORE::CDataNode* client = root->FindChild( "RigVMClient" );
    if ( GUCEF_NULL != client )
    {
        CModelContext::ReferencesOf( client->FindChild( "Models" ), models );
        library = CModelContext::ExportOfReference( client->FindChild( "FunctionLibrary" ) );
    }
    if ( models.empty() )
    {
        const Int32 model = CModelContext::ExportOfReference( root->FindChild( "Model" ) );
        if ( model >= 0 )
            models.push_back( model );
    }
    if ( library < 0 )
        library = CModelContext::ExportOfReference( root->FindChild( "FunctionLibrary" ) );
    if ( models.empty() )
    {
        m_error = "The Control Rig holds no RigVM model";
        return false;
    }

    // the functions first: the references to them are resolved when the nodes are read
    if ( library >= 0 )
        context.ReadFunctionLibrary( library );
    for ( size_t m=0; m<models.size(); ++m )
        context.ReadGraph( models[ m ], -1, -1, false, 0 );
    context.ResolveFunctionReferences();
    context.ReportFailures();
    if ( out.graphs.empty() )
    {
        m_error = "The RigVM model of the Control Rig cannot be read";
        return false;
    }

    // a rig without a hierarchy export has only the items of the skeleton it is bound to
    const Int32 hierarchyExport = CUnrealRigHierarchyReader::FindHierarchyExport( package, exportIndex );
    if ( hierarchyExport >= 0 )
    {
        CUnrealRigHierarchyReader hierarchyReader;
        hierarchyReader.SetOodleProvider( m_oodle );
        if ( !hierarchyReader.Read( package, static_cast< UInt32 >( hierarchyExport ), out.hierarchy ) )
            m_notes.push_back( "The hierarchy of the Control Rig cannot be read (" + hierarchyReader.GetError() + "): the program has only the items of the skeleton" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealRigVMModelReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealRigVMModelReader::GetNotes( void ) const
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
