/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_GEOMETRY_CTSATBOXES_H
#include "gucefGEOMETRY_CTSatBoxes.h"
#define GUCEF_GEOMETRY_CTSATBOXES_H
#endif /* GUCEF_GEOMETRY_CTSATBOXES_H ? */

#ifndef GUCEF_GEOMETRY_SEGMENTQUERIES_H
#include "gucefGEOMETRY_SegmentQueries.h"
#define GUCEF_GEOMETRY_SEGMENTQUERIES_H
#endif /* GUCEF_GEOMETRY_SEGMENTQUERIES_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLE3D_H
#include "gucefGEOMETRY_CTTriangle3D.h"
#define GUCEF_GEOMETRY_CTTRIANGLE3D_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLE3D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#include "gucefPHYSICS_CTPhysicsSphereShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#include "gucefPHYSICS_CTPhysicsCapsuleShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#include "gucefPHYSICS_CTPhysicsBoxShape.h"
#define GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#include "gucefPHYSICS_CTPhysicsCylinderShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#include "gucefPHYSICS_CTPhysicsConeShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#include "gucefPHYSICS_CTPhysicsConvexHullShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#include "gucefPHYSICS_CTPhysicsMeshShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#include "gucefPHYSICS_CTPhysicsHeightFieldShape.h"
#define GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#include "gucefPHYSICS_CTPhysicsPlaneShape.h"
#define GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsMutableCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#include "gucefPHYSICS_CTPhysicsDecoratedShape.h"
#define GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H ? */

#include "gucefPHYSICS_CollisionDispatchTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      SUPPORT ADAPTORS & HELPERS                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Unified value-type support adaptor wrapping any convex CTPhysicsShape< T >
 *  transformed by a similarity transform (position, rotation, uniform scale).
 *  Allocation-free and compatible with Float32, Float64 and TFixed32_32.
 */
