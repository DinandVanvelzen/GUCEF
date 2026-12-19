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


#include "TestBehaveBehaviorTreeRuntime.h"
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

/** The keys the trees of the tests use */
static BEHAVETREE::CBlackboardDefinition
MakeBlackboardDefinition( void )
{GUCEF_TRACE;

    BEHAVETREE::CBlackboardDefinition definition( "test" );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Goal", BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Count", BEHAVETREE::BLACKBOARDKEYTYPE_INT ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Mode", BEHAVETREE::BLACKBOARDKEYTYPE_ENUM ) );
    definition.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Label", BEHAVETREE::BLACKBOARDKEYTYPE_STRING ) );
    return definition;
}

/*-------------------------------------------------------------------------*/

static BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
Node( const BEHAVETREE::TBehaviorTreeNodeType nodeType, const CORE::CString& name )
{GUCEF_TRACE;

    return BEHAVETREE::CBehaviorTreeNodeDefinition::Make( nodeType, name );
}

/*-------------------------------------------------------------------------*/

/** A node that runs the external task of the class */
static BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
Task( const CORE::CString& name, const CORE::CString& className )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, name );
    node->SetClassName( className );
    return node;
}

/*-------------------------------------------------------------------------*/

/** A decorator that tests a blackboard key */
static BEHAVETREE::CBehaviorTreeDecoratorDefinition
Decorator( const CORE::CString& key, const BEHAVETREE::TBlackboardOperation operation, const BEHAVETREE::TBehaviorTreeFlowAbortMode abortMode )
{GUCEF_TRACE;

    BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
    decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
    decorator.SetCondition( BEHAVETREE::CBlackboardCondition( key, operation ) );
    decorator.SetFlowAbortMode( abortMode );
    return decorator;
}

/*-------------------------------------------------------------------------*/

static BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr
MakeTree( const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr& root )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "test" ) );
    tree->SetRoot( root );
    return tree;
}

/*-------------------------------------------------------------------------*/

