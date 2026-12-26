/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#include <math.h>
#include <algorithm>

#ifndef GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#include "gucefGEOMETRY_PolygonTriangulation.h"
#define GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#endif /* GUCEF_GEOMETRY_POLYGONTRIANGULATION_H ? */

#ifndef GUCEF_GEOMETRY_CWALKABLEMESH_H
#include "gucefGEOMETRY_CWalkableMesh.h"
#define GUCEF_GEOMETRY_CWALKABLEMESH_H
#endif /* GUCEF_GEOMETRY_CWALKABLEMESH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace WalkableMeshInternal {

static const Float32 kPi = 3.14159265358979323846f;

struct SHeapItem
{
    Float32 f;
    UInt32 polyIndex;
};

static void
HeapPush( GUCEF::vector< SHeapItem >& heap, Float32 f, UInt32 polyIndex )
{
    SHeapItem item;
    item.f = f;
    item.polyIndex = polyIndex;
    heap.push_back( item );

    size_t i = heap.size() - 1U;
    while ( i > 0U )
    {
        const size_t parent = ( i - 1U ) >> 1;
        if ( heap[ parent ].f <= heap[ i ].f )
            break;
        const SHeapItem tmp = heap[ parent ];
        heap[ parent ] = heap[ i ];
        heap[ i ] = tmp;
        i = parent;
    }
}

static SHeapItem
HeapPop( GUCEF::vector< SHeapItem >& heap )
{
    const SHeapItem top = heap[ 0 ];
    const SHeapItem last = heap.back();
    heap.pop_back();
    if ( !heap.empty() )
    {
        heap[ 0 ] = last;
        size_t i = 0U;
        const size_t count = heap.size();
        for ( ;; )
        {
            const size_t left = ( i << 1 ) + 1U;
            const size_t right = left + 1U;
            size_t smallest = i;
            if ( left < count && heap[ left ].f < heap[ smallest ].f )
                smallest = left;
            if ( right < count && heap[ right ].f < heap[ smallest ].f )
                smallest = right;
            if ( smallest == i )
                break;
            const SHeapItem tmp = heap[ i ];
            heap[ i ] = heap[ smallest ];
            heap[ smallest ] = tmp;
            i = smallest;
        }
    }
    return top;
}

static Float32
Dist3( const MATH::TFloat32Point3D& a, const MATH::TFloat32Point3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dy = b.y - a.y;
    const Float32 dz = b.z - a.z;
    return static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
}

static Float32
DistSqXZ( const MATH::TFloat32Point3D& a, const MATH::TFloat32Point3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dz = b.z - a.z;
    return dx * dx + dz * dz;
}

/** Signed 2D area in XZ plane: positive when (a, b, c) turns CCW in (x, z) coordinates */
static Float32
TriAreaXZ( Float32 ax, Float32 az, Float32 bx, Float32 bz, Float32 cx, Float32 cz )
{
    const Float32 abx = bx - ax;
    const Float32 abz = bz - az;
    const Float32 acx = cx - ax;
    const Float32 acz = cz - az;
    return abx * acz - abz * acx;
}

static bool
SameVertexPos( const MATH::TFloat32Point3D& a, const MATH::TFloat32Point3D& b, Float32 epsSq )
{
    const Float32 dx = a.x - b.x;
    const Float32 dy = a.y - b.y;
    const Float32 dz = a.z - b.z;
    return ( dx * dx + dy * dy + dz * dz ) <= epsSq;
}

static MATH::TFloat32Point3D
ClosestPointOnSegmentXZ( const MATH::TFloat32Point3D& p, const MATH::TFloat32Point3D& a, const MATH::TFloat32Point3D& b )
{
    const Float32 abx = b.x - a.x;
    const Float32 abz = b.z - a.z;
    const Float32 lenSq = abx * abx + abz * abz;
    if ( lenSq <= 1e-12f )
        return a;
    Float32 t = ( ( p.x - a.x ) * abx + ( p.z - a.z ) * abz ) / lenSq;
    if ( t < 0.0f ) t = 0.0f;
    else if ( t > 1.0f ) t = 1.0f;
    return MATH::TFloat32Point3D( a.x + abx * t, a.y + ( b.y - a.y ) * t, a.z + abz * t );
}

static bool
SegmentIntersectXZ( Float32 ax, Float32 az, Float32 bx, Float32 bz,
                    Float32 cx, Float32 cz, Float32 dx, Float32 dz,
                    Float32& outT )
{
    const Float32 rX = bx - ax;
    const Float32 rZ = bz - az;
    const Float32 sX = dx - cx;
    const Float32 sZ = dz - cz;
    const Float32 denom = rX * sZ - rZ * sX;
    if ( fabs( denom ) <= 1e-8f )
        return false;
    const Float32 qpx = cx - ax;
    const Float32 qpz = cz - az;
    const Float32 t = ( qpx * sZ - qpz * sX ) / denom;
    const Float32 u = ( qpx * rZ - qpz * rX ) / denom;
    if ( t >= -1e-5f && t <= 1.0f + 1e-5f && u >= -1e-5f && u <= 1.0f + 1e-5f )
    {
        outT = t < 0.0f ? 0.0f : ( t > 1.0f ? 1.0f : t );
        return true;
    }
    return false;
}

static UInt64
MakeUndirectedEdgeKey( UInt32 a, UInt32 b )
{
    const UInt32 lo = a < b ? a : b;
    const UInt32 hi = a < b ? b : a;
    return ( static_cast< UInt64 >( lo ) << 32 ) | static_cast< UInt64 >( hi );
}

struct SEdgeRef
{
    UInt64 key;
    UInt32 polyIndex;
    UInt32 edgeIndex;

    bool operator<( const SEdgeRef& other ) const
    {
        if ( key != other.key ) return key < other.key;
        if ( polyIndex != other.polyIndex ) return polyIndex < other.polyIndex;
        return edgeIndex < other.edgeIndex;
    }
};

struct SCellKey3D
{
    Int32 x;
    Int32 y;
    Int32 z;

    bool operator<( const SCellKey3D& other ) const
    {
        if ( x != other.x ) return x < other.x;
        if ( y != other.y ) return y < other.y;
        return z < other.z;
    }
};

struct SPolyCollectorVisitor
{
    const CTDynamicAabbTree< Float32, UInt32 >* tree;
    GUCEF::vector< UInt32 >* outPolys;

    bool Visit( Int32 proxyId )
    {
        outPolys->push_back( tree->GetUserData( proxyId ) );
        return true;
    }
};

static CTAxisAlignedBox3D< Float32 >
MakeBox( const MATH::TFloat32Point3D& minPt, const MATH::TFloat32Point3D& maxPt )
{
    CTAxisAlignedBox3D< Float32 > box;
    box.min = minPt;
    box.max = maxPt;
    return box;
}

static MATH::TFloat32Point3D
ComputePolygonNormal( const GUCEF::vector< MATH::TFloat32Point3D >& verts, const GUCEF::vector< UInt32 >& indices )
{
    Float32 nx = 0.0f, ny = 0.0f, nz = 0.0f;
    const size_t vc = indices.size();
    for ( size_t i = 0U; i < vc; ++i )
    {
        const MATH::TFloat32Point3D& a = verts[ indices[ i ] ];
        const MATH::TFloat32Point3D& b = verts[ indices[ ( i + 1U ) % vc ] ];
        nx += ( a.y - b.y ) * ( a.z + b.z );
        ny += ( a.z - b.z ) * ( a.x + b.x );
        nz += ( a.x - b.x ) * ( a.y + b.y );
    }
    const Float32 len = static_cast< Float32 >( sqrt( nx * nx + ny * ny + nz * nz ) );
    if ( len <= 1e-6f )
        return MATH::TFloat32Point3D( 0.0f, 1.0f, 0.0f );
    /* Ensure normal points toward +Y for consistent slope/coplanarity checks */
    const Float32 inv = ( ny < 0.0f ? -1.0f : 1.0f ) / len;
    return MATH::TFloat32Point3D( nx * inv, ny * inv, nz * inv );
}

static bool
IsConvexXZ( const GUCEF::vector< MATH::TFloat32Point3D >& verts, const GUCEF::vector< UInt32 >& indices )
{
    const size_t vc = indices.size();
    if ( vc < 3U )
        return false;
    bool hasPos = false;
    bool hasNeg = false;
    for ( size_t i = 0U; i < vc; ++i )
    {
        const MATH::TFloat32Point3D& a = verts[ indices[ i ] ];
        const MATH::TFloat32Point3D& b = verts[ indices[ ( i + 1U ) % vc ] ];
        const MATH::TFloat32Point3D& c = verts[ indices[ ( i + 2U ) % vc ] ];
        const Float32 area = TriAreaXZ( a.x, a.z, b.x, b.z, c.x, c.z );
        if ( area > 1e-5f ) hasPos = true;
        else if ( area < -1e-5f ) hasNeg = true;
        if ( hasPos && hasNeg )
            return false;
    }
    return hasPos || hasNeg;
}

struct SVoxelSpan
{
    Float32 yMin;
    Float32 yMax;
    bool walkable;
    bool eroded;
};

static bool
PointInTriangle2D( Float32 px, Float32 pz,
                   Float32 ax, Float32 az,
                   Float32 bx, Float32 bz,
                   Float32 cx, Float32 cz,
                   Float32& outBaryA, Float32& outBaryB, Float32& outBaryC )
{
    const Float32 denom = ( bz - cz ) * ( ax - cx ) + ( cx - bx ) * ( az - cz );
    if ( fabs( denom ) <= 1e-8f )
        return false;
    const Float32 inv = 1.0f / denom;
    const Float32 a = ( ( bz - cz ) * ( px - cx ) + ( cx - bx ) * ( pz - cz ) ) * inv;
    const Float32 b = ( ( cz - az ) * ( px - cx ) + ( ax - cx ) * ( pz - cz ) ) * inv;
    const Float32 c = 1.0f - a - b;
    const Float32 eps = -1e-4f;
    if ( a >= eps && b >= eps && c >= eps )
    {
        outBaryA = a;
        outBaryB = b;
        outBaryC = c;
        return true;
    }
    return false;
}

static bool
SpanListHasWalkableNear( const GUCEF::vector< SVoxelSpan >& spans, Float32 y, Float32 maxClimb )
{
    for ( size_t s = 0U; s < spans.size(); ++s )
    {
        if ( spans[ s ].walkable && fabs( spans[ s ].yMax - y ) <= maxClimb )
            return true;
    }
    return false;
}

static Int32
FindClosestWalkableSpan( const GUCEF::vector< SVoxelSpan >& spans, Float32 y, Float32 maxClimb )
{
    Int32 bestIdx = -1;
    Float32 bestDiff = maxClimb + 1e-4f;
    for ( size_t s = 0U; s < spans.size(); ++s )
    {
        if ( spans[ s ].walkable && !spans[ s ].eroded )
        {
            const Float32 diff = static_cast< Float32 >( fabs( spans[ s ].yMax - y ) );
            if ( diff <= bestDiff )
            {
                bestDiff = diff;
                bestIdx = static_cast< Int32 >( s );
            }
        }
    }
    return bestIdx;
}

} /* namespace WalkableMeshInternal */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWalkableMesh::CWalkableMesh( void )
    : m_vertices()
    , m_polygons()
    , m_offMeshLinks()
    , m_dynamicObstacles()
    , m_areaModifiers()
    , m_polyTree()
    , m_nextLinkId( 1U )
    , m_nextObstacleId( 1U )
    , m_nextModifierId( 1U )
{
}

CWalkableMesh::~CWalkableMesh()
{
}

void
CWalkableMesh::Clear( void )
{
    m_vertices.clear();
    m_polygons.clear();
    m_offMeshLinks.clear();
    m_dynamicObstacles.clear();
    m_areaModifiers.clear();
    m_polyTree.Clear();
}

UInt32
CWalkableMesh::AddVertex( const MATH::TFloat32Point3D& v )
{
    m_vertices.push_back( v );
    return static_cast< UInt32 >( m_vertices.size() - 1U );
}

void
CWalkableMesh::UpdatePolygonMetadata( SWalkablePolygon& poly )
{
    const size_t vc = poly.vertexIndices.size();
    if ( 0U == vc )
        return;

    const MATH::TFloat32Point3D& v0 = m_vertices[ poly.vertexIndices[ 0 ] ];
    Float32 minX = v0.x, minY = v0.y, minZ = v0.z;
    Float32 maxX = v0.x, maxY = v0.y, maxZ = v0.z;
    Float32 cx = 0.0f, cy = 0.0f, cz = 0.0f;

    for ( size_t i = 0U; i < vc; ++i )
    {
        const MATH::TFloat32Point3D& v = m_vertices[ poly.vertexIndices[ i ] ];
        cx += v.x; cy += v.y; cz += v.z;
        if ( v.x < minX ) minX = v.x;
        if ( v.y < minY ) minY = v.y;
        if ( v.z < minZ ) minZ = v.z;
        if ( v.x > maxX ) maxX = v.x;
        if ( v.y > maxY ) maxY = v.y;
        if ( v.z > maxZ ) maxZ = v.z;
    }

    const Float32 inv = 1.0f / static_cast< Float32 >( vc );
    poly.centroid = MATH::TFloat32Point3D( cx * inv, cy * inv, cz * inv );
    poly.aabbMin = MATH::TFloat32Point3D( minX, minY, minZ );
    poly.aabbMax = MATH::TFloat32Point3D( maxX, maxY, maxZ );
}

UInt32
CWalkableMesh::AddConvexPolygon( const UInt32* vertexIndices,
                                 UInt32 vertexCount,
                                 UInt32 areaFlags,
                                 Float32 costMultiplier )
{
    if ( GUCEF_NULL == vertexIndices || vertexCount < 3U )
        return SWalkablePolygon::InvalidPoly;

    for ( UInt32 i = 0U; i < vertexCount; ++i )
    {
        if ( vertexIndices[ i ] >= m_vertices.size() )
            return SWalkablePolygon::InvalidPoly;
    }

    SWalkablePolygon poly;
    poly.vertexIndices.assign( vertexIndices, vertexIndices + vertexCount );
    poly.neighborPolys.assign( vertexCount, SWalkablePolygon::InvalidPoly );
    poly.baseAreaFlags = areaFlags;
    poly.baseCostMultiplier = costMultiplier > 0.001f ? costMultiplier : 0.001f;
    poly.areaFlags = areaFlags;
    poly.costMultiplier = poly.baseCostMultiplier;
    UpdatePolygonMetadata( poly );

    const UInt32 polyIndex = static_cast< UInt32 >( m_polygons.size() );
    m_polygons.push_back( poly );
    m_polyTree.CreateProxy( WalkableMeshInternal::MakeBox( poly.aabbMin, poly.aabbMax ), polyIndex );
    return polyIndex;
}

