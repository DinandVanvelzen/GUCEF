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

#include "gucefPHYSICS_CPhysicsConvexDecomposer.h"

#include <cmath>
#include <cfloat>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL TYPES & HELPERS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64 AbsD( Float64 v )
{
    return ( v < 0.0 ) ? -v : v;
}

static Float64 MinD( Float64 a, Float64 b )
{
    return ( a < b ) ? a : b;
}

static Float64 MaxD( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static Float64 GetAxis( const SDecomposerVec3& v, UInt32 axis )
{
    if ( axis == 0U ) return v.x;
    if ( axis == 1U ) return v.y;
    return v.z;
}

static SDecomposerVec3 Sub3( const SDecomposerVec3& a, const SDecomposerVec3& b )
{
    return SDecomposerVec3( a.x - b.x, a.y - b.y, a.z - b.z );
}

static SDecomposerVec3 Add3( const SDecomposerVec3& a, const SDecomposerVec3& b )
{
    return SDecomposerVec3( a.x + b.x, a.y + b.y, a.z + b.z );
}

static SDecomposerVec3 Scale3( const SDecomposerVec3& a, Float64 s )
{
    return SDecomposerVec3( a.x * s, a.y * s, a.z * s );
}

static Float64 Dot3( const SDecomposerVec3& a, const SDecomposerVec3& b )
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static SDecomposerVec3 Cross3( const SDecomposerVec3& a, const SDecomposerVec3& b )
{
    return SDecomposerVec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x );
}

static Float64 LengthSq3( const SDecomposerVec3& a )
{
    return Dot3( a, a );
}

static Float64 Length3( const SDecomposerVec3& a )
{
    return std::sqrt( LengthSq3( a ) );
}

static SDecomposerVec3 Normalize3( const SDecomposerVec3& a, bool& outValid )
{
    const Float64 lenSq = LengthSq3( a );
    if ( lenSq <= 1.0e-30 )
    {
        outValid = false;
        return SDecomposerVec3( 0.0, 0.0, 0.0 );
    }
    outValid = true;
    return Scale3( a, 1.0 / std::sqrt( lenSq ) );
}

static SDecomposerVec3 Lerp3( const SDecomposerVec3& a, const SDecomposerVec3& b, Float64 t )
{
    return SDecomposerVec3(
        a.x + ( b.x - a.x ) * t,
        a.y + ( b.y - a.y ) * t,
        a.z + ( b.z - a.z ) * t );
}

static bool IsLexLess3( const SDecomposerVec3& a, const SDecomposerVec3& b )
{
    if ( a.x != b.x ) return a.x < b.x;
    if ( a.y != b.y ) return a.y < b.y;
    return a.z < b.z;
}

static void ComputeBounds3(
    const GUCEF::vector< SDecomposerVec3 >& pts,
    SDecomposerVec3& outMin,
    SDecomposerVec3& outMax,
    Float64& outDiag )
{
    if ( pts.empty() )
    {
        outMin = SDecomposerVec3();
        outMax = SDecomposerVec3();
        outDiag = 0.0;
        return;
    }

    outMin = pts[ 0 ];
    outMax = pts[ 0 ];
    const size_t n = pts.size();
    for ( size_t i = 1; i < n; ++i )
    {
        outMin.x = MinD( outMin.x, pts[ i ].x );
        outMin.y = MinD( outMin.y, pts[ i ].y );
        outMin.z = MinD( outMin.z, pts[ i ].z );
        outMax.x = MaxD( outMax.x, pts[ i ].x );
        outMax.y = MaxD( outMax.y, pts[ i ].y );
        outMax.z = MaxD( outMax.z, pts[ i ].z );
    }

    outDiag = Length3( Sub3( outMax, outMin ) );
}

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: Internal face record for incremental 3D convex hull construction
struct SHullFace3D
{
    UInt32 a;
    UInt32 b;
    UInt32 c;
    SDecomposerVec3 normal;
    Float64 d;
    bool alive;

    SHullFace3D( void )
        : a( 0U )
        , b( 0U )
        , c( 0U )
        , normal()
        , d( 0.0 )
        , alive( false )
    {}
};

// GUCEF_STRUCT_JUSTIFIED: Internal directed edge pair for horizon boundary extraction
struct SHullEdge3D
{
    UInt32 u;
    UInt32 v;

    SHullEdge3D( void )
        : u( 0U )
        , v( 0U )
    {}

    SHullEdge3D( UInt32 inU, UInt32 inV )
        : u( inU )
        , v( inV )
    {}
};

// GUCEF_STRUCT_JUSTIFIED: Internal triangle representation used during recursive mesh clipping
struct SDecompTri3D
{
    SDecomposerVec3 a;
    SDecomposerVec3 b;
    SDecomposerVec3 c;
    bool isCap;

    SDecompTri3D( void )
        : a()
        , b()
        , c()
        , isCap( false )
    {}

    SDecompTri3D( const SDecomposerVec3& inA, const SDecomposerVec3& inB, const SDecomposerVec3& inC, bool inIsCap )
        : a( inA )
        , b( inB )
        , c( inC )
        , isCap( inIsCap )
    {}
};

// GUCEF_STRUCT_JUSTIFIED: Internal oriented cross-section segment created on a split plane
struct SCutSegment3D
{
    SDecomposerVec3 pEnter;
    SDecomposerVec3 pExit;

    SCutSegment3D( void )
        : pEnter()
        , pExit()
    {}

    SCutSegment3D( const SDecomposerVec3& inEnter, const SDecomposerVec3& inExit )
        : pEnter( inEnter )
        , pExit( inExit )
    {}
};

