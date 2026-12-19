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
const char* const NodeProperties[] = { "NodeName", "Services", "Children", "BTGraph", "bCreateNodeInstance", GUCEF_NULL };
const char* const DecoratorProperties[] = { "NodeName", "FlowAbortMode", "bInverseCondition", "NotifyObserver", "CachedDescription", "bCreateNodeInstance", GUCEF_NULL };
const char* const ServiceProperties[] = { "NodeName", "Interval", "RandomDeviation", "bCreateNodeInstance", GUCEF_NULL };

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

void
CUnrealBehaviorTreeReader::CountExternal( const CORE::CString& className )
{GUCEF_TRACE;

    ++m_externalClassCounts[ className ];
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
    if ( "BTTask_Wait" == className )
    {
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, name );
        node->SetParameter( "waitTime", (Float32) props.GetDouble( "WaitTime", 5.0 ) );
        node->SetParameter( "randomDeviation", (Float32) props.GetDouble( "RandomDeviation", 0.0 ) );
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
            node->SetParameter( "acceptableRadius", (Float32) props.GetDouble( "AcceptableRadius", 5.0 ) );
            node->SetParameter( "allowStrafe", props.GetBool( "bAllowStrafe", false ) );
            node->SetParameter( "reachTestIncludesAgentRadius", props.GetBool( "bReachTestIncludesAgentRadius", true ) );
            node->SetParameter( "reachTestIncludesGoalRadius", props.GetBool( "bReachTestIncludesGoalRadius", true ) );
            node->SetParameter( "trackMovingGoal", props.GetBool( "bTrackMovingGoal", true ) );
            node->SetParameter( "projectGoalLocation", props.GetBool( "bProjectGoalLocation", !isDirect ) );
            node->SetParameter( "usePathfinding", props.GetBool( "bUsePathfinding", !isDirect ) );
            node->SetParameter( "allowPartialPath", props.GetBool( "bAllowPartialPath", true ) );
            node->SetParameter( "observeBlackboardValue", props.GetBool( "bObserveBlackboardValue", false ) );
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
    if ( "BTTask_RunBehavior" == className )
    {
        const CORE::CDataNode* asset = properties.FindChild( "BehaviorAsset" );
        const CORE::CString treeName = GetNameOfReference( asset );
        if ( !treeName.IsNULLOrEmpty() )
        {
            node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, name );
            node->SetParameter( "tree", treeName );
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

    if ( node.IsNULL() )
    {
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, name );
        node->SetClassName( className );
        CountExternal( className );
        if ( properties.FindChild( "Children" ) != GUCEF_NULL )
            AddNote( "The class " + className + " is a composite that is not converted: it is kept as an external node without its children" );

        CORE::CDataNode parameters( "parameters" );
        ReadExternalParameters( properties, NodeProperties, parameters );
        node->SetParameters( parameters );
    }

    ReadDecorators( *node, decorators, decoratorOps );
    ReadServices( *node, properties.FindChild( "Services" ) );
    if ( node->IsComposite() )
        ReadComposite( *node, properties, depth );

    m_path.pop_back();
    return node;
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
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );

    if ( BEHAVETREE::BTDECORATORTYPE_EXTERNAL == decorator.GetDecoratorType() )
    {
        decorator.SetClassName( className );
        CountExternal( className );
        CORE::CDataNode parameters( "parameters" );
        ReadExternalParameters( properties, DecoratorProperties, parameters );
        decorator.SetParameters( parameters );
    }
    return true;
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
        CountExternal( className );

        const CUnrealObjectProperties props( properties );
        BEHAVETREE::CBehaviorTreeServiceDefinition service;
        service.SetClassName( className );
        CORE::CString name = props.GetString( "NodeName" );
        service.SetName( "None" == name ? CORE::CString::Empty : name );
        service.SetInterval( (Float32) props.GetDouble( "Interval", ServiceDefaultInterval ) );
        service.SetRandomDeviation( (Float32) props.GetDouble( "RandomDeviation", ServiceDefaultDeviation ) );

        CORE::CDataNode parameters( "parameters" );
        ReadExternalParameters( properties, ServiceProperties, parameters );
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
