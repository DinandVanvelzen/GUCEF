/*
 *  assetpluginGODOT: behavior trees of the LimboAI addon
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#include "assetpluginGODOT_CGodotVariant.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H ? */

#include "assetpluginGODOT_CGodotLimboReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ConditionRole = "BTCondition";

/*-------------------------------------------------------------------------*/

/** The names that GDScript has for the numbers of the types of a value */
CORE::CString
GetTypeName( const Int64 type )
{GUCEF_TRACE;

    static const char* const names[] =
    {
        "Variant", "bool", "int", "float", "String", "Vector2", "Vector2i", "Rect2", "Rect2i", "Vector3", "Vector3i", "Transform2D", "Vector4", "Vector4i", "Plane", "Quaternion", "AABB", "Basis",
        "Transform3D", "Projection", "Color", "StringName", "NodePath", "RID", "Object", "Callable", "Signal", "Dictionary", "Array"
    };
    return type >= 0 && type < (Int64) ( sizeof( names ) / sizeof( names[ 0 ] ) ) ? names[ type ] : "Variant";
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

const char* const CGodotLimboReader::TreeType = "BehaviorTree";

/*-------------------------------------------------------------------------*/

CGodotLimboReader::CGodotLimboReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result )
    : CGodotBehaviorReader( work, result )
    , m_document( work.document )
    , m_readCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotLimboReader::~CGodotLimboReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CGodotLimboReader::FindSubSection( const CORE::CDataNode& section, const CORE::CString& property ) const
{GUCEF_TRACE;

    CORE::CString kind, id;
    if ( !CGodotVariant::GetReference( CGodotVariant::FindProperty( section, property ), kind, id ) || "SubResource" != kind )
        return GUCEF_NULL;
    return m_document.FindSubResource( id );
}

/*-------------------------------------------------------------------------*/