// GUCEF_STRUCT_JUSTIFIED: Internal working part during VHACD-style priority splitting
struct SDecompWorkPart
{
    GUCEF::vector< SDecompTri3D > tris;
    SConvexHullPart hull;
    Float64 meshVolume;
    Float64 concavity;
    SDecomposerVec3 deepestPoint;
    Float64 deepestInwardDist;
    UInt32 depth;
    bool cannotSplit;

    SDecompWorkPart( void )
        : tris()
        , hull()
        , meshVolume( 0.0 )
        , concavity( 0.0 )
        , deepestPoint()
        , deepestInwardDist( 0.0 )
        , depth( 0U )
        , cannotSplit( false )
    {}
};

/*-------------------------------------------------------------------------*/

static SHullFace3D MakeOrientedFace(
    const GUCEF::vector< SDecomposerVec3 >& pts,
    UInt32 a,
    UInt32 b,
    UInt32 c,
    const SDecomposerVec3& interiorCenter,
    bool& outValid )
{
    SHullFace3D f;
    f.a = a;
    f.b = b;
    f.c = c;

    SDecomposerVec3 nRaw = Cross3( Sub3( pts[ b ], pts[ a ] ), Sub3( pts[ c ], pts[ a ] ) );
    SDecomposerVec3 n = Normalize3( nRaw, outValid );
    if ( !outValid )
    {
        return f;
    }

    /* Orient outward relative to the interior reference point */
    if ( Dot3( n, Sub3( interiorCenter, pts[ a ] ) ) > 0.0 )
    {
        f.b = c;
        f.c = b;
        n = Scale3( n, -1.0 );
    }

    f.normal = n;
    f.d = -Dot3( n, pts[ a ] );
    f.alive = true;
    return f;
}

static bool BuildUniquePoints(
    const GUCEF::vector< SDecomposerVec3 >& input,
    GUCEF::vector< SDecomposerVec3 >& outUnique,
    Float64& outDiag )
{
    outUnique.clear();
    outDiag = 0.0;

    if ( input.size() < 4U )
    {
        return false;
    }

    SDecomposerVec3 bMin;
    SDecomposerVec3 bMax;
    ComputeBounds3( input, bMin, bMax, outDiag );
    if ( outDiag <= 1.0e-12 )
    {
        return false;
    }

    const Float64 dupEps = MaxD( 1.0e-9, outDiag * 1.0e-7 );
    const Float64 dupEpsSq = dupEps * dupEps;

    const size_t n = input.size();
    for ( size_t i = 0; i < n; ++i )
    {
        bool duplicate = false;
        const size_t uCount = outUnique.size();
        for ( size_t j = 0; j < uCount; ++j )
        {
            if ( LengthSq3( Sub3( input[ i ], outUnique[ j ] ) ) <= dupEpsSq )
            {
                duplicate = true;
                break;
            }
        }
        if ( !duplicate )
        {
            outUnique.push_back( input[ i ] );
        }
    }

    return outUnique.size() >= 4U;
}

