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

#include "TestContactForceReports.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformContactForceReportsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ContactForceReports" );

    GUCEF_TESTFW_TESTCASE( "Resting 10 kg box on plane reports support force equal to m*g within 1 percent" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsColliderDesc floorCol( plane );
            floorCol.m_flags |= PHYSICSCOLLIDER_FORCE_REPORTS;

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( floorCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody boxBody;
            CPhysicsBodyDesc boxDesc( PHYSICSBODYTYPE_DYNAMIC );
            boxDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            boxDesc.m_overrideMassProperties = true;
            boxDesc.m_massProperties.m_mass = 10.0f;
            boxDesc.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.6667f, 1.6667f, 1.6667f );
            boxDesc.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0; s < 120U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const CPhysicsStepEvents& ev = world.GetStepEvents();
            GUCEF_TESTFW_ASSERT_TRUE( ev.m_forceReports.size() == 1U );
            if ( ev.m_forceReports.size() == 1U )
            {
                const Float32 expected = 10.0f * 9.81f;
                const Float32 reported = ev.m_forceReports[ 0 ].totalForceMagnitude;
                const Float32 diff = ( reported > expected ) ? ( reported - expected ) : ( expected - reported );
                GUCEF_TESTFW_ASSERT_TRUE( diff <= expected * 0.01f );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two 10 kg stacked boxes report 98.1 N top and 196.2 N floor within 1 percent" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.m_userId = 1ULL;
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsColliderDesc boxCol( box );
            boxCol.m_flags |= PHYSICSCOLLIDER_FORCE_REPORTS;

            CPhysicsBody botBody, topBody;
            CPhysicsBodyDesc botDesc( PHYSICSBODYTYPE_DYNAMIC );
            botDesc.m_userId = 2ULL;
            botDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            botDesc.m_overrideMassProperties = true;
            botDesc.m_massProperties.m_mass = 10.0f;
            botDesc.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.6667f, 1.6667f, 1.6667f );
            botDesc.AddCollider( boxCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( botBody, botDesc ) );

            CPhysicsBodyDesc topDesc( PHYSICSBODYTYPE_DYNAMIC );
            topDesc.m_userId = 3ULL;
            topDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
            topDesc.m_overrideMassProperties = true;
            topDesc.m_massProperties.m_mass = 10.0f;
            topDesc.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 1.6667f, 1.6667f, 1.6667f );
            topDesc.AddCollider( boxCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( topBody, topDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0; s < 240U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            const CPhysicsStepEvents& ev = world.GetStepEvents();
            GUCEF_TESTFW_ASSERT_TRUE( ev.m_forceReports.size() == 2U );

            bool checkedFloor = false;
            bool checkedBetween = false;
            for ( size_t i = 0; i < ev.m_forceReports.size(); ++i )
            {
                const SPhysicsContactForceReport< Float32, Float32 >& r = ev.m_forceReports[ i ];
                const bool involvesFloor = ( r.userIdA == 1ULL || r.userIdB == 1ULL );
                if ( involvesFloor )
                {
                    const Float32 expected = 20.0f * 9.81f;
                    const Float32 diff = ( r.totalForceMagnitude > expected ) ? ( r.totalForceMagnitude - expected ) : ( expected - r.totalForceMagnitude );
                    GUCEF_TESTFW_ASSERT_TRUE( diff <= expected * 0.01f );
                    checkedFloor = true;
                }
                else
                {
                    const Float32 expected = 10.0f * 9.81f;
                    const Float32 diff = ( r.totalForceMagnitude > expected ) ? ( r.totalForceMagnitude - expected ) : ( expected - r.totalForceMagnitude );
                    GUCEF_TESTFW_ASSERT_TRUE( diff <= expected * 0.01f );
                    checkedBetween = true;
                }
            }
            GUCEF_TESTFW_ASSERT_TRUE( checkedFloor );
            GUCEF_TESTFW_ASSERT_TRUE( checkedBetween );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