void
CWalkableMesh::RebuildSpatialIndex( void )
{
    m_polyTree.Clear();
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        const SWalkablePolygon& poly = m_polygons[ p ];
        m_polyTree.CreateProxy( WalkableMeshInternal::MakeBox( poly.aabbMin, poly.aabbMax ), static_cast< UInt32 >( p ) );
    }
}

void
CWalkableMesh::QueryPolygonsInBounds( const MATH::TFloat32Point3D& minCorner,
                                      const MATH::TFloat32Point3D& maxCorner,
                                      GUCEF::vector< UInt32 >& outPolys ) const
{
    outPolys.clear();
    WalkableMeshInternal::SPolyCollectorVisitor visitor;
    visitor.tree = &m_polyTree;
    visitor.outPolys = &outPolys;
    m_polyTree.Query( WalkableMeshInternal::MakeBox( minCorner, maxCorner ), visitor );
}

void
CWalkableMesh::RebuildAdjacency( Float32 vertexWeldEpsilon )
{
    const Float32 epsSq = vertexWeldEpsilon > 0.0f ? ( vertexWeldEpsilon * vertexWeldEpsilon ) : 0.0f;

    /* O(V log V) quantized spatial-cell bucketing vertex weld */
    if ( epsSq > 0.0f && !m_vertices.empty() )
    {
        const Float32 cellSize = vertexWeldEpsilon > 1e-6f ? vertexWeldEpsilon : 1e-6f;
        const Float32 invCell = 1.0f / cellSize;

        GUCEF::vector< MATH::TFloat32Point3D > welded;
        GUCEF::vector< UInt32 > remap( m_vertices.size(), 0U );
        GUCEF::map< WalkableMeshInternal::SCellKey3D, GUCEF::vector< UInt32 > > buckets;
        welded.reserve( m_vertices.size() );

        for ( size_t i = 0U; i < m_vertices.size(); ++i )
        {
            const MATH::TFloat32Point3D& v = m_vertices[ i ];
            WalkableMeshInternal::SCellKey3D key;
            key.x = static_cast< Int32 >( floor( v.x * invCell ) );
            key.y = static_cast< Int32 >( floor( v.y * invCell ) );
            key.z = static_cast< Int32 >( floor( v.z * invCell ) );

            UInt32 found = 0xFFFFFFFFU;
            for ( Int32 dz = -1; dz <= 1 && 0xFFFFFFFFU == found; ++dz )
            {
                for ( Int32 dy = -1; dy <= 1 && 0xFFFFFFFFU == found; ++dy )
                {
                    for ( Int32 dx = -1; dx <= 1 && 0xFFFFFFFFU == found; ++dx )
                    {
                        WalkableMeshInternal::SCellKey3D nKey;
                        nKey.x = key.x + dx;
                        nKey.y = key.y + dy;
                        nKey.z = key.z + dz;
                        GUCEF::map< WalkableMeshInternal::SCellKey3D, GUCEF::vector< UInt32 > >::const_iterator it = buckets.find( nKey );
                        if ( it == buckets.end() )
                            continue;
                        const GUCEF::vector< UInt32 >& list = it->second;
                        for ( size_t k = 0U; k < list.size(); ++k )
                        {
                            if ( WalkableMeshInternal::SameVertexPos( v, welded[ list[ k ] ], epsSq ) )
                            {
                                found = list[ k ];
                                break;
                            }
                        }
                    }
                }
            }

            if ( 0xFFFFFFFFU == found )
            {
                found = static_cast< UInt32 >( welded.size() );
                welded.push_back( v );
                buckets[ key ].push_back( found );
            }
            remap[ i ] = found;
        }

        m_vertices.swap( welded );
        for ( size_t p = 0U; p < m_polygons.size(); ++p )
        {
            SWalkablePolygon& poly = m_polygons[ p ];
            for ( size_t v = 0U; v < poly.vertexIndices.size(); ++v )
                poly.vertexIndices[ v ] = remap[ poly.vertexIndices[ v ] ];
            UpdatePolygonMetadata( poly );
        }
    }

    GUCEF::vector< WalkableMeshInternal::SEdgeRef > edges;
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        SWalkablePolygon& poly = m_polygons[ p ];
        const size_t vc = poly.vertexIndices.size();
        poly.neighborPolys.assign( vc, SWalkablePolygon::InvalidPoly );
        for ( size_t e = 0U; e < vc; ++e )
        {
            const UInt32 a = poly.vertexIndices[ e ];
            const UInt32 b = poly.vertexIndices[ ( e + 1U ) % vc ];
            if ( a == b )
                continue;
            WalkableMeshInternal::SEdgeRef ref;
            ref.key = WalkableMeshInternal::MakeUndirectedEdgeKey( a, b );
            ref.polyIndex = static_cast< UInt32 >( p );
            ref.edgeIndex = static_cast< UInt32 >( e );
            edges.push_back( ref );
        }
    }

    std::sort( edges.begin(), edges.end() );
    size_t i = 0U;
    while ( i + 1U < edges.size() )
    {
        if ( edges[ i ].key == edges[ i + 1U ].key )
        {
            const UInt32 pA = edges[ i ].polyIndex;
            const UInt32 eA = edges[ i ].edgeIndex;
            const UInt32 pB = edges[ i + 1U ].polyIndex;
            const UInt32 eB = edges[ i + 1U ].edgeIndex;
            if ( pA != pB )
            {
                m_polygons[ pA ].neighborPolys[ eA ] = pB;
                m_polygons[ pB ].neighborPolys[ eB ] = pA;
            }
            i += 2U;
        }
        else
        {
            ++i;
        }
    }

    RebuildSpatialIndex();
}

UInt32
CWalkableMesh::MergeCoplanarConvexPolygons( UInt32 maxVertsPerPoly, Float32 maxNormalAngleDeg )
{
    if ( maxVertsPerPoly < 4U || m_polygons.size() < 2U )
        return 0U;

    const Float32 cosMaxAngle = static_cast< Float32 >( cos( maxNormalAngleDeg * WalkableMeshInternal::kPi / 180.0f ) );
    UInt32 totalMerges = 0U;
    bool mergedAny = true;

    while ( mergedAny )
    {
        mergedAny = false;
        GUCEF::vector< UInt8 > removed( m_polygons.size(), static_cast< UInt8 >( 0U ) );

        for ( size_t pA = 0U; pA < m_polygons.size(); ++pA )
        {
            if ( removed[ pA ] != 0U )
                continue;
            const SWalkablePolygon& polyA = m_polygons[ pA ];
            const size_t vcA = polyA.vertexIndices.size();
            const MATH::TFloat32Point3D normA = WalkableMeshInternal::ComputePolygonNormal( m_vertices, polyA.vertexIndices );

            for ( size_t eA = 0U; eA < vcA; ++eA )
            {
                const UInt32 pB = polyA.neighborPolys[ eA ];
                if ( SWalkablePolygon::InvalidPoly == pB || pB <= pA || removed[ pB ] != 0U )
                    continue;
                const SWalkablePolygon& polyB = m_polygons[ pB ];
                if ( polyA.baseAreaFlags != polyB.baseAreaFlags ||
                     fabs( polyA.baseCostMultiplier - polyB.baseCostMultiplier ) > 1e-4f )
                    continue;

                const size_t vcB = polyB.vertexIndices.size();
                if ( vcA + vcB - 2U > static_cast< size_t >( maxVertsPerPoly ) )
                    continue;

                /* Find matching edge on polyB */
                const UInt32 vStart = polyA.vertexIndices[ eA ];
                const UInt32 vEnd = polyA.vertexIndices[ ( eA + 1U ) % vcA ];
                size_t eB = vcB;
                for ( size_t k = 0U; k < vcB; ++k )
                {
                    const UInt32 b0 = polyB.vertexIndices[ k ];
                    const UInt32 b1 = polyB.vertexIndices[ ( k + 1U ) % vcB ];
                    if ( ( b0 == vEnd && b1 == vStart ) || ( b0 == vStart && b1 == vEnd ) )
                    {
                        eB = k;
                        break;
                    }
                }
                if ( eB >= vcB )
                    continue;

                /* Coplanarity check (normal angle + shared plane distance) */
                const MATH::TFloat32Point3D normB = WalkableMeshInternal::ComputePolygonNormal( m_vertices, polyB.vertexIndices );
                const Float32 dotN = normA.x * normB.x + normA.y * normB.y + normA.z * normB.z;
                if ( dotN < cosMaxAngle )
                    continue;

                /* Verify centroid-to-plane offset stays tiny */
                const Float32 planeDist = static_cast< Float32 >( fabs(
                    ( polyB.centroid.x - polyA.centroid.x ) * normA.x +
                    ( polyB.centroid.y - polyA.centroid.y ) * normA.y +
                    ( polyB.centroid.z - polyA.centroid.z ) * normA.z ) );
                if ( planeDist > 0.05f )
                    continue;

                /* Build merged ring */
                GUCEF::vector< UInt32 > merged;
                merged.reserve( vcA + vcB - 2U );
                for ( size_t k = 1U; k < vcA; ++k )
                    merged.push_back( polyA.vertexIndices[ ( eA + k ) % vcA ] );

                /* Reverse walk if polyB shared edge had same winding */
                const bool bSameDir = ( polyB.vertexIndices[ eB ] == vStart );
                if ( !bSameDir )
                {
                    for ( size_t k = 1U; k < vcB; ++k )
                        merged.push_back( polyB.vertexIndices[ ( eB + k ) % vcB ] );
                }
                else
                {
                    for ( size_t k = 1U; k < vcB; ++k )
                        merged.push_back( polyB.vertexIndices[ ( eB + vcB - k ) % vcB ] );
                }

                /* Deduplicate adjacent identical vertex indices */
                GUCEF::vector< UInt32 > cleaned;
                for ( size_t k = 0U; k < merged.size(); ++k )
                {
                    const UInt32 v = merged[ k ];
                    if ( cleaned.empty() || cleaned.back() != v )
                        cleaned.push_back( v );
                }
                if ( cleaned.size() > 1U && cleaned.front() == cleaned.back() )
                    cleaned.pop_back();

                if ( cleaned.size() < 3U || cleaned.size() > static_cast< size_t >( maxVertsPerPoly ) )
                    continue;

                if ( !WalkableMeshInternal::IsConvexXZ( m_vertices, cleaned ) )
                    continue;

                /* Commit merge into polyA, mark polyB removed */
                m_polygons[ pA ].vertexIndices = cleaned;
                UpdatePolygonMetadata( m_polygons[ pA ] );
                removed[ pB ] = 1U;
                ++totalMerges;
                mergedAny = true;
                break;
            }
            if ( mergedAny )
                break;
        }

        if ( mergedAny )
        {
            GUCEF::vector< SWalkablePolygon > kept;
            kept.reserve( m_polygons.size() - 1U );
            for ( size_t p = 0U; p < m_polygons.size(); ++p )
            {
                if ( removed[ p ] == 0U )
                    kept.push_back( m_polygons[ p ] );
            }
            m_polygons.swap( kept );
            RebuildAdjacency( 0.0f );
        }
    }

    return totalMerges;
}

bool
CWalkableMesh::BuildFromTriangleSoup( const MATH::TFloat32Point3D* vertices,
                                      UInt32 vertexCount,
                                      const UInt32* indices,
                                      UInt32 indexCount,
                                      Float32 maxSlopeDegrees,
                                      UInt32 areaFlags )
{
    Clear();
    if ( GUCEF_NULL == vertices || 0U == vertexCount || GUCEF_NULL == indices || indexCount < 3U )
        return false;

    const Float32 cosMaxSlope = static_cast< Float32 >( cos( maxSlopeDegrees * WalkableMeshInternal::kPi / 180.0f ) );

    for ( UInt32 i = 0U; i < vertexCount; ++i )
        m_vertices.push_back( vertices[ i ] );

    for ( UInt32 t = 0U; t + 2U < indexCount; t += 3U )
    {
        const UInt32 i0 = indices[ t ];
        const UInt32 i1 = indices[ t + 1U ];
        const UInt32 i2 = indices[ t + 2U ];
        if ( i0 >= vertexCount || i1 >= vertexCount || i2 >= vertexCount )
            continue;

        const MATH::TFloat32Point3D& a = vertices[ i0 ];
        const MATH::TFloat32Point3D& b = vertices[ i1 ];
        const MATH::TFloat32Point3D& c = vertices[ i2 ];

        const Float32 e1x = b.x - a.x, e1y = b.y - a.y, e1z = b.z - a.z;
        const Float32 e2x = c.x - a.x, e2y = c.y - a.y, e2z = c.z - a.z;
        const Float32 nx = e1y * e2z - e1z * e2y;
        const Float32 ny = e1z * e2x - e1x * e2z;
        const Float32 nz = e1x * e2y - e1y * e2x;
        const Float32 nLen = static_cast< Float32 >( sqrt( nx * nx + ny * ny + nz * nz ) );
        if ( nLen <= 1e-6f )
            continue;

        const Float32 absUp = static_cast< Float32 >( fabs( ny / nLen ) );
        if ( absUp < cosMaxSlope )
            continue;

        UInt32 tri[ 3 ];
        tri[ 0 ] = i0;
        if ( WalkableMeshInternal::TriAreaXZ( a.x, a.z, b.x, b.z, c.x, c.z ) >= 0.0f )
        {
            tri[ 1 ] = i1;
            tri[ 2 ] = i2;
        }
        else
        {
            tri[ 1 ] = i2;
            tri[ 2 ] = i1;
        }
        AddConvexPolygon( tri, 3U, areaFlags, 1.0f );
    }

    RebuildAdjacency( 1e-3f );
    return !m_polygons.empty();
}