static bool BuildHullRaw(
    const GUCEF::vector< SDecomposerVec3 >& rawPoints,
    SConvexHullPart& outHull )
{
    outHull.vertices.clear();
    outHull.indices.clear();
    outHull.volume = 0.0;
    outHull.concavity = 0.0;

    GUCEF::vector< SDecomposerVec3 > pts;
    Float64 diag = 0.0;
    if ( !BuildUniquePoints( rawPoints, pts, diag ) )
    {
        return false;
    }

    const size_t n = pts.size();
    const Float64 geomEps = MaxD( 1.0e-9, diag * 1.0e-7 );

    /* 1. Pick deterministic initial non-degenerate tetrahedron */
    UInt32 i0 = 0U;
    for ( size_t i = 1; i < n; ++i )
    {
        if ( IsLexLess3( pts[ i ], pts[ i0 ] ) )
        {
            i0 = static_cast< UInt32 >( i );
        }
    }

    UInt32 i1 = i0;
    Float64 bestDistSq = -1.0;
    for ( size_t i = 0; i < n; ++i )
    {
        if ( i == i0 ) continue;
        const Float64 dSq = LengthSq3( Sub3( pts[ i ], pts[ i0 ] ) );
        if ( dSq > bestDistSq )
        {
            bestDistSq = dSq;
            i1 = static_cast< UInt32 >( i );
        }
    }
    if ( bestDistSq <= geomEps * geomEps )
    {
        return false;
    }

    const SDecomposerVec3 lineDir = Sub3( pts[ i1 ], pts[ i0 ] );
    const Float64 lineLen = Length3( lineDir );
    UInt32 i2 = i0;
    Float64 bestLineDist = -1.0;
    for ( size_t i = 0; i < n; ++i )
    {
        if ( i == i0 || i == i1 ) continue;
        const Float64 d = Length3( Cross3( Sub3( pts[ i ], pts[ i0 ] ), lineDir ) ) / lineLen;
        if ( d > bestLineDist )
        {
            bestLineDist = d;
            i2 = static_cast< UInt32 >( i );
        }
    }
    if ( bestLineDist <= geomEps )
    {
        return false;
    }

    bool planeNormalValid = false;
    const SDecomposerVec3 baseNormal = Normalize3(
        Cross3( Sub3( pts[ i1 ], pts[ i0 ] ), Sub3( pts[ i2 ], pts[ i0 ] ) ),
        planeNormalValid );
    if ( !planeNormalValid )
    {
        return false;
    }

    UInt32 i3 = i0;
    Float64 bestPlaneDist = -1.0;
    for ( size_t i = 0; i < n; ++i )
    {
        if ( i == i0 || i == i1 || i == i2 ) continue;
        const Float64 d = AbsD( Dot3( baseNormal, Sub3( pts[ i ], pts[ i0 ] ) ) );
        if ( d > bestPlaneDist )
        {
            bestPlaneDist = d;
            i3 = static_cast< UInt32 >( i );
        }
    }
    if ( bestPlaneDist <= geomEps )
    {
        return false;
    }

    const SDecomposerVec3 interiorCenter = Scale3(
        Add3( Add3( pts[ i0 ], pts[ i1 ] ), Add3( pts[ i2 ], pts[ i3 ] ) ),
        0.25 );

    GUCEF::vector< SHullFace3D > faces;
    faces.reserve( n * 2 + 8 );

    bool ok = false;
    const UInt32 tet[ 4 ][ 3 ] = {
        { i0, i1, i2 },
        { i0, i2, i3 },
        { i0, i3, i1 },
        { i1, i3, i2 }
    };
    for ( UInt32 f = 0U; f < 4U; ++f )
    {
        const SHullFace3D face = MakeOrientedFace( pts, tet[ f ][ 0 ], tet[ f ][ 1 ], tet[ f ][ 2 ], interiorCenter, ok );
        if ( !ok )
        {
            return false;
        }
        faces.push_back( face );
    }

    GUCEF::vector< UInt8 > used( n, 0U );
    used[ i0 ] = 1U;
    used[ i1 ] = 1U;
    used[ i2 ] = 1U;
    used[ i3 ] = 1U;

    /* 2. Iteratively expand toward the furthest outside point */
    const Float64 planeEps = MaxD( 1.0e-8, diag * 1.0e-6 );
    const Float64 visEps = MaxD( 1.0e-10, diag * 1.0e-8 );
    const size_t maxIters = n * 2U + 32U;

    for ( size_t iter = 0; iter < maxIters; ++iter )
    {
        Float64 maxOutsideDist = planeEps;
        Int32 bestPt = -1;

        const size_t faceCount = faces.size();
        for ( size_t pi = 0; pi < n; ++pi )
        {
            if ( used[ pi ] != 0U ) continue;
            Float64 ptMaxDist = -DBL_MAX;
            for ( size_t fi = 0; fi < faceCount; ++fi )
            {
                if ( !faces[ fi ].alive ) continue;
                const Float64 dist = Dot3( faces[ fi ].normal, pts[ pi ] ) + faces[ fi ].d;
                if ( dist > ptMaxDist )
                {
                    ptMaxDist = dist;
                }
            }
            if ( ptMaxDist > maxOutsideDist )
            {
                maxOutsideDist = ptMaxDist;
                bestPt = static_cast< Int32 >( pi );
            }
        }

        if ( bestPt < 0 )
        {
            break;
        }

        const UInt32 pIdx = static_cast< UInt32 >( bestPt );
        used[ pIdx ] = 1U;
        const SDecomposerVec3& p = pts[ pIdx ];

        /* Find all alive faces visible from p */
        GUCEF::vector< UInt8 > isVisible( faceCount, 0U );
        UInt32 visibleCount = 0U;
        for ( size_t fi = 0; fi < faceCount; ++fi )
        {
            if ( !faces[ fi ].alive ) continue;
            const Float64 dist = Dot3( faces[ fi ].normal, p ) + faces[ fi ].d;
            if ( dist > visEps )
            {
                isVisible[ fi ] = 1U;
                ++visibleCount;
            }
        }

        if ( visibleCount == 0U )
        {
            continue;
        }

        /* Extract directed horizon edges: (u, v) in visible face whose twin (v, u) is in a non-visible alive face */
        GUCEF::vector< SHullEdge3D > horizon;
        for ( size_t fi = 0; fi < faceCount; ++fi )
        {
            if ( isVisible[ fi ] == 0U ) continue;
            const UInt32 triEdges[ 3 ][ 2 ] = {
                { faces[ fi ].a, faces[ fi ].b },
                { faces[ fi ].b, faces[ fi ].c },
                { faces[ fi ].c, faces[ fi ].a }
            };
            for ( UInt32 ei = 0U; ei < 3U; ++ei )
            {
                const UInt32 u = triEdges[ ei ][ 0 ];
                const UInt32 v = triEdges[ ei ][ 1 ];
                bool onHorizon = false;
                for ( size_t fj = 0; fj < faceCount; ++fj )
                {
                    if ( !faces[ fj ].alive || isVisible[ fj ] != 0U ) continue;
                    const SHullFace3D& nf = faces[ fj ];
                    if ( ( nf.a == v && nf.b == u ) ||
                         ( nf.b == v && nf.c == u ) ||
                         ( nf.c == v && nf.a == u ) )
                    {
                        onHorizon = true;
                        break;
                    }
                }
                if ( onHorizon )
                {
                    horizon.push_back( SHullEdge3D( u, v ) );
                }
            }
        }

        if ( horizon.size() < 3U )
        {
            continue;
        }

        /* Verify all candidate new faces are valid before committing mutation */
        GUCEF::vector< SHullFace3D > newFaces;
        newFaces.reserve( horizon.size() );
        bool allValid = true;
        for ( size_t hi = 0; hi < horizon.size(); ++hi )
        {
            bool faceValid = false;
            const SHullFace3D newFace = MakeOrientedFace(
                pts,
                horizon[ hi ].u,
                horizon[ hi ].v,
                pIdx,
                interiorCenter,
                faceValid );
            if ( !faceValid )
            {
                allValid = false;
                break;
            }
            newFaces.push_back( newFace );
        }

        if ( !allValid )
        {
            continue;
        }

        for ( size_t fi = 0; fi < faceCount; ++fi )
        {
            if ( isVisible[ fi ] != 0U )
            {
                faces[ fi ].alive = false;
            }
        }
        for ( size_t ni = 0; ni < newFaces.size(); ++ni )
        {
            faces.push_back( newFaces[ ni ] );
        }
    }

    /* 3. Compact referenced vertices and emit outward CCW triangle indices */
    GUCEF::vector< Int32 > remap( n, -1 );
    const size_t finalFaceCount = faces.size();
    for ( size_t fi = 0; fi < finalFaceCount; ++fi )
    {
        if ( !faces[ fi ].alive ) continue;
        const UInt32 tri[ 3 ] = { faces[ fi ].a, faces[ fi ].b, faces[ fi ].c };
        for ( UInt32 k = 0U; k < 3U; ++k )
        {
            if ( remap[ tri[ k ] ] < 0 )
            {
                remap[ tri[ k ] ] = static_cast< Int32 >( outHull.vertices.size() );
                outHull.vertices.push_back( pts[ tri[ k ] ] );
            }
            outHull.indices.push_back( static_cast< UInt32 >( remap[ tri[ k ] ] ) );
        }
    }

    if ( outHull.vertices.size() < 4U || outHull.indices.size() < 12U )
    {
        outHull.vertices.clear();
        outHull.indices.clear();
        return false;
    }

    outHull.volume = CPhysicsConvexDecomposer::ComputeMeshVolume( outHull.vertices, outHull.indices );
    if ( outHull.volume <= 1.0e-15 )
    {
        outHull.vertices.clear();
        outHull.indices.clear();
        outHull.volume = 0.0;
        return false;
    }

    return true;
}

