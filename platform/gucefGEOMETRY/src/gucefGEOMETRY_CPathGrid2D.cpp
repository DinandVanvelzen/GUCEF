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

#ifndef GUCEF_GEOMETRY_CPATHGRID2D_H
#include "gucefGEOMETRY_CPathGrid2D.h"
#define GUCEF_GEOMETRY_CPATHGRID2D_H
#endif /* GUCEF_GEOMETRY_CPATHGRID2D_H ? */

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

namespace PathGridInternal {

struct SMinHeapItem
{
    Float32 f;
    UInt32 nodeIndex;

    bool operator<( const SMinHeapItem& other ) const
    {
        return f < other.f;
    }
};

static void
HeapPush( GUCEF::vector< SMinHeapItem >& heap, Float32 f, UInt32 nodeIndex )
{
    SMinHeapItem item;
    item.f = f;
    item.nodeIndex = nodeIndex;
    heap.push_back( item );

    size_t i = heap.size() - 1U;
    while ( i > 0U )
    {
        const size_t parent = ( i - 1U ) >> 1;
        if ( heap[ parent ].f <= heap[ i ].f )
            break;
        const SMinHeapItem tmp = heap[ parent ];
        heap[ parent ] = heap[ i ];
        heap[ i ] = tmp;
        i = parent;
    }
}

static SMinHeapItem
HeapPop( GUCEF::vector< SMinHeapItem >& heap )
{
    const SMinHeapItem top = heap[ 0 ];
    const SMinHeapItem last = heap.back();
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
            const SMinHeapItem tmp = heap[ i ];
            heap[ i ] = heap[ smallest ];
            heap[ smallest ] = tmp;
            i = smallest;
        }
    }
    return top;
}

static Int32
AbsInt( Int32 v )
{
    return v < 0 ? -v : v;
}

static Int32
SignInt( Int32 v )
{
    return v > 0 ? 1 : ( v < 0 ? -1 : 0 );
}

static void
AppendLineCells( Int32 x0, Int32 z0, Int32 x1, Int32 z1, GUCEF::vector< SPathGridCell >& outCells )
{
    Int32 dx = AbsInt( x1 - x0 );
    Int32 dz = AbsInt( z1 - z0 );
    Int32 sx = x0 < x1 ? 1 : -1;
    Int32 sz = z0 < z1 ? 1 : -1;
    Int32 err = dx - dz;
    Int32 x = x0;
    Int32 z = z0;

    for ( ;; )
    {
        if ( outCells.empty() || outCells.back().x != x || outCells.back().z != z )
            outCells.push_back( SPathGridCell( x, z ) );
        if ( x == x1 && z == z1 )
            break;
        const Int32 e2 = err * 2;
        if ( e2 > -dz )
        {
            err -= dz;
            x += sx;
        }
        if ( e2 < dx )
        {
            err += dx;
            z += sz;
        }
    }
}

static const Int32 g_dirX[ 8 ] = {  1, -1,  0,  0,  1,  1, -1, -1 };
static const Int32 g_dirZ[ 8 ] = {  0,  0,  1, -1,  1, -1,  1, -1 };
static const Float32 g_dirDist[ 8 ] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.41421356f, 1.41421356f, 1.41421356f, 1.41421356f };

} /* namespace PathGridInternal */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPathGrid2D::CPathGrid2D( void )
    : m_width( 0U )
    , m_height( 0U )
    , m_cellSize( 1.0f )
    , m_originX( 0.0f )
    , m_originZ( 0.0f )
    , m_defaultHeightY( 0.0f )
    , m_staticBlocked()
    , m_dynamicBlockRefCount()
    , m_cellCost()
    , m_cellHeight()
    , m_cellAreaFlags()
    , m_cellClearance()
    , m_dynamicObstacles()
    , m_nextObstacleId( 1U )
    , m_nonUniformCostCount( 0U )
    , m_minCellCost( 1.0f )
    , m_clusterSize( 16U )
    , m_clustersX( 0U )
    , m_clustersZ( 0U )
    , m_hierarchyBuilt( false )
    , m_hierarchyNeedsFullRebuild( true )
    , m_hierarchyFullRebuildCount( 0U )
    , m_hierarchyIncrementalClusterRebuildCount( 0U )
    , m_clusterDirty()
    , m_portalNodes()
    , m_clusterPortalIndices()
{
}

CPathGrid2D::~CPathGrid2D()
{
}

bool
CPathGrid2D::Initialize( UInt32 width,
                         UInt32 height,
                         Float32 cellSize,
                         Float32 originX,
                         Float32 originZ,
                         Float32 defaultHeightY )
{
    if ( 0U == width || 0U == height || !( cellSize > 0.0f ) )
        return false;

    const UInt64 totalCells = static_cast< UInt64 >( width ) * static_cast< UInt64 >( height );
    if ( totalCells > static_cast< UInt64 >( 1U << 24 ) )
        return false;

    Clear();

    m_width = width;
    m_height = height;
    m_cellSize = cellSize;
    m_originX = originX;
    m_originZ = originZ;
    m_defaultHeightY = defaultHeightY;

    const size_t n = static_cast< size_t >( totalCells );
    m_staticBlocked.assign( n, static_cast< UInt8 >( 0U ) );
    m_dynamicBlockRefCount.assign( n, 0U );
    m_cellCost.assign( n, 1.0f );
    m_cellHeight.assign( n, defaultHeightY );
    m_cellAreaFlags.assign( n, 1U );
    m_cellClearance.clear();
    m_minCellCost = 1.0f;
    m_hierarchyNeedsFullRebuild = true;
    m_hierarchyBuilt = false;
    m_hierarchyFullRebuildCount = 0U;
    m_hierarchyIncrementalClusterRebuildCount = 0U;
    return true;
}

void
CPathGrid2D::Clear( void )
{
    m_width = 0U;
    m_height = 0U;
    m_staticBlocked.clear();
    m_dynamicBlockRefCount.clear();
    m_cellCost.clear();
    m_cellHeight.clear();
    m_cellAreaFlags.clear();
    m_cellClearance.clear();
    m_dynamicObstacles.clear();
    m_nonUniformCostCount = 0U;
    m_minCellCost = 1.0f;
    m_clustersX = 0U;
    m_clustersZ = 0U;
    m_hierarchyBuilt = false;
    m_hierarchyNeedsFullRebuild = true;
    m_hierarchyFullRebuildCount = 0U;
    m_hierarchyIncrementalClusterRebuildCount = 0U;
    m_clusterDirty.clear();
    m_portalNodes.clear();
    m_clusterPortalIndices.clear();
}

void
CPathGrid2D::SetBlocked( Int32 x, Int32 z, bool blocked )
{
    if ( !IsInBounds( x, z ) )
        return;
    const UInt32 idx = CellIndex( x, z );
    const UInt8 val = blocked ? static_cast< UInt8 >( 1U ) : static_cast< UInt8 >( 0U );
    if ( m_staticBlocked[ idx ] != val )
    {
        m_staticBlocked[ idx ] = val;
        m_hierarchyNeedsFullRebuild = true;
    }
}

bool
CPathGrid2D::IsStaticBlocked( Int32 x, Int32 z ) const
{
    if ( !IsInBounds( x, z ) )
        return true;
    return m_staticBlocked[ CellIndex( x, z ) ] != 0U;
}

void
CPathGrid2D::SetCellCost( Int32 x, Int32 z, Float32 cost )
{
    if ( !IsInBounds( x, z ) )
        return;
    const Float32 clamped = cost > 0.001f ? cost : 0.001f;
    const UInt32 idx = CellIndex( x, z );
    const bool wasUniform = fabs( m_cellCost[ idx ] - 1.0f ) <= 1e-5f;
    const bool isUniform = fabs( clamped - 1.0f ) <= 1e-5f;
    if ( wasUniform && !isUniform )
        ++m_nonUniformCostCount;
    else if ( !wasUniform && isUniform && m_nonUniformCostCount > 0U )
        --m_nonUniformCostCount;
    m_cellCost[ idx ] = clamped;
    if ( clamped < m_minCellCost )
        m_minCellCost = clamped;
    MarkClusterAndBordersDirtyForCell( x, z );
}

Float32
CPathGrid2D::GetCellCost( Int32 x, Int32 z ) const
{
    if ( !IsInBounds( x, z ) )
        return 1.0f;
    return m_cellCost[ CellIndex( x, z ) ];
}

void
CPathGrid2D::SetCellHeight( Int32 x, Int32 z, Float32 heightY )
{
    if ( !IsInBounds( x, z ) )
        return;
    m_cellHeight[ CellIndex( x, z ) ] = heightY;
}

Float32
CPathGrid2D::GetCellHeight( Int32 x, Int32 z ) const
{
    if ( !IsInBounds( x, z ) )
        return m_defaultHeightY;
    return m_cellHeight[ CellIndex( x, z ) ];
}

void
CPathGrid2D::SetCellAreaFlags( Int32 x, Int32 z, UInt32 areaFlags )
{
    if ( !IsInBounds( x, z ) )
        return;
    m_cellAreaFlags[ CellIndex( x, z ) ] = areaFlags;
    m_hierarchyNeedsFullRebuild = true;
}

UInt32
CPathGrid2D::GetCellAreaFlags( Int32 x, Int32 z ) const
{
    if ( !IsInBounds( x, z ) )
        return 0U;
    return m_cellAreaFlags[ CellIndex( x, z ) ];
}

bool
CPathGrid2D::IsCellWalkable( Int32 x, Int32 z, UInt32 allowedAreaMask, UInt32 excludedAreaMask ) const
{
    if ( !IsInBounds( x, z ) )
        return false;
    const UInt32 idx = CellIndex( x, z );
    if ( m_staticBlocked[ idx ] != 0U || m_dynamicBlockRefCount[ idx ] > 0U )
        return false;
    const UInt32 flags = m_cellAreaFlags[ idx ];
    return ( flags & allowedAreaMask ) != 0U && ( flags & excludedAreaMask ) == 0U;
}

