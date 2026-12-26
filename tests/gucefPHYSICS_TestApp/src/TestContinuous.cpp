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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestContinuous.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

class CTestContinuousHelper
{
    public:

    static UInt64 RunCcdDeterminismScene( CIPhysicsParallelExecutor* executor )
    {
        CPhysicsWorldSettings settings;
        settings.SetEnableSleep( false );
        settings.SetEnableContinuous( true );
        settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
        settings.SetMaxLinearSpeed( 1000.0f );
        settings.SetMinimumParallelBatchBodies( 1U );
        settings.SetExecutor( executor );
        CPhysicsWorld world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapePtr wallShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.025f, 2.0f, 2.0f ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapePtr sphereShape( GUCEF_NEW CPhysicsSphereShape( 0.1f ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapePtr targetShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.25f, 0.25f, 0.25f ) ) );

        const UInt32 laneCount = 8U;
        CPhysicsBody walls[ laneCount ];
        CPhysicsBody bullets[ laneCount ];
        CPhysicsBody targets[ laneCount ];

        for ( UInt32 i = 0U; i < laneCount; ++i )
        {
            const Float32 z = static_cast< Float32 >( i ) * 5.0f;

            CPhysicsBodyDesc wd( PHYSICSBODYTYPE_STATIC );
            wd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 6.0f, 0.0f, z );
            wd.AddCollider( CPhysicsColliderDesc( wallShape ) );
            world.AddBody( walls[ i ], wd );

            CPhysicsBodyDesc td( PHYSICSBODYTYPE_DYNAMIC );
            td.m_initialTransform.position = MATH::CTVector3D< Float32 >( 3.5f, 0.0f, z );
            td.m_overrideMassProperties = true;
            td.m_massProperties.m_mass = 2.0f;
            td.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 0.2f, 0.2f, 0.2f );
            td.AddCollider( CPhysicsColliderDesc( targetShape ) );
            world.AddBody( targets[ i ], td );

            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, z );
            bd.m_linearVelocity = MATH::CTVector3D< Float32 >( 350.0f + static_cast< Float32 >( i ) * 20.0f, 0.0f, 0.0f );
            bd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
            bd.m_flags |= PHYSICSBODY_BULLET;
            bd.AddCollider( CPhysicsColliderDesc( sphereShape ) );
            world.AddBody( bullets[ i ], bd );
        }

        const Float32 dt = 1.0f / 60.0f;
        for ( UInt32 s = 0U; s < 15U; ++s )
            world.Step( dt );

        return world.ComputeStateHash();
    }
};