static bool SelectFarthestPointSubset(
    const GUCEF::vector< SDecomposerVec3 >& src,
    UInt32 targetCount,
    GUCEF::vector< SDecomposerVec3 >& outSubset )
{
    outSubset.clear();
    if ( src.size() <= static_cast< size_t >( targetCount ) )
    {
        outSubset = src;
        return true;
    }
    if ( targetCount < 4U )
    {
        targetCount = 4U;
    }

    const size_t n = src.size();
    GUCEF::vector< UInt8 > chosen( n, 0U );

    /* Start deterministically from lexicographically smallest vertex */
    UInt32 first = 0U;
    for ( size_t i = 1; i < n; ++i )
    {
        if ( IsLexLess3( src[ i ], src[ first ] ) )
        {
            first = static_cast< UInt32 >( i );
        }
    }
    chosen[ first ] = 1U;
    outSubset.push_back( src[ first ] );

    GUCEF::vector< Float64 > minDistSq( n, DBL_MAX );
    for ( size_t i = 0; i < n; ++i )
    {
        minDistSq[ i ] = LengthSq3( Sub3( src[ i ], src[ first ] ) );
    }

    for ( UInt32 k = 1U; k < targetCount; ++k )
    {
        Int32 bestIdx = -1;
        Float64 bestDistSq = -1.0;
        for ( size_t i = 0; i < n; ++i )
        {
            if ( chosen[ i ] != 0U ) continue;
            if ( minDistSq[ i ] > bestDistSq )
            {
                bestDistSq = minDistSq[ i ];
                bestIdx = static_cast< Int32 >( i );
            }
        }
        if ( bestIdx < 0 )
        {
            break;
        }
        chosen[ static_cast< size_t >( bestIdx ) ] = 1U;
        outSubset.push_back( src[ static_cast< size_t >( bestIdx ) ] );
        for ( size_t i = 0; i < n; ++i )
        {
            if ( chosen[ i ] != 0U ) continue;
            const Float64 dSq = LengthSq3( Sub3( src[ i ], src[ static_cast< size_t >( bestIdx ) ] ) );
            if ( dSq < minDistSq[ i ] )
            {
                minDistSq[ i ] = dSq;
            }
        }
    }

    return outSubset.size() >= 4U;
}

static Float64 ComputeTriListSignedVolume( const GUCEF::vector< SDecompTri3D >& tris )
{
    if ( tris.empty() )
    {
        return 0.0;
    }

    const SDecomposerVec3 origin = tris[ 0 ].a;
    Float64 vol6 = 0.0;
    const size_t n = tris.size();
    for ( size_t i = 0; i < n; ++i )
    {
        const SDecomposerVec3 a = Sub3( tris[ i ].a, origin );
        const SDecomposerVec3 b = Sub3( tris[ i ].b, origin );
        const SDecomposerVec3 c = Sub3( tris[ i ].c, origin );
        vol6 += Dot3( a, Cross3( b, c ) );
    }
    return vol6 / 6.0;
}

static void ExtractHullPointsFromTris(
    const GUCEF::vector< SDecompTri3D >& tris,
    GUCEF::vector< SDecomposerVec3 >& outPts )
{
    outPts.clear();
    const size_t n = tris.size();
    outPts.reserve( n * 3 );
    for ( size_t i = 0; i < n; ++i )
    {
        if ( tris[ i ].isCap ) continue;
        outPts.push_back( tris[ i ].a );
        outPts.push_back( tris[ i ].b );
        outPts.push_back( tris[ i ].c );
    }
}