void
CPathGrid2D::ComputeClearanceField( UInt32 allowedAreaMask, UInt32 excludedAreaMask )
{
    if ( 0U == m_width || 0U == m_height )
    {
        m_cellClearance.clear();
        return;
    }

    const size_t n = static_cast< size_t >( m_width ) * static_cast< size_t >( m_height );
    m_cellClearance.assign( n, 0U );

    /* Bottom-right to top-left DP: largest obstacle-free square (in cells) anchored at (x, z) */
    for ( Int32 z = static_cast< Int32 >( m_height ) - 1; z >= 0; --z )
    {
        for ( Int32 x = static_cast< Int32 >( m_width ) - 1; x >= 0; --x )
        {
            if ( !IsCellWalkable( x, z, allowedAreaMask, excludedAreaMask ) )
            {
                m_cellClearance[ CellIndex( x, z ) ] = 0U;
                continue;
            }
            if ( static_cast< UInt32 >( x + 1 ) >= m_width || static_cast< UInt32 >( z + 1 ) >= m_height )
            {
                m_cellClearance[ CellIndex( x, z ) ] = 1U;
                continue;
            }
            const UInt32 right = m_cellClearance[ CellIndex( x + 1, z ) ];
            const UInt32 down = m_cellClearance[ CellIndex( x, z + 1 ) ];
            const UInt32 diag = m_cellClearance[ CellIndex( x + 1, z + 1 ) ];
            UInt32 mn = right < down ? right : down;
            if ( diag < mn ) mn = diag;
            m_cellClearance[ CellIndex( x, z ) ] = 1U + mn;
        }
    }
}

UInt32
CPathGrid2D::GetCellClearance( Int32 x, Int32 z ) const
{
    if ( !IsInBounds( x, z ) )
        return 0U;
    if ( m_cellClearance.empty() )
        return IsCellWalkable( x, z ) ? 1U : 0U;
    return m_cellClearance[ CellIndex( x, z ) ];
}

UInt32
CPathGrid2D::AddDynamicObstacleRect( Float32 minX, Float32 minZ, Float32 maxX, Float32 maxZ )
{
    if ( 0U == m_width || 0U == m_height )
        return 0U;
    if ( minX > maxX )
    {
        const Float32 tmp = minX;
        minX = maxX;
        maxX = tmp;
    }
    if ( minZ > maxZ )
    {
        const Float32 tmp = minZ;
        minZ = maxZ;
        maxZ = tmp;
    }

    Int32 x0 = static_cast< Int32 >( floor( ( minX - m_originX ) / m_cellSize ) );
    Int32 z0 = static_cast< Int32 >( floor( ( minZ - m_originZ ) / m_cellSize ) );
    Int32 x1 = static_cast< Int32 >( floor( ( maxX - m_originX ) / m_cellSize ) );
    Int32 z1 = static_cast< Int32 >( floor( ( maxZ - m_originZ ) / m_cellSize ) );

    if ( x1 < 0 || z1 < 0 || x0 >= static_cast< Int32 >( m_width ) || z0 >= static_cast< Int32 >( m_height ) )
        return 0U;
    if ( x0 < 0 ) x0 = 0;
    if ( z0 < 0 ) z0 = 0;
    if ( x1 >= static_cast< Int32 >( m_width ) ) x1 = static_cast< Int32 >( m_width ) - 1;
    if ( z1 >= static_cast< Int32 >( m_height ) ) z1 = static_cast< Int32 >( m_height ) - 1;

    SDynamicObstacle obs;
    obs.id = m_nextObstacleId++;
    for ( Int32 z = z0; z <= z1; ++z )
    {
        for ( Int32 x = x0; x <= x1; ++x )
        {
            const UInt32 idx = CellIndex( x, z );
            ++m_dynamicBlockRefCount[ idx ];
            obs.stampedCells.push_back( idx );
            MarkClusterAndBordersDirtyForCell( x, z );
        }
    }
    m_dynamicObstacles.push_back( obs );
    if ( !m_hierarchyBuilt )
        m_hierarchyNeedsFullRebuild = true;
    return obs.id;
}

UInt32
CPathGrid2D::AddDynamicObstacleCircle( Float32 centerX, Float32 centerZ, Float32 radius )
{
    if ( 0U == m_width || 0U == m_height || !( radius > 0.0f ) )
        return 0U;

    const Float32 minX = centerX - radius;
    const Float32 maxX = centerX + radius;
    const Float32 minZ = centerZ - radius;
    const Float32 maxZ = centerZ + radius;

    Int32 x0 = static_cast< Int32 >( floor( ( minX - m_originX ) / m_cellSize ) );
    Int32 z0 = static_cast< Int32 >( floor( ( minZ - m_originZ ) / m_cellSize ) );
    Int32 x1 = static_cast< Int32 >( floor( ( maxX - m_originX ) / m_cellSize ) );
    Int32 z1 = static_cast< Int32 >( floor( ( maxZ - m_originZ ) / m_cellSize ) );

    if ( x1 < 0 || z1 < 0 || x0 >= static_cast< Int32 >( m_width ) || z0 >= static_cast< Int32 >( m_height ) )
        return 0U;
    if ( x0 < 0 ) x0 = 0;
    if ( z0 < 0 ) z0 = 0;
    if ( x1 >= static_cast< Int32 >( m_width ) ) x1 = static_cast< Int32 >( m_width ) - 1;
    if ( z1 >= static_cast< Int32 >( m_height ) ) z1 = static_cast< Int32 >( m_height ) - 1;

    const Float32 rSq = radius * radius;
    SDynamicObstacle obs;
    obs.id = m_nextObstacleId++;
    for ( Int32 z = z0; z <= z1; ++z )
    {
        for ( Int32 x = x0; x <= x1; ++x )
        {
            const Float32 cx = m_originX + ( static_cast< Float32 >( x ) + 0.5f ) * m_cellSize;
            const Float32 cz = m_originZ + ( static_cast< Float32 >( z ) + 0.5f ) * m_cellSize;
            const Float32 dx = cx - centerX;
            const Float32 dz = cz - centerZ;
            if ( dx * dx + dz * dz <= rSq )
            {
                const UInt32 idx = CellIndex( x, z );
                ++m_dynamicBlockRefCount[ idx ];
                obs.stampedCells.push_back( idx );
                MarkClusterAndBordersDirtyForCell( x, z );
            }
        }
    }
    if ( obs.stampedCells.empty() )
        return 0U;
    m_dynamicObstacles.push_back( obs );
    if ( !m_hierarchyBuilt )
        m_hierarchyNeedsFullRebuild = true;
    return obs.id;
}

bool
CPathGrid2D::RemoveDynamicObstacle( UInt32 obstacleId )
{
    for ( size_t i = 0U; i < m_dynamicObstacles.size(); ++i )
    {
        if ( m_dynamicObstacles[ i ].id == obstacleId )
        {
            const GUCEF::vector< UInt32 >& cells = m_dynamicObstacles[ i ].stampedCells;
            for ( size_t c = 0U; c < cells.size(); ++c )
            {
                const UInt32 idx = cells[ c ];
                if ( m_dynamicBlockRefCount[ idx ] > 0U )
                    --m_dynamicBlockRefCount[ idx ];
                const Int32 cx = static_cast< Int32 >( idx % m_width );
                const Int32 cz = static_cast< Int32 >( idx / m_width );
                MarkClusterAndBordersDirtyForCell( cx, cz );
            }
            m_dynamicObstacles.erase( m_dynamicObstacles.begin() + static_cast< ptrdiff_t >( i ) );
            if ( !m_hierarchyBuilt )
                m_hierarchyNeedsFullRebuild = true;
            return true;
        }
    }
    return false;
}

void
CPathGrid2D::ClearDynamicObstacles( void )
{
    if ( !m_dynamicBlockRefCount.empty() )
        m_dynamicBlockRefCount.assign( m_dynamicBlockRefCount.size(), 0U );
    m_dynamicObstacles.clear();
    m_hierarchyNeedsFullRebuild = true;
}

bool
CPathGrid2D::WorldToCell( Float32 worldX, Float32 worldZ, Int32& outX, Int32& outZ ) const
{
    if ( 0U == m_width || 0U == m_height || !( m_cellSize > 0.0f ) )
        return false;
    const Int32 cx = static_cast< Int32 >( floor( ( worldX - m_originX ) / m_cellSize ) );
    const Int32 cz = static_cast< Int32 >( floor( ( worldZ - m_originZ ) / m_cellSize ) );
    if ( !IsInBounds( cx, cz ) )
        return false;
    outX = cx;
    outZ = cz;
    return true;
}

MATH::TFloat32Point3D
CPathGrid2D::CellToWorldCenter( Int32 x, Int32 z ) const
{
    const Float32 wx = m_originX + ( static_cast< Float32 >( x ) + 0.5f ) * m_cellSize;
    const Float32 wz = m_originZ + ( static_cast< Float32 >( z ) + 0.5f ) * m_cellSize;
    const Float32 wy = GetCellHeight( x, z );
    return MATH::TFloat32Point3D( wx, wy, wz );
}

bool
CPathGrid2D::HasGridLineOfSight( Int32 x0, Int32 z0, Int32 x1, Int32 z1, UInt32 allowedAreaMask ) const
{
    if ( !IsCellWalkable( x0, z0, allowedAreaMask ) || !IsCellWalkable( x1, z1, allowedAreaMask ) )
        return false;

    const Int32 dx = PathGridInternal::AbsInt( x1 - x0 );
    const Int32 dz = PathGridInternal::AbsInt( z1 - z0 );
    const Int32 sx = x0 < x1 ? 1 : -1;
    const Int32 sz = z0 < z1 ? 1 : -1;
    Int32 err = dx - dz;
    Int32 x = x0;
    Int32 z = z0;

    for ( ;; )
    {
        if ( !IsCellWalkable( x, z, allowedAreaMask ) )
            return false;
        if ( x == x1 && z == z1 )
            return true;

        const Int32 e2 = err * 2;
        const bool stepX = e2 > -dz;
        const bool stepZ = e2 < dx;
        if ( stepX && stepZ )
        {
            /* Supercover guard: ensure diagonal pass cannot squeeze between two corner-touching blocked cells */
            if ( !IsCellWalkable( x + sx, z, allowedAreaMask ) || !IsCellWalkable( x, z + sz, allowedAreaMask ) )
                return false;
        }
        if ( stepX )
        {
            err -= dz;
            x += sx;
        }
        if ( stepZ )
        {
            err += dx;
            z += sz;
        }
    }
}

