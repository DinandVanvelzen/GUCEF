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

#include "TestCharacterController.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

void
PerformCharacterControllerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - CharacterController" );

    GUCEF_TESTFW_TESTCASE( "Walks up 45 degree slope and stops at 55 degree slope (default 50 deg limit)" )
        try
        {
            const Float32 degToRad = 3.14159265358979f / 180.0f;
            const Float32 dt = 1.0f / 60.0f;

            /* 45 deg walkable ramp */
            {
                CPhysicsWorldSettings settings;
                CPhysicsWorld world( settings );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr floorPlane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr rampBox( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 4.0f, 0.1f, 2.0f ) ) );
                CPhysicsBody floorBody, rampBody;
                CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( floorPlane ) );
                CPhysicsBodyDesc rd( PHYSICSBODYTYPE_STATIC );
                rd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 3.0f, 1.5f, 0.0f );
                rd.m_initialTransform.rotation = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f ) ), MATH::CTRadian< Float32 >( 45.0f * degToRad ) );
                rd.AddCollider( CPhysicsColliderDesc( rampBox ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( rampBody, rd ) );

                CCharacterController cc;
                CCharacterControllerSettings cs;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Init( world, cs, MATH::CTVector3D< Float32 >( 0.0f, 0.92f, 0.0f ) ) );

                SCharacterMoveResult< Float32, Float32 > res;
                for ( UInt32 s = 0U; s < 120U; ++s )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 2.0f, -2.0f, 0.0f ), dt, res ) );

                GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().x > 2.5f );
                GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().y > 1.5f );
                GUCEF_TESTFW_ASSERT_TRUE( cc.GetGroundState() == CHARACTERGROUND_GROUNDED );
            }

            /* 55 deg steep ramp */
            {
                CPhysicsWorldSettings settings;
                CPhysicsWorld world( settings );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr floorPlane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr rampBox( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 4.0f, 0.1f, 2.0f ) ) );
                CPhysicsBody floorBody, rampBody;
                CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( floorPlane ) );
                CPhysicsBodyDesc rd( PHYSICSBODYTYPE_STATIC );
                rd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.5f, 2.5f, 0.0f );
                rd.m_initialTransform.rotation = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f ) ), MATH::CTRadian< Float32 >( 55.0f * degToRad ) );
                rd.AddCollider( CPhysicsColliderDesc( rampBox ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( rampBody, rd ) );

                CCharacterController cc;
                CCharacterControllerSettings cs;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Init( world, cs, MATH::CTVector3D< Float32 >( -0.5f, 0.92f, 0.0f ) ) );

                SCharacterMoveResult< Float32, Float32 > res;
                for ( UInt32 s = 0U; s < 120U; ++s )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 2.0f, -2.0f, 0.0f ), dt, res ) );

                /* Blocked from climbing up steep 55 deg face */
                GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().y < 1.3f );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Climbs 0.30 m step, blocked by 0.40 m step, and snaps down 0.40 m ledge" )
        try
        {
            const Float32 dt = 1.0f / 60.0f;
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr floorPlane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr step30( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 1.0f, 0.15f, 2.0f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr step40( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 1.0f, 0.20f, 2.0f ) ) );

            CPhysicsBody floorBody, s30, s40;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( floorPlane ) );
            CPhysicsBodyDesc d30( PHYSICSBODYTYPE_STATIC ); d30.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.15f, 0.0f ); d30.AddCollider( CPhysicsColliderDesc( step30 ) );
            CPhysicsBodyDesc d40( PHYSICSBODYTYPE_STATIC ); d40.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.20f, 6.0f ); d40.AddCollider( CPhysicsColliderDesc( step40 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( s30, d30 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( s40, d40 ) );

            CCharacterController cc;
            CCharacterControllerSettings cs;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Init( world, cs, MATH::CTVector3D< Float32 >( 0.0f, 0.92f, 0.0f ) ) );

            SCharacterMoveResult< Float32, Float32 > res;
            /* Walk up onto 0.30 m step and off the other side (snap down 0.30 m) */
            bool climbed = false;
            for ( UInt32 s = 0U; s < 120U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 2.5f, -1.0f, 0.0f ), dt, res ) );
                if ( cc.GetPosition().y > 1.15f && cc.GetPosition().x > 1.0f && cc.GetPosition().x < 3.0f )
                    climbed = true;
            }
            GUCEF_TESTFW_ASSERT_TRUE( climbed );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().x > 3.5f );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetGroundState() == CHARACTERGROUND_GROUNDED );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().y < 1.0f );

            /* Move to z=6.0 lane and verify 0.40 m step blocks climb (> 0.35 m stepHeight) */
            cc.SetPosition( MATH::CTVector3D< Float32 >( 0.0f, 0.92f, 6.0f ) );
            for ( UInt32 s = 0U; s < 90U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 2.5f, -1.0f, 0.0f ), dt, res ) );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().x < 1.0f );

            /* Ledge snap down 0.40 m: place character on top of 0.40 m block and walk off edge */
            cc.SetPosition( MATH::CTVector3D< Float32 >( 2.5f, 1.32f, 6.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 0.0f, -0.1f, 0.0f ), dt, res ) );
            for ( UInt32 s = 0U; s < 40U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 2.5f, -0.1f, 0.0f ), dt, res ) );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetGroundState() == CHARACTERGROUND_GROUNDED );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( cc.GetPosition().y - 0.92f ) < 0.05f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rides moving platform and pushes a 10 kg dynamic box" )
        try
        {
            const Float32 dt = 1.0f / 60.0f;
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr floorPlane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr platShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 2.0f, 0.25f, 2.0f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr crateShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );

            CPhysicsBody floorBody, platform, crate;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( floorPlane ) );
            CPhysicsBodyDesc pd( PHYSICSBODYTYPE_KINEMATIC ); pd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ); pd.AddCollider( CPhysicsColliderDesc( platShape ) );
            CPhysicsBodyDesc cd( PHYSICSBODYTYPE_DYNAMIC );
            cd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.5f, 0.4f, 6.0f );
            cd.m_overrideMassProperties = true;
            cd.m_massProperties.m_mass = 10.0f;
            cd.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );
            cd.AddCollider( CPhysicsColliderDesc( crateShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( platform, pd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( crate, cd ) );

            /* 1. Ride moving kinematic platform */
            CCharacterController cc;
            CCharacterControllerSettings cs;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Init( world, cs, MATH::CTVector3D< Float32 >( 0.0f, 2.17f, 0.0f ) ) );
            SCharacterMoveResult< Float32, Float32 > res;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f ), dt, res ) );
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetGroundState() == CHARACTERGROUND_GROUNDED );

            for ( UInt32 s = 0U; s < 30U; ++s )
            {
                const Float32 targetX = static_cast< Float32 >( s + 1U ) * 0.05f;
                platform.SetKinematicTarget( MATH::CTTransform3D< Float32 >(
                    MATH::CTVector3D< Float32 >( targetX, 1.0f, 0.0f ),
                    MATH::CTQuaternion< Float32 >::Identity(),
                    MATH::CTVector3D< Float32 >::One() ), dt );
                world.Step( dt );
                cc.Update( MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f ), dt, res );
            }
            GUCEF_TESTFW_ASSERT_TRUE( cc.GetPosition().x > 1.0f );

            /* 2. Push 10 kg dynamic crate */
            cc.SetPosition( MATH::CTVector3D< Float32 >( 0.0f, 0.92f, 6.0f ) );
            for ( UInt32 s = 0U; s < 60U; ++s )
            {
                cc.Update( MATH::CTVector3D< Float32 >( 3.0f, -0.5f, 0.0f ), dt, res );
                world.Step( dt );
            }
            GUCEF_TESTFW_ASSERT_TRUE( crate.GetTransform().position.x > 1.8f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Seeded random walk never penetrates static obstacles beyond skinWidth" )
        try
        {
            const Float32 dt = 1.0f / 60.0f;
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr floorPlane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr pillarShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 2.0f, 0.5f ) ) );
            CPhysicsBody floorBody, p0, p1;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( floorPlane ) );
            CPhysicsBodyDesc pd0( PHYSICSBODYTYPE_STATIC ); pd0.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 2.0f, 0.0f ); pd0.AddCollider( CPhysicsColliderDesc( pillarShape ) );
            CPhysicsBodyDesc pd1( PHYSICSBODYTYPE_STATIC ); pd1.m_initialTransform.position = MATH::CTVector3D< Float32 >( -2.0f, 2.0f, 1.5f ); pd1.AddCollider( CPhysicsColliderDesc( pillarShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( p0, pd0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( p1, pd1 ) );

            CCharacterController cc;
            CCharacterControllerSettings cs;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Init( world, cs, MATH::CTVector3D< Float32 >( 0.0f, 0.92f, 0.0f ) ) );

            UInt32 seed = 123456789U;
            SCharacterMoveResult< Float32, Float32 > res;
            SPhysicsQueryFilter checkFilter = SPhysicsQueryFilter::Default();
            checkFilter.excludeBody = cc.GetBody().GetId();
            // GUCEF_ALLOC_JUSTIFIED: shared capsule shape owned by CTSharedPtr
            TPhysicsShapePtr cap( GUCEF_NEW CPhysicsCapsuleShape( 0.3f, 0.6f ) );
            GUCEF::vector< SPhysicsCollideShapeHit< Float32, Float32 > > hits;

            for ( UInt32 s = 0U; s < 120U; ++s )
            {
                seed = seed * 1664525U + 1013904223U;
                const Float32 vx = ( static_cast< Float32 >( seed & 0xFFFFU ) / 32767.5f - 1.0f ) * 4.0f;
                seed = seed * 1664525U + 1013904223U;
                const Float32 vz = ( static_cast< Float32 >( seed & 0xFFFFU ) / 32767.5f - 1.0f ) * 4.0f;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == cc.Update( MATH::CTVector3D< Float32 >( vx, -1.0f, vz ), dt, res ) );

                const MATH::CTTransform3D< Float32 > pose( cc.GetPosition(), MATH::CTQuaternion< Float32 >::Identity(), MATH::CTVector3D< Float32 >::One() );
                if ( world.GetQueries().CollideShape( *cap, pose, 0.0f, checkFilter, hits ) > 0U )
                {
                    for ( size_t h = 0; h < hits.size(); ++h )
                        GUCEF_TESTFW_ASSERT_TRUE( hits[ h ].penetrationDepth <= cs.m_skinWidth + 0.01f );
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