static void ComputeDeepestInwardPoint(
    const GUCEF::vector< SDecompTri3D >& tris,
    const SConvexHullPart& hull,
    SDecomposerVec3& outPoint,
    Float64& outMaxInwardDist )
{
    outPoint = SDecomposerVec3();
    outMaxInwardDist = 0.0;

    if ( hull.indices.size() < 12U || tris.empty() )
    {
        return;
    }

    /* Precompute outward hull face planes */
    const size_t numFaces = hull.indices.size() / 3U;
    GUCEF::vector< SDecomposerVec3 > normals;
    GUCEF::vector< Float64 > ds;
    normals.reserve( numFaces );
    ds.reserve( numFaces );

    for ( size_t fi = 0; fi < numFaces; ++fi )
    {
        const SDecomposerVec3& a = hull.vertices[ hull.indices[ fi * 3U + 0U ] ];
        const SDecomposerVec3& b = hull.vertices[ hull.indices[ fi * 3U + 1U ] ];
        const SDecomposerVec3& c = hull.vertices[ hull.indices[ fi * 3U + 2U ] ];
        bool valid = false;
        const SDecomposerVec3 n = Normalize3( Cross3( Sub3( b, a ), Sub3( c, a ) ), valid );
        if ( valid )
        {
            normals.push_back( n );
            ds.push_back( -Dot3( n, a ) );
        }
    }

    if ( normals.empty() )
    {
        return;
    }

    const size_t validFaces = normals.size();
    const size_t triCount = tris.size();
    for ( size_t ti = 0; ti < triCount; ++ti )
    {
        if ( tris[ ti ].isCap ) continue;
        const SDecomposerVec3 verts[ 3 ] = { tris[ ti ].a, tris[ ti ].b, tris[ ti ].c };
        for ( UInt32 vi = 0U; vi < 3U; ++vi )
        {
            const SDecomposerVec3& p = verts[ vi ];
            Float64 minInward = DBL_MAX;
            for ( size_t fi = 0; fi < validFaces; ++fi )
            {
                /* Outward plane: inside points have signedDist < 0 */
                const Float64 inward = -( Dot3( normals[ fi ], p ) + ds[ fi ] );
                if ( inward < minInward )
                {
                    minInward = inward;
                }
            }
            if ( minInward > outMaxInwardDist )
            {
                outMaxInwardDist = minInward;
                outPoint = p;
            }
        }
    }
}

static void ClipPolyHalfSpace(
    const SDecomposerVec3* inPoly,
    UInt32 inCount,
    UInt32 axis,
    Float64 splitVal,
    bool keepLessOrEqual,
    Float64 snapEps,
    SDecomposerVec3* outPoly,
    UInt32& outCount )
{
    outCount = 0U;
    if ( inCount < 3U )
    {
        return;
    }

    for ( UInt32 i = 0U; i < inCount; ++i )
    {
        const SDecomposerVec3& curr = inPoly[ i ];
        const SDecomposerVec3& next = inPoly[ ( i + 1U ) % inCount ];

        Float64 dc = GetAxis( curr, axis ) - splitVal;
        Float64 dn = GetAxis( next, axis ) - splitVal;
        if ( AbsD( dc ) <= snapEps ) dc = 0.0;
        if ( AbsD( dn ) <= snapEps ) dn = 0.0;

        const bool currIn = keepLessOrEqual ? ( dc <= 0.0 ) : ( dc >= 0.0 );
        const bool nextIn = keepLessOrEqual ? ( dn <= 0.0 ) : ( dn >= 0.0 );

        if ( currIn && nextIn )
        {
            outPoly[ outCount++ ] = next;
        }
        else if ( currIn && !nextIn )
        {
            const Float64 denom = dn - dc;
            if ( AbsD( denom ) > 1.0e-30 )
            {
                outPoly[ outCount++ ] = Lerp3( curr, next, -dc / denom );
            }
        }
        else if ( !currIn && nextIn )
        {
            const Float64 denom = dn - dc;
            if ( AbsD( denom ) > 1.0e-30 )
            {
                outPoly[ outCount++ ] = Lerp3( curr, next, -dc / denom );
            }
            outPoly[ outCount++ ] = next;
        }
    }
}

static void AppendCoplanarCapTris(
    GUCEF::vector< SDecompTri3D >& tris,
    UInt32 axis,
    Float64 splitVal,
    Float64 snapEps )
{
    /* Every directed edge (a -> b) of a triangle in the half-space lying on the split plane
       contributes cap fan triangle (capCenter, b, a). Internal shared edges on the plane
       appear with opposite orientations and cancel exactly in the divergence-theorem volume
       sum, including when coplanar faces exist on the split plane (e.g. L-/U-shape steps). */
    const size_t baseCount = tris.size();
    GUCEF::vector< SCutSegment3D > edges;
    SDecomposerVec3 sum( 0.0, 0.0, 0.0 );
    UInt32 ptCount = 0U;

    for ( size_t i = 0; i < baseCount; ++i )
    {
        const SDecompTri3D& t = tris[ i ];
        const SDecomposerVec3 v[ 3 ] = { t.a, t.b, t.c };
        for ( UInt32 k = 0U; k < 3U; ++k )
        {
            const UInt32 next = ( k + 1U ) % 3U;
            const Float64 dk = GetAxis( v[ k ], axis ) - splitVal;
            const Float64 dn = GetAxis( v[ next ], axis ) - splitVal;
            if ( AbsD( dk ) <= snapEps && AbsD( dn ) <= snapEps )
            {
                if ( LengthSq3( Sub3( v[ next ], v[ k ] ) ) > 1.0e-24 )
                {
                    edges.push_back( SCutSegment3D( v[ next ], v[ k ] ) );
                    sum = Add3( sum, Add3( v[ k ], v[ next ] ) );
                    ptCount += 2U;
                }
            }
        }
    }

    if ( ptCount == 0U )
    {
        return;
    }

    const SDecomposerVec3 capCenter = Scale3( sum, 1.0 / static_cast< Float64 >( ptCount ) );
    const size_t edgeCount = edges.size();
    tris.reserve( baseCount + edgeCount );
    for ( size_t ei = 0; ei < edgeCount; ++ei )
    {
        /* edges[ei].pEnter holds v[next], edges[ei].pExit holds v[k] -> winding (capCenter, b, a) */
        tris.push_back( SDecompTri3D( capCenter, edges[ ei ].pEnter, edges[ ei ].pExit, true ) );
    }
}

