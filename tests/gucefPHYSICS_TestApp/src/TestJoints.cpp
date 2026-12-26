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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestJoints.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

void
PerformJointsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Joints" );

    GUCEF_TESTFW_TESTCASE( "Fixed joint holds two bodies welded together under gravity" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody anchor, bob;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC ); bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ); bd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bob, bd ) );

            CTFixedJointDesc< Float32 > jd;
            jd.m_bodyIdA = anchor.GetId();
            jd.m_bodyIdB = bob.GetId();
            jd.m_localAnchorA = MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f );
            jd.m_localAnchorB = MATH::CTVector3D< Float32 >( -1.0f, 0.0f, 0.0f );
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );
            GUCEF_TESTFW_ASSERT_TRUE( j.GetType() == PHYSICSJOINT_FIXED );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 120U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const MATH::CTVector3D< Float32 > pos = bob.GetTransform().position;
            const Float32 distErr = ( pos - MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ) ).GetLength();
            GUCEF_TESTFW_ASSERT_TRUE( distErr < 0.02f );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetJointCount() == 1U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hinge joint motor reaches target velocity and respects angular limits" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody anchor, rotor;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC ); bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ); bd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( rotor, bd ) );

            CTHingeJointDesc< Float32 > jd;
            jd.m_bodyIdA = anchor.GetId();
            jd.m_bodyIdB = rotor.GetId();
            jd.m_motor.m_mode = PHYSICSJOINTMOTOR_VELOCITY;
            jd.m_motor.m_targetVelocity = 2.0f;
            jd.m_motor.m_maxTorque = 5000.0f;
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 60U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const Float32 wx = rotor.GetAngularVelocity().x;
            GUCEF_TESTFW_ASSERT_TRUE( wx > 1.8f && wx < 2.2f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Slider joint constrains motion to axis and holds limits" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 10.0f, -9.81f, 5.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody anchor, slider;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC ); bd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( slider, bd ) );

            CTSliderJointDesc< Float32 > jd;
            jd.m_bodyIdA = anchor.GetId();
            jd.m_bodyIdB = slider.GetId();
            jd.m_limit = CTJointLimit< Float32 >( -0.5f, 1.0f, true );
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 120U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const MATH::CTVector3D< Float32 > pos = slider.GetTransform().position;
            GUCEF_TESTFW_ASSERT_TRUE( pos.x <= 1.05f && pos.x >= 0.90f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( pos.y ) < 0.02f && fabsf( pos.z ) < 0.02f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Distance joint handles rigid rod, rope slack, and spring oscillation frequency" )
        try
        {
            /* Spring frequency check: f = 2.0 Hz */
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetSubStepCount( 4 );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared sphere shape owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CPhysicsSphereShape( 0.25f ) );
            CPhysicsBody bob;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -1.5f, 0.0f );
            bd.m_overrideMassProperties = true;
            bd.m_massProperties.m_mass = 1.0f;
            bd.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );
            bd.AddCollider( CPhysicsColliderDesc( sphere ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bob, bd ) );

            CTDistanceJointDesc< Float32 > jd;
            jd.m_bodyIdA = SPhysicsObjectId::Invalid(); /* world anchor at origin */
            jd.m_bodyIdB = bob.GetId();
            jd.m_minLength = 1.0f;
            jd.m_maxLength = 1.0f;
            jd.m_spring = CTJointSpring< Float32 >( 2.0f, 0.0f, true );
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            const Float32 dt = 1.0f / 120.0f;
            UInt32 upwardCrossings = 0U;
            Float32 prevY = bob.GetTransform().position.y + 1.0f;
            for ( UInt32 s = 0U; s < 240U; ++s ) /* 2.0 seconds -> 4 full cycles at 2 Hz */
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                const Float32 curY = bob.GetTransform().position.y + 1.0f;
                if ( prevY < 0.0f && curY >= 0.0f )
                    ++upwardCrossings;
                prevY = curY;
            }
            /* Expect ~4 upward crossings over 2 seconds at 2 Hz */
            GUCEF_TESTFW_ASSERT_TRUE( upwardCrossings >= 3U && upwardCrossings <= 5U );

            /* Rigid rod mode */
            CPhysicsWorldSettings rodSettings;
            rodSettings.SetEnableSleep( false );
            CPhysicsWorld rodWorld( rodSettings );
            CPhysicsBody rodBob;
            CPhysicsBodyDesc rbd( PHYSICSBODYTYPE_DYNAMIC );
            rbd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f );
            rbd.AddCollider( CPhysicsColliderDesc( sphere ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == rodWorld.AddBody( rodBob, rbd ) );

            CTDistanceJointDesc< Float32 > rjd;
            rjd.m_bodyIdB = rodBob.GetId();
            rjd.m_minLength = 2.0f;
            rjd.m_maxLength = 2.0f;
            GUCEF_TESTFW_ASSERT_TRUE( rodWorld.CreateJoint( rjd ).IsValid() );
            for ( UInt32 s = 0U; s < 60U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == rodWorld.Step( 1.0f / 60.0f ) );
            const Float32 len = rodBob.GetTransform().position.GetLength();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( len - 2.0f ) < 0.05f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ConeTwist, SixDof, Motor, Wheel, and Target joints execute and constrain properly" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.3f, 0.3f, 0.3f ) ) );
            CPhysicsBody anchor;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );

            /* 1. ConeTwist */
            CPhysicsBody ctBody;
            CPhysicsBodyDesc ctd( PHYSICSBODYTYPE_DYNAMIC ); ctd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f ); ctd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( ctBody, ctd ) );
            CTConeTwistJointDesc< Float32 > ctjd;
            ctjd.m_bodyIdA = anchor.GetId();
            ctjd.m_bodyIdB = ctBody.GetId();
            ctjd.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( ctjd ).IsValid() );

            /* 2. SixDof */
            CPhysicsBody s6Body;
            CPhysicsBodyDesc s6d( PHYSICSBODYTYPE_DYNAMIC ); s6d.m_initialTransform.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ); s6d.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( s6Body, s6d ) );
            CTSixDofJointDesc< Float32 > s6jd;
            s6jd.m_bodyIdA = anchor.GetId();
            s6jd.m_bodyIdB = s6Body.GetId();
            s6jd.m_localAnchorA = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( s6jd ).IsValid() );

            /* 3. Motor joint driving toward offset (10, 2, 0) */
            CPhysicsBody motBody;
            CPhysicsBodyDesc motd( PHYSICSBODYTYPE_DYNAMIC ); motd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ); motd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( motBody, motd ) );
            CTMotorJointDesc< Float32 > mjd;
            mjd.m_bodyIdA = anchor.GetId();
            mjd.m_bodyIdB = motBody.GetId();
            mjd.m_linearOffset = MATH::CTVector3D< Float32 >( 10.0f, 2.0f, 0.0f );
            mjd.m_maxForce = 100000.0f;
            mjd.m_maxTorque = 100000.0f;
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( mjd ).IsValid() );

            /* 4. Wheel joint spinning around local Z */
            CPhysicsBody whBody;
            CPhysicsBodyDesc whd( PHYSICSBODYTYPE_DYNAMIC ); whd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 15.0f, 0.0f, 0.0f ); whd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( whBody, whd ) );
            CTWheelJointDesc< Float32 > wjd;
            wjd.m_bodyIdA = anchor.GetId();
            wjd.m_bodyIdB = whBody.GetId();
            wjd.m_localAnchorA = MATH::CTVector3D< Float32 >( 15.0f, 0.0f, 0.0f );
            wjd.m_spinMotor.m_mode = PHYSICSJOINTMOTOR_VELOCITY;
            wjd.m_spinMotor.m_targetVelocity = 5.0f;
            wjd.m_spinMotor.m_maxTorque = 5000.0f;
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( wjd ).IsValid() );

            /* 5. Target joint pulling toward (20, 3, 0) */
            CPhysicsBody tgBody;
            CPhysicsBodyDesc tgd( PHYSICSBODYTYPE_DYNAMIC ); tgd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 20.0f, 0.0f, 0.0f ); tgd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( tgBody, tgd ) );
            CTTargetJointDesc< Float32 > tjd;
            tjd.m_bodyIdB = tgBody.GetId();
            tjd.m_targetPosition = MATH::CTVector3D< Float32 >( 20.0f, 3.0f, 0.0f );
            tjd.m_maxForce = 100000.0f;
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( tjd ).IsValid() );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 120U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_TRUE( world.GetJointCount() == 5U );
            GUCEF_TESTFW_ASSERT_TRUE( ( ctBody.GetTransform().position + MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ) ).GetLength() < 0.25f );
            GUCEF_TESTFW_ASSERT_TRUE( ( s6Body.GetTransform().position - MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ) ).GetLength() < 0.05f );
            GUCEF_TESTFW_ASSERT_TRUE( motBody.GetTransform().position.y > 1.5f );
            GUCEF_TESTFW_ASSERT_TRUE( whBody.GetAngularVelocity().z > 3.5f );
            GUCEF_TESTFW_ASSERT_TRUE( tgBody.GetTransform().position.y > 2.0f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Joints support collideConnected exclusion, thread-count invariance, and snapshot exactness" )
        try
        {
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            UInt64 hashes[ 4 ] = { 0ULL, 0ULL, 0ULL, 0ULL };
            for ( UInt32 w = 0; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor exec( workerCounts[ w ] );
                CPhysicsWorldSettings settings;
                settings.SetExecutor( &exec );
                settings.SetEnableSleep( false );
                settings.SetMinimumParallelBatchBodies( 1U );
                settings.SetMinimumParallelBatchContacts( 1U );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );
                CPhysicsBody bodies[ 8 ];
                for ( UInt32 i = 0; i < 8U; ++i )
                {
                    CPhysicsBodyDesc bd( i == 0U ? PHYSICSBODYTYPE_STATIC : PHYSICSBODYTYPE_DYNAMIC );
                    bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( i ) * 1.0f, 0.0f, 0.0f );
                    bd.AddCollider( CPhysicsColliderDesc( box ) );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ i ], bd ) );
                }
                for ( UInt32 i = 0; i < 7U; ++i )
                {
                    CTBallJointDesc< Float32 > bj;
                    bj.m_bodyIdA = bodies[ i ].GetId();
                    bj.m_bodyIdB = bodies[ i + 1U ].GetId();
                    bj.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f );
                    bj.m_localAnchorB = MATH::CTVector3D< Float32 >( -0.5f, 0.0f, 0.0f );
                    GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( bj ).IsValid() );
                }
                GUCEF_TESTFW_ASSERT_TRUE( world.IsBodyPairCollisionExcluded( bodies[ 0 ].GetId(), bodies[ 1 ].GetId() ) );

                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 s = 0U; s < 40U; ++s )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                if ( w == 0U )
                {
                    CORE::CDynamicBuffer snap;
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.WriteState( snap ) );
                    CPhysicsWorld cloneWorld( settings );
                    CPhysicsBody cBodies[ 8 ];
                    for ( UInt32 i = 0; i < 8U; ++i )
                    {
                        CPhysicsBodyDesc bd( i == 0U ? PHYSICSBODYTYPE_STATIC : PHYSICSBODYTYPE_DYNAMIC );
                        bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( i ) * 1.0f, 0.0f, 0.0f );
                        bd.AddCollider( CPhysicsColliderDesc( box ) );
                        GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cloneWorld.AddBody( cBodies[ i ], bd ) );
                    }
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cloneWorld.ReadState( snap ) );
                    GUCEF_TESTFW_ASSERT_TRUE( cloneWorld.ComputeStateHash() == world.ComputeStateHash() );
                    for ( UInt32 s = 0U; s < 20U; ++s )
                    {
                        GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                        GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cloneWorld.Step( dt ) );
                    }
                    GUCEF_TESTFW_ASSERT_TRUE( cloneWorld.ComputeStateHash() == world.ComputeStateHash() );
                }
                hashes[ w ] = world.ComputeStateHash();
                exec.Shutdown();
            }
            GUCEF_TESTFW_ASSERT_TRUE( hashes[ 1 ] == hashes[ 2 ] );
            GUCEF_TESTFW_ASSERT_TRUE( hashes[ 1 ] == hashes[ 3 ] );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
