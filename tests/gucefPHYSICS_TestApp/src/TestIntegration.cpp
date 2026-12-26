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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestIntegration.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIntegrationTestHelpers
{
    public:

    static UInt64 RunParallelInvarianceScenario( PHYSICS::CIPhysicsParallelExecutor* executor )
    {
        PHYSICS::CPhysicsWorldSettings settings;
        settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
        settings.SetSubStepCount( 4 );
        settings.SetMinimumParallelBatchBodies( 16 );
        settings.SetBodyCapacity( 256 );
        settings.SetExecutor( executor );

        PHYSICS::CPhysicsWorld world( settings );
        PHYSICS::CPhysicsBody bodies[ 160 ];
        for ( UInt32 i = 0; i < 160; ++i )
        {
            PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            desc.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( i ), 10.0f, 0.0f );
            desc.m_linearVelocity = MATH::CTVector3D< Float32 >( 1.0f, 2.0f, -0.5f );
            desc.m_angularVelocity = MATH::CTVector3D< Float32 >( 0.1f, 0.2f, 0.3f );
            desc.m_flags = PHYSICS::PHYSICSBODY_ENABLE_SLEEP | PHYSICS::PHYSICSBODY_GYROSCOPIC;
            world.AddBody( bodies[ i ], desc );
        }

        for ( UInt32 step = 0; step < 10; ++step )
            world.Step( 1.0f / 60.0f );

        return world.ComputeStateHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIntegrationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Integration" );

    GUCEF_TESTFW_TESTCASE( "Free fall matches symplectic Euler across all four world kinds" )
        try
        {
            /* Float32 */
            {
                PHYSICS::CPhysicsWorldSettings s;
                s.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -10.0f, 0.0f ) );
                s.SetSubStepCount( 1 );
                PHYSICS::CPhysicsWorld w( s );
                PHYSICS::CPhysicsBody b;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( b, PHYSICS::CPhysicsBodyDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 0.5f ) );
                /* Symplectic Euler: v = -5, y = 0 + (-5)*0.5 = -2.5 */
                ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().y, -5.0f, 1e-5f, 1e-5f ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetTransform().position.y, -2.5f, 1e-5f, 1e-5f ) );
            }

            /* Float32/Float64 */
            {
                PHYSICS::CPhysicsWorldSettings s;
                s.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -10.0f, 0.0f ) );
                s.SetSubStepCount( 1 );
                PHYSICS::CPhysicsWorldLarge w( s );
                PHYSICS::CPhysicsBodyLarge b;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( b, PHYSICS::CPhysicsBodyDescLarge( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 0.5f ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().y, -5.0f, 1e-5f, 1e-5f ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( b.GetTransform().position.y, -2.5, 1e-6, 1e-6 ) );
            }

            /* Float64 */
            {
                PHYSICS::CPhysicsWorldSettings64 s;
                s.SetGravity( MATH::CTVector3D< Float64 >( 0.0, -10.0, 0.0 ) );
                s.SetSubStepCount( 1 );
                PHYSICS::CPhysicsWorld64 w( s );
                PHYSICS::CPhysicsBody64 b;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( b, PHYSICS::CPhysicsBodyDesc64( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 0.5 ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( b.GetLinearVelocity().y, -5.0, 1e-12, 1e-12 ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( b.GetTransform().position.y, -2.5, 1e-12, 1e-12 ) );
            }

            /* TFixed32_32 exact */
            {
                PHYSICS::CPhysicsWorldSettingsFixed s;
                s.SetGravity( MATH::CTVector3D< MATH::TFixed32_32 >(
                    MATH::TFixed32_32::FromRaw( 0 ),
                    MATH::TFixed32_32::FromRaw( -10LL << 32 ),
                    MATH::TFixed32_32::FromRaw( 0 ) ) );
                s.SetSubStepCount( 1 );
                PHYSICS::CPhysicsWorldFixed w( s );
                PHYSICS::CPhysicsBodyFixed b;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( b, PHYSICS::CPhysicsBodyDescFixed( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( MATH::TFixed32_32::FromRaw( 1LL << 31 ) ) ); /* 0.5s */
                ASSERT_TRUE( b.GetLinearVelocity().y.GetRaw() == ( -5LL << 32 ) );
                ASSERT_TRUE( b.GetTransform().position.y.GetRaw() == ( -( 5LL << 31 ) ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Damping, forces, torques, AddImpulseAtPoint, maxLinearSpeed and gyroscopic stability" )
        try
        {
            PHYSICS::CPhysicsWorldSettings s;
            s.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            s.SetSubStepCount( 1 );
            s.SetMaxLinearSpeed( 20.0f );
            PHYSICS::CPhysicsWorld w( s );

            /* Force & damping */
            PHYSICS::CPhysicsBodyDesc d;
            d.m_linearDamping = 1.0f;
            d.m_overrideMassProperties = true;
            d.m_massProperties.SetUnitSphereFallback();
            d.m_massProperties.m_mass = 2.0f;
            d.m_massProperties.m_inertia = MATH::CTMatrix3D< Float32 >::Identity();
            d.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );

            PHYSICS::CPhysicsBody b;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( b, d ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == b.AddForce( MATH::CTVector3D< Float32 >( 20.0f, 0.0f, 0.0f ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 1.0f ) );
            /* a = 10, v = 10 / (1 + 1*1) = 5 */
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().x, 5.0f, 1e-4f, 1e-4f ) );

            /* Force cleared after step */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 1.0f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().x, 2.5f, 1e-4f, 1e-4f ) );

            /* AddImpulseAtPoint applies both linear and angular impulse */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == b.SetLinearVelocity( MATH::CTVector3D< Float32 >() ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == b.SetAngularVelocity( MATH::CTVector3D< Float32 >() ) );
            const MATH::CTVector3D< Float32 > pos = b.GetTransform().position;
            const MATH::CTPoint3D< Float32 > hitPt( pos.x + 1.0f, pos.y, pos.z );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == b.AddImpulseAtPoint( MATH::CTVector3D< Float32 >( 0.0f, 4.0f, 0.0f ), hitPt ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().y, 2.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( b.GetAngularVelocity().z > 0.0f );

            /* maxLinearSpeed clamp */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == b.AddImpulse( MATH::CTVector3D< Float32 >( 1000.0f, 0.0f, 0.0f ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 0.016f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( b.GetLinearVelocity().GetLength(), 20.0f, 1e-3f, 1e-3f ) );

            /* Implicit gyroscopic step remains finite and bounded */
            PHYSICS::CPhysicsBodyDesc gd;
            gd.m_flags = PHYSICS::PHYSICSBODY_ENABLE_SLEEP | PHYSICS::PHYSICSBODY_GYROSCOPIC;
            gd.m_angularVelocity = MATH::CTVector3D< Float32 >( 0.5f, 10.0f, 0.1f );
            gd.m_overrideMassProperties = true;
            gd.m_massProperties.SetUnitSphereFallback();
            gd.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.0f, 2.0f, 4.0f );
            PHYSICS::CPhysicsBody gyroBody;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( gyroBody, gd ) );
            for ( int i = 0; i < 60; ++i )
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 1.0f / 60.0f ) );
            ASSERT_TRUE( gyroBody.GetAngularVelocity().GetLength() < 20.0f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Steady-state zero-growth capacities and 0/1/2/4-worker hash invariance" )
        try
        {
            /* Steady-state capacity check */
            PHYSICS::CPhysicsWorldSettings s;
            s.SetBodyCapacity( 32 );
            PHYSICS::CPhysicsWorld w( s );
            PHYSICS::CPhysicsBody body;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.AddBody( body, PHYSICS::CPhysicsBodyDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 1.0f / 60.0f ) );
            const UInt32 recCap = w.GetBodyRecordCapacity();
            const UInt32 awakeCap = w.GetSolverSet( PHYSICS::CPhysicsWorld::SolverSetAwake ).GetCapacity();
            const UInt64 arenaCap = w.GetStepContext().GetTotalArenaCapacity();
            for ( int i = 0; i < 20; ++i )
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == w.Step( 1.0f / 60.0f ) );
            ASSERT_TRUE( w.GetBodyRecordCapacity() == recCap );
            ASSERT_TRUE( w.GetSolverSet( PHYSICS::CPhysicsWorld::SolverSetAwake ).GetCapacity() == awakeCap );
            ASSERT_TRUE( w.GetStepContext().GetTotalArenaCapacity() == arenaCap );

            /* Thread-count invariance across serial (0) and 1, 2, 4 task-pool workers */
            PHYSICS::CPhysicsSerialExecutor serialExec;
            const UInt64 hashSerial = CIntegrationTestHelpers::RunParallelInvarianceScenario( &serialExec );

            const UInt32 workerCounts[ 3 ] = { 1U, 2U, 4U };
            for ( int i = 0; i < 3; ++i )
            {
                PHYSICS::CPhysicsTaskPoolExecutor poolExec( workerCounts[ i ] );
                const UInt64 hashPool = CIntegrationTestHelpers::RunParallelInvarianceScenario( &poolExec );
                ASSERT_TRUE( hashPool == hashSerial );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
