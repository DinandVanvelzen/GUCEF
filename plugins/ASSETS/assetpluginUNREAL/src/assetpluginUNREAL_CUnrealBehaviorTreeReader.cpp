/*
 *  assetpluginUNREAL: reader of the BehaviorTree assets of Unreal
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H
#include "assetpluginUNREAL_CUnrealBlackboardReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H
#include "gucefBEHAVETREE_CBehaveEnvQueryTask.h"
#define GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENVQUERYTASK_H ? */

#include "assetpluginUNREAL_CUnrealBehaviorTreeReader.h"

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

/** The deepest tree that is read: a tree that is deeper has a node that is its own ancestor */
const UInt32 MaxTreeDepth = 256;

/** The defaults of the engine for the services: UBTService */
const Float32 ServiceDefaultInterval = 0.5f;
const Float32 ServiceDefaultDeviation = 0.1f;

/** The properties of the nodes that are no parameters of an external node */
const char* const NodeProperties[] = { "NodeName", "Services", "Children", "BTGraph", "bCreateNodeInstance", "TreeAsset", "ParentNode", GUCEF_NULL };
const char* const DecoratorProperties[] = { "NodeName", "FlowAbortMode", "bInverseCondition", "NotifyObserver", "CachedDescription", "bCreateNodeInstance", "TreeAsset", "ParentNode", GUCEF_NULL };
const char* const ServiceProperties[] = { "NodeName", "Interval", "RandomDeviation", "bCreateNodeInstance", "TreeAsset", "ParentNode", GUCEF_NULL };

/*-------------------------------------------------------------------------*/

bool
IsListed( const char* const* names, const CORE::CString& name )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *names; ++names )
        if ( name == *names )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The properties of the exported data form as parameters: values as attributes, anything composed as a child node */
void
FlattenParameters( const CORE::CDataNode& exported, CORE::CDataNode& parameters )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* property = exported.GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
    {
        const CORE::CString name = property->GetAttributeValue( "name" ).AsString();
        if ( name.IsNULLOrEmpty() )
            continue;
        if ( "enum" == property->GetAttributeValue( "type" ).AsString() )
        {
            const CORE::CDataNode* value = property->FindChild( "value" );
            if ( GUCEF_NULL == value )
                continue;
            parameters.SetAttribute( name, value->GetAttributeValue( "value" ) );
            const CORE::CString enumName = value->GetAttributeValue( "enum" ).AsString();
            if ( !enumName.IsNULLOrEmpty() )
                parameters.SetAttribute( name + "Enum", enumName );
            continue;
        }
        if ( property->IsAttribute( "value" ) )
        {
            parameters.SetAttribute( name, property->GetAttributeValue( "value" ) );
            continue;
        }
        CORE::CDataNode* copy = parameters.AddChild( *property );
        if ( GUCEF_NULL != copy )
            copy->SetName( name );
    }
}

/*-------------------------------------------------------------------------*/

/** The key type that the class of a selector names ("BlackboardKeyType_Int"), false when it names none */
bool
GetKeyTypeOfSelector( const CORE::CDataNode& properties, BEHAVETREE::TBlackboardKeyType& keyType )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    const CORE::CString path = props.GetString( "BlackboardKey/SelectedKeyType" );
    if ( path.IsNULLOrEmpty() )
        return false;
    return CUnrealBlackboardReader::GetKeyTypeOfClass( CUnrealAiAssetReader::GetNameOfPath( path ), keyType );
}

/*-------------------------------------------------------------------------*/

