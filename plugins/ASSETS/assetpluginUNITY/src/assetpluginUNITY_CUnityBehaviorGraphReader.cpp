/*
 *  assetpluginUNITY: converts graphs of the Unity Behavior package to behavior trees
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H
#include "assetpluginUNITY_CUnityManagedReferences.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#include "assetpluginUNITY_CUnityScriptTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#include "assetpluginUNITY_CUnityBehaviorGraphReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

/** The name of a class of the package without the word that says what kind of node it is */
CORE::CString
GetNodeKind( const CORE::CString& className )
{GUCEF_TRACE;

    static const char* const suffixes[] = { "Composite", "Modifier", "Action", "Condition" };
    for ( UInt32 i=0; i<4; ++i )
        if ( className.EndsWith( suffixes[ i ] ) && className.Length() > CORE::CString( suffixes[ i ] ).Length() )
            return className.SubstrFromRange( 0, className.Length() - CORE::CString( suffixes[ i ] ).Length() );
    return className;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnityBehaviorGraphReader::CUnityBehaviorGraphReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityManagedReferences& references, const TTreeNameMap& treeNames )
    : CUnityBehaviorReader( project, result )
    , m_objects( references )
    , m_treeNames( treeNames )
    , m_places()
    , m_readCount( 0 )
    , m_isStartRoot( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityBehaviorGraphReader::~CUnityBehaviorGraphReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorGraphReader::IsGraphFile( const CUnityYamlFile& file )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<file.GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file.GetDocument( d ).body;
        if ( GUCEF_NULL != body.FindChild( "m_NodeModelsInfo" ) && GUCEF_NULL != body.FindChild( "m_Nodes" ) )
            return true;
        if ( GUCEF_NULL != body.FindChild( "Graphs" ) && CUnityYamlReader::GetString( body, "m_EditorClassIdentifier" ).EndsWith( "BehaviorGraph" ) )
            return true;
        if ( GUCEF_NULL != body.FindChild( "Graphs" ) && GUCEF_NULL != body.FindChild( "references" ) )
        {
            const CUnityManagedReferences objects( body );
            for ( size_t i=0; i<objects.GetIds().size(); ++i )
                if ( "Unity.Behavior.BehaviorGraphModule" == objects.GetFullClassName( objects.GetIds()[ i ] ) )
                    return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorGraphReader::Import( CUnityProject& project, const CUnityYamlFile& file, const CORE::CString& name )
{GUCEF_TRACE;

    bool hasTree = false;
    for ( UInt32 d=0; d<file.GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file.GetDocument( d ).body;
        CUnityYamlReader::TNodeList graphs;
        CUnityYamlReader::GetItems( body.FindChild( "Graphs" ), graphs );
        if ( graphs.empty() || hasTree )
            continue;
        const CUnityManagedReferences objects( body );
        TTreeNameMap treeNames;
        // the graph that the asset runs has the name of the asset, the others are numbered
        const Int64 rootGraph = CUnityManagedReferences::GetId( body, "RootGraph" );
        for ( size_t g=1; g<graphs.size(); ++g )
            if ( CUnityManagedReferences::GetId( graphs[ g ] ) == rootGraph )
            {
                const CORE::CDataNode* first = graphs[ 0 ];
                graphs[ 0 ] = graphs[ g ];
                graphs[ g ] = first;
            }
        for ( size_t g=0; g<graphs.size(); ++g )
            treeNames[ CUnityManagedReferences::GetId( graphs[ g ] ) ] = 0 == g ? name : name + "." + CORE::UInt32ToString( (UInt32) g );
        for ( size_t g=0; g<graphs.size(); ++g )
        {
            const Int64 id = CUnityManagedReferences::GetId( graphs[ g ] );
            const CORE::CDataNode* module = objects.GetData( id );
            if ( GUCEF_NULL == module )
                continue;
            BEHAVETREE::CBehaveTreeImport result( treeNames[ id ] );
            CUnityBehaviorGraphReader reader( project, result, objects, treeNames );
            reader.ReadAuthoringGraph( file, 0 == g );
            reader.ReadVariables( CUnityManagedReferences::GetId( *module, "BlackboardReference" ) );
            CUnityYamlReader::TNodeList groups;
            CUnityYamlReader::GetItems( module->FindChild( "BlackboardGroupReferences" ), groups );
            for ( size_t b=0; b<groups.size(); ++b )
                reader.ReadVariables( CUnityManagedReferences::GetId( groups[ b ] ) );
            const BEHAVETREE::TBehaveSourceNodeNoLockPtr root = reader.ReadNode( CUnityManagedReferences::GetId( *module, "Root" ), 0 );
            if ( root.IsNULL() )
            {
                project.GetReport().AddWarning( CUnityProject::SourceName, treeNames[ id ], "The behavior graph has no start node: there is nothing to run" );
                continue;
            }
            reader.m_isStartRoot = "Unity.Behavior.Start" == root->GetClassName();
            hasTree = reader.ConvertToScene( *root, TNodeVector(), "BehaviorGraph" ) || hasTree;
        }
    }
    if ( !hasTree )
        project.GetReport().AddError( CUnityProject::SourceName, name, "The behavior graph has no runtime graph: the editor writes it when it saves the asset" );
    return hasTree;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorGraphReader::GetIdText( const CORE::CDataNode& mapping, const CORE::CString& member )
{GUCEF_TRACE;

    const CORE::CDataNode* id = mapping.FindChild( member );
    if ( GUCEF_NULL == id )
        return CORE::CString::Empty;
    const CORE::CString first = CUnityYamlReader::GetString( *id, "m_Value0" ), second = CUnityYamlReader::GetString( *id, "m_Value1" );
    return "0" == first && "0" == second ? CORE::CString::Empty : first + ":" + second;
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorGraphReader::ReadAuthoringGraph( const CUnityYamlFile& file, const bool hasNotes )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<file.GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file.GetDocument( d ).body;
        CUnityYamlReader::TNodeList nodes, infos;
        CUnityYamlReader::GetItems( body.FindChild( "m_Nodes" ), nodes );
        CUnityYamlReader::GetItems( body.FindChild( "m_NodeModelsInfo" ), infos );
        if ( nodes.empty() && infos.empty() )
            continue;

        const CUnityManagedReferences models( body );
        for ( size_t i=0; i<models.GetIds().size(); ++i )
        {
            const CORE::CDataNode* model = models.GetData( models.GetIds()[ i ] );
            Float32 place[ 2 ] = { 0.0f, 0.0f };
            if ( GUCEF_NULL == model || !CUnityYamlReader::GetComponents( *model, "Position", "xy", place ) )
                continue;
            const CORE::CString id = GetIdText( *model, "ID" );
            if ( !id.IsNULLOrEmpty() )
                m_places[ id ] = model;
            const CORE::CString text = CUnityYamlReader::GetString( *model, "Text" );
            if ( hasNotes && !text.IsNULLOrEmpty() && models.GetClassName( models.GetIds()[ i ] ).HasSubstr( "Note" ) >= 0 )
            {
                BEHAVETREE::CBehaveViewNote note;
                note.SetText( text );
                note.SetX( place[ 0 ] );
                note.SetY( place[ 1 ] );
                GetResult().GetViewData().AddNote( note );
            }
        }

        // what the editor knows about the node classes: title, sentence and the types and tool tips of the fields
        for ( size_t i=0; i<infos.size(); ++i )
        {
            CORE::CString className = CUnityYamlReader::GetString( *infos[ i ], "RuntimeTypeString" );
            const Int32 assembly = className.HasChar( ',', true );
            if ( assembly > 0 )
                className = className.SubstrFromRange( 0, (UInt32) assembly );
            if ( className.IsNULLOrEmpty() )
                continue;
            BEHAVETREE::CBehaveTypeDescriptor type;
            type.SetClassName( className );
            type.SetTitle( CUnityYamlReader::GetString( *infos[ i ], "Name" ) );
            type.SetHelp( CUnityYamlReader::GetString( *infos[ i ], "Story" ) );
            type.SetOrigin( GetProject().Describe( GetProject().GetAssetPath() ) );
            CUnityYamlReader::TNodeList variables;
            CUnityYamlReader::GetItems( infos[ i ]->FindChild( "Variables" ), variables );
            for ( size_t v=0; v<variables.size(); ++v )
            {
                const CORE::CDataNode* typeNode = variables[ v ]->FindChild( "Type" );
                const CORE::CString typeName = GUCEF_NULL == typeNode ? CORE::CString::Empty : GetShortTypeName( CUnityYamlReader::GetString( *typeNode, "m_SerializableType" ) );
                BEHAVETREE::CBehavePropertyDescriptor property;
                property.SetName( CUnityYamlReader::GetString( *variables[ v ], "Name" ) );
                property.SetSourceType( typeName );
                property.SetValueType( CUnityScriptTypeReader::GetValueType( typeName ) );
                property.SetHelp( CUnityYamlReader::GetString( *variables[ v ], "Tooltip" ) );
                if ( !property.GetName().IsNULLOrEmpty() )
                    type.SetProperty( property );
            }
            AddTypeHint( type );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorGraphReader::ReadVariables( const Int64 blackboardReference )
{GUCEF_TRACE;

    const CORE::CDataNode* reference = m_objects.GetData( blackboardReference );
    const CORE::CDataNode* blackboard = GUCEF_NULL == reference ? GUCEF_NULL : m_objects.GetData( CUnityManagedReferences::GetId( *reference, "m_Blackboard" ) );
    if ( GUCEF_NULL == blackboard )
        return;
    CUnityYamlReader::TNodeList variables;
    CUnityYamlReader::GetItems( blackboard->FindChild( "m_Variables" ), variables );
    for ( size_t v=0; v<variables.size(); ++v )
    {
        const Int64 id = CUnityManagedReferences::GetId( variables[ v ] );
        const CORE::CDataNode* variable = m_objects.GetData( id );
        if ( GUCEF_NULL == variable )
            continue;
        const CORE::CString typeName = GetTypeArgument( m_objects.GetClassName( id ) );
        const CORE::CString name = CUnityYamlReader::GetString( *variable, "Name" );
        const BEHAVETREE::CBehaveSourceField value = MakeField( name, typeName, *variable, "m_Value" );
        BEHAVETREE::CBlackboardKeyDefinition key = MakeKey( name, typeName, value.GetValue() );
        key.SetInstanceSynced( m_objects.GetClassName( id ).StartsWith( "Shared" ) );
        if ( value.HasData() || ( BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT == key.GetKeyType() && value.HasValue() ) )
            GetResult().AddNote( "The value that the variable " + name + " of the type " + GetShortTypeName( typeName ) + " starts with is not kept: the product sets the key" );
        GetResult().AddKey( key );
    }
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CUnityBehaviorGraphReader::ReadVariable( const CORE::CString& name, const Int64 id )
{GUCEF_TRACE;

    const CORE::CString className = m_objects.GetClassName( id );
    const CORE::CString typeName = GetTypeArgument( className );
    const CORE::CDataNode* variable = m_objects.GetData( id );
    if ( GUCEF_NULL == variable )
        return BEHAVETREE::CBehaveSourceField( name, typeName, CORE::CVariant() );
    BEHAVETREE::CBehaveSourceField field = MakeField( name, typeName, *variable, "m_Value" );
    // a variable that converts another one, for example an object to one of its components
    const Int64 linked = CUnityManagedReferences::GetId( *variable, "m_LinkedVariable" );
    const CORE::CDataNode* source = m_objects.Has( linked ) ? m_objects.GetData( linked ) : variable;
    if ( GUCEF_NULL != source && !GetIdText( *source, "GUID" ).IsNULLOrEmpty() )
        field.SetKeyName( CUnityYamlReader::GetString( *source, "Name" ) );
    return field;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityBehaviorGraphReader::ReadNode( const Int64 id, const UInt32 depth )
{GUCEF_TRACE;

    static const char* const skipped[] = { "ID", "Graph", "m_Parent", "m_Child", "m_Children", "m_Conditions", "m_RequiresAllConditions", "m_CurrentChild", "True", "False", GUCEF_NULL };

    const CORE::CDataNode* data = m_objects.GetData( id );
    if ( GUCEF_NULL == data || depth > MaxDepth || ++m_readCount > MaxNodeCount )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( m_objects.GetFullClassName( id ), GetNodeKind( m_objects.GetClassName( id ) ) );
    const TDataMap::const_iterator model = m_places.find( GetIdText( *data, "ID" ) );
    Float32 place[ 2 ] = { 0.0f, 0.0f };
    if ( model != m_places.end() && CUnityYamlReader::GetComponents( *(*model).second, "Position", "xy", place ) )
        node->SetPlace( place[ 0 ], place[ 1 ] );

    for ( UInt32 a=0; a<data->GetAttCount(); ++a )
    {
        const CORE::CString name = data->GetAttribute( a )->first;
        if ( "m_RequiresAllConditions" == name )
            node->SetEveryConditionRequired( CUnityYamlReader::GetBool( *data, name, true ) );
        else
            node->SetField( BEHAVETREE::CBehaveSourceField( name, CORE::CString::Empty, data->GetAttribute( a )->second ) );
    }
    for ( const CORE::CDataNode* member = data->GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        const CORE::CString name = member->GetName();
        bool isSkipped = false;
        for ( const char* const* s = skipped; GUCEF_NULL != *s && !isSkipped; ++s )
            isSkipped = name == *s;
        if ( isSkipped )
            continue;
        const Int64 object = CUnityManagedReferences::GetId( member );
        const CORE::CString className = m_objects.GetClassName( object );
        const TTreeNameMap::const_iterator tree = m_treeNames.find( object );
        if ( tree != m_treeNames.end() )
            node->SetField( BEHAVETREE::CBehaveSourceField( name, "BehaviorGraph", CORE::CVariant( (*tree).second ) ) );
        else if ( className.HasSubstr( "BlackboardVariable" ) >= 0 )
            node->SetField( ReadVariable( name, object ) );
        else if ( CUnityManagedReferences::NullId == object && !member->IsAttribute( "rid" ) )
            node->SetField( MakeField( name, CORE::CString::Empty, *data, name ) );
        else if ( GUCEF_NULL != m_objects.GetData( object ) && !m_objects.GetNamespace( object ).StartsWith( "System" ) && GUCEF_NULL == m_objects.GetData( object )->FindChild( "ID" ) )
        {
            BEHAVETREE::CBehaveSourceField field( name, m_objects.GetFullClassName( object ), CORE::CVariant() );
            field.SetData( *m_objects.GetData( object ) );
            node->SetField( field );
        }
    }

    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( data->FindChild( "m_Conditions" ), items );
    for ( size_t i=0; i<items.size(); ++i )
        node->AddCondition( ReadNode( CUnityManagedReferences::GetId( items[ i ] ), depth + 1 ) );

    if ( data->FindChild( "True" ) != GUCEF_NULL || data->FindChild( "False" ) != GUCEF_NULL )
    {
        // the list of the children does not say which one is for which answer
        const char* const answers[] = { "True", "False" };
        for ( UInt32 i=0; i<2; ++i )
        {
            BEHAVETREE::TBehaveSourceNodeNoLockPtr child = ReadNode( CUnityManagedReferences::GetId( *data, answers[ i ] ), depth + 1 );
            if ( child.IsNULL() )
                continue;
            BEHAVETREE::TBehaveSourceNodeNoLockPtr branch = BEHAVETREE::CBehaveSourceNode::Make( answers[ i ], answers[ i ] );
            branch->AddChild( child );
            node->AddChild( branch );
        }
        return node;
    }
    node->AddChild( ReadNode( CUnityManagedReferences::GetId( *data, "m_Child" ), depth + 1 ) );
    CUnityYamlReader::GetItems( data->FindChild( "m_Children" ), items );
    for ( size_t i=0; i<items.size(); ++i )
        node->AddChild( ReadNode( CUnityManagedReferences::GetId( items[ i ] ), depth + 1 ) );
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaviorTreeDecoratorDefinition
CUnityBehaviorGraphReader::ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    static const char* const operators[] = { "Equal", "NotEqual", "Greater", "Lower", "GreaterOrEqual", "LowerOrEqual" };
    BEHAVETREE::TBlackboardOperation operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
    BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
    if ( "Unity.Behavior.VariableComparisonCondition" == source.GetClassName() &&
         GetComparison( source.GetText( "Operator", "0" ), operators, 6, operation ) &&
         GetResult().MakeComparison( source.GetKeyName( "Variable" ), operation, source, "ComparisonValue", test ) )
        return test;
    return GetResult().MakeExternalDecorator( source );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityBehaviorGraphReader::ConvertBranch( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr branches[ 2 ];
    for ( size_t i=0; i<source.GetChildren().size(); ++i )
        branches[ "True" == source.GetChildren()[ i ]->GetName() ? 0 : 1 ] = MakeChild( *source.GetChildren()[ i ] );
    return MakeBranch( source, ConvertConditions( source ), source.IsEveryConditionRequired(), branches[ 0 ], branches[ 1 ] );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityBehaviorGraphReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    if ( !IsClassInNamespace( source, "Unity.Behavior" ) )
        return MakeExternalNode( source );

    const CORE::CString kind = GetNodeKind( source.GetShortClassName() );
    if ( "Start" == kind )
    {
        // the runtime starts the root again by itself
        if ( source.GetFlag( "Repeat", true ) )
            return m_isStartRoot ? MakeChild( source ) : MakeDecorated( source, MakeRepeat( 0, false, false ) );
        result.AddNote( "The start node does not repeat: the tree is to be run once, the product stops the instance when it finished" );
        return MakeChild( source );
    }
    if ( "Sequence" == kind )
        return MakeComposite( BEHAVETREE::BTNODETYPE_SEQUENCE, source );
    if ( "Selector" == kind || "TryInOrder" == kind )
        return MakeComposite( BEHAVETREE::BTNODETYPE_SELECTOR, source );
    if ( "Random" == kind )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeComposite( BEHAVETREE::BTNODETYPE_SELECTOR, source );
        if ( BEHAVETREE::BTNODETYPE_SELECTOR == node->GetNodeType() )
        {
            node->SetParameter( "childOrder", "random" );
            node->SetParameter( "attempts", "1" );
        }
        return node;
    }
    if ( "ParallelAll" == kind )
        return MakeParallel( source, 0, 0 );
    if ( "ParallelAny" == kind )
        return MakeParallel( source, 1, 1 );
    if ( "ParallelAllSuccess" == kind )
        return MakeParallel( source, 0, 1 );
    if ( "ParallelAnySuccess" == kind )
        return MakeParallel( source, 1, 0 );
    if ( "BranchingCondition" == kind )
        return ConvertBranch( source );

    if ( "Repeater" == kind )
        return MakeDecorated( source, MakeRepeat( 0, false, false ) );
    if ( "RepeatUntilFail" == kind || "RepeatUntilSuccess" == kind )
        return MakeRunUntil( source, "RepeatUntilSuccess" == kind );
    if ( "RepeatWhileCondition" == kind )
    {
        const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child = BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( MakeChild( source ), MakeForceResult( true ) );
        const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr guarded = BEHAVETREE::CBehaveTreeImport::Guard( child, ConvertConditions( source ), source.IsEveryConditionRequired(), false );
        return BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( guarded, MakeRepeat( 0, true, false ) ), MakeForceResult( true ) );
    }
    if ( "Succeeder" == kind )
        return MakeDecorated( source, MakeForceResult( true ) );
    if ( "Inverter" == kind )
        return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
    if ( "Cooldown" == kind && source.HasField( "Duration" ) )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        BEHAVETREE::CBehaveTreeImport::SetNumber( cooldown, "seconds", source, "Duration", 0.0f );
        return MakeDecorated( source, cooldown );
    }
    if ( ( "TimeOut" == kind || "Timeout" == kind ) && source.HasField( "Duration" ) )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( limit, "seconds", source, "Duration", 0.0f );
        return MakeDecorated( source, limit );
    }
    if ( "Abort" == kind && !source.GetConditions().empty() )
    {
        // the child runs while the conditions do not hold
        TDecoratorVector tests = ConvertConditions( source );
        for ( size_t i=0; i<tests.size(); ++i )
            tests[ i ].SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_SELF );
        return BEHAVETREE::CBehaveTreeImport::Guard( MakeChild( source ), tests, source.IsEveryConditionRequired(), true );
    }
    if ( "ConditionalGuard" == kind )
        return result.MakeTestTask( source, ConvertConditions( source ), source.IsEveryConditionRequired(), false );

    if ( "RunSubgraph" == kind && !source.GetText( "Subgraph" ).IsNULLOrEmpty() && !source.GetText( "Subgraph" ).StartsWith( "{" ) )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeNode( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, source );
        node->SetParameter( "tree", source.GetText( "Subgraph" ) );
        return node;
    }
    if ( "Wait" == kind && source.HasField( "SecondsToWait" ) )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "waitTime", source, "SecondsToWait", 0.0f );
        return node;
    }
    if ( "WaitRange" == kind && source.HasField( "Min" ) && source.HasField( "Max" ) && source.GetKeyName( "Min" ).IsNULLOrEmpty() && source.GetKeyName( "Max" ).IsNULLOrEmpty() )
    {
        const Float32 minimum = source.GetNumber( "Min", 0.0f ), maximum = source.GetNumber( "Max", 0.0f );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        node->SetParameter( "waitTime", ( minimum + maximum ) * 0.5f );
        node->SetParameter( "randomDeviation", ( maximum - minimum ) * 0.5f );
        return node;
    }
    if ( "SetVariableValue" == kind )
    {
        const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeSetValue( source.GetKeyName( "Variable" ), source, "Value" );
        if ( !node.IsNULL() )
            return node;
    }
    if ( "LogMessageToConsole" == kind && source.GetKeyName( "Message" ).IsNULLOrEmpty() )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::LogClass );
        node->SetParameter( "text", source.GetText( "Message" ) );
        return node;
    }
    const CORE::CString goal = "NavigateToTarget" == kind ? source.GetKeyName( "Target" ) : ( "NavigateToLocation" == kind ? source.GetKeyName( "Location" ) : CORE::CString::Empty );
    if ( !goal.IsNULLOrEmpty() && "Self" == source.GetKeyName( "Agent" ) )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = result.MakeNode( BEHAVETREE::BTNODETYPE_MOVE_TO, source );
        CORE::CDataNode parameters( "parameters" );
        source.WriteParameters( parameters );
        node->SetParameters( parameters );
        node->SetParameter( "key", goal );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "acceptableRadius", source, "DistanceThreshold", 0.2f );
        return node;
    }
    return MakeExternalNode( source );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