bool
CWalkableMesh::BuildFromGeometryVoxelized( const MATH::TFloat32Point3D* vertices,
                                           UInt32 vertexCount,
                                           const UInt32* indices,
                                           UInt32 indexCount,
                                           const SWalkableMeshBuildSettings& settings )
{
    Clear();
    if ( GUCEF_NULL == vertices || 0U == vertexCount || GUCEF_NULL == indices || indexCount < 3U )
        return false;
    if ( !( settings.cellSize > 0.01f ) || !( settings.cellHeight > 0.01f ) )
        return false;

    Float32 minX = vertices[ 0 ].x, maxX = vertices[ 0 ].x;
    Float32 minZ = vertices[ 0 ].z, maxZ = vertices[ 0 ].z;
    for ( UInt32 i = 1U; i < vertexCount; ++i )
    {
        if ( vertices[ i ].x < minX ) minX = vertices[ i ].x;
        if ( vertices[ i ].x > maxX ) maxX = vertices[ i ].x;
        if ( vertices[ i ].z < minZ ) minZ = vertices[ i ].z;
        if ( vertices[ i ].z > maxZ ) maxZ = vertices[ i ].z;
    }

    const UInt32 gridW = static_cast< UInt32 >( ceil( ( maxX - minX ) / settings.cellSize ) );
    const UInt32 gridH = static_cast< UInt32 >( ceil( ( maxZ - minZ ) / settings.cellSize ) );
    if ( 0U == gridW || 0U == gridH || gridW > 512U || gridH > 512U )
        return false;

    const Float32 cosMaxSlope = static_cast< Float32 >( cos( settings.maxSlopeDegrees * WalkableMeshInternal::kPi / 180.0f ) );
    GUCEF::vector< GUCEF::vector< WalkableMeshInternal::SVoxelSpan > > columns( static_cast< size_t >( gridW ) * gridH );

    /* 1) Rasterize triangles into per-(ix, iz) vertical solid spans */
    for ( UInt32 t = 0U; t + 2U < indexCount; t += 3U )
    {
        const UInt32 i0 = indices[ t ];
        const UInt32 i1 = indices[ t + 1U ];
        const UInt32 i2 = indices[ t + 2U ];
        if ( i0 >= vertexCount || i1 >= vertexCount || i2 >= vertexCount )
            continue;

        const MATH::TFloat32Point3D& a = vertices[ i0 ];
        const MATH::TFloat32Point3D& b = vertices[ i1 ];
        const MATH::TFloat32Point3D& c = vertices[ i2 ];

        const Float32 e1x = b.x - a.x, e1y = b.y - a.y, e1z = b.z - a.z;
        const Float32 e2x = c.x - a.x, e2y = c.y - a.y, e2z = c.z - a.z;
        const Float32 nx = e1y * e2z - e1z * e2y;
        const Float32 ny = e1z * e2x - e1x * e2z;
        const Float32 nz = e1x * e2y - e1y * e2x;
        const Float32 nLen = static_cast< Float32 >( sqrt( nx * nx + ny * ny + nz * nz ) );
        if ( nLen <= 1e-6f )
            continue;

        const bool isWalkableSlope = ( fabs( ny / nLen ) >= cosMaxSlope );

        const Float32 triMinX = ( a.x < b.x ? ( a.x < c.x ? a.x : c.x ) : ( b.x < c.x ? b.x : c.x ) );
        const Float32 triMaxX = ( a.x > b.x ? ( a.x > c.x ? a.x : c.x ) : ( b.x > c.x ? b.x : c.x ) );
        const Float32 triMinZ = ( a.z < b.z ? ( a.z < c.z ? a.z : c.z ) : ( b.z < c.z ? b.z : c.z ) );
        const Float32 triMaxZ = ( a.z > b.z ? ( a.z > c.z ? a.z : c.z ) : ( b.z > c.z ? b.z : c.z ) );

        Int32 ix0 = static_cast< Int32 >( floor( ( triMinX - minX ) / settings.cellSize ) );
        Int32 ix1 = static_cast< Int32 >( floor( ( triMaxX - minX ) / settings.cellSize ) );
        Int32 iz0 = static_cast< Int32 >( floor( ( triMinZ - minZ ) / settings.cellSize ) );
        Int32 iz1 = static_cast< Int32 >( floor( ( triMaxZ - minZ ) / settings.cellSize ) );
        if ( ix0 < 0 ) ix0 = 0;
        if ( iz0 < 0 ) iz0 = 0;
        if ( ix1 >= static_cast< Int32 >( gridW ) ) ix1 = static_cast< Int32 >( gridW ) - 1;
        if ( iz1 >= static_cast< Int32 >( gridH ) ) iz1 = static_cast< Int32 >( gridH ) - 1;

        for ( Int32 iz = iz0; iz <= iz1; ++iz )
        {
            const Float32 cz = minZ + ( static_cast< Float32 >( iz ) + 0.5f ) * settings.cellSize;
            for ( Int32 ix = ix0; ix <= ix1; ++ix )
            {
                const Float32 cx = minX + ( static_cast< Float32 >( ix ) + 0.5f ) * settings.cellSize;
                Float32 ba = 0.0f, bb = 0.0f, bc = 0.0f;
                if ( !WalkableMeshInternal::PointInTriangle2D( cx, cz, a.x, a.z, b.x, b.z, c.x, c.z, ba, bb, bc ) )
                    continue;

                const Float32 sy = ba * a.y + bb * b.y + bc * c.y;
                GUCEF::vector< WalkableMeshInternal::SVoxelSpan >& col = columns[ static_cast< size_t >( iz ) * gridW + static_cast< size_t >( ix ) ];

                /* Merge into an overlapping span within cellHeight */
                bool merged = false;
                for ( size_t s = 0U; s < col.size(); ++s )
                {
                    if ( sy >= col[ s ].yMin - settings.cellHeight && sy <= col[ s ].yMax + settings.cellHeight )
                    {
                        if ( sy < col[ s ].yMin ) col[ s ].yMin = sy;
                        if ( sy > col[ s ].yMax )
                        {
                            col[ s ].yMax = sy;
                            col[ s ].walkable = isWalkableSlope;
                        }
                        else if ( fabs( sy - col[ s ].yMax ) <= 1e-4f && isWalkableSlope )
                        {
                            col[ s ].walkable = true;
                        }
                        merged = true;
                        break;
                    }
                }
                if ( !merged )
                {
                    WalkableMeshInternal::SVoxelSpan sp;
                    sp.yMin = sy - settings.cellHeight * 0.5f;
                    sp.yMax = sy;
                    sp.walkable = isWalkableSlope;
                    sp.eroded = false;
                    col.push_back( sp );
                }
            }
        }
    }

    /* 2) Sort column spans bottom-to-top and cull low-ceiling overhangs */
    for ( size_t c = 0U; c < columns.size(); ++c )
    {
        GUCEF::vector< WalkableMeshInternal::SVoxelSpan >& col = columns[ c ];
        for ( size_t i = 0U; i < col.size(); ++i )
        {
            for ( size_t j = i + 1U; j < col.size(); ++j )
            {
                if ( col[ j ].yMax < col[ i ].yMax )
                {
                    const WalkableMeshInternal::SVoxelSpan tmp = col[ i ];
                    col[ i ] = col[ j ];
                    col[ j ] = tmp;
                }
            }
        }

        for ( size_t i = 0U; i + 1U < col.size(); ++i )
        {
            if ( col[ i ].walkable )
            {
                const Float32 clearance = col[ i + 1U ].yMin - col[ i ].yMax;
                if ( clearance < settings.agentHeight )
                    col[ i ].walkable = false;
            }
        }
    }

    /* 3) Erode walkable boundaries by agentRadius */
    const Int32 erodePasses = settings.agentRadius > 0.0f
                                ? static_cast< Int32 >( floor( settings.agentRadius / settings.cellSize ) )
                                : 0;
    const Int32 d4x[ 4 ] = {  1, -1,  0,  0 };
    const Int32 d4z[ 4 ] = {  0,  0,  1, -1 };

    for ( Int32 pass = 0; pass < erodePasses; ++pass )
    {
        GUCEF::vector< GUCEF::vector< UInt8 > > markErode( columns.size() );
        for ( size_t c = 0U; c < columns.size(); ++c )
            markErode[ c ].assign( columns[ c ].size(), static_cast< UInt8 >( 0U ) );

        for ( UInt32 iz = 0U; iz < gridH; ++iz )
        {
            for ( UInt32 ix = 0U; ix < gridW; ++ix )
            {
                const size_t c = static_cast< size_t >( iz ) * gridW + ix;
                const GUCEF::vector< WalkableMeshInternal::SVoxelSpan >& col = columns[ c ];
                for ( size_t s = 0U; s < col.size(); ++s )
                {
                    if ( !col[ s ].walkable || col[ s ].eroded )
                        continue;
                    bool onBoundary = false;
                    for ( int d = 0; d < 4; ++d )
                    {
                        const Int32 nx = static_cast< Int32 >( ix ) + d4x[ d ];
                        const Int32 nz = static_cast< Int32 >( iz ) + d4z[ d ];
                        if ( nx < 0 || nz < 0 || nx >= static_cast< Int32 >( gridW ) || nz >= static_cast< Int32 >( gridH ) )
                        {
                            onBoundary = true;
                            break;
                        }
                        const size_t nc = static_cast< size_t >( nz ) * gridW + static_cast< size_t >( nx );
                        bool hasNeighbor = false;
                        const GUCEF::vector< WalkableMeshInternal::SVoxelSpan >& nCol = columns[ nc ];
                        for ( size_t ns = 0U; ns < nCol.size(); ++ns )
                        {
                            if ( nCol[ ns ].walkable && !nCol[ ns ].eroded &&
                                 fabs( nCol[ ns ].yMax - col[ s ].yMax ) <= settings.maxClimb )
                            {
                                hasNeighbor = true;
                                break;
                            }
                        }
                        if ( !hasNeighbor )
                        {
                            onBoundary = true;
                            break;
                        }
                    }
                    if ( onBoundary )
                        markErode[ c ][ s ] = 1U;
                }
            }
        }

        for ( size_t c = 0U; c < columns.size(); ++c )
        {
            for ( size_t s = 0U; s < columns[ c ].size(); ++s )
            {
                if ( markErode[ c ][ s ] != 0U )
                    columns[ c ][ s ].eroded = true;
            }
        }
    }

    /* 4) Emit walkable quads with snapped shared corner heights for step-connected spans */
    const Float32 halfCell = settings.cellSize * 0.5f;
    for ( UInt32 iz = 0U; iz < gridH; ++iz )
    {
        const Float32 z0 = minZ + static_cast< Float32 >( iz ) * settings.cellSize;
        const Float32 z1 = z0 + settings.cellSize;
        for ( UInt32 ix = 0U; ix < gridW; ++ix )
        {
            const Float32 x0 = minX + static_cast< Float32 >( ix ) * settings.cellSize;
            const Float32 x1 = x0 + settings.cellSize;
            const GUCEF::vector< WalkableMeshInternal::SVoxelSpan >& col = columns[ static_cast< size_t >( iz ) * gridW + ix ];

            for ( size_t s = 0U; s < col.size(); ++s )
            {
                if ( !col[ s ].walkable || col[ s ].eroded )
                    continue;
                const Float32 yBase = col[ s ].yMax;

                /* Compute averaged corner height across the 4 cells sharing each corner (within maxClimb) */
                const Int32 cornerOffsetsX[ 4 ] = { -1,  0,  0, -1 };
                const Int32 cornerOffsetsZ[ 4 ] = { -1, -1,  0,  0 };
                const Float32 cornerWX[ 4 ] = { x0, x1, x1, x0 };
                const Float32 cornerWZ[ 4 ] = { z0, z0, z1, z1 };
                UInt32 qVerts[ 4 ];

                for ( int k = 0; k < 4; ++k )
                {
                    Float32 sumY = 0.0f;
                    UInt32 cnt = 0U;
                    for ( int dz = 0; dz <= 1; ++dz )
                    {
                        for ( int dx = 0; dx <= 1; ++dx )
                        {
                            const Int32 cx = static_cast< Int32 >( ix ) + cornerOffsetsX[ k ] + dx;
                            const Int32 cz = static_cast< Int32 >( iz ) + cornerOffsetsZ[ k ] + dz;
                            if ( cx < 0 || cz < 0 || cx >= static_cast< Int32 >( gridW ) || cz >= static_cast< Int32 >( gridH ) )
                                continue;
                            const Int32 match = WalkableMeshInternal::FindClosestWalkableSpan(
                                columns[ static_cast< size_t >( cz ) * gridW + static_cast< size_t >( cx ) ],
                                yBase, settings.maxClimb );
                            if ( match >= 0 )
                            {
                                sumY += columns[ static_cast< size_t >( cz ) * gridW + static_cast< size_t >( cx ) ][ match ].yMax;
                                ++cnt;
                            }
                        }
                    }
                    const Float32 cy = cnt > 0U ? ( sumY / static_cast< Float32 >( cnt ) ) : yBase;
                    qVerts[ k ] = AddVertex( MATH::TFloat32Point3D( cornerWX[ k ], cy, cornerWZ[ k ] ) );
                }
                (void) halfCell;
                AddConvexPolygon( qVerts, 4U, settings.areaFlags, 1.0f );
            }
        }
    }

    if ( m_polygons.empty() )
        return false;

    RebuildAdjacency( settings.cellSize * 0.05f );

    if ( settings.mergeConvexPolygons )
        MergeCoplanarConvexPolygons( settings.maxVertsPerPoly, 2.0f );

    /* 5) Auto-generate one-way drop-down and bidirectional jump off-mesh links on boundary edges */
    if ( settings.autoDropDownHeight > settings.maxClimb || settings.autoJumpAcrossDistance > 0.0f )
    {
        const size_t numPolys = m_polygons.size();
        for ( size_t p = 0U; p < numPolys; ++p )
        {
            const SWalkablePolygon& poly = m_polygons[ p ];
            const size_t vc = poly.vertexIndices.size();
            for ( size_t e = 0U; e < vc; ++e )
            {
                if ( poly.neighborPolys[ e ] != SWalkablePolygon::InvalidPoly )
                    continue;

                const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ e ] ];
                const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ ( e + 1U ) % vc ] ];
                const MATH::TFloat32Point3D mid( ( a.x + b.x ) * 0.5f, ( a.y + b.y ) * 0.5f, ( a.z + b.z ) * 0.5f );

                /* Outward normal in XZ perpendicular to edge */
                Float32 ex = b.x - a.x;
                Float32 ez = b.z - a.z;
                const Float32 eLen = static_cast< Float32 >( sqrt( ex * ex + ez * ez ) );
                if ( eLen <= 1e-4f )
                    continue;
                ex /= eLen; ez /= eLen;
                Float32 outX = ez;
                Float32 outZ = -ex;
                if ( ( mid.x - poly.centroid.x ) * outX + ( mid.z - poly.centroid.z ) * outZ < 0.0f )
                {
                    outX = -outX;
                    outZ = -outZ;
                }

                if ( settings.autoDropDownHeight > settings.maxClimb )
                {
                    const Float32 probeDist = settings.cellSize * 2.0f;
                    const MATH::TFloat32Point3D probeMin( mid.x + outX * probeDist - settings.cellSize, mid.y - settings.autoDropDownHeight, mid.z + outZ * probeDist - settings.cellSize );
                    const MATH::TFloat32Point3D probeMax( mid.x + outX * probeDist + settings.cellSize, mid.y - settings.maxClimb - 0.05f, mid.z + outZ * probeDist + settings.cellSize );
                    GUCEF::vector< UInt32 > candidates;
                    QueryPolygonsInBounds( probeMin, probeMax, candidates );
                    UInt32 bestPoly = SWalkablePolygon::InvalidPoly;
                    Float32 bestDy = settings.autoDropDownHeight + 1.0f;
                    MATH::TFloat32Point3D bestPos;
                    for ( size_t c = 0U; c < candidates.size(); ++c )
                    {
                        const UInt32 cp = candidates[ c ];
                        if ( cp == p ) continue;
                        const MATH::TFloat32Point3D q = ClosestPointOnPolygonXZ( cp, MATH::TFloat32Point3D( mid.x + outX * probeDist, mid.y, mid.z + outZ * probeDist ) );
                        const Float32 dy = mid.y - q.y;
                        if ( dy > settings.maxClimb && dy <= settings.autoDropDownHeight && dy < bestDy )
                        {
                            bestDy = dy;
                            bestPoly = cp;
                            bestPos = q;
                        }
                    }
                    if ( bestPoly != SWalkablePolygon::InvalidPoly )
                    {
                        AddOffMeshLink( mid, bestPos, settings.cellSize * 0.5f, bestDy + probeDist, settings.areaFlags, false, 1U );
                    }
                }

                if ( settings.autoJumpAcrossDistance > settings.cellSize )
                {
                    const Float32 minSearch = settings.cellSize * 0.5f;
                    const Float32 maxSearch = settings.autoJumpAcrossDistance;
                    const Float32 p0x = mid.x + outX * minSearch;
                    const Float32 p0z = mid.z + outZ * minSearch;
                    const Float32 p1x = mid.x + outX * maxSearch;
                    const Float32 p1z = mid.z + outZ * maxSearch;
                    const Float32 boxMinX = ( p0x < p1x ? p0x : p1x ) - settings.cellSize;
                    const Float32 boxMaxX = ( p0x > p1x ? p0x : p1x ) + settings.cellSize;
                    const Float32 boxMinZ = ( p0z < p1z ? p0z : p1z ) - settings.cellSize;
                    const Float32 boxMaxZ = ( p0z > p1z ? p0z : p1z ) + settings.cellSize;
                    const MATH::TFloat32Point3D jumpMin( boxMinX, mid.y - settings.maxClimb, boxMinZ );
                    const MATH::TFloat32Point3D jumpMax( boxMaxX, mid.y + settings.maxClimb, boxMaxZ );
                    GUCEF::vector< UInt32 > jumpCandidates;
                    QueryPolygonsInBounds( jumpMin, jumpMax, jumpCandidates );

                    const MATH::TFloat32Point3D probeEnd( p1x, mid.y, p1z );
                    UInt32 bestPoly = SWalkablePolygon::InvalidPoly;
                    Float32 bestDist = maxSearch + 1.0f;
                    MATH::TFloat32Point3D bestPos;

                    for ( size_t c = 0U; c < jumpCandidates.size(); ++c )
                    {
                        const UInt32 cp = jumpCandidates[ c ];
                        if ( cp == p || cp < p )
                            continue;

                        bool isNeighbor = false;
                        for ( size_t ne = 0U; ne < poly.neighborPolys.size(); ++ne )
                        {
                            if ( poly.neighborPolys[ ne ] == cp )
                            {
                                isNeighbor = true;
                                break;
                            }
                        }
                        if ( isNeighbor )
                            continue;

                        const MATH::TFloat32Point3D q = ClosestPointOnPolygonXZ( cp, probeEnd );
                        if ( static_cast< Float32 >( fabs( q.y - mid.y ) ) > settings.maxClimb )
                            continue;

                        const Float32 dx = q.x - mid.x;
                        const Float32 dz = q.z - mid.z;
                        const Float32 distXZ = static_cast< Float32 >( sqrt( dx * dx + dz * dz ) );
                        if ( distXZ <= minSearch || distXZ > maxSearch )
                            continue;

                        const Float32 proj = dx * outX + dz * outZ;
                        if ( proj <= settings.cellSize * 0.25f )
                            continue;

                        /* Verify there is actually a gap at the midpoint */
                        const Float32 gapX = ( mid.x + q.x ) * 0.5f;
                        const Float32 gapY = ( mid.y + q.y ) * 0.5f;
                        const Float32 gapZ = ( mid.z + q.z ) * 0.5f;
                        const MATH::TFloat32Point3D gapMin( gapX - 0.05f, gapY - settings.maxClimb, gapZ - 0.05f );
                        const MATH::TFloat32Point3D gapMax( gapX + 0.05f, gapY + settings.maxClimb, gapZ + 0.05f );
                        GUCEF::vector< UInt32 > gapPolys;
                        QueryPolygonsInBounds( gapMin, gapMax, gapPolys );
                        bool blockedByFloor = false;
                        for ( size_t gp = 0U; gp < gapPolys.size(); ++gp )
                        {
                            if ( IsPointInPolygonXZ( gapPolys[ gp ], gapX, gapZ ) &&
                                 static_cast< Float32 >( fabs( SamplePolygonHeight( gapPolys[ gp ], gapX, gapZ ) - gapY ) ) <= settings.maxClimb )
                            {
                                blockedByFloor = true;
                                break;
                            }
                        }
                        if ( blockedByFloor )
                            continue;

                        if ( distXZ < bestDist )
                        {
                            bestDist = distXZ;
                            bestPoly = cp;
                            bestPos = q;
                        }
                    }

                    if ( bestPoly != SWalkablePolygon::InvalidPoly )
                    {
                        bool linkExists = false;
                        for ( size_t li = 0U; li < m_offMeshLinks.size(); ++li )
                        {
                            const SOffMeshLink& lk = m_offMeshLinks[ li ];
                            if ( ( lk.startPoly == static_cast< UInt32 >( p ) && lk.endPoly == bestPoly ) ||
                                 ( lk.startPoly == bestPoly && lk.endPoly == static_cast< UInt32 >( p ) ) )
                            {
                                linkExists = true;
                                break;
                            }
                        }
                        if ( !linkExists )
                            AddOffMeshLink( mid, bestPos, settings.cellSize * 0.5f, bestDist, settings.areaFlags, true, 2U );
                    }
                }
            }
        }
    }

    return !m_polygons.empty();
}

