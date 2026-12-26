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

#include "TestDofLocks.h"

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
PerformDofLocksTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - DofLocks" );

    GUCEF_TESTFW_TESTCASE( "Per-axis translation and rotation locks suppress motion on locked axes only" )
        try
        {
            PHYSICS::CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetSubStepCount( 1 );
            PHYSICS::CPhysicsWorld world( settings );

            const UInt32 axisFlags[ 6 ] = {
                PHYSICS::PHYSICSDOF_TRANSLATION_X,
                PHYSICS::PHYSICSDOF_TRANSLATION_Y,
                PHYSICS::PHYSICSDOF_TRANSLATION_Z,
                PHYSICS::PHYSICSDOF_ROTATION_X,
                PHYSICS::PHYSICSDOF_ROTATION_Y,
                PHYSICS::PHYSICSDOF_ROTATION_Z
            };

            for ( int locked = 0; locked < 6; ++locked )
            {
                PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
                desc.m_dofMask = PHYSICS::PHYSICSDOF_ALL & ~axisFlags[ locked ];
                desc.m_overrideMassProperties = true;
                desc.m_massProperties.SetUnitSphereFallback();

                PHYSICS::CPhysicsBody body;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( body, desc ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddForce( MATH::CTVector3D< Float32 >( 10.0f, 10.0f, 10.0f ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddTorque( MATH::CTVector3D< Float32 >( 10.0f, 10.0f, 10.0f ) ) );
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 0.5f ) );

                const MATH::CTVector3D< Float32 > lv = body.GetLinearVelocity();
                const MATH::CTVector3D< Float32 > av = body.GetAngularVelocity();

                ASSERT_TRUE( ( locked == 0 ) ? ( 0.0f == lv.x ) : ( lv.x > 0.0f ) );
                ASSERT_TRUE( ( locked == 1 ) ? ( 0.0f == lv.y ) : ( lv.y > 0.0f ) );
                ASSERT_TRUE( ( locked == 2 ) ? ( 0.0f == lv.z ) : ( lv.z > 0.0f ) );
                ASSERT_TRUE( ( locked == 3 ) ? ( 0.0f == av.x ) : ( av.x > 0.0f ) );
                ASSERT_TRUE( ( locked == 4 ) ? ( 0.0f == av.y ) : ( av.y > 0.0f ) );
                ASSERT_TRUE( ( locked == 5 ) ? ( 0.0f == av.z ) : ( av.z > 0.0f ) );

                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.RemoveBody( body ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Planar 2D dimension automatically locks translation Z and rotation X/Y" )
        try
        {
            PHYSICS::CPhysicsWorldSettings settings;
            settings.SetDimension( PHYSICS::PHYSICSDIMENSION_2D );
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 5.0f ) );
            settings.SetSubStepCount( 1 );
            PHYSICS::CPhysicsWorld world( settings );

            PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            desc.m_dofMask = PHYSICS::PHYSICSDOF_ALL;
            desc.m_overrideMassProperties = true;
            desc.m_massProperties.SetUnitSphereFallback();

            PHYSICS::CPhysicsBody body;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( body, desc ) );
            ASSERT_TRUE( body.GetDofMask() == PHYSICS::PHYSICSDOF_PLANAR_2D );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddForce( MATH::CTVector3D< Float32 >( 3.0f, 0.0f, 99.0f ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddTorque( MATH::CTVector3D< Float32 >( 50.0f, 50.0f, 4.0f ) ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.Step( 0.5f ) );

            const MATH::CTVector3D< Float32 > lv = body.GetLinearVelocity();
            const MATH::CTVector3D< Float32 > av = body.GetAngularVelocity();
            ASSERT_TRUE( lv.x > 0.0f && lv.y < 0.0f && 0.0f == lv.z );
            ASSERT_TRUE( 0.0f == av.x && 0.0f == av.y && av.z > 0.0f );
            ASSERT_TRUE( 0.0f == body.GetTransform().position.z );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
