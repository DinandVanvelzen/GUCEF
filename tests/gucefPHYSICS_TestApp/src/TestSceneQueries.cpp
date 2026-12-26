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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestSceneQueries.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

class CTestQueryExcludeCallback : public CTPhysicsQueryFilterCallback
{
    public:

    explicit CTestQueryExcludeCallback( UInt64 excludedUserId )
        : m_excludedUserId( excludedUserId )
    {
    }

    virtual bool ShouldAcceptCollider( const SPhysicsObjectId&,
                                       const SPhysicsObjectId&,
                                       UInt64 userId,
                                       UInt8,
                                       bool ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return userId != m_excludedUserId;
    }

    UInt64 m_excludedUserId;
};

class CTestBoundsVisitor
{
    public:

    CTestBoundsVisitor( void ) : m_count( 0U ) {}
    bool operator()( const SPhysicsOverlapHit& ) { ++m_count; return true; }
    UInt32 m_count;
};

class CTestConcurrentQueryBody : public CIPhysicsParallelExecutor::CBody
{
    public:

    CTestConcurrentQueryBody( const CPhysicsWorld& world,
                              const GEOMETRY::CTRay3D< Float32 >* rays,
                              UInt32 rayCount,
                              const SPhysicsRayHit< Float32, Float32 >* refHits,
                              const bool* refFlags,
                              UInt32* outMismatches )
        : m_world( world )
        , m_rays( rays )
        , m_rayCount( rayCount )
        , m_refHits( refHits )
        , m_refFlags( refFlags )
        , m_outMismatches( outMismatches )
    {
    }

    virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CPhysicsSceneQueries q = m_world.GetQueries();
        const SPhysicsQueryFilter f = SPhysicsQueryFilter::Default();
        UInt32 mismatches = 0U;
        for ( UInt32 i = 0; i < m_rayCount; ++i )
        {
            SPhysicsRayHit< Float32, Float32 > h;
            const bool ok = q.RayCast( m_rays[ i ], 100.0f, f, h );
            if ( ok != m_refFlags[ i ] )
                ++mismatches;
            else if ( ok && ( h.colliderId != m_refHits[ i ].colliderId || h.distance != m_refHits[ i ].distance ) )
                ++mismatches;
        }
        m_outMismatches[ chunkIndex ] = mismatches;
    }

    const CPhysicsWorld& m_world;
    const GEOMETRY::CTRay3D< Float32 >* m_rays;
    UInt32 m_rayCount;
    const SPhysicsRayHit< Float32, Float32 >* m_refHits;
    const bool* m_refFlags;
    UInt32* m_outMismatches;
};