void
PerformContinuousTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Continuous" );

    GUCEF_TESTFW_TESTCASE( "Linear-cast 0.1 m sphere at 500 m/s does not pass 0.05 m thick wall (F32, F64, Q32.32)" )
        try
        {
            /* Float32 */
            {
                CPhysicsWorldSettings settings;
                settings.SetEnableSleep( false );
                settings.SetEnableContinuous( true );
                settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
                settings.SetMaxLinearSpeed( 1000.0f );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr wallShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.025f, 10.0f, 10.0f ) ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr sphereShape( GUCEF_NEW CPhysicsSphereShape( 0.1f ) );

                CPhysicsBody wall, sphere;
                CPhysicsBodyDesc wd( PHYSICSBODYTYPE_STATIC );
                wd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
                wd.AddCollider( CPhysicsColliderDesc( wallShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( wall, wd ) );

                CPhysicsBodyDesc sd( PHYSICSBODYTYPE_DYNAMIC );
                sd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
                sd.m_linearVelocity = MATH::CTVector3D< Float32 >( 500.0f, 0.0f, 0.0f );
                sd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
                sd.AddCollider( CPhysicsColliderDesc( sphereShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( sphere, sd ) );
                GUCEF_TESTFW_ASSERT_TRUE( sphere.GetMotionQuality() == PHYSICSMOTION_LINEAR_CAST );

                UInt32 totalImpacts = 0U;
                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 s = 0U; s < 10U; ++s )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                    totalImpacts += world.GetStepStatistics().m_continuousImpactCount;
                    GUCEF_TESTFW_ASSERT_TRUE( sphere.GetTransform().position.x < 4.975f );
                }
                GUCEF_TESTFW_ASSERT_TRUE( totalImpacts > 0U );
            }

            /* Float64 */
            {
                CPhysicsWorldSettings64 settings;
                settings.SetEnableSleep( false );
                settings.SetEnableContinuous( true );
                settings.SetGravity( MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 ) );
                settings.SetMaxLinearSpeed( 1000.0 );
                CPhysicsWorld64 world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShape64Ptr wallShape( GUCEF_NEW CPhysicsBoxShape64( MATH::CTVector3D< Float64 >( 0.025, 10.0, 10.0 ) ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShape64Ptr sphereShape( GUCEF_NEW CPhysicsSphereShape64( 0.1 ) );

                CPhysicsBody64 wall, sphere;
                CPhysicsBodyDesc64 wd( PHYSICSBODYTYPE_STATIC );
                wd.m_initialTransform.position = MATH::CTVector3D< Float64 >( 5.0, 0.0, 0.0 );
                wd.AddCollider( CPhysicsColliderDesc64( wallShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( wall, wd ) );

                CPhysicsBodyDesc64 sd( PHYSICSBODYTYPE_DYNAMIC );
                sd.m_initialTransform.position = MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );
                sd.m_linearVelocity = MATH::CTVector3D< Float64 >( 500.0, 0.0, 0.0 );
                sd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
                sd.AddCollider( CPhysicsColliderDesc64( sphereShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( sphere, sd ) );

                UInt32 totalImpacts = 0U;
                const Float64 dt = 1.0 / 60.0;
                for ( UInt32 s = 0U; s < 10U; ++s )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                    totalImpacts += world.GetStepStatistics().m_continuousImpactCount;
                    GUCEF_TESTFW_ASSERT_TRUE( sphere.GetTransform().position.x < 4.975 );
                }
                GUCEF_TESTFW_ASSERT_TRUE( totalImpacts > 0U );
            }

            /* Q32.32 Fixed-point */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef CTPhysicsKindTraits< TFix > TKind;
                CPhysicsWorldSettingsFixed settings;
                settings.SetEnableSleep( false );
                settings.SetEnableContinuous( true );
                settings.SetGravity( MATH::CTVector3D< TFix >( TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) ) );
                settings.SetMaxLinearSpeed( TKind::FromFloat64( 1000.0 ) );
                CPhysicsWorldFixed world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr wallShape( GUCEF_NEW CPhysicsBoxShapeFixed( MATH::CTVector3D< TFix >( TKind::FromFloat64( 0.025 ), TKind::FromFloat64( 10.0 ), TKind::FromFloat64( 10.0 ) ) ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr sphereShape( GUCEF_NEW CPhysicsSphereShapeFixed( TKind::FromFloat64( 0.1 ) ) );

                CPhysicsBodyFixed wall, sphere;
                CPhysicsBodyDescFixed wd( PHYSICSBODYTYPE_STATIC );
                wd.m_initialTransform.position = MATH::CTVector3D< TFix >( TKind::FromFloat64( 5.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) );
                wd.AddCollider( CPhysicsColliderDescFixed( wallShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( wall, wd ) );

                CPhysicsBodyDescFixed sd( PHYSICSBODYTYPE_DYNAMIC );
                sd.m_initialTransform.position = MATH::CTVector3D< TFix >( TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) );
                sd.m_linearVelocity = MATH::CTVector3D< TFix >( TKind::FromFloat64( 500.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) );
                sd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
                sd.AddCollider( CPhysicsColliderDescFixed( sphereShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( sphere, sd ) );

                UInt32 totalImpacts = 0U;
                const TFix dt = TKind::FromFloat64( 1.0 ) / MATH::CTNumericTraits< TFix >::FromInt32( 60 );
                const TFix wallFace = TKind::FromFloat64( 4.975 );
                for ( UInt32 s = 0U; s < 10U; ++s )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                    totalImpacts += world.GetStepStatistics().m_continuousImpactCount;
                    GUCEF_TESTFW_ASSERT_TRUE( sphere.GetTransform().position.x < wallFace );
                }
                GUCEF_TESTFW_ASSERT_TRUE( totalImpacts > 0U );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Speculative contacts stop 100 m/s body falling onto static plane without bounce artefacts" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetEnableContinuous( true );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr planeShape( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphereShape( GUCEF_NEW CPhysicsSphereShape( 0.25f ) );

            CTPhysicsMaterial< Float32 > noBounce;
            noBounce.m_restitution = 0.0f;
            noBounce.m_friction = 0.5f;

            CPhysicsBody floorBody, falling;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC );
            CPhysicsColliderDesc fc( planeShape );
            fc.m_material = noBounce;
            fd.AddCollider( fc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, fd ) );

            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
            bd.m_linearVelocity = MATH::CTVector3D< Float32 >( 0.0f, -100.0f, 0.0f );
            bd.m_motionQuality = PHYSICSMOTION_DISCRETE;
            CPhysicsColliderDesc bc( sphereShape );
            bc.m_material = noBounce;
            bd.AddCollider( bc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( falling, bd ) );

            const Float32 dt = 1.0f / 60.0f;
            Float32 maxVy = -1000.0f;
            for ( UInt32 s = 0U; s < 30U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                const Float32 y = falling.GetTransform().position.y;
                const Float32 vy = falling.GetLinearVelocity().y;
                GUCEF_TESTFW_ASSERT_TRUE( y >= 0.20f );
                if ( vy > maxVy )
                    maxVy = vy;
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxVy <= 0.5f );
            GUCEF_TESTFW_ASSERT_TRUE( falling.GetTransform().position.y < 0.35f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bullet flag hits sleeping dynamic target, wakes it, and transfers momentum" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( true );
            settings.SetEnableContinuous( true );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetMaxLinearSpeed( 1000.0f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr targetShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.2f, 0.5f, 0.5f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr bulletShape( GUCEF_NEW CPhysicsSphereShape( 0.1f ) );

            CPhysicsBody target, bullet;
            CPhysicsBodyDesc td( PHYSICSBODYTYPE_DYNAMIC );
            td.m_initialTransform.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
            td.m_flags |= PHYSICSBODY_START_ASLEEP | PHYSICSBODY_ENABLE_SLEEP;
            td.m_overrideMassProperties = true;
            td.m_massProperties.m_mass = 5.0f;
            td.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );
            td.AddCollider( CPhysicsColliderDesc( targetShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( target, td ) );
            GUCEF_TESTFW_ASSERT_TRUE( target.IsSleeping() );

            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
            bd.m_linearVelocity = MATH::CTVector3D< Float32 >( 400.0f, 0.0f, 0.0f );
            bd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
            bd.m_flags |= PHYSICSBODY_BULLET;
            bd.m_overrideMassProperties = true;
            bd.m_massProperties.m_mass = 1.0f;
            bd.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 0.01f, 0.01f, 0.01f );
            bd.AddCollider( CPhysicsColliderDesc( bulletShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bullet, bd ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 5U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                GUCEF_TESTFW_ASSERT_TRUE( bullet.GetTransform().position.x <= target.GetTransform().position.x );
            }

            GUCEF_TESTFW_ASSERT_FALSE( target.IsSleeping() );
            GUCEF_TESTFW_ASSERT_TRUE( target.GetLinearVelocity().x > 10.0f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Continuous collision determinism: 0/1/2/4 workers produce bit-identical state hashes" )
        try
        {
            CPhysicsSerialExecutor serialExec;
            const UInt64 hSerial = CTestContinuousHelper::RunCcdDeterminismScene( &serialExec );

            const UInt32 workerCounts[ 3 ] = { 1U, 2U, 4U };
            for ( UInt32 i = 0U; i < 3U; ++i )
            {
                CPhysicsTaskPoolExecutor poolExec( workerCounts[ i ] );
                const UInt64 hPool = CTestContinuousHelper::RunCcdDeterminismScene( &poolExec );
                GUCEF_TESTFW_ASSERT_TRUE( hPool == hSerial );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
