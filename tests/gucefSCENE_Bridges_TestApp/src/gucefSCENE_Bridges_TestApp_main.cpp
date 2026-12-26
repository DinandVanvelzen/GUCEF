/*
 *  gucefSCENE_Bridges_TestApp: integration tests for gucefSCENE leaf bridges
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

#define GUCEF_TESTFW_IMPL

#include <math.h>

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "gucefSCENE.h"
#include "scenebridgePHYSICS_CScenePhysicsBridge.h"
#include "scenebridgeANIMATION_CSceneAnimationBridge.h"
#include "scenebridgeAUDIO_CSceneAudioBridge.h"
#include "scenebridgeBEHAVETREE_CSceneBehaveTreeBridge.h"
#include "scenebridgeDRN_CSceneDrnBridge.h"

using namespace GUCEF;
using namespace GUCEF::SCENE;
using namespace GUCEF::SCENEBRIDGE;

static void
PerformSceneBridgesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefSCENE Bridges" );

    GUCEF_TESTFW_TESTCASE( "PhysicsBridgeRigidBodyDropAndContactAudioFlow" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneBridgePhysicsModuleProbe() );
        CSceneWorld world;
        CScenePhysicsBridge physicsBridge( world );
        world.SetPhysicsBridge( &physicsBridge );

        const SEntityId ground = world.CreateEntity();
        world.ActivateEntity( ground );
        world.SetLocalPosition( ground, CSceneWorld::TPos3( 0.0, -0.5, 0.0 ) );
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( physicsBridge.AttachStaticGroundBox( ground, 20.0f, 0.5f, 20.0f ) );

        const SEntityId box = world.CreateEntity();
        world.ActivateEntity( box );
        world.SetLocalPosition( box, CSceneWorld::TPos3( 0.0, 5.0, 0.0 ) );
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( physicsBridge.AttachDynamicBoxBody( box, 0.5f, 0.5f, 0.5f, 2.0f ) );
        GUCEF_TESTFW_ASSERT_TRUE( physicsBridge.GetBoundBodyCount() == 2U );

        /* Step simulation for ~0.5s: box falls downward under gravity */
        for ( int i = 0; i < 30; ++i )
            world.StepFixedOnce();

        const Float64 finalY = world.GetTransforms().GetTransform( box.index ).worldPos.y;
        GUCEF_TESTFW_ASSERT_TRUE( finalY < 4.5 );

        /* Feed a synthetic contact snapshot -> contact audio event generated */
        PHYSICS::SContactAudioSnapshot snap;
        snap.bodyIdA = 1U;
        snap.bodyIdB = 2U;
        snap.normalImpulse = 10.0;
        physicsBridge.FeedContactSnapshot( snap );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( physicsBridge.GetLastContactAudioEvents().size() >= 1U );

        /* Destroy removes bound physics body */
        world.DestroyEntityImmediate( box );
        GUCEF_TESTFW_ASSERT_TRUE( physicsBridge.GetBoundBodyCount() == 1U );
        world.SetPhysicsBridge( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimationBridgeSocketAttachmentAndRootMotion" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneBridgeAnimationModuleProbe() );
        CSceneWorld world;
        CSceneAnimationBridge animBridge( world );
        world.SetAnimationBridge( &animBridge );
        world.SetSocketTransformProvider( &animBridge );

        const SEntityId hero = world.CreateEntity();
        const SEntityId sword = world.CreateEntity();
        world.ActivateEntity( hero );
        world.ActivateEntity( sword );

        ANIMATION::CModelSpacePose pose( 2U );
        GUCEF_TESTFW_ASSERT_TRUE( animBridge.RegisterRig( hero, pose ) > 0ULL );
        animBridge.SetSocketTransform( hero, "hand_r", 0.5, 1.2, 0.3, 0.0, 0.0, 0.0, 1.0 );
        animBridge.SetPendingRootMotionVelocity( hero, 2.0, 0.0, 0.0 );

        SAnimationRefComponent* aref = world.GetComponent< SAnimationRefComponent >( hero, "AnimationRef" );
        GUCEF_TESTFW_ASSERT_TRUE( aref != GUCEF_NULL );
        aref->applyRootMotion = true;

        GUCEF_TESTFW_ASSERT_TRUE( world.SetParent( sword, hero, "hand_r" ) == SCENERESULT_SUCCESS );
        for ( int i = 0; i < 60; ++i )
            world.StepFixedOnce();

        const CSceneWorld::TPos3& heroPos = world.GetTransforms().GetTransform( hero.index ).worldPos;
        const CSceneWorld::TPos3& swordPos = world.GetTransforms().GetTransform( sword.index ).worldPos;
        GUCEF_TESTFW_ASSERT_TRUE( heroPos.x > 1.5 );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( swordPos.x - ( heroPos.x + 0.5 ) ) < 1e-4 );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( swordPos.y - 1.2 ) < 1e-4 );
        world.SetAnimationBridge( GUCEF_NULL );
        world.SetSocketTransformProvider( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioBridgeListenerEmitterDopplerAndContactEvents" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneBridgeAudioModuleProbe() );
        CSceneWorld world;
        CSceneAudioBridge audioBridge( world );
        world.SetAudioBridge( &audioBridge );

        const SEntityId listener = world.CreateEntity();
        const SEntityId siren = world.CreateEntity();
        world.ActivateEntity( listener );
        world.ActivateEntity( siren );
        world.SetLocalPosition( listener, CSceneWorld::TPos3( 0.0, 0.0, 0.0 ) );
        world.SetLocalPosition( siren, CSceneWorld::TPos3( 10.0, 0.0, 0.0 ) );
        /* Siren rushing toward listener at 34.3 m/s (0.1 Mach) */
        world.AddOrGetComponent< SVelocityComponent >( siren, "Velocity" )->linear[ 0 ] = -34.3f;

        audioBridge.SetActiveListenerEntity( listener );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( siren ) > 0ULL );

        SSceneContactAudioTrigger trig;
        trig.intensity01 = 0.8f;
        audioBridge.EnqueueContactAudioTrigger( trig );
        world.StepFixedOnce();

        /* Approaching source shifts pitch higher than 1.0 */
        const Float32 doppler = audioBridge.GetLastEmitterDopplerRatio( siren );
        GUCEF_TESTFW_ASSERT_TRUE( doppler > 1.05f );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetProcessedContactTriggerCount() == 1U );

        AUDIO::SEmitterState estate;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( siren, estate ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( estate.position.x - 10.0f ) < 1e-3f );
        world.SetAudioBridge( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DrnBridgeDeltaPackingRelevanceLockstepAndMigration" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneBridgeDrnModuleProbe() );
        SSceneWorldConfig cfg;
        cfg.determinismMode = DETERMINISMMODE_DETERMINISTIC_LOCKSTEP;
        CSceneWorld src;
        CSceneWorldFixed fixedSrc( cfg );
        CSceneDrnBridge drnSrc( src, &fixedSrc );

        const SEntityId nearE = src.CreateEntity();
        const SEntityId farE = src.CreateEntity();
        src.ActivateEntity( nearE );
        src.ActivateEntity( farE );
        src.SetLocalPosition( nearE, CSceneWorld::TPos3( 10.0, 0.0, 0.0 ) );
        src.SetLocalPosition( farE, CSceneWorld::TPos3( 500.0, 0.0, 0.0 ) );
        SReplicationComponent* repNear = src.AddOrGetComponent< SReplicationComponent >( nearE, "Replication" );
        repNear->netEntityId = 101U;
        SReplicationComponent* repFar = src.AddOrGetComponent< SReplicationComponent >( farE, "Replication" );
        repFar->netEntityId = 202U;
        src.PropagateTransforms();

        /* Spatial hash relevance filtering (CIDRNRelevancePolicy) */
        drnSrc.SetInterestRadius( 50.0 );
        drnSrc.SetPeerObserverPosition( 1U, 0.0, 0.0, 0.0 );
        drnSrc.RebuildSpatialIndex();
        GUCEF::vector< UInt32 > keys;
        keys.push_back( 101U );
        keys.push_back( 202U );
        DRN::TDRNRelevanceVector rel;
        drnSrc.GetRelevance( 1U, keys, rel );
        GUCEF_TESTFW_ASSERT_TRUE( rel.size() == 2U );
        GUCEF_TESTFW_ASSERT_TRUE( rel[ 0 ] == 1U );
        GUCEF_TESTFW_ASSERT_TRUE( rel[ 1 ] == 0U );

        /* Binary delta packing & unpacking */
        CORE::CDynamicBuffer delta;
        GUCEF_TESTFW_ASSERT_TRUE( drnSrc.PackDirtyDeltas( delta ) );
        CSceneWorld dst;
        CSceneWorldFixed fixedDst( cfg );
        CSceneDrnBridge drnDst( dst, &fixedDst );
        GUCEF_TESTFW_ASSERT_TRUE( drnDst.ApplyDeltas( delta ) );
        GUCEF_TESTFW_ASSERT_TRUE( dst.GetAliveEntityCount() == 2U );
        const SEntityId nearDst = dst.FindEntityByGuid( src.GetEntityGuid( nearE ) );
        GUCEF_TESTFW_ASSERT_TRUE( nearDst.IsValid() );
        if ( nearDst.IsValid() )
        {
            GUCEF_TESTFW_ASSERT_TRUE( fabs( dst.GetTransforms().GetTransform( nearDst.index ).worldPos.x - 10.0 ) < 1e-5 );
        }

        /* Lockstep snapshot & hash parity (CIDRNLockstepClient) */
        const SEntityId fe = fixedSrc.CreateEntity();
        fixedSrc.ActivateEntity( fe );
        fixedSrc.SetLocalPosition( fe, CSceneWorldFixed::TPos3( MATH::TFixed32_32( 7.0 ),
                                                                MATH::TFixed32_32( 0.0 ),
                                                                MATH::TFixed32_32( 0.0 ) ) );
        CORE::CDynamicBuffer lockState;
        GUCEF_TESTFW_ASSERT_TRUE( drnSrc.SaveLockstepState( lockState ) );
        GUCEF_TESTFW_ASSERT_TRUE( drnDst.LoadLockstepState( lockState ) );
        GUCEF_TESTFW_ASSERT_TRUE( drnSrc.GetLockstepStateHash() == drnDst.GetLockstepStateHash() );

        /* Leadership user identity (CIDRNLeadershipUser) */
        GUCEF_TESTFW_ASSERT_TRUE( drnSrc.GetLeadershipUserName() == "gucefSCENE.replication" );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioBridgeGeometryOcclusionAndObstruction" )
    {
        GEOMETRY::CTRayCaster< Float32 > rayCaster;
        const MATH::CTTransform3D< Float32 > wallXform(
            MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 5.0f ),
            MATH::CTQuaternion< Float32 >(),
            MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
        GEOMETRY::CTGeoPlane< Float32 > wall( wallXform );
        wall.SetExtents( GEOMETRY::CTRectangle< Float32 >(
            MATH::CTPoint2D< Float32 >( -50.0f, -50.0f ),
            MATH::CTPoint2D< Float32 >(  50.0f,  50.0f ) ) );
        rayCaster.AddObject( wall );
        rayCaster.Update();

        CSceneWorld world;
        CSceneAudioBridge audioBridge( world );
        world.SetAudioBridge( &audioBridge );

        const SEntityId listener = world.CreateEntity();
        const SEntityId source = world.CreateEntity();
        world.ActivateEntity( listener );
        world.ActivateEntity( source );
        world.SetLocalPosition( listener, CSceneWorld::TPos3( 0.0, 0.0, 0.0 ) );
        world.SetLocalPosition( source, CSceneWorld::TPos3( 0.0, 0.0, 10.0 ) );
        world.PropagateTransforms();
        audioBridge.SetActiveListenerEntity( listener );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( source ) > 0ULL );

        /* Without ray caster attached, occlusion remains 0 */
        world.StepFixedOnce();
        AUDIO::SEmitterState estate;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( source, estate ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( estate.occlusion ) < 1e-4f );

        /* Attach ray caster with wall blocking listener (z=0) <-> source (z=10) */
        audioBridge.SetOcclusionRayCaster( &rayCaster );
        audioBridge.GetOcclusionEstimator().SetSourceRadius( 0.5f );
        audioBridge.GetOcclusionEstimator().SetListenerRadius( 0.5f );
        audioBridge.GetOcclusionEstimator().SetRayCount( 32U );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( source, estate ) );
        GUCEF_TESTFW_ASSERT_TRUE( estate.occlusion > 0.8f );
        GUCEF_TESTFW_ASSERT_TRUE( estate.obstruction > 0.5f );

        /* Move source in front of wall (z=2) -> unoccluded */
        world.SetLocalPosition( source, CSceneWorld::TPos3( 0.0, 0.0, 2.0 ) );
        world.PropagateTransforms();
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( source, estate ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( estate.occlusion ) < 1e-4f );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( estate.obstruction ) < 1e-4f );

        audioBridge.SetOcclusionRayCaster( GUCEF_NULL );
        world.SetAudioBridge( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveTreeBridgePathfindingCrowdAndEqsInScene" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneBridgeBehaveTreeModuleProbe() );

        /* 20x20 walkable floor with central [-1.5, 1.5] x [-1.5, 1.5] obstacle hole */
        GEOMETRY::CTPolygonWithHoles2D< Float32 > floor;
        floor.outer.AddPoint( MATH::TFloat32Point2D( -10.0f, -10.0f ) );
        floor.outer.AddPoint( MATH::TFloat32Point2D(  10.0f, -10.0f ) );
        floor.outer.AddPoint( MATH::TFloat32Point2D(  10.0f,  10.0f ) );
        floor.outer.AddPoint( MATH::TFloat32Point2D( -10.0f,  10.0f ) );
        GEOMETRY::CTPolygon2D< Float32 > pillar;
        pillar.AddPoint( MATH::TFloat32Point2D( -1.5f, -1.5f ) );
        pillar.AddPoint( MATH::TFloat32Point2D( -1.5f,  1.5f ) );
        pillar.AddPoint( MATH::TFloat32Point2D(  1.5f,  1.5f ) );
        pillar.AddPoint( MATH::TFloat32Point2D(  1.5f, -1.5f ) );
        floor.AddHole( pillar );

        GEOMETRY::CWalkableMesh navMesh;
        GUCEF_TESTFW_ASSERT_TRUE( navMesh.BuildFromPolygonWithHoles2D( floor, 0.0f, 1U ) );

        CSceneWorld world;
        CSceneBehaveTreeBridge aiBridge( world );
        aiBridge.SetWalkableMesh( &navMesh );
        world.RegisterSystem( &aiBridge );

        const SEntityId agentA = world.CreateEntity();
        const SEntityId agentB = world.CreateEntity();
        world.ActivateEntity( agentA );
        world.ActivateEntity( agentB );
        world.SetLocalPosition( agentA, CSceneWorld::TPos3( -7.0, 0.0, 0.0 ) );
        world.SetLocalPosition( agentB, CSceneWorld::TPos3(  7.0, 0.0, 0.0 ) );
        world.AddOrGetComponent< SNameTagComponent >( agentA, "NameTag" )->tag = "Unit";
        world.AddOrGetComponent< SNameTagComponent >( agentB, "NameTag" )->tag = "Unit";
        world.PropagateTransforms();

        /* Test EQS world against scene entities and walkable mesh pathfinding */
        BEHAVETREE::TEnvQueryItemVector unitItems;
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetEnvQueryWorld().GetObjectsOfClass( "Unit", unitItems ) );
        GUCEF_TESTFW_ASSERT_TRUE( unitItems.size() == 2U );
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetEnvQueryWorld().PathExists(
            MATH::TFloat32Vector3D( -7.0f, 0.0f, 0.0f ), MATH::TFloat32Vector3D( 7.0f, 0.0f, 0.0f ) ) );
        Float32 pathLen = 0.0f;
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetEnvQueryWorld().PathLength(
            MATH::TFloat32Vector3D( -7.0f, 0.0f, 0.0f ), MATH::TFloat32Vector3D( 7.0f, 0.0f, 0.0f ), pathLen ) );
        GUCEF_TESTFW_ASSERT_TRUE( pathLen > 14.1f );

        /* Attach Behavior Trees commanding each entity to move to the opposite side */
        BEHAVETREE::CBlackboardDefinition bbDef( "ai_bb" );
        bbDef.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Goal", BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR ) );
        BEHAVETREE::CBlackboard bbA( bbDef );
        BEHAVETREE::CBlackboard bbB( bbDef );
        bbA.SetVector( "Goal", MATH::TFloat32Vector3D(  7.0f, 0.0f, 0.0f ) );
        bbB.SetVector( "Goal", MATH::TFloat32Vector3D( -7.0f, 0.0f, 0.0f ) );

        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr moveNode(
            GUCEF_NEW BEHAVETREE::CBehaviorTreeNodeDefinition( BEHAVETREE::BTNODETYPE_MOVE_TO, "MoveToGoal" ) );
        CORE::CDataNode params( "parameters" );
        params.SetAttribute( "key", "Goal" );
        params.SetAttribute( "acceptableRadius", "0.8" );
        params.SetAttribute( "usePathfinding", "true" );
        moveNode->SetParameters( params );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr treeDef( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition( "SwapTree" ) );
        treeDef->SetRoot( moveNode );

        BEHAVETREE::CBehaveTaskRegistry taskReg;
        BEHAVETREE::SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.4f;
        cfg.maxSpeed = 4.0f;
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.AttachBehaviorTree( agentA, treeDef, bbA, taskReg, GUCEF_NULL, 1ULL, cfg ) );
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.AttachBehaviorTree( agentB, treeDef, bbB, taskReg, GUCEF_NULL, 2ULL, cfg ) );

        Float64 minSep = 100.0;
        for ( int step = 0; step < 360; ++step )
        {
            world.StepFixedOnce();
            const CSceneWorld::TPos3& pA = world.GetTransforms().GetTransform( agentA.index ).worldPos;
            const CSceneWorld::TPos3& pB = world.GetTransforms().GetTransform( agentB.index ).worldPos;
            const Float64 dx = pB.x - pA.x;
            const Float64 dz = pB.z - pA.z;
            const Float64 sep = sqrt( dx * dx + dz * dz );
            if ( sep < minSep ) minSep = sep;
        }

        const CSceneWorld::TPos3& endA = world.GetTransforms().GetTransform( agentA.index ).worldPos;
        const CSceneWorld::TPos3& endB = world.GetTransforms().GetTransform( agentB.index ).worldPos;
        GUCEF_TESTFW_ASSERT_TRUE( endA.x > 5.0 );
        GUCEF_TESTFW_ASSERT_TRUE( endB.x < -5.0 );
        GUCEF_TESTFW_ASSERT_TRUE( minSep >= 0.65 );

        world.UnregisterSystem( &aiBridge );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioBridgeOrientationSelfExcludeBudgetAndMaterialTransmission" )
    {
        GEOMETRY::CTRayCaster< Float32 > rayCaster;
        const MATH::CTTransform3D< Float32 > glassXform(
            MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 5.0f ),
            MATH::CTQuaternion< Float32 >(),
            MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
        GEOMETRY::CTGeoPlane< Float32 > glassWall( glassXform );
        glassWall.SetUserId( 1001ULL );
        glassWall.SetExtents( GEOMETRY::CTRectangle< Float32 >(
            MATH::CTPoint2D< Float32 >( -50.0f, -50.0f ),
            MATH::CTPoint2D< Float32 >(  50.0f,  50.0f ) ) );
        rayCaster.AddObject( glassWall );
        rayCaster.Update();

        CSceneWorld world;
        CSceneAudioBridge audioBridge( world );
        world.SetAudioBridge( &audioBridge );

        const SEntityId listener = world.CreateEntity();
        const SEntityId source = world.CreateEntity();
        world.ActivateEntity( listener );
        world.ActivateEntity( source );
        world.SetLocalPosition( listener, CSceneWorld::TPos3( 0.0, 0.0, 0.0 ) );
        /* Rotate listener 90 degrees about +Y: default forward (0,0,-1) rotates to (-1,0,0) */
        world.SetLocalRotation( listener, MATH::CTQuaternion< Float32 >::FromAxisAngle(
            MATH::CTDirectionVector3D< Float32 >::UnitY(),
            MATH::CTRadian< Float32 >( 1.5707963f ) ) );
        world.SetLocalPosition( source, CSceneWorld::TPos3( 0.0, 0.0, 10.0 ) );
        world.PropagateTransforms();

        audioBridge.SetActiveListenerEntity( listener );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( source ) > 0ULL );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitter( source ) != GUCEF_NULL );

        audioBridge.SetOcclusionRayCaster( &rayCaster );
        audioBridge.GetOcclusionEstimator().SetSourceRadius( 0.0f );
        audioBridge.GetOcclusionEstimator().SetListenerRadius( 0.0f );
        audioBridge.GetOcclusionEstimator().SetObjectUserIdTransmission( 1001ULL, 0.7f );
        world.StepFixedOnce();

        /* Listener orientation synced */
        AUDIO::SListenerState lState;
        audioBridge.GetListener().GetState( lState );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( lState.forward.x + 1.0f ) < 0.05f );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( lState.forward.z ) < 0.05f );

        /* Material-aware glass wall gives partial occlusion (~0.3 = 1 - 0.7) */
        AUDIO::SEmitterState eState;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( source, eState ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( eState.occlusion - 0.3f ) < 0.05f );

        /* Self-exclusion filter skips the glass wall completely -> occlusion drops to 0 */
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.SetEmitterIgnoredGeoObject( source, &glassWall ) );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( source, eState ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( eState.occlusion ) < 1e-4f );
        audioBridge.SetEmitterIgnoredGeoObject( source, GUCEF_NULL );

        /* Distance culling suppresses raycasts beyond maxDistance */
        const UInt32 evalsBeforeCull = audioBridge.GetOcclusionEvalCount();
        audioBridge.SetOcclusionMaxDistance( 5.0f );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetOcclusionEvalCount() == evalsBeforeCull );

        /* Check interval throttling limits estimator calls */
        audioBridge.SetOcclusionMaxDistance( 0.0f );
        audioBridge.SetOcclusionCheckInterval( 1.0f );
        const UInt32 evalsBeforeBurst = audioBridge.GetOcclusionEvalCount();
        for ( int i = 0; i < 10; ++i )
            world.StepFixedOnce(); /* 10 * (1/60)s = 0.166s < 1.0s */
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetOcclusionEvalCount() == evalsBeforeBurst );

        audioBridge.SetOcclusionRayCaster( GUCEF_NULL );
        world.SetAudioBridge( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveTreeBridgeDynamicObstacleModifierFilterAndRotation" )
    {
        /* 3 parallel strips along X in [0,15]: z in [0,3] road (bit 1), [3,6] center (bit 2), [6,9] wide (bit 0) */
        GEOMETRY::CWalkableMesh navMesh;
        for ( int row = 0; row < 3; ++row )
        {
            const Float32 z0 = static_cast< Float32 >( row * 3 );
            const Float32 z1 = z0 + 3.0f;
            const UInt32 area = ( row == 0 ) ? ( 1U << 1 ) : ( ( row == 1 ) ? ( 1U << 2 ) : ( 1U << 0 ) );
            for ( int col = 0; col < 5; ++col )
            {
                const Float32 x0 = static_cast< Float32 >( col * 3 );
                const Float32 x1 = x0 + 3.0f;
                const UInt32 v0 = navMesh.AddVertex( MATH::TFloat32Point3D( x0, 0.0f, z0 ) );
                const UInt32 v1 = navMesh.AddVertex( MATH::TFloat32Point3D( x0, 0.0f, z1 ) );
                const UInt32 v2 = navMesh.AddVertex( MATH::TFloat32Point3D( x1, 0.0f, z1 ) );
                const UInt32 v3 = navMesh.AddVertex( MATH::TFloat32Point3D( x1, 0.0f, z0 ) );
                const UInt32 q[ 4 ] = { v0, v1, v2, v3 };
                navMesh.AddConvexPolygon( q, 4U, area, 1.0f );
            }
        }
        navMesh.RebuildAdjacency();

        CSceneWorld world;
        CSceneBehaveTreeBridge aiBridge( world );
        aiBridge.SetMutableWalkableMesh( &navMesh );
        world.RegisterSystem( &aiBridge );

        /* Configure filter favoring road (bit 1) over center (bit 2) */
        SPathfinderFilterConfig roadFilter;
        roadFilter.SetAreaCost( 1U, 0.4f );
        roadFilter.SetAreaCost( 2U, 15.0f );
        aiBridge.GetPathfinder().SetFilterConfig( "RoadPref", roadFilter );

        const SEntityId agent = world.CreateEntity();
        world.ActivateEntity( agent );
        world.SetLocalPosition( agent, CSceneWorld::TPos3( 1.5, 0.0, 4.5 ) );
        world.PropagateTransforms();

        BEHAVETREE::SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.4f; cfg.maxSpeed = 4.0f; cfg.updateRotation = true; cfg.angularSpeedDegPerSec = 720.0f;
        cfg.defaultFilterClass = "RoadPref";
        aiBridge.RegisterCrowdAgent( agent, cfg );

        BEHAVETREE::CBehaveMoveRequest req;
        req.SetGoalLocation( MATH::TFloat32Vector3D( 13.5f, 0.0f, 4.5f ) );
        req.SetPathfindingUsed( true );
        req.SetFilterClass( "RoadPref" );
        req.SetAcceptableRadius( 0.6f );
        BEHAVETREE::CBehaveMoveHandle mh;
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.StartEntityMove( agent, req, mh ) );

        /* Step simulation: agent rotates toward motion direction and advances toward goal */
        for ( int step = 0; step < 90; ++step )
            world.StepFixedOnce();

        const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( agent.index );
        GUCEF_TESTFW_ASSERT_TRUE( td.worldPos.x > 4.0 );
        /* Rotation quaternion must differ from identity because agent turned toward +X */
        GUCEF_TESTFW_ASSERT_TRUE( fabs( td.localRot.y ) > 0.1f );

        /* Dynamic obstacle entity carving & uncarving */
        const SEntityId blocker = world.CreateEntity();
        world.ActivateEntity( blocker );
        world.SetLocalPosition( blocker, CSceneWorld::TPos3( 7.5, 0.0, 1.5 ) );
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.RegisterDynamicObstacleEntity( blocker, 1.0f, 2.0f, true, true ) );
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetDynamicObstacleEntityCount() == 1U );

        /* Dynamic area modifier entity */
        const SEntityId zone = world.CreateEntity();
        world.ActivateEntity( zone );
        world.SetLocalPosition( zone, CSceneWorld::TPos3( 7.5, 0.0, 7.5 ) );
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.RegisterAreaModifierEntity( zone, MATH::TFloat32Point3D( 2.0f, 1.0f, 1.0f ), ( 1U << 4 ), 25.0f ) );
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetAreaModifierEntityCount() == 1U );

        /* Destroying entities auto-cleans obstacle/modifier bindings on Execute */
        world.DestroyEntityImmediate( blocker );
        world.DestroyEntityImmediate( zone );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetDynamicObstacleEntityCount() == 0U );
        GUCEF_TESTFW_ASSERT_TRUE( aiBridge.GetAreaModifierEntityCount() == 0U );

        world.UnregisterSystem( &aiBridge );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveTreeBridgeGridOffMeshMovingObstaclesAndEqsTrace" )
    {
        /* 1) CPathGrid2D-backed bridge + clearance + grid obstacle carving + filter APIs */
        GEOMETRY::CPathGrid2D grid;
        GUCEF_TESTFW_ASSERT_TRUE( grid.Initialize( 12U, 12U, 1.0f ) );
        grid.ComputeClearanceField();

        CSceneWorld gWorld;
        CSceneBehaveTreeBridge gBridge( gWorld );
        gBridge.SetMutablePathGrid( &grid );
        gWorld.RegisterSystem( &gBridge );

        gBridge.GetPathfinder().SetAreaMaskForFilter( "WalkOnly", 1U );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().ResolveAreaMask( "WalkOnly" ) == 1U );
        SPathfinderFilterConfig gotCfg;
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().GetFilterConfig( "WalkOnly", gotCfg ) );
        GUCEF_TESTFW_ASSERT_TRUE( gotCfg.includeAreaMask == 1U );

        const MATH::TFloat32Vector3D gFrom( 1.5f, 0.0f, 5.5f );
        const MATH::TFloat32Vector3D gTo( 10.5f, 0.0f, 5.5f );
        MATH::TFloat32Vector3D proj;
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().ProjectPoint( gFrom, CORE::CString::Empty, proj ) );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().PathExists( gFrom, gTo, CORE::CString::Empty ) );
        Float32 gLen = 0.0f;
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().PathLength( gFrom, gTo, CORE::CString::Empty, gLen ) );
        GUCEF_TESTFW_ASSERT_TRUE( gLen > 8.0f );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().HasLineOfSight( gFrom, gTo, CORE::CString::Empty ) );

        /* Carve grid obstacle via scene entity */
        const SEntityId gObs = gWorld.CreateEntity();
        gWorld.ActivateEntity( gObs );
        gWorld.SetLocalPosition( gObs, CSceneWorld::TPos3( 5.5, 0.0, 5.5 ) );
        gWorld.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.RegisterDynamicObstacleEntity( gObs, 1.5f, 1.0f, true, true ) );
        GUCEF_TESTFW_ASSERT_FALSE( gBridge.GetPathfinder().HasLineOfSight( gFrom, gTo, CORE::CString::Empty ) );
        Float32 gLenBlocked = 0.0f;
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().PathLength( gFrom, gTo, CORE::CString::Empty, gLenBlocked ) );
        GUCEF_TESTFW_ASSERT_TRUE( gLenBlocked > gLen );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.UnregisterDynamicObstacleEntity( gObs ) );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetPathfinder().HasLineOfSight( gFrom, gTo, CORE::CString::Empty ) );

        /* Verify CSceneEnvQueryWorld::Trace fallback to pathfinder when rayCaster is null */
        CORE::CDataNode traceParams;
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetEnvQueryWorld().Trace( gFrom, gTo, traceParams ) );

        /* Verify CSceneEnvQueryWorld::Trace uses CTRayCaster when attached */
        GEOMETRY::CTRayCaster< Float32 > eqsCaster;
        const GEOMETRY::CTAxisAlignedBox3D< Float32 > wallBox(
            MATH::CTPoint3D< Float32 >( 5.0f, -2.0f, 3.0f ),
            MATH::CTPoint3D< Float32 >( 6.0f,  2.0f, 8.0f ) );
        GEOMETRY::CTGeoObject< GEOMETRY::CTAxisAlignedBox3D< Float32 > > wallObj( wallBox, MATH::CTTransform3D< Float32 >() );
        eqsCaster.AddObject( wallObj );
        eqsCaster.Update();
        gBridge.SetRayCaster( &eqsCaster );
        GUCEF_TESTFW_ASSERT_FALSE( gBridge.GetEnvQueryWorld().Trace( gFrom, gTo, traceParams ) );
        GUCEF_TESTFW_ASSERT_TRUE( gBridge.GetEnvQueryWorld().Trace(
            MATH::TFloat32Vector3D( 1.5f, 0.0f, 1.5f ),
            MATH::TFloat32Vector3D( 10.5f, 0.0f, 1.5f ),
            traceParams ) );
        gBridge.SetRayCaster( GUCEF_NULL );
        gWorld.UnregisterSystem( &gBridge );

        /* 2) Off-mesh link traversal + FindRandomReachablePoint + GetDistanceToWall inside CSceneWorld */
        GEOMETRY::CWalkableMesh linkMesh;
        const UInt32 a0 = linkMesh.AddVertex( MATH::TFloat32Point3D( 0.0f, 0.0f, 0.0f ) );
        const UInt32 a1 = linkMesh.AddVertex( MATH::TFloat32Point3D( 0.0f, 0.0f, 4.0f ) );
        const UInt32 a2 = linkMesh.AddVertex( MATH::TFloat32Point3D( 4.0f, 0.0f, 4.0f ) );
        const UInt32 a3 = linkMesh.AddVertex( MATH::TFloat32Point3D( 4.0f, 0.0f, 0.0f ) );
        const UInt32 b0 = linkMesh.AddVertex( MATH::TFloat32Point3D( 6.0f, 2.5f, 0.0f ) );
        const UInt32 b1 = linkMesh.AddVertex( MATH::TFloat32Point3D( 6.0f, 2.5f, 4.0f ) );
        const UInt32 b2 = linkMesh.AddVertex( MATH::TFloat32Point3D( 10.0f, 2.5f, 4.0f ) );
        const UInt32 b3 = linkMesh.AddVertex( MATH::TFloat32Point3D( 10.0f, 2.5f, 0.0f ) );
        const UInt32 qA[ 4 ] = { a0, a1, a2, a3 };
        const UInt32 qB[ 4 ] = { b0, b1, b2, b3 };
        linkMesh.AddConvexPolygon( qA, 4U, 1U, 1.0f );
        linkMesh.AddConvexPolygon( qB, 4U, 1U, 1.0f );
        linkMesh.RebuildAdjacency();
        const UInt32 lkId = linkMesh.AddOffMeshLink( MATH::TFloat32Point3D( 3.5f, 0.0f, 2.0f ),
                                                     MATH::TFloat32Point3D( 6.5f, 2.5f, 2.0f ),
                                                     0.5f, 4.0f, 1U, true, 77U );

        CSceneWorld lWorld;
        CSceneBehaveTreeBridge lBridge( lWorld );
        lBridge.SetWalkableMesh( &linkMesh );
        lWorld.RegisterSystem( &lBridge );

        GUCEF::vector< BEHAVETREE::SBehavePathWaypoint > detWps;
        bool isPart = false;
        GUCEF_TESTFW_ASSERT_TRUE( lBridge.GetPathfinder().FindDetailedPath(
            MATH::TFloat32Vector3D( 1.0f, 0.0f, 2.0f ),
            MATH::TFloat32Vector3D( 9.0f, 2.5f, 2.0f ),
            CORE::CString::Empty, false, detWps, isPart ) );
        bool foundLk = false;
        for ( size_t i = 0U; i < detWps.size(); ++i )
            if ( detWps[ i ].isOffMeshLinkStart && detWps[ i ].offMeshLinkId == lkId )
                foundLk = true;
        GUCEF_TESTFW_ASSERT_TRUE( foundLk );

        MATH::CRandomStream rng;
        rng.GetGenerator().Seed( 999ULL, 1ULL );
        MATH::TFloat32Vector3D randPt;
        GUCEF_TESTFW_ASSERT_TRUE( lBridge.GetPathfinder().FindRandomReachablePoint(
            MATH::TFloat32Vector3D( 2.0f, 0.0f, 2.0f ), 2.0f, CORE::CString::Empty, rng, randPt ) );
        Float32 wallDist = 0.0f;
        MATH::TFloat32Vector3D wallHit;
        GUCEF_TESTFW_ASSERT_TRUE( lBridge.GetPathfinder().GetDistanceToWall(
            MATH::TFloat32Vector3D( 2.0f, 0.0f, 1.0f ), 5.0f, CORE::CString::Empty, wallDist, wallHit ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( wallDist - 1.0f ) < 0.1f );

        const SEntityId jumper = lWorld.CreateEntity();
        lWorld.ActivateEntity( jumper );
        lWorld.SetLocalPosition( jumper, CSceneWorld::TPos3( 1.0, 0.0, 2.0 ) );
        lWorld.PropagateTransforms();
        BEHAVETREE::SBehaveCrowdAgentConfig jCfg;
        jCfg.maxSpeed = 5.0f; jCfg.autoTraverseOffMeshLinks = true; jCfg.offMeshLinkSpeed = 6.0f;
        lBridge.RegisterCrowdAgent( jumper, jCfg );
        BEHAVETREE::CBehaveMoveRequest jReq;
        jReq.SetGoalLocation( MATH::TFloat32Vector3D( 9.0f, 2.5f, 2.0f ) );
        jReq.SetPathfindingUsed( true );
        jReq.SetAcceptableRadius( 0.6f );
        BEHAVETREE::CBehaveMoveHandle jh;
        GUCEF_TESTFW_ASSERT_TRUE( lBridge.StartEntityMove( jumper, jReq, jh ) );
        for ( int step = 0; step < 240; ++step )
            lWorld.StepFixedOnce();
        const CSceneWorld::TPos3& jEnd = lWorld.GetTransforms().GetTransform( jumper.index ).worldPos;
        GUCEF_TESTFW_ASSERT_TRUE( jEnd.x > 6.5 && jEnd.y > 2.0 );
        lWorld.UnregisterSystem( &lBridge );

        /* 3) Moving dynamic obstacle triggering mid-move repath + moving area modifier updating & reverting */
        GEOMETRY::CWalkableMesh mNav;
        for ( int row = 0; row < 3; ++row )
        {
            const Float32 z0 = static_cast< Float32 >( row * 3 );
            const Float32 z1 = z0 + 3.0f;
            for ( int col = 0; col < 5; ++col )
            {
                const Float32 x0 = static_cast< Float32 >( col * 3 );
                const Float32 x1 = x0 + 3.0f;
                const UInt32 v0 = mNav.AddVertex( MATH::TFloat32Point3D( x0, 0.0f, z0 ) );
                const UInt32 v1 = mNav.AddVertex( MATH::TFloat32Point3D( x0, 0.0f, z1 ) );
                const UInt32 v2 = mNav.AddVertex( MATH::TFloat32Point3D( x1, 0.0f, z1 ) );
                const UInt32 v3 = mNav.AddVertex( MATH::TFloat32Point3D( x1, 0.0f, z0 ) );
                const UInt32 q[ 4 ] = { v0, v1, v2, v3 };
                mNav.AddConvexPolygon( q, 4U, 1U, 1.0f );
            }
        }
        mNav.RebuildAdjacency();

        CSceneWorld mWorld;
        CSceneBehaveTreeBridge mBridge( mWorld );
        mBridge.SetMutableWalkableMesh( &mNav );
        mWorld.RegisterSystem( &mBridge );

        const SEntityId mvAgent = mWorld.CreateEntity();
        mWorld.ActivateEntity( mvAgent );
        mWorld.SetLocalPosition( mvAgent, CSceneWorld::TPos3( 1.5, 0.0, 4.5 ) );
        const SEntityId mvObs = mWorld.CreateEntity();
        mWorld.ActivateEntity( mvObs );
        mWorld.SetLocalPosition( mvObs, CSceneWorld::TPos3( 7.5, 0.0, 1.5 ) ); /* starts off center strip */
        const SEntityId mvMod = mWorld.CreateEntity();
        mWorld.ActivateEntity( mvMod );
        mWorld.SetLocalPosition( mvMod, CSceneWorld::TPos3( 7.5, 0.0, 1.5 ) );
        mWorld.PropagateTransforms();

        BEHAVETREE::SBehaveCrowdAgentConfig mCfg;
        mCfg.radius = 0.6f; mCfg.maxSpeed = 4.0f; mCfg.repathIntervalSeconds = 0.05f;
        const UInt32 agId = mBridge.RegisterCrowdAgent( mvAgent, mCfg );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.RegisterDynamicObstacleEntity( mvObs, 1.0f, 1.5f, true, true ) );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.RegisterAreaModifierEntity( mvMod, MATH::TFloat32Point3D( 0.8f, 1.0f, 0.8f ), ( 1U << 5 ), 12.0f ) );

        /* Pack/Unpack + GetRadiusOf */
        const UInt64 packedAg = CSceneBehaveTreeBridge::PackEntityId( mvAgent );
        const SEntityId unpackedAg = CSceneBehaveTreeBridge::UnpackEntityId( packedAg );
        GUCEF_TESTFW_ASSERT_TRUE( unpackedAg.index == mvAgent.index && unpackedAg.generation == mvAgent.generation );
        Float32 radOut = 0.0f;
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.GetRadiusOf( packedAg, radOut ) && fabs( radOut - 0.6f ) < 1e-4f );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.GetRadiusOf( CSceneBehaveTreeBridge::PackEntityId( mvObs ), radOut ) && fabs( radOut - 1.0f ) < 1e-4f );

        /* Verify modifier applied on row 0 col 2 (poly index 2) */
        GUCEF_TESTFW_ASSERT_TRUE( mNav.GetPolygon( 2U ).areaFlags == ( 1U << 5 ) );

        BEHAVETREE::CBehaveMoveRequest mReq;
        mReq.SetGoalLocation( MATH::TFloat32Vector3D( 13.5f, 0.0f, 4.5f ) );
        mReq.SetPathfindingUsed( true );
        mReq.SetAcceptableRadius( 0.6f );
        BEHAVETREE::CBehaveMoveHandle mh;
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.StartEntityMove( mvAgent, mReq, mh ) );
        mWorld.StepFixedOnce();

        /* Move obstacle into center strip (row 1 col 2, poly index 7) and modifier to row 2 col 2 (poly index 12) */
        mWorld.SetLocalPosition( mvObs, CSceneWorld::TPos3( 7.5, 0.0, 4.5 ) );
        mWorld.SetLocalPosition( mvMod, CSceneWorld::TPos3( 7.5, 0.0, 7.5 ) );
        mWorld.PropagateTransforms();
        for ( int s = 0; s < 15; ++s )
            mWorld.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_FALSE( mNav.IsPolygonWalkable( 7U ) );
        GUCEF_TESTFW_ASSERT_TRUE( mNav.GetPolygon( 2U ).areaFlags == 1U );            /* reverted */
        GUCEF_TESTFW_ASSERT_TRUE( mNav.GetPolygon( 12U ).areaFlags == ( 1U << 5 ) ); /* moved */
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.GetCrowdManager().GetAgentRepathCount( agId ) >= 1U );

        /* AbortEntityMove + Unregister + OnEntityDestroyed */
        mBridge.AbortEntityMove( mvAgent, mh );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.GetEntityMoveStatus( mvAgent, mh ) == BEHAVETREE::BEHAVEMOVESTATUS_IDLE );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.UnregisterAreaModifierEntity( mvMod ) );
        GUCEF_TESTFW_ASSERT_TRUE( mNav.GetPolygon( 12U ).areaFlags == 1U );
        mBridge.OnEntityDestroyed( mvAgent );
        GUCEF_TESTFW_ASSERT_TRUE( mBridge.GetAgentBindingCount() == 0U );
        mWorld.UnregisterSystem( &mBridge );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioBridgeSmoothingConeUserIdFilterStaggerAndLifecycle" )
    {
        GEOMETRY::CTRayCaster< Float32 > rayCaster;
        const MATH::CTTransform3D< Float32 > wallXform(
            MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 5.0f ),
            MATH::CTQuaternion< Float32 >(),
            MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
        GEOMETRY::CTGeoPlane< Float32 > wall( wallXform );
        wall.SetUserId( 555ULL );
        wall.SetExtents( GEOMETRY::CTRectangle< Float32 >(
            MATH::CTPoint2D< Float32 >( -50.0f, -50.0f ),
            MATH::CTPoint2D< Float32 >(  50.0f,  50.0f ) ) );
        rayCaster.AddObject( wall );
        rayCaster.Update();

        CSceneWorld world;
        CSceneAudioBridge audioBridge( world );
        world.SetAudioBridge( &audioBridge );

        const SEntityId listener = world.CreateEntity();
        const SEntityId emA = world.CreateEntity();
        const SEntityId emB = world.CreateEntity();
        const SEntityId emC = world.CreateEntity();
        world.ActivateEntity( listener );
        world.ActivateEntity( emA );
        world.ActivateEntity( emB );
        world.ActivateEntity( emC );
        world.SetLocalPosition( listener, CSceneWorld::TPos3( 0.0, 0.0, 0.0 ) );
        world.SetLocalPosition( emA, CSceneWorld::TPos3( 0.0, 0.0, 10.0 ) );
        world.SetLocalPosition( emB, CSceneWorld::TPos3( 0.0, 0.0, 10.0 ) );
        world.SetLocalPosition( emC, CSceneWorld::TPos3( 0.0, 0.0, 10.0 ) );
        /* Rotate emA 90 degrees around +Y: default forward (0,0,-1) -> (-1,0,0) */
        world.SetLocalRotation( emA, MATH::CTQuaternion< Float32 >::FromAxisAngle(
            MATH::CTDirectionVector3D< Float32 >::UnitY(),
            MATH::CTRadian< Float32 >( 1.5707963f ) ) );
        world.PropagateTransforms();

        audioBridge.SetActiveListenerEntity( listener );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( emA ) > 0ULL );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( emB ) > 0ULL );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.RegisterEmitter( emC ) > 0ULL );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterCount() == 3U );

        /* Prime unoccluded initial sample using an empty ray caster (first sample initializes state without lag) */
        GEOMETRY::CTRayCaster< Float32 > emptyCaster;
        audioBridge.SetOcclusionRayCaster( &emptyCaster );
        audioBridge.GetOcclusionEstimator().SetSourceRadius( 0.0f );
        audioBridge.GetOcclusionEstimator().SetListenerRadius( 0.0f );
        audioBridge.SetOcclusionSmoothingRate( 4.0f );
        audioBridge.SetOcclusionCheckInterval( 0.0f );
        world.StepFixedOnce();

        /* 1) Attach blocking wall -> exponential occlusion smoothing ramps monotonically */
        audioBridge.SetOcclusionRayCaster( &rayCaster );
        world.StepFixedOnce();
        AUDIO::SEmitterState stA;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emA, stA ) );
        const Float32 occ1 = stA.occlusion;
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emA, stA ) );
        const Float32 occ2 = stA.occlusion;
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emA, stA ) );
        const Float32 occ3 = stA.occlusion;
        GUCEF_TESTFW_ASSERT_TRUE( occ1 > 0.0f && occ1 < occ2 && occ2 < occ3 && occ3 < 1.0f );

        /* 2) Emitter directional cone placement sync */
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stA.direction.x + 1.0f ) < 0.05f );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stA.direction.z ) < 0.05f );

        /* 3) SetEmitterOcclusionResponse */
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.SetEmitterOcclusionResponse( emA, -18.0f, 1200.0f ) );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emA, stA ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stA.occlusionGainInDecibels + 18.0f ) < 1e-3f );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stA.occlusionCutoff - 1200.0f ) < 1e-2f );

        /* 4) GetLastEmitterOcclusionEstimate exact fields */
        GEOMETRY::TFloat32AudioOcclusionEstimate lastEst;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetLastEmitterOcclusionEstimate( emA, lastEst ) );
        GUCEF_TESTFW_ASSERT_TRUE( lastEst.directBlocked && lastEst.raysCast == 1U && lastEst.raysBlocked == 1U );

        /* 5) SetEmitterIgnoredGeoUserId ignores wall for emA while emB remains occluded */
        audioBridge.SetOcclusionSmoothingRate( 0.0f );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.SetEmitterIgnoredGeoUserId( emA, 555ULL ) );
        world.StepFixedOnce();
        AUDIO::SEmitterState stB;
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emA, stA ) );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emB, stB ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stA.occlusion ) < 1e-4f );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stB.occlusion - 1.0f ) < 1e-4f );
        audioBridge.SetEmitterIgnoredGeoUserId( emA, 0ULL );

        /* 6) SetEmitterOcclusionEnabled( false ) zeroes occlusion & skips raycasts */
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.SetEmitterOcclusionEnabled( emB, false ) );
        world.StepFixedOnce();
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterState( emB, stB ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( stB.occlusion ) < 1e-4f && fabs( stB.obstruction ) < 1e-4f );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.SetEmitterOcclusionEnabled( emB, true ) );

        /* 7) 3-emitter staggered occlusion budgeting spreads evaluations across ticks */
        audioBridge.SetOcclusionCheckInterval( 0.1f );
        UInt32 prevEvals = audioBridge.GetOcclusionEvalCount();
        UInt32 maxDelta = 0U;
        for ( int f = 0; f < 12; ++f )
        {
            world.StepFixedOnce();
            const UInt32 nowEvals = audioBridge.GetOcclusionEvalCount();
            const UInt32 d = nowEvals - prevEvals;
            if ( d > maxDelta )
                maxDelta = d;
            prevEvals = nowEvals;
        }
        GUCEF_TESTFW_ASSERT_TRUE( maxDelta <= 1U );

        /* 8) OnEntityDestroyed cleans up emitter and handles destroyed active listener safely */
        world.DestroyEntityImmediate( emC );
        GUCEF_TESTFW_ASSERT_TRUE( audioBridge.GetEmitterCount() == 2U );
        world.DestroyEntityImmediate( listener );
        world.StepFixedOnce();

        audioBridge.SetOcclusionRayCaster( GUCEF_NULL );
        world.SetAudioBridge( GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END
}

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        GUCEF::CORE::CString logFilename = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( logFilename, "gucefSCENE_Bridges_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF_TESTFW_INIT( "gucefSCENE_Bridges_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "gucefSCENE_Bridges_TestApp_Results.xml" );

        PerformSceneBridgesTests();

        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        GUCEF::CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                       "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END