void
PerformBehaveBehaviorTreeRuntimeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.BehaviorTreeRuntime" );

    GUCEF_TESTFW_TESTCASE( "Sequence: runs the children in order and succeeds when all succeed" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( 1 == b->startCount );
        ASSERT_FALSE( instance.IsRunning() );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.GetLastResult() );
        ASSERT_TRUE( 3 == instance.GetNodeCount() );
        // a finished tree starts again on the next update
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: stops at the first child that fails and fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( 0 == b->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Selector: stops at the first child that succeeds and fails when none does" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* c = rig.AddTask( "C", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->AddChild( Task( "c", "C" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( 1 == b->startCount );
        ASSERT_TRUE( 0 == c->startCount );

        b->startResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        c->startResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == c->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Task: keeps running over updates until the handler gives its result" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 2, BEHAVETREE::BEHAVENODESTATUS_FAILED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "work", "Work" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( instance.IsRunning() );
        ASSERT_TRUE( instance.IsNodeRunning( "work" ) );
        ASSERT_TRUE( instance.IsNodeRunning( "root" ) );
        ASSERT_FALSE( instance.IsNodeRunning( "other" ) );
        ASSERT_TRUE( 0 == work->tickCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == work->tickCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == work->tickCount );
        ASSERT_FALSE( instance.IsRunning() );
        GUCEF::vector< CORE::CString > names;
        instance.GetRunningNodeNames( names );
        ASSERT_TRUE( names.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Task: aborting a running tree aborts the task once and the tree is not running" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "work", "Work" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        instance.Abort();
        ASSERT_TRUE( 1 == work->abortCount );
        ASSERT_FALSE( instance.IsRunning() );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_INACTIVE == instance.GetLastResult() );
        instance.Abort();
        ASSERT_TRUE( 1 == work->abortCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == work->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Task: a handler that is not registered fails the node and is reported once" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( Task( "missing", "NoSuchTask" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_FALSE( rig.tasks.MarkMissingReported( "task", "NoSuchTask" ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( rig.tasks.MarkMissingReported( "task", "OtherTask" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Task: a tree without a root fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "empty" ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_FALSE( instance.IsRunning() );
        ASSERT_TRUE( 0 == instance.GetNodeCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wait: succeeds when the time has passed, the update that enters the node does not count" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = Node( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        wait->SetParameter( "waitTime", 1.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( wait );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 10.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.5f ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr none = Node( BEHAVETREE::BTNODETYPE_WAIT, "none" );
        none->SetParameter( "waitTime", 0.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr noWait = MakeTree( none );
        BEHAVETREE::CBehaviorTreeInstance noWaitInstance( noWait, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == noWaitInstance.Update( 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wait: the random deviation is seeded, bounded and differs between seeds" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = Node( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        wait->SetParameter( "waitTime", 10.0f );
        wait->SetParameter( "randomDeviation", 5.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( wait );

        GUCEF::vector< UInt32 > durations;
        for ( UInt64 seed=1; seed<=8; ++seed )
        {
            BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, seed );
            UInt32 updates = 0;
            while ( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) && updates < 1000 )
                ++updates;
            durations.push_back( updates );
            ASSERT_TRUE( updates >= 45 && updates <= 155 );

            BEHAVETREE::CBehaviorTreeInstance again( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, seed );
            UInt32 updatesAgain = 0;
            while ( BEHAVETREE::BEHAVENODESTATUS_RUNNING == again.Update( 0.1f ) && updatesAgain < 1000 )
                ++updatesAgain;
            ASSERT_TRUE( updates == updatesAgain );
        }
        bool isDifferent = false;
        for ( size_t i=1; i<durations.size(); ++i )
            if ( durations[ i ] != durations[ 0 ] )
                isDifferent = true;
        ASSERT_TRUE( isDifferent );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorator: a blackboard condition gates a node, an inverted condition does the opposite" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* guarded = rig.AddTask( "Guarded", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* fallback = rig.AddTask( "Fallback", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "first", "Guarded" );
        first->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        root->AddChild( first );
        root->AddChild( Task( "second", "Fallback" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == guarded->startCount );
        ASSERT_TRUE( 1 == fallback->startCount );

        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == guarded->startCount );
        ASSERT_TRUE( 1 == fallback->startCount );

        BEHAVETREE::CBehaviorTreeDecoratorDefinition inverted = Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE );
        inverted.SetConditionInverted( true );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr otherRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "otherRoot" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr gated = Task( "gated", "Guarded" );
        gated->AddDecorator( inverted );
        otherRoot->AddChild( gated );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr otherTree = MakeTree( otherRoot );
        BEHAVETREE::CBehaviorTreeInstance otherInstance( otherTree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == otherInstance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == otherInstance.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorator: the decorator of the root decides whether the tree runs" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        root->AddChild( Task( "work", "Work" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == work->startCount );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == work->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorator: the operations combine several decorators" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr gated = Task( "gated", "Work" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition count = Decorator( "Count", BEHAVETREE::BLACKBOARDOPERATION_EQUAL, BEHAVETREE::BTFLOWABORT_NONE );
        BEHAVETREE::CBlackboardCondition countIsOne( "Count", BEHAVETREE::BLACKBOARDOPERATION_EQUAL );
        countIsOne.SetIntValue( 1 );
        count.SetCondition( countIsOne );
        gated->AddDecorator( count );
        gated->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        // count or not alert
        gated->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_OR, 2 ) );
        gated->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 0 ) );
        gated->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_NOT, 1 ) );
        gated->AddDecoratorOp( BEHAVETREE::CBehaviorTreeDecoratorOp( BEHAVETREE::BTDECORATORLOGIC_TEST, 1 ) );
        root->AddChild( gated );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        // count is not set and alert is not set: the negated alert holds
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        rig.blackboard.SetInt( "Count", 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == work->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorator: an external decorator asks its handler and a missing handler fails the node" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestDecoratorHandler decider;
        rig.tasks.RegisterDecorator( "Decide", &decider );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr gated = Task( "gated", "Work" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition external;
        external.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
        external.SetClassName( "Decide" );
        gated->AddDecorator( external );
        root->AddChild( gated );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        decider.result = false;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == decider.callCount );
        ASSERT_TRUE( 0 == work->startCount );
        decider.result = true;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == work->startCount );

        rig.tasks.UnregisterDecorator( "Decide" );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_FALSE( rig.tasks.MarkMissingReported( "decorator", "Decide" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flow abort self: a running node is aborted when its condition stops to hold" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr guarded = Task( "guarded", "Work" );
        guarded->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_SELF ) );
        root->AddChild( guarded );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == work->abortCount );
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == work->abortCount );
        ASSERT_FALSE( instance.IsRunning() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flow abort none: a running node keeps running when its condition stops to hold" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr guarded = Task( "guarded", "Work" );
        guarded->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        root->AddChild( guarded );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == work->abortCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flow abort lower priority: a lower priority branch is replaced when the condition starts to hold" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* high = rig.AddTask( "High" );
        CTestTaskHandler* low = rig.AddTask( "Low" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "high", "High" );
        first->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_LOWER_PRIORITY ) );
        root->AddChild( first );
        root->AddChild( Task( "low", "Low" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( instance.IsNodeRunning( "low" ) );
        ASSERT_FALSE( instance.IsNodeRunning( "high" ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == low->abortCount );

        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == low->abortCount );
        ASSERT_TRUE( 1 == high->startCount );
        ASSERT_TRUE( instance.IsNodeRunning( "high" ) );
        ASSERT_FALSE( instance.IsNodeRunning( "low" ) );

        // the decorator only watches the lower priority siblings, the node itself keeps running
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == high->abortCount );
        ASSERT_TRUE( instance.IsNodeRunning( "high" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flow abort both: the node is aborted when the condition stops to hold and the flow moves on" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* high = rig.AddTask( "High" );
        CTestTaskHandler* low = rig.AddTask( "Low" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "high", "High" );
        first->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_BOTH ) );
        root->AddChild( first );
        root->AddChild( Task( "low", "Low" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( instance.IsNodeRunning( "high" ) );
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == high->abortCount );
        ASSERT_FALSE( instance.IsNodeRunning( "high" ) );
        ASSERT_TRUE( instance.IsNodeRunning( "low" ) );
        ASSERT_TRUE( 1 == low->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Observer notify: on value change restarts for a changed value, on result change only for a changed result" )
    try
    {
        for ( int variant=0; variant<2; ++variant )
        {
            const bool isValueChange = 0 == variant;
            CTestTreeRig rig( MakeBlackboardDefinition() );
            CTestTaskHandler* high = rig.AddTask( "High", BEHAVETREE::BEHAVENODESTATUS_FAILED );
            CTestTaskHandler* low = rig.AddTask( "Low" );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "high", "High" );
            BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator = Decorator( "Count", BEHAVETREE::BLACKBOARDOPERATION_GREATER, BEHAVETREE::BTFLOWABORT_LOWER_PRIORITY );
            BEHAVETREE::CBlackboardCondition condition( "Count", BEHAVETREE::BLACKBOARDOPERATION_GREATER );
            condition.SetIntValue( 0 );
            decorator.SetCondition( condition );
            decorator.SetObserverNotify( isValueChange ? BEHAVETREE::BTOBSERVERNOTIFY_ON_VALUE_CHANGE : BEHAVETREE::BTOBSERVERNOTIFY_ON_RESULT_CHANGE );
            first->AddDecorator( decorator );
            root->AddChild( first );
            root->AddChild( Task( "low", "Low" ) );
            const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
            BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );

            rig.blackboard.SetInt( "Count", 1 );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
            ASSERT_TRUE( 1 == high->startCount );
            ASSERT_TRUE( instance.IsNodeRunning( "low" ) );

            rig.blackboard.SetInt( "Count", 2 );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
            ASSERT_TRUE( ( isValueChange ? 2 : 1 ) == high->startCount );
            ASSERT_TRUE( ( isValueChange ? 1 : 0 ) == low->abortCount );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parallel: the main task decides and the background tree is aborted when it finishes" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* mainTask = rig.AddTask( "Main", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 2, BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* background = rig.AddTask( "Background" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "root" );
        root->AddChild( Task( "main", "Main" ) );
        root->AddChild( Task( "background", "Background" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( instance.IsNodeRunning( "main" ) && instance.IsNodeRunning( "background" ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == background->abortCount );
        ASSERT_TRUE( 0 == mainTask->abortCount );
        ASSERT_FALSE( instance.IsRunning() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parallel: with the delayed finish mode the background tree runs to its end" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        rig.AddTask( "Main", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 1, BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* background = rig.AddTask( "Background", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 3, BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "root" );
        root->SetParameter( "finishMode", "delayed" );
        root->AddChild( Task( "main", "Main" ) );
        root->AddChild( Task( "background", "Background" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        // the main task finishes with a failure, the background tree goes on
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_FALSE( instance.IsNodeRunning( "main" ) );
        ASSERT_TRUE( instance.IsNodeRunning( "background" ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == background->abortCount );
        ASSERT_FALSE( instance.IsRunning() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parallel: a parallel node without two children fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        rig.AddTask( "Main" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "root" );
        root->AddChild( Task( "main", "Main" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Service: is activated with the node, ticks at its interval and is deactivated when the node ends" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestServiceHandler service;
        rig.tasks.RegisterService( "Watch", &service );
        rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 5, BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::CBehaviorTreeServiceDefinition definition;
        definition.SetClassName( "Watch" );
        definition.SetInterval( 1.0f );
        root->AddService( definition );
        root->AddChild( Task( "work", "Work" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.4f ) );
        ASSERT_TRUE( 1 == service.activateCount );
        ASSERT_TRUE( 0 == service.tickCount );
        instance.Update( 0.4f );
        instance.Update( 0.4f );
        ASSERT_TRUE( 0 == service.tickCount );
        instance.Update( 0.4f );
        ASSERT_TRUE( 1 == service.tickCount );
        ASSERT_TRUE( IsNear( 1.2f, service.elapsedSeconds, 0.01f ) );
        ASSERT_TRUE( 0 == service.deactivateCount );
        instance.Abort();
        ASSERT_TRUE( 1 == service.deactivateCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Service: a service without a handler is reported once and the node still runs" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* work = rig.AddTask( "Work", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::CBehaviorTreeServiceDefinition definition;
        definition.SetClassName( "NoSuchService" );
        root->AddService( definition );
        root->AddChild( Task( "work", "Work" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == work->startCount );
        ASSERT_FALSE( rig.tasks.MarkMissingReported( "service", "NoSuchService" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move to: asks the agent for the movement to the goal and follows its progress" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" );
        move->SetParameter( "key", "Goal" );
        move->SetParameter( "acceptableRadius", 2.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        // the goal is not set
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == rig.agent.moveRequestCount );

        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 10.0f, 20.0f, 30.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == rig.agent.moveRequestCount );
        ASSERT_TRUE( MATH::TFloat32Vector3D( 10.0f, 20.0f, 30.0f ) == rig.agent.lastRequest.GetGoalLocation() );
        ASSERT_TRUE( IsNear( 2.0f, rig.agent.lastRequest.GetAcceptableRadius() ) );
        ASSERT_FALSE( rig.agent.lastRequest.HasGoalObject() );
        ASSERT_TRUE( rig.agent.lastRequest.IsPathfindingUsed() );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == rig.agent.moveRequestCount );

        rig.agent.FinishMoves( BEHAVETREE::BEHAVEMOVESTATUS_SUCCEEDED );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );

        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.agent.FinishMoves( BEHAVETREE::BEHAVEMOVESTATUS_FAILED );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );

        rig.agent.isMoveAccepted = false;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move to: an object as goal gives the object and its location, a key of another type fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" );
        move->SetParameter( "key", "Target" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.agent.objectLocations[ 7 ] = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
        rig.blackboard.SetObject( "Target", 7 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( rig.agent.lastRequest.HasGoalObject() );
        ASSERT_TRUE( 7 == rig.agent.lastRequest.GetGoalObjectId() );
        ASSERT_TRUE( MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f ) == rig.agent.lastRequest.GetGoalLocation() );
        instance.Abort();

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wrong = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "wrong" );
        wrong->SetParameter( "key", "Count" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr wrongTree = MakeTree( wrong );
        BEHAVETREE::CBehaviorTreeInstance wrongInstance( wrongTree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetInt( "Count", 3 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == wrongInstance.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move directly toward: does not use the path finding of the agent" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_DIRECTLY_TOWARD, "move" );
        move->SetParameter( "key", "Goal" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 1.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_FALSE( rig.agent.lastRequest.IsPathfindingUsed() );
        ASSERT_FALSE( rig.agent.lastRequest.IsGoalLocationProjected() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move to: aborting the tree aborts the movement of the agent" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" );
        move->SetParameter( "key", "Goal" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 1.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        instance.Abort();
        ASSERT_TRUE( 1 == rig.agent.abortedMoveCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move to: a goal that moves is followed when the key is observed and the change is larger than the tolerance" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" );
        move->SetParameter( "key", "Goal" );
        move->SetParameter( "acceptableRadius", 2.0f );
        move->SetParameter( "observeBlackboardValue", true );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );

        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 10.5f, 0.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == rig.agent.moveRequestCount );

        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 40.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == rig.agent.moveRequestCount );
        ASSERT_TRUE( 1 == rig.agent.abortedMoveCount );
        ASSERT_TRUE( MATH::TFloat32Vector3D( 40.0f, 0.0f, 0.0f ) == rig.agent.lastRequest.GetGoalLocation() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Move to: a goal that moves is not followed when the key is not observed" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr move = Node( BEHAVETREE::BTNODETYPE_MOVE_TO, "move" );
        move->SetParameter( "key", "Goal" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( move );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.blackboard.SetVector( "Goal", MATH::TFloat32Vector3D( 400.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == rig.agent.moveRequestCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: runs the tree of the registry as a sub tree on the same blackboard and agent" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* inner = rig.AddTask( "Inner", BEHAVETREE::BEHAVENODESTATUS_RUNNING, 1, BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* after = rig.AddTask( "After", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "subRoot" );
        subRoot->AddChild( Task( "innerTask", "Inner" ) );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr subTree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "sub" ) );
        subTree->SetRoot( subRoot );
        ASSERT_TRUE( rig.trees.Register( subTree ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr run = Node( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, "run" );
        run->SetParameter( "tree", "sub" );
        root->AddChild( run );
        root->AddChild( Task( "afterTask", "After" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == inner->startCount );
        ASSERT_TRUE( 0 == after->startCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == after->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: aborting the tree aborts the sub tree and a tree that is not registered fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* inner = rig.AddTask( "Inner" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "subRoot" );
        subRoot->AddChild( Task( "innerTask", "Inner" ) );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr subTree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "sub" ) );
        subTree->SetRoot( subRoot );
        rig.trees.Register( subTree );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr run = Node( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, "run" );
        run->SetParameter( "tree", "sub" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( run );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        instance.Abort();
        ASSERT_TRUE( 1 == inner->abortCount );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr lost = Node( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, "lost" );
        lost->SetParameter( "tree", "nosuchtree" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr lostTree = MakeTree( lost );
        BEHAVETREE::CBehaviorTreeInstance lostInstance( lostTree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == lostInstance.Update( 0.1f ) );
        ASSERT_FALSE( rig.tasks.MarkMissingReported( "behavior tree", "nosuchtree" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Instance: a tree loaded from a document runs the same as the one that was built" )
    try
    {
        ASSERT_TRUE( EnsureJsonCodec() );
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        BEHAVETREE::CBehaviorTreeDefinition built( "loaded" );
        built.SetRoot( root );
        const CORE::CString path = TempFileName( BEHAVETREE::CBehaviorTreeDefinition::MakeFileName( "gucefBEHAVETREE_test_run" ) );
        CORE::DeleteFile( path );
        ASSERT_TRUE( built.SaveToFile( path ) );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition() );
        const bool isLoaded = tree->LoadFromFile( path );
        CORE::DeleteFile( path );
        ASSERT_TRUE( isLoaded );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( 1 == b->startCount );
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
PerformBehaveBehaviorTreeRuntimeTests( void )
{
    GUCEF::PerformBehaveBehaviorTreeRuntimeTests();
}
