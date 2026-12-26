/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the gucefPHYSICS library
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestPresentationAndSerialization.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

template < typename TBody, typename TBodyDesc >
class CTestBodyPoolBinder : public CTPhysicsBodyBinder< typename TBody::TValue, typename TBody::TPositionValue >
{
    public:

    explicit CTestBodyPoolBinder( UInt32 capacity )
        : m_bodies( capacity )
        , m_next( 0U )
    {
    }

    virtual ~CTestBodyPoolBinder() GUCEF_VIRTUAL_OVERRIDE
    {
    }

    virtual TBody* BindBody( UInt64 userId, const TBodyDesc& desc ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) userId;
        (void) desc;
        if ( m_next >= static_cast< UInt32 >( m_bodies.size() ) )
            return GUCEF_NULL;
        return &m_bodies[ m_next++ ];
    }

    GUCEF::vector< TBody > m_bodies;
    UInt32 m_next;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEST SUITE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPresentationAndSerializationTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Presentation & Serialization" );

    GUCEF_TESTFW_TESTCASE( "CTPhysicsRenderInterpolator exact endpoints and midpoint (F32 and Fixed)" )
        try
        {
            /* Float32 */
            {
                CPhysicsWorld world;
                CPhysicsBody body;
                CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
                bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.0f, 2.0f, 3.0f );
                bd.m_initialTransform.rotation = MATH::CTQuaternion< Float32 >::Identity();
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( body, bd ) );

                CPhysicsRenderInterpolator interp;
                GUCEF_TESTFW_ASSERT_TRUE( interp.TrackBody( body.GetId() ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetTrackedCount() == 1U );
                interp.CaptureFromWorld( world );

                const MATH::CTQuaternion< Float32 > qEnd = MATH::CTQuaternion< Float32 >::FromAxisAngle(
                    MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ) ),
                    MATH::CTRadian< Float32 >( 1.5707963f ) );
                body.SetTransform( MATH::CTTransform3D< Float32 >( MATH::CTVector3D< Float32 >( 5.0f, 6.0f, 7.0f ), qEnd, MATH::CTVector3D< Float32 >::One() ) );
                interp.CaptureFromWorld( world );

                MATH::CTTransform3D< Float32 > out0, outMid, out1;
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), 0.0f, out0 ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), 0.5f, outMid ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), 1.0f, out1 ) );

                GUCEF_TESTFW_ASSERT_TRUE( out0.position.x == 1.0f && out0.position.y == 2.0f && out0.position.z == 3.0f );
                GUCEF_TESTFW_ASSERT_TRUE( out0.rotation.w == 1.0f );
                GUCEF_TESTFW_ASSERT_TRUE( out1.position.x == 5.0f && out1.position.y == 6.0f && out1.position.z == 7.0f );
                GUCEF_TESTFW_ASSERT_TRUE( out1.rotation.w == qEnd.w && out1.rotation.y == qEnd.y );
                GUCEF_TESTFW_ASSERT_TRUE( fabsf( outMid.position.x - 3.0f ) < 1e-4f );
                GUCEF_TESTFW_ASSERT_TRUE( fabsf( outMid.position.y - 4.0f ) < 1e-4f );
                GUCEF_TESTFW_ASSERT_TRUE( fabsf( outMid.position.z - 5.0f ) < 1e-4f );

                GUCEF_TESTFW_ASSERT_TRUE( interp.UntrackBody( body.GetId() ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetTrackedCount() == 0U );
            }

            /* Q32.32 Fixed */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef CTPhysicsKindTraits< TFix > TK;
                CPhysicsWorldFixed world;
                CPhysicsBodyFixed body;
                CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
                bd.m_initialTransform.position = MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( body, bd ) );

                CPhysicsRenderInterpolatorFixed interp;
                interp.TrackBody( body.GetId() );
                interp.CaptureFromWorld( world );
                body.SetTransform( MATH::CTTransform3D< TFix >(
                    MATH::CTVector3D< TFix >( TK::FromFloat64( 10.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) ),
                    MATH::CTQuaternion< TFix >::Identity(),
                    MATH::CTVector3D< TFix >( TK::FromFloat64( 1.0 ), TK::FromFloat64( 1.0 ), TK::FromFloat64( 1.0 ) ) ) );
                interp.CaptureFromWorld( world );

                MATH::CTTransform3D< TFix > out0, outMid, out1;
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), TK::FromFloat64( 0.0 ), out0 ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), TK::FromFloat64( 0.5 ), outMid ) );
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetInterpolatedTransform( body.GetId(), TK::FromFloat64( 1.0 ), out1 ) );
                GUCEF_TESTFW_ASSERT_TRUE( out0.position.x == TK::FromFloat64( 0.0 ) );
                GUCEF_TESTFW_ASSERT_TRUE( outMid.position.x == TK::FromFloat64( 5.0 ) );
                GUCEF_TESTFW_ASSERT_TRUE( out1.position.x == TK::FromFloat64( 10.0 ) );
                interp.Clear();
                GUCEF_TESTFW_ASSERT_TRUE( interp.GetTrackedCount() == 0U );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CTPhysicsDebugDraw emits lines/points for all flags including CONTACT_FORCES" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr floorShape( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody, boxA, boxB;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC );
            fd.AddCollider( CPhysicsColliderDesc( floorShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );

            CPhysicsBodyDesc bdA( PHYSICSBODYTYPE_DYNAMIC );
            bdA.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.52f, 0.0f );
            CPhysicsColliderDesc cdA( boxShape );
            cdA.m_flags |= PHYSICSCOLLIDER_FORCE_REPORTS;
            bdA.AddCollider( cdA );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxA, bdA ) );

            CPhysicsBodyDesc bdB( PHYSICSBODYTYPE_DYNAMIC );
            bdB.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 1.0f, 0.0f );
            bdB.m_linearVelocity = MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f );
            bdB.AddCollider( CPhysicsColliderDesc( boxShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxB, bdB ) );

            CTBallJointDesc< Float32 > jd;
            jd.m_bodyIdA = floorBody.GetId();
            jd.m_bodyIdB = boxB.GetId();
            jd.m_localAnchorA = MATH::CTVector3D< Float32 >( 2.0f, 2.0f, 0.0f );
            jd.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddJoint( jd ) );

            for ( UInt32 s = 0U; s < 20U; ++s )
                world.Step( 1.0f / 60.0f );

            CPhysicsDebugDraw dd;
            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_NONE );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() == 0U && dd.GetPointCount() == 0U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_SHAPES );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() > 24U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_BOUNDS );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() == 36U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_CONTACTS );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetPointCount() > 0U && dd.GetLineCount() > 0U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_CONTACT_FORCES );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetPointCount() > 0U && dd.GetLineCount() > 0U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_JOINTS );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetPointCount() == 2U && dd.GetLineCount() == 1U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_VELOCITIES );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() == 2U );

            world.GetDebugDraw( dd, PHYSICSDEBUGDRAW_ALL );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() > 60U && dd.GetPointCount() > 2U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CTPhysicsBodyReplicationState SNAP, CORRECT, FOLLOW and authority modes" )
        try
        {
            CPhysicsWorld world;
            CPhysicsBody body;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( body, bd ) );
            GUCEF_TESTFW_ASSERT_TRUE( body.GetAuthority() == PHYSICSAUTHORITY_LOCAL_SIMULATED );

            CPhysicsBodyReplicationState target;
            target.m_position = MATH::CTVector3D< Float32 >( 10.0f, 4.0f, -2.0f );
            target.m_rotation = MATH::CTQuaternion< Float32 >::Identity();
            target.m_linearVelocity = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f );
            target.m_angularVelocity = MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f );
            target.m_sleeping = false;

            /* CORRECT blends partially */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.ApplyReplicationState( target, PHYSICSREPLICATIONAPPLY_CORRECT, 0.5f ) );
            CPhysicsBodyReplicationState readBack;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.GetReplicationState( readBack ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( readBack.m_position.x - 5.0f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( readBack.m_linearVelocity.x - 1.0f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( body.GetAuthority() == PHYSICSAUTHORITY_LOCAL_SIMULATED );

            /* SNAP teleports exact state */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.ApplyReplicationState( target, PHYSICSREPLICATIONAPPLY_SNAP ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.GetReplicationState( readBack ) );
            GUCEF_TESTFW_ASSERT_TRUE( readBack.m_position.x == 10.0f && readBack.m_position.y == 4.0f && readBack.m_position.z == -2.0f );
            GUCEF_TESTFW_ASSERT_TRUE( readBack.m_linearVelocity.x == 2.0f );

            /* FOLLOW switches authority to REMOTE_PROXY and applies sample */
            target.m_position = MATH::CTVector3D< Float32 >( 12.0f, 5.0f, 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.ApplyReplicationState( target, PHYSICSREPLICATIONAPPLY_FOLLOW ) );
            GUCEF_TESTFW_ASSERT_TRUE( body.GetAuthority() == PHYSICSAUTHORITY_REMOTE_PROXY );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.GetReplicationState( readBack ) );
            GUCEF_TESTFW_ASSERT_TRUE( readBack.m_position.x == 12.0f && readBack.m_position.y == 5.0f );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == body.SetAuthority( PHYSICSAUTHORITY_LOCAL_SIMULATED ) );
            GUCEF_TESTFW_ASSERT_TRUE( body.GetAuthority() == PHYSICSAUTHORITY_LOCAL_SIMULATED );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CTPhysicsWorldDescription Capture -> DataNode round-trip -> Instantiate reproduces exact hash (F32 and Fixed)" )
        try
        {
            /* Float32 */
            {
                CPhysicsWorldSettings s1;
                s1.SetEnableSleep( false );
                CPhysicsWorld w1( s1 );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr floorShape( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );

                CPhysicsBody floorBody, bodyA, bodyB;
                CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC );
                fd.m_userId = 1ULL;
                fd.AddCollider( CPhysicsColliderDesc( floorShape ) );
                CPhysicsBodyDesc da( PHYSICSBODYTYPE_DYNAMIC );
                da.m_userId = 2ULL;
                da.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
                da.AddCollider( CPhysicsColliderDesc( boxShape ) );
                CPhysicsBodyDesc db( PHYSICSBODYTYPE_DYNAMIC );
                db.m_userId = 3ULL;
                db.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.0f, 1.5f, 0.0f );
                db.AddCollider( CPhysicsColliderDesc( boxShape ) );

                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddBody( floorBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddBody( bodyA, da ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddBody( bodyB, db ) );

                CTHingeJointDesc< Float32 > hj;
                hj.m_bodyIdA = bodyA.GetId();
                hj.m_bodyIdB = bodyB.GetId();
                hj.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f );
                hj.m_localAnchorB = MATH::CTVector3D< Float32 >( -0.5f, 0.0f, 0.0f );
                hj.m_limit.m_enabled = true;
                hj.m_limit.m_lower = -0.5f;
                hj.m_limit.m_upper = 0.5f;
                hj.m_userId = 100ULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddJoint( hj ) );

                CPhysicsWorldDescription descOut;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == descOut.Capture( w1 ) );
                GUCEF_TESTFW_ASSERT_TRUE( descOut.GetBodyCount() == 3U );
                GUCEF_TESTFW_ASSERT_TRUE( descOut.GetJointCount() == 1U );

                CORE::CDataNode node;
                GUCEF_TESTFW_ASSERT_TRUE( descOut.Serialize( node ) );

                CPhysicsWorldDescription descIn;
                GUCEF_TESTFW_ASSERT_TRUE( descIn.Deserialize( node ) );
                GUCEF_TESTFW_ASSERT_TRUE( descIn.GetBodyCount() == 3U );
                GUCEF_TESTFW_ASSERT_TRUE( descIn.GetJointCount() == 1U );

                CPhysicsWorld w2;
                CTestBodyPoolBinder< CPhysicsBody, CPhysicsBodyDesc > binder( 8U );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == descIn.Instantiate( w2, binder ) );
                GUCEF_TESTFW_ASSERT_TRUE( w1.ComputeStateHash() == w2.ComputeStateHash() );

                for ( UInt32 s = 0U; s < 30U; ++s )
                {
                    w1.Step( 1.0f / 60.0f );
                    w2.Step( 1.0f / 60.0f );
                }
                GUCEF_TESTFW_ASSERT_TRUE( w1.ComputeStateHash() == w2.ComputeStateHash() );
            }

            /* Q32.32 Fixed */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef CTPhysicsKindTraits< TFix > TK;
                CPhysicsWorldSettingsFixed s1;
                s1.SetEnableSleep( false );
                CPhysicsWorldFixed w1( s1 );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsPlaneShapeFixed( MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 0.0 ) ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr sphereShape( GUCEF_NEW CPhysicsSphereShapeFixed( TK::FromFloat64( 0.4 ) ) );

                CPhysicsBodyFixed floorBody, ball;
                CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC );
                fd.m_userId = 10ULL;
                fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
                CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
                bd.m_userId = 11ULL;
                bd.m_initialTransform.position = MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 2.0 ), TK::FromFloat64( 0.0 ) );
                bd.m_linearVelocity = MATH::CTVector3D< TFix >( TK::FromFloat64( 0.25 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) );
                bd.AddCollider( CPhysicsColliderDescFixed( sphereShape ) );

                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddBody( floorBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddBody( ball, bd ) );

                CTDistanceJointDesc< TFix > dj;
                dj.m_bodyIdA = floorBody.GetId();
                dj.m_bodyIdB = ball.GetId();
                dj.m_localAnchorA = MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 3.0 ), TK::FromFloat64( 0.0 ) );
                dj.m_minLength = TK::FromFloat64( 1.0 );
                dj.m_maxLength = TK::FromFloat64( 1.0 );
                dj.m_userId = 200ULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.AddJoint( dj ) );

                CPhysicsWorldDescriptionFixed descOut;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == descOut.Capture( w1 ) );

                CORE::CDataNode node;
                GUCEF_TESTFW_ASSERT_TRUE( descOut.Serialize( node ) );

                CPhysicsWorldDescriptionFixed descIn;
                GUCEF_TESTFW_ASSERT_TRUE( descIn.Deserialize( node ) );

                CPhysicsWorldFixed w2;
                CTestBodyPoolBinder< CPhysicsBodyFixed, CPhysicsBodyDescFixed > binder( 8U );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == descIn.Instantiate( w2, binder ) );
                GUCEF_TESTFW_ASSERT_TRUE( w1.ComputeStateHash() == w2.ComputeStateHash() );

                for ( UInt32 s = 0U; s < 30U; ++s )
                {
                    w1.Step( TK::FromFloat64( 1.0 / 60.0 ) );
                    w2.Step( TK::FromFloat64( 1.0 / 60.0 ) );
                }
                GUCEF_TESTFW_ASSERT_TRUE( w1.ComputeStateHash() == w2.ComputeStateHash() );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
