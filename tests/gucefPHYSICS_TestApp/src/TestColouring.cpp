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

#include "TestColouring.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformColouringTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Colouring" );

    GUCEF_TESTFW_TESTCASE( "Star graph with >24 neighbours populates overflow bucket and passes Validate" )
        try
        {
            CConstraintGraph graph;
            const UInt32 neighbourCount = 30U;
            graph.ResetBuckets( neighbourCount + 2U );

            GUCEF::vector< UInt32 > bodyA, bodyB;
            GUCEF::vector< TPhysicsBodyType > typeA, typeB;

            for ( UInt32 i = 0; i < neighbourCount; ++i )
            {
                const UInt32 a = 0U;
                const UInt32 b = i + 1U;
                bodyA.push_back( a );
                bodyB.push_back( b );
                typeA.push_back( PHYSICSBODYTYPE_DYNAMIC );
                typeB.push_back( PHYSICSBODYTYPE_DYNAMIC );
                graph.AssignConstraint( i, a, PHYSICSBODYTYPE_DYNAMIC, b, PHYSICSBODYTYPE_DYNAMIC, 0xFFU );
            }

            GUCEF_TESTFW_ASSERT_TRUE( graph.GetActiveColorCount() == CConstraintGraph::MaxColors );
            GUCEF_TESTFW_ASSERT_TRUE( graph.GetOverflowCount() == ( neighbourCount - CConstraintGraph::MaxColors ) );
            GUCEF_TESTFW_ASSERT_TRUE( graph.GetTotalConstraintCount() == neighbourCount );
            GUCEF_TESTFW_ASSERT_TRUE( graph.Validate( bodyA, typeA, bodyB, typeB ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colliding stack produces bit-identical state hash across 0, 1, 2 and 4 workers" )
        try
        {
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            UInt64 hashes[ 4 ] = { 0ULL, 0ULL, 0ULL, 0ULL };

            for ( UInt32 w = 0; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor exec( workerCounts[ w ] );
                CPhysicsWorldSettings settings;
                settings.SetExecutor( &exec );
                settings.SetEnableSleep( false );
                settings.SetMinimumParallelBatchBodies( 1U );
                settings.SetMinimumParallelBatchContacts( 1U );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.45f, 0.45f, 0.45f ) ) );

                CPhysicsBody floorBody;
                CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                const UInt32 cols = 4U;
                const UInt32 rows = 4U;
                CPhysicsBody boxes[ 16 ];
                for ( UInt32 r = 0; r < rows; ++r )
                {
                    for ( UInt32 c = 0; c < cols; ++c )
                    {
                        CPhysicsBodyDesc d( PHYSICSBODYTYPE_DYNAMIC );
                        d.m_initialTransform.position = MATH::CTVector3D< Float32 >(
                            static_cast< Float32 >( c ) * 1.05f - 1.5f,
                            0.5f + static_cast< Float32 >( r ) * 1.05f,
                            0.0f );
                        d.AddCollider( CPhysicsColliderDesc( box ) );
                        GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxes[ r * cols + c ], d ) );
                    }
                }

                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 s = 0; s < 40U; ++s )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                    GUCEF_TESTFW_ASSERT_TRUE( world.ValidateConstraintGraph() );
                }
                hashes[ w ] = world.ComputeStateHash();
                exec.Shutdown();
            }

            GUCEF_TESTFW_ASSERT_TRUE( hashes[ 0 ] == hashes[ 1 ] );
            GUCEF_TESTFW_ASSERT_TRUE( hashes[ 0 ] == hashes[ 2 ] );
            GUCEF_TESTFW_ASSERT_TRUE( hashes[ 0 ] == hashes[ 3 ] );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mid-simulation WriteState/ReadState with solver contacts and islands gives exact continuation" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld worldA( settings );
            CPhysicsWorld worldB( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            CPhysicsBody fA, fB, a1, a2, b1, b2;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.AddCollider( CPhysicsColliderDesc( plane ) );
            CPhysicsBodyDesc d1( PHYSICSBODYTYPE_DYNAMIC ); d1.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f ); d1.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc d2( PHYSICSBODYTYPE_DYNAMIC ); d2.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.6f, 0.0f ); d2.AddCollider( CPhysicsColliderDesc( box ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.AddBody( fA, fd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.AddBody( a1, d1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.AddBody( a2, d2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.AddBody( fB, fd ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.AddBody( b1, d1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.AddBody( b2, d2 ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0; s < 30U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.Step( dt ) );

            CORE::CDynamicBuffer snap;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.WriteState( snap ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.ReadState( snap ) );
            GUCEF_TESTFW_ASSERT_TRUE( worldA.ComputeStateHash() == worldB.ComputeStateHash() );

            for ( UInt32 s = 0; s < 30U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.Step( dt ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.Step( dt ) );
                GUCEF_TESTFW_ASSERT_TRUE( worldA.ComputeStateHash() == worldB.ComputeStateHash() );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