void
PerformSceneQueriesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - SceneQueries" );

    GUCEF_TESTFW_TESTCASE( "RayCast, RayCastAny and RayCastAll across sphere, box, capsule, plane, mesh and compound" )
        try
        {
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CPhysicsSphereShape( 0.5f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr capsule( GUCEF_NEW CPhysicsCapsuleShape( 0.4f, 0.6f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( -1.0f, 0.0f, 0.0f ), -10.0f ) );

            GUCEF::vector< CPhysicsMeshShape::TPoint3 > verts;
            verts.push_back( CPhysicsMeshShape::TPoint3( 0.0f, -1.0f, -1.0f ) );
            verts.push_back( CPhysicsMeshShape::TPoint3( 0.0f,  1.0f, -1.0f ) );
            verts.push_back( CPhysicsMeshShape::TPoint3( 0.0f,  0.0f,  1.0f ) );
            GUCEF::vector< UInt32 > indices;
            indices.push_back( 0U ); indices.push_back( 2U ); indices.push_back( 1U );
            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr mesh( GUCEF_NEW CPhysicsMeshShape( verts, indices ) );

            GUCEF::vector< CPhysicsCompoundShape::SChild > children;
            children.push_back( CPhysicsCompoundShape::SChild( sphere, MATH::CTTransform3D< Float32 >( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTQuaternion< Float32 >::Identity(), MATH::CTVector3D< Float32 >::One() ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr compound( GUCEF_NEW CPhysicsCompoundShape( children ) );

            CPhysicsBody bSphere, bBox, bCap, bPlane, bMesh, bComp;
            CPhysicsBodyDesc d1( PHYSICSBODYTYPE_STATIC ); d1.m_userId = 1ULL; d1.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ); d1.AddCollider( CPhysicsColliderDesc( sphere ) );
            CPhysicsBodyDesc d2( PHYSICSBODYTYPE_STATIC ); d2.m_userId = 2ULL; d2.m_initialTransform.position = MATH::CTVector3D< Float32 >( 4.0f, 0.0f, 0.0f ); d2.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc d3( PHYSICSBODYTYPE_STATIC ); d3.m_userId = 3ULL; d3.m_initialTransform.position = MATH::CTVector3D< Float32 >( 6.0f, 0.0f, 0.0f ); d3.AddCollider( CPhysicsColliderDesc( capsule ) );
            CPhysicsBodyDesc d4( PHYSICSBODYTYPE_STATIC ); d4.m_userId = 4ULL; d4.m_initialTransform.position = MATH::CTVector3D< Float32 >( 8.0f, 0.0f, 0.0f ); d4.AddCollider( CPhysicsColliderDesc( mesh ) );
            CPhysicsBodyDesc d5( PHYSICSBODYTYPE_STATIC ); d5.m_userId = 5ULL; d5.m_initialTransform.position = MATH::CTVector3D< Float32 >( 9.0f, 0.0f, 0.0f ); d5.AddCollider( CPhysicsColliderDesc( compound ) );
            CPhysicsBodyDesc d6( PHYSICSBODYTYPE_STATIC ); d6.m_userId = 6ULL; d6.AddCollider( CPhysicsColliderDesc( plane ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bSphere, d1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bBox, d2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bCap, d3 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bMesh, d4 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bComp, d5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bPlane, d6 ) );

            const CPhysicsSceneQueries q = world.GetQueries();
            const GEOMETRY::CTRay3D< Float32 > ray( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ) ) );
            SPhysicsQueryFilter f = SPhysicsQueryFilter::Default();

            SPhysicsRayHit< Float32, Float32 > hit;
            GUCEF_TESTFW_ASSERT_TRUE( q.RayCastAny( ray, 20.0f, f ) );
            GUCEF_TESTFW_ASSERT_TRUE( q.RayCast( ray, 20.0f, f, hit ) );
            GUCEF_TESTFW_ASSERT_TRUE( hit.userId == 1ULL );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( hit.distance - 1.5f ) < 0.01f );
            GUCEF_TESTFW_ASSERT_TRUE( hit.normal.x < -0.95f );

            GUCEF::vector< SPhysicsRayHit< Float32, Float32 > > hits;
            const UInt32 count = q.RayCastAll( ray, 20.0f, f, hits );
            GUCEF_TESTFW_ASSERT_TRUE( count >= 5U );
            for ( UInt32 i = 1U; i < count; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( hits[ i - 1U ].distance <= hits[ i ].distance );

            /* Custom callback filter excluding userId 1 hits box at x=4.0 (face at 3.5) */
            CTestQueryExcludeCallback cb( 1ULL );
            f.callback = &cb;
            GUCEF_TESTFW_ASSERT_TRUE( q.RayCast( ray, 20.0f, f, hit ) );
            GUCEF_TESTFW_ASSERT_TRUE( hit.userId == 2ULL );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( hit.distance - 3.5f ) < 0.01f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShapeCast, Overlap, OverlapBounds, CollideShape, ClosestPoint, QueryBounds and filters" )
        try
        {
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CPhysicsSphereShape( 0.5f ) );

            CPhysicsBody wall, sensorBody;
            CPhysicsBodyDesc wd( PHYSICSBODYTYPE_STATIC );
            wd.m_userId = 10ULL;
            wd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
            CPhysicsColliderDesc wc( box );
            wc.m_filter.layer = 1U;
            wd.AddCollider( wc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( wall, wd ) );

            CPhysicsBodyDesc sd( PHYSICSBODYTYPE_STATIC );
            sd.m_userId = 20ULL;
            sd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f );
            CPhysicsColliderDesc sc( sphere );
            sc.m_flags |= PHYSICSCOLLIDER_SENSOR;
            sd.AddCollider( sc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( sensorBody, sd ) );

            const CPhysicsSceneQueries q = world.GetQueries();
            SPhysicsQueryFilter f = SPhysicsQueryFilter::Default();

            /* ShapeCast skips sensor by default and hits wall at x = 3.5 (center) */
            SPhysicsShapeCastHit< Float32, Float32 > castHit;
            const MATH::CTTransform3D< Float32 > startXf( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTQuaternion< Float32 >::Identity(), MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( q.ShapeCast( *sphere, startXf, MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ), f, castHit ) );
            GUCEF_TESTFW_ASSERT_TRUE( castHit.userId == 10ULL );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( castHit.distance - 3.5f ) < 0.05f );

            /* With INCLUDE_SENSORS it hits sensor first */
            SPhysicsQueryFilter sf = f;
            sf.flags |= PHYSICSQUERY_INCLUDE_SENSORS;
            GUCEF_TESTFW_ASSERT_TRUE( q.ShapeCast( *sphere, startXf, MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ), sf, castHit ) );
            GUCEF_TESTFW_ASSERT_TRUE( castHit.userId == 20ULL );

            /* Layer mask filtering */
            SPhysicsQueryFilter lf = f;
            lf.layerMask = ( static_cast< UInt64 >( 1 ) << 2 );
            GUCEF_TESTFW_ASSERT_FALSE( q.ShapeCast( *sphere, startXf, MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ), lf, castHit ) );

            /* Overlap & CollideShape */
            GUCEF::vector< SPhysicsOverlapHit > overlaps;
            const MATH::CTTransform3D< Float32 > touchXf( MATH::CTVector3D< Float32 >( 3.8f, 0.0f, 0.0f ), MATH::CTQuaternion< Float32 >::Identity(), MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( q.Overlap( *sphere, touchXf, f, overlaps ) == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( overlaps[ 0 ].userId == 10ULL );

            GUCEF::vector< SPhysicsCollideShapeHit< Float32, Float32 > > contacts;
            GUCEF_TESTFW_ASSERT_TRUE( q.CollideShape( *sphere, touchXf, 0.1f, f, contacts ) == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( contacts[ 0 ].penetrationDepth > 0.2f );
            GUCEF_TESTFW_ASSERT_TRUE( contacts[ 0 ].normal.x < -0.9f );

            /* ClosestPoint */
            SPhysicsRayHit< Float32, Float32 > cp;
            GUCEF_TESTFW_ASSERT_TRUE( q.ClosestPoint( MATH::CTPoint3D< Float32 >( 2.0f, 0.0f, 0.0f ), 5.0f, f, cp ) );
            GUCEF_TESTFW_ASSERT_TRUE( cp.userId == 10ULL );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( cp.distance - 2.0f ) < 0.01f );

            /* OverlapBounds & QueryBounds */
            const GEOMETRY::CTAxisAlignedBox3D< Float32 > boxQ( MATH::CTPoint3D< Float32 >( 0.0f, -2.0f, -2.0f ), MATH::CTPoint3D< Float32 >( 10.0f, 2.0f, 2.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( q.OverlapBounds( boxQ, sf, overlaps ) == 2U );
            CTestBoundsVisitor vis;
            q.QueryBounds( boxQ, f, vis );
            GUCEF_TESTFW_ASSERT_TRUE( vis.m_count == 1U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Concurrent const RayCast queries across 4 threads match serial reference identically" )
        try
        {
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CPhysicsSphereShape( 0.4f ) );
            CPhysicsBody bodies[ 16 ];
            for ( UInt32 i = 0; i < 16U; ++i )
            {
                CPhysicsBodyDesc bd( PHYSICSBODYTYPE_STATIC );
                bd.m_userId = static_cast< UInt64 >( i + 1U );
                bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( static_cast< Float32 >( ( i % 4U ) * 2U ), 0.0f, static_cast< Float32 >( ( i / 4U ) * 2U ) );
                bd.AddCollider( CPhysicsColliderDesc( sphere ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodies[ i ], bd ) );
            }

            const UInt32 rayCount = 64U;
            GEOMETRY::CTRay3D< Float32 > rays[ rayCount ];
            SPhysicsRayHit< Float32, Float32 > refHits[ rayCount ];
            bool refFlags[ rayCount ];
            const CPhysicsSceneQueries q = world.GetQueries();
            const SPhysicsQueryFilter f = SPhysicsQueryFilter::Default();
            for ( UInt32 i = 0; i < rayCount; ++i )
            {
                const Float32 z = static_cast< Float32 >( i % 16U ) * 0.5f;
                rays[ i ] = GEOMETRY::CTRay3D< Float32 >( MATH::CTPoint3D< Float32 >( -5.0f, 0.0f, z ), MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ) ) );
                refFlags[ i ] = q.RayCast( rays[ i ], 100.0f, f, refHits[ i ] );
            }

            UInt32 mismatches[ 4 ] = { 0U, 0U, 0U, 0U };
            CPhysicsTaskPoolExecutor exec( 4U );
            CTestConcurrentQueryBody body( world, rays, rayCount, refHits, refFlags, mismatches );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == exec.Run( body, 4U ) );
            for ( UInt32 i = 0; i < 4U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( mismatches[ i ] == 0U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
