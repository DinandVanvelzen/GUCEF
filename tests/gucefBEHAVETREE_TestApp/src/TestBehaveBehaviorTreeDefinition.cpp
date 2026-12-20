/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */


#include "TestBehaveBehaviorTreeDefinition.h"
#include "TestBehaveSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A decorator that tests a blackboard key */
static BEHAVETREE::CBehaviorTreeDecoratorDefinition
MakeBlackboardDecorator( const CORE::CString& key, const BEHAVETREE::TBlackboardOperation operation, const BEHAVETREE::TBehaviorTreeFlowAbortMode abortMode )
{GUCEF_TRACE;

    BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
    decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
    decorator.SetCondition( BEHAVETREE::CBlackboardCondition( key, operation ) );
    decorator.SetFlowAbortMode( abortMode );
    return decorator;
}

/*-------------------------------------------------------------------------*/

/** A tree that uses every node type, decorators, decorator operations and services */
static BEHAVETREE::CBehaviorTreeDefinition
BuildTree( void )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
    BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator = MakeBlackboardDecorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_BOTH );
    decorator.SetConditionInverted( true );
    decorator.SetObserverNotify( BEHAVETREE::BTOBSERVERNOTIFY_ON_VALUE_CHANGE );
    root->AddDecorator( decorator );
    BEHAVETREE::CBehaviorTreeDecoratorDefinition external;
    external.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
    external.SetClassName( "CanSeeTarget" );
    external.SetName( "see" );
    root->AddDecorator( external );
    root->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_OR, 2 ) );
    root->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 0 ) );
    root->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 1 ) );

    BEHAVETREE::CBehaviorTreeServiceDefinition service;
    service.SetClassName( "UpdateTarget" );
    service.SetName( "update" );
    service.SetInterval( 0.5f );
    service.SetRandomDeviation( 0.1f );
    root->AddService( service );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr sequence = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SEQUENCE, "chase" );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_MOVE_TO, "approach" );
    move->SetParameter( "key", "Target" );
    move->SetParameter( "acceptableRadius", 150.0f );
    move->SetParameter( "observeBlackboardValue", true );
    sequence->AddChild( move );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr direct = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_MOVE_DIRECTLY_TOWARD, "lunge" );
    direct->SetParameter( "key", "Home" );
    sequence->AddChild( direct );
    root->AddChild( sequence );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr parallel = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "fight" );
    parallel->SetParameter( "finishMode", "delayed" );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr attack = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, "attack" );
    attack->SetClassName( "AttackTask" );
    attack->SetParameter( "damage", 4.0f );
    parallel->AddChild( attack );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr background = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, "taunt" );
    background->SetParameter( "tree", "taunting" );
    parallel->AddChild( background );
    root->AddChild( parallel );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr pause = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "rest" );
    pause->SetParameter( "waitTime", 2.5f );
    pause->SetParameter( "randomDeviation", 0.5f );
    root->AddChild( pause );

    BEHAVETREE::CBehaviorTreeDefinition tree( "patrol" );
    tree.SetBlackboardName( "wolf" );
    tree.SetRoot( root );
    return tree;
}

/*-------------------------------------------------------------------------*/

/** Writes the tree to a file with the codec of the extension and reads it back into another tree */
static bool
RoundTripThroughFile( const BEHAVETREE::CBehaviorTreeDefinition& tree, const CORE::CString& path, BEHAVETREE::CBehaviorTreeDefinition& result )
{GUCEF_TRACE;

    CORE::DeleteFile( path );
    if ( !tree.SaveToFile( path ) || !CORE::FileExists( path ) )
        return false;
    const bool isLoaded = result.LoadFromFile( path );
    CORE::DeleteFile( path );
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

/** Knows two classes: "Any" is a selector and "Until" runs its child until it fails */
class CTestSourceConverter : public BEHAVETREE::CBehaveSourceConverter
{
    public:

    explicit CTestSourceConverter( BEHAVETREE::CBehaveTreeImport& result ) : BEHAVETREE::CBehaveSourceConverter( result ) {}

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( "Any" == source.GetClassName() )
            return MakeComposite( BEHAVETREE::BTNODETYPE_SELECTOR, source );
        return "Until" == source.GetClassName() ? MakeRunUntil( source, false ) : MakeExternalNode( source );
    }
};