void
CGodotLimboReader::ReadPlan( const CORE::CDataNode* plan )
{GUCEF_TRACE;

    // var/<name>/name, type, value, hint, hint_string
    const CORE::CDataNode* properties = GUCEF_NULL == plan ? GUCEF_NULL : plan->FindChild( "properties" );
    for ( const CORE::CDataNode* property = GUCEF_NULL == properties ? GUCEF_NULL : properties->GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
    {
        const CORE::CString& path = property->GetName();
        if ( !path.StartsWith( "var/" ) || !path.EndsWith( "/name" ) )
            continue;
        const CORE::CString prefix = path.SubstrFromRange( 0, path.Length() - 4 );
        const CORE::CString name = CGodotVariant::GetString( property );
        const CORE::CDataNode* value = CGodotVariant::FindProperty( *plan, prefix + "value" );
        const CORE::CString typeName = GetTypeName( CGodotVariant::GetInteger( CGodotVariant::FindProperty( *plan, prefix + "type" ), 0 ) );
        CORE::CVariant initialValue;
        if ( GUCEF_NULL != value )
        {
            const BEHAVETREE::CBehaveSourceField field = MakeField( m_document, name, *value, 0 );
            if ( field.HasValue() )
                initialValue = field.GetValue();
        }
        const BEHAVETREE::CBlackboardKeyDefinition key = MakeKey( name, typeName, initialValue );
        GetResult().AddKey( key );
        if ( GUCEF_NULL != value && "null" != CGodotVariant::GetType( value ) && key.GetInitialValue().IsNULLOrEmpty() && !initialValue.AsString().IsNULLOrEmpty() )
            GetResult().AddNote( "The value that the variable " + name + " of the type " + typeName + " starts with is not kept: the product sets the key" );
        const CORE::CDataNode* binding = CGodotVariant::FindProperty( *plan, prefix + "property_binding" );
        if ( GUCEF_NULL != binding && !CGodotVariant::GetString( binding ).IsNULLOrEmpty() )
            GetResult().AddNote( "The variable " + name + " is bound to the property " + CGodotVariant::GetString( binding ) + ": the product keeps the key up to date" );
    }
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CGodotLimboReader::ReadParameter( const CORE::CString& name, const CORE::CDataNode& value )
{GUCEF_TRACE;

    CORE::CString kind, id;
    if ( !CGodotVariant::GetReference( &value, kind, id ) || "SubResource" != kind )
        return MakeField( m_document, name, value, 0 );
    const CORE::CDataNode* section = m_document.FindSubResource( id );
    const CORE::CString type = GUCEF_NULL == section ? CORE::CString::Empty : section->GetAttributeValue( "type" ).AsString();
    if ( !type.StartsWith( "BB" ) )
        return MakeField( m_document, name, value, 0 );

    // a value or the name of a variable
    const CORE::CDataNode* saved = CGodotVariant::FindProperty( *section, "saved_value" );
    BEHAVETREE::CBehaveSourceField field( name, type, CORE::CVariant() );
    if ( 0 != CGodotVariant::GetInteger( CGodotVariant::FindProperty( *section, "value_source" ), 0 ) )
        field.SetKeyName( CGodotVariant::GetString( CGodotVariant::FindProperty( *section, "variable" ) ) );
    else if ( GUCEF_NULL != saved )
        field = MakeField( m_document, name, *saved, 0 );
    return field;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CGodotLimboReader::ReadTask( const CORE::CDataNode& value, const UInt32 depth )
{GUCEF_TRACE;

    CORE::CString kind, id;
    if ( depth > MaxDepth || ++m_readCount > MaxNodeCount || !CGodotVariant::GetReference( &value, kind, id ) )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();
    if ( "ExtResource" == kind )
    {
        // a task that has a file of its own
        CORE::CString type, path, assetPath;
        FindResource( m_document, id, type, path, assetPath );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr external = BEHAVETREE::CBehaveSourceNode::Make( type.IsNULLOrEmpty() ? CORE::CString( "BTTask" ) : type, ASSETCONVERTER::CVfsPaths::StemOf( path ) );
        external->SetField( BEHAVETREE::CBehaveSourceField( "resource", type, CORE::CVariant( path ) ) );
        GetResult().AddNote( "The task " + path + " is a file of its own: it is kept as an external node that names the file" );
        return external;
    }
    const CORE::CDataNode* section = m_document.FindSubResource( id );
    if ( GUCEF_NULL == section )
        return BEHAVETREE::TBehaveSourceNodeNoLockPtr();

    const CORE::CString type = section->GetAttributeValue( "type" ).AsString();
    CORE::CString className = type;
    const CScript* script = GetScript( m_document, *section );
    if ( GUCEF_NULL != script )
    {
        className = script->className;
        AddClassScript( className, *script );
    }
    const CORE::CString customName = CGodotVariant::GetString( CGodotVariant::FindProperty( *section, "custom_name" ) );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr task = BEHAVETREE::CBehaveSourceNode::Make( className, customName.IsNULLOrEmpty() ? ( GUCEF_NULL == script && type.StartsWith( "BT" ) && type.Length() > 2 ? type.SubstrFromRange( 2, type.Length() ) : className ) : customName );
    if ( GUCEF_NULL != script )
    {
        task->SetField( BEHAVETREE::CBehaveSourceField( "script", "Script", CORE::CVariant( script->path ) ) );
    }
    const CORE::CDataNode* properties = section->FindChild( "properties" );
    for ( const CORE::CDataNode* property = GUCEF_NULL == properties ? GUCEF_NULL : properties->GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
    {
        const CORE::CString& name = property->GetName();
        if ( "children" == name )
        {
            for ( const CORE::CDataNode* item = property->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
            {
                const BEHAVETREE::TBehaveSourceNodeNoLockPtr child = ReadTask( *item, depth + 1 );
                if ( child.IsNULL() )
                {
                    GetResult().AddNote( "A child of the task " + task->GetName() + " cannot be read: it is left out" );
                    continue;
                }
                if ( "BTComment" == child->GetClassName() )
                {
                    task->SetComment( task->GetComment().IsNULLOrEmpty() ? child->GetName() : task->GetComment() + "\n" + child->GetName() );
                    continue;
                }
                CORE::CString childKind, childId;
                CGodotVariant::GetReference( item, childKind, childId );
                const CORE::CDataNode* childSection = m_document.FindSubResource( childId );
                if ( GUCEF_NULL != childSection )
                    SetChildWeight( child, (Float32) CGodotVariant::GetNumber( CGodotVariant::FindProperty( *childSection, "metadata/_weight_" ), 1.0 ) );
                task->AddChild( child );
            }
        }
        else if ( "subtree" == name && "BTSubtree" == type )
        {
            CORE::CString treeKind, treeId;
            if ( !CGodotVariant::GetReference( property, treeKind, treeId ) )
                continue;
            const CORE::CDataNode* tree = "SubResource" == treeKind ? m_document.FindSubResource( treeId ) : GUCEF_NULL;
            if ( GUCEF_NULL != tree )
            {
                // a tree inside the file runs in place
                ReadPlan( FindSubSection( *tree, "blackboard_plan" ) );
                const CORE::CDataNode* root = CGodotVariant::FindProperty( *tree, "root_task" );
                if ( GUCEF_NULL != root )
                    task->AddChild( ReadTask( *root, depth + 1 ) );
                continue;
            }
            CORE::CString treeType, path, assetPath;
            if ( !FindResource( m_document, treeId, treeType, path, assetPath ) )
                GetResult().AddNote( "The task " + task->GetName() + " runs the tree " + path + ", which is not in the pack" );
            task->SetField( BEHAVETREE::CBehaveSourceField( name, treeType, CORE::CVariant( ASSETCONVERTER::CVfsPaths::StemOf( path ) ) ) );
        }
        else if ( "blackboard_plan" == name && ( "BTSubtree" == type || "BTNewScope" == type ) )
        {
            ReadPlan( FindSubSection( *section, name ) );
            GetResult().AddNote( "The task " + task->GetName() + " has variables of its own scope: they are keys of the blackboard of the tree" );
        }
        else if ( "script" != name && "custom_name" != name && "resource_name" != name && !name.StartsWith( "metadata/" ) )
            task->SetField( ReadParameter( name, *property ) );
    }
    // the base class of a task of the project tells what it is: a composite, a decorator, an action or a condition
    if ( GUCEF_NULL != script )
        task->SetField( BEHAVETREE::CBehaveSourceField( "baseType", "String", CORE::CVariant( type ) ) );
    return task;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaviorTreeDecoratorDefinition
CGodotLimboReader::ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    static const BEHAVETREE::TBlackboardOperation operations[] =
    {
        BEHAVETREE::BLACKBOARDOPERATION_EQUAL, BEHAVETREE::BLACKBOARDOPERATION_LESS, BEHAVETREE::BLACKBOARDOPERATION_LESS_OR_EQUAL,
        BEHAVETREE::BLACKBOARDOPERATION_GREATER, BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL, BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL
    };
    BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
    const Int32 check = source.GetInteger( "check_type", 0 );
    if ( "BTCheckVar" == source.GetClassName() && check >= 0 && check < 6 )
    {
        const CORE::CString key = source.GetText( "variable" );
        EnsureKey( key, source, "value" );
        if ( GetResult().MakeComparison( key, operations[ check ], source, "value", decorator ) )
            return decorator;
    }
    return GetResult().MakeExternalDecorator( source );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotLimboReader::ConvertSetVariable( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    // 0 sets the value, 1 adds it, 2 subtracts it; the others have no task of their own
    const CORE::CString key = source.GetText( "variable" );
    const Int32 operation = source.GetInteger( "operation", 0 );
    EnsureKey( key, source, "value" );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( 0 == operation )
        node = GetResult().MakeSetValue( key, source, "value" );
    const BEHAVETREE::CBehaveSourceField* value = source.FindField( "value" );
    const BEHAVETREE::CBlackboardKeyDefinition* definition = GetResult().GetBlackboard().FindKey( key );
    const bool isNumber = GUCEF_NULL != definition && ( BEHAVETREE::BLACKBOARDKEYTYPE_INT == definition->GetKeyType() || BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT == definition->GetKeyType() );
    if ( ( 1 == operation || 2 == operation ) && isNumber && GUCEF_NULL != value && value->HasValue() && value->GetKeyName().IsNULLOrEmpty() )
    {
        const Float32 amount = source.GetNumber( "value", 0.0f );
        node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::AddToNumberClass );
        node->SetParameter( "key", key );
        node->SetParameter( "amount", 1 == operation ? amount : -amount );
    }
    return node.IsNULL() ? MakeExternalNode( source ) : node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotLimboReader::ConvertTrigger( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    // succeeds when the variable is true and makes it false
    const CORE::CString key = source.GetText( "variable" );
    BEHAVETREE::CBehaveSourceNode values;
    values.SetName( source.GetName() );
    values.SetComment( source.GetComment() );
    values.SetField( BEHAVETREE::CBehaveSourceField( "raised", "bool", CORE::CVariant( true ) ) );
    values.SetField( BEHAVETREE::CBehaveSourceField( "cleared", "bool", CORE::CVariant( false ) ) );
    EnsureKey( key, values, "raised" );
    const BEHAVETREE::CBlackboardKeyDefinition* definition = GetResult().GetBlackboard().FindKey( key );
    BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
    if ( GUCEF_NULL == definition || BEHAVETREE::BLACKBOARDKEYTYPE_BOOL != definition->GetKeyType() || !GetResult().MakeComparison( key, BEHAVETREE::BLACKBOARDOPERATION_EQUAL, values, "raised", test ) )
        return MakeExternalNode( source );
    test.SetName( source.GetName() );
    return BEHAVETREE::CBehaveTreeImport::Guard( GetResult().MakeSetValue( key, values, "cleared" ), TDecoratorVector( 1, test ), true, false );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotLimboReader::ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    if ( "BTAlwaysSucceed" == type )
        return MakeDecorated( source, MakeForceResult( true ) );
    if ( "BTAlwaysFail" == type )
        return MakeDecorated( source, MakeForceResult( false ) );
    if ( "BTInvert" == type )
        return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
    if ( "BTDelay" == type )
        return MakeDelayed( source, "seconds", 1.0f );
    if ( "BTRepeatUntilSuccess" == type )
        return MakeRunUntil( source, true );
    if ( "BTRepeatUntilFailure" == type )
        return MakeRunUntil( source, false );
    if ( "BTNewScope" == type )
        return MakeChild( source );
    if ( "BTCooldown" == type )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "seconds", source, "duration", 10.0f );
        decorator.SetParameter( "onSuccessOnly", !source.GetFlag( "trigger_on_failure", false ) );
        decorator.SetParameter( "startOnAbort", false );
        if ( source.GetFlag( "start_cooled", false ) )
            decorator.SetParameter( "startCooled", true );
        if ( !source.GetText( "cooldown_state_var" ).IsNULLOrEmpty() )
            GetResult().AddNote( "The cooldown " + source.GetName() + " writes its state to the variable " + source.GetText( "cooldown_state_var" ) + ": the key is not written" );
        return MakeDecorated( source, decorator );
    }
    if ( "BTTimeLimit" == type )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "seconds", source, "time_limit", 5.0f );
        return MakeDecorated( source, decorator );
    }
    if ( "BTProbability" == type )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_CHANCE );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "probability", source, "run_chance", 0.5f );
        return MakeDecorated( source, decorator );
    }
    if ( "BTRunLimit" == type )
    {
        static const char* const counts[] = { "succeeded", "failed", "all" };
        const Int32 policy = source.GetInteger( "count_policy", 0 );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator( BEHAVETREE::BTDECORATORTYPE_RUN_LIMIT );
        BEHAVETREE::CBehaveTreeImport::SetNumber( decorator, "count", source, "run_limit", 1.0f );
        decorator.SetParameter( "counts", counts[ policy >= 0 && policy < 3 ? policy : 0 ] );
        return MakeDecorated( source, decorator );
    }
    if ( "BTRepeat" == type )
    {
        const bool isForever = source.GetFlag( "forever", false ), isStopped = source.GetFlag( "abort_on_failure", false );
        const Int32 times = source.GetInteger( "times", 1 );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeDecorated( source, MakeRepeat( isForever ? 0 : (UInt32) ( times > 0 ? times : 1 ), isStopped, false ) );
        // the result of the runs does not count unless a failure ends them
        return isForever || isStopped ? node : BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( node, MakeForceResult( true ) );
    }
    return BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotLimboReader::ConvertTask( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    if ( "BTWait" == type || "BTRandomWait" == type )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        if ( "BTWait" == type )
        {
            BEHAVETREE::CBehaveTreeImport::SetNumber( node, "waitTime", source, "duration", 1.0f );
            return node;
        }
        const Float32 minimum = source.GetNumber( "min_duration", 1.0f ), maximum = source.GetNumber( "max_duration", 2.0f );
        node->SetParameter( "waitTime", ( minimum + maximum ) * 0.5f );
        node->SetParameter( "randomDeviation", maximum > minimum ? ( maximum - minimum ) * 0.5f : 0.0f );
        return node;
    }
    if ( "BTFail" == type )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::FinishClass );
        node->SetParameter( "result", "failed" );
        return node;
    }
    if ( "BTConsolePrint" == type && !source.HasField( "bb_format_parameters" ) && ( GUCEF_NULL == source.FindField( "bb_format_parameters" ) || !source.FindField( "bb_format_parameters" )->HasData() ) )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::LogClass );
        node->SetParameter( "text", source.GetText( "text" ) );
        return node;
    }
    if ( "BTSetVar" == type )
        return ConvertSetVariable( source );
    if ( "BTCheckTrigger" == type )
        return ConvertTrigger( source );
    if ( "BTSubtree" == type )
    {
        if ( !source.GetChildren().empty() )
            return MakeChild( source );
        const CORE::CString tree = source.GetText( "subtree" );
        if ( tree.IsNULLOrEmpty() )
            return MakeExternalNode( source );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, source );
        node->SetParameter( "tree", tree );
        return node;
    }
    if ( type.StartsWith( "BTCheck" ) || ConditionRole == source.GetText( "baseType" ) )
        return MakeCondition( source );
    return MakeExternalNode( source );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotLimboReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    const CORE::CString& type = source.GetClassName();
    // a class of the project can have the name of one of the addon
    if ( source.HasField( "baseType" ) )
        return source.GetChildren().empty() ? ConvertTask( source ) : MakeExternalNode( source );
    const bool isSequence = "BTSequence" == type || "BTDynamicSequence" == type || "BTRandomSequence" == type;
    if ( isSequence || "BTSelector" == type || "BTDynamicSelector" == type || "BTRandomSelector" == type )
    {
        const BEHAVETREE::TBehaviorTreeNodeType nodeType = isSequence ? BEHAVETREE::BTNODETYPE_SEQUENCE : BEHAVETREE::BTNODETYPE_SELECTOR;
        if ( type.StartsWith( "BTRandom" ) )
            return MakeRandomComposite( nodeType, source, false );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeComposite( nodeType, source );
        if ( type.StartsWith( "BTDynamic" ) && nodeType == node->GetNodeType() )
            node->SetParameter( "reactive", true );
        return node;
    }
    if ( "BTProbabilitySelector" == type )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeRandomComposite( BEHAVETREE::BTNODETYPE_SELECTOR, source, true );
        // a failure of the child it picked ends it
        if ( source.GetFlag( "abort_on_failure", false ) && BEHAVETREE::BTNODETYPE_SELECTOR == node->GetNodeType() )
            node->SetParameter( "attempts", "1" );
        return node;
    }
    if ( "BTParallel" == type )
    {
        const Int32 successes = source.GetInteger( "num_successes_required", 1 ), failures = source.GetInteger( "num_failures_required", 1 );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = MakeParallel( source, (UInt32) ( successes > 0 ? successes : 1 ), (UInt32) ( failures > 0 ? failures : 1 ) );
        if ( source.GetFlag( "repeat", false ) && BEHAVETREE::BTNODETYPE_PARALLEL == node->GetNodeType() )
            node->SetParameter( "repeat", true );
        return node;
    }
    const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr decorated = ConvertDecorator( source );
    return decorated.IsNULL() ? ConvertTask( source ) : decorated;
}

