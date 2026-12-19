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

void
PerformBehaveBehaviorTreeDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefBEHAVETREE.BehaviorTreeDefinition" );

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