bool
CWalkableMesh::BuildFromSteppedSurfaceMesh( const CSteppedSurfaceMesh& mesh,
                                            Float32 maxStepHeight,
                                            Float32 maxSlopeDegrees,
                                            UInt32 groundAreaFlags,
                                            UInt32 deckAreaFlags )
{
    Clear();
    const Float32 cosMaxSlope = static_cast< Float32 >( cos( maxSlopeDegrees * WalkableMeshInternal::kPi / 180.0f ) );
    const CSteppedSurfaceMeshPart& ground = mesh.GetGround( 0U );
    const UInt32 gVertCount = ground.GetVertexCount();
    const UInt32 gIdxCount = ground.GetHiddenFirstIndex() > 0U && ground.GetHiddenFirstIndex() <= ground.GetIndexCount()
                                ? ground.GetHiddenFirstIndex()
                                : ground.GetIndexCount();

    const Float32 offsetX = static_cast< Float32 >( mesh.GetFirstCellX() ) * mesh.GetCellSize();
    const Float32 offsetZ = static_cast< Float32 >( mesh.GetFirstCellZ() ) * mesh.GetCellSize();

    for ( UInt32 i = 0U; i < gVertCount; ++i )
    {
        const CSteppedSurfaceMeshPart::SVertex& sv = ground.GetVertex( i );
        AddVertex( MATH::TFloat32Point3D( sv.position[ 0 ] + offsetX, sv.position[ 1 ], sv.position[ 2 ] + offsetZ ) );
    }

    for ( UInt32 t = 0U; t + 2U < gIdxCount; t += 3U )
    {
        const UInt32 i0 = ground.GetIndex( t );
        const UInt32 i1 = ground.GetIndex( t + 1U );
        const UInt32 i2 = ground.GetIndex( t + 2U );
        if ( i0 >= gVertCount || i1 >= gVertCount || i2 >= gVertCount )
            continue;

        const MATH::TFloat32Point3D& a = m_vertices[ i0 ];
        const MATH::TFloat32Point3D& b = m_vertices[ i1 ];
        const MATH::TFloat32Point3D& c = m_vertices[ i2 ];
        const Float32 e1x = b.x - a.x, e1y = b.y - a.y, e1z = b.z - a.z;
        const Float32 e2x = c.x - a.x, e2y = c.y - a.y, e2z = c.z - a.z;
        const Float32 nx = e1y * e2z - e1z * e2y;
        const Float32 ny = e1z * e2x - e1x * e2z;
        const Float32 nz = e1x * e2y - e1y * e2x;
        const Float32 nLen = static_cast< Float32 >( sqrt( nx * nx + ny * ny + nz * nz ) );
        if ( nLen <= 1e-6f || fabs( ny / nLen ) < cosMaxSlope )
            continue;

        UInt32 tri[ 3 ];
        tri[ 0 ] = i0;
        if ( WalkableMeshInternal::TriAreaXZ( a.x, a.z, b.x, b.z, c.x, c.z ) >= 0.0f )
        {
            tri[ 1 ] = i1; tri[ 2 ] = i2;
        }
        else
        {
            tri[ 1 ] = i2; tri[ 2 ] = i1;
        }
        AddConvexPolygon( tri, 3U, groundAreaFlags, 1.0f );
    }

    const GUCEF::vector< CSteppedSurfaceDeck >& decks = mesh.GetDecks();
    const Float32 cellSize = mesh.GetCellSize();
    GUCEF::vector< UInt32 > deckPolys;
    for ( size_t d = 0U; d < decks.size(); ++d )
    {
        const CSteppedSurfaceDeck& dk = decks[ d ];
        const Float32 x0 = offsetX + static_cast< Float32 >( dk.GetI() ) * cellSize;
        const Float32 z0 = offsetZ + static_cast< Float32 >( dk.GetJ() ) * cellSize;
        const UInt32 v0 = AddVertex( MATH::TFloat32Point3D( x0,            dk.GetHeight( 0U ), z0 ) );
        const UInt32 v1 = AddVertex( MATH::TFloat32Point3D( x0,            dk.GetHeight( 2U ), z0 + cellSize ) );
        const UInt32 v2 = AddVertex( MATH::TFloat32Point3D( x0 + cellSize, dk.GetHeight( 3U ), z0 + cellSize ) );
        const UInt32 v3 = AddVertex( MATH::TFloat32Point3D( x0 + cellSize, dk.GetHeight( 1U ), z0 ) );
        const UInt32 quad[ 4 ] = { v0, v1, v2, v3 };
        const UInt32 dp = AddConvexPolygon( quad, 4U, deckAreaFlags, 1.0f );
        if ( dp != SWalkablePolygon::InvalidPoly )
            deckPolys.push_back( dp );
    }

    RebuildAdjacency( 1e-3f );

    for ( size_t d = 0U; d < deckPolys.size(); ++d )
    {
        const UInt32 dp = deckPolys[ d ];
        const SWalkablePolygon& deck = m_polygons[ dp ];
        for ( size_t p = 0U; p < m_polygons.size(); ++p )
        {
            if ( p == dp )
                continue;
            const SWalkablePolygon& other = m_polygons[ p ];
            if ( ( other.areaFlags & groundAreaFlags ) == 0U )
                continue;
            if ( fabs( other.centroid.y - deck.centroid.y ) > maxStepHeight )
                continue;
            const Float32 distSq = WalkableMeshInternal::DistSqXZ( other.centroid, deck.centroid );
            if ( distSq <= ( cellSize * 1.5f ) * ( cellSize * 1.5f ) )
                AddOffMeshLink( deck.centroid, other.centroid, cellSize * 0.5f, static_cast< Float32 >( sqrt( distSq ) ), deckAreaFlags | groundAreaFlags, true, 0U );
        }
    }

    return !m_polygons.empty();
}

bool
CWalkableMesh::BuildFromPolygonWithHoles2D( const CTPolygonWithHoles2D< Float32 >& polyWithHoles,
                                            Float32 heightY,
                                            UInt32 areaFlags )
{
    Clear();
    CTPolygonTriangulator< Float32 > triangulator;
    GUCEF::vector< UInt32 > indices;
    const TTriangulationStatus status = triangulator.Triangulate( polyWithHoles, indices );
    if ( ( TRIANGULATION_OK != status && TRIANGULATION_NOT_SIMPLE != status ) || indices.size() < 3U )
        return false;

    for ( UInt32 i = 0U; i < polyWithHoles.outer.GetPointCount(); ++i )
    {
        const MATH::TFloat32Point2D& p = polyWithHoles.outer.GetPoint( i );
        AddVertex( MATH::TFloat32Point3D( p.x, heightY, p.y ) );
    }
    for ( UInt32 h = 0U; h < polyWithHoles.GetHoleCount(); ++h )
    {
        const CTPolygon2D< Float32 >& hole = polyWithHoles.holes[ h ];
        for ( UInt32 i = 0U; i < hole.GetPointCount(); ++i )
        {
            const MATH::TFloat32Point2D& p = hole.GetPoint( i );
            AddVertex( MATH::TFloat32Point3D( p.x, heightY, p.y ) );
        }
    }

    for ( size_t t = 0U; t + 2U < indices.size(); t += 3U )
    {
        UInt32 tri[ 3 ];
        tri[ 0 ] = indices[ t ];
        tri[ 1 ] = indices[ t + 1U ];
        tri[ 2 ] = indices[ t + 2U ];
        AddConvexPolygon( tri, 3U, areaFlags, 1.0f );
    }

    RebuildAdjacency( 1e-4f );
    return !m_polygons.empty();
}

UInt32
CWalkableMesh::AddOffMeshLink( const MATH::TFloat32Point3D& startPos,
                               const MATH::TFloat32Point3D& endPos,
                               Float32 radius,
                               Float32 cost,
                               UInt32 areaFlags,
                               bool bidirectional,
                               UInt32 userTag )
{
    MATH::TFloat32Point3D sNear, eNear;
    UInt32 sPoly = SWalkablePolygon::InvalidPoly;
    UInt32 ePoly = SWalkablePolygon::InvalidPoly;
    const Float32 searchR = radius > 1.0f ? ( radius * 4.0f ) : 4.0f;
    if ( !FindNearestPoint( startPos, searchR, sNear, sPoly ) ||
         !FindNearestPoint( endPos, searchR, eNear, ePoly ) )
        return 0U;

    SOffMeshLink link;
    link.linkId = m_nextLinkId++;
    link.startPos = sNear;
    link.endPos = eNear;
    link.startPoly = sPoly;
    link.endPoly = ePoly;
    link.radius = radius > 0.0f ? radius : 0.5f;
    link.cost = cost > 0.0f ? cost : WalkableMeshInternal::Dist3( sNear, eNear );
    link.areaFlags = areaFlags;
    link.bidirectional = bidirectional;
    link.userTag = userTag;
    m_offMeshLinks.push_back( link );
    return link.linkId;
}

