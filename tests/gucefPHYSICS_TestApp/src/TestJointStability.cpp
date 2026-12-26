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

#include "TestJointStability.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

void
PerformJointStabilityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - JointStability" );

    GUCEF_TESTFW_TESTCASE( "Mass-ratio chain: 10 links of 1 kg holding a 100 kg weight stays below 0.01 m error" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetSubStepCount( 8 );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr linkShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.1f, 0.25f, 0.1f ) ) );
            CPhysicsBody anchor;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC );
            ad.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 10.0f, 0.0f );
            ad.AddCollider( CPhysicsColliderDesc( linkShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );

            CPhysicsBody links[ 11 ];
            for ( UInt32 i = 0U; i < 11U; ++i )
            {
                const bool heavy = ( i == 10U );
                CPhysicsBodyDesc d( PHYSICSBODYTYPE_DYNAMIC );
                d.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 9.5f - static_cast< Float32 >( i ) * 0.5f, 0.0f );
                d.m_overrideMassProperties = true;
                d.m_massProperties.m_mass = heavy ? 100.0f : 1.0f;
                d.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( heavy ? 10.0f : 0.1f, heavy ? 10.0f : 0.1f, heavy ? 10.0f : 0.1f );
                d.m_linearDamping = 0.2f;
                d.AddCollider( CPhysicsColliderDesc( linkShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( links[ i ], d ) );

                CTBallJointDesc< Float32 > bj;
                bj.m_bodyIdA = ( i == 0U ) ? anchor.GetId() : links[ i - 1U ].GetId();
                bj.m_bodyIdB = links[ i ].GetId();
                bj.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.0f, -0.25f, 0.0f );
                bj.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 0.25f, 0.0f );
                GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( bj ).IsValid() );
            }

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 180U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            Float32 maxErr = 0.0f;
            for ( UInt32 i = 0U; i < 11U; ++i )
            {
                const MATH::CTTransform3D< Float32 > xfA = ( i == 0U ) ? anchor.GetTransform() : links[ i - 1U ].GetTransform();
                const MATH::CTTransform3D< Float32 > xfB = links[ i ].GetTransform();
                const MATH::CTVector3D< Float32 > wA = xfA.position + xfA.rotation.Rotate( MATH::CTVector3D< Float32 >( 0.0f, -0.25f, 0.0f ) );
                const MATH::CTVector3D< Float32 > wB = xfB.position + xfB.rotation.Rotate( MATH::CTVector3D< Float32 >( 0.0f, 0.25f, 0.0f ) );
                const Float32 e = ( wB - wA ).GetLength();
                if ( e > maxErr ) maxErr = e;
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxErr < 0.01f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ragdoll pile (5 articulated ragdolls) settles without explosion (< 20 m/s)" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetSubStepCount( 4 );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr torsoShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.25f, 0.35f, 0.15f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr limbShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.12f, 0.25f, 0.12f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );

            const UInt32 ragdollCount = 5U;
            CPhysicsBody bodies[ 20 ]; /* 4 bodies per ragdoll: torso, head, left leg, right leg */
            for ( UInt32 r = 0U; r < ragdollCount; ++r )
            {
                const Float32 x = static_cast< Float32 >( r ) * 0.4f - 0.8f;
                const Float32 y = 1.5f + static_cast< Float32 >( r ) * 1.1f;

                CPhysicsBodyDesc td( PHYSICSBODYTYPE_DYNAMIC ); td.m_initialTransform.position = MATH::CTVector3D< Float32 >( x, y, 0.0f ); td.m_linearDamping = 0.1f; td.m_angularDamping = 0.1f; td.AddCollider( CPhysicsColliderDesc( torsoShape ) );
                CPhysicsBodyDesc hd( PHYSICSBODYTYPE_DYNAMIC ); hd.m_initialTransform.position = MATH::CTVector3D< Float32 >( x, y + 0.6f, 0.0f ); hd.m_linearDamping = 0.1f; hd.m_angularDamping = 0.1f; hd.AddCollider( CPhysicsColliderDesc( limbShape ) );
                CPhysicsBodyDesc lld( PHYSICSBODYTYPE_DYNAMIC ); lld.m_initialTransform.position = MATH::CTVector3D< Float32 >( x - 0.15f, y - 0.6f, 0.0f ); lld.m_linearDamping = 0.1f; lld.m_angularDamping = 0.1f; lld.AddCollider( CPhysicsColliderDesc( limbShape ) );
                CPhysicsBodyDesc rld( PHYSICSBODYTYPE_DYNAMIC ); rld.m_initialTransform.position = MATH::CTVector3D< Float32 >( x + 0.15f, y - 0.6f, 0.0f ); rld.m_linearDamping = 0.1f; rld.m_angularDamping = 0.1f; rld.AddCollider( CPhysicsColliderDesc( limbShape ) );

                const UInt32 base = r * 4U;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ base + 0U ], td ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ base + 1U ], hd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ base + 2U ], lld ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ base + 3U ], rld ) );

                CTConeTwistJointDesc< Float32 > neck;
                neck.m_bodyIdA = bodies[ base + 0U ].GetId();
                neck.m_bodyIdB = bodies[ base + 1U ].GetId();
                neck.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.0f, 0.35f, 0.0f );
                neck.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, -0.25f, 0.0f );
                GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( neck ).IsValid() );

                CTConeTwistJointDesc< Float32 > hipL;
                hipL.m_bodyIdA = bodies[ base + 0U ].GetId();
                hipL.m_bodyIdB = bodies[ base + 2U ].GetId();
                hipL.m_localAnchorA = MATH::CTVector3D< Float32 >( -0.15f, -0.35f, 0.0f );
                hipL.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 0.25f, 0.0f );
                GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( hipL ).IsValid() );

                CTConeTwistJointDesc< Float32 > hipR;
                hipR.m_bodyIdA = bodies[ base + 0U ].GetId();
                hipR.m_bodyIdB = bodies[ base + 3U ].GetId();
                hipR.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.15f, -0.35f, 0.0f );
                hipR.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 0.25f, 0.0f );
                GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( hipR ).IsValid() );
            }

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 240U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            Float32 maxSpeed = 0.0f;
            for ( UInt32 i = 0U; i < 20U; ++i )
            {
                const Float32 sp = bodies[ i ].GetLinearVelocity().GetLength();
                if ( sp > maxSpeed ) maxSpeed = sp;
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxSpeed < 20.0f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Frictionless ball-jointed pendulum preserves energy within 1 percent over 2000 steps" )
        try
        {
            CPhysicsWorldSettings64 settings;
            settings.SetEnableSleep( false );
            settings.SetSubStepCount( 4 );
            settings.SetGravity( MATH::CTVector3D< Float64 >( 0.0, -9.81, 0.0 ) );
            CPhysicsWorld64 world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared sphere shape owned by CTSharedPtr
            TPhysicsShape64Ptr sphere( GUCEF_NEW CPhysicsSphereShape64( 0.1 ) );
            CPhysicsBody64 bob;
            CPhysicsBodyDesc64 bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float64 >( 1.0, 0.0, 0.0 );
            bd.m_linearDamping = 0.0;
            bd.m_angularDamping = 0.0;
            bd.m_overrideMassProperties = true;
            bd.m_massProperties.m_mass = 1.0;
            bd.m_massProperties.m_principalInertia = MATH::CTVector3D< Float64 >( 0.004, 0.004, 0.004 );
            bd.AddCollider( CPhysicsColliderDesc64( sphere ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bob, bd ) );

            CTBallJointDesc< Float64 > jd;
            jd.m_bodyIdA = SPhysicsObjectId::Invalid();
            jd.m_bodyIdB = bob.GetId();
            jd.m_localAnchorA = MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );
            jd.m_localAnchorB = MATH::CTVector3D< Float64 >( -1.0, 0.0, 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( world.CreateJoint( jd ).IsValid() );

            const Float64 E0 = 9.81 * 1.0; /* U = m*g*(y - (-1)) = 9.81 at y=0 */
            const Float64 dt = 1.0 / 120.0;
            Float64 maxRelDrift = 0.0;
            for ( UInt32 s = 0U; s < 2000U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                const Float64 y = bob.GetTransform().position.y;
                const Float64 vSq = bob.GetLinearVelocity().GetSquaredLength();
                const Float64 wSq = bob.GetAngularVelocity().GetSquaredLength();
                const Float64 E = 0.5 * vSq + 0.5 * 0.004 * wSq + 9.81 * ( y + 1.0 );
                const Float64 relDrift = fabs( E - E0 ) / E0;
                if ( relDrift > maxRelDrift )
                    maxRelDrift = relDrift;
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxRelDrift < 0.01 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
