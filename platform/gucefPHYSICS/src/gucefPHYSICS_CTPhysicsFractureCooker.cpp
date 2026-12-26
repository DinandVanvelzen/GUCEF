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

#include <algorithm>

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#include "gucefPHYSICS_CTPhysicsShapeCooker.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H ? */

#include "gucefPHYSICS_CTPhysicsFractureCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: angle-sorted cap polygon vertex entry for CCW cap construction
template < typename T >
struct SCapAnglePoint
{
    MATH::CTVector3D< T > point;
    T angle;
};

// GUCEF_STRUCT_JUSTIFIED: static comparator for deterministic CCW cap sorting
struct SCapAngleSort
{
    template < typename T >
    static bool Less( const SCapAnglePoint< T >& a, const SCapAnglePoint< T >& b )
    {
        return a.angle < b.angle;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTPhysicsFractureCooker< T >::NextLcg( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return state;
}

template < typename T >
T
CTPhysicsFractureCooker< T >::NextLcgUnit( UInt32& state )
{
    const UInt32 r = ( NextLcg( state ) >> 8 ) & 0x00FFFFFFU;
    return TKind::FromFloat64( static_cast< Float64 >( r ) / 16777216.0 );
}

template < typename T >
void
CTPhysicsFractureCooker< T >::AddUniquePoint( GUCEF::vector< TVector3 >& pts, const TVector3& p, const T& tolSq )
{
    for ( size_t i = 0; i < pts.size(); ++i )
    {
        if ( ( pts[ i ] - p ).GetSquaredLength() <= tolSq )
            return;
    }
    pts.push_back( p );
}

template < typename T >
void
CTPhysicsFractureCooker< T >::GenerateUniformSeeds( const TVector3& halfExtents,
                                                    UInt32 count,
                                                    UInt32 randomSeed,
                                                    GUCEF::vector< TVector3 >& outSites )
{
    outSites.clear();
    outSites.reserve( count );
    UInt32 state = ( randomSeed != 0U ) ? randomSeed : 1337U;
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    const T shrink = TKind::FromFloat64( 0.92 );

    for ( UInt32 i = 0U; i < count; ++i )
    {
        const T ux = ( NextLcgUnit( state ) * two - one ) * shrink;
        const T uy = ( NextLcgUnit( state ) * two - one ) * shrink;
        const T uz = ( NextLcgUnit( state ) * two - one ) * shrink;
        outSites.push_back( TVector3( ux * halfExtents.x, uy * halfExtents.y, uz * halfExtents.z ) );
    }
}

template < typename T >
void
CTPhysicsFractureCooker< T >::GenerateRadialSeeds( const TVector3& halfExtents,
                                                   const TVector3& impactPoint,
                                                   UInt32 ringCount,
                                                   UInt32 sectorsPerRing,
                                                   UInt32 randomSeed,
                                                   GUCEF::vector< TVector3 >& outSites )
{
    outSites.clear();
    UInt32 state = ( randomSeed != 0U ) ? randomSeed : 4242U;
    const T twoPi = TKind::FromFloat64( 6.28318530717958647692 );
    const T maxR = ( halfExtents.x > halfExtents.y ? ( halfExtents.x > halfExtents.z ? halfExtents.x : halfExtents.z ) : ( halfExtents.y > halfExtents.z ? halfExtents.y : halfExtents.z ) );

    outSites.push_back( impactPoint );
    for ( UInt32 ring = 1U; ring <= ringCount; ++ring )
    {
        const T frac = TMathTraits::FromInt32( static_cast< Int32 >( ring ) ) / TMathTraits::FromInt32( static_cast< Int32 >( ringCount + 1U ) );
        const T r = frac * maxR;
        for ( UInt32 sec = 0U; sec < sectorsPerRing; ++sec )
        {
            const T angle = twoPi * ( TMathTraits::FromInt32( static_cast< Int32 >( sec ) ) / TMathTraits::FromInt32( static_cast< Int32 >( sectorsPerRing ) ) )
                          + ( NextLcgUnit( state ) - TKind::FromFloat64( 0.5 ) ) * TKind::FromFloat64( 0.25 );
            const T py = impactPoint.y + ( NextLcgUnit( state ) - TKind::FromFloat64( 0.5 ) ) * halfExtents.y;
            T px = impactPoint.x + TMathTraits::Cos( angle ) * r;
            T pz = impactPoint.z + TMathTraits::Sin( angle ) * r;
            if ( px < -halfExtents.x ) px = -halfExtents.x * TKind::FromFloat64( 0.9 );
            if ( px > halfExtents.x ) px = halfExtents.x * TKind::FromFloat64( 0.9 );
            if ( pz < -halfExtents.z ) pz = -halfExtents.z * TKind::FromFloat64( 0.9 );
            if ( pz > halfExtents.z ) pz = halfExtents.z * TKind::FromFloat64( 0.9 );
            T clampedY = py;
            if ( clampedY < -halfExtents.y ) clampedY = -halfExtents.y * TKind::FromFloat64( 0.9 );
            if ( clampedY > halfExtents.y ) clampedY = halfExtents.y * TKind::FromFloat64( 0.9 );
            outSites.push_back( TVector3( px, clampedY, pz ) );
        }
    }
}

template < typename T >
typename CTPhysicsFractureCooker< T >::SClipPolyhedron
CTPhysicsFractureCooker< T >::CreateBoxPolyhedron( const TVector3& halfExtents )
{
    const T hx = halfExtents.x;
    const T hy = halfExtents.y;
    const T hz = halfExtents.z;

    const TVector3 v[ 8 ] = {
        TVector3( -hx, -hy, -hz ), /* 0 */
        TVector3(  hx, -hy, -hz ), /* 1 */
        TVector3(  hx,  hy, -hz ), /* 2 */
        TVector3( -hx,  hy, -hz ), /* 3 */
        TVector3( -hx, -hy,  hz ), /* 4 */
        TVector3(  hx, -hy,  hz ), /* 5 */
        TVector3(  hx,  hy,  hz ), /* 6 */
        TVector3( -hx,  hy,  hz )  /* 7 */
    };

    /* Outward CCW winding */
    const UInt32 faces[ 6 ][ 4 ] = {
        { 4U, 5U, 6U, 7U }, /* +Z */
        { 1U, 0U, 3U, 2U }, /* -Z */
        { 5U, 1U, 2U, 6U }, /* +X */
        { 0U, 4U, 7U, 3U }, /* -X */
        { 7U, 6U, 2U, 3U }, /* +Y */
        { 0U, 1U, 5U, 4U }  /* -Y */
    };

    SClipPolyhedron poly;
    poly.m_faces.resize( 6U );
    for ( UInt32 f = 0U; f < 6U; ++f )
    {
        poly.m_faces[ f ].m_verts.resize( 4U );
        for ( UInt32 k = 0U; k < 4U; ++k )
            poly.m_faces[ f ].m_verts[ k ] = v[ faces[ f ][ k ] ];
        poly.m_faces[ f ].m_meta.m_isInternal = false;
        poly.m_faces[ f ].m_meta.m_materialId = 0U;
    }
    return poly;
}

template < typename T >
void
CTPhysicsFractureCooker< T >::ClipPolyhedronByPlane( SClipPolyhedron& poly,
                                                     const TVector3& planeNormal,
                                                     const T& planeOffset,
                                                     UInt32 internalMaterialId )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = TKind::FromFloat64( 1e-5 );
    const T tolSq = TKind::FromFloat64( 1e-7 );

    GUCEF::vector< SClipFace > outFaces;
    GUCEF::vector< TVector3 > capPoints;

    for ( size_t fi = 0; fi < poly.m_faces.size(); ++fi )
    {
        const SClipFace& face = poly.m_faces[ fi ];
        const size_t nVerts = face.m_verts.size();
        if ( nVerts < 3U )
            continue;

        GUCEF::vector< TVector3 > newVerts;
        for ( size_t i = 0; i < nVerts; ++i )
        {
            const TVector3& a = face.m_verts[ i ];
            const TVector3& b = face.m_verts[ ( i + 1U ) % nVerts ];
            const T da = planeNormal.Dot( a ) - planeOffset;
            const T db = planeNormal.Dot( b ) - planeOffset;
            const bool aIn = ( da <= eps );
            const bool bIn = ( db <= eps );

            if ( aIn )
            {
                AddUniquePoint( newVerts, a, tolSq );
                if ( ( da < zero ? -da : da ) <= eps )
                    AddUniquePoint( capPoints, a, tolSq );
            }
            if ( aIn != bIn )
            {
                const T denom = da - db;
                if ( ( denom < zero ? -denom : denom ) > TKind::FromFloat64( 1e-6 ) )
                {
                    const T t = da / denom;
                    const TVector3 hit = a + ( b - a ) * t;
                    AddUniquePoint( newVerts, hit, tolSq );
                    AddUniquePoint( capPoints, hit, tolSq );
                }
            }
        }

        if ( newVerts.size() >= 3U )
        {
            SClipFace nf;
            nf.m_verts = newVerts;
            nf.m_meta = face.m_meta;
            outFaces.push_back( nf );
        }
    }

    if ( capPoints.size() >= 3U )
    {
        TVector3 cen;
        for ( size_t i = 0; i < capPoints.size(); ++i )
            cen += capPoints[ i ];
        cen = cen / TMathTraits::FromInt32( static_cast< Int32 >( capPoints.size() ) );

        const TVector3 ref = ( ( planeNormal.x < zero ? -planeNormal.x : planeNormal.x ) < TKind::FromFloat64( 0.9 ) )
                           ? TVector3( one, zero, zero )
                           : TVector3( zero, one, zero );
        const TVector3 u = planeNormal.Cross( ref ).Normalized();
        const TVector3 v = planeNormal.Cross( u ).Normalized();

        GUCEF::vector< SCapAnglePoint< T > > sorted( capPoints.size() );
        for ( size_t i = 0; i < capPoints.size(); ++i )
        {
            const TVector3 rel = capPoints[ i ] - cen;
            sorted[ i ].point = capPoints[ i ];
            sorted[ i ].angle = TMathTraits::Atan2( rel.Dot( v ), rel.Dot( u ) );
        }
        std::sort( sorted.begin(), sorted.end(), SCapAngleSort::Less< T > );

        SClipFace capFace;
        capFace.m_verts.resize( sorted.size() );
        for ( size_t i = 0; i < sorted.size(); ++i )
            capFace.m_verts[ i ] = sorted[ i ].point;
        capFace.m_meta.m_isInternal = true;
        capFace.m_meta.m_materialId = internalMaterialId;
        outFaces.push_back( capFace );
    }

    poly.m_faces = outFaces;
}

template < typename T >
bool
CTPhysicsFractureCooker< T >::ComputePolyhedronVolumeAndCentroid( const SClipPolyhedron& poly,
                                                                  T& outVolume,
                                                                  TVector3& outCentroid )
{
    const T zero = TMathTraits::Zero();
    const T oneSixth = TMathTraits::One() / TMathTraits::FromInt32( 6 );
    const T oneFourth = TKind::FromFloat64( 0.25 );
    outVolume = zero;
    outCentroid = TVector3();

    TVector3 refPt;
    UInt32 totalVerts = 0U;
    for ( size_t fi = 0; fi < poly.m_faces.size(); ++fi )
    {
        for ( size_t vi = 0; vi < poly.m_faces[ fi ].m_verts.size(); ++vi )
        {
            refPt += poly.m_faces[ fi ].m_verts[ vi ];
            ++totalVerts;
        }
    }
    if ( totalVerts < 4U )
        return false;
    refPt = refPt / TMathTraits::FromInt32( static_cast< Int32 >( totalVerts ) );

    T volSum = zero;
    TVector3 cenSum;
    for ( size_t fi = 0; fi < poly.m_faces.size(); ++fi )
    {
        const GUCEF::vector< TVector3 >& verts = poly.m_faces[ fi ].m_verts;
        if ( verts.size() < 3U )
            continue;
        const TVector3 a = verts[ 0 ] - refPt;
        for ( size_t k = 1; k + 1U < verts.size(); ++k )
        {
            const TVector3 b = verts[ k ] - refPt;
            const TVector3 c = verts[ k + 1U ] - refPt;
            const T tetVol = a.Dot( b.Cross( c ) ) * oneSixth;
            volSum += tetVol;
            cenSum += ( refPt + ( verts[ 0 ] + verts[ k ] + verts[ k + 1U ] - refPt * TMathTraits::FromInt32( 3 ) ) * oneFourth ) * tetVol;
        }
    }

    if ( volSum <= TKind::FromFloat64( 1e-5 ) )
        return false;
    outVolume = volSum;
    outCentroid = cenSum / volSum;
    return true;
}

template < typename T >
bool
CTPhysicsFractureCooker< T >::CookPolyhedronChunk( const SClipPolyhedron& poly,
                                                   const T& density,
                                                   TChunk& outChunk )
{
    T volume = TMathTraits::Zero();
    TVector3 centroid;
    if ( !ComputePolyhedronVolumeAndCentroid( poly, volume, centroid ) )
        return false;

    const T tolSq = TKind::FromFloat64( 1e-6 );
    GUCEF::vector< TVector3 > uniqueVerts;
    for ( size_t fi = 0; fi < poly.m_faces.size(); ++fi )
    {
        for ( size_t vi = 0; vi < poly.m_faces[ fi ].m_verts.size(); ++vi )
            AddUniquePoint( uniqueVerts, poly.m_faces[ fi ].m_verts[ vi ], tolSq );
    }
    if ( uniqueVerts.size() < 4U )
        return false;

    GUCEF::vector< TPoint3 > localPts;
    localPts.reserve( uniqueVerts.size() );
    for ( size_t i = 0; i < uniqueVerts.size(); ++i )
    {
        const TVector3 lp = uniqueVerts[ i ] - centroid;
        localPts.push_back( TPoint3( lp.x, lp.y, lp.z ) );
    }

    CTPhysicsShapeDesc< T > desc = CTPhysicsShapeDesc< T >::ConvexHullPoints( localPts );
    typename CTPhysicsShape< T >::TPhysicsShapePtr cookedShape;
    if ( PHYSICSRESULT_SUCCESS != CTPhysicsShapeCooker< T >::Cook( desc, cookedShape ) || cookedShape.GetPointerAlways() == GUCEF_NULL )
        return false;

    outChunk = TChunk();
    outChunk.m_isLeaf = true;
    outChunk.m_shape = cookedShape;
    outChunk.m_restLocalTransform.position = centroid;
    outChunk.m_volume = volume;
    outChunk.m_restMassProperties = cookedShape->GetUnitMassProperties().ScaledByDensity( density );
    outChunk.m_faceMeta.reserve( poly.m_faces.size() );
    for ( size_t fi = 0; fi < poly.m_faces.size(); ++fi )
        outChunk.m_faceMeta.push_back( poly.m_faces[ fi ].m_meta );
    return true;
}

template < typename T >
bool
CTPhysicsFractureCooker< T >::FracturePlanarSlice( const TVector3& sourceHalfExtents,
                                                   const TVector3& planeNormal,
                                                   const T& planeOffset,
                                                   const T& density,
                                                   TCollection& outCollection,
                                                   UInt32 internalMaterialId )
{
    outCollection.Clear();
    outCollection.SetDensity( density );
    const T nLen = planeNormal.GetLength();
    if ( nLen <= TKind::FromFloat64( 1e-6 ) )
        return false;
    const TVector3 n = planeNormal / nLen;

    SClipPolyhedron front = CreateBoxPolyhedron( sourceHalfExtents );
    ClipPolyhedronByPlane( front, n, planeOffset, internalMaterialId );
    TChunk chFront;
    if ( CookPolyhedronChunk( front, density, chFront ) )
        outCollection.AddChunk( chFront );

    SClipPolyhedron back = CreateBoxPolyhedron( sourceHalfExtents );
    ClipPolyhedronByPlane( back, -n, -planeOffset, internalMaterialId );
    TChunk chBack;
    if ( CookPolyhedronChunk( back, density, chBack ) )
        outCollection.AddChunk( chBack );

    return outCollection.GetChunkCount() >= 2U;
}

template < typename T >
bool
CTPhysicsFractureCooker< T >::FractureVoronoi( const TVector3& sourceHalfExtents,
                                               const GUCEF::vector< TVector3 >& seedSites,
                                               const T& density,
                                               TCollection& outCollection,
                                               UInt32 internalMaterialId )
{
    outCollection.Clear();
    outCollection.SetDensity( density );
    if ( seedSites.size() < 2U )
        return false;

    const T half = TKind::FromFloat64( 0.5 );
    const T eps = TKind::FromFloat64( 1e-5 );

    for ( size_t i = 0; i < seedSites.size(); ++i )
    {
        SClipPolyhedron cell = CreateBoxPolyhedron( sourceHalfExtents );
        for ( size_t j = 0; j < seedSites.size(); ++j )
        {
            if ( i == j )
                continue;
            const TVector3 diff = seedSites[ j ] - seedSites[ i ];
            const T dLen = diff.GetLength();
            if ( dLen <= eps )
                continue;
            const TVector3 n = diff / dLen;
            const TVector3 mid = ( seedSites[ i ] + seedSites[ j ] ) * half;
            const T offset = n.Dot( mid );
            ClipPolyhedronByPlane( cell, n, offset, internalMaterialId );
            if ( cell.m_faces.size() < 4U )
                break;
        }
        TChunk chunk;
        if ( CookPolyhedronChunk( cell, density, chunk ) )
            outCollection.AddChunk( chunk );
    }

    return outCollection.GetChunkCount() >= 1U;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsFractureCooker< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsFractureCooker< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsFractureCooker< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
