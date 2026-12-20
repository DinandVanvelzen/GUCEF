/*
 *  assetpluginUNITY: converts Behavior Designer trees to behavior trees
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H
#include "assetpluginUNITY_CUnityBehaviorDesignerBinary.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#include "assetpluginUNITY_CUnityScriptTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

#include "assetpluginUNITY_CUnityBehaviorDesignerReader.h"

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

const char* const PackageNamespace = "BehaviorDesigner.Runtime.Tasks";

/*-------------------------------------------------------------------------*/

bool
IsWord( const CORE::CString& text, const char* const* words )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *words; ++words )
        if ( text == *words )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The abort mode of an abort type, by name or by number */
BEHAVETREE::TBehaviorTreeFlowAbortMode
GetAbortMode( const CORE::CString& value )
{GUCEF_TRACE;

    if ( "Self" == value || "1" == value )
        return BEHAVETREE::BTFLOWABORT_SELF;
    if ( "LowerPriority" == value || "2" == value )
        return BEHAVETREE::BTFLOWABORT_LOWER_PRIORITY;
    return "Both" == value || "3" == value ? BEHAVETREE::BTFLOWABORT_BOTH : BEHAVETREE::BTFLOWABORT_NONE;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnityBehaviorDesignerReader::CUnityBehaviorDesignerReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result, const CUnityBehaviorDesignerData& data )
    : CUnityBehaviorReader( project, result )
    , m_data( data )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityBehaviorDesignerReader::~CUnityBehaviorDesignerReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerReader::IsTreeObject( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const CORE::CDataNode* source = body.FindChild( "mBehaviorSource" );
    return GUCEF_NULL != source && GUCEF_NULL != source->FindChild( "mTaskData" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerReader::Import( CUnityProject& project, const CORE::CDataNode& body, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* source = body.FindChild( "mBehaviorSource" );
    const CORE::CDataNode* taskData = GUCEF_NULL == source ? GUCEF_NULL : source->FindChild( "mTaskData" );
    if ( GUCEF_NULL == taskData )
        return false;
    CUnityBehaviorDesignerData data;
    CORE::CString problem;
    if ( !data.Read( *taskData, problem ) )
    {
        project.GetReport().AddError( CUnityProject::SourceName, name, "The behavior tree cannot be read: " + problem );
        return false;
    }
    if ( data.root.IsNULL() )
    {
        project.GetReport().AddWarning( CUnityProject::SourceName, name, "The behavior tree has no tasks" );
        return false;
    }

    BEHAVETREE::CBehaveTreeImport result( name );
    CUnityBehaviorDesignerReader reader( project, result, data );
    for ( size_t n=0; n<data.notes.size(); ++n )
        result.AddNote( data.notes[ n ] );
    for ( size_t v=0; v<data.variables.size(); ++v )
    {
        const BEHAVETREE::CBehaveSourceField variable = reader.ResolveObject( data.variables[ v ] );
        const CORE::CString typeName = variable.GetSourceType().StartsWith( "Shared" ) ? variable.GetSourceType().SubstrFromRange( 6, variable.GetSourceType().Length() ) : variable.GetSourceType();
        BEHAVETREE::CBlackboardKeyDefinition key = MakeKey( variable.GetName(), typeName, variable.GetValue() );
        if ( variable.HasData() || ( BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT == key.GetKeyType() && variable.HasValue() ) )
            result.AddNote( "The value that the variable " + variable.GetName() + " of the type " + typeName + " starts with is not kept: the product sets the key" );
        result.AddKey( key );
    }
    const CORE::CString description = CUnityYamlReader::GetString( *source, "behaviorDescription" ).Trim( true ).Trim( false );
    if ( !description.IsNULLOrEmpty() )
    {
        BEHAVETREE::CBehaveViewNote note;
        note.SetText( description );
        result.GetViewData().AddNote( note );
    }
    TNodeVector parkedTasks;
    for ( size_t d=0; d<data.detachedTasks.size(); ++d )
        parkedTasks.push_back( reader.Resolve( *data.detachedTasks[ d ] ) );
    return reader.ConvertToScene( *reader.Resolve( *data.root ), parkedTasks, "BehaviorTree" );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CUnityBehaviorDesignerReader::ResolveObject( const BEHAVETREE::CBehaveSourceField& field )
{GUCEF_TRACE;

    // the number of an asset is the only number that a type has which is neither a number nor an enumeration with a name
    const CORE::CString typeName = CUnityScriptTypeReader::GetHeldType( field.GetSourceType() );
    static const char* const objectTypes[] =
    {
        "GameObject", "Transform", "Object", "Material", "ScriptableObject", "ExternalBehavior", "ExternalBehaviorTree", "Behavior", "Texture", "Texture2D", "Sprite", "AudioClip", "AnimationClip", "Collider", "Rigidbody", "NavMeshAgent", GUCEF_NULL
    };
    BEHAVETREE::CBehaveSourceField resolved( field );
    if ( !field.HasValue() || !IsWord( typeName, objectTypes ) )
        return resolved;
    const Int32 index = field.GetValue().AsInt32( -1 );
    resolved.SetValue( CORE::CVariant() );
    if ( index >= 0 && (size_t) index < m_data.objects.size() )
    {
        const CORE::CString object = DescribeObject( m_data.objects[ (size_t) index ] );
        if ( !object.IsNULLOrEmpty() )
            resolved.SetValue( CORE::CVariant( object ) );
    }
    return resolved;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaveSourceNodeNoLockPtr
CUnityBehaviorDesignerReader::Resolve( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::TBehaveSourceNodeNoLockPtr node = BEHAVETREE::CBehaveSourceNode::Make( source.GetClassName(), source.GetName() );
    node->SetComment( source.GetComment() );
    if ( source.HasPlace() )
        node->SetPlace( source.GetX(), source.GetY() );
    node->SetEveryConditionRequired( source.IsEveryConditionRequired() );

    BEHAVETREE::CBehaveTypeDescriptor type;
    CORE::CString baseClass;
    const bool hasScript = FindScriptType( source.GetClassName(), type, baseClass );
    for ( size_t f=0; f<source.GetFields().size(); ++f )
    {
        BEHAVETREE::CBehaveSourceField field( source.GetFields()[ f ] );
        if ( field.GetName().StartsWith( "field_" ) && hasScript )
        {
            // the names of the script in the reflection form of their types
            static const char* const plainTypes[][ 2 ] = { { "float", "Single" }, { "bool", "Boolean" }, { "int", "Int32" }, { "string", "String" }, { "double", "Double" }, { "long", "Int64" }, { "uint", "UInt32" } };
            const BEHAVETREE::CBehaveTypeDescriptor::TPropertyVector& properties = type.GetProperties();
            for ( size_t p=0; p<properties.size(); ++p )
            {
                CORE::CString typeName = properties[ p ].GetSourceType();
                for ( UInt32 t=0; t<7; ++t )
                    if ( typeName == plainTypes[ t ][ 0 ] )
                        typeName = plainTypes[ t ][ 1 ];
                if ( !CUnityBehaviorDesignerBinary::NameField( field, typeName, properties[ p ].GetName() ) )
                    continue;
                if ( field.GetSourceType().IsNULLOrEmpty() )
                {
                    // the bytes were kept as they are
                    field.SetValue( CUnityBehaviorDesignerBinary::DecodeValue( field.GetValue().AsString(), typeName ) );
                    field.SetSourceType( typeName );
                }
                break;
            }
        }
        if ( field.GetName().StartsWith( "field_" ) )
            GetResult().AddNote( "The task " + source.GetName() + " of the class " + source.GetClassName() + " has the property " + field.GetName() + " whose name the binary form does not tell and no script of the pack gives" );
        node->SetField( ResolveObject( field ) );
    }
    for ( size_t i=0; i<source.GetConditions().size(); ++i )
        node->AddCondition( Resolve( *source.GetConditions()[ i ] ) );
    for ( size_t i=0; i<source.GetChildren().size(); ++i )
        node->AddChild( Resolve( *source.GetChildren()[ i ] ) );
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerReader::IsConditional( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    static const char* const conditionals[] =
    {
        "HasReceivedEvent", "RandomProbability", "BoolComparison", "FloatComparison", "IntComparison", "StringComparison", "CompareFieldValue", "ComparePropertyValue", "CompareComponentFieldValue",
        "WithinDistance", "CanSeeObject", "CanHearObject", GUCEF_NULL
    };
    if ( !source.GetChildren().empty() || source.GetFlag( CUnityBehaviorDesignerData::DisabledField, false ) )
        return false;
    const CORE::CString kind = source.GetShortClassName();
    if ( IsClassInNamespace( source, PackageNamespace ) )
        return IsWord( kind, conditionals ) || kind.StartsWith( "CompareShared" ) || kind.StartsWith( "Is" ) || kind.StartsWith( "Has" );
    BEHAVETREE::CBehaveTypeDescriptor type;
    CORE::CString baseClass, className = source.GetClassName();
    for ( UInt32 depth=0; depth<16 && FindScriptType( className, type, baseClass ); ++depth )
    {
        if ( "Conditional" == baseClass )
            return true;
        if ( "Action" == baseClass || baseClass.IsNULLOrEmpty() )
            return false;
        className = baseClass;
    }
    return kind.StartsWith( "Is" ) || kind.StartsWith( "Has" ) || kind.StartsWith( "Can" ) || kind.StartsWith( "Check" ) || kind.EndsWith( "Check" ) || kind.EndsWith( "Condition" );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaviorTreeDecoratorDefinition
CUnityBehaviorDesignerReader::ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
    return MakeTest( source, test ) ? test : GetResult().MakeExternalDecorator( source );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorDesignerReader::MakeTest( const BEHAVETREE::CBehaveSourceNode& source, BEHAVETREE::CBehaviorTreeDecoratorDefinition& test )
{GUCEF_TRACE;

    static const char* const operators[] = { "LessThan", "LessThanOrEqualTo", "EqualTo", "NotEqualTo", "GreaterThanOrEqualTo", "GreaterThan" };
    static const char* const comparisons[][ 3 ] = { { "BoolComparison", "bool1", "bool2" }, { "FloatComparison", "float1", "float2" }, { "IntComparison", "integer1", "integer2" }, { "StringComparison", "string1", "string2" } };

    const CORE::CString kind = source.GetShortClassName();
    if ( IsClassInNamespace( source, PackageNamespace ) )
    {
        if ( "RandomProbability" == kind )
        {
            test.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_CHANCE );
            BEHAVETREE::CBehaveTreeImport::SetNumber( test, "probability", source, "successProbability", 0.5f );
            return true;
        }
        if ( kind.StartsWith( "CompareShared" ) && GetResult().MakeComparison( source.GetKeyName( "variable" ), BEHAVETREE::BLACKBOARDOPERATION_EQUAL, source, "compareTo", test ) )
            return true;
        for ( UInt32 c=0; c<4; ++c )
        {
            BEHAVETREE::TBlackboardOperation operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
            if ( kind == comparisons[ c ][ 0 ] && ( !source.HasField( "operation" ) || GetComparison( source.GetText( "operation" ), operators, 6, operation ) ) &&
                 GetResult().MakeComparison( source.GetKeyName( comparisons[ c ][ 1 ] ), operation, source, comparisons[ c ][ 2 ], test ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityBehaviorDesignerReader::ConvertComposite( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    const BEHAVETREE::TBehaviorTreeFlowAbortMode abortMode = GetAbortMode( source.GetText( CUnityBehaviorDesignerData::AbortField ) );
    const bool isSequence = "Sequence" == kind || "RandomSequence" == kind;

    if ( BEHAVETREE::BTFLOWABORT_NONE != abortMode && "Sequence" == kind )
    {
        // the conditional tasks that lead the sequence are tested again while it or a later branch runs
        BEHAVETREE::CBehaveSourceNode remaining( source );
        TNodeVector children( source.GetChildren() );
        TDecoratorVector tests;
        while ( !children.empty() && IsConditional( *children.front() ) )
        {
            BEHAVETREE::CBehaviorTreeDecoratorDefinition test = ConvertCondition( *children.front() );
            test.SetName( children.front()->GetName() );
            test.SetFlowAbortMode( abortMode );
            tests.push_back( test );
            if ( !children.front()->GetComment().IsNULLOrEmpty() )
                remaining.SetComment( remaining.GetComment() + ( remaining.GetComment().IsNULLOrEmpty() ? "" : "\n" ) + children.front()->GetName() + ": " + children.front()->GetComment() );
            children.erase( children.begin() );
        }
        if ( !tests.empty() )
        {
            remaining.SetChildren( children );
            return BEHAVETREE::CBehaveTreeImport::Guard( MakeComposite( BEHAVETREE::BTNODETYPE_SEQUENCE, remaining ), tests, true, false );
        }
    }

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( isSequence || "Selector" == kind || "RandomSelector" == kind || "SelectorEvaluator" == kind )
        node = MakeComposite( isSequence ? BEHAVETREE::BTNODETYPE_SEQUENCE : BEHAVETREE::BTNODETYPE_SELECTOR, source );
    else if ( "Parallel" == kind )
        node = MakeParallel( source, 0, 1 );
    else if ( "ParallelSelector" == kind )
        node = MakeParallel( source, 1, 0 );
    else if ( "ParallelComplete" == kind )
        node = MakeParallel( source, 1, 1 );
    else
        return node;
    if ( BEHAVETREE::BTNODETYPE_EXTERNAL == node->GetNodeType() )
        return node;
    if ( kind.StartsWith( "Random" ) )
        node->SetParameter( "childOrder", "random" );
    if ( "SelectorEvaluator" == kind )
        node->SetParameter( "reactive", true );
    if ( BEHAVETREE::BTFLOWABORT_NONE != abortMode )
    {
        node->SetParameter( CUnityBehaviorDesignerData::AbortField, source.GetText( CUnityBehaviorDesignerData::AbortField ) );
        result.AddNote( "The composite " + source.GetName() + " has the abort type " + source.GetText( CUnityBehaviorDesignerData::AbortField ) + " and no leading conditional tasks that a sequence could test: the abort type is kept as a parameter only" );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityBehaviorDesignerReader::ConvertAction( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& kind )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node;
    if ( "Wait" == kind )
    {
        const bool isRandom = source.GetFlag( "randomWait", false );
        if ( !source.GetKeyName( "randomWait" ).IsNULLOrEmpty() || ( isRandom && ( !source.GetKeyName( "randomWaitMin" ).IsNULLOrEmpty() || !source.GetKeyName( "randomWaitMax" ).IsNULLOrEmpty() ) ) )
            return node;
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        if ( !isRandom )
        {
            BEHAVETREE::CBehaveTreeImport::SetNumber( node, "waitTime", source, "waitTime", 1.0f );
            return node;
        }
        const Float32 minimum = source.GetNumber( "randomWaitMin", 1.0f ), maximum = source.GetNumber( "randomWaitMax", 1.0f );
        node->SetParameter( "waitTime", ( minimum + maximum ) * 0.5f );
        node->SetParameter( "randomDeviation", ( maximum - minimum ) * 0.5f );
        return node;
    }
    if ( "Idle" == kind )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, source );
        node->SetParameter( "waitTime", 1.0f );
        return BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( node, MakeRepeat( 0, false, false ) );
    }
    if ( "Log" == kind && source.GetKeyName( "text" ).IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_EXTERNAL, source );
        node->SetClassName( BEHAVETREE::CBehaveBuiltInTasks::LogClass );
        node->SetParameter( "text", source.GetText( "text" ) );
        return node;
    }
    if ( "BehaviorTreeReference" == kind || "BehaviorReference" == kind )
    {
        const BEHAVETREE::CBehaveSourceField* trees = source.FindField( "externalBehaviors" );
        CORE::CString::StringVector names;
        if ( GUCEF_NULL != trees && trees->HasData() )
            for ( const CORE::CDataNode* item = trees->GetData().GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
            {
                const Int32 index = item->GetValue().AsInt32( -1 );
                if ( index >= 0 && (size_t) index < m_data.objects.size() )
                    names.push_back( GetTreeName( m_data.objects[ (size_t) index ] ) );
            }
        if ( names.empty() )
            return node;
        // one of the trees, chosen at random when there are several
        node = result.MakeNode( names.size() > 1 ? BEHAVETREE::BTNODETYPE_SELECTOR : BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, source );
        for ( size_t n=0; n<names.size(); ++n )
        {
            if ( names[ n ].IsNULLOrEmpty() )
            {
                result.AddNote( "The task " + source.GetName() + " runs a tree that is not in the pack" );
                node = BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
                return node;
            }
            if ( 1 == names.size() )
            {
                node->SetParameter( "tree", names[ n ] );
                return node;
            }
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr run = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, names[ n ] );
            run->SetParameter( "tree", names[ n ] );
            node->AddChild( run );
        }
        node->SetParameter( "childOrder", "random" );
        node->SetParameter( "attempts", "1" );
        return node;
    }
    if ( kind.StartsWith( "SetShared" ) )
        return result.MakeSetValue( source.GetKeyName( "targetVariable" ), source, "targetValue" );
    if ( "Seek" == kind && !source.GetKeyName( "target" ).IsNULLOrEmpty() )
    {
        node = result.MakeNode( BEHAVETREE::BTNODETYPE_MOVE_TO, source );
        CORE::CDataNode parameters( "parameters" );
        source.WriteParameters( parameters );
        node->SetParameters( parameters );
        node->SetParameter( "key", source.GetKeyName( "target" ) );
        BEHAVETREE::CBehaveTreeImport::SetNumber( node, "acceptableRadius", source, "arriveDistance", 0.2f );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CUnityBehaviorDesignerReader::Convert( const BEHAVETREE::CBehaveSourceNode& source )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    if ( source.GetFlag( CUnityBehaviorDesignerData::DisabledField, false ) )
    {
        // the runtime of the source skips it
        BEHAVETREE::CBehaveSourceNode enabled( source );
        enabled.SetField( BEHAVETREE::CBehaveSourceField( CUnityBehaviorDesignerData::DisabledField, "Boolean", CORE::CVariant( false ) ) );
        result.AddNote( "The task " + source.GetName() + " is switched off: it is kept beside the tree" );
        ConvertParkedNode( enabled );
        return BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr();
    }
    if ( !IsClassInNamespace( source, PackageNamespace ) )
        return MakeExternalNode( source );

    const CORE::CString kind = source.GetShortClassName();
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = ConvertComposite( source, kind );
    if ( !node.IsNULL() )
        return node;
    if ( "Repeater" == kind && source.GetKeyName( "repeatForever" ).IsNULLOrEmpty() && source.GetKeyName( "endOnFailure" ).IsNULLOrEmpty() )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat = MakeRepeat( 0, source.GetFlag( "endOnFailure", false ), false );
        if ( !source.GetFlag( "repeatForever", false ) )
        {
            repeat.SetParameter( "count", CORE::Int32ToString( source.GetInteger( "count", 1 ) ) );
            if ( !source.GetKeyName( "count" ).IsNULLOrEmpty() )
                repeat.SetParameter( "countKey", source.GetKeyName( "count" ) );
        }
        return MakeDecorated( source, repeat );
    }
    if ( "UntilFailure" == kind )
        return MakeDecorated( source, MakeRepeat( 0, true, false ) );
    if ( "UntilSuccess" == kind )
        return MakeDecorated( source, MakeRepeat( 0, false, true ) );
    if ( "Inverter" == kind )
        return MakeDecorated( source, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
    if ( "ReturnFailure" == kind || "ReturnSuccess" == kind )
        return MakeDecorated( source, MakeForceResult( "ReturnSuccess" == kind ) );
    if ( "ConditionalEvaluator" == kind && !source.GetConditions().empty() )
        return MakeGuarded( source, source.GetFlag( "reevaluate", false ) ? BEHAVETREE::BTFLOWABORT_SELF : BEHAVETREE::BTFLOWABORT_NONE );
    if ( IsConditional( source ) )
    {
        BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
        if ( MakeTest( source, test ) )
            return result.MakeTestTask( source, TDecoratorVector( 1, test ), true, false );
    }
    node = ConvertAction( source, kind );
    return node.IsNULL() ? MakeExternalNode( source ) : node;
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
