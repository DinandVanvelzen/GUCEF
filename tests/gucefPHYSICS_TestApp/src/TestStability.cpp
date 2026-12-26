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

#include "TestStability.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStabilityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Stability" );

    GUCEF_TESTFW_TESTCASE( "6-row box pyramid (21 boxes) settles stably and sleeps" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetSubStepCount( 4 );
            settings.SetTimeToSleep( 0.5f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody boxes[ 21 ];
            UInt32 idx = 0U;
            const UInt32 rows = 6U;
            for ( UInt32 r = 0U; r < rows; ++r )
            {
                const UInt32 count = rows - r;
                const Float32 y = 0.5f + static_cast< Float32 >( r ) * 1.0f;
                const Float32 xStart = -0.5f * static_cast< Float32 >( count - 1U ) * 1.05f;
                for ( UInt32 c = 0U; c < count; ++c )
                {
                    CPhysicsBodyDesc d( PHYSICSBODYTYPE_DYNAMIC );
                    d.m_initialTransform.position = MATH::CTVector3D< Float32 >( xStart + static_cast< Float32 >( c ) * 1.05f, y, 0.0f );
                    d.AddCollider( CPhysicsColliderDesc( box ) );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxes[ idx++ ], d ) );
                }
            }

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 300U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            /* Measure apex box height and settle drift */
            const Float32 apexBefore = boxes[ 20 ].GetTransform().position.y;
            GUCEF_TESTFW_ASSERT_TRUE( apexBefore > 5.0f );

            for ( UInt32 s = 0U; s < 180U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const Float32 apexAfter = boxes[ 20 ].GetTransform().position.y;
            const Float32 drift = ( apexAfter > apexBefore ) ? ( apexAfter - apexBefore ) : ( apexBefore - apexAfter );
            GUCEF_TESTFW_ASSERT_TRUE( drift < 0.01f );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSleepingBodyCount() == 21U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "10-box vertical tower remains standing and stable" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetSubStepCount( 4 );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody boxes[ 10 ];
            for ( UInt32 r = 0U; r < 10U; ++r )
            {
                CPhysicsBodyDesc d( PHYSICSBODYTYPE_DYNAMIC );
                d.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f + static_cast< Float32 >( r ) * 1.0f, 0.0f );
                d.AddCollider( CPhysicsColliderDesc( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxes[ r ], d ) );
            }

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 300U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const Float32 topY = boxes[ 9 ].GetTransform().position.y;
            GUCEF_TESTFW_ASSERT_TRUE( topY > 9.3f && topY < 9.7f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