void
CPathGrid2D::SmoothPath( const GUCEF::vector< SPathGridCell >& rawCells,
                         GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints,
                         UInt32 allowedAreaMask ) const
{
    outWaypoints.clear();
    if ( rawCells.empty() )
        return;
    if ( rawCells.size() == 1U )
    {
        outWaypoints.push_back( CellToWorldCenter( rawCells[ 0 ].x, rawCells[ 0 ].z ) );
        return;
    }

    size_t anchor = 0U;
    outWaypoints.push_back( CellToWorldCenter( rawCells[ anchor ].x, rawCells[ anchor ].z ) );
    while ( anchor + 1U < rawCells.size() )
    {
        size_t farthest = anchor + 1U;
        for ( size_t probe = rawCells.size() - 1U; probe > anchor + 1U; --probe )
        {
            if ( HasGridLineOfSight( rawCells[ anchor ].x, rawCells[ anchor ].z,
                                     rawCells[ probe ].x, rawCells[ probe ].z,
                                     allowedAreaMask ) )
            {
                farthest = probe;
                break;
            }
        }
        outWaypoints.push_back( CellToWorldCenter( rawCells[ farthest ].x, rawCells[ farthest ].z ) );
        anchor = farthest;
    }
}

Float32
CPathGrid2D::ComputeHeuristicScale( const SPathGridQuerySettings& settings ) const
{
    Float32 minCell = m_minCellCost < 1.0f ? m_minCellCost : 1.0f;
    Float32 minArea = settings.ComputeMinPossibleAreaCost();
    Float32 s = minCell * minArea;
    return s > 0.001f ? s : 0.001f;
}

bool
CPathGrid2D::CanStep( Int32 fromX, Int32 fromZ, Int32 toX, Int32 toZ, const SPathGridQuerySettings& settings ) const
{
    if ( !IsCellWalkable( toX, toZ, settings.allowedAreaMask, settings.excludedAreaMask ) )
        return false;
    if ( settings.minClearanceCells > 1U && !m_cellClearance.empty() )
    {
        if ( GetCellClearance( toX, toZ ) < settings.minClearanceCells )
            return false;
    }
    if ( fromX != toX && fromZ != toZ && settings.preventCornerCutting )
    {
        if ( !IsCellWalkable( toX, fromZ, settings.allowedAreaMask, settings.excludedAreaMask ) ||
             !IsCellWalkable( fromX, toZ, settings.allowedAreaMask, settings.excludedAreaMask ) )
            return false;
        if ( settings.minClearanceCells > 1U && !m_cellClearance.empty() )
        {
            if ( GetCellClearance( toX, fromZ ) < settings.minClearanceCells ||
                 GetCellClearance( fromX, toZ ) < settings.minClearanceCells )
                return false;
        }
    }
    return true;
}

bool
CPathGrid2D::HasUniformCosts( void ) const
{
    return 0U == m_nonUniformCostCount;
}

bool
CPathGrid2D::FindPathAStarCells( Int32 startX,
                                 Int32 startZ,
                                 Int32 goalX,
                                 Int32 goalZ,
                                 SPathGridResult& outResult,
                                 const SPathGridQuerySettings& settings,
                                 Int32 minX,
                                 Int32 minZ,
                                 Int32 maxX,
                                 Int32 maxZ ) const
{
    outResult.Clear();
    if ( !IsCellWalkable( startX, startZ, settings.allowedAreaMask ) )
        return false;
    if ( startX == goalX && startZ == goalZ )
    {
        outResult.cells.push_back( SPathGridCell( startX, startZ ) );
        outResult.waypoints.push_back( CellToWorldCenter( startX, startZ ) );
        outResult.found = true;
        outResult.isPartial = false;
        outResult.totalCost = 0.0f;
        return true;
    }

    const bool goalWalkable = IsCellWalkable( goalX, goalZ, settings.allowedAreaMask, settings.excludedAreaMask ) &&
                              ( settings.minClearanceCells <= 1U || m_cellClearance.empty() || GetCellClearance( goalX, goalZ ) >= settings.minClearanceCells );
    if ( !goalWalkable && !settings.allowPartialPath )
        return false;

    const Int32 subW = maxX - minX + 1;
    const Int32 subH = maxZ - minZ + 1;
    if ( subW <= 0 || subH <= 0 )
        return false;

    const Float32 hScale = ComputeHeuristicScale( settings );
    const size_t n = static_cast< size_t >( subW ) * static_cast< size_t >( subH );
    const Float32 kInf = 1e30f;
    GUCEF::vector< Float32 > gScore( n, kInf );
    GUCEF::vector< UInt32 > parent( n, static_cast< UInt32 >( InvalidIndex ) );
    GUCEF::vector< UInt8 > closed( n, static_cast< UInt8 >( 0U ) );
    GUCEF::vector< PathGridInternal::SMinHeapItem > openHeap;

    const UInt32 startLocal = static_cast< UInt32 >( ( startZ - minZ ) * subW + ( startX - minX ) );
    gScore[ startLocal ] = 0.0f;
    PathGridInternal::HeapPush( openHeap, Heuristic( startX, startZ, goalX, goalZ, settings.allowDiagonal ) * hScale, startLocal );

    UInt32 bestPartialLocal = startLocal;
    Float32 bestPartialH = Heuristic( startX, startZ, goalX, goalZ, settings.allowDiagonal );
    UInt32 foundLocal = static_cast< UInt32 >( InvalidIndex );
    const UInt32 dirCount = settings.allowDiagonal ? 8U : 4U;

    while ( !openHeap.empty() )
    {
        const PathGridInternal::SMinHeapItem current = PathGridInternal::HeapPop( openHeap );
        const UInt32 cLocal = current.nodeIndex;
        if ( closed[ cLocal ] != 0U )
            continue;
        closed[ cLocal ] = 1U;
        ++outResult.expandedNodes;

        const Int32 cx = minX + static_cast< Int32 >( cLocal % static_cast< UInt32 >( subW ) );
        const Int32 cz = minZ + static_cast< Int32 >( cLocal / static_cast< UInt32 >( subW ) );

        if ( cx == goalX && cz == goalZ )
        {
            foundLocal = cLocal;
            break;
        }

        const Float32 hCurr = Heuristic( cx, cz, goalX, goalZ, settings.allowDiagonal );
        if ( hCurr < bestPartialH )
        {
            bestPartialH = hCurr;
            bestPartialLocal = cLocal;
        }

        if ( settings.maxExpansions > 0U && outResult.expandedNodes >= settings.maxExpansions )
            break;

        const Float32 baseG = gScore[ cLocal ];
        for ( UInt32 d = 0U; d < dirCount; ++d )
        {
            const Int32 nx = cx + PathGridInternal::g_dirX[ d ];
            const Int32 nz = cz + PathGridInternal::g_dirZ[ d ];
            if ( nx < minX || nz < minZ || nx > maxX || nz > maxZ )
                continue;
            if ( !CanStep( cx, cz, nx, nz, settings ) )
                continue;

            const UInt32 nLocal = static_cast< UInt32 >( ( nz - minZ ) * subW + ( nx - minX ) );
            if ( closed[ nLocal ] != 0U )
                continue;

            const UInt32 gIdx = CellIndex( nx, nz );
            const Float32 areaCost = settings.ComputeAreaCostMultiplier( m_cellAreaFlags[ gIdx ] );
            const Float32 stepCost = PathGridInternal::g_dirDist[ d ] * m_cellCost[ gIdx ] * areaCost;
            const Float32 tentativeG = baseG + stepCost;
            if ( tentativeG < gScore[ nLocal ] )
            {
                gScore[ nLocal ] = tentativeG;
                parent[ nLocal ] = cLocal;
                const Float32 f = tentativeG + Heuristic( nx, nz, goalX, goalZ, settings.allowDiagonal ) * hScale;
                PathGridInternal::HeapPush( openHeap, f, nLocal );
            }
        }
    }

    UInt32 targetLocal = foundLocal;
    bool isPartial = false;
    if ( static_cast< UInt32 >( InvalidIndex ) == targetLocal )
    {
        if ( !settings.allowPartialPath )
            return false;
        targetLocal = bestPartialLocal;
        isPartial = true;
    }

    GUCEF::vector< SPathGridCell > reversed;
    UInt32 trace = targetLocal;
    while ( static_cast< UInt32 >( InvalidIndex ) != trace )
    {
        const Int32 tx = minX + static_cast< Int32 >( trace % static_cast< UInt32 >( subW ) );
        const Int32 tz = minZ + static_cast< Int32 >( trace / static_cast< UInt32 >( subW ) );
        reversed.push_back( SPathGridCell( tx, tz ) );
        if ( trace == startLocal )
            break;
        trace = parent[ trace ];
    }

    outResult.cells.reserve( reversed.size() );
    for ( size_t i = reversed.size(); i > 0U; --i )
    {
        const SPathGridCell& c = reversed[ i - 1U ];
        outResult.cells.push_back( c );
        outResult.waypoints.push_back( CellToWorldCenter( c.x, c.z ) );
    }

    outResult.totalCost = gScore[ targetLocal ];
    outResult.found = true;
    outResult.isPartial = isPartial;
    return true;
}

bool
CPathGrid2D::FindPathAStar( const MATH::TFloat32Point3D& start,
                            const MATH::TFloat32Point3D& goal,
                            SPathGridResult& outResult,
                            const SPathGridQuerySettings& settings ) const
{
    outResult.Clear();
    Int32 sx = 0, sz = 0, gx = 0, gz = 0;
    if ( !WorldToCell( start.x, start.z, sx, sz ) || !WorldToCell( goal.x, goal.z, gx, gz ) )
        return false;
    return FindPathAStarCells( sx, sz, gx, gz, outResult, settings,
                               0, 0, static_cast< Int32 >( m_width ) - 1, static_cast< Int32 >( m_height ) - 1 );
}

