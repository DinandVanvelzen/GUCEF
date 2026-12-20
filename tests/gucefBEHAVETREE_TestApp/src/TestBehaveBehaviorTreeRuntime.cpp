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

/** A node that runs the tree of the name */
static BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
RunTree( const CORE::CString& name, const CORE::CString& treeName )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_RUN_BEHAVIOR, name );
    node->SetParameter( "tree", treeName );
    return node;
}

/*-------------------------------------------------------------------------*/

/** A tree of the name, registered so that run behavior nodes find it */
static BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr
RegisterTree( BEHAVETREE::CBehaviorTreeRegistry& trees, const CORE::CString& name, const BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr& root )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( name ) );
    tree->SetRoot( root );
    trees.Register( tree );
    return tree;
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

    GUCEF_TESTFW_TESTCASE( "Run behavior: a tree that runs itself in the same update fails instead of nesting without end" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.startLimit = 500;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "step", "Step" ) );
        root->AddChild( RunTree( "again", "loop" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = RegisterTree( rig.trees, "loop", root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( handler.startedNodeIds.size() < 100 );
        ASSERT_FALSE( instance.IsRunning() );

        const size_t startCount = handler.startedNodeIds.size();
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 * startCount == handler.startedNodeIds.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: trees that run each other from several nodes fail after a limited number of starts" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.startLimit = 5000;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr firstRoot = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "firstRoot" );
        firstRoot->AddChild( RunTree( "second1", "second" ) );
        firstRoot->AddChild( RunTree( "second2", "second" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = RegisterTree( rig.trees, "first", firstRoot );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr choice = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "choice" );
        choice->AddChild( RunTree( "first1", "first" ) );
        choice->AddChild( RunTree( "first2", "first" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr secondRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "secondRoot" );
        secondRoot->AddChild( Task( "step", "Step" ) );
        secondRoot->AddChild( choice );
        RegisterTree( rig.trees, "second", secondRoot );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( handler.startedNodeIds.size() < 1000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: a tree that waits before it runs itself fails when it nests too deep" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.startLimit = 500;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = Node( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        wait->SetParameter( "waitTime", "0.1" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( wait );
        root->AddChild( Task( "step", "Step" ) );
        root->AddChild( RunTree( "again", "loop" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = RegisterTree( rig.trees, "loop", root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        BEHAVETREE::TBehaveNodeStatus result = instance.Update( 0.2f );
        for ( UInt32 i=0; i<1000 && BEHAVETREE::BEHAVENODESTATUS_RUNNING == result; ++i )
            result = instance.Update( 0.2f );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == result );
        ASSERT_TRUE( handler.startedNodeIds.size() < 100 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: a tree that runs itself a few times and then stops gives its result" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        CTestTaskHandler* done = rig.AddTask( "Done", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        handler.startLimit = 6;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr again = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "again" );
        again->AddChild( Task( "step", "Step" ) );
        again->AddChild( RunTree( "run", "loop" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( again );
        root->AddChild( Task( "done", "Done" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = RegisterTree( rig.trees, "loop", root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 6 == handler.startedNodeIds.size() );
        ASSERT_TRUE( 1 == done->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: a tree that nests too deep does not stop the trees beside it" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.startLimit = 500;
        CTestTaskHandler* safe = rig.AddTask( "Safe", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr loopRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "loopRoot" );
        loopRoot->AddChild( Task( "step", "Step" ) );
        loopRoot->AddChild( RunTree( "again", "loop" ) );
        RegisterTree( rig.trees, "loop", loopRoot );
        RegisterTree( rig.trees, "safe", Task( "safeTask", "Safe" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( RunTree( "runLoop", "loop" ) );
        root->AddChild( RunTree( "runSafe", "safe" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == safe->startCount );
        ASSERT_TRUE( handler.startedNodeIds.size() < 100 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: the nodes of a tree and of its sub trees have different ids for the handlers" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.ticksUntilDone = 2;
        RegisterTree( rig.trees, "innermost", Task( "innermostTask", "Step" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "subRoot" );
        subRoot->SetParameter( "finishMode", "delayed" );
        subRoot->AddChild( Task( "subTask", "Step" ) );
        subRoot->AddChild( RunTree( "runInnermost", "innermost" ) );
        RegisterTree( rig.trees, "sub", subRoot );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "root" );
        root->SetParameter( "finishMode", "delayed" );
        root->AddChild( Task( "rootTask", "Step" ) );
        root->AddChild( RunTree( "runSub", "sub" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 3 == handler.startedNodeIds.size() );
        ASSERT_TRUE( 1 == handler.startedNodeIds[ 0 ] );
        ASSERT_TRUE( 3 == handler.ticksByNode.size() );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == handler.unknownNodeCount );

        // the nodes keep their ids when the trees start again
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 6 == handler.startedNodeIds.size() );
        for ( size_t i=0; i<3; ++i )
            ASSERT_TRUE( handler.startedNodeIds[ i ] == handler.startedNodeIds[ i + 3 ] );
        instance.Abort();
        ASSERT_TRUE( 3 == handler.abortedNodeIds.size() );
        ASSERT_TRUE( 0 == handler.unknownNodeCount );
        ASSERT_TRUE( handler.ticksByNode.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run behavior: decorators and services of a sub tree get the id of their node" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestNodeStateTaskHandler handler;
        rig.tasks.RegisterTask( "Step", &handler );
        handler.ticksUntilDone = 3;
        CTestDecoratorHandler decide;
        rig.tasks.RegisterDecorator( "Decide", &decide );
        CTestServiceHandler watch;
        rig.tasks.RegisterService( "Watch", &watch );

        BEHAVETREE::CBehaviorTreeDecoratorDefinition decorator;
        decorator.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
        decorator.SetClassName( "Decide" );
        BEHAVETREE::CBehaviorTreeServiceDefinition service;
        service.SetClassName( "Watch" );
        service.SetInterval( 0.1f );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subTask = Task( "subTask", "Step" );
        subTask->AddDecorator( decorator );
        subTask->AddService( service );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "subRoot" );
        subRoot->AddChild( subTask );
        RegisterTree( rig.trees, "sub", subRoot );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( RunTree( "runSub", "sub" ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.2f ) );
        ASSERT_TRUE( 1 == handler.startedNodeIds.size() );
        const UInt32 nodeId = handler.startedNodeIds[ 0 ];
        ASSERT_TRUE( 2 == nodeId );
        ASSERT_TRUE( nodeId == decide.lastNodeId );
        ASSERT_TRUE( nodeId == watch.activatedNodeId );
        ASSERT_TRUE( nodeId == watch.tickedNodeId );
        instance.Abort();
        ASSERT_TRUE( nodeId == watch.deactivatedNodeId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Repeat: runs the node the number of times, once per update, and gives the last result" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        repeat.SetParameter( "count", 3.0f );
        root->AddDecorator( repeat );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( instance.IsRunning() );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 3 == a->startCount );
        ASSERT_FALSE( instance.IsRunning() );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 4 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Repeat: without a count it goes on until the node fails, succeeds or its condition stops to hold" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        repeat.SetParameter( "stopOnFailure", true );
        repeat.SetCondition( BEHAVETREE::CBlackboardCondition( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET ) );
        root->AddDecorator( repeat );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetBool( "Alert", true );
        for ( UInt32 i=0; i<20; ++i )
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", false );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 23 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Repeat: stops after its time and tests the conditions of the node before every run" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        repeat.SetParameter( "timeLimit", 1.0f );
        root->AddDecorator( repeat );
        root->AddDecorator( Decorator( "Target", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.25f ) );
        ASSERT_TRUE( 0 == a->startCount );
        rig.blackboard.SetObject( "Target", 7 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.25f ) );
        ASSERT_TRUE( 5 == a->startCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        rig.blackboard.ClearValue( "Target" );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.25f ) );
        ASSERT_TRUE( 6 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Repeat: a node that waits for its next run is aborted without calling its task" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        CTestServiceHandler service;
        rig.tasks.RegisterService( "Watch", &service );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "b", "B" );
        first->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_LOWER_PRIORITY ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr second = Task( "a", "A" );
        second->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_REPEAT ) );
        BEHAVETREE::CBehaviorTreeServiceDefinition watch;
        watch.SetClassName( "Watch" );
        second->AddService( watch );
        root->AddChild( first );
        root->AddChild( second );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == a->startCount );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == b->startCount );
        ASSERT_TRUE( 2 == a->startCount );
        ASSERT_TRUE( 0 == a->abortCount );
        ASSERT_TRUE( service.activateCount == service.deactivateCount );
        ASSERT_FALSE( instance.IsNodeRunning( "a" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Repeat: an inner repeat starts to count again with every run of the outer one" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition outer( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        outer.SetParameter( "count", 2.0f );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition inner( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        inner.SetParameter( "count", 3.0f );
        root->AddDecorator( outer );
        root->AddDecorator( inner );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 6 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooldown: refuses the node until the time passed, also after an abort" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        cooldown.SetParameter( "seconds", 1.0f );
        root->AddDecorator( cooldown );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.5f ) );
        ASSERT_TRUE( 2 == a->startCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.75f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_RUNNING;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.25f ) );
        instance.Abort();
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( 4 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooldown: starts after a success only, starts cooled and does not start on an abort when asked to" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        cooldown.SetParameter( "seconds", 1.0f );
        cooldown.SetParameter( "onSuccessOnly", true );
        cooldown.SetParameter( "startCooled", true );
        root->AddDecorator( cooldown );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( 0 == a->startCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.0f ) );
        ASSERT_TRUE( 2 == a->startCount );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( 3 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooldown: a tag is shared by nodes, sub trees and the start cooldown task" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        cooldown.SetParameter( "seconds", 1.0f );
        cooldown.SetParameter( "tag", "shared" );
        cooldown.SetParameter( "startsCooldown", false );
        subRoot->AddDecorator( cooldown );
        RegisterTree( rig.trees, "sub", subRoot );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( RunTree( "run", "sub" ) );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr start = Node( BEHAVETREE::BTNODETYPE_START_COOLDOWN, "start" );
        start->SetParameter( "tag", "shared" );
        start->SetParameter( "seconds", 2.0f );
        root->AddChild( start );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 1.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 1.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 1.0f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooldown: a sub tree keeps its cooldowns when it runs again" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr subRoot = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
        cooldown.SetParameter( "seconds", 1.0f );
        subRoot->AddDecorator( cooldown );
        RegisterTree( rig.trees, "sub", subRoot );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = RunTree( "run", "sub" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.5f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Time limit: aborts the node, which then fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "a", "A" ) );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        limit.SetParameter( "seconds", 1.0f );
        root->AddDecorator( limit );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.5f ) );
        ASSERT_TRUE( 1 == a->abortCount );
        ASSERT_FALSE( instance.IsNodeRunning( "a" ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorators: the first one is the outermost, each acts on the result of the ones after it" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        root->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT ) );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_TIME_LIMIT );
        limit.SetParameter( "seconds", 1.0f );
        root->AddDecorator( limit );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 1.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 1.0f ) );
        ASSERT_TRUE( 1 == a->abortCount );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr inverted = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition force( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT );
        force.SetParameter( "result", "failed" );
        inverted->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
        inverted->AddDecorator( force );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        BEHAVETREE::CBehaviorTreeInstance other( MakeTree( inverted ), rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == other.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorators: a node that its own observer aborts gives its result to the decorators outside of it" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child = Task( "a", "A" );
        child->AddDecorator( BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_FORCE_RESULT ) );
        child->AddDecorator( Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_NOT_SET, BEHAVETREE::BTFLOWABORT_SELF ) );
        root->AddChild( child );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->abortCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Chance: draws when the node starts" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition chance( BEHAVETREE::BTDECORATORTYPE_CHANCE );
        chance.SetParameter( "probability", 0.25f );
        root->AddDecorator( chance );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        for ( UInt32 i=0; i<4000; ++i )
            instance.Update( 0.1f );
        ASSERT_TRUE( a->startCount > 850 && a->startCount < 1150 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Run limit: counts the runs that it is asked to count" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition limit( BEHAVETREE::BTDECORATORTYPE_RUN_LIMIT );
        limit.SetParameter( "count", 2.0f );
        limit.SetParameter( "counts", "succeeded" );
        root->AddDecorator( limit );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 4 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorate: wraps a node when the decorator has to act on a refusal" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = Task( "a", "A" );
        node->SetWeight( 3.0f );
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( node, Decorator( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET, BEHAVETREE::BTFLOWABORT_NONE ) );
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_EXTERNAL == node->GetNodeType() );
        node = BEHAVETREE::CBehaviorTreeNodeDefinition::Decorate( node, BEHAVETREE::CBehaviorTreeDecoratorDefinition( BEHAVETREE::BTDECORATORTYPE_INVERT ) );
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SEQUENCE == node->GetNodeType() );
        ASSERT_TRUE( 1 == node->GetChildren().size() );
        ASSERT_TRUE( IsNear( 3.0f, node->GetWeight() ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( node );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        rig.blackboard.SetBool( "Alert", true );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parallel: finishes with the number of children that succeeded or failed" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        CTestTaskHandler* c = rig.AddTask( "C", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_PARALLEL, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->AddChild( Task( "c", "C" ) );
        root->SetParameter( "successCount", 2.0f );
        root->SetParameter( "failureCount", 1.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        a->ticksUntilDone = 2;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == b->abortCount );
        ASSERT_TRUE( 1 == c->startCount );
        b->ticksUntilDone = 1;
        b->doneResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->abortCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Parallel: without numbers all the children have to succeed or fail" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_PARALLEL, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        b->ticksUntilDone = 1;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        b->doneResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simple parallel: the background tree runs the given number of times" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        a->ticksUntilDone = 4;
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SIMPLE_PARALLEL, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->SetParameter( "backgroundRuns", 2.0f );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == b->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Selector: a random order tries every child once, attempts limit how many" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* c = rig.AddTask( "C", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->AddChild( Task( "c", "C" ) );
        root->SetParameter( "childOrder", "random" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 10 == a->startCount && 10 == b->startCount && 10 == c->startCount );
        root->SetParameter( "attempts", 1.0f );
        for ( UInt32 i=0; i<3000; ++i )
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 3030 == a->startCount + b->startCount + c->startCount );
        ASSERT_TRUE( a->startCount > 850 && b->startCount > 850 && c->startCount > 850 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Selector: a weighted order follows the weights and leaves out a weight of zero" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* c = rig.AddTask( "C", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr first = Task( "a", "A" );
        first->SetWeight( 3.0f );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr third = Task( "c", "C" );
        third->SetWeight( 0.0f );
        root->AddChild( first );
        root->AddChild( Task( "b", "B" ) );
        root->AddChild( third );
        root->SetParameter( "childOrder", "weighted" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        for ( UInt32 i=0; i<4000; ++i )
            instance.Update( 0.1f );
        ASSERT_TRUE( 0 == c->startCount );
        ASSERT_TRUE( a->startCount > 2850 && a->startCount < 3150 );
        ASSERT_TRUE( 4000 == a->startCount + b->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: a reactive one tests the children before the running one again" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->SetParameter( "reactive", true );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == a->startCount );
        ASSERT_TRUE( 1 == b->startCount && 1 == b->tickCount );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_FAILED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == b->abortCount );
        ASSERT_FALSE( instance.IsNodeRunning( "b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Selector: a reactive one aborts the running child when an earlier one runs" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SELECTOR, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->SetParameter( "reactive", true );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        a->startResult = BEHAVETREE::BEHAVENODESTATUS_RUNNING;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == b->abortCount );
        ASSERT_TRUE( instance.IsNodeRunning( "a" ) );
        ASSERT_FALSE( instance.IsNodeRunning( "b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: one that resumes starts at the child that failed" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        root->SetParameter( "resume", true );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        b->startResult = BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 2 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "External composite: the handler selects the children, without a handler the node fails" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_FAILED );
        CTestTaskHandler* b = rig.AddTask( "B", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE, "root" );
        root->SetClassName( "Backwards" );
        root->AddChild( Task( "a", "A" ) );
        root->AddChild( Task( "b", "B" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == b->startCount );
        CTestCompositeHandler handler;
        rig.tasks.RegisterComposite( "Backwards", &handler );
        b->ticksUntilDone = 1;
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 0 == a->startCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->startCount );
        ASSERT_TRUE( 3 == handler.selectCount );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == handler.lastResult );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        instance.Abort();
        ASSERT_TRUE( 1 == handler.abortCount && 1 == b->abortCount );
        rig.tasks.UnregisterComposite( "Backwards" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "External composite: a handler that never ends does not block the update" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        CTestCompositeHandler handler;
        handler.isEndless = true;
        rig.tasks.RegisterComposite( "Endless", &handler );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_EXTERNAL_COMPOSITE, "root" );
        root->SetClassName( "Endless" );
        root->AddChild( Task( "a", "A" ) );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( 4 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wait: takes the time from the blackboard" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_WAIT, "wait" );
        root->SetParameter( "waitTimeKey", "Count" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetInt( "Count", 2 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 1.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 1.0f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorators: numbers come from the blackboard while their key is set" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition repeat( BEHAVETREE::BTDECORATORTYPE_REPEAT );
        repeat.SetParameter( "count", 1.0f );
        repeat.SetParameter( "countKey", "Count" );
        root->AddDecorator( repeat );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        rig.blackboard.SetInt( "Count", 2 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 3 == a->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Built in tasks: change the blackboard, and an application can replace them" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Node( BEHAVETREE::BTNODETYPE_SEQUENCE, "root" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr set = Task( "set", BEHAVETREE::CBehaveBuiltInTasks::SetValueClass );
        set->SetParameter( "key", "Goal" );
        set->SetParameter( "value", "1, 2.5, -3" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr add = Task( "add", BEHAVETREE::CBehaveBuiltInTasks::AddToNumberClass );
        add->SetParameter( "key", "Count" );
        add->SetParameter( "amount", 4.0f );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr copy = Task( "copy", BEHAVETREE::CBehaveBuiltInTasks::CopyValueClass );
        copy->SetParameter( "key", "Mode" );
        copy->SetParameter( "from", "Mode" );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr clear = Task( "clear", BEHAVETREE::CBehaveBuiltInTasks::ClearValueClass );
        clear->SetParameter( "key", "Label" );
        root->AddChild( set );
        root->AddChild( add );
        root->AddChild( copy );
        root->AddChild( clear );
        rig.blackboard.SetString( "Label", "x" );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        MATH::TFloat32Vector3D goal;
        Int32 count = 0;
        ASSERT_TRUE( rig.blackboard.GetVector( "Goal", goal ) );
        ASSERT_TRUE( IsNear( 1.0f, goal.x ) && IsNear( 2.5f, goal.y ) && IsNear( -3.0f, goal.z ) );
        ASSERT_TRUE( rig.blackboard.GetInt( "Count", count ) && 8 == count );
        ASSERT_FALSE( rig.blackboard.IsSet( "Label" ) );
        set->SetParameter( "key", "Count" );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        CTestTaskHandler* own = rig.AddTask( BEHAVETREE::CBehaveBuiltInTasks::SetValueClass, BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == own->startCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Built in decorator: compares two keys while the node runs" )
    try
    {
        CTestTreeRig rig( MakeBlackboardDefinition() );
        CTestTaskHandler* a = rig.AddTask( "A", BEHAVETREE::BEHAVENODESTATUS_RUNNING );
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = Task( "a", "A" );
        BEHAVETREE::CBehaviorTreeDecoratorDefinition compare( BEHAVETREE::BTDECORATORTYPE_EXTERNAL );
        compare.SetClassName( BEHAVETREE::CBehaveBuiltInTasks::CompareKeysClass );
        compare.SetParameter( "key", "Count" );
        compare.SetParameter( "otherKey", "Mode" );
        compare.SetParameter( "operation", "less" );
        compare.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_SELF );
        root->AddDecorator( compare );
        const BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree = MakeTree( root );
        CORE::CString problem;
        ASSERT_TRUE( tree->Validate( problem ) );
        BEHAVETREE::CBehaviorTreeInstance instance( tree, rig.blackboard, rig.agent, rig.tasks, &rig.trees, 1 );
        rig.blackboard.SetInt( "Count", 1 );
        rig.blackboard.SetInt( "Mode", 2 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
        rig.blackboard.SetInt( "Count", 2 );
        ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
        ASSERT_TRUE( 1 == a->abortCount );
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