static void SplitTrisByAxisPlane(
    const GUCEF::vector< SDecompTri3D >& srcTris,
    UInt32 axis,
    Float64 splitVal,
    Float64 diag,
    GUCEF::vector< SDecompTri3D >& outLeft,
    GUCEF::vector< SDecompTri3D >& outRight )
{
    outLeft.clear();
    outRight.clear();

    const Float64 snapEps = MaxD( 1.0e-9, diag * 1.0e-7 );

    const size_t n = srcTris.size();
    for ( size_t i = 0; i < n; ++i )
    {
        const SDecompTri3D& tri = srcTris[ i ];
        const SDecomposerVec3 v[ 3 ] = { tri.a, tri.b, tri.c };
        Float64 d[ 3 ];
        bool allLeft = true;
        bool allRight = true;

        for ( UInt32 k = 0U; k < 3U; ++k )
        {
            d[ k ] = GetAxis( v[ k ], axis ) - splitVal;
            if ( AbsD( d[ k ] ) <= snapEps )
            {
                d[ k ] = 0.0;
            }
            if ( d[ k ] > 0.0 ) allLeft = false;
            if ( d[ k ] < 0.0 ) allRight = false;
        }

        if ( allLeft && allRight )
        {
            /* Coplanar triangle on split plane: assign to the side matching its outward normal */
            const SDecomposerVec3 triNormal = Cross3( Sub3( tri.b, tri.a ), Sub3( tri.c, tri.a ) );
            if ( GetAxis( triNormal, axis ) >= 0.0 )
            {
                outLeft.push_back( tri );
            }
            else
            {
                outRight.push_back( tri );
            }
            continue;
        }
        if ( allLeft )
        {
            outLeft.push_back( tri );
            continue;
        }
        if ( allRight )
        {
            outRight.push_back( tri );
            continue;
        }

        /* Triangle strictly crosses the plane */
        SDecomposerVec3 leftPoly[ 6 ];
        SDecomposerVec3 rightPoly[ 6 ];
        UInt32 leftCount = 0U;
        UInt32 rightCount = 0U;

        ClipPolyHalfSpace( v, 3U, axis, splitVal, true, snapEps, leftPoly, leftCount );
        ClipPolyHalfSpace( v, 3U, axis, splitVal, false, snapEps, rightPoly, rightCount );

        for ( UInt32 k = 1U; k + 1U < leftCount; ++k )
        {
            outLeft.push_back( SDecompTri3D( leftPoly[ 0 ], leftPoly[ k ], leftPoly[ k + 1U ], tri.isCap ) );
        }
        for ( UInt32 k = 1U; k + 1U < rightCount; ++k )
        {
            outRight.push_back( SDecompTri3D( rightPoly[ 0 ], rightPoly[ k ], rightPoly[ k + 1U ], tri.isCap ) );
        }
    }

    if ( !outLeft.empty() )
    {
        AppendCoplanarCapTris( outLeft, axis, splitVal, snapEps );
    }
    if ( !outRight.empty() )
    {
        AppendCoplanarCapTris( outRight, axis, splitVal, snapEps );
    }
}