bool
CWalkableMesh::RemoveOffMeshLink( UInt32 linkId )
{
    for ( size_t i = 0U; i < m_offMeshLinks.size(); ++i )
    {
        if ( m_offMeshLinks[ i ].linkId == linkId )
        {
            m_offMeshLinks.erase( m_offMeshLinks.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

const SOffMeshLink*
CWalkableMesh::GetOffMeshLinkById( UInt32 linkId ) const
{
    return FindOffMeshLinkById( linkId );
}

const SOffMeshLink*
CWalkableMesh::FindOffMeshLinkById( UInt32 linkId ) const
{
    for ( size_t i = 0U; i < m_offMeshLinks.size(); ++i )
    {
        if ( m_offMeshLinks[ i ].linkId == linkId )
            return &m_offMeshLinks[ i ];
    }
    return GUCEF_NULL;
}

UInt32
CWalkableMesh::AddObstacleBox( const MATH::TFloat32Point3D& minCorner, const MATH::TFloat32Point3D& maxCorner )
{
    const Float32 loX = minCorner.x < maxCorner.x ? minCorner.x : maxCorner.x;
    const Float32 hiX = minCorner.x > maxCorner.x ? minCorner.x : maxCorner.x;
    const Float32 loY = minCorner.y < maxCorner.y ? minCorner.y : maxCorner.y;
    const Float32 hiY = minCorner.y > maxCorner.y ? minCorner.y : maxCorner.y;
    const Float32 loZ = minCorner.z < maxCorner.z ? minCorner.z : maxCorner.z;
    const Float32 hiZ = minCorner.z > maxCorner.z ? minCorner.z : maxCorner.z;

    GUCEF::vector< UInt32 > candidates;
    QueryPolygonsInBounds( MATH::TFloat32Point3D( loX, loY, loZ ), MATH::TFloat32Point3D( hiX, hiY, hiZ ), candidates );

    SDynamicObstacle obs;
    obs.id = m_nextObstacleId++;
    for ( size_t i = 0U; i < candidates.size(); ++i )
    {
        const UInt32 p = candidates[ i ];
        SWalkablePolygon& poly = m_polygons[ p ];
        ++poly.dynamicBlockRefCount;
        obs.blockedPolys.push_back( p );
    }
    m_dynamicObstacles.push_back( obs );
    return obs.id;
}

UInt32
CWalkableMesh::AddObstacleCylinder( const MATH::TFloat32Point3D& center, Float32 radius, Float32 halfHeight )
{
    if ( !( radius > 0.0f ) )
        return 0U;
    const Float32 loY = center.y - halfHeight;
    const Float32 hiY = center.y + halfHeight;
    const Float32 rSq = radius * radius;

    GUCEF::vector< UInt32 > candidates;
    QueryPolygonsInBounds( MATH::TFloat32Point3D( center.x - radius, loY, center.z - radius ),
                           MATH::TFloat32Point3D( center.x + radius, hiY, center.z + radius ),
                           candidates );

    SDynamicObstacle obs;
    obs.id = m_nextObstacleId++;
    for ( size_t i = 0U; i < candidates.size(); ++i )
    {
        const UInt32 p = candidates[ i ];
        SWalkablePolygon& poly = m_polygons[ p ];
        if ( poly.aabbMax.y < loY || poly.aabbMin.y > hiY )
            continue;
        const MATH::TFloat32Point3D closest = ClosestPointOnPolygonXZ( p, center );
        if ( WalkableMeshInternal::DistSqXZ( closest, center ) <= rSq )
        {
            ++poly.dynamicBlockRefCount;
            obs.blockedPolys.push_back( p );
        }
    }
    m_dynamicObstacles.push_back( obs );
    return obs.id;
}

bool
CWalkableMesh::RemoveObstacle( UInt32 obstacleId )
{
    for ( size_t i = 0U; i < m_dynamicObstacles.size(); ++i )
    {
        if ( m_dynamicObstacles[ i ].id == obstacleId )
        {
            const GUCEF::vector< UInt32 >& polys = m_dynamicObstacles[ i ].blockedPolys;
            for ( size_t p = 0U; p < polys.size(); ++p )
            {
                if ( polys[ p ] < m_polygons.size() && m_polygons[ polys[ p ] ].dynamicBlockRefCount > 0U )
                    --m_polygons[ polys[ p ] ].dynamicBlockRefCount;
            }
            m_dynamicObstacles.erase( m_dynamicObstacles.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

void
CWalkableMesh::ClearObstacles( void )
{
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
        m_polygons[ p ].dynamicBlockRefCount = 0U;
    m_dynamicObstacles.clear();
}

void
CWalkableMesh::RecomputeEffectivePolygonModifiers( UInt32 polyIndex )
{
    if ( polyIndex >= m_polygons.size() )
        return;
    SWalkablePolygon& poly = m_polygons[ polyIndex ];
    poly.areaFlags = poly.baseAreaFlags;
    poly.costMultiplier = poly.baseCostMultiplier;

    for ( size_t m = 0U; m < m_areaModifiers.size(); ++m )
    {
        const SDynamicAreaModifier& mod = m_areaModifiers[ m ];
        for ( size_t k = 0U; k < mod.affectedPolys.size(); ++k )
        {
            if ( mod.affectedPolys[ k ] == polyIndex )
            {
                if ( mod.areaFlagsOverride != 0U )
                    poly.areaFlags = mod.areaFlagsOverride;
                if ( mod.costMultiplierOverride > 0.0f )
                    poly.costMultiplier = mod.costMultiplierOverride;
                break;
            }
        }
    }
}

void
CWalkableMesh::RecomputeEffectiveModifiersForList( const GUCEF::vector< UInt32 >& polyIndices )
{
    for ( size_t i = 0U; i < polyIndices.size(); ++i )
        RecomputeEffectivePolygonModifiers( polyIndices[ i ] );
}

UInt32
CWalkableMesh::AddAreaModifierBox( const MATH::TFloat32Point3D& minCorner,
                                   const MATH::TFloat32Point3D& maxCorner,
                                   UInt32 areaFlagsOverride,
                                   Float32 costMultiplierOverride )
{
    const Float32 loX = minCorner.x < maxCorner.x ? minCorner.x : maxCorner.x;
    const Float32 hiX = minCorner.x > maxCorner.x ? minCorner.x : maxCorner.x;
    const Float32 loY = minCorner.y < maxCorner.y ? minCorner.y : maxCorner.y;
    const Float32 hiY = minCorner.y > maxCorner.y ? minCorner.y : maxCorner.y;
    const Float32 loZ = minCorner.z < maxCorner.z ? minCorner.z : maxCorner.z;
    const Float32 hiZ = minCorner.z > maxCorner.z ? minCorner.z : maxCorner.z;

    SDynamicAreaModifier mod;
    mod.id = m_nextModifierId++;
    mod.areaFlagsOverride = areaFlagsOverride;
    mod.costMultiplierOverride = costMultiplierOverride > 0.0f ? costMultiplierOverride : 0.0f;
    QueryPolygonsInBounds( MATH::TFloat32Point3D( loX, loY, loZ ),
                           MATH::TFloat32Point3D( hiX, hiY, hiZ ),
                           mod.affectedPolys );
    m_areaModifiers.push_back( mod );
    RecomputeEffectiveModifiersForList( m_areaModifiers.back().affectedPolys );
    return mod.id;
}

UInt32
CWalkableMesh::AddAreaModifierCylinder( const MATH::TFloat32Point3D& center,
                                        Float32 radius,
                                        Float32 halfHeight,
                                        UInt32 areaFlagsOverride,
                                        Float32 costMultiplierOverride )
{
    if ( !( radius > 0.0f ) )
        return 0U;
    const Float32 loY = center.y - halfHeight;
    const Float32 hiY = center.y + halfHeight;
    const Float32 rSq = radius * radius;

    GUCEF::vector< UInt32 > candidates;
    QueryPolygonsInBounds( MATH::TFloat32Point3D( center.x - radius, loY, center.z - radius ),
                           MATH::TFloat32Point3D( center.x + radius, hiY, center.z + radius ),
                           candidates );

    SDynamicAreaModifier mod;
    mod.id = m_nextModifierId++;
    mod.areaFlagsOverride = areaFlagsOverride;
    mod.costMultiplierOverride = costMultiplierOverride > 0.0f ? costMultiplierOverride : 0.0f;
    for ( size_t i = 0U; i < candidates.size(); ++i )
    {
        const UInt32 p = candidates[ i ];
        if ( m_polygons[ p ].aabbMax.y < loY || m_polygons[ p ].aabbMin.y > hiY )
            continue;
        const MATH::TFloat32Point3D closest = ClosestPointOnPolygonXZ( p, center );
        if ( WalkableMeshInternal::DistSqXZ( closest, center ) <= rSq )
            mod.affectedPolys.push_back( p );
    }
    m_areaModifiers.push_back( mod );
    RecomputeEffectiveModifiersForList( m_areaModifiers.back().affectedPolys );
    return mod.id;
}

bool
CWalkableMesh::RemoveAreaModifier( UInt32 modifierId )
{
    for ( size_t i = 0U; i < m_areaModifiers.size(); ++i )
    {
        if ( m_areaModifiers[ i ].id == modifierId )
        {
            const GUCEF::vector< UInt32 > affected = m_areaModifiers[ i ].affectedPolys;
            m_areaModifiers.erase( m_areaModifiers.begin() + static_cast< ptrdiff_t >( i ) );
            RecomputeEffectiveModifiersForList( affected );
            return true;
        }
    }
    return false;
}

void
CWalkableMesh::ClearAreaModifiers( void )
{
    m_areaModifiers.clear();
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        m_polygons[ p ].areaFlags = m_polygons[ p ].baseAreaFlags;
        m_polygons[ p ].costMultiplier = m_polygons[ p ].baseCostMultiplier;
    }
}

bool
CWalkableMesh::IsPolygonWalkable( UInt32 polyIndex, UInt32 allowedAreaMask ) const
{
    return IsPolygonWalkable( polyIndex, SWalkableQueryFilter( allowedAreaMask ) );
}

bool
CWalkableMesh::IsPolygonWalkable( UInt32 polyIndex, const SWalkableQueryFilter& filter ) const
{
    if ( polyIndex >= m_polygons.size() )
        return false;
    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    if ( poly.dynamicBlockRefCount > 0U )
        return false;
    return filter.PassesAreaFlags( poly.areaFlags );
}

bool
CWalkableMesh::IsPointInPolygonXZ( UInt32 polyIndex, Float32 x, Float32 z ) const
{
    if ( polyIndex >= m_polygons.size() )
        return false;
    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    const size_t vc = poly.vertexIndices.size();
    if ( vc < 3U )
        return false;

    bool hasPos = false;
    bool hasNeg = false;
    for ( size_t i = 0U; i < vc; ++i )
    {
        const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ i ] ];
        const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ ( i + 1U ) % vc ] ];
        const Float32 cross = WalkableMeshInternal::TriAreaXZ( a.x, a.z, b.x, b.z, x, z );
        if ( cross > 1e-5f ) hasPos = true;
        else if ( cross < -1e-5f ) hasNeg = true;
        if ( hasPos && hasNeg )
            return false;
    }
    return true;
}

Float32
CWalkableMesh::SamplePolygonHeight( UInt32 polyIndex, Float32 x, Float32 z ) const
{
    if ( polyIndex >= m_polygons.size() )
        return 0.0f;
    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    if ( poly.vertexIndices.size() < 3U )
        return poly.centroid.y;

    const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ 0 ] ];
    const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ 1 ] ];
    const MATH::TFloat32Point3D& c = m_vertices[ poly.vertexIndices[ 2 ] ];
    const Float32 det = ( b.x - a.x ) * ( c.z - a.z ) - ( c.x - a.x ) * ( b.z - a.z );
    if ( fabs( det ) <= 1e-8f )
        return poly.centroid.y;

    const Float32 w1 = ( ( x - a.x ) * ( c.z - a.z ) - ( c.x - a.x ) * ( z - a.z ) ) / det;
    const Float32 w2 = ( ( b.x - a.x ) * ( z - a.z ) - ( x - a.x ) * ( b.z - a.z ) ) / det;
    const Float32 w0 = 1.0f - w1 - w2;
    return w0 * a.y + w1 * b.y + w2 * c.y;
}

MATH::TFloat32Point3D
CWalkableMesh::ClosestPointOnPolygonXZ( UInt32 polyIndex, const MATH::TFloat32Point3D& p ) const
{
    if ( IsPointInPolygonXZ( polyIndex, p.x, p.z ) )
        return MATH::TFloat32Point3D( p.x, SamplePolygonHeight( polyIndex, p.x, p.z ), p.z );

    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    const size_t vc = poly.vertexIndices.size();
    MATH::TFloat32Point3D best = poly.centroid;
    Float32 bestSq = 1e30f;
    for ( size_t i = 0U; i < vc; ++i )
    {
        const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ i ] ];
        const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ ( i + 1U ) % vc ] ];
        const MATH::TFloat32Point3D q = WalkableMeshInternal::ClosestPointOnSegmentXZ( p, a, b );
        const Float32 dSq = WalkableMeshInternal::DistSqXZ( q, p );
        if ( dSq < bestSq )
        {
            bestSq = dSq;
            best = q;
        }
    }
    return best;
}

bool
CWalkableMesh::FindNearestPoint( const MATH::TFloat32Point3D& point,
                                 Float32 maxSearchRadius,
                                 MATH::TFloat32Point3D& outNearest,
                                 UInt32& outPolyIndex,
                                 UInt32 allowedAreaMask ) const
{
    SWalkableQueryFilter filter( allowedAreaMask );
    filter.nearestSearchRadius = maxSearchRadius;
    return FindNearestPoint( point, filter, outNearest, outPolyIndex );
}

