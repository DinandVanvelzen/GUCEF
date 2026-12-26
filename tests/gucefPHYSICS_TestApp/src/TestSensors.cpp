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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestSensors.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSensorsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Sensors" );

    GUCEF_TESTFW_TESTCASE( "Sensor emits exact begin/stay/end transitions with zero manifold points" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CTPhysicsSphereShape< Float32 >( 1.0f ) );

            CPhysicsColliderDesc sensorCol( sphere );
            sensorCol.m_flags = PHYSICSCOLLIDER_SENSOR | PHYSICSCOLLIDER_SENSOR_EVENTS;
            CPhysicsBody sensorBody;
            CPhysicsBodyDesc sensorDesc( PHYSICSBODYTYPE_STATIC );
            sensorDesc.AddCollider( sensorCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( sensorBody, sensorDesc ) );

            CPhysicsColliderDesc dynCol( sphere );
            CPhysicsBody dynBody;
            CPhysicsBodyDesc dynDesc( PHYSICSBODYTYPE_DYNAMIC );
            dynDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
            dynDesc.AddCollider( dynCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( dynBody, dynDesc ) );

            /* Outside */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSensorOverlapTransitions().empty() );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 0U );

            /* Enter */
            dynBody.SetTransform( MATH::CTTransform3D< Float32 >(
                MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSensorOverlapTransitions().size() == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSensorOverlapTransitions()[ 0 ].beginOverlap );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_touchingContactCount == 0U );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetContactCache().GetContacts()[ 0 ].isSensorPair );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetContactCache().GetContacts()[ 0 ].manifold.GetPointCount() == 0U );

            /* Stay inside: no duplicate begin event */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSensorOverlapTransitions().empty() );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 1U );

            /* Exit */
            dynBody.SetTransform( MATH::CTTransform3D< Float32 >(
                MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSensorOverlapTransitions().size() == 1U );
            GUCEF_TESTFW_ASSERT_FALSE( world.GetSensorOverlapTransitions()[ 0 ].beginOverlap );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 0U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC gates kinematic sensor detection of static bodies" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared sphere shape owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CTPhysicsSphereShape< Float32 >( 1.0f ) );

            CPhysicsColliderDesc staticCol( sphere );
            CPhysicsBody staticBody;
            CPhysicsBodyDesc staticDesc( PHYSICSBODYTYPE_STATIC );
            staticDesc.AddCollider( staticCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( staticBody, staticDesc ) );

            CPhysicsColliderDesc sensorNoStatic( sphere );
            sensorNoStatic.m_flags = PHYSICSCOLLIDER_SENSOR;
            CPhysicsBody kinA;
            CPhysicsBodyDesc kinDescA( PHYSICSBODYTYPE_KINEMATIC );
            kinDescA.AddCollider( sensorNoStatic );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( kinA, kinDescA ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 0U );

            /* Move kinA away so kinB tests strictly against staticBody */
            kinA.SetTransform( MATH::CTTransform3D< Float32 >(
                MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() ) );

            CPhysicsColliderDesc sensorWithStatic( sphere );
            sensorWithStatic.m_flags = PHYSICSCOLLIDER_SENSOR | PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC;
            CPhysicsBody kinB;
            CPhysicsBodyDesc kinDescB( PHYSICSBODYTYPE_KINEMATIC );
            kinDescB.AddCollider( sensorWithStatic );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( kinB, kinDescB ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetStepStatistics().m_sensorOverlapCount == 1U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