/** The number of a property that is a plain value or a value that a blackboard key can give ("DefaultValue" and "Key") */
Float64
GetNumber( const CUnrealObjectProperties& props, const char* name, Float64 defaultValue, CORE::CString& keyName )
{GUCEF_TRACE;

    const CORE::CString path( name );
    keyName = props.GetString( path + "/Key" );
    if ( "None" == keyName )
        keyName = CORE::CString::Empty;
    if ( props.Has( path + "/DefaultValue" ) )
        return props.GetDouble( path + "/DefaultValue", defaultValue );
    return props.GetDouble( path, defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
GetFlag( const CUnrealObjectProperties& props, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CString path( name );
    if ( props.Has( path + "/DefaultValue" ) )
        return props.GetBool( path + "/DefaultValue", defaultValue );
    return props.GetBool( path, defaultValue );
}

/*-------------------------------------------------------------------------*/

/** Sets the parameter of a node or a decorator to a number, and the parameter "<name>Key" when a blackboard key gives it */
template < class T >
void
SetNumber( T& target, const char* parameter, const CUnrealObjectProperties& props, const char* property, Float64 defaultValue )
{GUCEF_TRACE;

    CORE::CString keyName;
    target.SetParameter( parameter, (Float32) GetNumber( props, property, defaultValue, keyName ) );
    if ( !keyName.IsNULLOrEmpty() )
        target.SetParameter( CORE::CString( parameter ) + "Key", keyName );
}

/*-------------------------------------------------------------------------*/

/** The name of a gameplay tag */
CORE::CString
GetTagName( const CUnrealObjectProperties& props, const char* name )
{GUCEF_TRACE;

    const CORE::CString tag = props.GetString( CORE::CString( name ) + "/TagName" );
    return "None" == tag ? CORE::CString::Empty : tag;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealBehaviorTreeReader::CUnrealBehaviorTreeReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : CUnrealAiAssetReader( package, resolver )
    , m_exporter( package, resolver )
    , m_blackboard()
    , m_isBlackboardKnown( false )
    , m_classCounts()
    , m_externalClassCounts()
    , m_nodeCount( 0 )
    , m_decoratorCount( 0 )
    , m_serviceCount( 0 )
    , m_viewData()
    , m_blueprintClassPaths()
    , m_nodesByExport()
    , m_path()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealBehaviorTreeReader::~CUnrealBehaviorTreeReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealBehaviorTreeReader::TClassCountMap&
CUnrealBehaviorTreeReader::GetClassCounts( void ) const
{GUCEF_TRACE;

    return m_classCounts;
}

/*-------------------------------------------------------------------------*/

const CUnrealBehaviorTreeReader::TClassCountMap&
CUnrealBehaviorTreeReader::GetExternalClassCounts( void ) const
{GUCEF_TRACE;

    return m_externalClassCounts;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealBehaviorTreeReader::GetNodeCount( void ) const
{GUCEF_TRACE;

    return m_nodeCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealBehaviorTreeReader::GetDecoratorCount( void ) const
{GUCEF_TRACE;

    return m_decoratorCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealBehaviorTreeReader::GetServiceCount( void ) const
{GUCEF_TRACE;

    return m_serviceCount;
}

/*-------------------------------------------------------------------------*/

const BEHAVETREE::CBlackboardDefinition*
CUnrealBehaviorTreeReader::GetBlackboard( void ) const
{GUCEF_TRACE;

    return m_isBlackboardKnown ? &m_blackboard : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const BEHAVETREE::CBehaveViewData&
CUnrealBehaviorTreeReader::GetViewData( void ) const
{GUCEF_TRACE;

    return m_viewData;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CUnrealBehaviorTreeReader::GetBlueprintClassPaths( void ) const
{GUCEF_TRACE;

    return m_blueprintClassPaths;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::CountExternal( const CORE::CString& className, UInt32 exportIndex )
{GUCEF_TRACE;

    ++m_externalClassCounts[ className ];
    const CUnrealPackageIndex& classIndex = GetPackage().GetExports()[ exportIndex ].classIndex;
    if ( classIndex.IsImport() )
    {
        const CORE::CString path = GetPackage().GetImportPath( classIndex.ToImportIndex() );
        if ( 0 != path.HasSubstr( "/Script/" ) )
            m_blueprintClassPaths[ className ] = path;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::FindKeyType( const CORE::CString& keyName, BEHAVETREE::TBlackboardKeyType& keyType ) const
{GUCEF_TRACE;

    if ( !m_isBlackboardKnown )
        return false;
    const BEHAVETREE::CBlackboardKeyDefinition* key = m_blackboard.FindKey( keyName );
    if ( GUCEF_NULL == key )
        return false;
    keyType = key->GetKeyType();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadBlackboard( const CORE::CDataNode& properties, BEHAVETREE::CBehaviorTreeDefinition& tree )
{GUCEF_TRACE;

    const CORE::CDataNode* reference = properties.FindChild( "BlackboardAsset" );
    if ( GUCEF_NULL == reference || 0 == reference->GetValue().AsInt32( 0 ) )
    {
        AddNote( "The tree names no blackboard: the conditions of its decorators are read without the types of the keys" );
        return;
    }
    const CORE::CString name = GetNameOfReference( reference );
    tree.SetBlackboardName( name );

    UInt32 localExport = 0;
    if ( GetExportOfReference( reference, localExport ) )
    {
        CUnrealBlackboardReader reader( GetPackage(), GetResolver() );
        m_isBlackboardKnown = reader.Read( localExport, m_blackboard );
        return;
    }
    CORE::CString vfsPath;
    if ( !ResolvePackageOfReference( reference, vfsPath ) )
    {
        AddNote( "The blackboard " + name + " is not in the pack: the conditions of the decorators are read without the types of the keys" );
        return;
    }
    CUnrealPackage other;
    if ( !other.Open( vfsPath ) )
    {
        AddNote( "The package of the blackboard " + name + " cannot be read: " + other.GetError() );
        return;
    }
    for ( size_t e=0; e<other.GetExports().size(); ++e )
    {
        if ( other.GetExports()[ e ].objectName != name || "BlackboardData" != other.GetClassName( other.GetExports()[ e ] ) )
            continue;
        CUnrealBlackboardReader reader( other, GetResolver() );
        m_isBlackboardKnown = reader.Read( (UInt32) e, m_blackboard );
        if ( !m_isBlackboardKnown )
            AddNote( "The blackboard " + name + " cannot be read: " + reader.GetError() );
        return;
    }
    AddNote( "The package of the blackboard " + name + " holds no blackboard of that name" );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::Read( UInt32 exportIndex, BEHAVETREE::CBehaviorTreeDefinition& tree )
{GUCEF_TRACE;

    SetError( CORE::CString::Empty );
    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, "BehaviorTree", root ) )
        return false;

    tree = BEHAVETREE::CBehaviorTreeDefinition( GetPackage().GetExports()[ exportIndex ].objectName );
    ReadBlackboard( root, tree );

    TNodePtr rootNode = ReadNode( root.FindChild( "RootNode" ), root.FindChild( "RootDecorators" ), root.FindChild( "RootDecoratorOps" ), 0 );
    if ( rootNode.IsNULL() )
    {
        SetError( "The tree has no root node that can be read" );
        return false;
    }
    tree.SetRoot( rootNode );
    ReadGraph( root.FindChild( "BTGraph" ), tree );

    for ( size_t n=0; n<m_exporter.GetNotes().size(); ++n )
        AddNote( m_exporter.GetNotes()[ n ] );
    for ( size_t n=0; n<m_exporter.GetReferences().size(); ++n )
        AddReference( m_exporter.GetReferences()[ n ].target, m_exporter.GetReferences()[ n ].via );
    return true;
}

/*-------------------------------------------------------------------------*/

CUnrealBehaviorTreeReader::TNodePtr
CUnrealBehaviorTreeReader::ReadNode( const CORE::CDataNode* reference, const CORE::CDataNode* decorators, const CORE::CDataNode* decoratorOps, UInt32 depth )
{GUCEF_TRACE;

    TNodePtr none;
    UInt32 nodeExport = 0;
    CORE::CString className;
    CORE::CDataNode properties( "root" );
    if ( !GetExportOfReference( reference, nodeExport ) )
        return none;
    for ( size_t i=0; i<m_path.size(); ++i )
        if ( m_path[ i ] == nodeExport )
        {
            AddNote( "A node of the tree is its own ancestor: the reference is left out" );
            return none;
        }
    if ( depth >= MaxTreeDepth || !ReadReferencedExport( reference, nodeExport, className, properties ) )
    {
        AddNote( "A node of the tree cannot be read: " + ( depth >= MaxTreeDepth ? CORE::CString( "the tree is too deep" ) : GetError() ) );
        return none;
    }
    ++m_nodeCount;
    ++m_classCounts[ className ];
    m_path.push_back( nodeExport );

    const CUnrealObjectProperties props( properties );
    CORE::CString name = props.GetString( "NodeName" );
    if ( name.IsNULLOrEmpty() || "None" == name )
        name = GetPackage().GetExports()[ nodeExport ].objectName;

    TNodePtr node;
    if ( "BTComposite_Selector" == className )
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, name );
    else
    if ( "BTComposite_Sequence" == className )
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SEQUENCE, name );
    else
    if ( "BTComposite_SimpleParallel" == className )
    {
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, name );
        node->SetParameter( "finishMode", "WaitForBackground" == StripEnum( props.GetString( "FinishMode" ) ) ? "delayed" : "immediate" );
    }
    else
        node = ConvertTask( className, name, properties );

    if ( node.IsNULL() )
    {
        const bool isComposite = GUCEF_NULL != properties.FindChild( "Children" ) || 0 == className.HasSubstr( "BTComposite_" );
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( isComposite ? BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE : BEHAVETREE::BTNODETYPE_EXTERNAL, name );
        node->SetClassName( className );
        CountExternal( className, nodeExport );

        CORE::CDataNode parameters( "parameters" );
        ReadExternalParameters( properties, NodeProperties, parameters );
        node->SetParameters( parameters );
    }

    m_nodesByExport[ nodeExport ] = node.GetPointer();
    ReadDecorators( *node, decorators, decoratorOps );
    ReadServices( *node, properties.FindChild( "Services" ) );
    if ( node->IsComposite() )
        ReadComposite( *node, properties, depth );

    m_path.pop_back();
    return node;
}

/*-------------------------------------------------------------------------*/

CUnrealBehaviorTreeReader::TNodePtr
CUnrealBehaviorTreeReader::ConvertTask( const CORE::CString& className, const CORE::CString& name, const CORE::CDataNode& properties )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    TNodePtr node;
    if ( "BTTask_Wait" == className )
    {
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, name );
        SetNumber( *node, "waitTime", props, "WaitTime", 5.0 );
        SetNumber( *node, "randomDeviation", props, "RandomDeviation", 0.0 );
    }
    else
    if ( "BTTask_MoveTo" == className || "BTTask_MoveDirectlyToward" == className )
    {
        const bool isDirect = "BTTask_MoveDirectlyToward" == className;
        const CORE::CString key = props.GetString( "BlackboardKey/SelectedKeyName" );
        if ( !key.IsNULLOrEmpty() && "None" != key )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( isDirect ? BEHAVETREE::BTNODETYPE_MOVE_DIRECTLY_TOWARD : BEHAVETREE::BTNODETYPE_MOVE_TO, name );
            node->SetParameter( "key", key );
            SetNumber( *node, "acceptableRadius", props, "AcceptableRadius", 5.0 );
            node->SetParameter( "allowStrafe", GetFlag( props, "bAllowStrafe", false ) );
            node->SetParameter( "reachTestIncludesAgentRadius", GetFlag( props, "bReachTestIncludesAgentRadius", true ) );
            node->SetParameter( "reachTestIncludesGoalRadius", GetFlag( props, "bReachTestIncludesGoalRadius", true ) );
            node->SetParameter( "trackMovingGoal", GetFlag( props, "bTrackMovingGoal", true ) );
            node->SetParameter( "projectGoalLocation", GetFlag( props, "bProjectGoalLocation", !isDirect ) );
            node->SetParameter( "usePathfinding", GetFlag( props, "bUsePathfinding", !isDirect ) );
            node->SetParameter( "allowPartialPath", GetFlag( props, "bAllowPartialPath", true ) );
            node->SetParameter( "observeBlackboardValue", GetFlag( props, "bObserveBlackboardValue", false ) );
            if ( props.Has( "ObservedBlackboardValueTolerance" ) )
                node->SetParameter( "observedValueTolerance", (Float32) props.GetDouble( "ObservedBlackboardValueTolerance", 0.0 ) );
            const CORE::CString filterClass = GetNameOfReference( properties.FindChild( "FilterClass" ) );
            if ( !filterClass.IsNULLOrEmpty() )
                node->SetParameter( "filterClass", filterClass );
        }
        else
            AddNote( "The task " + name + " of the class " + className + " names no blackboard key: it is kept as an external task" );
    }
    else
    if ( "BTTask_RunBehavior" == className || "BTTask_RunBehaviorDynamic" == className )
    {
        const bool isDynamic = "BTTask_RunBehaviorDynamic" == className;
        const CORE::CDataNode* asset = properties.FindChild( isDynamic ? "DefaultBehaviorAsset" : "BehaviorAsset" );
        const CORE::CString treeName = GetNameOfReference( asset );
        if ( !treeName.IsNULLOrEmpty() )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, name );
            node->SetParameter( "tree", treeName );
            const CORE::CString injectionTag = isDynamic ? GetTagName( props, "InjectionTag" ) : CORE::CString::Empty;
            if ( !injectionTag.IsNULLOrEmpty() )
            {
                node->SetParameter( "injectionTag", injectionTag );
                AddNote( "The task " + name + " runs the tree that the product sets for the tag " + injectionTag + ": the default tree " + treeName + " is used until it does" );
            }
            CORE::CString vfsPath;
            if ( !ResolvePackageOfReference( asset, vfsPath ) )
            {
                UInt32 localExport = 0;
                if ( !GetExportOfReference( asset, localExport ) )
                    AddNote( "The behavior tree " + treeName + " that the task " + name + " runs is not in the pack" );
            }
        }
        else
            AddNote( "The task " + name + " of the class " + className + " names no behavior tree: it is kept as an external task" );
    }
    else
    if ( "BTTask_WaitBlackboardTime" == className )
    {
        const CORE::CString key = props.GetString( "BlackboardKey/SelectedKeyName" );
        if ( !key.IsNULLOrEmpty() && "None" != key )
        {
            // a key that is not set waits no time
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, name );
            node->SetParameter( "waitTime", 0.0f );
            node->SetParameter( "waitTimeKey", key );
            SetNumber( *node, "randomDeviation", props, "RandomDeviation", 0.0 );
        }
        else
            AddNote( "The task " + name + " of the class " + className + " names no blackboard key: it is kept as an external task" );
    }
    else
    if ( "BTTask_FinishWithResult" == className )
    {
        const CORE::CString result = StripEnum( props.GetString( "Result" ) );
        if ( result.IsNULLOrEmpty() || "Succeeded" == result || "Failed" == result || "Aborted" == result )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, name );
            node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::FinishClass );
            node->SetParameter( "result", result.IsNULLOrEmpty() || "Succeeded" == result ? "succeeded" : "failed" );
        }
    }
    else
    if ( "BTTask_SetTagCooldown" == className )
    {
        const CORE::CString tag = GetTagName( props, "CooldownTag" );
        if ( !tag.IsNULLOrEmpty() )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_START_COOLDOWN, name );
            node->SetParameter( "tag", tag );
            SetNumber( *node, "seconds", props, "CooldownDuration", 5.0 );
            node->SetParameter( "addToExisting", GetFlag( props, "bAddToExistingDuration", false ) );
        }
    }
    else
    if ( "BTTask_RunEQSQuery" == className )
    {
        CORE::CDataNode parameters( "parameters" );
        if ( ReadQueryRequest( properties, parameters ) )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, name );
            node->SetClassName( BEHAVETREE::CBehaveEnvQueryTask::QueryClass );
            node->SetParameters( parameters );
        }
        else
            AddNote( "The task " + name + " of the class " + className + " names no environment query: it is kept as an external task" );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::ReadQueryRequest( const CORE::CDataNode& properties, CORE::CDataNode& parameters )
{GUCEF_TRACE;

    static const char* const runModes[][ 2 ] =
    {
        { "SingleResult", "singleBestItem" },
        { "RandomBest5Pct", "randomBest5Percent" },
        { "RandomBest25Pct", "randomBest25Percent" },
        { "AllMatching", "allMatching" }
    };

    // the packages of the first versions hold the query and its run mode in the node itself
    const CORE::CDataNode* request = properties.FindChild( "EQSRequest" );
    if ( GUCEF_NULL == request || GUCEF_NULL == request->FindChild( "QueryTemplate" ) )
        request = &properties;
    const CORE::CDataNode* reference = request->FindChild( "QueryTemplate" );
    const CORE::CString queryName = GetNameOfReference( reference );
    const CUnrealObjectProperties props( properties );
    const CUnrealObjectProperties requestProps( *request );
    if ( queryName.IsNULLOrEmpty() || requestProps.GetBool( "bUseBBKeyForQueryTemplate", false ) )
        return false;

    parameters.SetAttribute( "query", queryName );
    const CORE::CString keyName = props.GetString( "BlackboardKey/SelectedKeyName" );
    if ( !keyName.IsNULLOrEmpty() && "None" != keyName )
        parameters.SetAttribute( "key", keyName );
    CORE::CString runMode = StripEnum( requestProps.GetString( "RunMode" ) );
    if ( runMode.IsNULLOrEmpty() )
        runMode = runModes[ 0 ][ 0 ];
    for ( UInt32 i=0; i<4; ++i )
        if ( runMode == runModes[ i ][ 0 ] )
            parameters.SetAttribute( "runMode", CORE::CString( runModes[ i ][ 1 ] ) );
    if ( props.GetBool( "bUpdateBBOnFail", false ) )
        parameters.SetAttribute( "clearOnFailure", true );

    CORE::CDataNode numbers( "queryParameters" );
    CORE::CDataNode keys( "queryParameterKeys" );
    const CORE::CDataNode* config = request->FindChild( "QueryConfig" );
    if ( GUCEF_NULL != config )
        for ( const CORE::CDataNode* element = config->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        {
            const CUnrealObjectProperties parameter( *element );
            const CORE::CString name = parameter.GetString( "ParamName" );
            if ( name.IsNULLOrEmpty() || "None" == name )
                continue;
            numbers.SetAttribute( name, (Float32) parameter.GetDouble( "Value", 0.0 ) );
            const CORE::CString valueKey = parameter.GetString( "BBKey/SelectedKeyName" );
            if ( !valueKey.IsNULLOrEmpty() && "None" != valueKey )
                keys.SetAttribute( name, valueKey );
        }
    if ( numbers.AttributeBegin() != numbers.AttributeEnd() )
        parameters.AddChild( numbers );
    if ( keys.AttributeBegin() != keys.AttributeEnd() )
        parameters.AddChild( keys );

    CORE::CString vfsPath;
    UInt32 localExport = 0;
    if ( !ResolvePackageOfReference( reference, vfsPath ) && !GetExportOfReference( reference, localExport ) )
        AddNote( "The environment query " + queryName + " that the tree runs is not in the pack" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadExternalParameters( const CORE::CDataNode& properties, const char* const* skipped, CORE::CDataNode& parameters )
{GUCEF_TRACE;

    CORE::CDataNode filtered( "root" );
    for ( const CORE::CDataNode* property = properties.GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
        if ( !IsListed( skipped, property->GetName() ) )
            filtered.AddChild( *property );
    if ( 0 == filtered.GetNrOfDirectChildNodes() )
        return;
    CORE::CDataNode exported( "properties" );
    m_exporter.ExportProperties( filtered, exported );
    FlattenParameters( exported, parameters );
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadComposite( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode& properties, UInt32 depth )
{GUCEF_TRACE;

    const CORE::CDataNode* children = properties.FindChild( "Children" );
    if ( GUCEF_NULL == children )
        return;
    for ( const CORE::CDataNode* link = children->GetFirstChild(); GUCEF_NULL != link; link = link->GetNext() )
    {
        const CORE::CDataNode* target = link->FindChild( "ChildComposite" );
        if ( GUCEF_NULL == target || 0 == target->GetValue().AsInt32( 0 ) )
            target = link->FindChild( "ChildTask" );
        if ( GUCEF_NULL == target || 0 == target->GetValue().AsInt32( 0 ) )
            continue;
        TNodePtr child = ReadNode( target, link->FindChild( "Decorators" ), link->FindChild( "DecoratorOps" ), depth + 1 );
        if ( !child.IsNULL() )
            node.AddChild( child );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::ReadDecorators( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode* decorators, const CORE::CDataNode* decoratorOps )
{GUCEF_TRACE;

    bool isComplete = true;
    if ( GUCEF_NULL != decorators )
        for ( const CORE::CDataNode* reference = decorators->GetFirstChild(); GUCEF_NULL != reference; reference = reference->GetNext() )
        {
            BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
            if ( ReadDecorator( reference, decorator ) )
                node.AddDecorator( decorator );
            else
                isComplete = false;
        }

    if ( GUCEF_NULL == decoratorOps || 0 == decoratorOps->GetNrOfDirectChildNodes() )
        return isComplete;
    if ( !isComplete )
    {
        AddNote( "A decorator of the node " + node.GetName() + " cannot be read: the operations that combine its decorators are left out, all of them have to hold" );
        return false;
    }
    for ( const CORE::CDataNode* element = decoratorOps->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        const CUnrealObjectProperties props( *element );
        const CORE::CString operation = StripEnum( props.GetString( "Operation" ) );
        const UInt32 number = (UInt32) props.GetInt32( props.Has( "Number" ) ? "Number" : "NumOperands", 0 );
        if ( "Test" == operation )
            node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, number ) );
        else
        if ( "And" == operation )
            node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_AND, number ) );
        else
        if ( "Or" == operation )
            node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_OR, number ) );
        else
        if ( "Not" == operation )
            node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_NOT, number ) );
        else
            AddNote( "A decorator operation of the node " + node.GetName() + " is none of test, and, or, not: it is left out" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadBlackboardCondition( const CORE::CString& /* className */, const CORE::CDataNode& properties, BEHAVETREE::CBehaviorTreeDecoratorDefinition& decorator )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    CORE::CString keyName = props.GetString( "BlackboardKey/SelectedKeyName" );
    if ( "None" == keyName )
        keyName = CORE::CString::Empty;

    // the operation that applies depends on the type of the key: basic for objects, classes, vectors, rotators and bools,
    // arithmetic for integers, floats and enumerations, text for strings and names
    BEHAVETREE::TBlackboardKeyType keyType = BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT;
    bool isKeyTypeKnown = FindKeyType( keyName, keyType ) || GetKeyTypeOfSelector( properties, keyType );
    enum { Basic, Arithmetic, Text } group = Basic;
    if ( isKeyTypeKnown )
    {
        if ( BEHAVETREE::BLACKBOARDKEYTYPE_INT == keyType || BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT == keyType || BEHAVETREE::BLACKBOARDKEYTYPE_ENUM == keyType )
            group = Arithmetic;
        else
        if ( BEHAVETREE::BLACKBOARDKEYTYPE_STRING == keyType || BEHAVETREE::BLACKBOARDKEYTYPE_NAME == keyType )
            group = Text;
    }
    else
    {
        if ( props.Has( "TextOperation" ) || props.Has( "StringValue" ) )
            group = Text;
        else
        if ( props.Has( "ArithmeticOperation" ) || props.Has( "IntValue" ) || props.Has( "FloatValue" ) )
            group = Arithmetic;
        AddNote( "The type of the blackboard key " + keyName + " is not known: the operation of its decorator is taken from the properties that the decorator stores" );
    }

    BEHAVETREE::TBlackboardOperation operation = BEHAVETREE::BLACKBOARDOPERATION_SET;
    if ( Basic == group )
        operation = "NotSet" == StripEnum( props.GetString( "BasicOperation" ) ) ? BEHAVETREE::BLACKBOARDOPERATION_NOT_SET : BEHAVETREE::BLACKBOARDOPERATION_SET;
    else
    if ( Arithmetic == group )
    {
        const CORE::CString text = StripEnum( props.GetString( "ArithmeticOperation" ) );
        operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
        if ( "NotEqual" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL;
        else if ( "Less" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_LESS;
        else if ( "LessOrEqual" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_LESS_OR_EQUAL;
        else if ( "Greater" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_GREATER;
        else if ( "GreaterOrEqual" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL;
    }
    else
    {
        const CORE::CString text = StripEnum( props.GetString( "TextOperation" ) );
        operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
        if ( "NotEqual" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL;
        else if ( "Contain" == text || "Contains" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_CONTAINS;
        else if ( "NotContain" == text || "NotContains" == text ) operation = BEHAVETREE::BLACKBOARDOPERATION_NOT_CONTAINS;
    }

    BEHAVETREE::CBlackboardCondition condition( keyName, operation );
    condition.SetIntValue( props.GetInt32( "IntValue", 0 ) );
    condition.SetFloatValue( (Float32) props.GetDouble( "FloatValue", 0.0 ) );
    condition.SetStringValue( props.GetString( "StringValue" ) );
    decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
    decorator.SetCondition( condition );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::ConvertDecorator( const CORE::CString& className, const CORE::CDataNode& properties, BEHAVETREE::CBehaviorTreeDecoratorDefinition& decorator )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    if ( "BTDecorator_CompareBBEntries" == className )
    {
        const CORE::CString first = props.GetString( "BlackboardKeyA/SelectedKeyName" );
        const CORE::CString second = props.GetString( "BlackboardKeyB/SelectedKeyName" );
        if ( first.IsNULLOrEmpty() || second.IsNULLOrEmpty() || "None" == first || "None" == second )
            return false;
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
        decorator.SetClassName( BEHAVETREE::CBehaveBuiltInTasks::CompareKeysClass );
        decorator.SetParameter( "key", first );
        decorator.SetParameter( "otherKey", second );
        decorator.SetParameter( "operation", "NotEqual" == StripEnum( props.GetString( "Operator" ) ) ? "notEqual" : "equal" );
        return true;
    }
    if ( "BTDecorator_Cooldown" == className )
    {
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        SetNumber( decorator, "seconds", props, "CoolDownTime", 5.0 );
        return true;
    }
    if ( "BTDecorator_TagCooldown" == className )
    {
        const CORE::CString tag = GetTagName( props, "CooldownTag" );
        if ( tag.IsNULLOrEmpty() )
            return false;
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        decorator.SetParameter( "tag", tag );
        SetNumber( decorator, "seconds", props, "CooldownDuration", 5.0 );
        decorator.SetParameter( "addToExisting", GetFlag( props, "bAddToExistingDuration", false ) );
        decorator.SetParameter( "startsCooldown", GetFlag( props, "bActivatesCooldown", true ) );
        return true;
    }

    // the classes below are no conditions: they observe nothing
    if ( "BTDecorator_Loop" == className )
    {
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        if ( GetFlag( props, "bInfiniteLoop", false ) )
        {
            CORE::CString keyName;
            const Float32 timeout = (Float32) GetNumber( props, "InfiniteLoopTimeoutTime", -1.0, keyName );
            if ( timeout > 0.0f )
                decorator.SetParameter( "timeLimit", timeout );
            if ( !keyName.IsNULLOrEmpty() )
                decorator.SetParameter( "timeLimitKey", keyName );
        }
        else
            SetNumber( decorator, "count", props, "NumLoops", 3.0 );
    }
    else
    if ( "BTDecorator_ConditionalLoop" == className )
    {
        ReadBlackboardCondition( className, properties, decorator );
        if ( decorator.GetCondition().GetKeyName().IsNULLOrEmpty() )
        {
            decorator.SetCondition( BEHAVETREE::CBlackboardCondition() );
            return false;
        }
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_REPEAT );
    }
    else
    if ( "BTDecorator_TimeLimit" == className )
    {
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        SetNumber( decorator, "seconds", props, "TimeLimit", 5.0 );
    }
    else
    if ( "BTDecorator_ForceSuccess" == className )
    {
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT );
        decorator.SetParameter( "result", "succeeded" );
    }
    else
        return false;
    decorator.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_NONE );
    decorator.SetObserverNotify( BEHAVETREE::BTOBSERVERNOTIFY_ON_RESULT_CHANGE );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorTreeReader::ReadDecorator( const CORE::CDataNode* reference, BEHAVETREE::CBehaviorTreeDecoratorDefinition& decorator )
{GUCEF_TRACE;

    UInt32 decoratorExport = 0;
    CORE::CString className;
    CORE::CDataNode properties( "root" );
    if ( !ReadReferencedExport( reference, decoratorExport, className, properties ) )
    {
        AddNote( "A decorator of the tree cannot be read" + ( GetError().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + GetError() ) );
        return false;
    }
    ++m_decoratorCount;
    ++m_classCounts[ className ];

    const CUnrealObjectProperties props( properties );
    CORE::CString name = props.GetString( "NodeName" );
    if ( "None" == name )
        name = CORE::CString::Empty;
    decorator.SetName( name );
    decorator.SetConditionInverted( props.GetBool( "bInverseCondition", false ) );

    const CORE::CString abortMode = StripEnum( props.GetString( "FlowAbortMode" ) );
    if ( "LowerPriority" == abortMode )
        decorator.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_LOWER_PRIORITY );
    else
    if ( "Self" == abortMode )
        decorator.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_SELF );
    else
    if ( "Both" == abortMode )
        decorator.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_BOTH );
    else
        decorator.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_NONE );
    decorator.SetObserverNotify( StripEnum( props.GetString( "NotifyObserver" ) ).HasSubstr( "Value", false ) >= 0 ? BEHAVETREE::BTOBSERVERNOTIFY_ON_VALUE_CHANGE : BEHAVETREE::BTOBSERVERNOTIFY_ON_RESULT_CHANGE );

    if ( "BTDecorator_Blackboard" == className )
    {
        ReadBlackboardCondition( className, properties, decorator );
        if ( decorator.GetCondition().GetKeyName().IsNULLOrEmpty() )
        {
            AddNote( "A decorator of the class " + className + " names no blackboard key: it is kept as an external decorator" );
            decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
        }
    }
    else
    if ( ConvertDecorator( className, properties, decorator ) )
        return true;
    else
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );

    if ( BEHAVETREE::BTDECORATORTYPE_EXTERNAL == decorator.GetDecoratorType() )
    {
        decorator.SetClassName( className );
        CountExternal( className, decoratorExport );
        CORE::CDataNode parameters( "parameters" );
        ReadExternalParameters( properties, DecoratorProperties, parameters );
        decorator.SetParameters( parameters );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealBehaviorTreeReader::ReadGraphComments( const CORE::CDataNode& graphNode, UInt32 depth )
{GUCEF_TRACE;

    static const char* const attached[] = { "Decorators", "Services", GUCEF_NULL };

    CORE::CString text = CUnrealObjectProperties( graphNode ).GetString( "NodeComment" );
    for ( UInt32 a=0; depth < 4 && GUCEF_NULL != attached[ a ]; ++a )
    {
        const CORE::CDataNode* list = graphNode.FindChild( attached[ a ] );
        if ( GUCEF_NULL == list )
            continue;
        for ( const CORE::CDataNode* reference = list->GetFirstChild(); GUCEF_NULL != reference; reference = reference->GetNext() )
        {
            UInt32 subExport = 0;
            CORE::CString className;
            CORE::CDataNode subNode( "root" );
            if ( !ReadReferencedExport( reference, subExport, className, subNode ) )
                continue;
            const CORE::CString subText = ReadGraphComments( subNode, depth + 1 );
            if ( subText.IsNULLOrEmpty() )
                continue;
            UInt32 instanceExport = 0;
            const CORE::CString instanceClass = GetExportOfReference( subNode.FindChild( "NodeInstance" ), instanceExport ) ? GetPackage().GetClassName( GetPackage().GetExports()[ instanceExport ] ) : className;
            text += ( text.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "\n" ) ) + instanceClass + ": " + subText;
        }
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadGraph( const CORE::CDataNode* reference, const BEHAVETREE::CBehaviorTreeDefinition& tree )
{GUCEF_TRACE;

    m_viewData = BEHAVETREE::CBehaveViewData();
    m_viewData.SetTreeName( tree.GetName() );
    UInt32 graphExport = 0;
    CORE::CString graphClass;
    CORE::CDataNode graph( "root" );
    if ( !ReadReferencedExport( reference, graphExport, graphClass, graph ) )
        return;
    const CORE::CDataNode* graphNodes = graph.FindChild( "Nodes" );
    if ( GUCEF_NULL == graphNodes )
        return;

    BEHAVETREE::CBehaveViewData::TPlaceMap places;
    BEHAVETREE::CBehaveViewData::TTextMap texts;
    typedef GUCEF::map< UInt32, BEHAVETREE::CBehaveViewNode > TPlaceByExportMap;
    TPlaceByExportMap unconnected;
    for ( const CORE::CDataNode* nodeReference = graphNodes->GetFirstChild(); GUCEF_NULL != nodeReference; nodeReference = nodeReference->GetNext() )
    {
        UInt32 graphNodeExport = 0;
        CORE::CString graphNodeClass;
        CORE::CDataNode graphNode( "root" );
        if ( !ReadReferencedExport( nodeReference, graphNodeExport, graphNodeClass, graphNode ) )
            continue;
        const CUnrealObjectProperties props( graphNode );
        const Float32 x = (Float32) props.GetInt32( "NodePosX", 0 );
        const Float32 y = (Float32) props.GetInt32( "NodePosY", 0 );
        if ( "EdGraphNode_Comment" == graphNodeClass )
        {
            BEHAVETREE::CBehaveViewNote note;
            note.SetText( props.GetString( "NodeComment" ) );
            note.SetX( x );
            note.SetY( y );
            note.SetWidth( (Float32) props.GetInt32( "NodeWidth", 400 ) );
            note.SetHeight( (Float32) props.GetInt32( "NodeHeight", 100 ) );
            m_viewData.AddNote( note );
            continue;
        }
        UInt32 instanceExport = 0;
        if ( !GetExportOfReference( graphNode.FindChild( "NodeInstance" ), instanceExport ) )
            continue;
        BEHAVETREE::CBehaveViewNode place;
        place.SetX( x );
        place.SetY( y );
        TNodeByExportMap::const_iterator node = m_nodesByExport.find( instanceExport );
        if ( node == m_nodesByExport.end() )
        {
            unconnected[ instanceExport ] = place;
            continue;
        }
        places[ (*node).second ] = place;
        const CORE::CString text = ReadGraphComments( graphNode, 0 );
        if ( !text.IsNULLOrEmpty() )
            texts[ (*node).second ] = text;
    }
    m_viewData.AddFromTree( tree.GetRoot(), places, texts );

    // the nodes that are not connected do not count as nodes of the tree
    const TClassCountMap classCounts = m_classCounts;
    const TClassCountMap externalClassCounts = m_externalClassCounts;
    const UInt32 nodeCount = m_nodeCount;
    const UInt32 decoratorCount = m_decoratorCount;
    const UInt32 serviceCount = m_serviceCount;
    for ( UInt32 pass=0; pass<2; ++pass )
        for ( TPlaceByExportMap::const_iterator i = unconnected.begin(); i != unconnected.end(); ++i )
        {
            // the ones with children first: they bring the nodes below them along
            CORE::CDataNode properties( "root" );
            if ( m_nodesByExport.find( (*i).first ) != m_nodesByExport.end() ||
                 !ReadProperties( (*i).first, GetPackage().GetClassName( GetPackage().GetExports()[ (*i).first ] ), properties ) ||
                 ( 0 == pass && GUCEF_NULL == properties.FindChild( "Children" ) ) )
                continue;
            CORE::CDataNode instance( "NodeInstance" );
            instance.SetValue( (Int32) (*i).first + 1 );
            TNodePtr node = ReadNode( &instance, GUCEF_NULL, GUCEF_NULL, 0 );
            CORE::CString problem;
            if ( !node.IsNULL() && node->Validate( problem ) )
                m_viewData.AddParkedNode( BEHAVETREE::CBehaveViewParkedNode( node, (*i).second.GetX(), (*i).second.GetY() ) );
        }
    m_classCounts = classCounts;
    m_externalClassCounts = externalClassCounts;
    m_nodeCount = nodeCount;
    m_decoratorCount = decoratorCount;
    m_serviceCount = serviceCount;
}

/*-------------------------------------------------------------------------*/

void
CUnrealBehaviorTreeReader::ReadServices( BEHAVETREE::CBehaviorTreeNodeDefinition& node, const CORE::CDataNode* services )
{GUCEF_TRACE;

    if ( GUCEF_NULL == services )
        return;
    for ( const CORE::CDataNode* reference = services->GetFirstChild(); GUCEF_NULL != reference; reference = reference->GetNext() )
    {
        UInt32 serviceExport = 0;
        CORE::CString className;
        CORE::CDataNode properties( "root" );
        if ( !ReadReferencedExport( reference, serviceExport, className, properties ) )
        {
            AddNote( "A service of the node " + node.GetName() + " cannot be read" + ( GetError().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + GetError() ) );
            continue;
        }
        ++m_serviceCount;
        ++m_classCounts[ className ];

        const CUnrealObjectProperties props( properties );
        BEHAVETREE::CBehaviorTreeServiceDefinition service;
        CORE::CDataNode parameters( "parameters" );
        if ( "BTService_RunEQS" == className && ReadQueryRequest( properties, parameters ) )
            service.SetClassName( BEHAVETREE::CBehaveEnvQueryTask::QueryClass );
        else
        {
            service.SetClassName( className );
            CountExternal( className, serviceExport );
            ReadExternalParameters( properties, ServiceProperties, parameters );
        }
        CORE::CString name = props.GetString( "NodeName" );
        service.SetName( "None" == name ? CORE::CString::Empty : name );
        service.SetInterval( (Float32) props.GetDouble( "Interval", ServiceDefaultInterval ) );
        service.SetRandomDeviation( (Float32) props.GetDouble( "RandomDeviation", ServiceDefaultDeviation ) );
        service.SetParameters( parameters );
        node.AddService( service );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