bool
CWalkableMesh::FindNearestPoint( const MATH::TFloat32Point3D& point,
                                 const SWalkableQueryFilter& filter,
                                 MATH::TFloat32Point3D& outNearest,
                                 UInt32& outPolyIndex ) const
{
    outPolyIndex = SWalkablePolygon::InvalidPoly;
    if ( m_polygons.empty() )
        return false;

    const Float32 r = filter.nearestSearchRadius;
    const Float32 maxSq = r * r;
    Float32 bestScoreSq = maxSq;
    bool found = false;

    GUCEF::vector< UInt32 > candidates;
    QueryPolygonsInBounds( MATH::TFloat32Point3D( point.x - r, point.y - r, point.z - r ),
                           MATH::TFloat32Point3D( point.x + r, point.y + r, point.z + r ),
                           candidates );

    for ( size_t i = 0U; i < candidates.size(); ++i )
    {
        const UInt32 p = candidates[ i ];
        if ( !IsPolygonWalkable( p, filter ) )
            continue;
        const MATH::TFloat32Point3D closest = ClosestPointOnPolygonXZ( p, point );
        const Float32 dx = closest.x - point.x;
        const Float32 dy = closest.y - point.y;
        const Float32 dz = closest.z - point.z;
        const Float32 dSq = dx * dx + dy * dy + dz * dz;
        if ( dSq <= bestScoreSq )
        {
            bestScoreSq = dSq;
            outNearest = closest;
            outPolyIndex = p;
            found = true;
        }
    }
    return found;
}

bool
CWalkableMesh::Raycast2D( const MATH::TFloat32Point3D& startPos,
                          const MATH::TFloat32Point3D& endPos,
                          Float32& outHitFraction,
                          MATH::TFloat32Point3D& outHitPos,
                          UInt32& outHitPoly,
                          UInt32 allowedAreaMask ) const
{
    SWalkableQueryFilter filter( allowedAreaMask );
    return Raycast2D( startPos, endPos, outHitFraction, outHitPos, outHitPoly, filter );
}

bool
CWalkableMesh::Raycast2D( const MATH::TFloat32Point3D& startPos,
                          const MATH::TFloat32Point3D& endPos,
                          Float32& outHitFraction,
                          MATH::TFloat32Point3D& outHitPos,
                          UInt32& outHitPoly,
                          const SWalkableQueryFilter& filter ) const
{
    outHitFraction = 0.0f;
    outHitPos = startPos;
    outHitPoly = SWalkablePolygon::InvalidPoly;

    SWalkableQueryFilter startFilter = filter;
    startFilter.nearestSearchRadius = 2.0f;
    MATH::TFloat32Point3D startSnap;
    UInt32 curPoly = SWalkablePolygon::InvalidPoly;
    if ( !FindNearestPoint( startPos, startFilter, startSnap, curPoly ) )
        return true;

    UInt32 prevPoly = SWalkablePolygon::InvalidPoly;
    const UInt32 maxSteps = static_cast< UInt32 >( m_polygons.size() ) + 8U;
    for ( UInt32 step = 0U; step < maxSteps; ++step )
    {
        if ( IsPointInPolygonXZ( curPoly, endPos.x, endPos.z ) )
        {
            const Float32 surfY = SamplePolygonHeight( curPoly, endPos.x, endPos.z );
            if ( fabs( surfY - endPos.y ) <= filter.verticalTolerance )
            {
                outHitFraction = 1.0f;
                outHitPos = MATH::TFloat32Point3D( endPos.x, surfY, endPos.z );
                outHitPoly = curPoly;
                return false;
            }
            outHitFraction = 0.0f;
            outHitPos = startSnap;
            outHitPoly = curPoly;
            return true;
        }

        const SWalkablePolygon& poly = m_polygons[ curPoly ];
        const size_t vc = poly.vertexIndices.size();
        UInt32 bestEdge = 0xFFFFFFFFU;
        Float32 bestT = -1.0f;

        for ( size_t e = 0U; e < vc; ++e )
        {
            if ( poly.neighborPolys[ e ] == prevPoly )
                continue;
            const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ e ] ];
            const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ ( e + 1U ) % vc ] ];
            Float32 t = 0.0f;
            if ( WalkableMeshInternal::SegmentIntersectXZ( startPos.x, startPos.z, endPos.x, endPos.z, a.x, a.z, b.x, b.z, t ) )
            {
                if ( t > bestT )
                {
                    bestT = t;
                    bestEdge = static_cast< UInt32 >( e );
                }
            }
        }

        if ( 0xFFFFFFFFU == bestEdge )
        {
            outHitFraction = 0.0f;
            outHitPos = startSnap;
            outHitPoly = curPoly;
            return true;
        }

        const UInt32 nextPoly = poly.neighborPolys[ bestEdge ];
        if ( SWalkablePolygon::InvalidPoly == nextPoly || !IsPolygonWalkable( nextPoly, filter ) )
        {
            outHitFraction = bestT;
            const Float32 hx = startPos.x + ( endPos.x - startPos.x ) * bestT;
            const Float32 hz = startPos.z + ( endPos.z - startPos.z ) * bestT;
            outHitPos = MATH::TFloat32Point3D( hx, SamplePolygonHeight( curPoly, hx, hz ), hz );
            outHitPoly = curPoly;
            return true;
        }

        prevPoly = curPoly;
        curPoly = nextPoly;
    }

    return true;
}

bool
CWalkableMesh::GetDistanceToWall( const MATH::TFloat32Point3D& point,
                                  Float32 maxRadius,
                                  Float32& outDistance,
                                  MATH::TFloat32Point3D& outHitPos,
                                  MATH::TFloat32Point3D& outHitNormal,
                                  const SWalkableQueryFilter& filter ) const
{
    outDistance = maxRadius;
    outHitPos = point;
    outHitNormal = MATH::TFloat32Point3D( 0.0f, 0.0f, 0.0f );

    SWalkableQueryFilter startFilter = filter;
    startFilter.nearestSearchRadius = maxRadius;
    MATH::TFloat32Point3D snap;
    UInt32 startPoly = SWalkablePolygon::InvalidPoly;
    if ( !FindNearestPoint( point, startFilter, snap, startPoly ) )
        return false;

    const Float32 maxSq = maxRadius * maxRadius;
    Float32 bestSq = maxSq;
    bool found = false;

    GUCEF::vector< UInt8 > visited( m_polygons.size(), static_cast< UInt8 >( 0U ) );
    GUCEF::vector< UInt32 > queue;
    visited[ startPoly ] = 1U;
    queue.push_back( startPoly );

    size_t head = 0U;
    while ( head < queue.size() )
    {
        const UInt32 p = queue[ head++ ];
        const SWalkablePolygon& poly = m_polygons[ p ];
        const size_t vc = poly.vertexIndices.size();

        for ( size_t e = 0U; e < vc; ++e )
        {
            const UInt32 nb = poly.neighborPolys[ e ];
            const bool isWall = ( SWalkablePolygon::InvalidPoly == nb || !IsPolygonWalkable( nb, filter ) );
            const MATH::TFloat32Point3D& a = m_vertices[ poly.vertexIndices[ e ] ];
            const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ ( e + 1U ) % vc ] ];
            const MATH::TFloat32Point3D closest = WalkableMeshInternal::ClosestPointOnSegmentXZ( point, a, b );
            const Float32 dSq = WalkableMeshInternal::DistSqXZ( point, closest );

            if ( isWall )
            {
                if ( dSq <= bestSq )
                {
                    bestSq = dSq;
                    outHitPos = closest;
                    Float32 nx = point.x - closest.x;
                    Float32 nz = point.z - closest.z;
                    const Float32 nLen = static_cast< Float32 >( sqrt( nx * nx + nz * nz ) );
                    if ( nLen > 1e-5f )
                    {
                        outHitNormal = MATH::TFloat32Point3D( nx / nLen, 0.0f, nz / nLen );
                    }
                    else
                    {
                        Float32 ex = b.x - a.x;
                        Float32 ez = b.z - a.z;
                        const Float32 eLen = static_cast< Float32 >( sqrt( ex * ex + ez * ez ) );
                        if ( eLen > 1e-5f )
                        {
                            Float32 pnX = ez / eLen;
                            Float32 pnZ = -ex / eLen;
                            if ( ( poly.centroid.x - closest.x ) * pnX + ( poly.centroid.z - closest.z ) * pnZ < 0.0f )
                            {
                                pnX = -pnX;
                                pnZ = -pnZ;
                            }
                            outHitNormal = MATH::TFloat32Point3D( pnX, 0.0f, pnZ );
                        }
                    }
                    found = true;
                }
            }
            else if ( dSq <= maxSq && visited[ nb ] == 0U )
            {
                visited[ nb ] = 1U;
                queue.push_back( nb );
            }
        }
    }

    if ( found )
        outDistance = static_cast< Float32 >( sqrt( bestSq ) );
    return found;
}

Float32
CWalkableMesh::ComputePolygonAreaXZ( UInt32 polyIndex ) const
{
    if ( polyIndex >= m_polygons.size() )
        return 0.0f;
    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    const size_t vc = poly.vertexIndices.size();
    if ( vc < 3U )
        return 0.0f;
    Float32 sum = 0.0f;
    const MATH::TFloat32Point3D& v0 = m_vertices[ poly.vertexIndices[ 0 ] ];
    for ( size_t i = 1U; i + 1U < vc; ++i )
    {
        const MATH::TFloat32Point3D& v1 = m_vertices[ poly.vertexIndices[ i ] ];
        const MATH::TFloat32Point3D& v2 = m_vertices[ poly.vertexIndices[ i + 1U ] ];
        sum += static_cast< Float32 >( fabs( WalkableMeshInternal::TriAreaXZ( v0.x, v0.z, v1.x, v1.z, v2.x, v2.z ) ) ) * 0.5f;
    }
    return sum;
}

MATH::TFloat32Point3D
CWalkableMesh::SampleRandomPointInPolygon( UInt32 polyIndex, MATH::CRandomStream& rng ) const
{
    const SWalkablePolygon& poly = m_polygons[ polyIndex ];
    const size_t vc = poly.vertexIndices.size();
    if ( vc < 3U )
        return poly.centroid;

    const Float32 totalArea = ComputePolygonAreaXZ( polyIndex );
    const MATH::TFloat32Point3D& v0 = m_vertices[ poly.vertexIndices[ 0 ] ];
    size_t chosenTri = 1U;
    if ( vc > 3U && totalArea > 1e-6f )
    {
        const Float32 target = rng.NextFloat32() * totalArea;
        Float32 accum = 0.0f;
        for ( size_t i = 1U; i + 1U < vc; ++i )
        {
            const MATH::TFloat32Point3D& v1 = m_vertices[ poly.vertexIndices[ i ] ];
            const MATH::TFloat32Point3D& v2 = m_vertices[ poly.vertexIndices[ i + 1U ] ];
            accum += static_cast< Float32 >( fabs( WalkableMeshInternal::TriAreaXZ( v0.x, v0.z, v1.x, v1.z, v2.x, v2.z ) ) ) * 0.5f;
            chosenTri = i;
            if ( accum >= target )
                break;
        }
    }

    const MATH::TFloat32Point3D& a = v0;
    const MATH::TFloat32Point3D& b = m_vertices[ poly.vertexIndices[ chosenTri ] ];
    const MATH::TFloat32Point3D& c = m_vertices[ poly.vertexIndices[ chosenTri + 1U ] ];
    const Float32 r1 = static_cast< Float32 >( sqrt( rng.NextFloat32() ) );
    const Float32 r2 = rng.NextFloat32();
    const Float32 w0 = 1.0f - r1;
    const Float32 w1 = r1 * ( 1.0f - r2 );
    const Float32 w2 = r1 * r2;
    return MATH::TFloat32Point3D(
        w0 * a.x + w1 * b.x + w2 * c.x,
        w0 * a.y + w1 * b.y + w2 * c.y,
        w0 * a.z + w1 * b.z + w2 * c.z );
}

bool
CWalkableMesh::FindRandomPoint( MATH::CRandomStream& rng,
                                MATH::TFloat32Point3D& outPoint,
                                UInt32& outPolyIndex,
                                const SWalkableQueryFilter& filter ) const
{
    outPolyIndex = SWalkablePolygon::InvalidPoly;
    GUCEF::vector< UInt32 > validPolys;
    GUCEF::vector< Float32 > cumAreas;
    Float32 totalArea = 0.0f;

    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        if ( !IsPolygonWalkable( static_cast< UInt32 >( p ), filter ) )
            continue;
        const Float32 area = ComputePolygonAreaXZ( static_cast< UInt32 >( p ) );
        if ( area <= 1e-6f )
            continue;
        totalArea += area;
        validPolys.push_back( static_cast< UInt32 >( p ) );
        cumAreas.push_back( totalArea );
    }
    if ( validPolys.empty() )
        return false;

    const Float32 pick = rng.NextFloat32() * totalArea;
    size_t idx = validPolys.size() - 1U;
    for ( size_t i = 0U; i < cumAreas.size(); ++i )
    {
        if ( pick <= cumAreas[ i ] )
        {
            idx = i;
            break;
        }
    }
    outPolyIndex = validPolys[ idx ];
    outPoint = SampleRandomPointInPolygon( outPolyIndex, rng );
    return true;
}

bool
CWalkableMesh::FindRandomReachablePointInRadius( const MATH::TFloat32Point3D& origin,
                                                 Float32 radius,
                                                 MATH::CRandomStream& rng,
                                                 MATH::TFloat32Point3D& outPoint,
                                                 UInt32& outPolyIndex,
                                                 const SWalkableQueryFilter& filter ) const
{
    outPolyIndex = SWalkablePolygon::InvalidPoly;
    if ( !( radius > 0.0f ) )
        return false;

    MATH::TFloat32Point3D snap;
    UInt32 startPoly = SWalkablePolygon::InvalidPoly;
    if ( !FindNearestPoint( origin, filter, snap, startPoly ) )
        return false;

    const Float32 rSq = radius * radius;
    GUCEF::vector< UInt8 > visited( m_polygons.size(), static_cast< UInt8 >( 0U ) );
    GUCEF::vector< UInt32 > reachable;
    GUCEF::vector< Float32 > cumAreas;
    Float32 totalArea = 0.0f;

    GUCEF::vector< UInt32 > queue;
    visited[ startPoly ] = 1U;
    queue.push_back( startPoly );
    size_t head = 0U;

    while ( head < queue.size() )
    {
        const UInt32 p = queue[ head++ ];
        const Float32 area = ComputePolygonAreaXZ( p );
        if ( area > 1e-6f )
        {
            totalArea += area;
            reachable.push_back( p );
            cumAreas.push_back( totalArea );
        }

        const SWalkablePolygon& poly = m_polygons[ p ];
        for ( size_t e = 0U; e < poly.neighborPolys.size(); ++e )
        {
            const UInt32 nb = poly.neighborPolys[ e ];
            if ( SWalkablePolygon::InvalidPoly == nb || visited[ nb ] != 0U || !IsPolygonWalkable( nb, filter ) )
                continue;
            const MATH::TFloat32Point3D q = ClosestPointOnPolygonXZ( nb, snap );
            if ( WalkableMeshInternal::DistSqXZ( snap, q ) <= rSq )
            {
                visited[ nb ] = 1U;
                queue.push_back( nb );
            }
        }
    }

    if ( reachable.empty() )
        return false;

    for ( int attempt = 0; attempt < 16; ++attempt )
    {
        const Float32 pick = rng.NextFloat32() * totalArea;
        size_t idx = reachable.size() - 1U;
        for ( size_t i = 0U; i < cumAreas.size(); ++i )
        {
            if ( pick <= cumAreas[ i ] )
            {
                idx = i;
                break;
            }
        }
        const UInt32 polyIdx = reachable[ idx ];
        const MATH::TFloat32Point3D candidate = SampleRandomPointInPolygon( polyIdx, rng );
        if ( WalkableMeshInternal::DistSqXZ( snap, candidate ) <= rSq )
        {
            outPolyIndex = polyIdx;
            outPoint = candidate;
            return true;
        }
    }

    /* Deterministic fallback clamped along direction toward centroid of start poly */
    outPolyIndex = startPoly;
    outPoint = snap;
    return true;
}

