/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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
#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestWorld2DAndTooling.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWaveP12TestHelper
{
    public:

    static UInt64 RunFixed2DHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector2D< TFix > TVec2;

        CPhysicsScene2DFixed scene;
        CPhysicsWorld2DFixed& w = scene.GetWorldMutable();
        w.SetGravity( TVec2( TK::FromFloat64( 0.0 ), TK::FromFloat64( -9.81 ) ) );

        SPhysicsBody2DDesc< TFix, TFix > floorDesc( PHYSICSBODYTYPE_STATIC );
        GUCEF::vector< TVec2 > chainPts;
        for ( Int32 i = -3; i <= 3; ++i )
            chainPts.push_back( TVec2( TK::FromFloat64( i * 2.0 ), TK::FromFloat64( 0.0 ) ) );
        floorDesc.m_collider = CTPhysicsCollider2D< TFix >::Chain( chainPts, false );
        scene.AddBody( floorDesc );

        SPhysicsBody2DDesc< TFix, TFix > ballDesc( PHYSICSBODYTYPE_DYNAMIC );
        ballDesc.m_position = TVec2( TK::FromFloat64( -1.0 ), TK::FromFloat64( 2.0 ) );
        ballDesc.m_linearVelocity = TVec2( TK::FromFloat64( 2.0 ), TK::FromFloat64( 0.0 ) );
        ballDesc.m_collider = CTPhysicsCollider2D< TFix >::Circle( TK::FromFloat64( 0.5 ) );
        ballDesc.m_collider.m_restitution = TK::FromFloat64( 0.4 );
        const SPhysicsObjectId ballId = scene.AddBody( ballDesc );

        SPhysicsBody2DDesc< TFix, TFix > boxDesc( PHYSICSBODYTYPE_DYNAMIC );
        boxDesc.m_position = TVec2( TK::FromFloat64( 1.0 ), TK::FromFloat64( 2.5 ) );
        boxDesc.m_collider = CTPhysicsCollider2D< TFix >::Box( TK::FromFloat64( 0.4 ), TK::FromFloat64( 0.4 ) );
        const SPhysicsObjectId boxId = scene.AddBody( boxDesc );

        SPhysicsJoint2DDesc< TFix > jd( PHYSICSJOINT2D_DISTANCE );
        jd.m_bodyA = ballId;
        jd.m_bodyB = boxId;
        jd.m_restLength = TK::FromFloat64( 2.1 );
        scene.AddJoint( jd );

        const TFix dt = TK::FromFloat64( 1.0 / 60.0 );
        for ( UInt32 s = 0U; s < 40U; ++s )
            scene.Step( dt );
        return scene.ComputeStateHash();
    }

    static void ApplyInput3DFixed( UInt64, const UInt8* inputBytes, UInt32 inputSize, CPhysicsWorldFixed& world, void* userData )
    {
        if ( inputSize >= sizeof( Int32 ) && userData != GUCEF_NULL )
        {
            Int32 forceRaw = 0;
            memcpy( &forceRaw, inputBytes, sizeof( Int32 ) );
            const SPhysicsObjectId* bodyId = static_cast< const SPhysicsObjectId* >( userData );
            world.AddBodyForce( *bodyId, MATH::CTVector3D< MATH::TFixed32_32 >(
                CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( static_cast< Float64 >( forceRaw ) ),
                CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( 0.0 ),
                CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( 0.0 ) ) );
        }
    }

    static void ApplyInput2DFixed( UInt64, const UInt8* inputBytes, UInt32 inputSize, CPhysicsWorld2DFixed& world, void* userData )
    {
        if ( inputSize >= sizeof( Int32 ) && userData != GUCEF_NULL )
        {
            Int32 forceRaw = 0;
            memcpy( &forceRaw, inputBytes, sizeof( Int32 ) );
            const SPhysicsObjectId* bodyId = static_cast< const SPhysicsObjectId* >( userData );
            world.AddBodyForce( *bodyId, MATH::CTVector2D< MATH::TFixed32_32 >(
                CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( static_cast< Float64 >( forceRaw ) ),
                CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( 0.0 ) ) );
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWorld2DAndToolingTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - World2DAndTooling" );

    GUCEF_TESTFW_TESTCASE( "World2DShapesChainsOneWayAndEffectors" )
        try
        {
            typedef MATH::CTVector2D< Float32 > TVec2;
            const Float32 dt = 1.0f / 60.0f;

            /* 1. Multi-segment chain produces zero ghost bumps when sliding */
            CPhysicsWorld2D world;
            SPhysicsBody2DDesc< Float32, Float32 > chainDesc( PHYSICSBODYTYPE_STATIC );
            GUCEF::vector< TVec2 > chainVerts;
            for ( Int32 i = 0; i <= 5; ++i )
                chainVerts.push_back( TVec2( static_cast< Float32 >( i ) * 2.0f, 0.0f ) );
            chainDesc.m_collider = CTPhysicsCollider2D< Float32 >::Chain( chainVerts, false );
            chainDesc.m_collider.m_friction = 0.0f;
            world.AddBody( chainDesc );

            SPhysicsBody2DDesc< Float32, Float32 > sliderDesc( PHYSICSBODYTYPE_DYNAMIC );
            sliderDesc.m_position = TVec2( 0.5f, 0.5f );
            sliderDesc.m_linearVelocity = TVec2( 6.0f, 0.0f );
            sliderDesc.m_fixedRotation = true;
            sliderDesc.m_collider = CTPhysicsCollider2D< Float32 >::Box( 0.5f, 0.5f );
            sliderDesc.m_collider.m_friction = 0.0f;
            const SPhysicsObjectId sliderId = world.AddBody( sliderDesc );

            Float32 maxVy = 0.0f;
            for ( UInt32 s = 0U; s < 60U; ++s )
            {
                world.Step( dt );
                const Float32 vy = fabsf( world.GetBodyLinearVelocity( sliderId ).y );
                if ( vy > maxVy ) maxVy = vy;
            }
            GUCEF_TESTFW_ASSERT_TRUE( world.GetBodyPosition( sliderId ).x > 5.0f );
            GUCEF_TESTFW_ASSERT_TRUE( maxVy < 0.15f );

            /* 2. One-way platform allows passing upward and blocks falling down */
            CPhysicsWorld2D owWorld;
            SPhysicsBody2DDesc< Float32, Float32 > platDesc( PHYSICSBODYTYPE_STATIC );
            platDesc.m_position = TVec2( 0.0f, 2.0f );
            platDesc.m_collider = CTPhysicsCollider2D< Float32 >::Segment( TVec2( -3.0f, 0.0f ), TVec2( 3.0f, 0.0f ) );
            platDesc.m_collider.m_flags = PHYSICSCOLLIDER2D_ONE_WAY;
            platDesc.m_collider.m_oneWayNormal = TVec2( 0.0f, 1.0f );
            owWorld.AddBody( platDesc );

            SPhysicsBody2DDesc< Float32, Float32 > jumperDesc( PHYSICSBODYTYPE_DYNAMIC );
            jumperDesc.m_position = TVec2( 0.0f, 0.5f );
            jumperDesc.m_linearVelocity = TVec2( 0.0f, 8.0f );
            jumperDesc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.3f );
            const SPhysicsObjectId jumperId = owWorld.AddBody( jumperDesc );

            Float32 peakY = 0.0f;
            for ( UInt32 s = 0U; s < 120U; ++s )
            {
                owWorld.Step( dt );
                const Float32 y = owWorld.GetBodyPosition( jumperId ).y;
                if ( y > peakY ) peakY = y;
            }
            /* Passed cleanly above platform (y=2.0) and came back to rest on top of it */
            GUCEF_TESTFW_ASSERT_TRUE( peakY > 2.8f );
            GUCEF_TESTFW_ASSERT_TRUE( owWorld.GetBodyPosition( jumperId ).y >= 2.25f );

            /* 3. Area effector buoyancy, enter event & deterministic queries */
            CPhysicsWorld2D effWorld;
            CTPhysicsAreaEffector2D< Float32, Float32 > buoy;
            buoy.m_center = TVec2( 0.0f, 0.0f );
            buoy.m_halfExtents = TVec2( 5.0f, 3.0f );
            buoy.m_channels = PHYSICSEFFECTOR2D_BUOYANCY;
            buoy.m_surfaceY = 1.0f;
            buoy.m_fluidDensity = 3.0f;
            buoy.m_linearDrag = 2.5f;
            effWorld.AddAreaEffector( buoy );

            SPhysicsBody2DDesc< Float32, Float32 > corkDesc( PHYSICSBODYTYPE_DYNAMIC );
            corkDesc.m_position = TVec2( 0.0f, 0.0f );
            corkDesc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.4f );
            const SPhysicsObjectId corkId = effWorld.AddBody( corkDesc );

            effWorld.Step( dt );
            GUCEF_TESTFW_ASSERT_TRUE( effWorld.GetAreaEvents().size() == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( effWorld.GetAreaEvents()[ 0 ].m_eventType == PHYSICSAREA_ENTER );
            for ( UInt32 s = 0U; s < 90U; ++s )
                effWorld.Step( dt );
            GUCEF_TESTFW_ASSERT_TRUE( effWorld.GetBodyPosition( corkId ).y > 0.5f );

            SPhysicsRayHit2D< Float32, Float32 > hit;
            GUCEF_TESTFW_ASSERT_TRUE( effWorld.RayCast( TVec2( -5.0f, effWorld.GetBodyPosition( corkId ).y ), TVec2( 1.0f, 0.0f ), 10.0f, hit ) );
            GUCEF_TESTFW_ASSERT_TRUE( hit.m_bodyId == corkId );

            GUCEF::vector< SPhysicsObjectId > overlapped;
            effWorld.OverlapCircle( effWorld.GetBodyPosition( corkId ), 0.5f, overlapped );
            GUCEF_TESTFW_ASSERT_TRUE( overlapped.size() == 1U && overlapped[ 0 ] == corkId );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "World2DJointsAndFixedPointDeterminism" )
        try
        {
            typedef MATH::CTVector2D< Float32 > TVec2;
            const Float32 dt = 1.0f / 60.0f;

            CPhysicsWorld2D w;
            w.SetGravity( TVec2( 0.0f, 0.0f ) );

            SPhysicsBody2DDesc< Float32, Float32 > aDesc( PHYSICSBODYTYPE_STATIC );
            aDesc.m_position = TVec2( 0.0f, 0.0f );
            aDesc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.3f );
            const SPhysicsObjectId idA = w.AddBody( aDesc );

            SPhysicsBody2DDesc< Float32, Float32 > bDesc( PHYSICSBODYTYPE_DYNAMIC );
            bDesc.m_position = TVec2( 2.0f, 0.0f );
            bDesc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.3f );
            const SPhysicsObjectId idB = w.AddBody( bDesc );

            SPhysicsBody2DDesc< Float32, Float32 > cDesc( PHYSICSBODYTYPE_DYNAMIC );
            cDesc.m_position = TVec2( 5.0f, 0.0f );
            cDesc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.3f );
            const SPhysicsObjectId idC = w.AddBody( cDesc );

            /* Distance joint pulls body B to restLength 1.5 */
            SPhysicsJoint2DDesc< Float32 > dj( PHYSICSJOINT2D_DISTANCE );
            dj.m_bodyA = idA;
            dj.m_bodyB = idB;
            dj.m_restLength = 1.5f;
            w.AddJoint( dj );

            /* Target joint pulls body C to (5, 3) */
            SPhysicsJoint2DDesc< Float32 > tj( PHYSICSJOINT2D_TARGET );
            tj.m_bodyA = idC;
            tj.m_targetPos = TVec2( 5.0f, 3.0f );
            tj.m_maxMotorForce = 50.0f;
            w.AddJoint( tj );

            /* Gear joint couples B and C angular velocities */
            SPhysicsBody2DDesc< Float32, Float32 > g1Desc( PHYSICSBODYTYPE_DYNAMIC );
            g1Desc.m_position = TVec2( -3.0f, 0.0f );
            g1Desc.m_angularVelocity = 4.0f;
            g1Desc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.5f );
            const SPhysicsObjectId g1 = w.AddBody( g1Desc );
            SPhysicsBody2DDesc< Float32, Float32 > g2Desc( PHYSICSBODYTYPE_DYNAMIC );
            g2Desc.m_position = TVec2( -5.0f, 0.0f );
            g2Desc.m_collider = CTPhysicsCollider2D< Float32 >::Circle( 0.5f );
            const SPhysicsObjectId g2 = w.AddBody( g2Desc );
            SPhysicsJoint2DDesc< Float32 > gj( PHYSICSJOINT2D_GEAR );
            gj.m_bodyA = g1;
            gj.m_bodyB = g2;
            gj.m_ratio = 2.0f;
            w.AddJoint( gj );

            for ( UInt32 s = 0U; s < 45U; ++s )
                w.Step( dt );

            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ( w.GetBodyPosition( idB ) - w.GetBodyPosition( idA ) ).GetLength() - 1.5f ) < 0.1f );
            GUCEF_TESTFW_ASSERT_TRUE( w.GetBodyPosition( idC ).y > 2.0f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( w.GetBodyAngularVelocity( g1 ) + 2.0f * w.GetBodyAngularVelocity( g2 ) ) < 0.1f );

            /* Fixed-point determinism check */
            const UInt64 h1 = CWaveP12TestHelper::RunFixed2DHash();
            const UInt64 h2 = CWaveP12TestHelper::RunFixed2DHash();
            GUCEF_TESTFW_ASSERT_TRUE( h1 != 0ULL );
            GUCEF_TESTFW_ASSERT_TRUE( h1 == h2 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RewindBufferRollback3DAnd2D" )
        try
        {
            typedef MATH::TFixed32_32 TFix;
            typedef CTPhysicsKindTraits< TFix > TK;
            typedef MATH::CTVector3D< TFix > TVec3;
            typedef MATH::CTVector2D< TFix > TVec2;
            const TFix dt = TK::FromFloat64( 1.0 / 60.0 );

            /* 1. 3D fixed-point rewind & non-mutating lag-comp query */
            CPhysicsWorldSettingsFixed settings;
            settings.SetGravity( TVec3( TK::FromFloat64( 0.0 ), TK::FromFloat64( -9.81 ), TK::FromFloat64( 0.0 ) ) );
            settings.SetEnableSleep( false );
            CPhysicsWorldFixed world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapeFixedPtr sphereShape( GUCEF_NEW CPhysicsSphereShapeFixed( TK::FromFloat64( 0.5 ) ) );
            CPhysicsBodyFixed body;
            CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.AddCollider( CPhysicsColliderDescFixed( sphereShape ) );
            bd.m_initialTransform.position = TVec3( TK::FromFloat64( 0.0 ), TK::FromFloat64( 5.0 ), TK::FromFloat64( 0.0 ) );
            world.AddBody( body, bd );
            SPhysicsObjectId bodyId = body.GetId();

            GUCEF::vector< SPhysicsObjectId > tracked( 1U, bodyId );
            GUCEF::vector< TFix > radii( 1U, TK::FromFloat64( 0.5 ) );
            CPhysicsRewindBufferFixed rewind3D;
            rewind3D.Initialize( 64U, 4096U );

            MATH::CTTransform3D< TFix, TFix > tick5Pose;
            for ( UInt64 t = 0U; t < 30U; ++t )
            {
                const Int32 inputForce = ( t >= 10U && t < 20U ) ? 500 : 0;
                rewind3D.RecordTick3D( t, world, tracked, &radii, &inputForce, sizeof( inputForce ) );
                if ( t == 5U )
                    tick5Pose = world.GetBodyTransform( bodyId );
                CWaveP12TestHelper::ApplyInput3DFixed( t, reinterpret_cast< const UInt8* >( &inputForce ), sizeof( inputForce ), world, &bodyId );
                world.Step( dt );
            }
            const UInt64 expectedHash3D = world.ComputeStateHash();

            /* Lag-comp pose & ray query MUST NOT mutate live simulation */
            MATH::CTTransform3D< TFix, TFix > queriedPose;
            GUCEF_TESTFW_ASSERT_TRUE( rewind3D.QueryPoseAtTick( 5U, bodyId, queriedPose ) );
            GUCEF_TESTFW_ASSERT_TRUE( queriedPose.position.y == tick5Pose.position.y );
            SPhysicsObjectId hitId;
            TFix hitDist;
            GUCEF_TESTFW_ASSERT_TRUE( rewind3D.RayCastAtTick( 5U, TVec3( TK::FromFloat64( -5.0 ), tick5Pose.position.y, TK::FromFloat64( 0.0 ) ), TVec3( TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 10.0 ), hitId, hitDist ) );
            GUCEF_TESTFW_ASSERT_TRUE( hitId == bodyId );
            GUCEF_TESTFW_ASSERT_TRUE( world.ComputeStateHash() == expectedHash3D );

            /* Perturb live state, then roll back to tick 10 & resimulate to tick 30 */
            world.SetBodyLinearVelocity( bodyId, TVec3( TK::FromFloat64( 99.0 ), TK::FromFloat64( 99.0 ), TK::FromFloat64( 99.0 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.ComputeStateHash() != expectedHash3D );
            GUCEF_TESTFW_ASSERT_TRUE( rewind3D.RollbackAndResimulate3D( 10U, 30U, world, &CWaveP12TestHelper::ApplyInput3DFixed, &bodyId, dt ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.ComputeStateHash() == expectedHash3D );

            /* 2. 2D fixed-point rewind */
            CPhysicsWorld2DFixed w2d;
            SPhysicsBody2DDesc< TFix, TFix > b2d( PHYSICSBODYTYPE_DYNAMIC );
            b2d.m_position = TVec2( TK::FromFloat64( 0.0 ), TK::FromFloat64( 4.0 ) );
            b2d.m_collider = CTPhysicsCollider2D< TFix >::Circle( TK::FromFloat64( 0.5 ) );
            SPhysicsObjectId id2d = w2d.AddBody( b2d );

            CPhysicsRewindBufferFixed rewind2D;
            rewind2D.Initialize( 64U, 2048U );
            for ( UInt64 t = 0U; t < 25U; ++t )
            {
                const Int32 inputForce = ( t >= 8U && t < 18U ) ? 20 : 0;
                rewind2D.RecordTick2D( t, w2d, &inputForce, sizeof( inputForce ) );
                CWaveP12TestHelper::ApplyInput2DFixed( t, reinterpret_cast< const UInt8* >( &inputForce ), sizeof( inputForce ), w2d, &id2d );
                w2d.Step( dt );
            }
            const UInt64 expectedHash2D = w2d.ComputeStateHash();
            w2d.SetBodyLinearVelocity( id2d, TVec2( TK::FromFloat64( 50.0 ), TK::FromFloat64( -50.0 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( w2d.ComputeStateHash() != expectedHash2D );
            GUCEF_TESTFW_ASSERT_TRUE( rewind2D.RollbackAndResimulate2D( 8U, 25U, w2d, &CWaveP12TestHelper::ApplyInput2DFixed, &id2d, dt ) );
            GUCEF_TESTFW_ASSERT_TRUE( w2d.ComputeStateHash() == expectedHash2D );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FrameRecorderBinaryRoundTrip" )
        try
        {
            CPhysicsFrameRecorder recorder;
            CORE::CDynamicBuffer streamBuf;

            for ( UInt64 s = 0ULL; s < 3ULL; ++s )
            {
                SPhysicsTraceFrame f;
                f.m_stepIndex = s;
                f.m_simTime = static_cast< Float64 >( s ) / 60.0;
                f.m_dt = 1.0f / 60.0f;
                f.m_worldKindId = 1U;

                SPhysicsTraceShapeEntry sh;
                sh.m_shapeId = 42ULL;
                sh.m_shapeType = 3U;
                sh.m_extents[ 0 ] = 1.0f; sh.m_extents[ 1 ] = 2.0f; sh.m_extents[ 2 ] = 3.0f;
                f.m_shapes.push_back( sh );

                SPhysicsTraceBodyEntry b;
                b.m_bodyIndex = 7U;
                b.m_shapeId = 42ULL;
                b.m_pos[ 0 ] = static_cast< Float32 >( s ) * 0.5f;
                b.m_pos[ 1 ] = 2.0f;
                b.m_sleeping = ( s == 2ULL );
                f.m_bodies.push_back( b );

                SPhysicsTraceContactEntry c;
                c.m_bodyA = 1U; c.m_bodyB = 7U; c.m_normalImpulse = 9.81f;
                f.m_contacts.push_back( c );
                f.m_forceReports.push_back( c );

                SPhysicsTraceJointEntry j;
                j.m_jointIndex = 0U; j.m_jointType = 2U; j.m_reactionForce = 5.0f;
                f.m_joints.push_back( j );

                f.m_deformableVertices.push_back( 1.25f );
                f.m_deformableVertices.push_back( 2.5f );

                SPhysicsTraceSplitEntry sp;
                sp.m_sourceClusterId = 1U; sp.m_newClusterId = 2U; sp.m_peakStrain = 12.0f; sp.m_chunkCount = 3U;
                f.m_splits.push_back( sp );

                SPhysicsTraceDebugLine ln;
                ln.m_end[ 1 ] = 1.0f; ln.m_rgba = 0xFF00FF00U;
                f.m_debugLines.push_back( ln );

                GUCEF_TESTFW_ASSERT_TRUE( recorder.WriteFrame( f, streamBuf ) );
            }

            /* Read back and verify shape deduplication (shape written ONLY on frame 0) */
            UInt32 offset = 0U;
            SPhysicsTraceFrame out0, out1, out2;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFrameRecorder::ReadFrame( streamBuf, offset, out0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFrameRecorder::ReadFrame( streamBuf, offset, out1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFrameRecorder::ReadFrame( streamBuf, offset, out2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( offset == streamBuf.GetDataSize() );

            GUCEF_TESTFW_ASSERT_TRUE( out0.m_shapes.size() == 1U && out0.m_shapes[ 0 ].m_shapeId == 42ULL );
            GUCEF_TESTFW_ASSERT_TRUE( out1.m_shapes.empty() );
            GUCEF_TESTFW_ASSERT_TRUE( out2.m_shapes.empty() );
            GUCEF_TESTFW_ASSERT_TRUE( out2.m_bodies.size() == 1U && out2.m_bodies[ 0 ].m_sleeping );
            GUCEF_TESTFW_ASSERT_TRUE( out2.m_contacts.size() == 1U && fabsf( out2.m_contacts[ 0 ].m_normalImpulse - 9.81f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( out2.m_splits.size() == 1U && out2.m_splits[ 0 ].m_newClusterId == 2U );

            /* CIOAccess round trip */
            CORE::CDynamicBuffer ioBuf;
            CORE::CDynamicBufferAccess access( ioBuf );
            recorder.Reset();
            GUCEF_TESTFW_ASSERT_TRUE( recorder.WriteFrameToAccess( out0, access ) );
            GUCEF::vector< SPhysicsTraceFrame > readFrames;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFrameRecorder::ReadAllFramesFromAccess( access, readFrames ) );
            GUCEF_TESTFW_ASSERT_TRUE( readFrames.size() == 1U );

            /* Version mismatch must be cleanly rejected */
            UInt8* bytes = static_cast< UInt8* >( streamBuf.GetBufferPtr() );
            bytes[ 4 ] = 99U;
            offset = 0U;
            SPhysicsTraceFrame bad;
            GUCEF_TESTFW_ASSERT_TRUE( !CPhysicsFrameRecorder::ReadFrame( streamBuf, offset, bad ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PhysicsCacheBakeSeekAndInterpolate" )
        try
        {
            CPhysicsCache cache;
            cache.BeginRecord();
            for ( UInt32 i = 0U; i < 5U; ++i )
            {
                const Float32 t = static_cast< Float32 >( i ) * 0.25f;
                SPhysicsCacheFrame f;
                f.m_timeSeconds = t;
                SPhysicsCacheBodyPose p;
                p.m_bodyIndex = 3U;
                p.m_pos[ 0 ] = t * 4.0f;
                p.m_pos[ 1 ] = 1.0f;
                p.m_pos[ 2 ] = 0.0f;
                const Float32 angle = t * 1.57079632679f;
                p.m_quat[ 0 ] = 0.0f;
                p.m_quat[ 1 ] = sinf( angle * 0.5f );
                p.m_quat[ 2 ] = 0.0f;
                p.m_quat[ 3 ] = cosf( angle * 0.5f );
                f.m_poses.push_back( p );
                cache.CaptureFrame( f );
            }
            SPhysicsCacheSplitEvent sp1, sp2;
            sp1.m_timestamp = 0.30f; sp1.m_sourceClusterId = 1U; sp1.m_newClusterId = 2U; sp1.m_chunkIndices.push_back( 4U );
            sp2.m_timestamp = 0.80f; sp2.m_sourceClusterId = 1U; sp2.m_newClusterId = 3U; sp2.m_chunkIndices.push_back( 5U );
            cache.RecordSplitEvent( sp1 );
            cache.RecordSplitEvent( sp2 );
            cache.EndRecord();

            CORE::CDynamicBuffer buf;
            GUCEF_TESTFW_ASSERT_TRUE( cache.SaveToBuffer( buf ) );

            CPhysicsCache loaded;
            GUCEF_TESTFW_ASSERT_TRUE( loaded.LoadFromBuffer( buf ) );
            GUCEF_TESTFW_ASSERT_TRUE( loaded.GetFrameCount() == 5U );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( loaded.GetDurationSeconds() - 1.0f ) < 1e-5f );

            GUCEF::vector< SPhysicsCacheBodyPose > poses;
            GUCEF::vector< SPhysicsCacheSplitEvent > splits;

            /* Exact keyframe at t = 0.5 */
            GUCEF_TESTFW_ASSERT_TRUE( loaded.EvaluateFrame( 0.5f, poses, splits, true ) );
            GUCEF_TESTFW_ASSERT_TRUE( poses.size() == 1U && fabsf( poses[ 0 ].m_pos[ 0 ] - 2.0f ) < 1e-5f );
            GUCEF_TESTFW_ASSERT_TRUE( splits.size() == 1U && splits[ 0 ].m_newClusterId == 2U );

            /* Interpolated seek at t = 0.375 (halfway between 0.25 and 0.50) */
            GUCEF_TESTFW_ASSERT_TRUE( loaded.EvaluateFrame( 0.375f, poses, splits, true ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( poses[ 0 ].m_pos[ 0 ] - 1.5f ) < 1e-4f );
            const Float32 expectedAngle = 0.375f * 1.57079632679f;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( poses[ 0 ].m_quat[ 1 ] - sinf( expectedAngle * 0.5f ) ) < 1e-3f );
            GUCEF_TESTFW_ASSERT_TRUE( splits.size() == 1U );

            /* Version mismatch cleanly rejected */
            UInt8* raw = static_cast< UInt8* >( buf.GetBufferPtr() );
            raw[ 4 ] = 42U;
            CPhysicsCache rejected;
            GUCEF_TESTFW_ASSERT_TRUE( !rejected.LoadFromBuffer( buf ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