Int32
CPathGrid2D::Jump( Int32 cx,
                   Int32 cz,
                   Int32 dx,
                   Int32 dz,
                   Int32 goalX,
                   Int32 goalZ,
                   const SPathGridQuerySettings& settings,
                   UInt32& nodesTouched ) const
{
    Int32 x = cx;
    Int32 z = cz;
    for ( ;; )
    {
        const Int32 nx = x + dx;
        const Int32 nz = z + dz;
        if ( !CanStep( x, z, nx, nz, settings ) )
            return -1;

        x = nx;
        z = nz;
        ++nodesTouched;

        if ( x == goalX && z == goalZ )
            return static_cast< Int32 >( CellIndex( x, z ) );

        if ( dx != 0 && dz != 0 )
        {
            /* Diagonal step: forced neighbor checks mirror non-corner-cutting rule */
            if ( !settings.preventCornerCutting )
            {
                if ( ( IsCellWalkable( x - dx, z + dz, settings.allowedAreaMask ) && !IsCellWalkable( x - dx, z, settings.allowedAreaMask ) ) ||
                     ( IsCellWalkable( x + dx, z - dz, settings.allowedAreaMask ) && !IsCellWalkable( x, z - dz, settings.allowedAreaMask ) ) )
                    return static_cast< Int32 >( CellIndex( x, z ) );
            }
            if ( Jump( x, z, dx, 0, goalX, goalZ, settings, nodesTouched ) >= 0 ||
                 Jump( x, z, 0, dz, goalX, goalZ, settings, nodesTouched ) >= 0 )
                return static_cast< Int32 >( CellIndex( x, z ) );
        }
        else if ( dx != 0 )
        {
            /* Horizontal step */
            if ( settings.preventCornerCutting )
            {
                if ( ( IsCellWalkable( x, z + 1, settings.allowedAreaMask ) && !IsCellWalkable( x - dx, z + 1, settings.allowedAreaMask ) ) ||
                     ( IsCellWalkable( x, z - 1, settings.allowedAreaMask ) && !IsCellWalkable( x - dx, z - 1, settings.allowedAreaMask ) ) )
                    return static_cast< Int32 >( CellIndex( x, z ) );
            }
            else
            {
                if ( ( IsCellWalkable( x + dx, z + 1, settings.allowedAreaMask ) && !IsCellWalkable( x, z + 1, settings.allowedAreaMask ) ) ||
                     ( IsCellWalkable( x + dx, z - 1, settings.allowedAreaMask ) && !IsCellWalkable( x, z - 1, settings.allowedAreaMask ) ) )
                    return static_cast< Int32 >( CellIndex( x, z ) );
            }
        }
        else
        {
            /* Vertical step */
            if ( settings.preventCornerCutting )
            {
                if ( ( IsCellWalkable( x + 1, z, settings.allowedAreaMask ) && !IsCellWalkable( x + 1, z - dz, settings.allowedAreaMask ) ) ||
                     ( IsCellWalkable( x - 1, z, settings.allowedAreaMask ) && !IsCellWalkable( x - 1, z - dz, settings.allowedAreaMask ) ) )
                    return static_cast< Int32 >( CellIndex( x, z ) );
            }
            else
            {
                if ( ( IsCellWalkable( x + 1, z + dz, settings.allowedAreaMask ) && !IsCellWalkable( x + 1, z, settings.allowedAreaMask ) ) ||
                     ( IsCellWalkable( x - 1, z + dz, settings.allowedAreaMask ) && !IsCellWalkable( x - 1, z, settings.allowedAreaMask ) ) )
                    return static_cast< Int32 >( CellIndex( x, z ) );
            }
        }
    }
}