static bool FinalizeWorkPart(
    const GUCEF::vector< SDecompTri3D >& tris,
    UInt32 depth,
    bool isClosedLike,
    SDecompWorkPart& outPart )
{
    outPart = SDecompWorkPart();
    outPart.tris = tris;
    outPart.depth = depth;

    GUCEF::vector< SDecomposerVec3 > hullPts;
    ExtractHullPointsFromTris( tris, hullPts );
    if ( hullPts.size() < 4U )
    {
        return false;
    }

    if ( !BuildHullRaw( hullPts, outPart.hull ) )
    {
        return false;
    }

    SDecomposerVec3 bMin;
    SDecomposerVec3 bMax;
    Float64 diag = 0.0;
    ComputeBounds3( outPart.hull.vertices, bMin, bMax, diag );

    ComputeDeepestInwardPoint( tris, outPart.hull, outPart.deepestPoint, outPart.deepestInwardDist );
    const Float64 geomConcavity = ( diag > 1.0e-12 ) ? ( outPart.deepestInwardDist / diag ) : 0.0;

    if ( isClosedLike )
    {
        outPart.meshVolume = AbsD( ComputeTriListSignedVolume( tris ) );
        const Float64 volConcavity = CPhysicsConvexDecomposer::ComputeConcavity( outPart.meshVolume, outPart.hull.volume );
        outPart.concavity = MaxD( volConcavity, geomConcavity * 0.5 );
    }
    else
    {
        outPart.meshVolume = 0.0;
        outPart.concavity = geomConcavity;
    }

    outPart.hull.concavity = outPart.concavity;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CPhysicsConvexDecomposer                           //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPhysicsConvexDecomposer::ComputeConvexHull(
    const GUCEF::vector< SDecomposerVec3 >& points,
    SConvexHullPart& outHull,
    UInt32 maxVertices )
{
    if ( !BuildHullRaw( points, outHull ) )
    {
        return false;
    }

    if ( maxVertices > 0U && outHull.vertices.size() > static_cast< size_t >( maxVertices ) )
    {
        GUCEF::vector< SDecomposerVec3 > subset;
        if ( SelectFarthestPointSubset( outHull.vertices, maxVertices, subset ) )
        {
            SConvexHullPart reduced;
            if ( BuildHullRaw( subset, reduced ) )
            {
                outHull = reduced;
            }
        }
    }

    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsConvexDecomposer::ComputeMeshSignedVolume(
    const GUCEF::vector< SDecomposerVec3 >& vertices,
    const GUCEF::vector< UInt32 >& indices )
{
    if ( vertices.empty() || indices.size() < 3U )
    {
        return 0.0;
    }

    const size_t vCount = vertices.size();
    const size_t numTris = indices.size() / 3U;
    const SDecomposerVec3 origin = vertices[ 0 ];
    Float64 vol6 = 0.0;

    for ( size_t i = 0; i < numTris; ++i )
    {
        const UInt32 ia = indices[ i * 3U + 0U ];
        const UInt32 ib = indices[ i * 3U + 1U ];
        const UInt32 ic = indices[ i * 3U + 2U ];
        if ( ia >= vCount || ib >= vCount || ic >= vCount )
        {
            continue;
        }
        const SDecomposerVec3 a = Sub3( vertices[ ia ], origin );
        const SDecomposerVec3 b = Sub3( vertices[ ib ], origin );
        const SDecomposerVec3 c = Sub3( vertices[ ic ], origin );
        vol6 += Dot3( a, Cross3( b, c ) );
    }

    return vol6 / 6.0;
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsConvexDecomposer::ComputeMeshVolume(
    const GUCEF::vector< SDecomposerVec3 >& vertices,
    const GUCEF::vector< UInt32 >& indices )
{
    return AbsD( ComputeMeshSignedVolume( vertices, indices ) );
}

/*-------------------------------------------------------------------------*/

Float64
CPhysicsConvexDecomposer::ComputeConcavity( Float64 meshVolume, Float64 hullVolume )
{
    if ( hullVolume <= 1.0e-12 || meshVolume < 0.0 )
    {
        return 0.0;
    }
    const Float64 diff = hullVolume - meshVolume;
    if ( diff <= 0.0 )
    {
        return 0.0;
    }
    const Float64 ratio = diff / hullVolume;
    return ( ratio > 1.0 ) ? 1.0 : ratio;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsConvexDecomposer::Decompose(
    const GUCEF::vector< SDecomposerVec3 >& vertices,
    const GUCEF::vector< UInt32 >& indices,
    const SConvexDecomposerConfig& config,
    GUCEF::vector< SConvexHullPart >& outHulls,
    SConvexDecomposerStats* outStats )
{
    outHulls.clear();
    if ( outStats != GUCEF_NULL )
    {
        *outStats = SConvexDecomposerStats();
    }

    if ( vertices.empty() || indices.size() < 3U )
    {
        return false;
    }

    const size_t vCount = vertices.size();
    const size_t rawTriCount = indices.size() / 3U;
    const Float64 signedVol = ComputeMeshSignedVolume( vertices, indices );
    const bool flipWinding = ( signedVol < 0.0 );

    GUCEF::vector< SDecompTri3D > rootTris;
    rootTris.reserve( rawTriCount );
    for ( size_t i = 0; i < rawTriCount; ++i )
    {
        const UInt32 ia = indices[ i * 3U + 0U ];
        const UInt32 ib = indices[ i * 3U + 1U ];
        const UInt32 ic = indices[ i * 3U + 2U ];
        if ( ia >= vCount || ib >= vCount || ic >= vCount )
        {
            continue;
        }
        if ( ia == ib || ib == ic || ic == ia )
        {
            continue;
        }
        if ( flipWinding )
        {
            rootTris.push_back( SDecompTri3D( vertices[ ia ], vertices[ ic ], vertices[ ib ], false ) );
        }
        else
        {
            rootTris.push_back( SDecompTri3D( vertices[ ia ], vertices[ ib ], vertices[ ic ], false ) );
        }
    }

    if ( rootTris.empty() )
    {
        return false;
    }

    const Float64 inputVolume = AbsD( signedVol );
    const Float64 minVol = ( config.minVolume > 0.0 ) ? config.minVolume : 1.0e-9;
    const bool isClosedLike = ( inputVolume > minVol );

    SDecompWorkPart rootPart;
    if ( !FinalizeWorkPart( rootTris, 0U, isClosedLike, rootPart ) )
    {
        return false;
    }

    const UInt32 maxHulls = ( config.maxHulls > 0U ) ? config.maxHulls : 1U;
    const Float64 concavityThresh = ( config.concavityThreshold >= 0.0 ) ? config.concavityThreshold : 0.0;

    GUCEF::vector< SDecompWorkPart > parts;
    parts.push_back( rootPart );

    /* Priority-driven recursive spatial splitting */
    while ( parts.size() < static_cast< size_t >( maxHulls ) )
    {
        Int32 worstIdx = -1;
        Float64 worstScore = -1.0;

        for ( size_t i = 0; i < parts.size(); ++i )
        {
            const SDecompWorkPart& p = parts[ i ];
            if ( p.cannotSplit ) continue;
            if ( p.depth >= config.maxRecursionDepth ) continue;
            if ( p.hull.volume < minVol ) continue;
            if ( p.concavity <= concavityThresh ) continue;

            if ( p.concavity > worstScore )
            {
                worstScore = p.concavity;
                worstIdx = static_cast< Int32 >( i );
            }
        }

        if ( worstIdx < 0 )
        {
            break;
        }

        const SDecompWorkPart parent = parts[ static_cast< size_t >( worstIdx ) ];

        GUCEF::vector< SDecomposerVec3 > parentPts;
        ExtractHullPointsFromTris( parent.tris, parentPts );
        SDecomposerVec3 bMin;
        SDecomposerVec3 bMax;
        Float64 diag = 0.0;
        ComputeBounds3( parentPts, bMin, bMax, diag );

        bool foundBestSplit = false;
        Float64 bestMetric = DBL_MAX;
        SDecompWorkPart bestLeft;
        SDecompWorkPart bestRight;

        const Float64 parentMetric = isClosedLike ? parent.hull.volume : parent.concavity;
        const Float64 improveEps = isClosedLike ? MaxD( 1.0e-9, parent.hull.volume * 1.0e-4 ) : 1.0e-4;

        GUCEF::vector< SDecompTri3D > leftTris;
        GUCEF::vector< SDecompTri3D > rightTris;

        for ( UInt32 axis = 0U; axis < 3U; ++axis )
        {
            const Float64 lo = GetAxis( bMin, axis );
            const Float64 hi = GetAxis( bMax, axis );
            const Float64 extent = hi - lo;
            if ( extent <= MaxD( 1.0e-7, diag * 1.0e-5 ) )
            {
                continue;
            }

            /* Candidate split positions: 7 uniform samples + deepest concave vertex coordinate */
            Float64 candidates[ 8 ];
            UInt32 numCandidates = 0U;
            for ( UInt32 s = 1U; s <= 7U; ++s )
            {
                candidates[ numCandidates++ ] = lo + extent * ( static_cast< Float64 >( s ) / 8.0 );
            }

            if ( parent.deepestInwardDist > 1.0e-9 )
            {
                const Float64 featureCoord = GetAxis( parent.deepestPoint, axis );
                const Float64 margin = extent * 1.0e-3;
                if ( featureCoord > lo + margin && featureCoord < hi - margin )
                {
                    candidates[ numCandidates++ ] = featureCoord;
                }
            }

            for ( UInt32 ci = 0U; ci < numCandidates; ++ci )
            {
                SplitTrisByAxisPlane( parent.tris, axis, candidates[ ci ], diag, leftTris, rightTris );
                if ( leftTris.empty() || rightTris.empty() )
                {
                    continue;
                }

                SDecompWorkPart leftPart;
                if ( !FinalizeWorkPart( leftTris, parent.depth + 1U, isClosedLike, leftPart ) )
                {
                    continue;
                }
                SDecompWorkPart rightPart;
                if ( !FinalizeWorkPart( rightTris, parent.depth + 1U, isClosedLike, rightPart ) )
                {
                    continue;
                }

                Float64 metric = 0.0;
                if ( isClosedLike )
                {
                    metric = leftPart.hull.volume + rightPart.hull.volume;
                }
                else
                {
                    metric = MaxD( leftPart.concavity, rightPart.concavity );
                }

                if ( metric < parentMetric - improveEps && metric < bestMetric )
                {
                    bestMetric = metric;
                    bestLeft = leftPart;
                    bestRight = rightPart;
                    foundBestSplit = true;
                }
            }
        }

        if ( !foundBestSplit )
        {
            parts[ static_cast< size_t >( worstIdx ) ].cannotSplit = true;
            continue;
        }

        parts[ static_cast< size_t >( worstIdx ) ] = bestLeft;
        parts.push_back( bestRight );
    }

    /* Emit final convex hulls respecting vertex budget */
    Float64 totalHullVolume = 0.0;
    Float64 maxConcavity = 0.0;

    outHulls.reserve( parts.size() );
    for ( size_t i = 0; i < parts.size(); ++i )
    {
        SConvexHullPart hull = parts[ i ].hull;
        if ( config.shrinkToMaxVertices &&
             config.maxVerticesPerHull > 0U &&
             hull.vertices.size() > static_cast< size_t >( config.maxVerticesPerHull ) )
        {
            GUCEF::vector< SDecomposerVec3 > subset;
            if ( SelectFarthestPointSubset( hull.vertices, config.maxVerticesPerHull, subset ) )
            {
                SConvexHullPart reduced;
                if ( BuildHullRaw( subset, reduced ) )
                {
                    reduced.concavity = hull.concavity;
                    hull = reduced;
                }
            }
        }

        hull.concavity = parts[ i ].concavity;
        totalHullVolume += hull.volume;
        if ( hull.concavity > maxConcavity )
        {
            maxConcavity = hull.concavity;
        }
        outHulls.push_back( hull );
    }

    if ( outStats != GUCEF_NULL )
    {
        outStats->inputTriangleCount = static_cast< UInt32 >( rootTris.size() );
        outStats->outputHullCount = static_cast< UInt32 >( outHulls.size() );
        outStats->inputVolume = inputVolume;
        outStats->totalHullVolume = totalHullVolume;
        outStats->maxConcavity = maxConcavity;
    }

    return !outHulls.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PHYSICS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