/*-------------------------------------------------------------------------*/

void
PerformBehaveBehaviorTreeDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.BehaviorTreeDefinition" );

    GUCEF_TESTFW_TESTCASE( "View data: takes places and notes by node, survives a save and load and changes no tree" )
    try
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "first" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr second = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, "second" );
        second->SetClassName( "Product" );
        root->AddChild( first );
        root->AddChild( second );
        BEHAVETREE::CBehaveViewData::TPlaceMap places;
        BEHAVETREE::CBehaveViewData::TTextMap texts;
        places[ first.GetPointer() ].SetX( 300.0f );
        places[ second.GetPointer() ].SetX( -100.0f );
        places[ second.GetPointer() ].SetY( 50.0f );
        texts[ second.GetPointer() ] = "a comment";
        BEHAVETREE::CBehaveViewData view;
        view.SetTreeName( "test" );
        ASSERT_TRUE( view.IsEmpty() );
        view.AddFromTree( root, places, texts );
        view.AddParkedNode( BEHAVETREE::CBehaveViewParkedNode( first, 1.0f, 2.0f ) );
        view.SetView( 5.0f, 6.0f, 0.5f );
        ASSERT_TRUE( view.IsPlacedManually() );
        ASSERT_TRUE( 2 == view.GetNodes().size() && 1 == view.GetNotes().size() );
        ASSERT_TRUE( view.GetNodes()[ 1 ].GetPath() == "0/1" );
        ASSERT_TRUE( view.GetNodes()[ 1 ].GetClassName() == "Product" );
        ASSERT_TRUE( view.GetNotes()[ 0 ].GetText() == "a comment" );
        CORE::CDataNode document;
        ASSERT_TRUE( view.SaveConfig( document ) );
        BEHAVETREE::CBehaveViewData loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( loaded == view );
        ASSERT_FALSE( loaded.LoadConfig( CORE::CDataNode() ) );
        ASSERT_TRUE( loaded == view );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Source converter: classes with a counterpart become nodes, other classes keep their name, values and children" )
    try
    {
        BEHAVETREE::TBehaveSourceNodeNoLockPtr root = BEHAVETREE::CBehaveSourceNode::Make( "Any", "root" );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr group = BEHAVETREE::CBehaveSourceNode::Make( "Sample.Group", "group" );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr until = BEHAVETREE::CBehaveSourceNode::Make( "Until", "until" );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr first = BEHAVETREE::CBehaveSourceNode::Make( "Sample.First", "first" );
        BEHAVETREE::TBehaveSourceNodeNoLockPtr second = BEHAVETREE::CBehaveSourceNode::Make( "Sample.Second", "second" );
        group->SetField( BEHAVETREE::CBehaveSourceField( "needed", "int", CORE::CVariant( (Int32) 2 ) ) );
        BEHAVETREE::CBehaveSourceField linked( "goal", "vector", CORE::CVariant() );
        linked.SetKeyName( "Goal" );
        first->SetField( linked );
        second->SetPlace( 10.0f, 20.0f );
        second->SetComment( "the last one" );
        until->AddChild( second );
        group->AddChild( first );
        group->AddChild( until );
        root->AddChild( group );
        // a missing node is not a child
        root->AddChild( BEHAVETREE::TBehaveSourceNodeNoLockPtr() );

        BEHAVETREE::CBehaveTreeImport result( "converted" );
        CTestSourceConverter converter( result );
        ASSERT_TRUE( converter.ConvertTree( *root ) );
        converter.ConvertParkedNode( *BEHAVETREE::CBehaveSourceNode::Make( "Sample.Spare", "spare" ) );
        CORE::CString problem;
        ASSERT_TRUE( result.Finish( problem ) );
        ASSERT_TRUE( 4 == result.GetNodeCount() );
        ASSERT_TRUE( 1 == result.GetViewData().GetParkedNodes().size() );
        ASSERT_TRUE( 1 == result.GetViewData().GetNotes().size() );
        ASSERT_TRUE( 4 == result.GetExternalClassCounts().size() );

        const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr selector = result.GetTree().GetRoot();
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SELECTOR == selector->GetNodeType() && 1 == selector->GetChildren().size() );
        const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr external = selector->GetChildren()[ 0 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE == external->GetNodeType() );
        ASSERT_TRUE( external->GetClassName() == "Sample.Group" );
        ASSERT_TRUE( 2 == external->GetParameters().GetAttributeValue( "needed" ).AsInt32() );
        ASSERT_TRUE( 2 == external->GetChildren().size() );
        ASSERT_TRUE( external->GetChildren()[ 0 ]->GetName() == "first" );
        ASSERT_TRUE( external->GetChildren()[ 0 ]->GetParameters().GetAttributeValue( "goalKey" ).AsString() == "Goal" );
        const BEHAVETREE::CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = external->GetChildren()[ 1 ]->GetDecorators();
        ASSERT_TRUE( external->GetChildren()[ 1 ]->GetName() == "second" );
        ASSERT_TRUE( 2 == decorators.size() );
        ASSERT_TRUE( 2 == decorators.size() && BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT == decorators[ 0 ].GetDecoratorType() && BEHAVETREE::BTDECORATORTYPE_REPEAT == decorators[ 1 ].GetDecoratorType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Source converter: a tree that is too deep is refused" )
    try
    {
        BEHAVETREE::TBehaveSourceNodeNoLockPtr root = BEHAVETREE::CBehaveSourceNode::Make( "Any", "root" );
        for ( UInt32 depth=0; depth<BEHAVETREE::CBehaveSourceConverter::MaxDepth + 2; ++depth )
        {
            BEHAVETREE::TBehaveSourceNodeNoLockPtr parent = BEHAVETREE::CBehaveSourceNode::Make( "Any", "level" );
            parent->AddChild( root );
            root = parent;
        }
        BEHAVETREE::CBehaveTreeImport result( "deep" );
        CTestSourceConverter converter( result );
        ASSERT_FALSE( converter.ConvertTree( *root ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Type catalogue: replaces a type of the same class and survives a save and load" )
    try
    {
        BEHAVETREE::CBehaveTypeDescriptor type;
        type.SetRole( "task" );
        type.SetTypeName( "external" );
        type.SetClassName( "Product" );
        BEHAVETREE::CBehavePropertyDescriptor property;
        property.SetName( "speed" );
        property.SetValueType( "choice" );
        property.SetDefaultValue( "slow" );
        BEHAVETREE::CBehavePropertyDescriptor::TStringVector choices;
        choices.push_back( "slow" );
        choices.push_back( "fast" );
        property.SetChoices( choices );
        BEHAVETREE::CBehavePropertyDescriptor::TStringVector assignedValues( 2 );
        assignedValues[ 1 ] = "4";
        assignedValues.push_back( CORE::CString::Empty );
        BEHAVETREE::CBehavePropertyDescriptor::TStringVector numbers = BEHAVETREE::CBehavePropertyDescriptor::NumberChoices( assignedValues );
        ASSERT_TRUE( 3 == numbers.size() && numbers[ 0 ] == "0" && numbers[ 1 ] == "4" && numbers[ 2 ] == "5" );
        assignedValues[ 2 ] = "1<<3";
        ASSERT_TRUE( BEHAVETREE::CBehavePropertyDescriptor::NumberChoices( assignedValues ).empty() );
        assignedValues.pop_back();
        property.SetDefaultValue( "fast" );
        property.SetEnumeration( choices, assignedValues );
        ASSERT_TRUE( property.GetDefaultValue() == "4" && 2 == property.GetChoiceValues().size() );
        property.SetRequired( true );
        type.SetProperty( property );
        BEHAVETREE::CBehaveTypeCatalogue catalogue;
        catalogue.SetName( "test" );
        catalogue.SetType( type );
        type.SetHelp( "Moves" );
        catalogue.SetType( type );
        ASSERT_TRUE( 1 == catalogue.GetTypes().size() );
        CORE::CDataNode document;
        ASSERT_TRUE( catalogue.SaveConfig( document ) );
        BEHAVETREE::CBehaveTypeCatalogue loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( loaded == catalogue );
        const BEHAVETREE::CBehaveTypeDescriptor* found = loaded.FindType( "task", "external", "Product" );
        ASSERT_TRUE( GUCEF_NULL != found );
        if ( GUCEF_NULL != found )
        {
            ASSERT_TRUE( found->GetHelp() == "Moves" );
            ASSERT_TRUE( GUCEF_NULL != found->FindProperty( "speed" ) && 2 == found->FindProperty( "speed" )->GetChoices().size() );
        }
        ASSERT_TRUE( GUCEF_NULL == loaded.FindType( "service", "external", "Product" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: the decorators that change the flow, weights and external composites survive a save and load" )
    try
    {
        ASSERT_TRUE( EnsureJsonCodec() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE, "root" );
        root->SetClassName( "Product" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        repeat.SetParameter( "count", 3.0f );
        repeat.SetCondition( BEHAVETREE::CBlackboardCondition( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET ) );
        root->AddDecorator( repeat );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition force( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT );
        force.SetParameter( "result", "failed" );
        root->AddDecorator( force );
        root->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_CHANCE ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_PARALLEL, "child" );
        child->SetWeight( 0.25f );
        root->AddChild( child );
        BEHAVETREE::CBehaviorTreeDefinition tree( "flow" );
        tree.SetRoot( root );
        CORE::CDataNode document;
        ASSERT_TRUE( tree.SaveConfig( document ) );
        BEHAVETREE::CBehaviorTreeDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( tree == loaded );
        ASSERT_TRUE( loaded.GetRoot()->GetDecorators()[ 0 ].GetCondition().GetKeyName() == "Alert" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: refuses a forced result, a run count and a child order that are not known" )
    try
    {
        CORE::CString problem;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        node->SetParameter( "childOrder", "sideways" );
        ASSERT_FALSE( node->Validate( problem ) );
        node->SetParameter( "childOrder", "weighted" );
        ASSERT_TRUE( node->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition force( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT );
        force.SetParameter( "result", "maybe" );
        node->AddDecorator( force );
        ASSERT_FALSE( node->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_RUN_LIMIT );
        ASSERT_TRUE( limit.Validate( problem ) );
        limit.SetParameter( "counts", "some" );
        ASSERT_FALSE( limit.Validate( problem ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr start = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_START_COOLDOWN, "start" );
        ASSERT_FALSE( start->Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a well formed tree is valid and the problems of a broken tree are named" )
    try
    {
        const BEHAVETREE::CBehaviorTreeDefinition tree = BuildTree();
        CORE::CString problem;
        ASSERT_TRUE( tree.Validate( problem ) );

        BEHAVETREE::CBehaviorTreeDefinition noRoot( "empty" );
        ASSERT_FALSE( noRoot.Validate( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr parallel = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "par" );
        parallel->AddChild( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "main" ) );
        ASSERT_FALSE( parallel->Validate( problem ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr task = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        task->AddChild( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "child" ) );
        ASSERT_FALSE( task->Validate( problem ) );

        ASSERT_FALSE( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, "ext" )->Validate( problem ) );
        ASSERT_FALSE( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" )->Validate( problem ) );
        ASSERT_FALSE( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_MOVE_DIRECTLY_TOWARD, "move" )->Validate( problem ) );
        ASSERT_FALSE( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, "run" )->Validate( problem ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr decorated = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "decorated" );
        decorated->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition() );
        ASSERT_FALSE( decorated->Validate( problem ) );

        BEHAVETREE::CBehaviorTreeServiceDefinition service;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr serviced = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "serviced" );
        serviced->AddService( service );
        ASSERT_FALSE( serviced->Validate( problem ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr malformed = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "malformed" );
        malformed->AddDecorator( MakeBlackboardDecorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        malformed->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_AND, 2 ) );
        malformed->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 0 ) );
        ASSERT_FALSE( malformed->Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorators: without operations every decorator must hold, the operations combine them in prefix notation" )
    try
    {
        BEHAVETREE::CBehaviorTreeNodeDefinition node( BEHAVETREE::BTNODETYPE_SELECTOR, "node" );
        BEHAVETREE::CBehaviorTreeNodeDefinition::TResultVector results;
        ASSERT_TRUE( node.CombineDecoratorResults( results ) );
        results.push_back( 1 ); results.push_back( 0 );
        ASSERT_FALSE( node.CombineDecoratorResults( results ) );
        results[ 1 ] = 1;
        ASSERT_TRUE( node.CombineDecoratorResults( results ) );

        // ( d0 or d1 ) and not d2
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_AND, 2 ) );
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_OR, 2 ) );
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 0 ) );
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 1 ) );
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_NOT, 1 ) );
        node.AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 2 ) );

        for ( UInt32 bits=0; bits<8; ++bits )
        {
            results.clear();
            results.push_back( ( bits & 1 ) ? 1 : 0 );
            results.push_back( ( bits & 2 ) ? 1 : 0 );
            results.push_back( ( bits & 4 ) ? 1 : 0 );
            const bool expected = ( ( bits & 1 ) || ( bits & 2 ) ) && !( bits & 4 );
            ASSERT_TRUE( expected == node.CombineDecoratorResults( results ) );
        }

        results.clear();
        results.push_back( 1 );
        ASSERT_FALSE( node.CombineDecoratorResults( results ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: every member of a tree survives a data node round trip" )
    try
    {
        const BEHAVETREE::CBehaviorTreeDefinition tree = BuildTree();
        CORE::CDataNode document;
        ASSERT_TRUE( tree.SaveConfig( document ) );
        BEHAVETREE::CBehaviorTreeDefinition loaded;
        ASSERT_TRUE( loaded.LoadConfig( document ) );
        ASSERT_TRUE( tree == loaded );
        ASSERT_TRUE( loaded.GetName() == "patrol" );
        ASSERT_TRUE( loaded.GetBlackboardName() == "wolf" );

        const BEHAVETREE::CBehaviorTreeNodeDefinition& root = *loaded.GetRoot();
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SELECTOR == root.GetNodeType() );
        ASSERT_TRUE( 3 == root.GetChildren().size() );
        ASSERT_TRUE( 2 == root.GetDecorators().size() );
        ASSERT_TRUE( 1 == root.GetServices().size() );
        ASSERT_TRUE( IsNear( 0.5f, root.GetServices()[ 0 ].GetInterval() ) );
        ASSERT_TRUE( IsNear( 0.1f, root.GetServices()[ 0 ].GetRandomDeviation() ) );
        ASSERT_TRUE( BEHAVETREE::BTFLOWABORT_BOTH == root.GetDecorators()[ 0 ].GetFlowAbortMode() );
        ASSERT_TRUE( root.GetDecorators()[ 0 ].IsConditionInverted() );
        ASSERT_TRUE( BEHAVETREE::BTOBSERVERNOTIFY_ON_VALUE_CHANGE == root.GetDecorators()[ 0 ].GetObserverNotify() );
        ASSERT_TRUE( 3 == root.GetDecoratorOps().size() );
        ASSERT_TRUE( root.GetChildren()[ 1 ]->GetChildren()[ 0 ]->GetClassName() == "AttackTask" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a document that cannot be read leaves the tree as it was" )
    try
    {
        const BEHAVETREE::CBehaviorTreeDefinition original = BuildTree();
        BEHAVETREE::CBehaviorTreeDefinition tree = original;

        CORE::CDataNode wrongFormat;
        wrongFormat.SetAttribute( "format", "gupbb" );
        ASSERT_FALSE( tree.LoadConfig( wrongFormat ) );
        ASSERT_TRUE( original == tree );

        CORE::CDataNode unknownType( "document" );
        unknownType.SetAttribute( "format", "gupbt" );
        CORE::CDataNode* root = unknownType.AddChild( "root", GUCEF_DATATYPE_OBJECT );
        root->SetAttribute( "type", "teleport" );
        ASSERT_FALSE( tree.LoadConfig( unknownType ) );
        ASSERT_TRUE( original == tree );

        BEHAVETREE::CBehaviorTreeDefinition invalid( "invalid" );
        CORE::CDataNode node;
        ASSERT_FALSE( invalid.SaveConfig( node ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition: a newer version is read and the members it does not know are ignored" )
    try
    {
        CORE::CDataNode document( "document" );
        document.SetAttribute( "format", "gupbt" );
        document.SetAttribute( "version", (UInt32) 9 );
        document.SetAttribute( "name", "future" );
        document.SetAttribute( "somethingNew", "value" );
        CORE::CDataNode* root = document.AddChild( "root", GUCEF_DATATYPE_OBJECT );
        root->SetAttribute( "type", "wait" );
        root->SetAttribute( "name", "pause" );
        root->SetAttribute( "somethingElse", "value" );
        BEHAVETREE::CBehaviorTreeDefinition tree;
        ASSERT_TRUE( tree.LoadConfig( document ) );
        ASSERT_TRUE( tree.GetName() == "future" );
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_WAIT == tree.GetRoot()->GetNodeType() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: named <name>.gupbt.<codec>, the last extension selects the codec" )
    try
    {
        ASSERT_TRUE( "patrol.gupbt.json" == BEHAVETREE::CBehaviorTreeDefinition::MakeFileName( "patrol" ) );
        ASSERT_TRUE( "patrol.gupbt.dnc" == BEHAVETREE::CBehaviorTreeDefinition::MakeFileName( "patrol", "dnc" ) );
        BEHAVETREE::CBehaviorTreeDefinition tree;
        ASSERT_FALSE( tree.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupbt.dnc" ) ) );
        ASSERT_FALSE( tree.LoadFromFile( TempFileName( "gucefBEHAVETREE_test_missing.gupbt.nosuchcodec" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: round trip through the binary data node codec" )
    try
    {
        const BEHAVETREE::CBehaviorTreeDefinition tree = BuildTree();
        BEHAVETREE::CBehaviorTreeDefinition loaded;
        ASSERT_TRUE( RoundTripThroughFile( tree, TempFileName( BEHAVETREE::CBehaviorTreeDefinition::MakeFileName( "gucefBEHAVETREE_test_bt", "dnc" ) ), loaded ) );
        ASSERT_TRUE( tree == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Definition file: round trip through the json text form" )
    try
    {
        ASSERT_TRUE( EnsureJsonCodec() );
        const BEHAVETREE::CBehaviorTreeDefinition tree = BuildTree();
        BEHAVETREE::CBehaviorTreeDefinition loaded;
        ASSERT_TRUE( RoundTripThroughFile( tree, TempFileName( BEHAVETREE::CBehaviorTreeDefinition::MakeFileName( "gucefBEHAVETREE_test_bt" ) ), loaded ) );
        ASSERT_TRUE( tree == loaded );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Registry: trees are found by name, a tree without a name is refused" )
    try
    {
        BEHAVETREE::CBehaviorTreeRegistry registry;
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr found;
        ASSERT_FALSE( registry.Find( "patrol", found ) );
        ASSERT_FALSE( registry.Register( BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr() ) );
        ASSERT_FALSE( registry.Register( BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition() ) ) );

        ASSERT_TRUE( registry.Register( BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( BuildTree() ) ) ) );
        ASSERT_TRUE( registry.Find( "patrol", found ) );
        ASSERT_TRUE( found->GetBlackboardName() == "wolf" );
        ASSERT_TRUE( registry.Unregister( "patrol" ) );
        ASSERT_FALSE( registry.Unregister( "patrol" ) );
        ASSERT_FALSE( registry.Find( "patrol", found ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tree import: guards combine tests with all, any and not, external classes are counted, places, comments and keys complete the documents" )
    try
    {
        BEHAVETREE::CBehaveTreeImport result( "guard" );
        CORE::CDataNode parameters( "parameters" );
        parameters.SetAttribute( "speed", CORE::CString( "3" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr task = result.MakeExternal( "Attack", "attack", parameters, false );
        result.SetPlace( task, 10.0f, 20.0f );
        result.AddComment( task, "one" );
        result.AddComment( task, "two" );
        result.AddComment( task, "" );

        BEHAVETREE::CBehaveTreeImport::TDecoratorVector tests;
        BEHAVETREE::CBehaviorTreeDecoratorDefinition test( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
        test.SetCondition( BEHAVETREE::CBlackboardCondition( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET ) );
        tests.push_back( test );
        ASSERT_TRUE( BEHAVETREE::CBehaveTreeImport::Guard( task, tests, false, true ).GetPointer() == task.GetPointer() );
        ASSERT_TRUE( 1 == task->GetDecorators().size() && task->GetDecorators()[ 0 ].IsConditionInverted() && task->GetDecoratorOps().empty() );
        test.SetCondition( BEHAVETREE::CBlackboardCondition( "Target", BEHAVETREE::BLACKBOARDOPERATION_SET ) );
        tests.push_back( test );
        // the task has a decorator of its own: a sequence around it takes the combination
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr guarded = BEHAVETREE::CBehaveTreeImport::Guard( task, tests, false, true );
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SEQUENCE == guarded->GetNodeType() && 1 == guarded->GetChildren().size() && 2 == guarded->GetDecorators().size() );
        ASSERT_TRUE( 4 == guarded->GetDecoratorOps().size() );
        ASSERT_TRUE( BEHAVETREE::BTDECORATORLOGIC_NOT == guarded->GetDecoratorOps()[ 0 ].GetOperation() && BEHAVETREE::BTDECORATORLOGIC_OR == guarded->GetDecoratorOps()[ 1 ].GetOperation() && 2 == guarded->GetDecoratorOps()[ 1 ].GetNumber() );
        BEHAVETREE::CBehaviorTreeNodeDefinition::TResultVector results( 2, 0 );
        ASSERT_TRUE( guarded->CombineDecoratorResults( results ) );
        results[ 1 ] = 1;
        ASSERT_FALSE( guarded->CombineDecoratorResults( results ) );

        result.GetTree().SetRoot( guarded );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL ) );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );
        CORE::CString problem;
        ASSERT_TRUE( result.Finish( problem ) );
        ASSERT_TRUE( 1 == result.GetNotes().size() && 2 == result.GetBlackboard().GetKeys().size() && "guard" == result.GetTree().GetBlackboardName() );
        ASSERT_TRUE( 1 == result.GetExternalClassCounts().size() && 2 == result.GetNodeCount() );
        ASSERT_TRUE( 1 == result.GetViewData().GetNodes().size() && "0/0" == result.GetViewData().GetNodes()[ 0 ].GetPath() );
        ASSERT_TRUE( 1 == result.GetViewData().GetNotes().size() && "one\ntwo" == result.GetViewData().GetNotes()[ 0 ].GetText() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tree import: properties of a source node become parameters, numbers with keys, comparisons and assignments by the type of the key" )
    try
    {
        BEHAVETREE::TBehaveSourceNodeNoLockPtr source = BEHAVETREE::CBehaveSourceNode::Make( "Other.Engine.SetFlag`1[[System.Single]]", "set" );
        ASSERT_TRUE( "SetFlag" == source->GetShortClassName() );
        source->SetPlace( 5.0f, 6.0f );
        source->SetComment( "why" );
        source->SetField( BEHAVETREE::CBehaveSourceField( "isFast", "bool", CORE::CVariant( false ) ) );
        source->SetField( BEHAVETREE::CBehaveSourceField( "speed", "float", CORE::CVariant( 2.5f ) ) );
        source->SetField( BEHAVETREE::CBehaveSourceField( "nothing", "object", CORE::CVariant() ) );
        BEHAVETREE::CBehaveSourceField linked( "time", "float", CORE::CVariant( 3.0f ) );
        linked.SetKeyName( "Delay" );
        source->SetField( linked );
        BEHAVETREE::CBehaveSourceField composed( "size", "vector", CORE::CVariant() );
        CORE::CDataNode data( "size" );
        data.SetAttribute( "x", 1.0f );
        composed.SetData( data );
        source->SetField( composed );
        ASSERT_TRUE( source->HasField( "isfast" ) && !source->HasField( "nothing" ) && 2.5f == source->GetNumber( "speed", 0.0f ) && !source->GetFlag( "isFast", true ) );

        BEHAVETREE::CBehaveTreeImport result( "values" );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL ) );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Delay", BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Pace", BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT ) );
        result.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr external = result.MakeExternal( *source, true );
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE == external->GetNodeType() );
        const CORE::CDataNode& parameters = external->GetParameters();
        ASSERT_TRUE( !BEHAVETREE::CBehaveConfigSupport::ReadBool( parameters, "isFast", true ) && "Delay" == BEHAVETREE::CBehaveConfigSupport::ReadString( parameters, "timeKey" ) );
        ASSERT_TRUE( 3.0f == BEHAVETREE::CBehaveConfigSupport::ReadFloat( parameters, "time", 0.0f ) && GUCEF_NULL != parameters.FindChild( "size" ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = result.MakeNode( BEHAVETREE::BTNODETYPE_WAIT, *source );
        BEHAVETREE::CBehaveTreeImport::SetNumber( wait, "waitTime", *source, "time", 1.0f );
        ASSERT_TRUE( "Delay" == BEHAVETREE::CBehaveConfigSupport::ReadString( wait->GetParameters(), "waitTimeKey" ) );

        BEHAVETREE::CBehaviorTreeDecoratorDefinition test;
        ASSERT_TRUE( result.MakeComparison( "Alert", BEHAVETREE::BLACKBOARDOPERATION_EQUAL, *source, "isFast", test ) );
        ASSERT_TRUE( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD == test.GetDecoratorType() && 0 == test.GetCondition().GetIntValue() );
        ASSERT_TRUE( result.MakeComparison( "Pace", BEHAVETREE::BLACKBOARDOPERATION_LESS, *source, "time", test ) );
        ASSERT_TRUE( BEHAVETREE::CBehaveBuiltInTasks::CompareKeysClass == test.GetClassName() );
        ASSERT_TRUE( result.MakeComparison( "Target", BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL, *source, "nothing", test ) );
        ASSERT_TRUE( BEHAVETREE::BLACKBOARDOPERATION_SET == test.GetCondition().GetOperation() );
        ASSERT_FALSE( result.MakeComparison( "Target", BEHAVETREE::BLACKBOARDOPERATION_LESS, *source, "speed", test ) );

        ASSERT_TRUE( BEHAVETREE::CBehaveBuiltInTasks::CopyValueClass == result.MakeSetValue( "Pace", *source, "time" )->GetClassName() );
        ASSERT_TRUE( BEHAVETREE::CBehaveBuiltInTasks::SetValueClass == result.MakeSetValue( "Pace", *source, "speed" )->GetClassName() );
        ASSERT_TRUE( "false" == BEHAVETREE::CBehaveConfigSupport::ReadString( result.MakeSetValue( "Alert", *source, "isFast" )->GetParameters(), "value" ) );
        ASSERT_TRUE( BEHAVETREE::CBehaveBuiltInTasks::ClearValueClass == result.MakeSetValue( "Target", *source, "nothing" )->GetClassName() );
        ASSERT_TRUE( result.MakeSetValue( "Target", *source, "size" ).IsNULL() && result.MakeSetValue( "Unknown", *source, "speed" ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/


void
PerformBehaveBehaviorTreeDefinitionTests( void )
{
    GUCEF::PerformBehaveBehaviorTreeDefinitionTests();
}