bool
CWalkableMesh::FindPolygonCorridor( const MATH::TFloat32Point3D& startPos,
                                    const MATH::TFloat32Point3D& goalPos,
                                    GUCEF::vector< SWalkableCorridorStep >& outCorridor,
                                    UInt32& outExpandedPolys,
                                    bool& outIsPartial,
                                    UInt32 allowedAreaMask,
                                    bool allowPartialPath ) const
{
    SWalkableQueryFilter filter( allowedAreaMask, allowPartialPath );
    return FindPolygonCorridor( startPos, goalPos, outCorridor, outExpandedPolys, outIsPartial, filter );
}

bool
CWalkableMesh::FindPolygonCorridor( const MATH::TFloat32Point3D& startPos,
                                    const MATH::TFloat32Point3D& goalPos,
                                    GUCEF::vector< SWalkableCorridorStep >& outCorridor,
                                    UInt32& outExpandedPolys,
                                    bool& outIsPartial,
                                    const SWalkableQueryFilter& filter ) const
{
    outCorridor.clear();
    outExpandedPolys = 0U;
    outIsPartial = false;

    MATH::TFloat32Point3D sNear, gNear;
    UInt32 startPoly = SWalkablePolygon::InvalidPoly;
    UInt32 goalPoly = SWalkablePolygon::InvalidPoly;
    if ( !FindNearestPoint( startPos, filter, sNear, startPoly ) )
        return false;
    if ( !FindNearestPoint( goalPos, filter, gNear, goalPoly ) )
    {
        if ( !filter.allowPartialPath )
            return false;
        goalPoly = SWalkablePolygon::InvalidPoly;
    }

    if ( startPoly == goalPoly )
    {
        outCorridor.push_back( SWalkableCorridorStep( startPoly, 0xFFFFFFFFU, SOffMeshLink::InvalidLink ) );
        return true;
    }

    /* Compute minimum cost factor across active filter & polygons so heuristic remains strictly admissible */
    Float32 minCostFactor = filter.ComputeMinPossibleCostFactor();
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        if ( IsPolygonWalkable( static_cast< UInt32 >( p ), filter ) )
        {
            const Float32 combined = m_polygons[ p ].costMultiplier * filter.ComputeAreaCostMultiplier( m_polygons[ p ].areaFlags );
            if ( combined < minCostFactor )
                minCostFactor = combined;
        }
    }
    if ( minCostFactor < 0.001f )
        minCostFactor = 0.001f;

    const size_t np = m_polygons.size();
    const Float32 kInf = 1e30f;
    GUCEF::vector< Float32 > gScore( np, kInf );
    GUCEF::vector< UInt32 > parentPoly( np, SWalkablePolygon::InvalidPoly );
    GUCEF::vector< UInt32 > parentEdge( np, 0xFFFFFFFFU );
    GUCEF::vector< UInt32 > parentLink( np, SOffMeshLink::InvalidLink );
    GUCEF::vector< MATH::TFloat32Point3D > entryPoint( np );
    GUCEF::vector< UInt8 > closed( np, static_cast< UInt8 >( 0U ) );
    GUCEF::vector< WalkableMeshInternal::SHeapItem > openHeap;

    gScore[ startPoly ] = 0.0f;
    entryPoint[ startPoly ] = sNear;
    WalkableMeshInternal::HeapPush( openHeap, WalkableMeshInternal::Dist3( sNear, goalPos ) * minCostFactor, startPoly );

    UInt32 bestPartialPoly = startPoly;
    Float32 bestPartialH = WalkableMeshInternal::Dist3( sNear, goalPos );
    bool found = false;

    while ( !openHeap.empty() )
    {
        const WalkableMeshInternal::SHeapItem cur = WalkableMeshInternal::HeapPop( openHeap );
        const UInt32 u = cur.polyIndex;
        if ( closed[ u ] != 0U )
            continue;
        closed[ u ] = 1U;
        ++outExpandedPolys;

        if ( u == goalPoly )
        {
            found = true;
            break;
        }
        if ( filter.maxExpandedPolys > 0U && outExpandedPolys >= filter.maxExpandedPolys )
            break;

        const Float32 hCurr = WalkableMeshInternal::Dist3( entryPoint[ u ], goalPos );
        if ( hCurr < bestPartialH )
        {
            bestPartialH = hCurr;
            bestPartialPoly = u;
        }

        const SWalkablePolygon& poly = m_polygons[ u ];
        const size_t vc = poly.vertexIndices.size();
        for ( size_t e = 0U; e < vc; ++e )
        {
            const UInt32 v = poly.neighborPolys[ e ];
            if ( SWalkablePolygon::InvalidPoly == v || closed[ v ] != 0U )
                continue;
            if ( !IsPolygonWalkable( v, filter ) )
                continue;

            const MATH::TFloat32Point3D& ea = m_vertices[ poly.vertexIndices[ e ] ];
            const MATH::TFloat32Point3D& eb = m_vertices[ poly.vertexIndices[ ( e + 1U ) % vc ] ];
            const MATH::TFloat32Point3D edgeMid( ( ea.x + eb.x ) * 0.5f, ( ea.y + eb.y ) * 0.5f, ( ea.z + eb.z ) * 0.5f );

            const Float32 areaCost = m_polygons[ v ].costMultiplier * filter.ComputeAreaCostMultiplier( m_polygons[ v ].areaFlags );
            const Float32 stepCost = WalkableMeshInternal::Dist3( entryPoint[ u ], edgeMid ) * areaCost;
            const Float32 ng = gScore[ u ] + stepCost;
            if ( ng < gScore[ v ] )
            {
                gScore[ v ] = ng;
                parentPoly[ v ] = u;
                parentEdge[ v ] = static_cast< UInt32 >( e );
                parentLink[ v ] = SOffMeshLink::InvalidLink;
                entryPoint[ v ] = edgeMid;
                WalkableMeshInternal::HeapPush( openHeap, ng + WalkableMeshInternal::Dist3( edgeMid, goalPos ) * minCostFactor, v );
            }
        }

        for ( size_t l = 0U; l < m_offMeshLinks.size(); ++l )
        {
            const SOffMeshLink& link = m_offMeshLinks[ l ];
            if ( !filter.PassesAreaFlags( link.areaFlags ) )
                continue;
            UInt32 target = SWalkablePolygon::InvalidPoly;
            MATH::TFloat32Point3D linkEnter;
            MATH::TFloat32Point3D linkExit;
            if ( link.startPoly == u )
            {
                target = link.endPoly;
                linkEnter = link.startPos;
                linkExit = link.endPos;
            }
            else if ( link.bidirectional && link.endPoly == u )
            {
                target = link.startPoly;
                linkEnter = link.endPos;
                linkExit = link.startPos;
            }
            else
                continue;

            if ( SWalkablePolygon::InvalidPoly == target || closed[ target ] != 0U )
                continue;
            if ( !IsPolygonWalkable( target, filter ) )
                continue;

            const Float32 linkCost = link.cost * filter.ComputeAreaCostMultiplier( link.areaFlags );
            const Float32 approachCost = WalkableMeshInternal::Dist3( entryPoint[ u ], linkEnter ) *
                                         ( poly.costMultiplier * filter.ComputeAreaCostMultiplier( poly.areaFlags ) );
            const Float32 ng = gScore[ u ] + approachCost + linkCost;
            if ( ng < gScore[ target ] )
            {
                gScore[ target ] = ng;
                parentPoly[ target ] = u;
                parentEdge[ target ] = 0xFFFFFFFFU;
                parentLink[ target ] = link.linkId;
                entryPoint[ target ] = linkExit;
                WalkableMeshInternal::HeapPush( openHeap, ng + WalkableMeshInternal::Dist3( linkExit, goalPos ) * minCostFactor, target );
            }
        }
    }

    UInt32 trace = found ? goalPoly : ( filter.allowPartialPath ? bestPartialPoly : SWalkablePolygon::InvalidPoly );
    if ( SWalkablePolygon::InvalidPoly == trace )
        return false;
    outIsPartial = !found;

    GUCEF::vector< SWalkableCorridorStep > reversed;
    while ( SWalkablePolygon::InvalidPoly != trace )
    {
        reversed.push_back( SWalkableCorridorStep( trace, parentEdge[ trace ], parentLink[ trace ] ) );
        if ( trace == startPoly )
            break;
        trace = parentPoly[ trace ];
    }

    outCorridor.reserve( reversed.size() );
    for ( size_t i = reversed.size(); i > 0U; --i )
        outCorridor.push_back( reversed[ i - 1U ] );

    return true;
}

void
CWalkableMesh::FunnelSmoothSegment( const MATH::TFloat32Point3D& segStart,
                                    const MATH::TFloat32Point3D& segGoal,
                                    const GUCEF::vector< SWalkableCorridorStep >& corridor,
                                    size_t segBegin,
                                    size_t segEndInclusive,
                                    GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints,
                                    GUCEF::vector< SWalkablePathWaypoint >* outDetailed ) const
{
    const UInt32 segAreaFlags = corridor[ segBegin ].polyIndex < m_polygons.size()
                                    ? m_polygons[ corridor[ segBegin ].polyIndex ].areaFlags
                                    : 1U;

    if ( outWaypoints.empty() || WalkableMeshInternal::DistSqXZ( outWaypoints.back(), segStart ) > 1e-6f )
    {
        outWaypoints.push_back( segStart );
        if ( GUCEF_NULL != outDetailed )
        {
            SWalkablePathWaypoint dw;
            dw.position = segStart;
            dw.areaFlags = segAreaFlags;
            outDetailed->push_back( dw );
        }
    }

    if ( segBegin >= segEndInclusive )
    {
        if ( WalkableMeshInternal::DistSqXZ( outWaypoints.back(), segGoal ) > 1e-6f )
        {
            outWaypoints.push_back( segGoal );
            if ( GUCEF_NULL != outDetailed )
            {
                SWalkablePathWaypoint dw;
                dw.position = segGoal;
                dw.areaFlags = segAreaFlags;
                outDetailed->push_back( dw );
            }
        }
        return;
    }

    GUCEF::vector< MATH::TFloat32Point3D > portalLeft;
    GUCEF::vector< MATH::TFloat32Point3D > portalRight;
    portalLeft.push_back( segStart );
    portalRight.push_back( segStart );

    for ( size_t i = segBegin + 1U; i <= segEndInclusive; ++i )
    {
        const SWalkableCorridorStep& step = corridor[ i ];
        const UInt32 prevPolyIdx = corridor[ i - 1U ].polyIndex;
        if ( step.viaEdgeIndex == 0xFFFFFFFFU || prevPolyIdx >= m_polygons.size() )
            continue;

        const SWalkablePolygon& prevPoly = m_polygons[ prevPolyIdx ];
        if ( step.viaEdgeIndex >= prevPoly.vertexIndices.size() )
            continue;

        const UInt32 e0 = step.viaEdgeIndex;
        const UInt32 e1 = ( step.viaEdgeIndex + 1U ) % static_cast< UInt32 >( prevPoly.vertexIndices.size() );
        const MATH::TFloat32Point3D& a = m_vertices[ prevPoly.vertexIndices[ e0 ] ];
        const MATH::TFloat32Point3D& b = m_vertices[ prevPoly.vertexIndices[ e1 ] ];
        const MATH::TFloat32Point3D& ref = prevPoly.centroid;

        if ( WalkableMeshInternal::TriAreaXZ( ref.x, ref.z, a.x, a.z, b.x, b.z ) >= 0.0f )
        {
            portalRight.push_back( a );
            portalLeft.push_back( b );
        }
        else
        {
            portalLeft.push_back( a );
            portalRight.push_back( b );
        }
    }

    portalLeft.push_back( segGoal );
    portalRight.push_back( segGoal );

    MATH::TFloat32Point3D portalApex = portalLeft[ 0 ];
    MATH::TFloat32Point3D portalLeftPt = portalLeft[ 0 ];
    MATH::TFloat32Point3D portalRightPt = portalRight[ 0 ];
    size_t apexIndex = 0U;
    size_t leftIndex = 0U;
    size_t rightIndex = 0U;

    const size_t nPortals = portalLeft.size();
    for ( size_t i = 1U; i < nPortals; ++i )
    {
        const MATH::TFloat32Point3D& left = portalLeft[ i ];
        const MATH::TFloat32Point3D& right = portalRight[ i ];

        if ( WalkableMeshInternal::TriAreaXZ( portalApex.x, portalApex.z, portalRightPt.x, portalRightPt.z, right.x, right.z ) >= 0.0f )
        {
            if ( WalkableMeshInternal::DistSqXZ( portalApex, portalRightPt ) < 1e-8f ||
                 WalkableMeshInternal::TriAreaXZ( portalApex.x, portalApex.z, portalLeftPt.x, portalLeftPt.z, right.x, right.z ) < 0.0f )
            {
                portalRightPt = right;
                rightIndex = i;
            }
            else
            {
                if ( WalkableMeshInternal::DistSqXZ( outWaypoints.back(), portalLeftPt ) > 1e-6f )
                {
                    outWaypoints.push_back( portalLeftPt );
                    if ( GUCEF_NULL != outDetailed )
                    {
                        SWalkablePathWaypoint dw;
                        dw.position = portalLeftPt;
                        dw.areaFlags = segAreaFlags;
                        outDetailed->push_back( dw );
                    }
                }
                portalApex = portalLeftPt;
                apexIndex = leftIndex;
                portalLeftPt = portalApex;
                portalRightPt = portalApex;
                leftIndex = apexIndex;
                rightIndex = apexIndex;
                i = apexIndex;
                continue;
            }
        }

        if ( WalkableMeshInternal::TriAreaXZ( portalApex.x, portalApex.z, portalLeftPt.x, portalLeftPt.z, left.x, left.z ) <= 0.0f )
        {
            if ( WalkableMeshInternal::DistSqXZ( portalApex, portalLeftPt ) < 1e-8f ||
                 WalkableMeshInternal::TriAreaXZ( portalApex.x, portalApex.z, portalRightPt.x, portalRightPt.z, left.x, left.z ) > 0.0f )
            {
                portalLeftPt = left;
                leftIndex = i;
            }
            else
            {
                if ( WalkableMeshInternal::DistSqXZ( outWaypoints.back(), portalRightPt ) > 1e-6f )
                {
                    outWaypoints.push_back( portalRightPt );
                    if ( GUCEF_NULL != outDetailed )
                    {
                        SWalkablePathWaypoint dw;
                        dw.position = portalRightPt;
                        dw.areaFlags = segAreaFlags;
                        outDetailed->push_back( dw );
                    }
                }
                portalApex = portalRightPt;
                apexIndex = rightIndex;
                portalLeftPt = portalApex;
                portalRightPt = portalApex;
                leftIndex = apexIndex;
                rightIndex = apexIndex;
                i = apexIndex;
                continue;
            }
        }
    }

    if ( WalkableMeshInternal::DistSqXZ( outWaypoints.back(), segGoal ) > 1e-6f )
    {
        outWaypoints.push_back( segGoal );
        if ( GUCEF_NULL != outDetailed )
        {
            SWalkablePathWaypoint dw;
            dw.position = segGoal;
            dw.areaFlags = segAreaFlags;
            outDetailed->push_back( dw );
        }
    }
}

