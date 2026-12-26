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

#include "TestIslandsSleeping.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIslandsSleepingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - IslandsSleeping" );

    GUCEF_TESTFW_TESTCASE( "Resting stack sleeps after timeToSleep and wakes on impulse or falling body" )
        try
        {
            CPhysicsWorldSettings settings;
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

            CPhysicsBody b1, b2;
            CPhysicsBodyDesc d1( PHYSICSBODYTYPE_DYNAMIC );
            d1.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            d1.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( b1, d1 ) );

            CPhysicsBodyDesc d2( PHYSICSBODYTYPE_DYNAMIC );
            d2.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
            d2.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( b2, d2 ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 i = 0; i < 120U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_TRUE( b1.IsSleeping() );
            GUCEF_TESTFW_ASSERT_TRUE( b2.IsSleeping() );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetSleepingBodyCount() == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetIslandManager().GetBodyIslandId( b1.GetId().index )
                                   == world.GetIslandManager().GetBodyIslandId( b2.GetId().index ) );

            /* Impulse on bottom box wakes the entire island */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == b1.AddImpulse( MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f ) ) );
            GUCEF_TESTFW_ASSERT_FALSE( b1.IsSleeping() );
            GUCEF_TESTFW_ASSERT_FALSE( b2.IsSleeping() );

            /* Put back to sleep via stepping, then wake by dropping a third box onto it */
            for ( UInt32 i = 0; i < 180U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
            GUCEF_TESTFW_ASSERT_TRUE( b1.IsSleeping() && b2.IsSleeping() );

            CPhysicsBody b3;
            CPhysicsBodyDesc d3( PHYSICSBODYTYPE_DYNAMIC );
            d3.m_initialTransform.position = MATH::CTVector3D< Float32 >( b2.GetTransform().position.x, 3.0f, b2.GetTransform().position.z );
            d3.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( b3, d3 ) );

            bool wokeByImpact = false;
            for ( UInt32 i = 0; i < 90U; ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                if ( !b1.IsSleeping() || !b2.IsSleeping() )
                {
                    wokeByImpact = true;
                    break;
                }
            }
            GUCEF_TESTFW_ASSERT_TRUE( wokeByImpact );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Kinematic body wakes sleeping dynamic body on contact" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetTimeToSleep( 0.2f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody dyn;
            CPhysicsBodyDesc dynDesc( PHYSICSBODYTYPE_DYNAMIC );
            dynDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            dynDesc.m_flags |= PHYSICSBODY_START_ASLEEP;
            dynDesc.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( dyn, dynDesc ) );
            GUCEF_TESTFW_ASSERT_TRUE( dyn.IsSleeping() );

            CPhysicsBody kin;
            CPhysicsBodyDesc kinDesc( PHYSICSBODYTYPE_KINEMATIC );
            kinDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( -2.0f, 0.5f, 0.0f );
            kinDesc.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( kin, kinDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            bool woke = false;
            for ( UInt32 i = 0; i < 60U; ++i )
            {
                const Float32 targetX = -2.0f + static_cast< Float32 >( i + 1U ) * 0.05f;
                kin.SetKinematicTarget( MATH::CTTransform3D< Float32 >(
                    MATH::CTVector3D< Float32 >( targetX, 0.5f, 0.0f ),
                    MATH::CTQuaternion< Float32 >::Identity(),
                    MATH::CTVector3D< Float32 >::One() ), dt );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                if ( !dyn.IsSleeping() )
                {
                    woke = true;
                    break;
                }
            }
            GUCEF_TESTFW_ASSERT_TRUE( woke );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Removing bridge body splits persistent island" )
        try
        {
            CIslandManager mgr;
            mgr.EnsureBodyCapacity( 10U );
            mgr.AddDynamicBody( 0U, false );
            mgr.AddDynamicBody( 1U, false );
            mgr.AddDynamicBody( 2U, false );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetLiveIslandCount() == 3U );

            GUCEF::vector< UInt32 > woken;
            GUCEF_TESTFW_ASSERT_TRUE( mgr.LinkBodies( 0U, 1U, woken ) );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.LinkBodies( 1U, 2U, woken ) );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetLiveIslandCount() == 1U );

            /* Remove bridge body 1 -> bodies 0 and 2 have no edge between them */
            mgr.RemoveBody( 1U );
            GUCEF::vector< UInt64 > emptyEdges;
            GUCEF_TESTFW_ASSERT_TRUE( mgr.TrySplitOneCandidate( emptyEdges ) );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetLiveIslandCount() == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetBodyIslandId( 0U ) != mgr.GetBodyIslandId( 2U ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Clearing PHYSICSBODY_ENABLE_SLEEP prevents body from sleeping" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetTimeToSleep( 0.2f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody noSleepBody;
            CPhysicsBodyDesc desc( PHYSICSBODYTYPE_DYNAMIC );
            desc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
            desc.m_flags &= ~PHYSICSBODY_ENABLE_SLEEP;
            desc.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( noSleepBody, desc ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 i = 0; i < 120U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_FALSE( noSleepBody.IsSleeping() );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