template < typename T >
class CPhysicsShapeSupportAdaptor
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T > TTransform;

    const CTPhysicsShape< T >* m_shape;
    TPoint m_position;
    TQuat m_rotation;
    T m_uniformScale;
    T m_margin;
    TVector m_axisY;
    T m_halfHeight;
    T m_radius;

    CPhysicsShapeSupportAdaptor( void )
        : m_shape( GUCEF_NULL )
        , m_position()
        , m_rotation()
        , m_uniformScale( TTraits::One() )
        , m_margin( TTraits::Zero() )
        , m_axisY( TTraits::Zero(), TTraits::One(), TTraits::Zero() )
        , m_halfHeight( TTraits::Zero() )
        , m_radius( TTraits::Zero() )
    {
    }

    void Init( const CTPhysicsShape< T >& shape,
               const TPoint& pos,
               const TQuat& rot,
               const T& uniformScale = TTraits::One() )
    {
        m_shape = &shape;
        m_position = pos;
        m_rotation = rot;
        m_uniformScale = ( uniformScale > TTraits::Zero() ) ? uniformScale : TTraits::One();
        m_margin = shape.GetConvexRadius() * m_uniformScale;
        m_axisY = rot.Rotate( TVector( TTraits::Zero(), TTraits::One(), TTraits::Zero() ) );
        m_halfHeight = TTraits::Zero();
        m_radius = TTraits::Zero();

        switch ( shape.GetShapeType() )
        {
            case PHYSICSSHAPE_SPHERE:
            {
                const CTPhysicsSphereShape< T >& s = static_cast< const CTPhysicsSphereShape< T >& >( shape );
                m_margin = s.GetRadius() * m_uniformScale;
                break;
            }
            case PHYSICSSHAPE_CAPSULE:
            {
                const CTPhysicsCapsuleShape< T >& c = static_cast< const CTPhysicsCapsuleShape< T >& >( shape );
                m_halfHeight = c.GetHalfHeight() * m_uniformScale;
                m_margin = c.GetRadius() * m_uniformScale;
                break;
            }
            case PHYSICSSHAPE_CYLINDER:
            {
                const CTPhysicsCylinderShape< T >& c = static_cast< const CTPhysicsCylinderShape< T >& >( shape );
                m_halfHeight = c.GetHalfHeight() * m_uniformScale;
                m_radius = c.GetRadius() * m_uniformScale;
                break;
            }
            case PHYSICSSHAPE_CONE:
            {
                const CTPhysicsConeShape< T >& c = static_cast< const CTPhysicsConeShape< T >& >( shape );
                m_halfHeight = c.GetHeight() * TTraits::Half() * m_uniformScale;
                m_radius = c.GetRadius() * m_uniformScale;
                break;
            }
            default:
                break;
        }
    }

    TPoint GetAnyPoint( void ) const
    {
        return m_position;
    }

    T GetMargin( void ) const
    {
        return m_margin;
    }

    TPoint GetSupport( const TVector& direction ) const
    {
        const T zero = TTraits::Zero();
        const TVector localDir = m_rotation.Inverse().Rotate( direction );

        switch ( m_shape->GetShapeType() )
        {
            case PHYSICSSHAPE_SPHERE:
                return m_position;

            case PHYSICSSHAPE_CAPSULE:
            {
                const T s = ( direction.Dot( m_axisY ) >= zero ) ? m_halfHeight : -m_halfHeight;
                return m_position + m_axisY * s;
            }

            case PHYSICSSHAPE_BOX:
            {
                const CTPhysicsBoxShape< T >& b = static_cast< const CTPhysicsBoxShape< T >& >( *m_shape );
                const TVector& h = b.GetHalfExtents();
                const TVector localP(
                    ( localDir.x >= zero ? h.x : -h.x ) * m_uniformScale,
                    ( localDir.y >= zero ? h.y : -h.y ) * m_uniformScale,
                    ( localDir.z >= zero ? h.z : -h.z ) * m_uniformScale );
                return m_position + m_rotation.Rotate( localP );
            }

            case PHYSICSSHAPE_CYLINDER:
            {
                const T sy = ( localDir.y >= zero ) ? m_halfHeight : -m_halfHeight;
                const T xzSq = localDir.x * localDir.x + localDir.z * localDir.z;
                T lx = zero;
                T lz = zero;
                if ( xzSq > zero )
                {
                    const T invLen = TTraits::One() / TTraits::Sqrt( xzSq );
                    lx = localDir.x * invLen * m_radius;
                    lz = localDir.z * invLen * m_radius;
                }
                return m_position + m_rotation.Rotate( TVector( lx, sy, lz ) );
            }

            case PHYSICSSHAPE_CONE:
            {
                /* Apex at (0, +halfHeight, 0); base disk at y = -halfHeight with radius m_radius */
                const TVector apexLocal( zero, m_halfHeight, zero );
                const T apexDot = localDir.Dot( apexLocal );

                const T xzSq = localDir.x * localDir.x + localDir.z * localDir.z;
                T bx = zero;
                T bz = zero;
                if ( xzSq > zero )
                {
                    const T invLen = TTraits::One() / TTraits::Sqrt( xzSq );
                    bx = localDir.x * invLen * m_radius;
                    bz = localDir.z * invLen * m_radius;
                }
                const TVector baseLocal( bx, -m_halfHeight, bz );
                const T baseDot = localDir.Dot( baseLocal );
                return m_position + m_rotation.Rotate( ( apexDot >= baseDot ) ? apexLocal : baseLocal );
            }

            case PHYSICSSHAPE_CONVEX_HULL:
            {
                const CTPhysicsConvexHullShape< T >& hull = static_cast< const CTPhysicsConvexHullShape< T >& >( *m_shape );
                const GUCEF::vector< TPoint >& verts = hull.GetVertices();
                if ( verts.empty() )
                    return m_position;

                UInt32 best = 0;
                T bestDot = localDir.x * verts[ 0 ].x + localDir.y * verts[ 0 ].y + localDir.z * verts[ 0 ].z;
                for ( size_t i = 1; i < verts.size(); ++i )
                {
                    const T d = localDir.x * verts[ i ].x + localDir.y * verts[ i ].y + localDir.z * verts[ i ].z;
                    if ( d > bestDot )
                    {
                        bestDot = d;
                        best = static_cast< UInt32 >( i );
                    }
                }
                const TVector localP(
                    verts[ best ].x * m_uniformScale,
                    verts[ best ].y * m_uniformScale,
                    verts[ best ].z * m_uniformScale );
                return m_position + m_rotation.Rotate( localP );
            }

            default:
                return m_position;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Support mapping for a single triangle (margin = 0) */
template < typename T >
class CTriangleSupportAdaptor
{
    public:

    typedef T TValue;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;

    TPoint m_v[ 3 ];

    CTriangleSupportAdaptor( const TPoint& v0, const TPoint& v1, const TPoint& v2 )
    {
        m_v[ 0 ] = v0;
        m_v[ 1 ] = v1;
        m_v[ 2 ] = v2;
    }

    TPoint GetAnyPoint( void ) const { return m_v[ 0 ]; }
    T GetMargin( void ) const { return MATH::CTNumericTraits< T >::Zero(); }

    TPoint GetSupport( const TVector& direction ) const
    {
        const T d0 = direction.x * m_v[ 0 ].x + direction.y * m_v[ 0 ].y + direction.z * m_v[ 0 ].z;
        const T d1 = direction.x * m_v[ 1 ].x + direction.y * m_v[ 1 ].y + direction.z * m_v[ 1 ].z;
        const T d2 = direction.x * m_v[ 2 ].x + direction.y * m_v[ 2 ].y + direction.z * m_v[ 2 ].z;
        if ( d1 > d0 && d1 >= d2 )
            return m_v[ 1 ];
        if ( d2 > d0 && d2 > d1 )
            return m_v[ 2 ];
        return m_v[ 0 ];
    }
};

/*-------------------------------------------------------------------------*/

/** Static helper routines for CTCollisionDispatchTable (avoids anonymous namespaces) */
template < typename T >
class CCollisionDispatchHelpers
{
    public:

    typedef MATH::CTNumericTraits< T > TTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T > TTransform;
    typedef GEOMETRY::CTAxisAlignedBox3D< T > TAabb;
    typedef GEOMETRY::CTOrientedBox3D< T > TObb;
    typedef GEOMETRY::CTContactManifold< T > TManifold;
    typedef GEOMETRY::CTGeometryTolerance< T > TTolerance;
    typedef GEOMETRY::SGjkCache< T > TGjkCache;
    typedef GEOMETRY::CTEpa< T > TEpa;

    static T ClampNonNegative( const T& v )
    {
        return ( v > TTraits::Zero() ) ? v : TTraits::Zero();
    }

    static T ExtractUniformScale( const TTransform& xf )
    {
        const T sx = TTraits::Abs( xf.scale.x );
        return ( sx > TTraits::Zero() ) ? sx : TTraits::One();
    }

    static TPoint Origin( void )
    {
        return TPoint( TTraits::Zero(), TTraits::Zero(), TTraits::Zero() );
    }

    static TPoint ToPoint( const TVector& v )
    {
        return TPoint( v.x, v.y, v.z );
    }

    static TVector ToVector( const TPoint& p )
    {
        return TVector( p.x, p.y, p.z );
    }

    static TTransform MakeRelativeTransform( const TTransform& childXf, const TTransform& baseXf )
    {
        return TTransform::Combine( childXf, baseXf );
    }

    static TAabb TransformAabb( const TAabb& localBounds, const TTransform& xf )
    {
        if ( localBounds.IsEmpty() )
            return TAabb();
        const T half = TTraits::Half();
        const TPoint c(
            ( localBounds.min.x + localBounds.max.x ) * half,
            ( localBounds.min.y + localBounds.max.y ) * half,
            ( localBounds.min.z + localBounds.max.z ) * half );
        const TVector e(
            ( localBounds.max.x - localBounds.min.x ) * half * TTraits::Abs( xf.scale.x ),
            ( localBounds.max.y - localBounds.min.y ) * half * TTraits::Abs( xf.scale.y ),
            ( localBounds.max.z - localBounds.min.z ) * half * TTraits::Abs( xf.scale.z ) );
        const TPoint wc = xf.TransformPoint( c );
        const MATH::CTMatrix3D< T > rot = MATH::CTMatrix3D< T >::FromQuaternion( xf.rotation );
        const TVector we(
            TTraits::Abs( rot( 0, 0 ) ) * e.x + TTraits::Abs( rot( 0, 1 ) ) * e.y + TTraits::Abs( rot( 0, 2 ) ) * e.z,
            TTraits::Abs( rot( 1, 0 ) ) * e.x + TTraits::Abs( rot( 1, 1 ) ) * e.y + TTraits::Abs( rot( 1, 2 ) ) * e.z,
            TTraits::Abs( rot( 2, 0 ) ) * e.x + TTraits::Abs( rot( 2, 1 ) ) * e.y + TTraits::Abs( rot( 2, 2 ) ) * e.z );
        return TAabb( wc - we, wc + we );
    }

    static TAabb ExpandAabb( const TAabb& box, const T& margin )
    {
        if ( box.IsEmpty() || margin <= TTraits::Zero() )
            return box;
        const TVector m( margin, margin, margin );
        return TAabb( box.min - m, box.max + m );
    }

    static bool AabbsOverlap( const TAabb& a, const TAabb& b )
    {
        if ( a.IsEmpty() || b.IsEmpty() )
            return false;
        return a.min.x <= b.max.x && a.max.x >= b.min.x
            && a.min.y <= b.max.y && a.max.y >= b.min.y
            && a.min.z <= b.max.z && a.max.z >= b.min.z;
    }

    static TVector FallbackNormalFromDelta( const TVector& delta )
    {
        TVector n;
        if ( delta.TryNormalize( n, TTolerance().angular ) )
            return n;
        return TVector( TTraits::Zero(), TTraits::One(), TTraits::Zero() );
    }

    static void TransformManifold( TManifold& m, const TTransform& xf )
    {
        m.normal = xf.rotation.Rotate( m.normal );
        for ( UInt32 i = 0; i < m.pointCount; ++i )
        {
            m.points[ i ].pointOnA = xf.TransformPoint( m.points[ i ].pointOnA );
            m.points[ i ].pointOnB = xf.TransformPoint( m.points[ i ].pointOnB );
        }
    }

    static void MergeManifoldInto( TManifold& dst, const TManifold& src, UInt32 featurePrefix )
    {
        if ( 0 == src.pointCount )
            return;

        if ( 0 == dst.pointCount )
        {
            dst.normal = src.normal;
            dst.status = src.status;
        }
        else
        {
            const T srcMax = src.GetMaxDepth();
            const T dstMax = dst.GetMaxDepth();
            if ( srcMax > dstMax )
                dst.normal = src.normal;
        }

        for ( UInt32 i = 0; i < src.pointCount; ++i )
        {
            GEOMETRY::SContactPoint< T > cp = src.points[ i ];
            cp.featureId = featurePrefix | ( cp.featureId & 0x0000FFFFU );
            if ( dst.pointCount < static_cast< UInt32 >( TManifold::MaxPoints ) )
            {
                dst.points[ dst.pointCount++ ] = cp;
            }
            else
            {
                /* Replace shallowest point if strictly deeper */
                UInt32 shallowest = 0;
                for ( UInt32 k = 1; k < dst.pointCount; ++k )
                {
                    if ( dst.points[ k ].depth < dst.points[ shallowest ].depth )
                        shallowest = k;
                }
                if ( cp.depth > dst.points[ shallowest ].depth )
                    dst.points[ shallowest ] = cp;
            }
        }
    }

    template < typename TA, typename TB >
    static bool CollideSupports( const TA& supA,
                                 const TB& supB,
                                 const T& specDist,
                                 TGjkCache* gjkCache,
                                 TEpa& epaWorkspace,
                                 bool sensorOnly,
                                 TManifold& outManifold )
    {
        outManifold.Clear();
        const TTolerance tol;
        const T zero = TTraits::Zero();
        const T maxSep = ClampNonNegative( specDist );

        GEOMETRY::SGjkResult< T > gjk;
        GEOMETRY::CTGjk< T >::ComputeDistance( supA, supB, tol, gjkCache, gjk );
        outManifold.status = gjk.status;

        if ( sensorOnly )
            return gjk.overlapping;

        if ( !gjk.coresOverlapping )
        {
            const T depth = -gjk.distance; /* <= 0 if separated, >= 0 if margin overlaps */
            if ( -depth > maxSep && !gjk.overlapping )
                return false;

            TVector normal = gjk.normal;
            if ( normal.GetSquaredLength() <= tol.angular * tol.angular )
            {
                normal = FallbackNormalFromDelta( supB.GetAnyPoint() - supA.GetAnyPoint() );
            }
            outManifold.normal = normal;
            outManifold.AddPoint( gjk.pointOnA, gjk.pointOnB, depth, 0x1001U );
            return gjk.overlapping || depth >= zero;
        }

        /* Cores overlap: run EPA in caller's workspace and add margins */
        GEOMETRY::SEpaResult< T > epa;
        GEOMETRY::CTEpa< T >::Penetration( supA, supB, gjk.simplex, tol, epaWorkspace, epa );
        outManifold.status = epa.status;

        TVector normal = epa.normal;
        if ( normal.GetSquaredLength() <= tol.angular * tol.angular )
            normal = FallbackNormalFromDelta( supB.GetAnyPoint() - supA.GetAnyPoint() );

        const T marginA = supA.GetMargin();
        const T marginB = supB.GetMargin();
        const T totalDepth = epa.depth + marginA + marginB;
        const TPoint pOnA = epa.pointOnA + normal * marginA;
        const TPoint pOnB = epa.pointOnB - normal * marginB;

        outManifold.normal = normal;
        outManifold.AddPoint( pOnA, pOnB, totalDepth, 0x1002U );
        return true;
    }

    static bool UnwrapDecorated( const CTPhysicsShape< T >*& ioShape,
                                 TTransform& ioTransform,
                                 UInt32 maxDepth )
    {
        UInt32 depth = 0;
        while ( GUCEF_NULL != ioShape && PHYSICSSHAPE_DECORATED == ioShape->GetShapeType() && depth < maxDepth )
        {
            const CTPhysicsDecoratedShape< T >& dec = static_cast< const CTPhysicsDecoratedShape< T >& >( *ioShape );
            if ( dec.GetInnerShape().IsNULL() )
                return false;
            ioTransform = TTransform::Combine( ioTransform, dec.GetLocalTransform() );
            ioShape = dec.GetInnerShape().GetPointerAlways();
            ++depth;
        }
        return ( GUCEF_NULL != ioShape && PHYSICSSHAPE_DECORATED != ioShape->GetShapeType() );
    }

    static bool CollideSphereWithTriangle( const TPoint& sphereCentre,
                                           const T& sphereRadius,
                                           const TPoint& v0,
                                           const TPoint& v1,
                                           const TPoint& v2,
                                           const T& specDist,
                                           UInt32 triIndex,
                                           UInt8 activeEdgeFlags,
                                           TManifold& outManifold )
    {
        outManifold.Clear();
        const TTolerance tol;
        const T zero = TTraits::Zero();
        const T maxSep = ClampNonNegative( specDist );

        const GEOMETRY::CTTriangle3D< T > tri( v0, v1, v2 );
        const TPoint closest = tri.ClosestPoint( sphereCentre );
        const TVector diff = sphereCentre - closest;
        const T distSq = diff.GetSquaredLength();
        const T reach = sphereRadius + maxSep;
        if ( distSq > reach * reach )
            return false;

        TVector triNormal;
        const bool hasTriNormal = ( v1 - v0 ).Cross( v2 - v0 ).TryNormalize( triNormal, tol.angular );

        T dist = zero;
        TVector normal = hasTriNormal ? triNormal : TVector( zero, TTraits::One(), zero );
        if ( distSq > tol.absolute * tol.absolute )
        {
            dist = TTraits::Sqrt( distSq );
            normal = diff * ( TTraits::One() / dist );
            /* Backface flip if sphere center is behind the triangle plane */
            if ( hasTriNormal && normal.Dot( triNormal ) < zero )
                normal = triNormal;
        }

        /* Active-edge normal filtering: snap near-edge contact normal to face normal when edge is inactive */
        if ( hasTriNormal && activeEdgeFlags != 0x07U )
        {
            const T edgeEps = TKindTraits::FromFloat64( 0.01 );
            const T edgeEpsSq = edgeEps * edgeEps;
            const bool nearE0 = ( ( closest - GEOMETRY::CTSegment3D< T >( v0, v1 ).ClosestPoint( closest ) ).GetSquaredLength() <= edgeEpsSq );
            const bool nearE1 = ( ( closest - GEOMETRY::CTSegment3D< T >( v1, v2 ).ClosestPoint( closest ) ).GetSquaredLength() <= edgeEpsSq );
            const bool nearE2 = ( ( closest - GEOMETRY::CTSegment3D< T >( v2, v0 ).ClosestPoint( closest ) ).GetSquaredLength() <= edgeEpsSq );
            const bool inactiveHit = ( nearE0 && 0 == ( activeEdgeFlags & 0x01U ) )
                                  || ( nearE1 && 0 == ( activeEdgeFlags & 0x02U ) )
                                  || ( nearE2 && 0 == ( activeEdgeFlags & 0x04U ) );
            if ( inactiveHit )
            {
                const T cosLimit = TKindTraits::FromFloat64( 0.999 );
                if ( normal.Dot( triNormal ) < cosLimit )
                    normal = triNormal;
            }
        }

        const T depth = sphereRadius - ( sphereCentre - closest ).Dot( normal );
        if ( -depth > maxSep )
            return false;

        const TPoint onB = sphereCentre - normal * sphereRadius;
        outManifold.normal = normal; /* A is mesh/heightfield, B is sphere */
        outManifold.AddPoint( closest, onB, depth, ( triIndex << 8 ) | 0x01U );
        return depth >= zero;
    }

    static bool CollideTriangleWithConvex( const TPoint& v0,
                                           const TPoint& v1,
                                           const TPoint& v2,
                                           const CTPhysicsShape< T >& convexShape,
                                           const TTransform& convexInMesh,
                                           const T& specDist,
                                           TEpa& epaWorkspace,
                                           bool sensorOnly,
                                           UInt32 triIndex,
                                           UInt8 activeEdgeFlags,
                                           TManifold& outManifold )
    {
        if ( PHYSICSSHAPE_SPHERE == convexShape.GetShapeType() )
        {
            const CTPhysicsSphereShape< T >& sphere = static_cast< const CTPhysicsSphereShape< T >& >( convexShape );
            const T scale = ExtractUniformScale( convexInMesh );
            const bool hit = CollideSphereWithTriangle(
                ToPoint( convexInMesh.position ), sphere.GetRadius() * scale,
                v0, v1, v2, specDist, triIndex, activeEdgeFlags, outManifold );
            return sensorOnly ? hit : hit;
        }

        const CTriangleSupportAdaptor< T > triSup( v0, v1, v2 );
        CPhysicsShapeSupportAdaptor< T > convSup;
        convSup.Init( convexShape, ToPoint( convexInMesh.position ), convexInMesh.rotation, ExtractUniformScale( convexInMesh ) );

        const bool hit = CollideSupports( triSup, convSup, specDist, GUCEF_NULL, epaWorkspace, sensorOnly, outManifold );
        if ( sensorOnly )
            return hit;
        if ( 0 == outManifold.pointCount )
            return false;

        const TTolerance tol;
        TVector triNormal;
        if ( ( v1 - v0 ).Cross( v2 - v0 ).TryNormalize( triNormal, tol.angular ) )
        {
            /* Active-edge filtering: suppress ghost horizontal normals along shared internal edges */
            const T cosLimit = TKindTraits::FromFloat64( 0.999 );
            const T dotN = outManifold.normal.Dot( triNormal );
            if ( dotN > TTraits::Zero() && dotN < cosLimit )
            {
                const TPoint pA = outManifold.points[ 0 ].pointOnA;
                const T edgeEps = TKindTraits::FromFloat64( 0.02 );
                const T edgeEpsSq = edgeEps * edgeEps;
                const bool nearE0 = ( ( pA - GEOMETRY::CTSegment3D< T >( v0, v1 ).ClosestPoint( pA ) ).GetSquaredLength() <= edgeEpsSq );
                const bool nearE1 = ( ( pA - GEOMETRY::CTSegment3D< T >( v1, v2 ).ClosestPoint( pA ) ).GetSquaredLength() <= edgeEpsSq );
                const bool nearE2 = ( ( pA - GEOMETRY::CTSegment3D< T >( v2, v0 ).ClosestPoint( pA ) ).GetSquaredLength() <= edgeEpsSq );
                const bool onInactiveEdge = ( nearE0 && 0 == ( activeEdgeFlags & 0x01U ) )
                                         || ( nearE1 && 0 == ( activeEdgeFlags & 0x02U ) )
                                         || ( nearE2 && 0 == ( activeEdgeFlags & 0x04U ) );
                if ( onInactiveEdge )
                {
                    outManifold.normal = triNormal;
                    for ( UInt32 i = 0; i < outManifold.pointCount; ++i )
                    {
                        const T newDepth = ( outManifold.points[ i ].pointOnA - outManifold.points[ i ].pointOnB ).Dot( triNormal );
                        outManifold.points[ i ].depth = newDepth;
                    }
                }
            }
            /* Also ensure normal doesn't point into the back of a flat surface when convex center is above */
            else if ( dotN < TTraits::Zero() && ( convSup.m_position - v0 ).Dot( triNormal ) >= TTraits::Zero() )
            {
                outManifold.normal = triNormal;
                for ( UInt32 i = 0; i < outManifold.pointCount; ++i )
                {
                    const T newDepth = ( outManifold.points[ i ].pointOnA - outManifold.points[ i ].pointOnB ).Dot( triNormal );
                    outManifold.points[ i ].depth = newDepth;
                }
            }
        }

        const T maxSep = ClampNonNegative( specDist );
        bool anyTouching = false;
        for ( UInt32 i = 0; i < outManifold.pointCount; ++i )
        {
            outManifold.points[ i ].featureId = ( triIndex << 8 ) | ( outManifold.points[ i ].featureId & 0xFFU );
            if ( outManifold.points[ i ].depth >= TTraits::Zero() )
                anyTouching = true;
            else if ( -outManifold.points[ i ].depth > maxSep )
                return false;
        }
        return anyTouching;
    }

    static bool CollideBoxWithPlane( const CTPhysicsBoxShape< T >& box,
                                     const TTransform& boxInPlane,
                                     const CTPhysicsPlaneShape< T >& plane,
                                     const T& specDist,
                                     TManifold& outManifold )
    {
        outManifold.Clear();
        const TVector& n = plane.GetNormal();
        const T d = plane.GetOffset();
        const T maxSep = ClampNonNegative( specDist );
        const T scale = ExtractUniformScale( boxInPlane );
        const TVector h = box.GetHalfExtents() * scale;

        UInt32 touching = 0;
        for ( UInt32 c = 0; c < 8U; ++c )
        {
            const TVector localCorner(
                ( 0 != ( c & 1U ) ) ? h.x : -h.x,
                ( 0 != ( c & 2U ) ) ? h.y : -h.y,
                ( 0 != ( c & 4U ) ) ? h.z : -h.z );
            const TPoint pB = ToPoint( boxInPlane.position ) + boxInPlane.rotation.Rotate( localCorner );
            const T signedDist = n.x * pB.x + n.y * pB.y + n.z * pB.z - d;
            if ( signedDist <= maxSep )
            {
                const T depth = -signedDist;
                const TPoint pA = pB - n * signedDist;
                outManifold.AddPoint( pA, pB, depth, 0x2000U | c );
                if ( depth >= TTraits::Zero() )
                    ++touching;
            }
        }
        if ( outManifold.pointCount > 0 )
        {
            outManifold.normal = n; /* A = plane, B = box */
            if ( outManifold.pointCount > 4U )
                outManifold.Reduce( 4U );
        }
        return touching > 0;
    }

    static bool CollideHullWithPlane( const CTPhysicsConvexHullShape< T >& hull,
                                      const TTransform& hullInPlane,
                                      const CTPhysicsPlaneShape< T >& plane,
                                      const T& specDist,
                                      TManifold& outManifold )
    {
        outManifold.Clear();
        const GUCEF::vector< TPoint >& verts = hull.GetVertices();
        if ( verts.empty() )
            return false;

        const TVector& n = plane.GetNormal();
        const T d = plane.GetOffset();
        const T maxSep = ClampNonNegative( specDist );
        const T scale = ExtractUniformScale( hullInPlane );
        const T margin = hull.GetConvexRadius() * scale;

        UInt32 touching = 0;
        TManifold allPts;
        allPts.normal = n;
        for ( size_t i = 0; i < verts.size(); ++i )
        {
            const TVector scaled( verts[ i ].x * scale, verts[ i ].y * scale, verts[ i ].z * scale );
            const TPoint pCore = ToPoint( hullInPlane.position ) + hullInPlane.rotation.Rotate( scaled );
            const T signedDist = ( n.x * pCore.x + n.y * pCore.y + n.z * pCore.z - d ) - margin;
            if ( signedDist <= maxSep )
            {
                const T depth = -signedDist;
                const TPoint pB = pCore - n * margin;
                const TPoint pA = pB - n * signedDist;
                if ( allPts.pointCount < static_cast< UInt32 >( TManifold::MaxPoints ) )
                {
                    allPts.AddPoint( pA, pB, depth, 0x3000U | static_cast< UInt32 >( i & 0x0FFFU ) );
                }
                else
                {
                    UInt32 shallowest = 0;
                    for ( UInt32 k = 1; k < allPts.pointCount; ++k )
                    {
                        if ( allPts.points[ k ].depth < allPts.points[ shallowest ].depth )
                            shallowest = k;
                    }
                    if ( depth > allPts.points[ shallowest ].depth )
                    {
                        allPts.points[ shallowest ].pointOnA = pA;
                        allPts.points[ shallowest ].pointOnB = pB;
                        allPts.points[ shallowest ].depth = depth;
                        allPts.points[ shallowest ].featureId = 0x3000U | static_cast< UInt32 >( i & 0x0FFFU );
                    }
                }
                if ( depth >= TTraits::Zero() )
                    ++touching;
            }
        }
        if ( allPts.pointCount > 4U )
            allPts.Reduce( 4U );
        outManifold = allPts;
        return touching > 0;
    }

    static bool CollidePlaneWithConvex( const CTPhysicsPlaneShape< T >& plane,
                                        const CTPhysicsShape< T >& convexShape,
                                        const TTransform& convexInPlane,
                                        const T& specDist,
                                        bool sensorOnly,
                                        TManifold& outManifold )
    {
        outManifold.Clear();
        const TVector& n = plane.GetNormal();
        const T d = plane.GetOffset();
        const T maxSep = ClampNonNegative( specDist );
        const T scale = ExtractUniformScale( convexInPlane );

        if ( PHYSICSSHAPE_BOX == convexShape.GetShapeType() && !sensorOnly )
            return CollideBoxWithPlane( static_cast< const CTPhysicsBoxShape< T >& >( convexShape ), convexInPlane, plane, specDist, outManifold );

        if ( PHYSICSSHAPE_CONVEX_HULL == convexShape.GetShapeType() && !sensorOnly )
            return CollideHullWithPlane( static_cast< const CTPhysicsConvexHullShape< T >& >( convexShape ), convexInPlane, plane, specDist, outManifold );

        if ( PHYSICSSHAPE_SPHERE == convexShape.GetShapeType() )
        {
            const CTPhysicsSphereShape< T >& s = static_cast< const CTPhysicsSphereShape< T >& >( convexShape );
            const T r = s.GetRadius() * scale;
            const TPoint c = ToPoint( convexInPlane.position );
            const T signedDist = ( n.x * c.x + n.y * c.y + n.z * c.z - d ) - r;
            if ( signedDist > maxSep )
                return false;
            if ( sensorOnly )
                return signedDist <= TTraits::Zero();
            const TPoint pB = c - n * r;
            const TPoint pA = pB - n * signedDist;
            outManifold.normal = n;
            outManifold.AddPoint( pA, pB, -signedDist, 0x2100U );
            return signedDist <= TTraits::Zero();
        }

        if ( PHYSICSSHAPE_CAPSULE == convexShape.GetShapeType() )
        {
            const CTPhysicsCapsuleShape< T >& cap = static_cast< const CTPhysicsCapsuleShape< T >& >( convexShape );
            const T r = cap.GetRadius() * scale;
            const T hh = cap.GetHalfHeight() * scale;
            const TVector axis = convexInPlane.rotation.Rotate( TVector( TTraits::Zero(), TTraits::One(), TTraits::Zero() ) );
            const TPoint c = ToPoint( convexInPlane.position );
            const TPoint ends[ 2 ] = { c - axis * hh, c + axis * hh };
            UInt32 touching = 0;
            for ( UInt32 e = 0; e < 2U; ++e )
            {
                const T signedDist = ( n.x * ends[ e ].x + n.y * ends[ e ].y + n.z * ends[ e ].z - d ) - r;
                if ( signedDist <= maxSep )
                {
                    if ( !sensorOnly )
                    {
                        const TPoint pB = ends[ e ] - n * r;
                        const TPoint pA = pB - n * signedDist;
                        outManifold.AddPoint( pA, pB, -signedDist, 0x2200U | e );
                    }
                    if ( signedDist <= TTraits::Zero() )
                        ++touching;
                }
            }
            if ( !sensorOnly && outManifold.pointCount > 0 )
                outManifold.normal = n;
            return touching > 0;
        }

        /* Generic convex (Cylinder, Cone, or sensor query): support along -planeNormal */
        CPhysicsShapeSupportAdaptor< T > sup;
        sup.Init( convexShape, ToPoint( convexInPlane.position ), convexInPlane.rotation, scale );
        const TPoint pCore = sup.GetSupport( -n );
        const T margin = sup.GetMargin();
        const TPoint pB = pCore - n * margin;
        const T signedDist = n.x * pB.x + n.y * pB.y + n.z * pB.z - d;
        if ( signedDist > maxSep )
            return false;
        if ( sensorOnly )
            return signedDist <= TTraits::Zero();
        const TPoint pA = pB - n * signedDist;
        outManifold.normal = n;
        outManifold.AddPoint( pA, pB, -signedDist, 0x2300U );
        return signedDist <= TTraits::Zero();
    }

    template < typename TCompoundShape >
    static bool CollideCompound( const TCompoundShape& compound,
                                 const CTPhysicsShape< T >& other,
                                 const TTransform& otherInCompound,
                                 const T& specDist,
                                 TGjkCache* gjkCache,
                                 TEpa& epaWorkspace,
                                 bool sensorOnly,
                                 TManifold& outManifold,
                                 UInt32 depth )
    {
        outManifold.Clear();
        const GUCEF::vector< typename TCompoundShape::SChild >& children = compound.GetChildren();
        const GUCEF::vector< typename TCompoundShape::SBvhNode >& nodes = compound.GetBvhNodes();
        const GUCEF::vector< UInt32 >& prims = compound.GetBvhPrimitives();
        if ( children.empty() || nodes.empty() )
            return false;

        const T maxSep = ClampNonNegative( specDist );
        const TAabb queryBox = ExpandAabb( TransformAabb( other.GetLocalBounds(), otherInCompound ), maxSep );

        UInt32 stack[ 64 ];
        UInt32 stackTop = 0;
        stack[ stackTop++ ] = 0U;

        bool anyTouching = false;
        while ( stackTop > 0 )
        {
            const UInt32 nodeIdx = stack[ --stackTop ];
            const typename TCompoundShape::SBvhNode& node = nodes[ nodeIdx ];
            if ( !AabbsOverlap( node.bounds, queryBox ) )
                continue;

            if ( node.count > 0 )
            {
                for ( UInt32 k = 0; k < node.count; ++k )
                {
                    const UInt32 childIdx = prims[ node.offset + k ];
                    const typename TCompoundShape::SChild& child = children[ childIdx ];
                    if ( child.shape.IsNULL() )
                        continue;

                    const TTransform otherInChild = TTransform::Combine( child.localTransform.Inverse(), otherInCompound );
                    TManifold childManifold;
                    const bool hit = CTCollisionDispatchTable< T >::Collide(
                        *child.shape, other, otherInChild, specDist,
                        ( 1U == children.size() ) ? gjkCache : GUCEF_NULL,
                        epaWorkspace, sensorOnly, childManifold, depth + 1U );

                    if ( hit )
                    {
                        anyTouching = true;
                        if ( sensorOnly )
                            return true;
                    }
                    if ( !sensorOnly && childManifold.pointCount > 0 )
                    {
                        TransformManifold( childManifold, child.localTransform );
                        MergeManifoldInto( outManifold, childManifold, ( childIdx << 16 ) );
                    }
                }
            }
            else
            {
                if ( stackTop + 2U <= 64U )
                {
                    stack[ stackTop++ ] = node.offset;
                    stack[ stackTop++ ] = nodeIdx + 1U;
                }
            }
        }

        if ( !sensorOnly && outManifold.pointCount > 4U )
            outManifold.Reduce( 4U );
        return anyTouching;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      DISPATCH HANDLERS                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideUnsupported( const CTPhysicsShape< T >&, const CTPhysicsShape< T >&, const TTransform3&, const T&, TGjkCache*, TEpa&, bool, TManifold& out, UInt32 )
{
    out.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideSwapped( const CTPhysicsShape< T >& a,
                                               const CTPhysicsShape< T >& b,
                                               const TTransform3& bInA,
                                               const T& spec,
                                               TGjkCache* cache,
                                               TEpa& epa,
                                               bool sensorOnly,
                                               TManifold& out,
                                               UInt32 depth )
{
    if ( depth >= static_cast< UInt32 >( MaxRecursionDepth ) )
    {
        out.Clear();
        return false;
    }
    const TTransform3 aInB = bInA.Inverse();
    const bool hit = Collide( b, a, aInB, spec, cache, epa, sensorOnly, out, depth + 1U );
    if ( !sensorOnly && out.pointCount > 0 )
    {
        CCollisionDispatchHelpers< T >::TransformManifold( out, bInA );
        out.Flip();
    }
    return hit;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideSphereSphere( const CTPhysicsShape< T >& a,
                                                    const CTPhysicsShape< T >& b,
                                                    const TTransform3& bInA,
                                                    const T& spec,
                                                    TGjkCache*,
                                                    TEpa&,
                                                    bool sensorOnly,
                                                    TManifold& out,
                                                    UInt32 )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;

    out.Clear();
    const CTPhysicsSphereShape< T >& sa = static_cast< const CTPhysicsSphereShape< T >& >( a );
    const CTPhysicsSphereShape< T >& sb = static_cast< const CTPhysicsSphereShape< T >& >( b );

    const T rA = sa.GetRadius();
    const T rB = sb.GetRadius() * CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA );
    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );
    const TVector delta = bInA.position;
    const T distSq = delta.GetSquaredLength();
    const T reach = rA + rB + maxSep;
    if ( distSq > reach * reach )
        return false;

    const T sumR = rA + rB;
    const bool touching = ( distSq <= sumR * sumR );
    if ( sensorOnly )
        return touching;

    TVector normal( TTraits::Zero(), TTraits::One(), TTraits::Zero() );
    T dist = TTraits::Zero();
    const GEOMETRY::CTGeometryTolerance< T > tol;
    if ( distSq > tol.absolute * tol.absolute )
    {
        dist = TTraits::Sqrt( distSq );
        normal = delta * ( TTraits::One() / dist );
    }

    const T depth = sumR - dist;
    const TPoint onA = CCollisionDispatchHelpers< T >::Origin() + normal * rA;
    const TPoint onB = CCollisionDispatchHelpers< T >::ToPoint( bInA.position ) - normal * rB;
    out.normal = normal;
    out.AddPoint( onA, onB, depth, 0x0101U );
    return touching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideSphereCapsule( const CTPhysicsShape< T >& a,
                                                     const CTPhysicsShape< T >& b,
                                                     const TTransform3& bInA,
                                                     const T& spec,
                                                     TGjkCache*,
                                                     TEpa&,
                                                     bool sensorOnly,
                                                     TManifold& out,
                                                     UInt32 )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;

    out.Clear();
    const CTPhysicsSphereShape< T >& sa = static_cast< const CTPhysicsSphereShape< T >& >( a );
    const CTPhysicsCapsuleShape< T >& cb = static_cast< const CTPhysicsCapsuleShape< T >& >( b );

    const T scaleB = CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA );
    const T rA = sa.GetRadius();
    const T rB = cb.GetRadius() * scaleB;
    const T hhB = cb.GetHalfHeight() * scaleB;
    const TVector axisB = bInA.rotation.Rotate( TVector( TTraits::Zero(), TTraits::One(), TTraits::Zero() ) );
    const TPoint centerB = CCollisionDispatchHelpers< T >::ToPoint( bInA.position );
    const GEOMETRY::CTSegment3D< T > segB( centerB - axisB * hhB, centerB + axisB * hhB );

    const TPoint origin = CCollisionDispatchHelpers< T >::Origin();
    const TPoint pB = segB.ClosestPoint( origin );
    const TVector delta = pB - origin;
    const T distSq = delta.GetSquaredLength();
    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );
    const T reach = rA + rB + maxSep;
    if ( distSq > reach * reach )
        return false;

    const T sumR = rA + rB;
    const bool touching = ( distSq <= sumR * sumR );
    if ( sensorOnly )
        return touching;

    TVector normal = CCollisionDispatchHelpers< T >::FallbackNormalFromDelta( delta );
    const T dist = ( distSq > TTraits::Zero() ) ? TTraits::Sqrt( distSq ) : TTraits::Zero();
    const T depth = sumR - dist;
    out.normal = normal;
    out.AddPoint( origin + normal * rA, pB - normal * rB, depth, 0x0102U );
    return touching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideCapsuleCapsule( const CTPhysicsShape< T >& a,
                                                      const CTPhysicsShape< T >& b,
                                                      const TTransform3& bInA,
                                                      const T& spec,
                                                      TGjkCache*,
                                                      TEpa&,
                                                      bool sensorOnly,
                                                      TManifold& out,
                                                      UInt32 )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;

    out.Clear();
    const CTPhysicsCapsuleShape< T >& ca = static_cast< const CTPhysicsCapsuleShape< T >& >( a );
    const CTPhysicsCapsuleShape< T >& cb = static_cast< const CTPhysicsCapsuleShape< T >& >( b );

    const T scaleB = CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA );
    const T rA = ca.GetRadius();
    const T hhA = ca.GetHalfHeight();
    const T rB = cb.GetRadius() * scaleB;
    const T hhB = cb.GetHalfHeight() * scaleB;

    const TVector up( TTraits::Zero(), TTraits::One(), TTraits::Zero() );
    const GEOMETRY::CTSegment3D< T > segA( TPoint( TTraits::Zero(), -hhA, TTraits::Zero() ), TPoint( TTraits::Zero(), hhA, TTraits::Zero() ) );
    const TVector axisB = bInA.rotation.Rotate( up );
    const TPoint cB = CCollisionDispatchHelpers< T >::ToPoint( bInA.position );
    const GEOMETRY::CTSegment3D< T > segB( cB - axisB * hhB, cB + axisB * hhB );

    TPoint pA, pB;
    GEOMETRY::ClosestPoints( segA, segB, pA, pB );
    const TVector delta = pB - pA;
    const T distSq = delta.GetSquaredLength();
    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );
    const T reach = rA + rB + maxSep;
    if ( distSq > reach * reach )
        return false;

    const T sumR = rA + rB;
    const bool touching = ( distSq <= sumR * sumR );
    if ( sensorOnly )
        return touching;

    const TVector normal = CCollisionDispatchHelpers< T >::FallbackNormalFromDelta( delta );
    const T dist = ( distSq > TTraits::Zero() ) ? TTraits::Sqrt( distSq ) : TTraits::Zero();
    const T depth = sumR - dist;
    out.normal = normal;
    out.AddPoint( pA + normal * rA, pB - normal * rB, depth, 0x0202U );
    return touching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideSphereBox( const CTPhysicsShape< T >& a,
                                                 const CTPhysicsShape< T >& b,
                                                 const TTransform3& bInA,
                                                 const T& spec,
                                                 TGjkCache*,
                                                 TEpa&,
                                                 bool sensorOnly,
                                                 TManifold& out,
                                                 UInt32 )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;

    out.Clear();
    const CTPhysicsSphereShape< T >& sa = static_cast< const CTPhysicsSphereShape< T >& >( a );
    const CTPhysicsBoxShape< T >& bb = static_cast< const CTPhysicsBoxShape< T >& >( b );

    const T scaleB = CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA );
    const T r = sa.GetRadius();
    const TVector h = bb.GetHalfExtents() * scaleB;
    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );

    /* Transform sphere center (origin) into box B's local space */
    const TVector localS = bInA.rotation.Inverse().Rotate( -bInA.position );
    const TVector clamped(
        ( localS.x < -h.x ) ? -h.x : ( ( localS.x > h.x ) ? h.x : localS.x ),
        ( localS.y < -h.y ) ? -h.y : ( ( localS.y > h.y ) ? h.y : localS.y ),
        ( localS.z < -h.z ) ? -h.z : ( ( localS.z > h.z ) ? h.z : localS.z ) );

    const TVector localDiff = clamped - localS;
    const T distSq = localDiff.GetSquaredLength();
    const T reach = r + maxSep;
    if ( distSq > reach * reach )
        return false;

    const bool touching = ( distSq <= r * r );
    if ( sensorOnly )
        return touching;

    const GEOMETRY::CTGeometryTolerance< T > tol;
    if ( distSq > tol.absolute * tol.absolute )
    {
        const T dist = TTraits::Sqrt( distSq );
        const TVector localNormal = localDiff * ( TTraits::One() / dist ); /* from sphere toward box */
        const TVector normal = bInA.rotation.Rotate( localNormal );
        const TPoint pB = CCollisionDispatchHelpers< T >::ToPoint( bInA.position ) + bInA.rotation.Rotate( clamped );
        const TPoint pA = CCollisionDispatchHelpers< T >::Origin() + normal * r;
        out.normal = normal;
        out.AddPoint( pA, pB, r - dist, 0x0103U );
    }
    else
    {
        /* Sphere center inside box: push out along nearest face */
        const T dx = h.x - TTraits::Abs( localS.x );
        const T dy = h.y - TTraits::Abs( localS.y );
        const T dz = h.z - TTraits::Abs( localS.z );
        TVector localOut;
        TVector localFacePt = localS;
        T faceDist = dx;
        if ( dx <= dy && dx <= dz )
        {
            const T s = ( localS.x >= TTraits::Zero() ) ? TTraits::One() : -TTraits::One();
            localOut = TVector( -s, TTraits::Zero(), TTraits::Zero() );
            localFacePt.x = s * h.x;
            faceDist = dx;
        }
        else if ( dy <= dz )
        {
            const T s = ( localS.y >= TTraits::Zero() ) ? TTraits::One() : -TTraits::One();
            localOut = TVector( TTraits::Zero(), -s, TTraits::Zero() );
            localFacePt.y = s * h.y;
            faceDist = dy;
        }
        else
        {
            const T s = ( localS.z >= TTraits::Zero() ) ? TTraits::One() : -TTraits::One();
            localOut = TVector( TTraits::Zero(), TTraits::Zero(), -s );
            localFacePt.z = s * h.z;
            faceDist = dz;
        }
        const TVector normal = bInA.rotation.Rotate( localOut );
        const TPoint pB = CCollisionDispatchHelpers< T >::ToPoint( bInA.position ) + bInA.rotation.Rotate( localFacePt );
        const TPoint pA = CCollisionDispatchHelpers< T >::Origin() + normal * r;
        out.normal = normal;
        out.AddPoint( pA, pB, r + faceDist, 0x0104U );
    }
    return touching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideBoxBox( const CTPhysicsShape< T >& a,
                                              const CTPhysicsShape< T >& b,
                                              const TTransform3& bInA,
                                              const T& spec,
                                              TGjkCache*,
                                              TEpa&,
                                              bool sensorOnly,
                                              TManifold& out,
                                              UInt32 )
{
    const CTPhysicsBoxShape< T >& ba = static_cast< const CTPhysicsBoxShape< T >& >( a );
    const CTPhysicsBoxShape< T >& bb = static_cast< const CTPhysicsBoxShape< T >& >( b );

    const T scaleB = CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA );
    const GEOMETRY::CTOrientedBox3D< T > obbA(
        CCollisionDispatchHelpers< T >::Origin(),
        MATH::CTQuaternion< T >::Identity(),
        ba.GetHalfExtents() );
    const GEOMETRY::CTOrientedBox3D< T > obbB(
        CCollisionDispatchHelpers< T >::ToPoint( bInA.position ),
        bInA.rotation,
        bb.GetHalfExtents() * scaleB );

    const GEOMETRY::CTGeometryTolerance< T > tol;
    if ( sensorOnly )
    {
        GEOMETRY::SSatBoxesResult< T > res;
        return GEOMETRY::CTSatBoxes< T >::Test( obbA, obbB, tol, res );
    }

    return GEOMETRY::CTSatBoxes< T >::ComputeContact(
        obbA, obbB, tol,
        CCollisionDispatchHelpers< T >::ClampNonNegative( spec ),
        4U, out );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideConvexConvex( const CTPhysicsShape< T >& a,
                                                    const CTPhysicsShape< T >& b,
                                                    const TTransform3& bInA,
                                                    const T& spec,
                                                    TGjkCache* cache,
                                                    TEpa& epa,
                                                    bool sensorOnly,
                                                    TManifold& out,
                                                    UInt32 )
{
    CPhysicsShapeSupportAdaptor< T > supA;
    CPhysicsShapeSupportAdaptor< T > supB;
    supA.Init( a, CCollisionDispatchHelpers< T >::Origin(), MATH::CTQuaternion< T >::Identity(), MATH::CTNumericTraits< T >::One() );
    supB.Init( b, CCollisionDispatchHelpers< T >::ToPoint( bInA.position ), bInA.rotation, CCollisionDispatchHelpers< T >::ExtractUniformScale( bInA ) );
    return CCollisionDispatchHelpers< T >::CollideSupports( supA, supB, spec, cache, epa, sensorOnly, out );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideConvexPlane( const CTPhysicsShape< T >& a,
                                                   const CTPhysicsShape< T >& b,
                                                   const TTransform3& bInA,
                                                   const T& spec,
                                                   TGjkCache*,
                                                   TEpa&,
                                                   bool sensorOnly,
                                                   TManifold& out,
                                                   UInt32 )
{
    /* Compute Plane (B) vs Convex (A) in B's frame, then map back and flip so normal is A->B */
    const CTPhysicsPlaneShape< T >& plane = static_cast< const CTPhysicsPlaneShape< T >& >( b );
    const TTransform3 aInB = bInA.Inverse();
    const bool hit = CCollisionDispatchHelpers< T >::CollidePlaneWithConvex( plane, a, aInB, spec, sensorOnly, out );
    if ( !sensorOnly && out.pointCount > 0 )
    {
        CCollisionDispatchHelpers< T >::TransformManifold( out, bInA );
        out.Flip();
    }
    return hit;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideMeshConvex( const CTPhysicsShape< T >& a,
                                                  const CTPhysicsShape< T >& b,
                                                  const TTransform3& bInA,
                                                  const T& spec,
                                                  TGjkCache*,
                                                  TEpa& epa,
                                                  bool sensorOnly,
                                                  TManifold& out,
                                                  UInt32 )
{
    out.Clear();
    const CTPhysicsMeshShape< T >& mesh = static_cast< const CTPhysicsMeshShape< T >& >( a );
    const GUCEF::vector< typename CTPhysicsMeshShape< T >::SBvhNode >& nodes = mesh.GetBvhNodes();
    const GUCEF::vector< UInt32 >& prims = mesh.GetBvhPrimitives();
    const GUCEF::vector< MATH::CTPoint3D< T > >& verts = mesh.GetVertices();
    const GUCEF::vector< UInt32 >& indices = mesh.GetIndices();
    if ( nodes.empty() || prims.empty() || indices.size() < 3U )
        return false;

    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );
    const GEOMETRY::CTAxisAlignedBox3D< T > queryBox =
        CCollisionDispatchHelpers< T >::ExpandAabb( CCollisionDispatchHelpers< T >::TransformAabb( b.GetLocalBounds(), bInA ), maxSep );

    UInt32 stack[ 64 ];
    UInt32 stackTop = 0;
    stack[ stackTop++ ] = 0U;

    bool anyTouching = false;
    while ( stackTop > 0 )
    {
        const UInt32 nodeIdx = stack[ --stackTop ];
        const typename CTPhysicsMeshShape< T >::SBvhNode& node = nodes[ nodeIdx ];
        if ( !CCollisionDispatchHelpers< T >::AabbsOverlap( node.bounds, queryBox ) )
            continue;

        if ( node.count > 0 )
        {
            for ( UInt32 k = 0; k < node.count; ++k )
            {
                const UInt32 triIdx = prims[ node.offset + k ];
                const size_t base = static_cast< size_t >( triIdx ) * 3U;
                if ( base + 2U >= indices.size() )
                    continue;
                TManifold triManifold;
                const bool hit = CCollisionDispatchHelpers< T >::CollideTriangleWithConvex(
                    verts[ indices[ base ] ], verts[ indices[ base + 1U ] ], verts[ indices[ base + 2U ] ],
                    b, bInA, spec, epa, sensorOnly, triIdx, mesh.GetTriangleActiveEdgeFlags( triIdx ), triManifold );
                if ( hit )
                {
                    anyTouching = true;
                    if ( sensorOnly )
                        return true;
                }
                if ( !sensorOnly && triManifold.pointCount > 0 )
                    CCollisionDispatchHelpers< T >::MergeManifoldInto( out, triManifold, 0U );
            }
        }
        else
        {
            if ( stackTop + 2U <= 64U )
            {
                stack[ stackTop++ ] = node.offset;
                stack[ stackTop++ ] = nodeIdx + 1U;
            }
        }
    }

    if ( !sensorOnly && out.pointCount > 4U )
        out.Reduce( 4U );
    return anyTouching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideHeightFieldConvex( const CTPhysicsShape< T >& a,
                                                         const CTPhysicsShape< T >& b,
                                                         const TTransform3& bInA,
                                                         const T& spec,
                                                         TGjkCache*,
                                                         TEpa& epa,
                                                         bool sensorOnly,
                                                         TManifold& out,
                                                         UInt32 )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;

    out.Clear();
    const CTPhysicsHeightFieldShape< T >& hf = static_cast< const CTPhysicsHeightFieldShape< T >& >( a );
    const UInt32 w = hf.GetWidth();
    const UInt32 d = hf.GetDepth();
    const GUCEF::vector< T >& heights = hf.GetHeights();
    if ( w < 2U || d < 2U || heights.size() < static_cast< size_t >( w ) * static_cast< size_t >( d ) )
        return false;

    const T maxSep = CCollisionDispatchHelpers< T >::ClampNonNegative( spec );
    const GEOMETRY::CTAxisAlignedBox3D< T > queryBox =
        CCollisionDispatchHelpers< T >::ExpandAabb( CCollisionDispatchHelpers< T >::TransformAabb( b.GetLocalBounds(), bInA ), maxSep );

    if ( !CCollisionDispatchHelpers< T >::AabbsOverlap( hf.GetLocalBounds(), queryBox ) )
        return false;

    const TPoint& org = hf.GetOrigin();
    const T cx = hf.GetCellSizeX();
    const T cz = hf.GetCellSizeZ();
    if ( cx <= TTraits::Zero() || cz <= TTraits::Zero() )
        return false;

    const Float64 fMinX = CTPhysicsKindTraits< T >::ToFloat64( ( queryBox.min.x - org.x ) / cx );
    const Float64 fMaxX = CTPhysicsKindTraits< T >::ToFloat64( ( queryBox.max.x - org.x ) / cx );
    const Float64 fMinZ = CTPhysicsKindTraits< T >::ToFloat64( ( queryBox.min.z - org.z ) / cz );
    const Float64 fMaxZ = CTPhysicsKindTraits< T >::ToFloat64( ( queryBox.max.z - org.z ) / cz );

    const Int32 iMaxCell = static_cast< Int32 >( w - 2U );
    const Int32 jMaxCell = static_cast< Int32 >( d - 2U );

    Int32 i0 = static_cast< Int32 >( fMinX );
    Int32 i1 = static_cast< Int32 >( fMaxX );
    Int32 j0 = static_cast< Int32 >( fMinZ );
    Int32 j1 = static_cast< Int32 >( fMaxZ );

    if ( i0 < 0 ) i0 = 0;
    if ( j0 < 0 ) j0 = 0;
    if ( i1 > iMaxCell ) i1 = iMaxCell;
    if ( j1 > jMaxCell ) j1 = jMaxCell;

    bool anyTouching = false;
    for ( Int32 j = j0; j <= j1; ++j )
    {
        for ( Int32 i = i0; i <= i1; ++i )
        {
            const UInt32 ui = static_cast< UInt32 >( i );
            const UInt32 uj = static_cast< UInt32 >( j );
            const T x0 = org.x + TTraits::FromInt32( i ) * cx;
            const T x1 = org.x + TTraits::FromInt32( i + 1 ) * cx;
            const T z0 = org.z + TTraits::FromInt32( j ) * cz;
            const T z1 = org.z + TTraits::FromInt32( j + 1 ) * cz;

            const TPoint p00( x0, org.y + heights[ uj * w + ui ], z0 );
            const TPoint p01( x0, org.y + heights[ ( uj + 1U ) * w + ui ], z1 );
            const TPoint p11( x1, org.y + heights[ ( uj + 1U ) * w + ( ui + 1U ) ], z1 );
            const TPoint p10( x1, org.y + heights[ uj * w + ( ui + 1U ) ], z0 );

            const UInt32 tri0 = 2U * ( uj * ( w - 1U ) + ui );
            const UInt32 tri1 = tri0 + 1U;

            TManifold m0;
            if ( CCollisionDispatchHelpers< T >::CollideTriangleWithConvex( p00, p01, p11, b, bInA, spec, epa, sensorOnly, tri0, hf.GetTriangleActiveEdgeFlags( tri0 ), m0 ) )
            {
                anyTouching = true;
                if ( sensorOnly )
                    return true;
            }
            if ( !sensorOnly && m0.pointCount > 0 )
                CCollisionDispatchHelpers< T >::MergeManifoldInto( out, m0, 0U );

            TManifold m1;
            if ( CCollisionDispatchHelpers< T >::CollideTriangleWithConvex( p00, p11, p10, b, bInA, spec, epa, sensorOnly, tri1, hf.GetTriangleActiveEdgeFlags( tri1 ), m1 ) )
            {
                anyTouching = true;
                if ( sensorOnly )
                    return true;
            }
            if ( !sensorOnly && m1.pointCount > 0 )
                CCollisionDispatchHelpers< T >::MergeManifoldInto( out, m1, 0U );
        }
    }

    if ( !sensorOnly && out.pointCount > 4U )
        out.Reduce( 4U );
    return anyTouching;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideCompoundAny( const CTPhysicsShape< T >& a,
                                                   const CTPhysicsShape< T >& b,
                                                   const TTransform3& bInA,
                                                   const T& spec,
                                                   TGjkCache* cache,
                                                   TEpa& epa,
                                                   bool sensorOnly,
                                                   TManifold& out,
                                                   UInt32 depth )
{
    if ( depth >= static_cast< UInt32 >( MaxRecursionDepth ) )
    {
        out.Clear();
        return false;
    }
    return CCollisionDispatchHelpers< T >::CollideCompound(
        static_cast< const CTPhysicsCompoundShape< T >& >( a ),
        b, bInA, spec, cache, epa, sensorOnly, out, depth );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideMutableCompoundAny( const CTPhysicsShape< T >& a,
                                                          const CTPhysicsShape< T >& b,
                                                          const TTransform3& bInA,
                                                          const T& spec,
                                                          TGjkCache* cache,
                                                          TEpa& epa,
                                                          bool sensorOnly,
                                                          TManifold& out,
                                                          UInt32 depth )
{
    if ( depth >= static_cast< UInt32 >( MaxRecursionDepth ) )
    {
        out.Clear();
        return false;
    }
    return CCollisionDispatchHelpers< T >::CollideCompound(
        static_cast< const CTPhysicsMutableCompoundShape< T >& >( a ),
        b, bInA, spec, cache, epa, sensorOnly, out, depth );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CollideDecoratedAny( const CTPhysicsShape< T >& a,
                                                    const CTPhysicsShape< T >& b,
                                                    const TTransform3& bInA,
                                                    const T& spec,
                                                    TGjkCache* cache,
                                                    TEpa& epa,
                                                    bool sensorOnly,
                                                    TManifold& out,
                                                    UInt32 depth )
{
    out.Clear();
    if ( depth >= static_cast< UInt32 >( MaxRecursionDepth ) )
        return false;

    const CTPhysicsShape< T >* innerA = &a;
    TTransform3 innerAToA = TTransform3::Identity();
    if ( !CCollisionDispatchHelpers< T >::UnwrapDecorated( innerA, innerAToA, static_cast< UInt32 >( MaxRecursionDepth ) - depth ) )
        return false;

    const TTransform3 bInInnerA = TTransform3::Combine( innerAToA.Inverse(), bInA );
    const bool hit = Collide( *innerA, b, bInInnerA, spec, cache, epa, sensorOnly, out, depth + 1U );
    if ( !sensorOnly && out.pointCount > 0 )
        CCollisionDispatchHelpers< T >::TransformManifold( out, innerAToA );
    return hit;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      DISPATCH TABLE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_PHYSICS_DISPATCH_ROW_UNSUPPORTED \
    { CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideUnsupported }

template < typename T >
const typename CTCollisionDispatchTable< T >::TCollideFn
CTCollisionDispatchTable< T >::s_table[ PHYSICSSHAPE_COUNT ][ PHYSICSSHAPE_COUNT ] =
{
    /* UNKNOWN */
    GUCEF_PHYSICS_DISPATCH_ROW_UNSUPPORTED,
    /* SPHERE */
    { CollideUnsupported, CollideSphereSphere, CollideSphereCapsule, CollideSphereBox, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* CAPSULE */
    { CollideUnsupported, CollideSwapped, CollideCapsuleCapsule, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* BOX */
    { CollideUnsupported, CollideSwapped, CollideConvexConvex, CollideBoxBox, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* CYLINDER */
    { CollideUnsupported, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* CONE */
    { CollideUnsupported, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* CONVEX_HULL */
    { CollideUnsupported, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideConvexConvex, CollideSwapped, CollideSwapped, CollideConvexPlane, CollideSwapped, CollideSwapped, CollideSwapped },
    /* MESH */
    { CollideUnsupported, CollideMeshConvex, CollideMeshConvex, CollideMeshConvex, CollideMeshConvex, CollideMeshConvex, CollideMeshConvex, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideSwapped, CollideSwapped, CollideSwapped },
    /* HEIGHTFIELD */
    { CollideUnsupported, CollideHeightFieldConvex, CollideHeightFieldConvex, CollideHeightFieldConvex, CollideHeightFieldConvex, CollideHeightFieldConvex, CollideHeightFieldConvex, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideSwapped, CollideSwapped, CollideSwapped },
    /* PLANE */
    { CollideUnsupported, CollideSwapped, CollideSwapped, CollideSwapped, CollideSwapped, CollideSwapped, CollideSwapped, CollideUnsupported, CollideUnsupported, CollideUnsupported, CollideSwapped, CollideSwapped, CollideSwapped },
    /* COMPOUND */
    { CollideUnsupported, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny, CollideCompoundAny },
    /* MUTABLE_COMPOUND */
    { CollideUnsupported, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny, CollideMutableCompoundAny },
    /* DECORATED */
    { CollideUnsupported, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny, CollideDecoratedAny }
};

#undef GUCEF_PHYSICS_DISPATCH_ROW_UNSUPPORTED

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::CanCollideShapeTypes( TPhysicsShapeType a, TPhysicsShapeType b )
{
    const Int32 ia = static_cast< Int32 >( a );
    const Int32 ib = static_cast< Int32 >( b );
    if ( ia <= 0 || ia >= static_cast< Int32 >( PHYSICSSHAPE_COUNT ) )
        return false;
    if ( ib <= 0 || ib >= static_cast< Int32 >( PHYSICSSHAPE_COUNT ) )
        return false;
    return s_table[ ia ][ ib ] != CollideUnsupported;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::IsConvexShapeType( TPhysicsShapeType type )
{
    return type == PHYSICSSHAPE_SPHERE
        || type == PHYSICSSHAPE_CAPSULE
        || type == PHYSICSSHAPE_BOX
        || type == PHYSICSSHAPE_CYLINDER
        || type == PHYSICSSHAPE_CONE
        || type == PHYSICSSHAPE_CONVEX_HULL;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::ComputeTimeOfImpact( const CTPhysicsShape< T >& shapeA,
                                                    const GEOMETRY::CTMotion3D< T >& motionA,
                                                    const T& uniformScaleA,
                                                    const CTPhysicsShape< T >& shapeB,
                                                    const GEOMETRY::CTMotion3D< T >& motionB,
                                                    const T& uniformScaleB,
                                                    const T& targetDistance,
                                                    GEOMETRY::TTimeOfImpactState& outState,
                                                    T& outToi,
                                                    MATH::CTVector3D< T >& outOutwardNormalA,
                                                    MATH::CTPoint3D< T >& outPointOnB,
                                                    UInt32 recursionDepth )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef GEOMETRY::CTMotion3D< T > TMotion;
    typedef GEOMETRY::CTAxisAlignedBox3D< T > TAabb;

    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    outState = GEOMETRY::TOISTATE_SEPARATED;
    outToi = one;
    outOutwardNormalA = TVector();
    outPointOnB = TPoint();

    if ( recursionDepth >= static_cast< UInt32 >( MaxRecursionDepth ) )
        return false;

    const TPhysicsShapeType typeA = shapeA.GetShapeType();
    const TPhysicsShapeType typeB = shapeB.GetShapeType();

    /* 1. Unwrap decorated shape A */
    if ( PHYSICSSHAPE_DECORATED == typeA )
    {
        const CTPhysicsShape< T >* innerA = &shapeA;
        TTransform3 innerToA = TTransform3::Identity();
        if ( !CCollisionDispatchHelpers< T >::UnwrapDecorated( innerA, innerToA, static_cast< UInt32 >( MaxRecursionDepth ) - recursionDepth ) )
            return false;
        const TPoint p0 = motionA.startPosition + motionA.startRotation.Rotate( innerToA.position );
        const TQuat q0 = ( motionA.startRotation * innerToA.rotation ).Normalized();
        const TPoint p1 = motionA.GetPosition( one ) + motionA.GetRotation( one ).Rotate( innerToA.position );
        const TQuat q1 = ( motionA.GetRotation( one ) * innerToA.rotation ).Normalized();
        const TMotion childMotionA = TMotion::FromPlacements( p0, q0, p1, q1 );
        const T childScaleA = uniformScaleA * CCollisionDispatchHelpers< T >::ExtractUniformScale( innerToA );
        return ComputeTimeOfImpact( *innerA, childMotionA, childScaleA, shapeB, motionB, uniformScaleB, targetDistance, outState, outToi, outOutwardNormalA, outPointOnB, recursionDepth + 1U );
    }

    /* 2. Unwrap decorated shape B */
    if ( PHYSICSSHAPE_DECORATED == typeB )
    {
        const CTPhysicsShape< T >* innerB = &shapeB;
        TTransform3 innerToB = TTransform3::Identity();
        if ( !CCollisionDispatchHelpers< T >::UnwrapDecorated( innerB, innerToB, static_cast< UInt32 >( MaxRecursionDepth ) - recursionDepth ) )
            return false;
        const TPoint p0 = motionB.startPosition + motionB.startRotation.Rotate( innerToB.position );
        const TQuat q0 = ( motionB.startRotation * innerToB.rotation ).Normalized();
        const TPoint p1 = motionB.GetPosition( one ) + motionB.GetRotation( one ).Rotate( innerToB.position );
        const TQuat q1 = ( motionB.GetRotation( one ) * innerToB.rotation ).Normalized();
        const TMotion childMotionB = TMotion::FromPlacements( p0, q0, p1, q1 );
        const T childScaleB = uniformScaleB * CCollisionDispatchHelpers< T >::ExtractUniformScale( innerToB );
        return ComputeTimeOfImpact( shapeA, motionA, uniformScaleA, *innerB, childMotionB, childScaleB, targetDistance, outState, outToi, outOutwardNormalA, outPointOnB, recursionDepth + 1U );
    }

    /* 3. Recurse compound shape A */
    if ( PHYSICSSHAPE_COMPOUND == typeA || PHYSICSSHAPE_MUTABLE_COMPOUND == typeA )
    {
        bool anyHit = false;
        const TPoint endPosA = motionA.GetPosition( one );
        const TQuat endRotA = motionA.GetRotation( one );
        const UInt32 childCount = ( PHYSICSSHAPE_COMPOUND == typeA )
            ? static_cast< const CTPhysicsCompoundShape< T >& >( shapeA ).GetChildCount()
            : static_cast< const CTPhysicsMutableCompoundShape< T >& >( shapeA ).GetChildCount();
        for ( UInt32 i = 0; i < childCount; ++i )
        {
            const CTPhysicsShape< T >* childShape = GUCEF_NULL;
            TTransform3 childXf;
            if ( PHYSICSSHAPE_COMPOUND == typeA )
            {
                const typename CTPhysicsCompoundShape< T >::SChild& ch = static_cast< const CTPhysicsCompoundShape< T >& >( shapeA ).GetChildren()[ i ];
                childShape = ch.shape.GetPointerAlways();
                childXf = ch.localTransform;
            }
            else
            {
                const typename CTPhysicsMutableCompoundShape< T >::SChild& ch = static_cast< const CTPhysicsMutableCompoundShape< T >& >( shapeA ).GetChildren()[ i ];
                childShape = ch.shape.GetPointerAlways();
                childXf = ch.localTransform;
            }
            if ( GUCEF_NULL == childShape )
                continue;
            const TPoint p0 = motionA.startPosition + motionA.startRotation.Rotate( childXf.position * uniformScaleA );
            const TQuat q0 = ( motionA.startRotation * childXf.rotation ).Normalized();
            const TPoint p1 = endPosA + endRotA.Rotate( childXf.position * uniformScaleA );
            const TQuat q1 = ( endRotA * childXf.rotation ).Normalized();
            GEOMETRY::TTimeOfImpactState cState = GEOMETRY::TOISTATE_SEPARATED;
            T cToi = one;
            TVector cNorm;
            TPoint cPt;
            if ( ComputeTimeOfImpact( *childShape, TMotion::FromPlacements( p0, q0, p1, q1 ), uniformScaleA * CCollisionDispatchHelpers< T >::ExtractUniformScale( childXf ),
                                      shapeB, motionB, uniformScaleB, targetDistance, cState, cToi, cNorm, cPt, recursionDepth + 1U ) )
            {
                if ( !anyHit || cToi < outToi )
                {
                    anyHit = true;
                    outState = cState;
                    outToi = cToi;
                    outOutwardNormalA = cNorm;
                    outPointOnB = cPt;
                }
            }
        }
        return anyHit;
    }

    /* 4. Recurse compound shape B */
    if ( PHYSICSSHAPE_COMPOUND == typeB || PHYSICSSHAPE_MUTABLE_COMPOUND == typeB )
    {
        bool anyHit = false;
        const TPoint endPosB = motionB.GetPosition( one );
        const TQuat endRotB = motionB.GetRotation( one );
        const UInt32 childCount = ( PHYSICSSHAPE_COMPOUND == typeB )
            ? static_cast< const CTPhysicsCompoundShape< T >& >( shapeB ).GetChildCount()
            : static_cast< const CTPhysicsMutableCompoundShape< T >& >( shapeB ).GetChildCount();
        for ( UInt32 i = 0; i < childCount; ++i )
        {
            const CTPhysicsShape< T >* childShape = GUCEF_NULL;
            TTransform3 childXf;
            if ( PHYSICSSHAPE_COMPOUND == typeB )
            {
                const typename CTPhysicsCompoundShape< T >::SChild& ch = static_cast< const CTPhysicsCompoundShape< T >& >( shapeB ).GetChildren()[ i ];
                childShape = ch.shape.GetPointerAlways();
                childXf = ch.localTransform;
            }
            else
            {
                const typename CTPhysicsMutableCompoundShape< T >::SChild& ch = static_cast< const CTPhysicsMutableCompoundShape< T >& >( shapeB ).GetChildren()[ i ];
                childShape = ch.shape.GetPointerAlways();
                childXf = ch.localTransform;
            }
            if ( GUCEF_NULL == childShape )
                continue;
            const TPoint p0 = motionB.startPosition + motionB.startRotation.Rotate( childXf.position * uniformScaleB );
            const TQuat q0 = ( motionB.startRotation * childXf.rotation ).Normalized();
            const TPoint p1 = endPosB + endRotB.Rotate( childXf.position * uniformScaleB );
            const TQuat q1 = ( endRotB * childXf.rotation ).Normalized();
            GEOMETRY::TTimeOfImpactState cState = GEOMETRY::TOISTATE_SEPARATED;
            T cToi = one;
            TVector cNorm;
            TPoint cPt;
            if ( ComputeTimeOfImpact( shapeA, motionA, uniformScaleA,
                                      *childShape, TMotion::FromPlacements( p0, q0, p1, q1 ), uniformScaleB * CCollisionDispatchHelpers< T >::ExtractUniformScale( childXf ),
                                      targetDistance, cState, cToi, cNorm, cPt, recursionDepth + 1U ) )
            {
                if ( !anyHit || cToi < outToi )
                {
                    anyHit = true;
                    outState = cState;
                    outToi = cToi;
                    outOutwardNormalA = cNorm;
                    outPointOnB = cPt;
                }
            }
        }
        return anyHit;
    }

    if ( !IsConvexShapeType( typeA ) )
        return false;

    CPhysicsShapeSupportAdaptor< T > supA;
    supA.Init( shapeA, TPoint(), TQuat::Identity(), uniformScaleA );
    const T target = CCollisionDispatchHelpers< T >::ClampNonNegative( targetDistance );

    /* 5. Convex A vs Plane B (analytic TOI) */
    if ( PHYSICSSHAPE_PLANE == typeB )
    {
        const CTPhysicsPlaneShape< T >& plane = static_cast< const CTPhysicsPlaneShape< T >& >( shapeB );
        const TVector planeN = motionB.startRotation.Rotate( plane.GetNormal() ).Normalized();
        const T planeD = planeN.Dot( motionB.startPosition.ToPositionVector() ) + plane.GetOffset() * uniformScaleB;

        const GEOMETRY::CTTransformedSupport< CPhysicsShapeSupportAdaptor< T > > placedA0( supA, motionA.startRotation, motionA.startPosition );
        const TPoint minPt = placedA0.GetSupport( -planeN );
        const T d0 = planeN.Dot( minPt.ToPositionVector() ) - planeD - supA.GetMargin();

        const T coreRadiusA = GEOMETRY::GetSupportCoreRadius( supA );
        const TVector relV = motionA.linearVelocity - motionB.linearVelocity;
        const T approach = -relV.Dot( planeN ) + motionA.angularVelocity.GetLength() * coreRadiusA;

        if ( d0 <= target )
        {
            outState = GEOMETRY::TOISTATE_OVERLAPPING;
            outToi = zero;
            outOutwardNormalA = planeN;
            outPointOnB = minPt - planeN * ( d0 + supA.GetMargin() );
            return true;
        }
        if ( !( approach > zero ) )
            return false;

        const T t = ( d0 - target ) / approach;
        if ( t > one )
            return false;

        outState = GEOMETRY::TOISTATE_HIT;
        outToi = ( t > zero ) ? t : zero;
        outOutwardNormalA = planeN;
        outPointOnB = ( minPt + motionA.linearVelocity * outToi ) - planeN * ( target + supA.GetMargin() );
        return true;
    }

    /* 6. Convex A vs Convex B via GEOMETRY::SupportTimeOfImpact */
    if ( IsConvexShapeType( typeB ) )
    {
        CPhysicsShapeSupportAdaptor< T > supB;
        supB.Init( shapeB, TPoint(), TQuat::Identity(), uniformScaleB );
        GEOMETRY::SToiResult< T > toiRes;
        const GEOMETRY::TTimeOfImpactState st = GEOMETRY::SupportTimeOfImpact( supA, motionA, supB, motionB, target, toiRes );
        outState = st;
        if ( GEOMETRY::TOISTATE_SEPARATED == st )
            return false;
        outToi = toiRes.time;
        outOutwardNormalA = -toiRes.normal; /* SupportTimeOfImpact normal points A -> B; invert to B -> A */
        outPointOnB = toiRes.pointOnB;
        return true;
    }

    /* 7. Convex A vs Mesh B (BVH query on swept AABB in B's local frame) */
    if ( PHYSICSSHAPE_MESH == typeB )
    {
        const CTPhysicsMeshShape< T >& mesh = static_cast< const CTPhysicsMeshShape< T >& >( shapeB );
        const GUCEF::vector< typename CTPhysicsMeshShape< T >::SBvhNode >& nodes = mesh.GetBvhNodes();
        const GUCEF::vector< UInt32 >& prims = mesh.GetBvhPrimitives();
        const GUCEF::vector< TPoint >& verts = mesh.GetVertices();
        const GUCEF::vector< UInt32 >& indices = mesh.GetIndices();
        if ( nodes.empty() || prims.empty() || verts.empty() || indices.size() < 3U )
            return false;

        const TQuat invB0 = motionB.startRotation.Inverse();
        const TPoint p0InB( invB0.Rotate( motionA.startPosition - motionB.startPosition ) );
        const TQuat q0InB = ( invB0 * motionA.startRotation ).Normalized();
        const TPoint endB = motionB.GetPosition( one );
        const TQuat invB1 = motionB.GetRotation( one ).Inverse();
        const TPoint p1InB( invB1.Rotate( motionA.GetPosition( one ) - endB ) );
        const TQuat q1InB = ( invB1 * motionA.GetRotation( one ) ).Normalized();

        const TAabb aabb0 = CCollisionDispatchHelpers< T >::TransformAabb( shapeA.GetLocalBounds(), TTransform3( p0InB.ToPositionVector(), q0InB, TVector( uniformScaleA, uniformScaleA, uniformScaleA ) ) );
        const TAabb aabb1 = CCollisionDispatchHelpers< T >::TransformAabb( shapeA.GetLocalBounds(), TTransform3( p1InB.ToPositionVector(), q1InB, TVector( uniformScaleA, uniformScaleA, uniformScaleA ) ) );
        TAabb swept(
            TPoint( TTraits::Min( aabb0.min.x, aabb1.min.x ), TTraits::Min( aabb0.min.y, aabb1.min.y ), TTraits::Min( aabb0.min.z, aabb1.min.z ) ),
            TPoint( TTraits::Max( aabb0.max.x, aabb1.max.x ), TTraits::Max( aabb0.max.y, aabb1.max.y ), TTraits::Max( aabb0.max.z, aabb1.max.z ) ) );
        swept = CCollisionDispatchHelpers< T >::ExpandAabb( swept, target + supA.GetMargin() );

        const TMotion localMotionA = TMotion::FromPlacements( p0InB, q0InB, p1InB, q1InB );
        const TMotion restB = TMotion::AtRest( TPoint(), TQuat::Identity() );
        bool anyHit = false;

        UInt32 stack[ 64 ];
        UInt32 stackTop = 0U;
        stack[ stackTop++ ] = 0U;
        while ( stackTop > 0U )
        {
            const UInt32 nodeIdx = stack[ --stackTop ];
            const typename CTPhysicsMeshShape< T >::SBvhNode& node = nodes[ nodeIdx ];
            if ( !CCollisionDispatchHelpers< T >::AabbsOverlap( node.bounds, swept ) )
                continue;
            if ( node.count > 0U )
            {
                for ( UInt32 k = 0; k < node.count; ++k )
                {
                    const UInt32 triIdx = prims[ node.offset + k ];
                    const size_t base = static_cast< size_t >( triIdx ) * 3U;
                    if ( base + 2U >= indices.size() )
                        continue;
                    CTriangleSupportAdaptor< T > triSup( verts[ indices[ base ] ], verts[ indices[ base + 1U ] ], verts[ indices[ base + 2U ] ] );
                    GEOMETRY::SToiResult< T > toiRes;
                    const GEOMETRY::TTimeOfImpactState st = GEOMETRY::SupportTimeOfImpact( supA, localMotionA, triSup, restB, target, toiRes );
                    if ( GEOMETRY::TOISTATE_SEPARATED != st )
                    {
                        if ( !anyHit || toiRes.time < outToi )
                        {
                            anyHit = true;
                            outState = st;
                            outToi = toiRes.time;
                            const TQuat qBAtT = motionB.GetRotation( toiRes.time );
                            outOutwardNormalA = qBAtT.Rotate( -toiRes.normal );
                            outPointOnB = motionB.GetPosition( toiRes.time ) + qBAtT.Rotate( toiRes.pointOnB.ToPositionVector() );
                        }
                    }
                }
            }
            else if ( stackTop + 2U <= 64U )
            {
                stack[ stackTop++ ] = node.offset;
                stack[ stackTop++ ] = nodeIdx + 1U;
            }
        }
        return anyHit;
    }

    /* 8. Convex A vs HeightField B (grid query on swept AABB in B's local frame) */
    if ( PHYSICSSHAPE_HEIGHTFIELD == typeB )
    {
        const CTPhysicsHeightFieldShape< T >& hf = static_cast< const CTPhysicsHeightFieldShape< T >& >( shapeB );
        const UInt32 w = hf.GetWidth();
        const UInt32 d = hf.GetDepth();
        const GUCEF::vector< T >& heights = hf.GetHeights();
        if ( w < 2U || d < 2U || heights.size() < static_cast< size_t >( w ) * static_cast< size_t >( d ) )
            return false;
        const TPoint& org = hf.GetOrigin();
        const T cx = hf.GetCellSizeX();
        const T cz = hf.GetCellSizeZ();
        if ( cx <= zero || cz <= zero )
            return false;

        const TQuat invB0 = motionB.startRotation.Inverse();
        const TPoint p0InB( invB0.Rotate( motionA.startPosition - motionB.startPosition ) );
        const TQuat q0InB = ( invB0 * motionA.startRotation ).Normalized();
        const TPoint endB = motionB.GetPosition( one );
        const TQuat invB1 = motionB.GetRotation( one ).Inverse();
        const TPoint p1InB( invB1.Rotate( motionA.GetPosition( one ) - endB ) );
        const TQuat q1InB = ( invB1 * motionA.GetRotation( one ) ).Normalized();

        const TAabb aabb0 = CCollisionDispatchHelpers< T >::TransformAabb( shapeA.GetLocalBounds(), TTransform3( p0InB.ToPositionVector(), q0InB, TVector( uniformScaleA, uniformScaleA, uniformScaleA ) ) );
        const TAabb aabb1 = CCollisionDispatchHelpers< T >::TransformAabb( shapeA.GetLocalBounds(), TTransform3( p1InB.ToPositionVector(), q1InB, TVector( uniformScaleA, uniformScaleA, uniformScaleA ) ) );
        TAabb swept(
            TPoint( TTraits::Min( aabb0.min.x, aabb1.min.x ), TTraits::Min( aabb0.min.y, aabb1.min.y ), TTraits::Min( aabb0.min.z, aabb1.min.z ) ),
            TPoint( TTraits::Max( aabb0.max.x, aabb1.max.x ), TTraits::Max( aabb0.max.y, aabb1.max.y ), TTraits::Max( aabb0.max.z, aabb1.max.z ) ) );
        swept = CCollisionDispatchHelpers< T >::ExpandAabb( swept, target + supA.GetMargin() );
        if ( !CCollisionDispatchHelpers< T >::AabbsOverlap( hf.GetLocalBounds(), swept ) )
            return false;

        Int32 i0 = static_cast< Int32 >( CTPhysicsKindTraits< T >::ToFloat64( ( swept.min.x - org.x ) / cx ) );
        Int32 i1 = static_cast< Int32 >( CTPhysicsKindTraits< T >::ToFloat64( ( swept.max.x - org.x ) / cx ) );
        Int32 j0 = static_cast< Int32 >( CTPhysicsKindTraits< T >::ToFloat64( ( swept.min.z - org.z ) / cz ) );
        Int32 j1 = static_cast< Int32 >( CTPhysicsKindTraits< T >::ToFloat64( ( swept.max.z - org.z ) / cz ) );
        if ( i0 < 0 ) i0 = 0;
        if ( j0 < 0 ) j0 = 0;
        if ( i1 > static_cast< Int32 >( w - 2U ) ) i1 = static_cast< Int32 >( w - 2U );
        if ( j1 > static_cast< Int32 >( d - 2U ) ) j1 = static_cast< Int32 >( d - 2U );

        const TMotion localMotionA = TMotion::FromPlacements( p0InB, q0InB, p1InB, q1InB );
        const TMotion restB = TMotion::AtRest( TPoint(), TQuat::Identity() );
        bool anyHit = false;
        for ( Int32 j = j0; j <= j1; ++j )
        {
            for ( Int32 i = i0; i <= i1; ++i )
            {
                const UInt32 ui = static_cast< UInt32 >( i );
                const UInt32 uj = static_cast< UInt32 >( j );
                const T x0 = org.x + TTraits::FromInt32( i ) * cx;
                const T x1 = org.x + TTraits::FromInt32( i + 1 ) * cx;
                const T z0 = org.z + TTraits::FromInt32( j ) * cz;
                const T z1 = org.z + TTraits::FromInt32( j + 1 ) * cz;
                const TPoint p00( x0, org.y + heights[ uj * w + ui ], z0 );
                const TPoint p01( x0, org.y + heights[ ( uj + 1U ) * w + ui ], z1 );
                const TPoint p11( x1, org.y + heights[ ( uj + 1U ) * w + ( ui + 1U ) ], z1 );
                const TPoint p10( x1, org.y + heights[ uj * w + ( ui + 1U ) ], z0 );

                CTriangleSupportAdaptor< T > tris[ 2 ] = {
                    CTriangleSupportAdaptor< T >( p00, p01, p11 ),
                    CTriangleSupportAdaptor< T >( p00, p11, p10 )
                };
                for ( UInt32 ti = 0; ti < 2U; ++ti )
                {
                    GEOMETRY::SToiResult< T > toiRes;
                    const GEOMETRY::TTimeOfImpactState st = GEOMETRY::SupportTimeOfImpact( supA, localMotionA, tris[ ti ], restB, target, toiRes );
                    if ( GEOMETRY::TOISTATE_SEPARATED != st )
                    {
                        if ( !anyHit || toiRes.time < outToi )
                        {
                            anyHit = true;
                            outState = st;
                            outToi = toiRes.time;
                            const TQuat qBAtT = motionB.GetRotation( toiRes.time );
                            outOutwardNormalA = qBAtT.Rotate( -toiRes.normal );
                            outPointOnB = motionB.GetPosition( toiRes.time ) + qBAtT.Rotate( toiRes.pointOnB.ToPositionVector() );
                        }
                    }
                }
            }
        }
        return anyHit;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::RayHitsAabbSlab( const GEOMETRY::CTAxisAlignedBox3D< T >& box,
                                                const MATH::CTPoint3D< T >& origin,
                                                const MATH::CTVector3D< T >& dir,
                                                const T& maxDistance )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    if ( box.IsEmpty() )
        return false;
    const T zero = TTraits::Zero();
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-12 );
    T tMin = zero;
    T tMax = maxDistance;
    const T o[ 3 ] = { origin.x, origin.y, origin.z };
    const T d[ 3 ] = { dir.x, dir.y, dir.z };
    const T bMin[ 3 ] = { box.min.x, box.min.y, box.min.z };
    const T bMax[ 3 ] = { box.max.x, box.max.y, box.max.z };
    for ( UInt32 axis = 0; axis < 3U; ++axis )
    {
        if ( TTraits::Abs( d[ axis ] ) <= eps )
        {
            if ( o[ axis ] < bMin[ axis ] || o[ axis ] > bMax[ axis ] )
                return false;
        }
        else
        {
            const T invD = TTraits::One() / d[ axis ];
            T t1 = ( bMin[ axis ] - o[ axis ] ) * invD;
            T t2 = ( bMax[ axis ] - o[ axis ] ) * invD;
            if ( t1 > t2 ) { const T tmp = t1; t1 = t2; t2 = tmp; }
            if ( t1 > tMin ) tMin = t1;
            if ( t2 < tMax ) tMax = t2;
            if ( tMin > tMax )
                return false;
        }
    }
    return tMax >= zero && tMin <= maxDistance;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::RayCastTriangleLocal( const MATH::CTPoint3D< T >& a,
                                                     const MATH::CTPoint3D< T >& b,
                                                     const MATH::CTPoint3D< T >& c,
                                                     const MATH::CTPoint3D< T >& origin,
                                                     const MATH::CTVector3D< T >& dir,
                                                     const T& maxDistance,
                                                     bool hitBackfaces,
                                                     T& outDistance,
                                                     MATH::CTPoint3D< T >& outPoint,
                                                     MATH::CTVector3D< T >& outNormal )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< T > TVector;
    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-8 );

    const TVector e1 = b - a;
    const TVector e2 = c - a;
    const TVector faceCross = e1.Cross( e2 );
    const T faceLen = faceCross.GetLength();
    if ( !( faceLen > eps ) )
        return false;
    const TVector n = faceCross * ( one / faceLen );
    const T denom = n.Dot( dir );
    if ( !hitBackfaces && denom >= zero )
        return false;

    const TVector pVec = dir.Cross( e2 );
    const T det = e1.Dot( pVec );
    if ( TTraits::Abs( det ) <= eps )
        return false;
    const T invDet = one / det;
    const TVector tVec = origin - a;
    const T u = tVec.Dot( pVec ) * invDet;
    if ( u < zero || u > one )
        return false;
    const TVector qVec = tVec.Cross( e1 );
    const T v = dir.Dot( qVec ) * invDet;
    if ( v < zero || u + v > one )
        return false;
    const T t = e2.Dot( qVec ) * invDet;
    if ( t < zero || t > maxDistance )
        return false;

    outDistance = t;
    outPoint = origin + dir * t;
    outNormal = ( denom < zero ) ? n : -n;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
MATH::CTPoint3D< T >
CTCollisionDispatchTable< T >::ClosestPointOnTriangleLocal( const MATH::CTPoint3D< T >& p,
                                                            const MATH::CTPoint3D< T >& a,
                                                            const MATH::CTPoint3D< T >& b,
                                                            const MATH::CTPoint3D< T >& c )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTVector3D< T > TVector;
    const T zero = TTraits::Zero();
    const T one = TTraits::One();

    const TVector ab = b - a;
    const TVector ac = c - a;
    const TVector ap = p - a;
    const T d1 = ab.Dot( ap );
    const T d2 = ac.Dot( ap );
    if ( d1 <= zero && d2 <= zero ) return a;

    const TVector bp = p - b;
    const T d3 = ab.Dot( bp );
    const T d4 = ac.Dot( bp );
    if ( d3 >= zero && d4 <= d3 ) return b;

    const T vc = d1 * d4 - d3 * d2;
    if ( vc <= zero && d1 >= zero && d3 <= zero )
        return a + ab * ( d1 / ( d1 - d3 ) );

    const TVector cp = p - c;
    const T d5 = ab.Dot( cp );
    const T d6 = ac.Dot( cp );
    if ( d6 >= zero && d5 <= d6 ) return c;

    const T vb = d5 * d2 - d1 * d6;
    if ( vb <= zero && d2 >= zero && d6 <= zero )
        return a + ac * ( d2 / ( d2 - d6 ) );

    const T va = d3 * d6 - d5 * d4;
    if ( va <= zero && ( d4 - d3 ) >= zero && ( d5 - d6 ) >= zero )
        return b + ( c - b ) * ( ( d4 - d3 ) / ( ( d4 - d3 ) + ( d5 - d6 ) ) );

    const T denom = one / ( va + vb + vc );
    const T v = vb * denom;
    const T w = vc * denom;
    return a + ab * v + ac * w;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTCollisionDispatchTable< T >::PointAabbSqDist( const MATH::CTPoint3D< T >& p, const GEOMETRY::CTAxisAlignedBox3D< T >& box )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    const T zero = TTraits::Zero();
    T sq = zero;
    if ( p.x < box.min.x ) { const T d = box.min.x - p.x; sq += d * d; }
    else if ( p.x > box.max.x ) { const T d = p.x - box.max.x; sq += d * d; }
    if ( p.y < box.min.y ) { const T d = box.min.y - p.y; sq += d * d; }
    else if ( p.y > box.max.y ) { const T d = p.y - box.max.y; sq += d * d; }
    if ( p.z < box.min.z ) { const T d = box.min.z - p.z; sq += d * d; }
    else if ( p.z > box.max.z ) { const T d = p.z - box.max.z; sq += d * d; }
    return sq;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::RayCastShape( const CTPhysicsShape< T >& shape,
                                             const MATH::CTPoint3D< T >& localOrigin,
                                             const MATH::CTVector3D< T >& localUnitDir,
                                             const T& maxDistance,
                                             bool hitBackfaces,
                                             bool ignoreStartedInside,
                                             T& outDistance,
                                             MATH::CTPoint3D< T >& outPoint,
                                             MATH::CTVector3D< T >& outNormal,
                                             UInt32& outSubShapeIndex,
                                             bool& outStartedInside,
                                             UInt32 recursionDepth )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef GEOMETRY::CTGeometryTolerance< T > TTolerance;

    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    const T eps = TKindTraits::FromFloat64( 1e-8 );
    outDistance = zero;
    outPoint = localOrigin;
    outNormal = TVector();
    outSubShapeIndex = 0U;
    outStartedInside = false;

    if ( maxDistance < zero || recursionDepth >= static_cast< UInt32 >( MaxRecursionDepth ) )
        return false;

    const TPhysicsShapeType st = shape.GetShapeType();

    if ( PHYSICSSHAPE_DECORATED == st )
    {
        const CTPhysicsShape< T >* inner = &shape;
        TTransform3 innerToOuter = TTransform3::Identity();
        if ( !CCollisionDispatchHelpers< T >::UnwrapDecorated( inner, innerToOuter, static_cast< UInt32 >( MaxRecursionDepth ) - recursionDepth ) )
            return false;
        const TTransform3 outerToInner = innerToOuter.Inverse();
        const T scale = CCollisionDispatchHelpers< T >::ExtractUniformScale( innerToOuter );
        const T invScale = ( scale > zero ) ? ( one / scale ) : one;
        const TPoint innerOrig = outerToInner.TransformPoint( localOrigin );
        const TVector innerDir = outerToInner.rotation.Rotate( localUnitDir ).Normalized();
        T innerDist = zero;
        TPoint innerPt;
        TVector innerNorm;
        if ( !RayCastShape( *inner, innerOrig, innerDir, maxDistance * invScale, hitBackfaces, ignoreStartedInside, innerDist, innerPt, innerNorm, outSubShapeIndex, outStartedInside, recursionDepth + 1U ) )
            return false;
        outDistance = innerDist * scale;
        outPoint = innerToOuter.TransformPoint( innerPt );
        outNormal = innerToOuter.rotation.Rotate( innerNorm ).Normalized();
        return outDistance <= maxDistance;
    }

    if ( PHYSICSSHAPE_COMPOUND == st || PHYSICSSHAPE_MUTABLE_COMPOUND == st )
    {
        const GUCEF::vector< typename CTPhysicsCompoundShape< T >::SChild >& children = ( PHYSICSSHAPE_COMPOUND == st )
            ? static_cast< const CTPhysicsCompoundShape< T >& >( shape ).GetChildren()
            : static_cast< const CTPhysicsMutableCompoundShape< T >& >( shape ).GetChildren();
        bool anyHit = false;
        T bestDist = maxDistance;
        for ( size_t i = 0; i < children.size(); ++i )
        {
            const typename CTPhysicsCompoundShape< T >::SChild& ch = children[ i ];
            if ( ch.shape.IsNULL() )
                continue;
            if ( !ch.localBounds.IsEmpty() && !RayHitsAabbSlab( ch.localBounds, localOrigin, localUnitDir, bestDist ) )
                continue;
            const TTransform3 invXf = ch.localTransform.Inverse();
            const T scale = CCollisionDispatchHelpers< T >::ExtractUniformScale( ch.localTransform );
            const T invScale = ( scale > zero ) ? ( one / scale ) : one;
            const TPoint cOrig = invXf.TransformPoint( localOrigin );
            const TVector cDir = invXf.rotation.Rotate( localUnitDir ).Normalized();
            T cDist = zero;
            TPoint cPt;
            TVector cNorm;
            UInt32 cSub = 0U;
            bool cInside = false;
            if ( RayCastShape( *ch.shape, cOrig, cDir, bestDist * invScale, hitBackfaces, ignoreStartedInside, cDist, cPt, cNorm, cSub, cInside, recursionDepth + 1U ) )
            {
                const T worldDist = cDist * scale;
                if ( !anyHit || worldDist < bestDist )
                {
                    anyHit = true;
                    bestDist = worldDist;
                    outDistance = worldDist;
                    outPoint = ch.localTransform.TransformPoint( cPt );
                    outNormal = ch.localTransform.rotation.Rotate( cNorm ).Normalized();
                    outSubShapeIndex = static_cast< UInt32 >( i );
                    outStartedInside = cInside;
                }
            }
        }
        return anyHit;
    }

    if ( PHYSICSSHAPE_SPHERE == st )
    {
        const T r = static_cast< const CTPhysicsSphereShape< T >& >( shape ).GetRadius();
        const TVector oc( localOrigin.x, localOrigin.y, localOrigin.z );
        const T c = oc.GetSquaredLength() - r * r;
        if ( c <= zero )
        {
            if ( ignoreStartedInside )
                return false;
            outDistance = zero;
            outPoint = localOrigin;
            outNormal = -localUnitDir;
            outStartedInside = true;
            return true;
        }
        const T b = oc.Dot( localUnitDir );
        if ( b > zero )
            return false;
        const T disc = b * b - c;
        if ( disc < zero )
            return false;
        const T t = -b - TTraits::Sqrt( disc );
        if ( t < zero || t > maxDistance )
            return false;
        outDistance = t;
        outPoint = localOrigin + localUnitDir * t;
        outNormal = ( r > eps ) ? ( TVector( outPoint.x, outPoint.y, outPoint.z ) * ( one / r ) ) : -localUnitDir;
        return true;
    }

    if ( PHYSICSSHAPE_BOX == st )
    {
        const TVector& h = static_cast< const CTPhysicsBoxShape< T >& >( shape ).GetHalfExtents();
        const T o[ 3 ] = { localOrigin.x, localOrigin.y, localOrigin.z };
        const T d[ 3 ] = { localUnitDir.x, localUnitDir.y, localUnitDir.z };
        const T ext[ 3 ] = { h.x, h.y, h.z };
        if ( TTraits::Abs( o[ 0 ] ) <= ext[ 0 ] && TTraits::Abs( o[ 1 ] ) <= ext[ 1 ] && TTraits::Abs( o[ 2 ] ) <= ext[ 2 ] )
        {
            if ( ignoreStartedInside )
                return false;
            outDistance = zero;
            outPoint = localOrigin;
            outNormal = -localUnitDir;
            outStartedInside = true;
            return true;
        }
        T tMin = zero;
        T tMax = maxDistance;
        Int32 hitAxis = -1;
        T hitSign = one;
        for ( UInt32 axis = 0; axis < 3U; ++axis )
        {
            if ( TTraits::Abs( d[ axis ] ) <= eps )
            {
                if ( o[ axis ] < -ext[ axis ] || o[ axis ] > ext[ axis ] )
                    return false;
            }
            else
            {
                const T invD = one / d[ axis ];
                T t1 = ( -ext[ axis ] - o[ axis ] ) * invD;
                T t2 = ( ext[ axis ] - o[ axis ] ) * invD;
                T sign = -one;
                if ( t1 > t2 ) { const T tmp = t1; t1 = t2; t2 = tmp; sign = one; }
                if ( t1 > tMin ) { tMin = t1; hitAxis = static_cast< Int32 >( axis ); hitSign = sign; }
                if ( t2 < tMax ) tMax = t2;
                if ( tMin > tMax )
                    return false;
            }
        }
        if ( hitAxis < 0 || tMin < zero || tMin > maxDistance )
            return false;
        outDistance = tMin;
        outPoint = localOrigin + localUnitDir * tMin;
        outNormal = TVector( ( hitAxis == 0 ) ? hitSign : zero, ( hitAxis == 1 ) ? hitSign : zero, ( hitAxis == 2 ) ? hitSign : zero );
        return true;
    }

    if ( PHYSICSSHAPE_PLANE == st )
    {
        const CTPhysicsPlaneShape< T >& plane = static_cast< const CTPhysicsPlaneShape< T >& >( shape );
        const TVector& n = plane.GetNormal();
        const T d0 = n.Dot( TVector( localOrigin.x, localOrigin.y, localOrigin.z ) ) - plane.GetOffset();
        const T denom = n.Dot( localUnitDir );
        if ( TTraits::Abs( denom ) <= eps )
            return false;
        if ( !hitBackfaces && denom >= zero )
            return false;
        const T t = -d0 / denom;
        if ( t < zero || t > maxDistance )
            return false;
        outDistance = t;
        outPoint = localOrigin + localUnitDir * t;
        outNormal = ( denom < zero ) ? n : -n;
        return true;
    }

    if ( PHYSICSSHAPE_CAPSULE == st )
    {
        const CTPhysicsCapsuleShape< T >& cap = static_cast< const CTPhysicsCapsuleShape< T >& >( shape );
        const T r = cap.GetRadius();
        const T hh = cap.GetHalfHeight();
        /* Check started inside */
        const T clampedY = TTraits::Max( -hh, TTraits::Min( hh, localOrigin.y ) );
        const TVector toOrig( localOrigin.x, localOrigin.y - clampedY, localOrigin.z );
        if ( toOrig.GetSquaredLength() <= r * r )
        {
            if ( ignoreStartedInside )
                return false;
            outDistance = zero;
            outPoint = localOrigin;
            outNormal = -localUnitDir;
            outStartedInside = true;
            return true;
        }
        bool anyHit = false;
        T bestT = maxDistance;
        /* Infinite cylinder body x^2 + z^2 = r^2 clipped to y in [-hh, +hh] */
        const T a = localUnitDir.x * localUnitDir.x + localUnitDir.z * localUnitDir.z;
        if ( a > eps )
        {
            const T b = localOrigin.x * localUnitDir.x + localOrigin.z * localUnitDir.z;
            const T c = localOrigin.x * localOrigin.x + localOrigin.z * localOrigin.z - r * r;
            const T disc = b * b - a * c;
            if ( disc >= zero )
            {
                const T t = ( -b - TTraits::Sqrt( disc ) ) / a;
                if ( t >= zero && t <= bestT )
                {
                    const T y = localOrigin.y + localUnitDir.y * t;
                    if ( y >= -hh && y <= hh )
                    {
                        anyHit = true;
                        bestT = t;
                        outDistance = t;
                        outPoint = localOrigin + localUnitDir * t;
                        outNormal = TVector( outPoint.x, zero, outPoint.z ).Normalized();
                    }
                }
            }
        }
        /* Two end-cap spheres at (0, +/-hh, 0) */
        const T capYs[ 2 ] = { hh, -hh };
        for ( UInt32 ci = 0; ci < 2U; ++ci )
        {
            const TVector oc( localOrigin.x, localOrigin.y - capYs[ ci ], localOrigin.z );
            const T b = oc.Dot( localUnitDir );
            const T c = oc.GetSquaredLength() - r * r;
            const T disc = b * b - c;
            if ( disc >= zero )
            {
                const T t = -b - TTraits::Sqrt( disc );
                if ( t >= zero && t <= bestT )
                {
                    anyHit = true;
                    bestT = t;
                    outDistance = t;
                    outPoint = localOrigin + localUnitDir * t;
                    outNormal = TVector( outPoint.x, outPoint.y - capYs[ ci ], outPoint.z ).Normalized();
                }
            }
        }
        return anyHit;
    }

    if ( IsConvexShapeType( st ) )
    {
        /* CYLINDER, CONE, CONVEX_HULL via GJK ray cast */
        CPhysicsShapeSupportAdaptor< T > sup;
        sup.Init( shape, TPoint(), TQuat::Identity(), one );
        GEOMETRY::CTPointSupport< T > ptSup( localOrigin );
        GEOMETRY::SGjkCastResult< T > cast;
        GEOMETRY::CTGjk< T >::Cast( ptSup, localUnitDir * maxDistance, one, sup, TTolerance(), cast );
        if ( !cast.hit )
            return false;
        if ( cast.fraction == zero || cast.normal.IsZero() )
        {
            if ( ignoreStartedInside )
                return false;
            outDistance = zero;
            outPoint = localOrigin;
            outNormal = -localUnitDir;
            outStartedInside = true;
            return true;
        }
        outDistance = cast.fraction * maxDistance;
        outPoint = cast.pointOnB;
        outNormal = cast.normal;
        return outDistance <= maxDistance;
    }

    if ( PHYSICSSHAPE_MESH == st )
    {
        const CTPhysicsMeshShape< T >& mesh = static_cast< const CTPhysicsMeshShape< T >& >( shape );
        const GUCEF::vector< typename CTPhysicsMeshShape< T >::SBvhNode >& nodes = mesh.GetBvhNodes();
        const GUCEF::vector< UInt32 >& prims = mesh.GetBvhPrimitives();
        const GUCEF::vector< TPoint >& verts = mesh.GetVertices();
        const GUCEF::vector< UInt32 >& indices = mesh.GetIndices();
        if ( nodes.empty() || prims.empty() || verts.empty() || indices.size() < 3U )
            return false;
        bool anyHit = false;
        T bestDist = maxDistance;
        UInt32 stack[ 64 ];
        UInt32 stackTop = 0U;
        stack[ stackTop++ ] = 0U;
        while ( stackTop > 0U )
        {
            const UInt32 nodeIdx = stack[ --stackTop ];
            const typename CTPhysicsMeshShape< T >::SBvhNode& node = nodes[ nodeIdx ];
            if ( !RayHitsAabbSlab( node.bounds, localOrigin, localUnitDir, bestDist ) )
                continue;
            if ( node.count > 0U )
            {
                for ( UInt32 k = 0; k < node.count; ++k )
                {
                    const UInt32 triIdx = prims[ node.offset + k ];
                    const size_t base = static_cast< size_t >( triIdx ) * 3U;
                    if ( base + 2U >= indices.size() )
                        continue;
                    T td = zero;
                    TPoint tp;
                    TVector tn;
                    if ( RayCastTriangleLocal( verts[ indices[ base ] ], verts[ indices[ base + 1U ] ], verts[ indices[ base + 2U ] ],
                                               localOrigin, localUnitDir, bestDist, hitBackfaces, td, tp, tn ) )
                    {
                        if ( !anyHit || td < bestDist )
                        {
                            anyHit = true;
                            bestDist = td;
                            outDistance = td;
                            outPoint = tp;
                            outNormal = tn;
                            outSubShapeIndex = triIdx;
                        }
                    }
                }
            }
            else if ( stackTop + 2U <= 64U )
            {
                stack[ stackTop++ ] = node.offset;
                stack[ stackTop++ ] = nodeIdx + 1U;
            }
        }
        return anyHit;
    }

    if ( PHYSICSSHAPE_HEIGHTFIELD == st )
    {
        const CTPhysicsHeightFieldShape< T >& hf = static_cast< const CTPhysicsHeightFieldShape< T >& >( shape );
        const UInt32 w = hf.GetWidth();
        const UInt32 d = hf.GetDepth();
        const GUCEF::vector< T >& heights = hf.GetHeights();
        if ( w < 2U || d < 2U || heights.size() < static_cast< size_t >( w ) * static_cast< size_t >( d ) )
            return false;
        const TPoint& org = hf.GetOrigin();
        const T cx = hf.GetCellSizeX();
        const T cz = hf.GetCellSizeZ();
        if ( cx <= zero || cz <= zero )
            return false;
        const TPoint rayEnd = localOrigin + localUnitDir * maxDistance;
        const T minX = TTraits::Min( localOrigin.x, rayEnd.x );
        const T maxX = TTraits::Max( localOrigin.x, rayEnd.x );
        const T minZ = TTraits::Min( localOrigin.z, rayEnd.z );
        const T maxZ = TTraits::Max( localOrigin.z, rayEnd.z );
        Int32 i0 = static_cast< Int32 >( TKindTraits::ToFloat64( ( minX - org.x ) / cx ) );
        Int32 i1 = static_cast< Int32 >( TKindTraits::ToFloat64( ( maxX - org.x ) / cx ) );
        Int32 j0 = static_cast< Int32 >( TKindTraits::ToFloat64( ( minZ - org.z ) / cz ) );
        Int32 j1 = static_cast< Int32 >( TKindTraits::ToFloat64( ( maxZ - org.z ) / cz ) );
        if ( i0 < 0 ) i0 = 0;
        if ( j0 < 0 ) j0 = 0;
        if ( i1 > static_cast< Int32 >( w - 2U ) ) i1 = static_cast< Int32 >( w - 2U );
        if ( j1 > static_cast< Int32 >( d - 2U ) ) j1 = static_cast< Int32 >( d - 2U );

        bool anyHit = false;
        T bestDist = maxDistance;
        for ( Int32 j = j0; j <= j1; ++j )
        {
            for ( Int32 i = i0; i <= i1; ++i )
            {
                const UInt32 ui = static_cast< UInt32 >( i );
                const UInt32 uj = static_cast< UInt32 >( j );
                const T x0 = org.x + TTraits::FromInt32( i ) * cx;
                const T x1 = org.x + TTraits::FromInt32( i + 1 ) * cx;
                const T z0 = org.z + TTraits::FromInt32( j ) * cz;
                const T z1 = org.z + TTraits::FromInt32( j + 1 ) * cz;
                const TPoint p00( x0, org.y + heights[ uj * w + ui ], z0 );
                const TPoint p01( x0, org.y + heights[ ( uj + 1U ) * w + ui ], z1 );
                const TPoint p11( x1, org.y + heights[ ( uj + 1U ) * w + ( ui + 1U ) ], z1 );
                const TPoint p10( x1, org.y + heights[ uj * w + ( ui + 1U ) ], z0 );
                const UInt32 triBase = 2U * ( uj * ( w - 1U ) + ui );
                T td = zero; TPoint tp; TVector tn;
                if ( RayCastTriangleLocal( p00, p01, p11, localOrigin, localUnitDir, bestDist, hitBackfaces, td, tp, tn ) && ( !anyHit || td < bestDist ) )
                {
                    anyHit = true; bestDist = td; outDistance = td; outPoint = tp; outNormal = tn; outSubShapeIndex = triBase;
                }
                if ( RayCastTriangleLocal( p00, p11, p10, localOrigin, localUnitDir, bestDist, hitBackfaces, td, tp, tn ) && ( !anyHit || td < bestDist ) )
                {
                    anyHit = true; bestDist = td; outDistance = td; outPoint = tp; outNormal = tn; outSubShapeIndex = triBase + 1U;
                }
            }
        }
        return anyHit;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::ClosestPointOnShape( const CTPhysicsShape< T >& shape,
                                                    const MATH::CTPoint3D< T >& localPoint,
                                                    MATH::CTPoint3D< T >& outClosestPoint,
                                                    MATH::CTVector3D< T >& outNormal,
                                                    T& outDistance,
                                                    UInt32& outSubShapeIndex,
                                                    UInt32 recursionDepth )
{
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef GEOMETRY::CTGeometryTolerance< T > TTolerance;

    const T zero = TTraits::Zero();
    const T one = TTraits::One();
    const T eps = TKindTraits::FromFloat64( 1e-8 );
    outClosestPoint = localPoint;
    outNormal = TVector( zero, one, zero );
    outDistance = zero;
    outSubShapeIndex = 0U;

    if ( recursionDepth >= static_cast< UInt32 >( MaxRecursionDepth ) )
        return false;

    const TPhysicsShapeType st = shape.GetShapeType();

    if ( PHYSICSSHAPE_DECORATED == st )
    {
        const CTPhysicsShape< T >* inner = &shape;
        TTransform3 innerToOuter = TTransform3::Identity();
        if ( !CCollisionDispatchHelpers< T >::UnwrapDecorated( inner, innerToOuter, static_cast< UInt32 >( MaxRecursionDepth ) - recursionDepth ) )
            return false;
        const TTransform3 outerToInner = innerToOuter.Inverse();
        const T scale = CCollisionDispatchHelpers< T >::ExtractUniformScale( innerToOuter );
        TPoint iPt; TVector iNorm; T iDist = zero;
        if ( !ClosestPointOnShape( *inner, outerToInner.TransformPoint( localPoint ), iPt, iNorm, iDist, outSubShapeIndex, recursionDepth + 1U ) )
            return false;
        outClosestPoint = innerToOuter.TransformPoint( iPt );
        outNormal = innerToOuter.rotation.Rotate( iNorm ).Normalized();
        outDistance = iDist * scale;
        return true;
    }

    if ( PHYSICSSHAPE_COMPOUND == st || PHYSICSSHAPE_MUTABLE_COMPOUND == st )
    {
        const GUCEF::vector< typename CTPhysicsCompoundShape< T >::SChild >& children = ( PHYSICSSHAPE_COMPOUND == st )
            ? static_cast< const CTPhysicsCompoundShape< T >& >( shape ).GetChildren()
            : static_cast< const CTPhysicsMutableCompoundShape< T >& >( shape ).GetChildren();
        bool any = false;
        for ( size_t i = 0; i < children.size(); ++i )
        {
            const typename CTPhysicsCompoundShape< T >::SChild& ch = children[ i ];
            if ( ch.shape.IsNULL() )
                continue;
            const TTransform3 invXf = ch.localTransform.Inverse();
            const T scale = CCollisionDispatchHelpers< T >::ExtractUniformScale( ch.localTransform );
            TPoint cPt; TVector cNorm; T cDist = zero; UInt32 cSub = 0U;
            if ( ClosestPointOnShape( *ch.shape, invXf.TransformPoint( localPoint ), cPt, cNorm, cDist, cSub, recursionDepth + 1U ) )
            {
                const T wd = cDist * scale;
                if ( !any || wd < outDistance )
                {
                    any = true;
                    outDistance = wd;
                    outClosestPoint = ch.localTransform.TransformPoint( cPt );
                    outNormal = ch.localTransform.rotation.Rotate( cNorm ).Normalized();
                    outSubShapeIndex = static_cast< UInt32 >( i );
                }
            }
        }
        return any;
    }

    if ( PHYSICSSHAPE_SPHERE == st )
    {
        const T r = static_cast< const CTPhysicsSphereShape< T >& >( shape ).GetRadius();
        const TVector v( localPoint.x, localPoint.y, localPoint.z );
        const T len = v.GetLength();
        if ( len <= r )
        {
            outDistance = zero;
            outClosestPoint = localPoint;
            outNormal = ( len > eps ) ? ( v * ( one / len ) ) : TVector( zero, one, zero );
            return true;
        }
        outNormal = v * ( one / len );
        outClosestPoint = TPoint( outNormal * r );
        outDistance = len - r;
        return true;
    }

    if ( PHYSICSSHAPE_BOX == st )
    {
        const TVector& h = static_cast< const CTPhysicsBoxShape< T >& >( shape ).GetHalfExtents();
        const TPoint clamped(
            TTraits::Max( -h.x, TTraits::Min( h.x, localPoint.x ) ),
            TTraits::Max( -h.y, TTraits::Min( h.y, localPoint.y ) ),
            TTraits::Max( -h.z, TTraits::Min( h.z, localPoint.z ) ) );
        const TVector delta = localPoint - clamped;
        const T len = delta.GetLength();
        outClosestPoint = clamped;
        outDistance = len;
        outNormal = ( len > eps ) ? ( delta * ( one / len ) ) : TVector( zero, one, zero );
        return true;
    }

    if ( PHYSICSSHAPE_CAPSULE == st )
    {
        const CTPhysicsCapsuleShape< T >& cap = static_cast< const CTPhysicsCapsuleShape< T >& >( shape );
        const T r = cap.GetRadius();
        const T hh = cap.GetHalfHeight();
        const T cy = TTraits::Max( -hh, TTraits::Min( hh, localPoint.y ) );
        const TVector v( localPoint.x, localPoint.y - cy, localPoint.z );
        const T len = v.GetLength();
        if ( len <= r )
        {
            outDistance = zero;
            outClosestPoint = localPoint;
            outNormal = ( len > eps ) ? ( v * ( one / len ) ) : TVector( zero, one, zero );
            return true;
        }
        outNormal = v * ( one / len );
        outClosestPoint = TPoint( outNormal.x * r, cy + outNormal.y * r, outNormal.z * r );
        outDistance = len - r;
        return true;
    }

    if ( PHYSICSSHAPE_PLANE == st )
    {
        const CTPhysicsPlaneShape< T >& plane = static_cast< const CTPhysicsPlaneShape< T >& >( shape );
        const TVector& n = plane.GetNormal();
        const T sd = n.Dot( TVector( localPoint.x, localPoint.y, localPoint.z ) ) - plane.GetOffset();
        outNormal = n;
        if ( sd <= zero )
        {
            outDistance = zero;
            outClosestPoint = localPoint;
            return true;
        }
        outDistance = sd;
        outClosestPoint = localPoint - n * sd;
        return true;
    }

    if ( IsConvexShapeType( st ) )
    {
        CPhysicsShapeSupportAdaptor< T > sup;
        sup.Init( shape, TPoint(), TQuat::Identity(), one );
        GEOMETRY::CTPointSupport< T > ptSup( localPoint );
        GEOMETRY::SGjkResult< T > res;
        GEOMETRY::CTGjk< T >::ComputeDistance( sup, ptSup, TTolerance(), GUCEF_NULL, res );
        if ( res.overlapping )
        {
            outDistance = zero;
            outClosestPoint = localPoint;
            outNormal = TVector( zero, one, zero );
            return true;
        }
        outDistance = res.distance;
        outClosestPoint = res.pointOnA;
        outNormal = res.normal;
        return true;
    }

    if ( PHYSICSSHAPE_MESH == st )
    {
        const CTPhysicsMeshShape< T >& mesh = static_cast< const CTPhysicsMeshShape< T >& >( shape );
        const GUCEF::vector< typename CTPhysicsMeshShape< T >::SBvhNode >& nodes = mesh.GetBvhNodes();
        const GUCEF::vector< UInt32 >& prims = mesh.GetBvhPrimitives();
        const GUCEF::vector< TPoint >& verts = mesh.GetVertices();
        const GUCEF::vector< UInt32 >& indices = mesh.GetIndices();
        if ( nodes.empty() || prims.empty() || verts.empty() || indices.size() < 3U )
            return false;
        bool any = false;
        T bestSq = zero;
        UInt32 stack[ 64 ];
        UInt32 stackTop = 0U;
        stack[ stackTop++ ] = 0U;
        while ( stackTop > 0U )
        {
            const UInt32 nodeIdx = stack[ --stackTop ];
            const typename CTPhysicsMeshShape< T >::SBvhNode& node = nodes[ nodeIdx ];
            if ( any && PointAabbSqDist( localPoint, node.bounds ) > bestSq )
                continue;
            if ( node.count > 0U )
            {
                for ( UInt32 k = 0; k < node.count; ++k )
                {
                    const UInt32 triIdx = prims[ node.offset + k ];
                    const size_t base = static_cast< size_t >( triIdx ) * 3U;
                    if ( base + 2U >= indices.size() )
                        continue;
                    const TPoint cp = ClosestPointOnTriangleLocal( localPoint, verts[ indices[ base ] ], verts[ indices[ base + 1U ] ], verts[ indices[ base + 2U ] ] );
                    const TVector d = localPoint - cp;
                    const T dSq = d.GetSquaredLength();
                    if ( !any || dSq < bestSq )
                    {
                        any = true;
                        bestSq = dSq;
                        outClosestPoint = cp;
                        outSubShapeIndex = triIdx;
                    }
                }
            }
            else if ( stackTop + 2U <= 64U )
            {
                stack[ stackTop++ ] = node.offset;
                stack[ stackTop++ ] = nodeIdx + 1U;
            }
        }
        if ( !any )
            return false;
        outDistance = TTraits::Sqrt( bestSq );
        outNormal = ( outDistance > eps ) ? ( ( localPoint - outClosestPoint ) * ( one / outDistance ) ) : TVector( zero, one, zero );
        return true;
    }

    if ( PHYSICSSHAPE_HEIGHTFIELD == st )
    {
        const CTPhysicsHeightFieldShape< T >& hf = static_cast< const CTPhysicsHeightFieldShape< T >& >( shape );
        const UInt32 w = hf.GetWidth();
        const UInt32 d = hf.GetDepth();
        const GUCEF::vector< T >& heights = hf.GetHeights();
        if ( w < 2U || d < 2U || heights.size() < static_cast< size_t >( w ) * static_cast< size_t >( d ) )
            return false;
        const TPoint& org = hf.GetOrigin();
        const T cx = hf.GetCellSizeX();
        const T cz = hf.GetCellSizeZ();
        if ( cx <= zero || cz <= zero )
            return false;
        Int32 ci = static_cast< Int32 >( TKindTraits::ToFloat64( ( localPoint.x - org.x ) / cx ) );
        Int32 cj = static_cast< Int32 >( TKindTraits::ToFloat64( ( localPoint.z - org.z ) / cz ) );
        if ( ci < 0 ) ci = 0; if ( ci > static_cast< Int32 >( w - 2U ) ) ci = static_cast< Int32 >( w - 2U );
        if ( cj < 0 ) cj = 0; if ( cj > static_cast< Int32 >( d - 2U ) ) cj = static_cast< Int32 >( d - 2U );
        const Int32 i0 = ( ci > 0 ) ? ( ci - 1 ) : 0;
        const Int32 j0 = ( cj > 0 ) ? ( cj - 1 ) : 0;
        const Int32 i1 = ( ci + 1 <= static_cast< Int32 >( w - 2U ) ) ? ( ci + 1 ) : static_cast< Int32 >( w - 2U );
        const Int32 j1 = ( cj + 1 <= static_cast< Int32 >( d - 2U ) ) ? ( cj + 1 ) : static_cast< Int32 >( d - 2U );
        bool any = false;
        T bestSq = zero;
        for ( Int32 j = j0; j <= j1; ++j )
        {
            for ( Int32 i = i0; i <= i1; ++i )
            {
                const UInt32 ui = static_cast< UInt32 >( i );
                const UInt32 uj = static_cast< UInt32 >( j );
                const T x0 = org.x + TTraits::FromInt32( i ) * cx;
                const T x1 = org.x + TTraits::FromInt32( i + 1 ) * cx;
                const T z0 = org.z + TTraits::FromInt32( j ) * cz;
                const T z1 = org.z + TTraits::FromInt32( j + 1 ) * cz;
                const TPoint p00( x0, org.y + heights[ uj * w + ui ], z0 );
                const TPoint p01( x0, org.y + heights[ ( uj + 1U ) * w + ui ], z1 );
                const TPoint p11( x1, org.y + heights[ ( uj + 1U ) * w + ( ui + 1U ) ], z1 );
                const TPoint p10( x1, org.y + heights[ uj * w + ( ui + 1U ) ], z0 );
                const UInt32 triBase = 2U * ( uj * ( w - 1U ) + ui );
                const TPoint cp0 = ClosestPointOnTriangleLocal( localPoint, p00, p01, p11 );
                const T sq0 = ( localPoint - cp0 ).GetSquaredLength();
                if ( !any || sq0 < bestSq ) { any = true; bestSq = sq0; outClosestPoint = cp0; outSubShapeIndex = triBase; }
                const TPoint cp1 = ClosestPointOnTriangleLocal( localPoint, p00, p11, p10 );
                const T sq1 = ( localPoint - cp1 ).GetSquaredLength();
                if ( sq1 < bestSq ) { bestSq = sq1; outClosestPoint = cp1; outSubShapeIndex = triBase + 1U; }
            }
        }
        if ( !any )
            return false;
        outDistance = TTraits::Sqrt( bestSq );
        outNormal = ( outDistance > eps ) ? ( ( localPoint - outClosestPoint ) * ( one / outDistance ) ) : TVector( zero, one, zero );
        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTCollisionDispatchTable< T >::Collide( const CTPhysicsShape< T >& shapeA,
                                        const CTPhysicsShape< T >& shapeB,
                                        const TTransform3& transformBInA,
                                        const T& speculativeDistance,
                                        TGjkCache* gjkCache,
                                        TEpa& epaWorkspace,
                                        bool sensorOnly,
                                        TManifold& outManifold,
                                        UInt32 recursionDepth )
{
    const Int32 ia = static_cast< Int32 >( shapeA.GetShapeType() );
    const Int32 ib = static_cast< Int32 >( shapeB.GetShapeType() );
    if ( ia <= 0 || ia >= static_cast< Int32 >( PHYSICSSHAPE_COUNT )
      || ib <= 0 || ib >= static_cast< Int32 >( PHYSICSSHAPE_COUNT ) )
    {
        outManifold.Clear();
        return false;
    }
    return s_table[ ia ][ ib ]( shapeA, shapeB, transformBInA, speculativeDistance, gjkCache, epaWorkspace, sensorOnly, outManifold, recursionDepth );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCollisionDispatchTable< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCollisionDispatchTable< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTCollisionDispatchTable< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