void
CWalkableMesh::FunnelSmoothCorridor( const MATH::TFloat32Point3D& startPos,
                                     const MATH::TFloat32Point3D& goalPos,
                                     const GUCEF::vector< SWalkableCorridorStep >& corridor,
                                     GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints ) const
{
    outWaypoints.clear();
    if ( corridor.empty() )
        return;

    size_t segBegin = 0U;
    MATH::TFloat32Point3D segStart = startPos;
    if ( corridor[ 0 ].polyIndex < m_polygons.size() )
        segStart.y = SamplePolygonHeight( corridor[ 0 ].polyIndex, segStart.x, segStart.z );

    for ( size_t i = 1U; i < corridor.size(); ++i )
    {
        if ( corridor[ i ].offMeshLinkId != SOffMeshLink::InvalidLink )
        {
            const SOffMeshLink* link = FindOffMeshLinkById( corridor[ i ].offMeshLinkId );
            if ( GUCEF_NULL != link )
            {
                const bool forward = ( corridor[ i - 1U ].polyIndex == link->startPoly );
                const MATH::TFloat32Point3D linkEnter = forward ? link->startPos : link->endPos;
                const MATH::TFloat32Point3D linkExit = forward ? link->endPos : link->startPos;
                FunnelSmoothSegment( segStart, linkEnter, corridor, segBegin, i - 1U, outWaypoints, GUCEF_NULL );
                segBegin = i;
                segStart = linkExit;
            }
        }
    }

    MATH::TFloat32Point3D segGoal = goalPos;
    if ( corridor.back().polyIndex < m_polygons.size() )
        segGoal.y = SamplePolygonHeight( corridor.back().polyIndex, segGoal.x, segGoal.z );
    FunnelSmoothSegment( segStart, segGoal, corridor, segBegin, corridor.size() - 1U, outWaypoints, GUCEF_NULL );
}

bool
CWalkableMesh::FindPath( const MATH::TFloat32Point3D& startPos,
                         const MATH::TFloat32Point3D& goalPos,
                         SWalkablePathResult& outResult,
                         UInt32 allowedAreaMask,
                         bool allowPartialPath ) const
{
    SWalkableQueryFilter filter( allowedAreaMask, allowPartialPath );
    return FindPath( startPos, goalPos, outResult, filter );
}

bool
CWalkableMesh::FindPath( const MATH::TFloat32Point3D& startPos,
                         const MATH::TFloat32Point3D& goalPos,
                         SWalkablePathResult& outResult,
                         const SWalkableQueryFilter& filter ) const
{
    outResult.Clear();
    if ( !FindPolygonCorridor( startPos, goalPos, outResult.corridor, outResult.expandedPolys,
                               outResult.isPartial, filter ) )
        return false;

    for ( size_t i = 0U; i < outResult.corridor.size(); ++i )
    {
        if ( outResult.corridor[ i ].offMeshLinkId != SOffMeshLink::InvalidLink )
            outResult.usedOffMeshLinkIds.push_back( outResult.corridor[ i ].offMeshLinkId );
    }

    MATH::TFloat32Point3D resolvedGoal = goalPos;
    if ( outResult.isPartial && !outResult.corridor.empty() )
        resolvedGoal = m_polygons[ outResult.corridor.back().polyIndex ].centroid;

    /* Run funnel smoothing while annotating off-mesh link start/end waypoints */
    size_t segBegin = 0U;
    MATH::TFloat32Point3D segStart = startPos;
    if ( outResult.corridor[ 0 ].polyIndex < m_polygons.size() )
        segStart.y = SamplePolygonHeight( outResult.corridor[ 0 ].polyIndex, segStart.x, segStart.z );

    for ( size_t i = 1U; i < outResult.corridor.size(); ++i )
    {
        if ( outResult.corridor[ i ].offMeshLinkId != SOffMeshLink::InvalidLink )
        {
            const SOffMeshLink* link = FindOffMeshLinkById( outResult.corridor[ i ].offMeshLinkId );
            if ( GUCEF_NULL != link )
            {
                const bool forward = ( outResult.corridor[ i - 1U ].polyIndex == link->startPoly );
                const MATH::TFloat32Point3D linkEnter = forward ? link->startPos : link->endPos;
                const MATH::TFloat32Point3D linkExit = forward ? link->endPos : link->startPos;
                FunnelSmoothSegment( segStart, linkEnter, outResult.corridor, segBegin, i - 1U, outResult.waypoints, &outResult.detailedWaypoints );

                if ( !outResult.detailedWaypoints.empty() )
                {
                    outResult.detailedWaypoints.back().isOffMeshLinkStart = true;
                    outResult.detailedWaypoints.back().offMeshLinkId = link->linkId;
                    outResult.detailedWaypoints.back().offMeshUserTag = link->userTag;
                    outResult.detailedWaypoints.back().areaFlags = link->areaFlags;
                }

                SWalkablePathWaypoint exitWp;
                exitWp.position = linkExit;
                exitWp.isOffMeshLinkEnd = true;
                exitWp.offMeshLinkId = link->linkId;
                exitWp.offMeshUserTag = link->userTag;
                exitWp.areaFlags = link->areaFlags;
                outResult.waypoints.push_back( linkExit );
                outResult.detailedWaypoints.push_back( exitWp );

                segBegin = i;
                segStart = linkExit;
            }
        }
    }

    if ( outResult.corridor.back().polyIndex < m_polygons.size() )
        resolvedGoal.y = SamplePolygonHeight( outResult.corridor.back().polyIndex, resolvedGoal.x, resolvedGoal.z );
    FunnelSmoothSegment( segStart, resolvedGoal, outResult.corridor, segBegin, outResult.corridor.size() - 1U, outResult.waypoints, &outResult.detailedWaypoints );

    Float32 len = 0.0f;
    for ( size_t i = 1U; i < outResult.waypoints.size(); ++i )
        len += WalkableMeshInternal::Dist3( outResult.waypoints[ i - 1U ], outResult.waypoints[ i ] );

    outResult.totalLength = len;
    outResult.found = !outResult.waypoints.empty();
    return outResult.found;
}

bool
CWalkableMesh::SaveToDataNode( CORE::CDataNode& outNode ) const
{
    outNode.Clear();
    outNode.SetName( "WalkableMesh" );
    outNode.SetAttribute( "version", static_cast< UInt32 >( 1U ) );

    CORE::CDataNode* vertsNode = outNode.AddChild( "Vertices" );
    if ( GUCEF_NULL == vertsNode )
        return false;
    for ( size_t i = 0U; i < m_vertices.size(); ++i )
    {
        CORE::CDataNode* vn = vertsNode->AddChild( "V" );
        vn->SetAttribute( "x", m_vertices[ i ].x );
        vn->SetAttribute( "y", m_vertices[ i ].y );
        vn->SetAttribute( "z", m_vertices[ i ].z );
    }

    CORE::CDataNode* polysNode = outNode.AddChild( "Polygons" );
    if ( GUCEF_NULL == polysNode )
        return false;
    for ( size_t p = 0U; p < m_polygons.size(); ++p )
    {
        const SWalkablePolygon& poly = m_polygons[ p ];
        CORE::CDataNode* pn = polysNode->AddChild( "P" );
        pn->SetAttribute( "area", poly.baseAreaFlags );
        pn->SetAttribute( "cost", poly.baseCostMultiplier );
        CORE::CString idxStr;
        for ( size_t k = 0U; k < poly.vertexIndices.size(); ++k )
        {
            if ( k > 0U )
                idxStr += ",";
            idxStr += CORE::ToString( poly.vertexIndices[ k ] );
        }
        pn->SetAttribute( "idx", idxStr );
    }

    CORE::CDataNode* linksNode = outNode.AddChild( "OffMeshLinks" );
    if ( GUCEF_NULL == linksNode )
        return false;
    for ( size_t l = 0U; l < m_offMeshLinks.size(); ++l )
    {
        const SOffMeshLink& lk = m_offMeshLinks[ l ];
        CORE::CDataNode* ln = linksNode->AddChild( "L" );
        ln->SetAttribute( "sx", lk.startPos.x );
        ln->SetAttribute( "sy", lk.startPos.y );
        ln->SetAttribute( "sz", lk.startPos.z );
        ln->SetAttribute( "ex", lk.endPos.x );
        ln->SetAttribute( "ey", lk.endPos.y );
        ln->SetAttribute( "ez", lk.endPos.z );
        ln->SetAttribute( "radius", lk.radius );
        ln->SetAttribute( "cost", lk.cost );
        ln->SetAttribute( "area", lk.areaFlags );
        ln->SetAttribute( "bidir", lk.bidirectional );
        ln->SetAttribute( "tag", lk.userTag );
    }

    return true;
}

bool
CWalkableMesh::LoadFromDataNode( const CORE::CDataNode& inNode )
{
    Clear();

    const CORE::CDataNode* vertsNode = inNode.FindChild( "Vertices" );
    if ( GUCEF_NULL == vertsNode )
        return false;
    for ( CORE::CDataNode::const_iterator it = vertsNode->ConstBegin(); it != vertsNode->ConstEnd(); ++it )
    {
        const CORE::CDataNode* vn = *it;
        if ( GUCEF_NULL == vn || vn->GetName() != "V" )
            continue;
        const Float32 x = vn->GetAttributeValueOrChildValueByName( "x" ).AsFloat32( 0.0f );
        const Float32 y = vn->GetAttributeValueOrChildValueByName( "y" ).AsFloat32( 0.0f );
        const Float32 z = vn->GetAttributeValueOrChildValueByName( "z" ).AsFloat32( 0.0f );
        AddVertex( MATH::TFloat32Point3D( x, y, z ) );
    }

    const CORE::CDataNode* polysNode = inNode.FindChild( "Polygons" );
    if ( GUCEF_NULL == polysNode )
        return false;
    for ( CORE::CDataNode::const_iterator it = polysNode->ConstBegin(); it != polysNode->ConstEnd(); ++it )
    {
        const CORE::CDataNode* pn = *it;
        if ( GUCEF_NULL == pn || pn->GetName() != "P" )
            continue;
        const UInt32 area = pn->GetAttributeValueOrChildValueByName( "area" ).AsUInt32( 1U );
        const Float32 cost = pn->GetAttributeValueOrChildValueByName( "cost" ).AsFloat32( 1.0f );
        const CORE::CString idxStr = pn->GetAttributeValueOrChildValueByName( "idx" ).AsString();
        CORE::CString::StringVector parts = idxStr.ParseElements( ',', false );
        GUCEF::vector< UInt32 > indices;
        indices.reserve( parts.size() );
        for ( size_t k = 0U; k < parts.size(); ++k )
            indices.push_back( CORE::StringToUInt32( parts[ k ], 0U ) );
        if ( indices.size() >= 3U )
            AddConvexPolygon( &indices[ 0 ], static_cast< UInt32 >( indices.size() ), area, cost );
    }

    RebuildAdjacency( 0.0f );

    const CORE::CDataNode* linksNode = inNode.FindChild( "OffMeshLinks" );
    if ( GUCEF_NULL != linksNode )
    {
        for ( CORE::CDataNode::const_iterator it = linksNode->ConstBegin(); it != linksNode->ConstEnd(); ++it )
        {
            const CORE::CDataNode* ln = *it;
            if ( GUCEF_NULL == ln || ln->GetName() != "L" )
                continue;
            const MATH::TFloat32Point3D sp(
                ln->GetAttributeValueOrChildValueByName( "sx" ).AsFloat32( 0.0f ),
                ln->GetAttributeValueOrChildValueByName( "sy" ).AsFloat32( 0.0f ),
                ln->GetAttributeValueOrChildValueByName( "sz" ).AsFloat32( 0.0f ) );
            const MATH::TFloat32Point3D ep(
                ln->GetAttributeValueOrChildValueByName( "ex" ).AsFloat32( 0.0f ),
                ln->GetAttributeValueOrChildValueByName( "ey" ).AsFloat32( 0.0f ),
                ln->GetAttributeValueOrChildValueByName( "ez" ).AsFloat32( 0.0f ) );
            const Float32 radius = ln->GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( 0.5f );
            const Float32 cost = ln->GetAttributeValueOrChildValueByName( "cost" ).AsFloat32( 1.0f );
            const UInt32 area = ln->GetAttributeValueOrChildValueByName( "area" ).AsUInt32( 1U );
            const bool bidir = ln->GetAttributeValueOrChildValueByName( "bidir" ).AsBool( true );
            const UInt32 tag = ln->GetAttributeValueOrChildValueByName( "tag" ).AsUInt32( 0U );
            AddOffMeshLink( sp, ep, radius, cost, area, bidir, tag );
        }
    }

    return !m_polygons.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GEOMETRY */
} /* namespace GUCEF */