/*-------------------------------------------------------------------------*/

bool
CGodotLimboReader::Import( CWork& work, const CORE::CDataNode& section, const CORE::CString& name )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport result( name );
    CGodotLimboReader reader( work, result );
    const CORE::CDataNode* rootValue = CGodotVariant::FindProperty( section, "root_task" );
    BEHAVETREE::TBehaveSourceNodeNoLockPtr root;
    reader.ReadPlan( reader.FindSubSection( section, "blackboard_plan" ) );
    if ( GUCEF_NULL != rootValue )
        root = reader.ReadTask( *rootValue, 0 );
    if ( root.IsNULL() || reader.m_readCount > MaxNodeCount )
    {
        work.report.AddWarning( SourceName, name, root.IsNULL() ? "The behavior tree has no tasks" : "The behavior tree has too many tasks" );
        return false;
    }
    const CORE::CString description = CGodotVariant::GetString( CGodotVariant::FindProperty( section, "description" ) );
    if ( !description.IsNULLOrEmpty() )
    {
        BEHAVETREE::CBehaveViewNote note;
        note.SetText( description );
        result.GetViewData().AddNote( note );
    }
    return reader.ConvertToScene( *root, TreeType );
}

/*-------------------------------------------------------------------------*/

bool
CGodotLimboReader::ImportPlan( CWork& work, const CORE::CDataNode& section, const CORE::CString& name )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport result( name );
    CGodotLimboReader reader( work, result );
    reader.ReadPlan( &section );
    if ( result.GetBlackboard().GetKeys().empty() )
        return false;
    for ( size_t n=0; n<result.GetNotes().size(); ++n )
        work.report.AddInfo( SourceName, name, result.GetNotes()[ n ] );
    ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindBlackboard );
    object.m_sourcePath = work.document.GetAssetPath();
    result.GetBlackboard().SetName( name );
    if ( !result.GetBlackboard().SaveConfig( object.m_payload ) )
        return false;
    work.scene.m_dataObjects.push_back( object );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
