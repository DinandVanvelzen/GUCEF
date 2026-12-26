/*
 *  gucefSCENE_TestApp: GUCEF test application for gucefSCENE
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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#include "TestSceneCore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::SCENE;

class CMockSocketProvider : public ISocketTransformProvider
{
    public:

    CMockSocketProvider( SEntityId owner, const char* socketName, Float64 ox, Float64 oy, Float64 oz )
        : m_owner( owner )
        , m_socketName( socketName )
    {
        m_offset[ 0 ] = ox;
        m_offset[ 1 ] = oy;
        m_offset[ 2 ] = oz;
    }

    virtual bool TryGetSocketLocalTransform(
        SEntityId parentEntity,
        const CORE::CString& socketName,
        Float64 outPos[ 3 ],
        Float64 outQuatXYZW[ 4 ] ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( parentEntity == m_owner && socketName == m_socketName )
        {
            outPos[ 0 ] = m_offset[ 0 ];
            outPos[ 1 ] = m_offset[ 1 ];
            outPos[ 2 ] = m_offset[ 2 ];
            outQuatXYZW[ 0 ] = 0.0;
            outQuatXYZW[ 1 ] = 0.0;
            outQuatXYZW[ 2 ] = 0.0;
            outQuatXYZW[ 3 ] = 1.0;
            return true;
        }
        return false;
    }

    private:

    SEntityId m_owner;
    CORE::CString m_socketName;
    Float64 m_offset[ 3 ];
};

class CRenderBatchRecorder : public ISceneRenderBridge
{
    public:

    explicit CRenderBatchRecorder( const char* name )
        : m_name( name )
        , m_syncCount( 0U )
        , m_lastCount( 0U )
        , m_destroyedCount( 0U )
    {
        m_lastFirstPos[ 0 ] = m_lastFirstPos[ 1 ] = m_lastFirstPos[ 2 ] = 0.0f;
    }

    virtual const char* GetBridgeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }
    virtual void BeginFrameSync( const Float64[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE { ++m_syncCount; }
    virtual void PushTransformBatch( const SRenderTransformBatch& batch ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_lastCount = batch.count;
        if ( batch.count > 0U && GUCEF_NULL != batch.positions )
        {
            m_lastFirstPos[ 0 ] = batch.positions[ 0 ];
            m_lastFirstPos[ 1 ] = batch.positions[ 1 ];
            m_lastFirstPos[ 2 ] = batch.positions[ 2 ];
        }
    }
    virtual void OnEntityDestroyed( SEntityId ) GUCEF_VIRTUAL_OVERRIDE { ++m_destroyedCount; }
    virtual void EndFrameSync( void ) GUCEF_VIRTUAL_OVERRIDE {}

    UInt32 m_syncCount;
    UInt32 m_lastCount;
    UInt32 m_destroyedCount;
    Float32 m_lastFirstPos[ 3 ];

    private:

    const char* m_name;
};

class CPhaseSpySystem : public ISceneSystem
{
    public:

    CPhaseSpySystem( TSceneTickPhase phase, UInt32* counter ) : m_phase( phase ), m_counter( counter ) {}
    virtual const char* GetSystemName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "CPhaseSpySystem"; }
    virtual TSceneTickPhase GetPhase( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_phase; }
    virtual void Execute( Float64 ) GUCEF_VIRTUAL_OVERRIDE { if ( m_counter ) ++( *m_counter ); }

    private:

    TSceneTickPhase m_phase;
    UInt32* m_counter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSceneCoreTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefSCENE Core" );

    GUCEF_TESTFW_TESTCASE( "ModuleAndComponentRegistry" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( SceneModuleLoadProbe() );
        GUCEF_TESTFW_ASSERT_TRUE( SceneModulePublicSpecProbe() );

        CComponentRegistry& reg = CSceneGlobal::Instance()->GetComponentRegistry();
        GUCEF_TESTFW_ASSERT_TRUE( reg.GetRegisteredTypeCount() >= 11U );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "NameTag" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "Bounds" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "Velocity" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "PhysicsBodyRef" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "AnimationRef" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "AudioEmitterRef" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "AudioListener" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "RenderableRef" ) != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( reg.FindByName( "Replication" ) != GUCEF_NULL );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EntityLifecycleGenerationsAndHybridStorage" )
    {
        CSceneWorld world;
        const SEntityId e1 = world.CreateEntity();
        GUCEF_TESTFW_ASSERT_TRUE( e1.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( world.IsAlive( e1 ) );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetLifecycle( e1 ) == ENTITYLIFECYCLE_INITIALIZED );
        GUCEF_TESTFW_ASSERT_TRUE( world.ActivateEntity( e1 ) == SCENERESULT_SUCCESS );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetLifecycle( e1 ) == ENTITYLIFECYCLE_ACTIVE );
        GUCEF_TESTFW_ASSERT_TRUE( world.SetEntityDormant( e1 ) == SCENERESULT_SUCCESS );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetLifecycle( e1 ) == ENTITYLIFECYCLE_DORMANT );

        /* Hot archetype column (Bounds + Velocity) */
        SBoundsComponent* bounds = world.AddOrGetComponent< SBoundsComponent >( e1, "Bounds" );
        SVelocityComponent* vel = world.AddOrGetComponent< SVelocityComponent >( e1, "Velocity" );
        GUCEF_TESTFW_ASSERT_TRUE( bounds != GUCEF_NULL && vel != GUCEF_NULL );
        vel->linear[ 0 ] = 12.5f;
        GUCEF_TESTFW_ASSERT_TRUE( world.GetHotTable().GetEntityCount() == 1U );

        /* Sparse pool (NameTag) */
        SNameTagComponent* nt = world.AddOrGetComponent< SNameTagComponent >( e1, "NameTag" );
        GUCEF_TESTFW_ASSERT_TRUE( nt != GUCEF_NULL );
        nt->name = "Player";
        GUCEF_TESTFW_ASSERT_TRUE( world.GetComponent< SNameTagComponent >( e1, "NameTag" )->name == "Player" );

        /* Generational recycling rejects stale handles */
        GUCEF_TESTFW_ASSERT_TRUE( world.DestroyEntityImmediate( e1 ) == SCENERESULT_SUCCESS );
        GUCEF_TESTFW_ASSERT_FALSE( world.IsAlive( e1 ) );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetAliveEntityCount() == 0U );

        const SEntityId e2 = world.CreateEntity();
        GUCEF_TESTFW_ASSERT_TRUE( e2.index == e1.index );
        GUCEF_TESTFW_ASSERT_TRUE( e2.generation > e1.generation );
        GUCEF_TESTFW_ASSERT_FALSE( world.IsAlive( e1 ) );
        GUCEF_TESTFW_ASSERT_TRUE( world.IsAlive( e2 ) );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformHierarchyDirtyPropagationAndSockets" )
    {
        CSceneWorld world;
        const SEntityId root = world.CreateEntity();
        const SEntityId child = world.CreateEntity();
        const SEntityId grand = world.CreateEntity();
        world.ActivateEntity( root );
        world.ActivateEntity( child );
        world.ActivateEntity( grand );

        GUCEF_TESTFW_ASSERT_TRUE( world.SetParent( child, root, "hand_r" ) == SCENERESULT_SUCCESS );
        GUCEF_TESTFW_ASSERT_TRUE( world.SetParent( grand, child ) == SCENERESULT_SUCCESS );
        /* Reject cycle */
        GUCEF_TESTFW_ASSERT_TRUE( world.SetParent( root, grand ) == SCENERESULT_CYCLE_DETECTED );

        CMockSocketProvider sockets( root, "hand_r", 1.5, 2.0, 0.0 );
        world.SetSocketTransformProvider( &sockets );

        world.SetLocalPosition( root, CSceneWorld::TPos3( 10.0, 0.0, 0.0 ) );
        world.SetLocalPosition( child, CSceneWorld::TPos3( 0.5, 0.0, 0.0 ) );
        world.SetLocalPosition( grand, CSceneWorld::TPos3( 0.0, 3.0, 0.0 ) );
        world.PropagateTransforms();

        const CSceneWorld::TPos3& gw = world.GetTransforms().GetTransform( grand.index ).worldPos;
        GUCEF_TESTFW_ASSERT_TRUE( fabs( gw.x - 12.0 ) < 1e-5 );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( gw.y - 5.0 ) < 1e-5 );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( gw.z - 0.0 ) < 1e-5 );

        /* Clean pass skips non-socket entities; only the socket-attached child re-evaluates */
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( world.GetTransforms().GetLastPropagatedCount() == 1U );

        /* Without an active socket provider, a clean hierarchy propagates zero nodes */
        world.SetSocketTransformProvider( GUCEF_NULL );
        world.PropagateTransforms();
        GUCEF_TESTFW_ASSERT_TRUE( world.GetTransforms().GetLastPropagatedCount() == 0U );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LargeWorldCoordinatesAndOriginRebasing" )
    {
        CSceneWorld world;
        const SEntityId ship = world.CreateEntity();
        world.ActivateEntity( ship );
        SRenderableRefComponent* rr = world.AddOrGetComponent< SRenderableRefComponent >( ship, "RenderableRef" );
        rr->renderHandle = 42ULL;

        const Float64 farX = 100000000.0;
        const Float64 offset = 1.25;
        world.SetLocalPosition( ship, CSceneWorld::TPos3( farX + offset, 0.0, 0.0 ) );
        world.PropagateTransforms();
        world.SetCameraOrigin( farX, 0.0, 0.0 );

        CRenderBatchRecorder recorder( "LWCRecorder" );
        world.AddRenderBridge( &recorder );
        world.StepFixedOnce();

        GUCEF_TESTFW_ASSERT_TRUE( recorder.m_lastCount == 1U );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( recorder.m_lastFirstPos[ 0 ] - 1.25f ) < 1e-4f );

        /* Rebase world origin by 1e8 m; world position stays exact */
        world.RebaseOrigin( CSceneWorld::TPos3( farX, 0.0, 0.0 ) );
        world.PropagateTransforms();
        const CSceneWorld::TPos3& rebased = world.GetTransforms().GetTransform( ship.index ).worldPos;
        GUCEF_TESTFW_ASSERT_TRUE( fabs( rebased.x - 1.25 ) < 1e-9 );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( world.GetOriginOffset().x - farX ) < 1e-9 );
        world.RemoveRenderBridge( &recorder );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FixedPointQ32_32LockstepDeterminismAndHasher" )
    {
        SSceneWorldConfig cfg;
        cfg.determinismMode = DETERMINISMMODE_DETERMINISTIC_LOCKSTEP;
        cfg.rngSeed = 0xCAFEBABE12345678ULL;
        cfg.guidSeed = 9999ULL;

        CSceneWorldFixed wA( cfg );
        CSceneWorldFixed wB( cfg );

        for ( int i = 0; i < 16; ++i )
        {
            const SEntityId a = wA.CreateEntity();
            const SEntityId b = wB.CreateEntity();
            wA.ActivateEntity( a );
            wB.ActivateEntity( b );
            const MATH::TFixed32_32 dx = MATH::TFixed32_32( static_cast< Float64 >( i * 2 ) );
            wA.SetLocalPosition( a, CSceneWorldFixed::TPos3( dx, MATH::TFixed32_32( 0.0 ), MATH::TFixed32_32( 0.0 ) ) );
            wB.SetLocalPosition( b, CSceneWorldFixed::TPos3( dx, MATH::TFixed32_32( 0.0 ), MATH::TFixed32_32( 0.0 ) ) );
            wA.NextRandomUInt64();
            wB.NextRandomUInt64();
        }
        wA.StepFixedOnce();
        wB.StepFixedOnce();

        const UInt64 hashA = wA.ComputeStateHash();
        const UInt64 hashB = wB.ComputeStateHash();
        GUCEF_TESTFW_ASSERT_TRUE( hashA != 0ULL );
        GUCEF_TESTFW_ASSERT_TRUE( hashA == hashB );

        /* Mutating one entity changes the hash deterministically */
        const SEntityId extra = wB.CreateEntity();
        wB.ActivateEntity( extra );
        GUCEF_TESTFW_ASSERT_TRUE( wA.ComputeStateHash() != wB.ComputeStateHash() );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TwelvePhaseSchedulerCommandBufferAndMultiRenderBridge" )
    {
        CSceneWorld world;
        GUCEF::vector< TSceneTickPhase > trace;
        world.RecordPhaseExecution( trace, true );

        UInt32 sysHits = 0U;
        CPhaseSpySystem spy( SCENEPHASE_FIXED_GAMEPLAY, &sysHits );
        world.RegisterSystem( &spy );

        CRenderBatchRecorder rb1( "Ogre14" );
        CRenderBatchRecorder rb2( "OgreNext3" );
        world.AddRenderBridge( &rb1 );
        world.AddRenderBridge( &rb2 );

        const SEntityId e = world.CreateEntity();
        world.ActivateEntity( e );
        world.AddOrGetComponent< SRenderableRefComponent >( e, "RenderableRef" );

        /* Queue deferred destroy via command buffer */
        world.GetCommandBuffer().EnqueueDestroy( e );
        world.StepFixedOnce();

        GUCEF_TESTFW_ASSERT_TRUE( trace.size() == static_cast< size_t >( SCENEPHASE_COUNT ) );
        for ( size_t i = 0U; i < trace.size(); ++i )
            GUCEF_TESTFW_ASSERT_TRUE( trace[ i ] == static_cast< TSceneTickPhase >( i ) );

        GUCEF_TESTFW_ASSERT_TRUE( sysHits == 1U );
        GUCEF_TESTFW_ASSERT_TRUE( rb1.m_syncCount == 1U && rb2.m_syncCount == 1U );
        /* Entity destroyed in POST_FRAME_CLEANUP and both render bridges notified */
        GUCEF_TESTFW_ASSERT_FALSE( world.IsAlive( e ) );
        GUCEF_TESTFW_ASSERT_TRUE( rb1.m_destroyedCount == 1U && rb2.m_destroyedCount == 1U );
        world.RemoveRenderBridge( &rb1 );
        world.RemoveRenderBridge( &rb2 );
        world.UnregisterSystem( &spy );
    }
    GUCEF_TESTFW_TESTCASE_END
}