void
CPathGrid2D::CollectJpsSuccessors( Int32 cx,
                                   Int32 cz,
                                   Int32 px,
                                   Int32 pz,
                                   Int32 goalX,
                                   Int32 goalZ,
                                   const SPathGridQuerySettings& settings,
                                   GUCEF::vector< UInt32 >& outNeighbors,
                                   UInt32& nodesTouched ) const
{
    outNeighbors.clear();
    if ( px < 0 || pz < 0 )
    {
        for ( UInt32 d = 0U; d < 8U; ++d )
        {
            const Int32 jp = Jump( cx, cz, PathGridInternal::g_dirX[ d ], PathGridInternal::g_dirZ[ d ], goalX, goalZ, settings, nodesTouched );
            if ( jp >= 0 )
                outNeighbors.push_back( static_cast< UInt32 >( jp ) );
        }
        return;
    }

    const Int32 dx = PathGridInternal::SignInt( cx - px );
    const Int32 dz = PathGridInternal::SignInt( cz - pz );

    if ( dx != 0 && dz != 0 )
    {
        const Int32 j1 = Jump( cx, cz, dx, 0, goalX, goalZ, settings, nodesTouched );
        if ( j1 >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( j1 ) );
        const Int32 j2 = Jump( cx, cz, 0, dz, goalX, goalZ, settings, nodesTouched );
        if ( j2 >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( j2 ) );
        const Int32 j3 = Jump( cx, cz, dx, dz, goalX, goalZ, settings, nodesTouched );
        if ( j3 >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( j3 ) );
        if ( !settings.preventCornerCutting )
        {
            if ( !IsCellWalkable( cx - dx, cz, settings.allowedAreaMask ) )
            {
                const Int32 jf1 = Jump( cx, cz, -dx, dz, goalX, goalZ, settings, nodesTouched );
                if ( jf1 >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf1 ) );
            }
            if ( !IsCellWalkable( cx, cz - dz, settings.allowedAreaMask ) )
            {
                const Int32 jf2 = Jump( cx, cz, dx, -dz, goalX, goalZ, settings, nodesTouched );
                if ( jf2 >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf2 ) );
            }
        }
    }
    else if ( dx != 0 )
    {
        const Int32 jStraight = Jump( cx, cz, dx, 0, goalX, goalZ, settings, nodesTouched );
        if ( jStraight >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jStraight ) );

        if ( settings.preventCornerCutting )
        {
            if ( IsCellWalkable( cx, cz + 1, settings.allowedAreaMask ) && !IsCellWalkable( cx - dx, cz + 1, settings.allowedAreaMask ) )
            {
                const Int32 jf = Jump( cx, cz, 0, 1, goalX, goalZ, settings, nodesTouched );
                if ( jf >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf ) );
                const Int32 jd = Jump( cx, cz, dx, 1, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
            if ( IsCellWalkable( cx, cz - 1, settings.allowedAreaMask ) && !IsCellWalkable( cx - dx, cz - 1, settings.allowedAreaMask ) )
            {
                const Int32 jf = Jump( cx, cz, 0, -1, goalX, goalZ, settings, nodesTouched );
                if ( jf >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf ) );
                const Int32 jd = Jump( cx, cz, dx, -1, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
        }
        else
        {
            if ( !IsCellWalkable( cx, cz + 1, settings.allowedAreaMask ) )
            {
                const Int32 jd = Jump( cx, cz, dx, 1, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
            if ( !IsCellWalkable( cx, cz - 1, settings.allowedAreaMask ) )
            {
                const Int32 jd = Jump( cx, cz, dx, -1, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
        }
    }
    else
    {
        const Int32 jStraight = Jump( cx, cz, 0, dz, goalX, goalZ, settings, nodesTouched );
        if ( jStraight >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jStraight ) );

        if ( settings.preventCornerCutting )
        {
            if ( IsCellWalkable( cx + 1, cz, settings.allowedAreaMask ) && !IsCellWalkable( cx + 1, cz - dz, settings.allowedAreaMask ) )
            {
                const Int32 jf = Jump( cx, cz, 1, 0, goalX, goalZ, settings, nodesTouched );
                if ( jf >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf ) );
                const Int32 jd = Jump( cx, cz, 1, dz, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
            if ( IsCellWalkable( cx - 1, cz, settings.allowedAreaMask ) && !IsCellWalkable( cx - 1, cz - dz, settings.allowedAreaMask ) )
            {
                const Int32 jf = Jump( cx, cz, -1, 0, goalX, goalZ, settings, nodesTouched );
                if ( jf >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jf ) );
                const Int32 jd = Jump( cx, cz, -1, dz, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
        }
        else
        {
            if ( !IsCellWalkable( cx + 1, cz, settings.allowedAreaMask ) )
            {
                const Int32 jd = Jump( cx, cz, 1, dz, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
            if ( !IsCellWalkable( cx - 1, cz, settings.allowedAreaMask ) )
            {
                const Int32 jd = Jump( cx, cz, -1, dz, goalX, goalZ, settings, nodesTouched );
                if ( jd >= 0 ) outNeighbors.push_back( static_cast< UInt32 >( jd ) );
            }
        }
    }
}

bool
CPathGrid2D::FindPathJps( const MATH::TFloat32Point3D& start,
                          const MATH::TFloat32Point3D& goal,
                          SPathGridResult& outResult,
                          const SPathGridQuerySettings& settings ) const
{
    if ( !settings.allowDiagonal || !HasUniformCosts() || settings.allowPartialPath ||
         settings.excludedAreaMask != 0U || settings.minClearanceCells > 1U || settings.HasNonUniformAreaOverrides() )
        return FindPathAStar( start, goal, outResult, settings );

    outResult.Clear();
    Int32 sx = 0, sz = 0, gx = 0, gz = 0;
    if ( !WorldToCell( start.x, start.z, sx, sz ) || !WorldToCell( goal.x, goal.z, gx, gz ) )
        return false;
    if ( !IsCellWalkable( sx, sz, settings.allowedAreaMask ) || !IsCellWalkable( gx, gz, settings.allowedAreaMask ) )
        return false;
    if ( sx == gx && sz == gz )
    {
        outResult.cells.push_back( SPathGridCell( sx, sz ) );
        outResult.waypoints.push_back( CellToWorldCenter( sx, sz ) );
        outResult.found = true;
        return true;
    }

    const size_t n = static_cast< size_t >( m_width ) * static_cast< size_t >( m_height );
    const Float32 kInf = 1e30f;
    GUCEF::vector< Float32 > gScore( n, kInf );
    GUCEF::vector< UInt32 > parent( n, static_cast< UInt32 >( InvalidIndex ) );
    GUCEF::vector< UInt8 > closed( n, static_cast< UInt8 >( 0U ) );
    GUCEF::vector< PathGridInternal::SMinHeapItem > openHeap;
    GUCEF::vector< UInt32 > successors;

    const UInt32 startIdx = CellIndex( sx, sz );
    const UInt32 goalIdx = CellIndex( gx, gz );
    gScore[ startIdx ] = 0.0f;
    PathGridInternal::HeapPush( openHeap, Heuristic( sx, sz, gx, gz, true ), startIdx );

    UInt32 dummyTouched = 0U;
    bool found = false;

    while ( !openHeap.empty() )
    {
        const PathGridInternal::SMinHeapItem cur = PathGridInternal::HeapPop( openHeap );
        const UInt32 cIdx = cur.nodeIndex;
        if ( closed[ cIdx ] != 0U )
            continue;
        closed[ cIdx ] = 1U;
        ++outResult.expandedNodes;

        if ( cIdx == goalIdx )
        {
            found = true;
            break;
        }
        if ( settings.maxExpansions > 0U && outResult.expandedNodes >= settings.maxExpansions )
            break;

        const Int32 cx = static_cast< Int32 >( cIdx % m_width );
        const Int32 cz = static_cast< Int32 >( cIdx / m_width );
        Int32 px = -1;
        Int32 pz = -1;
        if ( static_cast< UInt32 >( InvalidIndex ) != parent[ cIdx ] )
        {
            px = static_cast< Int32 >( parent[ cIdx ] % m_width );
            pz = static_cast< Int32 >( parent[ cIdx ] / m_width );
        }

        CollectJpsSuccessors( cx, cz, px, pz, gx, gz, settings, successors, dummyTouched );
        for ( size_t i = 0U; i < successors.size(); ++i )
        {
            const UInt32 jpIdx = successors[ i ];
            if ( closed[ jpIdx ] != 0U )
                continue;
            const Int32 jx = static_cast< Int32 >( jpIdx % m_width );
            const Int32 jz = static_cast< Int32 >( jpIdx / m_width );
            const Float32 stepCost = Heuristic( cx, cz, jx, jz, true );
            const Float32 tentativeG = gScore[ cIdx ] + stepCost;
            if ( tentativeG < gScore[ jpIdx ] )
            {
                gScore[ jpIdx ] = tentativeG;
                parent[ jpIdx ] = cIdx;
                PathGridInternal::HeapPush( openHeap, tentativeG + Heuristic( jx, jz, gx, gz, true ), jpIdx );
            }
        }
    }

    if ( !found )
        return false;

    GUCEF::vector< SPathGridCell > jumpReversed;
    UInt32 trace = goalIdx;
    while ( static_cast< UInt32 >( InvalidIndex ) != trace )
    {
        jumpReversed.push_back( SPathGridCell( static_cast< Int32 >( trace % m_width ), static_cast< Int32 >( trace / m_width ) ) );
        if ( trace == startIdx )
            break;
        trace = parent[ trace ];
    }

    for ( size_t i = jumpReversed.size(); i > 1U; --i )
    {
        const SPathGridCell& a = jumpReversed[ i - 1U ];
        const SPathGridCell& b = jumpReversed[ i - 2U ];
        PathGridInternal::AppendLineCells( a.x, a.z, b.x, b.z, outResult.cells );
    }
    if ( outResult.cells.empty() )
        outResult.cells.push_back( SPathGridCell( sx, sz ) );

    for ( size_t i = jumpReversed.size(); i > 0U; --i )
        outResult.waypoints.push_back( CellToWorldCenter( jumpReversed[ i - 1U ].x, jumpReversed[ i - 1U ].z ) );

    outResult.totalCost = gScore[ goalIdx ];
    outResult.found = true;
    outResult.isPartial = false;
    return true;
}

bool
CPathGrid2D::FindPathThetaStar( const MATH::TFloat32Point3D& start,
                                const MATH::TFloat32Point3D& goal,
                                SPathGridResult& outResult,
                                const SPathGridQuerySettings& settings ) const
{
    outResult.Clear();
    Int32 sx = 0, sz = 0, gx = 0, gz = 0;
    if ( !WorldToCell( start.x, start.z, sx, sz ) || !WorldToCell( goal.x, goal.z, gx, gz ) )
        return false;
    if ( !IsCellWalkable( sx, sz, settings.allowedAreaMask ) )
        return false;
    if ( sx == gx && sz == gz )
    {
        outResult.cells.push_back( SPathGridCell( sx, sz ) );
        outResult.waypoints.push_back( CellToWorldCenter( sx, sz ) );
        outResult.found = true;
        return true;
    }

    const bool goalWalkable = IsCellWalkable( gx, gz, settings.allowedAreaMask );
    if ( !goalWalkable && !settings.allowPartialPath )
        return false;

    const size_t n = static_cast< size_t >( m_width ) * static_cast< size_t >( m_height );
    const Float32 kInf = 1e30f;
    GUCEF::vector< Float32 > gScore( n, kInf );
    GUCEF::vector< UInt32 > parent( n, static_cast< UInt32 >( InvalidIndex ) );
    GUCEF::vector< UInt8 > closed( n, static_cast< UInt8 >( 0U ) );
    GUCEF::vector< PathGridInternal::SMinHeapItem > openHeap;

    const UInt32 startIdx = CellIndex( sx, sz );
    const UInt32 goalIdx = CellIndex( gx, gz );
    gScore[ startIdx ] = 0.0f;
    parent[ startIdx ] = startIdx;

    const Float32 initDx = static_cast< Float32 >( gx - sx );
    const Float32 initDz = static_cast< Float32 >( gz - sz );
    PathGridInternal::HeapPush( openHeap, static_cast< Float32 >( sqrt( initDx * initDx + initDz * initDz ) ), startIdx );

    UInt32 bestPartialIdx = startIdx;
    Float32 bestPartialH = static_cast< Float32 >( sqrt( initDx * initDx + initDz * initDz ) );
    UInt32 foundIdx = static_cast< UInt32 >( InvalidIndex );
    const UInt32 dirCount = settings.allowDiagonal ? 8U : 4U;

    while ( !openHeap.empty() )
    {
        const PathGridInternal::SMinHeapItem cur = PathGridInternal::HeapPop( openHeap );
        const UInt32 cIdx = cur.nodeIndex;
        if ( closed[ cIdx ] != 0U )
            continue;
        closed[ cIdx ] = 1U;
        ++outResult.expandedNodes;

        if ( cIdx == goalIdx )
        {
            foundIdx = cIdx;
            break;
        }
        if ( settings.maxExpansions > 0U && outResult.expandedNodes >= settings.maxExpansions )
            break;

        const Int32 cx = static_cast< Int32 >( cIdx % m_width );
        const Int32 cz = static_cast< Int32 >( cIdx / m_width );
        const Float32 hdx = static_cast< Float32 >( gx - cx );
        const Float32 hdz = static_cast< Float32 >( gz - cz );
        const Float32 hCurr = static_cast< Float32 >( sqrt( hdx * hdx + hdz * hdz ) );
        if ( hCurr < bestPartialH )
        {
            bestPartialH = hCurr;
            bestPartialIdx = cIdx;
        }

        const UInt32 pIdx = parent[ cIdx ];
        const Int32 px = static_cast< Int32 >( pIdx % m_width );
        const Int32 pz = static_cast< Int32 >( pIdx / m_width );

        for ( UInt32 d = 0U; d < dirCount; ++d )
        {
            const Int32 nx = cx + PathGridInternal::g_dirX[ d ];
            const Int32 nz = cz + PathGridInternal::g_dirZ[ d ];
            if ( !CanStep( cx, cz, nx, nz, settings ) )
                continue;
            const UInt32 nIdx = CellIndex( nx, nz );
            if ( closed[ nIdx ] != 0U )
                continue;

            const Float32 costMul = m_cellCost[ nIdx ];
            Float32 candidateG = gScore[ cIdx ] + PathGridInternal::g_dirDist[ d ] * costMul;
            UInt32 candidateParent = cIdx;

            if ( HasUniformCosts() && pIdx != cIdx &&
                 HasGridLineOfSight( px, pz, nx, nz, settings.allowedAreaMask ) )
            {
                const Float32 ldx = static_cast< Float32 >( nx - px );
                const Float32 ldz = static_cast< Float32 >( nz - pz );
                const Float32 losG = gScore[ pIdx ] + static_cast< Float32 >( sqrt( ldx * ldx + ldz * ldz ) );
                if ( losG < candidateG )
                {
                    candidateG = losG;
                    candidateParent = pIdx;
                }
            }

            if ( candidateG < gScore[ nIdx ] )
            {
                gScore[ nIdx ] = candidateG;
                parent[ nIdx ] = candidateParent;
                const Float32 ndx = static_cast< Float32 >( gx - nx );
                const Float32 ndz = static_cast< Float32 >( gz - nz );
                const Float32 h = static_cast< Float32 >( sqrt( ndx * ndx + ndz * ndz ) );
                PathGridInternal::HeapPush( openHeap, candidateG + h, nIdx );
            }
        }
    }

    UInt32 targetIdx = foundIdx;
    bool isPartial = false;
    if ( static_cast< UInt32 >( InvalidIndex ) == targetIdx )
    {
        if ( !settings.allowPartialPath )
            return false;
        targetIdx = bestPartialIdx;
        isPartial = true;
    }

    GUCEF::vector< SPathGridCell > reversed;
    UInt32 trace = targetIdx;
    while ( static_cast< UInt32 >( InvalidIndex ) != trace )
    {
        reversed.push_back( SPathGridCell( static_cast< Int32 >( trace % m_width ), static_cast< Int32 >( trace / m_width ) ) );
        if ( trace == startIdx || parent[ trace ] == trace )
            break;
        trace = parent[ trace ];
    }

    for ( size_t i = reversed.size(); i > 0U; --i )
    {
        const SPathGridCell& c = reversed[ i - 1U ];
        outResult.cells.push_back( c );
        outResult.waypoints.push_back( CellToWorldCenter( c.x, c.z ) );
    }

    outResult.totalCost = gScore[ targetIdx ];
    outResult.found = true;
    outResult.isPartial = isPartial;
    return true;
}

void
CPathGrid2D::ConfigureHierarchy( UInt32 clusterSize )
{
    m_clusterSize = clusterSize < 4U ? 4U : clusterSize;
    m_hierarchyNeedsFullRebuild = true;
    m_hierarchyBuilt = false;
}

void
CPathGrid2D::MarkClusterDirtyForCell( Int32 x, Int32 z )
{
    if ( !m_hierarchyBuilt || 0U == m_clusterSize || 0U == m_clustersX || 0U == m_clustersZ )
        return;
    const UInt32 cx = static_cast< UInt32 >( x ) / m_clusterSize;
    const UInt32 cz = static_cast< UInt32 >( z ) / m_clusterSize;
    if ( cx < m_clustersX && cz < m_clustersZ )
        m_clusterDirty[ static_cast< size_t >( cz ) * m_clustersX + cx ] = 1U;
}

void
CPathGrid2D::MarkClusterAndBordersDirtyForCell( Int32 x, Int32 z )
{
    if ( !m_hierarchyBuilt || 0U == m_clusterSize || 0U == m_clustersX || 0U == m_clustersZ )
        return;
    const UInt32 cx = static_cast< UInt32 >( x ) / m_clusterSize;
    const UInt32 cz = static_cast< UInt32 >( z ) / m_clusterSize;
    if ( cx >= m_clustersX || cz >= m_clustersZ )
        return;
    m_clusterDirty[ static_cast< size_t >( cz ) * m_clustersX + cx ] = 1U;

    const UInt32 lx = static_cast< UInt32 >( x ) % m_clusterSize;
    const UInt32 lz = static_cast< UInt32 >( z ) % m_clusterSize;
    if ( lx == 0U && cx > 0U )
        m_clusterDirty[ static_cast< size_t >( cz ) * m_clustersX + ( cx - 1U ) ] = 1U;
    if ( lx + 1U == m_clusterSize && cx + 1U < m_clustersX )
        m_clusterDirty[ static_cast< size_t >( cz ) * m_clustersX + ( cx + 1U ) ] = 1U;
    if ( lz == 0U && cz > 0U )
        m_clusterDirty[ static_cast< size_t >( cz - 1U ) * m_clustersX + cx ] = 1U;
    if ( lz + 1U == m_clusterSize && cz + 1U < m_clustersZ )
        m_clusterDirty[ static_cast< size_t >( cz + 1U ) * m_clustersX + cx ] = 1U;
}

void
CPathGrid2D::RebuildBorderPortalsBetweenClusters( UInt32 clusterA, UInt32 clusterB, bool verticalBorder )
{
    /* Clear inter-cluster edges between clusterA and clusterB */
    const GUCEF::vector< UInt32 >& listA = m_clusterPortalIndices[ clusterA ];
    for ( size_t i = 0U; i < listA.size(); ++i )
    {
        SPortalNode& n = m_portalNodes[ listA[ i ] ];
        GUCEF::vector< SPortalEdge > kept;
        for ( size_t e = 0U; e < n.edges.size(); ++e )
        {
            if ( m_portalNodes[ n.edges[ e ].toNode ].clusterIndex != clusterB )
                kept.push_back( n.edges[ e ] );
        }
        n.edges = kept;
    }
    const GUCEF::vector< UInt32 >& listB = m_clusterPortalIndices[ clusterB ];
    for ( size_t i = 0U; i < listB.size(); ++i )
    {
        SPortalNode& n = m_portalNodes[ listB[ i ] ];
        GUCEF::vector< SPortalEdge > kept;
        for ( size_t e = 0U; e < n.edges.size(); ++e )
        {
            if ( m_portalNodes[ n.edges[ e ].toNode ].clusterIndex != clusterA )
                kept.push_back( n.edges[ e ] );
        }
        n.edges = kept;
    }

    const UInt32 ax = clusterA % m_clustersX;
    const UInt32 az = clusterA / m_clustersX;
    if ( verticalBorder )
    {
        const Int32 z0 = static_cast< Int32 >( az * m_clusterSize );
        Int32 z1 = z0 + static_cast< Int32 >( m_clusterSize ) - 1;
        if ( z1 >= static_cast< Int32 >( m_height ) ) z1 = static_cast< Int32 >( m_height ) - 1;
        const Int32 leftX = static_cast< Int32 >( ( ax + 1U ) * m_clusterSize ) - 1;
        const Int32 rightX = leftX + 1;
        Int32 runStart = -1;
        for ( Int32 z = z0; z <= z1 + 1; ++z )
        {
            const bool open = ( z <= z1 ) && IsCellWalkable( leftX, z, 0xFFFFFFFFU ) && IsCellWalkable( rightX, z, 0xFFFFFFFFU );
            if ( open && runStart < 0 )
                runStart = z;
            else if ( !open && runStart >= 0 )
            {
                const Int32 midZ = ( runStart + z - 1 ) / 2;
                const UInt32 nLeft = static_cast< UInt32 >( m_portalNodes.size() );
                SPortalNode pL; pL.x = leftX; pL.z = midZ; pL.clusterIndex = clusterA;
                m_portalNodes.push_back( pL );
                m_clusterPortalIndices[ clusterA ].push_back( nLeft );

                const UInt32 nRight = static_cast< UInt32 >( m_portalNodes.size() );
                SPortalNode pR; pR.x = rightX; pR.z = midZ; pR.clusterIndex = clusterB;
                m_portalNodes.push_back( pR );
                m_clusterPortalIndices[ clusterB ].push_back( nRight );

                const Float32 crossCost = 0.5f * ( m_cellCost[ CellIndex( leftX, midZ ) ] + m_cellCost[ CellIndex( rightX, midZ ) ] );
                SPortalEdge eLR; eLR.toNode = nRight; eLR.cost = crossCost;
                SPortalEdge eRL; eRL.toNode = nLeft; eRL.cost = crossCost;
                m_portalNodes[ nLeft ].edges.push_back( eLR );
                m_portalNodes[ nRight ].edges.push_back( eRL );
                runStart = -1;
            }
        }
    }
    else
    {
        const Int32 x0 = static_cast< Int32 >( ax * m_clusterSize );
        Int32 x1 = x0 + static_cast< Int32 >( m_clusterSize ) - 1;
        if ( x1 >= static_cast< Int32 >( m_width ) ) x1 = static_cast< Int32 >( m_width ) - 1;
        const Int32 botZ = static_cast< Int32 >( ( az + 1U ) * m_clusterSize ) - 1;
        const Int32 topZ = botZ + 1;
        Int32 runStart = -1;
        for ( Int32 x = x0; x <= x1 + 1; ++x )
        {
            const bool open = ( x <= x1 ) && IsCellWalkable( x, botZ, 0xFFFFFFFFU ) && IsCellWalkable( x, topZ, 0xFFFFFFFFU );
            if ( open && runStart < 0 )
                runStart = x;
            else if ( !open && runStart >= 0 )
            {
                const Int32 midX = ( runStart + x - 1 ) / 2;
                const UInt32 nBot = static_cast< UInt32 >( m_portalNodes.size() );
                SPortalNode pB; pB.x = midX; pB.z = botZ; pB.clusterIndex = clusterA;
                m_portalNodes.push_back( pB );
                m_clusterPortalIndices[ clusterA ].push_back( nBot );

                const UInt32 nTop = static_cast< UInt32 >( m_portalNodes.size() );
                SPortalNode pT; pT.x = midX; pT.z = topZ; pT.clusterIndex = clusterB;
                m_portalNodes.push_back( pT );
                m_clusterPortalIndices[ clusterB ].push_back( nTop );

                const Float32 crossCost = 0.5f * ( m_cellCost[ CellIndex( midX, botZ ) ] + m_cellCost[ CellIndex( midX, topZ ) ] );
                SPortalEdge eBT; eBT.toNode = nTop; eBT.cost = crossCost;
                SPortalEdge eTB; eTB.toNode = nBot; eTB.cost = crossCost;
                m_portalNodes[ nBot ].edges.push_back( eBT );
                m_portalNodes[ nTop ].edges.push_back( eTB );
                runStart = -1;
            }
        }
    }
}

void
CPathGrid2D::ConnectClusterPortals( UInt32 clusterIndex )
{
    if ( clusterIndex >= m_clusterPortalIndices.size() )
        return;

    const UInt32 cx = clusterIndex % m_clustersX;
    const UInt32 cz = clusterIndex / m_clustersX;
    const Int32 minX = static_cast< Int32 >( cx * m_clusterSize );
    const Int32 minZ = static_cast< Int32 >( cz * m_clusterSize );
    Int32 maxX = minX + static_cast< Int32 >( m_clusterSize ) - 1;
    Int32 maxZ = minZ + static_cast< Int32 >( m_clusterSize ) - 1;
    if ( maxX >= static_cast< Int32 >( m_width ) ) maxX = static_cast< Int32 >( m_width ) - 1;
    if ( maxZ >= static_cast< Int32 >( m_height ) ) maxZ = static_cast< Int32 >( m_height ) - 1;

    const GUCEF::vector< UInt32 >& nodes = m_clusterPortalIndices[ clusterIndex ];
    SPathGridQuerySettings localSettings;
    localSettings.allowDiagonal = true;
    localSettings.preventCornerCutting = true;
    localSettings.allowPartialPath = false;
    localSettings.allowedAreaMask = 0xFFFFFFFFU;

    for ( size_t i = 0U; i < nodes.size(); ++i )
    {
        const UInt32 aId = nodes[ i ];
        SPortalNode& a = m_portalNodes[ aId ];
        /* Remove old intra-cluster edges only */
        GUCEF::vector< SPortalEdge > kept;
        for ( size_t e = 0U; e < a.edges.size(); ++e )
        {
            if ( m_portalNodes[ a.edges[ e ].toNode ].clusterIndex != clusterIndex )
                kept.push_back( a.edges[ e ] );
        }
        a.edges = kept;
    }

    for ( size_t i = 0U; i < nodes.size(); ++i )
    {
        const UInt32 aId = nodes[ i ];
        const Int32 ax = m_portalNodes[ aId ].x;
        const Int32 az = m_portalNodes[ aId ].z;
        for ( size_t j = i + 1U; j < nodes.size(); ++j )
        {
            const UInt32 bId = nodes[ j ];
            const Int32 bx = m_portalNodes[ bId ].x;
            const Int32 bz = m_portalNodes[ bId ].z;
            SPathGridResult seg;
            if ( FindPathAStarCells( ax, az, bx, bz, seg, localSettings, minX, minZ, maxX, maxZ ) )
            {
                SPortalEdge ab;
                ab.toNode = bId;
                ab.cost = seg.totalCost;
                m_portalNodes[ aId ].edges.push_back( ab );

                SPortalEdge ba;
                ba.toNode = aId;
                ba.cost = seg.totalCost;
                m_portalNodes[ bId ].edges.push_back( ba );
            }
        }
    }
}

void
CPathGrid2D::BuildClusterPortals( void )
{
    m_portalNodes.clear();
    m_clusterPortalIndices.clear();

    if ( 0U == m_width || 0U == m_height )
        return;

    m_clustersX = ( m_width + m_clusterSize - 1U ) / m_clusterSize;
    m_clustersZ = ( m_height + m_clusterSize - 1U ) / m_clusterSize;
    const size_t totalClusters = static_cast< size_t >( m_clustersX ) * static_cast< size_t >( m_clustersZ );
    m_clusterPortalIndices.resize( totalClusters );
    m_clusterDirty.assign( totalClusters, static_cast< UInt8 >( 0U ) );

    /* Extract mid-span portal pairs along vertical cluster borders */
    for ( UInt32 cz = 0U; cz < m_clustersZ; ++cz )
    {
        const Int32 z0 = static_cast< Int32 >( cz * m_clusterSize );
        Int32 z1 = z0 + static_cast< Int32 >( m_clusterSize ) - 1;
        if ( z1 >= static_cast< Int32 >( m_height ) ) z1 = static_cast< Int32 >( m_height ) - 1;

        for ( UInt32 cx = 0U; cx + 1U < m_clustersX; ++cx )
        {
            const Int32 leftX = static_cast< Int32 >( ( cx + 1U ) * m_clusterSize ) - 1;
            const Int32 rightX = leftX + 1;
            Int32 runStart = -1;
            for ( Int32 z = z0; z <= z1 + 1; ++z )
            {
                const bool open = ( z <= z1 ) && IsCellWalkable( leftX, z, 0xFFFFFFFFU ) && IsCellWalkable( rightX, z, 0xFFFFFFFFU );
                if ( open && runStart < 0 )
                    runStart = z;
                else if ( !open && runStart >= 0 )
                {
                    const Int32 midZ = ( runStart + z - 1 ) / 2;
                    const UInt32 cLeft = cz * m_clustersX + cx;
                    const UInt32 cRight = cz * m_clustersX + ( cx + 1U );

                    const UInt32 nLeft = static_cast< UInt32 >( m_portalNodes.size() );
                    SPortalNode pL;
                    pL.x = leftX; pL.z = midZ; pL.clusterIndex = cLeft;
                    m_portalNodes.push_back( pL );
                    m_clusterPortalIndices[ cLeft ].push_back( nLeft );

                    const UInt32 nRight = static_cast< UInt32 >( m_portalNodes.size() );
                    SPortalNode pR;
                    pR.x = rightX; pR.z = midZ; pR.clusterIndex = cRight;
                    m_portalNodes.push_back( pR );
                    m_clusterPortalIndices[ cRight ].push_back( nRight );

                    const Float32 crossCost = 0.5f * ( m_cellCost[ CellIndex( leftX, midZ ) ] + m_cellCost[ CellIndex( rightX, midZ ) ] );
                    SPortalEdge eLR; eLR.toNode = nRight; eLR.cost = crossCost;
                    SPortalEdge eRL; eRL.toNode = nLeft; eRL.cost = crossCost;
                    m_portalNodes[ nLeft ].edges.push_back( eLR );
                    m_portalNodes[ nRight ].edges.push_back( eRL );

                    runStart = -1;
                }
            }
        }
    }

    /* Extract mid-span portal pairs along horizontal cluster borders */
    for ( UInt32 cz = 0U; cz + 1U < m_clustersZ; ++cz )
    {
        const Int32 botZ = static_cast< Int32 >( ( cz + 1U ) * m_clusterSize ) - 1;
        const Int32 topZ = botZ + 1;
        for ( UInt32 cx = 0U; cx < m_clustersX; ++cx )
        {
            const Int32 x0 = static_cast< Int32 >( cx * m_clusterSize );
            Int32 x1 = x0 + static_cast< Int32 >( m_clusterSize ) - 1;
            if ( x1 >= static_cast< Int32 >( m_width ) ) x1 = static_cast< Int32 >( m_width ) - 1;

            Int32 runStart = -1;
            for ( Int32 x = x0; x <= x1 + 1; ++x )
            {
                const bool open = ( x <= x1 ) && IsCellWalkable( x, botZ, 0xFFFFFFFFU ) && IsCellWalkable( x, topZ, 0xFFFFFFFFU );
                if ( open && runStart < 0 )
                    runStart = x;
                else if ( !open && runStart >= 0 )
                {
                    const Int32 midX = ( runStart + x - 1 ) / 2;
                    const UInt32 cBot = cz * m_clustersX + cx;
                    const UInt32 cTop = ( cz + 1U ) * m_clustersX + cx;

                    const UInt32 nBot = static_cast< UInt32 >( m_portalNodes.size() );
                    SPortalNode pB;
                    pB.x = midX; pB.z = botZ; pB.clusterIndex = cBot;
                    m_portalNodes.push_back( pB );
                    m_clusterPortalIndices[ cBot ].push_back( nBot );

                    const UInt32 nTop = static_cast< UInt32 >( m_portalNodes.size() );
                    SPortalNode pT;
                    pT.x = midX; pT.z = topZ; pT.clusterIndex = cTop;
                    m_portalNodes.push_back( pT );
                    m_clusterPortalIndices[ cTop ].push_back( nTop );

                    const Float32 crossCost = 0.5f * ( m_cellCost[ CellIndex( midX, botZ ) ] + m_cellCost[ CellIndex( midX, topZ ) ] );
                    SPortalEdge eBT; eBT.toNode = nTop; eBT.cost = crossCost;
                    SPortalEdge eTB; eTB.toNode = nBot; eTB.cost = crossCost;
                    m_portalNodes[ nBot ].edges.push_back( eBT );
                    m_portalNodes[ nTop ].edges.push_back( eTB );

                    runStart = -1;
                }
            }
        }
    }

    for ( UInt32 c = 0U; c < static_cast< UInt32 >( totalClusters ); ++c )
        ConnectClusterPortals( c );

    m_hierarchyBuilt = true;
    m_hierarchyNeedsFullRebuild = false;
    ++m_hierarchyFullRebuildCount;
}

void
CPathGrid2D::RebuildDirtyClusters( void )
{
    /* Refresh portals on every border touching a dirty cluster, then reconnect intra-cluster edges for dirty clusters */
    GUCEF::vector< UInt8 > wasDirty = m_clusterDirty;
    for ( UInt32 cz = 0U; cz < m_clustersZ; ++cz )
    {
        for ( UInt32 cx = 0U; cx < m_clustersX; ++cx )
        {
            const UInt32 c = cz * m_clustersX + cx;
            if ( cx + 1U < m_clustersX )
            {
                const UInt32 cRight = cz * m_clustersX + ( cx + 1U );
                if ( wasDirty[ c ] != 0U || wasDirty[ cRight ] != 0U )
                {
                    /* Clear stale cross-edges and re-extract open border spans */
                    RebuildBorderPortalsBetweenClusters( c, cRight, true );
                    m_clusterDirty[ c ] = 1U;
                    m_clusterDirty[ cRight ] = 1U;
                }
            }
            if ( cz + 1U < m_clustersZ )
            {
                const UInt32 cTop = ( cz + 1U ) * m_clustersX + cx;
                if ( wasDirty[ c ] != 0U || wasDirty[ cTop ] != 0U )
                {
                    RebuildBorderPortalsBetweenClusters( c, cTop, false );
                    m_clusterDirty[ c ] = 1U;
                    m_clusterDirty[ cTop ] = 1U;
                }
            }
        }
    }

    for ( UInt32 c = 0U; c < static_cast< UInt32 >( m_clusterDirty.size() ); ++c )
    {
        if ( m_clusterDirty[ c ] != 0U )
        {
            ConnectClusterPortals( c );
            m_clusterDirty[ c ] = 0U;
            ++m_hierarchyIncrementalClusterRebuildCount;
        }
    }
}

void
CPathGrid2D::RebuildHierarchy( void )
{
    BuildClusterPortals();
}

void
CPathGrid2D::EnsureHierarchyReady( void )
{
    if ( !m_hierarchyBuilt || m_hierarchyNeedsFullRebuild )
        BuildClusterPortals();
    else
        RebuildDirtyClusters();
}

bool
CPathGrid2D::FindPathHierarchical( const MATH::TFloat32Point3D& start,
                                   const MATH::TFloat32Point3D& goal,
                                   SPathGridResult& outResult,
                                   const SPathGridQuerySettings& settings )
{
    outResult.Clear();
    Int32 sx = 0, sz = 0, gx = 0, gz = 0;
    if ( !WorldToCell( start.x, start.z, sx, sz ) || !WorldToCell( goal.x, goal.z, gx, gz ) )
        return false;
    if ( !IsCellWalkable( sx, sz, settings.allowedAreaMask ) || !IsCellWalkable( gx, gz, settings.allowedAreaMask ) )
        return false;

    const UInt32 startClusterX = static_cast< UInt32 >( sx ) / m_clusterSize;
    const UInt32 startClusterZ = static_cast< UInt32 >( sz ) / m_clusterSize;
    const UInt32 goalClusterX = static_cast< UInt32 >( gx ) / m_clusterSize;
    const UInt32 goalClusterZ = static_cast< UInt32 >( gz ) / m_clusterSize;

    if ( startClusterX == goalClusterX && startClusterZ == goalClusterZ )
        return FindPathAStarCells( sx, sz, gx, gz, outResult, settings,
                                   0, 0, static_cast< Int32 >( m_width ) - 1, static_cast< Int32 >( m_height ) - 1 );

    if ( settings.allowedAreaMask != 0xFFFFFFFFU || settings.excludedAreaMask != 0U ||
         settings.minClearanceCells > 1U || settings.HasNonUniformAreaOverrides() )
        return FindPathAStarCells( sx, sz, gx, gz, outResult, settings,
                                   0, 0, static_cast< Int32 >( m_width ) - 1, static_cast< Int32 >( m_height ) - 1 );

    EnsureHierarchyReady();
    if ( m_portalNodes.empty() )
        return FindPathAStarCells( sx, sz, gx, gz, outResult, settings,
                                   0, 0, static_cast< Int32 >( m_width ) - 1, static_cast< Int32 >( m_height ) - 1 );

    const UInt32 startCluster = startClusterZ * m_clustersX + startClusterX;
    const UInt32 goalCluster = goalClusterZ * m_clustersX + goalClusterX;
    const UInt32 numBase = static_cast< UInt32 >( m_portalNodes.size() );
    const UInt32 virtStart = numBase;
    const UInt32 virtGoal = numBase + 1U;
    const size_t totalNodes = static_cast< size_t >( numBase ) + 2U;

    GUCEF::vector< GUCEF::vector< SPortalEdge > > extraAdj( 2U );
    GUCEF::vector< Float32 > goalEdgeBack( numBase, -1.0f );

    /* Connect virtual start to start cluster portals */
    {
        const Int32 minX = static_cast< Int32 >( startClusterX * m_clusterSize );
        const Int32 minZ = static_cast< Int32 >( startClusterZ * m_clusterSize );
        Int32 maxX = minX + static_cast< Int32 >( m_clusterSize ) - 1;
        Int32 maxZ = minZ + static_cast< Int32 >( m_clusterSize ) - 1;
        if ( maxX >= static_cast< Int32 >( m_width ) ) maxX = static_cast< Int32 >( m_width ) - 1;
        if ( maxZ >= static_cast< Int32 >( m_height ) ) maxZ = static_cast< Int32 >( m_height ) - 1;
        const GUCEF::vector< UInt32 >& ps = m_clusterPortalIndices[ startCluster ];
        for ( size_t i = 0U; i < ps.size(); ++i )
        {
            const UInt32 pid = ps[ i ];
            SPathGridResult seg;
            if ( FindPathAStarCells( sx, sz, m_portalNodes[ pid ].x, m_portalNodes[ pid ].z, seg, settings, minX, minZ, maxX, maxZ ) )
            {
                SPortalEdge e;
                e.toNode = pid;
                e.cost = seg.totalCost;
                extraAdj[ 0 ].push_back( e );
            }
        }
    }

    /* Connect goal cluster portals to virtual goal */
    {
        const Int32 minX = static_cast< Int32 >( goalClusterX * m_clusterSize );
        const Int32 minZ = static_cast< Int32 >( goalClusterZ * m_clusterSize );
        Int32 maxX = minX + static_cast< Int32 >( m_clusterSize ) - 1;
        Int32 maxZ = minZ + static_cast< Int32 >( m_clusterSize ) - 1;
        if ( maxX >= static_cast< Int32 >( m_width ) ) maxX = static_cast< Int32 >( m_width ) - 1;
        if ( maxZ >= static_cast< Int32 >( m_height ) ) maxZ = static_cast< Int32 >( m_height ) - 1;
        const GUCEF::vector< UInt32 >& pg = m_clusterPortalIndices[ goalCluster ];
        for ( size_t i = 0U; i < pg.size(); ++i )
        {
            const UInt32 pid = pg[ i ];
            SPathGridResult seg;
            if ( FindPathAStarCells( m_portalNodes[ pid ].x, m_portalNodes[ pid ].z, gx, gz, seg, settings, minX, minZ, maxX, maxZ ) )
                goalEdgeBack[ pid ] = seg.totalCost;
        }
    }

    const Float32 kInf = 1e30f;
    GUCEF::vector< Float32 > gScore( totalNodes, kInf );
    GUCEF::vector< UInt32 > parent( totalNodes, static_cast< UInt32 >( InvalidIndex ) );
    GUCEF::vector< UInt8 > closed( totalNodes, static_cast< UInt8 >( 0U ) );
    GUCEF::vector< PathGridInternal::SMinHeapItem > openHeap;

    gScore[ virtStart ] = 0.0f;
    PathGridInternal::HeapPush( openHeap, Heuristic( sx, sz, gx, gz, settings.allowDiagonal ), virtStart );

    bool found = false;
    while ( !openHeap.empty() )
    {
        const PathGridInternal::SMinHeapItem cur = PathGridInternal::HeapPop( openHeap );
        const UInt32 u = cur.nodeIndex;
        if ( closed[ u ] != 0U )
            continue;
        closed[ u ] = 1U;
        ++outResult.expandedNodes;

        if ( u == virtGoal )
        {
            found = true;
            break;
        }

        if ( u == virtStart )
        {
            for ( size_t i = 0U; i < extraAdj[ 0 ].size(); ++i )
            {
                const SPortalEdge& e = extraAdj[ 0 ][ i ];
                const Float32 ng = gScore[ u ] + e.cost;
                if ( ng < gScore[ e.toNode ] )
                {
                    gScore[ e.toNode ] = ng;
                    parent[ e.toNode ] = u;
                    const Float32 h = Heuristic( m_portalNodes[ e.toNode ].x, m_portalNodes[ e.toNode ].z, gx, gz, settings.allowDiagonal );
                    PathGridInternal::HeapPush( openHeap, ng + h, e.toNode );
                }
            }
        }
        else if ( u < numBase )
        {
            const SPortalNode& pu = m_portalNodes[ u ];
            for ( size_t i = 0U; i < pu.edges.size(); ++i )
            {
                const SPortalEdge& e = pu.edges[ i ];
                if ( closed[ e.toNode ] != 0U )
                    continue;
                const Float32 ng = gScore[ u ] + e.cost;
                if ( ng < gScore[ e.toNode ] )
                {
                    gScore[ e.toNode ] = ng;
                    parent[ e.toNode ] = u;
                    const Float32 h = Heuristic( m_portalNodes[ e.toNode ].x, m_portalNodes[ e.toNode ].z, gx, gz, settings.allowDiagonal );
                    PathGridInternal::HeapPush( openHeap, ng + h, e.toNode );
                }
            }
            if ( goalEdgeBack[ u ] >= 0.0f && closed[ virtGoal ] == 0U )
            {
                const Float32 ng = gScore[ u ] + goalEdgeBack[ u ];
                if ( ng < gScore[ virtGoal ] )
                {
                    gScore[ virtGoal ] = ng;
                    parent[ virtGoal ] = u;
                    PathGridInternal::HeapPush( openHeap, ng, virtGoal );
                }
            }
        }
    }

    if ( !found )
        return false;

    GUCEF::vector< SPathGridCell > abstractWaypoints;
    UInt32 trace = virtGoal;
    while ( static_cast< UInt32 >( InvalidIndex ) != trace )
    {
        if ( trace == virtGoal )
            abstractWaypoints.push_back( SPathGridCell( gx, gz ) );
        else if ( trace == virtStart )
            abstractWaypoints.push_back( SPathGridCell( sx, sz ) );
        else
            abstractWaypoints.push_back( SPathGridCell( m_portalNodes[ trace ].x, m_portalNodes[ trace ].z ) );
        if ( trace == virtStart )
            break;
        trace = parent[ trace ];
    }

    /* Refine each segment locally within its bounding cluster */
    Float32 totalCost = 0.0f;
    for ( size_t i = abstractWaypoints.size(); i > 1U; --i )
    {
        const SPathGridCell& a = abstractWaypoints[ i - 1U ];
        const SPathGridCell& b = abstractWaypoints[ i - 2U ];
        const Int32 segMinX = ( a.x < b.x ? a.x : b.x ) - static_cast< Int32 >( m_clusterSize );
        const Int32 segMinZ = ( a.z < b.z ? a.z : b.z ) - static_cast< Int32 >( m_clusterSize );
        const Int32 segMaxX = ( a.x > b.x ? a.x : b.x ) + static_cast< Int32 >( m_clusterSize );
        const Int32 segMaxZ = ( a.z > b.z ? a.z : b.z ) + static_cast< Int32 >( m_clusterSize );
        SPathGridResult seg;
        if ( !FindPathAStarCells( a.x, a.z, b.x, b.z, seg, settings,
                                  segMinX < 0 ? 0 : segMinX,
                                  segMinZ < 0 ? 0 : segMinZ,
                                  segMaxX >= static_cast< Int32 >( m_width ) ? static_cast< Int32 >( m_width ) - 1 : segMaxX,
                                  segMaxZ >= static_cast< Int32 >( m_height ) ? static_cast< Int32 >( m_height ) - 1 : segMaxZ ) )
            return FindPathAStarCells( sx, sz, gx, gz, outResult, settings,
                                       0, 0, static_cast< Int32 >( m_width ) - 1, static_cast< Int32 >( m_height ) - 1 );

        totalCost += seg.totalCost;
        outResult.expandedNodes += seg.expandedNodes;
        for ( size_t c = 0U; c < seg.cells.size(); ++c )
        {
            if ( outResult.cells.empty() || !( outResult.cells.back() == seg.cells[ c ] ) )
            {
                outResult.cells.push_back( seg.cells[ c ] );
                outResult.waypoints.push_back( CellToWorldCenter( seg.cells[ c ].x, seg.cells[ c ].z ) );
            }
        }
    }

    outResult.totalCost = totalCost;
    outResult.found = true;
    outResult.isPartial = false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GEOMETRY */
} /* namespace GUCEF */
