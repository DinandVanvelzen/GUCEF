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

#include "TestPlacementSync.h"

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPlacementSyncTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - PlacementSync" );

    GUCEF_TESTFW_TESTCASE( "Dynamic auto-reparent, sync-out guard and external node teleport wake-up" )
        try
        {
            GEOMETRY::CTGeoSpace< Float32 > simSpace;
            PHYSICS::CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -10.0f, 0.0f ) );
            PHYSICS::CPhysicsWorld world( settings, &simSpace );

            PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            desc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.0f, 5.0f, 0.0f );
            PHYSICS::CPhysicsBody body;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( body, desc ) );

            /* Dynamic bodies are auto-reparented under simulationSpace */
            ASSERT_TRUE( body.GetParent() == &simSpace );

            /* Step writes node transform behind sync-out guard (no false teleport) */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 1.0f ) );
            const Float32 nodeYAfterStep = body.GetLocalTransform().position.y;
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( nodeYAfterStep, body.GetTransform().position.y, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( nodeYAfterStep < 5.0f );

            /* Put body to sleep, then teleport via external CGeoSpace mutation -> wakes on next Step */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.PutToSleep() );
            ASSERT_TRUE( body.IsSleeping() );
            body.SetLocalPosition( MATH::CTVector3D< Float32 >( 10.0f, 20.0f, 30.0f ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            ASSERT_FALSE( body.IsSleeping() );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetTransform().position.x, 10.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetTransform().position.y, 20.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetTransform().position.z, 30.0f, 1e-4f, 1e-4f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Kinematic body under moving ancestor derives velocity via GetTransformToPrecise and SetKinematicTarget" )
        try
        {
            GEOMETRY::CTGeoSpace< Float32 > simSpace;
            GEOMETRY::CTGeoSpace< Float32 > shipParent;
            shipParent.SetParent( &simSpace, false );
            shipParent.SetLocalPosition( MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ) );

            PHYSICS::CPhysicsWorld world( PHYSICS::CPhysicsWorldSettings(), &simSpace );
            PHYSICS::CPhysicsBody kinBody;
            kinBody.SetParent( &shipParent, false );
            kinBody.SetLocalPosition( MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ) );

            PHYSICS::CPhysicsBodyDesc kinDesc( PHYSICS::PHYSICSBODYTYPE_KINEMATIC );
            kinDesc.m_useNodeTransform = true;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( kinBody, kinDesc ) );

            /* Caller parent is preserved for kinematic bodies */
            ASSERT_TRUE( kinBody.GetParent() == &shipParent );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( kinBody.GetTransform().position.x, 7.0f, 1e-4f, 1e-4f ) );

            /* Move ancestor by +4 along X over dt=0.5s -> derived velocity should be +8 m/s */
            shipParent.SetLocalPosition( MATH::CTVector3D< Float32 >( 9.0f, 0.0f, 0.0f ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 0.5f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( kinBody.GetTransform().position.x, 11.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( kinBody.GetLinearVelocity().x, 8.0f, 1e-3f, 1e-3f ) );

            /* Explicit SetKinematicTarget computes target velocity and moves on Step */
            MATH::CTTransform3D< Float32 > target;
            target.position = MATH::CTVector3D< Float32 >( 11.0f, 5.0f, 0.0f );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == kinBody.SetKinematicTarget( target, 0.5f ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 0.5f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( kinBody.GetTransform().position.y, 5.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( kinBody.GetLinearVelocity().y, 10.0f, 1e-3f, 1e-3f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Large-world Float32/Float64 position precision and fixed-point Q32.32 sync" )
        try
        {
            /* Float32/Float64 large-world precision at 10,000,000 m offset */
            {
                PHYSICS::CTPhysicsWorldSettings< Float32 > settings;
                settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
                PHYSICS::CPhysicsWorldLarge worldLarge( settings );

                PHYSICS::CTPhysicsBodyDesc< Float32, Float64 > desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
                desc.m_initialTransform.position = MATH::CTVector3D< Float64 >( 10000000.0, 0.0, 0.0 );
                desc.m_linearVelocity = MATH::CTVector3D< Float32 >( 0.25f, 0.0f, 0.0f );
                PHYSICS::CPhysicsBodyLarge body;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == worldLarge.AddBody( body, desc ) );

                for ( int i = 0; i < 4; ++i )
                    ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == worldLarge.Step( 1.0f ) );

                /* Float64 preserves exact +1.0 m motion at 1e7 m where Float32 ULP would lose 0.25 m steps */
                ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( body.GetTransform().position.x, 10000001.0, 1e-6, 1e-6 ) );
                ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( body.GetLocalTransform().position.x, 10000001.0, 1e-6, 1e-6 ) );
            }

            /* Fixed-point Q32.32 CGeoSpace sync */
            {
                PHYSICS::CPhysicsWorldSettingsFixed settings;
                settings.SetGravity( MATH::CTVector3D< MATH::TFixed32_32 >(
                    MATH::TFixed32_32::FromRaw( 0 ),
                    MATH::TFixed32_32::FromRaw( 0 ),
                    MATH::TFixed32_32::FromRaw( 0 ) ) );
                PHYSICS::CPhysicsWorldFixed worldFixed( settings );

                PHYSICS::CPhysicsBodyDescFixed desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
                desc.m_initialTransform.position = MATH::CTVector3D< MATH::TFixed32_32 >(
                    MATH::TFixed32_32::FromRaw( 5LL << 32 ),
                    MATH::TFixed32_32::FromRaw( 0 ),
                    MATH::TFixed32_32::FromRaw( 0 ) );
                desc.m_linearVelocity = MATH::CTVector3D< MATH::TFixed32_32 >(
                    MATH::TFixed32_32::FromRaw( 1LL << 32 ),
                    MATH::TFixed32_32::FromRaw( 0 ),
                    MATH::TFixed32_32::FromRaw( 0 ) );
                PHYSICS::CPhysicsBodyFixed body;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == worldFixed.AddBody( body, desc ) );

                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == worldFixed.Step( MATH::TFixed32_32::FromRaw( 1LL << 32 ) ) );
                ASSERT_TRUE( body.GetTransform().position.x.GetRaw() == ( 6LL << 32 ) );
                ASSERT_TRUE( body.GetLocalTransform().position.x.GetRaw() == ( 6LL << 32 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
