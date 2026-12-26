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

#include "TestQueryBatches.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

void
PerformQueryBatchesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - QueryBatches" );

    GUCEF_TESTFW_TESTCASE( "RayCastBatch (256 rays) matches serial RayCast across 0/1/2/4 workers" )
        try
        {
            const UInt32 rayCount = 256U;
            GUCEF::vector< GEOMETRY::CTRay3D< Float32 > > rays( rayCount );
            for ( UInt32 i = 0; i < rayCount; ++i )
            {
                const Float32 z = static_cast< Float32 >( i % 32U ) * 0.5f - 2.0f;
                const Float32 y = static_cast< Float32 >( i / 32U ) * 0.25f - 1.0f;
                rays[ i ] = GEOMETRY::CTRay3D< Float32 >( MATH::CTPoint3D< Float32 >( -5.0f, y, z ), MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ) ) );
            }

            GUCEF::vector< SPhysicsRayHit< Float32, Float32 > > refHits( rayCount );
            bool refFlags[ 256 ];
            for ( UInt32 i = 0; i < rayCount; ++i )
                refFlags[ i ] = false;

            CPhysicsSerialExecutor serialExec;
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            for ( UInt32 w = 0; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor poolExec( workerCounts[ w ] > 0U ? workerCounts[ w ] : 1U );
                CPhysicsWorldSettings settings;
                settings.SetExecutor( workerCounts[ w ] == 0U ? static_cast< CIPhysicsParallelExecutor* >( &serialExec ) : static_cast< CIPhysicsParallelExecutor* >( &poolExec ) );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
                CPhysicsBody bodies[ 12 ];
                for ( UInt32 b = 0; b < 12U; ++b )
                {
                    CPhysicsBodyDesc bd( PHYSICSBODYTYPE_STATIC );
                    bd.m_userId = static_cast< UInt64 >( b + 1U );
                    bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( ( b % 3U ) * 3U ), 0.0f, static_cast< Float32 >( ( b / 3U ) * 2U ) );
                    bd.AddCollider( CPhysicsColliderDesc( box ) );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ b ], bd ) );
                }

                GUCEF::vector< SPhysicsRayHit< Float32, Float32 > > hits( rayCount );
                bool flags[ 256 ];
                const SPhysicsQueryFilter f = SPhysicsQueryFilter::Default();
                world.GetQueries().RayCastBatch( &rays[ 0 ], rayCount, 50.0f, f, &hits[ 0 ], flags );

                if ( w == 0U )
                {
                    for ( UInt32 i = 0; i < rayCount; ++i )
                    {
                        refHits[ i ] = hits[ i ];
                        refFlags[ i ] = flags[ i ];
                        SPhysicsRayHit< Float32, Float32 > single;
                        const bool sOk = world.GetQueries().RayCast( rays[ i ], 50.0f, f, single );
                        GUCEF_TESTFW_ASSERT_TRUE( sOk == flags[ i ] );
                        if ( sOk )
                        {
                            GUCEF_TESTFW_ASSERT_TRUE( single.colliderId == hits[ i ].colliderId );
                            GUCEF_TESTFW_ASSERT_TRUE( single.distance == hits[ i ].distance );
                        }
                    }
                }
                else
                {
                    for ( UInt32 i = 0; i < rayCount; ++i )
                    {
                        GUCEF_TESTFW_ASSERT_TRUE( flags[ i ] == refFlags[ i ] );
                        if ( flags[ i ] )
                        {
                            GUCEF_TESTFW_ASSERT_TRUE( hits[ i ].colliderId == refHits[ i ].colliderId );
                            GUCEF_TESTFW_ASSERT_TRUE( hits[ i ].distance == refHits[ i ].distance );
                        }
                    }
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RayCastBatch executes identically on Float64 and Q32.32 worlds" )
        try
        {
            /* Float64 */
            {
                CPhysicsWorldSettings64 settings;
                CPhysicsWorld64 world( settings );
                // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
                TPhysicsShape64Ptr sphere( GUCEF_NEW CPhysicsSphereShape64( 0.5 ) );
                CPhysicsBody64 target;
                CPhysicsBodyDesc64 bd( PHYSICSBODYTYPE_STATIC );
                bd.m_initialTransform.position = MATH::CTVector3D< Float64 >( 5.0, 0.0, 0.0 );
                bd.AddCollider( CPhysicsColliderDesc64( sphere ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( target, bd ) );

                GEOMETRY::CTRay3D< Float64 > rays[ 4 ];
                SPhysicsRayHit< Float64, Float64 > hits[ 4 ];
                bool flags[ 4 ];
                for ( UInt32 i = 0; i < 4U; ++i )
                    rays[ i ] = GEOMETRY::CTRay3D< Float64 >( MATH::CTPoint3D< Float64 >( 0.0, static_cast< Float64 >( i ) * 2.0, 0.0 ), MATH::CTDirectionVector3D< Float64 >::FromNormalized( MATH::CTVector3D< Float64 >( 1.0, 0.0, 0.0 ) ) );
                world.GetQueries().RayCastBatch( rays, 4U, 20.0, SPhysicsQueryFilter::Default(), hits, flags );
                GUCEF_TESTFW_ASSERT_TRUE( flags[ 0 ] && !flags[ 1 ] && !flags[ 2 ] && !flags[ 3 ] );
            }

            /* Q32.32 */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef CTPhysicsKindTraits< TFix > TKind;
                CPhysicsWorldSettingsFixed settings;
                CPhysicsWorldFixed world( settings );
                // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
                TPhysicsShapeFixedPtr sphere( GUCEF_NEW CPhysicsSphereShapeFixed( TKind::FromFloat64( 0.5 ) ) );
                CPhysicsBodyFixed target;
                CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_STATIC );
                bd.m_initialTransform.position = MATH::CTVector3D< TFix >( TKind::FromFloat64( 5.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) );
                bd.AddCollider( CPhysicsColliderDescFixed( sphere ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( target, bd ) );

                GEOMETRY::CTRay3D< TFix > rays[ 2 ];
                SPhysicsRayHit< TFix, TFix > hits[ 2 ];
                bool flags[ 2 ];
                const MATH::CTDirectionVector3D< TFix > dirX = MATH::CTDirectionVector3D< TFix >::FromNormalized( MATH::CTVector3D< TFix >( TKind::FromFloat64( 1.0 ), TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 0.0 ) ) );
                rays[ 0 ] = GEOMETRY::CTRay3D< TFix >( MATH::CTPoint3D< TFix >(), dirX );
                rays[ 1 ] = GEOMETRY::CTRay3D< TFix >( MATH::CTPoint3D< TFix >( TKind::FromFloat64( 0.0 ), TKind::FromFloat64( 5.0 ), TKind::FromFloat64( 0.0 ) ), dirX );
                world.GetQueries().RayCastBatch( rays, 2U, TKind::FromFloat64( 20.0 ), SPhysicsQueryFilter::Default(), hits, flags );
                GUCEF_TESTFW_ASSERT_TRUE( flags[ 0 ] && !flags[ 1 ] );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
