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

#include "TestNarrowphase.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CNarrowphaseTestHelpers
{
    public:

    static TPhysicsShapePtr MakeBoxHull( Float32 hx, Float32 hy, Float32 hz )
    {
        GUCEF::vector< MATH::CTPoint3D< Float32 > > pts;
        pts.push_back( MATH::CTPoint3D< Float32 >( -hx, -hy, -hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >(  hx, -hy, -hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >(  hx,  hy, -hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >( -hx,  hy, -hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >( -hx, -hy,  hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >(  hx, -hy,  hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >(  hx,  hy,  hz ) );
        pts.push_back( MATH::CTPoint3D< Float32 >( -hx,  hy,  hz ) );

        CPhysicsShapeDesc desc = CPhysicsShapeDesc::ConvexHullPoints( pts );
        CPhysicsShapeCooker cooker;
        TPhysicsShapePtr out;
        cooker.Cook( desc, out );
        return out;
    }

    static TPhysicsShapePtr MakeFlatGridMesh( UInt32 cellsPerSide, Float32 cellSize )
    {
        const UInt32 vertsPerSide = cellsPerSide + 1U;
        GUCEF::vector< MATH::CTPoint3D< Float32 > > verts;
        GUCEF::vector< UInt32 > indices;
        verts.reserve( static_cast< size_t >( vertsPerSide ) * static_cast< size_t >( vertsPerSide ) );
        indices.reserve( static_cast< size_t >( cellsPerSide ) * static_cast< size_t >( cellsPerSide ) * 6U );

        for ( UInt32 z = 0; z < vertsPerSide; ++z )
        {
            for ( UInt32 x = 0; x < vertsPerSide; ++x )
            {
                verts.push_back( MATH::CTPoint3D< Float32 >(
                    static_cast< Float32 >( x ) * cellSize,
                    0.0f,
                    static_cast< Float32 >( z ) * cellSize ) );
            }
        }
        for ( UInt32 z = 0; z < cellsPerSide; ++z )
        {
            for ( UInt32 x = 0; x < cellsPerSide; ++x )
            {
                const UInt32 i00 = z * vertsPerSide + x;
                const UInt32 i10 = i00 + 1U;
                const UInt32 i01 = i00 + vertsPerSide;
                const UInt32 i11 = i01 + 1U;
                /* CCW facing +Y */
                indices.push_back( i00 ); indices.push_back( i01 ); indices.push_back( i11 );
                indices.push_back( i00 ); indices.push_back( i11 ); indices.push_back( i10 );
            }
        }

        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        CTPhysicsMeshShape< Float32 >* mesh = GUCEF_NEW CTPhysicsMeshShape< Float32 >( verts, indices );
        return TPhysicsShapePtr( mesh );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformNarrowphaseTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Narrowphase" );

    GUCEF_TESTFW_TESTCASE( "Dispatch table covers all convex, plane, compound, decorated, mesh and heightfield pairs" )
        try
        {
            // GUCEF_ALLOC_JUSTIFIED: EPA workspace allocated on heap to keep stack small
            GEOMETRY::CTEpa< Float32 >* epa = GUCEF_NEW GEOMETRY::CTEpa< Float32 >();

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CTPhysicsSphereShape< Float32 >( 1.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr capsule( GUCEF_NEW CTPhysicsCapsuleShape< Float32 >( 0.5f, 1.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CTPhysicsBoxShape< Float32 >( MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr cylinder( GUCEF_NEW CTPhysicsCylinderShape< Float32 >( 0.5f, 1.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr cone( GUCEF_NEW CTPhysicsConeShape< Float32 >( 0.5f, 1.5f ) );
            TPhysicsShapePtr hull = CNarrowphaseTestHelpers::MakeBoxHull( 0.8f, 0.8f, 0.8f );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CTPhysicsPlaneShape< Float32 >( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );

            /* Decorated sphere shifted by +1 along X */
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr decorated( GUCEF_NEW CTPhysicsDecoratedShape< Float32 >(
                sphere, MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ), MATH::CTQuaternion< Float32 >::Identity(), 1.0f ) );

            /* Compound & mutable compound */
            GUCEF::vector< CTPhysicsCompoundShape< Float32 >::SChild > children;
            children.push_back( CTPhysicsCompoundShape< Float32 >::SChild( sphere, MATH::CTTransform3D< Float32 >::Identity() ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr compound( GUCEF_NEW CTPhysicsCompoundShape< Float32 >( children ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr mutCompound( GUCEF_NEW CTPhysicsMutableCompoundShape< Float32 >( children ) );

            /* Heightfield flat at y = 0 */
            GUCEF::vector< Float32 > heights( 9U, 0.0f );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr hf( GUCEF_NEW CTPhysicsHeightFieldShape< Float32 >(
                heights, 3U, 3U, MATH::CTPoint3D< Float32 >( -2.0f, 0.0f, -2.0f ), 2.0f, 2.0f ) );

            TPhysicsShapePtr mesh = CNarrowphaseTestHelpers::MakeFlatGridMesh( 2U, 2.0f );

            const MATH::CTTransform3D< Float32 > overlapX(
                MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );
            const MATH::CTTransform3D< Float32 > onPlane(
                MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );

            GEOMETRY::CTContactManifold< Float32 > m;

            /* Unsupported concave-concave cells */
            GUCEF_TESTFW_ASSERT_FALSE( CTCollisionDispatchTable< Float32 >::CanCollideShapeTypes( PHYSICSSHAPE_MESH, PHYSICSSHAPE_MESH ) );
            GUCEF_TESTFW_ASSERT_FALSE( CTCollisionDispatchTable< Float32 >::CanCollideShapeTypes( PHYSICSSHAPE_MESH, PHYSICSSHAPE_HEIGHTFIELD ) );
            GUCEF_TESTFW_ASSERT_FALSE( CTCollisionDispatchTable< Float32 >::CanCollideShapeTypes( PHYSICSSHAPE_HEIGHTFIELD, PHYSICSSHAPE_HEIGHTFIELD ) );
            GUCEF_TESTFW_ASSERT_FALSE( CTCollisionDispatchTable< Float32 >::CanCollideShapeTypes( PHYSICSSHAPE_PLANE, PHYSICSSHAPE_PLANE ) );

            /* Sphere-Sphere */
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *sphere, *sphere, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount == 1U && m.normal.x > 0.99f && m.points[ 0 ].depth > 1.49f );

            /* Sphere-Capsule & Capsule-Capsule & Sphere-Box */
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *sphere, *capsule, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount >= 1U && m.normal.x > 0.9f );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *capsule, *capsule, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount >= 1U && m.normal.x > 0.9f );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *sphere, *box, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount >= 1U && m.points[ 0 ].depth > 0.0f );

            /* Box-Box returns 4 points */
            const MATH::CTTransform3D< Float32 > stackedBox(
                MATH::CTVector3D< Float32 >( 0.0f, 1.95f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *box, *box, stackedBox, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount == 4U && m.normal.y > 0.99f );

            /* GJK/EPA convex pairs */
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *cylinder, *cone, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *hull, *hull, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *box, *hull, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *cylinder, *sphere, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );

            /* Plane pairs */
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *sphere, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.normal.y > 0.99f );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *box, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount == 4U && m.normal.y > 0.99f );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *hull, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.pointCount == 4U && m.normal.y > 0.99f );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *capsule, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *cylinder, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *plane, *cone, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );

            /* Symmetric swapped ordering (sphere vs plane) */
            const MATH::CTTransform3D< Float32 > planeBelow(
                MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *sphere, *plane, planeBelow, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.normal.y < -0.99f );

            /* Decorated, Compound, MutableCompound */
            const MATH::CTTransform3D< Float32 > nearDecorated(
                MATH::CTVector3D< Float32 >( 1.5f, 0.0f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *decorated, *sphere, nearDecorated, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *compound, *sphere, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *mutCompound, *sphere, overlapX, 0.0f, GUCEF_NULL, *epa, false, m ) );

            /* Heightfield & Mesh vs Convex */
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *hf, *sphere, onPlane, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.normal.y > 0.99f );
            const MATH::CTTransform3D< Float32 > onMesh(
                MATH::CTVector3D< Float32 >( 2.0f, 0.5f, 2.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() );
            GUCEF_TESTFW_ASSERT_TRUE( CTCollisionDispatchTable< Float32 >::Collide( *mesh, *box, onMesh, 0.0f, GUCEF_NULL, *epa, false, m ) );
            GUCEF_TESTFW_ASSERT_TRUE( m.normal.y > 0.99f );

            // GUCEF_ALLOC_JUSTIFIED: release heap EPA workspace
            GUCEF_DELETE epa;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh internal edges produce no ghost normals when sliding a box across a 10x10 grid" )
        try
        {
            // GUCEF_ALLOC_JUSTIFIED: heap EPA workspace
            GEOMETRY::CTEpa< Float32 >* epa = GUCEF_NEW GEOMETRY::CTEpa< Float32 >();
            TPhysicsShapePtr mesh = CNarrowphaseTestHelpers::MakeFlatGridMesh( 10U, 1.0f );
            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CTPhysicsBoxShape< Float32 >( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );

            GEOMETRY::CTContactManifold< Float32 > m;
            UInt32 hitCount = 0;
            for ( UInt32 step = 0; step < 50U; ++step )
            {
                const Float32 x = 1.0f + static_cast< Float32 >( step ) * 0.16f;
                const Float32 z = 5.0f;
                const MATH::CTTransform3D< Float32 > boxXf(
                    MATH::CTVector3D< Float32 >( x, 0.35f, z ),
                    MATH::CTQuaternion< Float32 >::Identity(),
                    MATH::CTVector3D< Float32 >::One() );
                if ( CTCollisionDispatchTable< Float32 >::Collide( *mesh, *box, boxXf, 0.0f, GUCEF_NULL, *epa, false, m ) )
                {
                    ++hitCount;
                    GUCEF_TESTFW_ASSERT_TRUE( m.normal.y > 0.999f );
                }
            }
            GUCEF_TESTFW_ASSERT_TRUE( hitCount == 50U );

            // GUCEF_ALLOC_JUSTIFIED: release heap EPA workspace
            GUCEF_DELETE epa;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Large-world Float32/Float64 contact at 1e6 and fixed-point Q32.32 contact" )
        try
        {
            /* Large world: two overlapping spheres at (1e6, 0, 1e6) */
            CPhysicsWorldLarge largeWorld;
            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CTPhysicsSphereShape< Float32 >( 1.0f ) );
            CPhysicsColliderDesc colDesc( sphere );

            CPhysicsBodyLarge bodyA;
            CPhysicsBodyDescLarge descA( PHYSICSBODYTYPE_STATIC );
            descA.m_initialTransform.position = MATH::CTVector3D< Float64 >( 1000000.0, 0.0, 1000000.0 );
            descA.AddCollider( colDesc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == largeWorld.AddBody( bodyA, descA ) );

            CPhysicsBodyLarge bodyB;
            CPhysicsBodyDescLarge descB( PHYSICSBODYTYPE_DYNAMIC );
            descB.m_initialTransform.position = MATH::CTVector3D< Float64 >( 1000001.5, 0.0, 1000000.0 );
            descB.AddCollider( colDesc );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == largeWorld.AddBody( bodyB, descB ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == largeWorld.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( largeWorld.GetContactCache().GetTouchingCount() == 1U );
            const CContactCache::SContactRecord& c = largeWorld.GetContactCache().GetContacts()[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( c.manifold.m_normal.x > 0.999f );
            const Float32 pen = c.manifold.GetMaxPenetration();
            GUCEF_TESTFW_ASSERT_TRUE( pen > 0.499f && pen < 0.501f );

            /* Fixed-point Q32.32 world contact */
            CPhysicsWorldFixed fixedWorld;
            const MATH::TFixed32_32 one = MATH::CTNumericTraits< MATH::TFixed32_32 >::One();
            const MATH::TFixed32_32 half = one / MATH::CTNumericTraits< MATH::TFixed32_32 >::FromInt32( 2 );
            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapeFixedPtr fixedSphere( GUCEF_NEW CTPhysicsSphereShape< MATH::TFixed32_32 >( one ) );
            CPhysicsColliderDescFixed fixedCol( fixedSphere );

            CPhysicsBodyFixed fA;
            CPhysicsBodyDescFixed fDescA( PHYSICSBODYTYPE_STATIC );
            fDescA.AddCollider( fixedCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == fixedWorld.AddBody( fA, fDescA ) );

            CPhysicsBodyFixed fB;
            CPhysicsBodyDescFixed fDescB( PHYSICSBODYTYPE_DYNAMIC );
            fDescB.m_initialTransform.position = MATH::CTVector3D< MATH::TFixed32_32 >( one + half, MATH::CTNumericTraits< MATH::TFixed32_32 >::Zero(), MATH::CTNumericTraits< MATH::TFixed32_32 >::Zero() );
            fDescB.AddCollider( fixedCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == fixedWorld.AddBody( fB, fDescB ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == fixedWorld.Step( MATH::CTNumericTraits< MATH::TFixed32_32 >::Zero() ) );
            GUCEF_TESTFW_ASSERT_TRUE( fixedWorld.GetContactCache().GetTouchingCount() == 1U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
