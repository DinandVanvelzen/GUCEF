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

#ifndef GUCEF_GEOMETRY_CPATHGRID2D_H
#define GUCEF_GEOMETRY_CPATHGRID2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: lightweight 2D integer cell coordinate for grid pathfinding
struct SPathGridCell
{
    Int32 x;
    Int32 z;

    SPathGridCell( void ) : x( 0 ), z( 0 ) {}
    SPathGridCell( Int32 cellX, Int32 cellZ ) : x( cellX ), z( cellZ ) {}

    bool operator==( const SPathGridCell& other ) const { return x == other.x && z == other.z; }
    bool operator!=( const SPathGridCell& other ) const { return x != other.x || z != other.z; }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: plain query configuration passed to CPathGrid2D path queries
struct SPathGridQuerySettings
{
    bool allowDiagonal;
    bool preventCornerCutting;
    bool allowPartialPath;
    UInt32 allowedAreaMask;
    UInt32 excludedAreaMask;
    Float32 areaCostOverrides[ 32 ];
    UInt32 minClearanceCells;
    UInt32 maxExpansions;

    SPathGridQuerySettings( void )
        : allowDiagonal( true )
        , preventCornerCutting( true )
        , allowPartialPath( false )
        , allowedAreaMask( 0xFFFFFFFFU )
        , excludedAreaMask( 0U )
        , minClearanceCells( 0U )
        , maxExpansions( 0U )
    {
        for ( UInt32 i = 0U; i < 32U; ++i )
            areaCostOverrides[ i ] = 1.0f;
    }

    void SetAreaCost( UInt32 areaBitIndex, Float32 cost )
    {
        if ( areaBitIndex < 32U )
            areaCostOverrides[ areaBitIndex ] = cost > 0.001f ? cost : 0.001f;
    }

    Float32 ComputeAreaCostMultiplier( UInt32 areaFlags ) const
    {
        const UInt32 matching = areaFlags & allowedAreaMask;
        if ( 0U == matching )
            return 1.0f;
        bool found = false;
        Float32 best = 1.0f;
        for ( UInt32 bit = 0U; bit < 32U; ++bit )
        {
            if ( ( matching & ( 1U << bit ) ) != 0U )
            {
                const Float32 c = areaCostOverrides[ bit ];
                if ( !found || c < best )
                {
                    best = c;
                    found = true;
                }
            }
        }
        return best > 0.001f ? best : 0.001f;
    }

    bool HasNonUniformAreaOverrides( void ) const
    {
        for ( UInt32 bit = 0U; bit < 32U; ++bit )
        {
            if ( areaCostOverrides[ bit ] < 0.9999f || areaCostOverrides[ bit ] > 1.0001f )
                return true;
        }
        return false;
    }

    Float32 ComputeMinPossibleAreaCost( void ) const
    {
        Float32 minCost = 1.0f;
        for ( UInt32 bit = 0U; bit < 32U; ++bit )
        {
            if ( ( allowedAreaMask & ( 1U << bit ) ) != 0U && ( excludedAreaMask & ( 1U << bit ) ) == 0U )
            {
                if ( areaCostOverrides[ bit ] < minCost )
                    minCost = areaCostOverrides[ bit ];
            }
        }
        return minCost > 0.001f ? minCost : 0.001f;
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: output payload returned by CPathGrid2D pathfinding queries
struct SPathGridResult
{
    GUCEF::vector< MATH::TFloat32Point3D > waypoints;
    GUCEF::vector< SPathGridCell > cells;
    Float32 totalCost;
    UInt32 expandedNodes;
    bool found;
    bool isPartial;

    SPathGridResult( void )
        : waypoints()
        , cells()
        , totalCost( 0.0f )
        , expandedNodes( 0U )
        , found( false )
        , isPartial( false )
    {
    }

    void Clear( void )
    {
        waypoints.clear();
        cells.clear();
        totalCost = 0.0f;
        expandedNodes = 0U;
        found = false;
        isPartial = false;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  2D XZ navigation / routing grid supporting:
 *  - Baked static walkability, terrain cost multipliers, cell heights, and area flags
 *  - Reference-counted dynamic obstacle carving (rectangles and circles) without mutating static data
 *  - A* (binary min-heap, octile/Manhattan heuristic, weighted costs, corner-cutting guard, partial paths)
 *  - Jump Point Search (JPS) for fast uniform-cost 8-way grids (auto-fallback to A* when non-uniform)
 *  - Theta* (any-angle parent rewiring via supercover grid line-of-sight)
 *  - Hierarchical A* (HPA*) with cluster portal extraction and dirty-cluster rebuild on dynamic changes
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CPathGrid2D
{
    public:

    CPathGrid2D( void );
    ~CPathGrid2D();

    /** Initializes a grid of width x height cells on the XZ plane; false on invalid arguments */
    bool Initialize( UInt32 width,
                     UInt32 height,
                     Float32 cellSize,
                     Float32 originX = 0.0f,
                     Float32 originZ = 0.0f,
                     Float32 defaultHeightY = 0.0f );

    /** Clears all cells, dynamic obstacles, and hierarchical cluster caches */
    void Clear( void );

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetWidth( void ) const { return m_width; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetHeight( void ) const { return m_height; }
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetCellSize( void ) const { return m_cellSize; }
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOriginX( void ) const { return m_originX; }
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOriginZ( void ) const { return m_originZ; }

    GUCEF_GEOMETRY_FORCE_INLINE bool IsInBounds( Int32 x, Int32 z ) const
    {
        return x >= 0 && z >= 0 && static_cast< UInt32 >( x ) < m_width && static_cast< UInt32 >( z ) < m_height;
    }

    /** Static cell properties */
    void SetBlocked( Int32 x, Int32 z, bool blocked );
    bool IsStaticBlocked( Int32 x, Int32 z ) const;

    void SetCellCost( Int32 x, Int32 z, Float32 cost );
    Float32 GetCellCost( Int32 x, Int32 z ) const;

    void SetCellHeight( Int32 x, Int32 z, Float32 heightY );
    Float32 GetCellHeight( Int32 x, Int32 z ) const;

    void SetCellAreaFlags( Int32 x, Int32 z, UInt32 areaFlags );
    UInt32 GetCellAreaFlags( Int32 x, Int32 z ) const;

    /** Effective walkability taking static state, dynamic obstacle overlay, and area masks into account */
    bool IsCellWalkable( Int32 x, Int32 z, UInt32 allowedAreaMask = 0xFFFFFFFFU, UInt32 excludedAreaMask = 0U ) const;

    /** Multi-radius clearance field (Chebyshev distance to nearest blocked cell/border) */
    void ComputeClearanceField( UInt32 allowedAreaMask = 0xFFFFFFFFU, UInt32 excludedAreaMask = 0U );
    UInt32 GetCellClearance( Int32 x, Int32 z ) const;
    bool HasClearanceField( void ) const { return !m_cellClearance.empty(); }

    /** Dynamic obstacle overlay (returns non-zero obstacleId, or 0 on failure) */
    UInt32 AddDynamicObstacleRect( Float32 minX, Float32 minZ, Float32 maxX, Float32 maxZ );
    UInt32 AddDynamicObstacleCircle( Float32 centerX, Float32 centerZ, Float32 radius );
    bool RemoveDynamicObstacle( UInt32 obstacleId );
    void ClearDynamicObstacles( void );
    UInt32 GetDynamicObstacleCount( void ) const { return static_cast< UInt32 >( m_dynamicObstacles.size() ); }

    /** Coordinate conversions */
    bool WorldToCell( Float32 worldX, Float32 worldZ, Int32& outX, Int32& outZ ) const;
    MATH::TFloat32Point3D CellToWorldCenter( Int32 x, Int32 z ) const;

    /** Supercover Bresenham walkability check between two grid cells */
    bool HasGridLineOfSight( Int32 x0, Int32 z0, Int32 x1, Int32 z1, UInt32 allowedAreaMask = 0xFFFFFFFFU ) const;

    /** String-pulls a cell path into minimal world-space waypoints using HasGridLineOfSight */
    void SmoothPath( const GUCEF::vector< SPathGridCell >& rawCells,
                     GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints,
                     UInt32 allowedAreaMask = 0xFFFFFFFFU ) const;

    /** Standard binary-heap A* pathfinding */
    bool FindPathAStar( const MATH::TFloat32Point3D& start,
                        const MATH::TFloat32Point3D& goal,
                        SPathGridResult& outResult,
                        const SPathGridQuerySettings& settings = SPathGridQuerySettings() ) const;

    /** Jump Point Search for 8-way uniform-cost grids (falls back to A* if costs vary) */
    bool FindPathJps( const MATH::TFloat32Point3D& start,
                      const MATH::TFloat32Point3D& goal,
                      SPathGridResult& outResult,
                      const SPathGridQuerySettings& settings = SPathGridQuerySettings() ) const;

    /** Any-angle Theta* pathfinding with line-of-sight parent rewiring */
    bool FindPathThetaStar( const MATH::TFloat32Point3D& start,
                            const MATH::TFloat32Point3D& goal,
                            SPathGridResult& outResult,
                            const SPathGridQuerySettings& settings = SPathGridQuerySettings() ) const;

    /** Hierarchical A* (HPA*) configuration and queries */
    void ConfigureHierarchy( UInt32 clusterSize );
    void RebuildHierarchy( void );
    bool FindPathHierarchical( const MATH::TFloat32Point3D& start,
                               const MATH::TFloat32Point3D& goal,
                               SPathGridResult& outResult,
                               const SPathGridQuerySettings& settings = SPathGridQuerySettings() );
    UInt32 GetHierarchyFullRebuildCount( void ) const { return m_hierarchyFullRebuildCount; }
    UInt32 GetHierarchyIncrementalClusterRebuildCount( void ) const { return m_hierarchyIncrementalClusterRebuildCount; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: tracks cells stamped by a dynamic obstacle so removal is exact
    struct SDynamicObstacle
    {
        UInt32 id;
        GUCEF::vector< UInt32 > stampedCells;
    };

    // GUCEF_STRUCT_JUSTIFIED: abstract graph edge between two HPA* portal nodes
    struct SPortalEdge
    {
        UInt32 toNode;
        Float32 cost;
    };

    // GUCEF_STRUCT_JUSTIFIED: HPA* portal node situated at a cell inside a cluster
    struct SPortalNode
    {
        Int32 x;
        Int32 z;
        UInt32 clusterIndex;
        GUCEF::vector< SPortalEdge > edges;
    };

    // GUCEF_STRUCT_JUSTIFIED: binary min-heap item for A*/JPS/Theta*/HPA*
    struct SHeapItem
    {
        Float32 f;
        UInt32 nodeIndex;
    };

    enum { InvalidIndex = 0xFFFFFFFFU };

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 CellIndex( Int32 x, Int32 z ) const
    {
        return static_cast< UInt32 >( z ) * m_width + static_cast< UInt32 >( x );
    }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 Heuristic( Int32 x0, Int32 z0, Int32 x1, Int32 z1, bool allowDiagonal ) const
    {
        const Float32 dx = static_cast< Float32 >( x1 > x0 ? ( x1 - x0 ) : ( x0 - x1 ) );
        const Float32 dz = static_cast< Float32 >( z1 > z0 ? ( z1 - z0 ) : ( z0 - z1 ) );
        if ( !allowDiagonal )
            return dx + dz;
        const Float32 mn = dx < dz ? dx : dz;
        const Float32 mx = dx > dz ? dx : dz;
        return 1.41421356f * mn + ( mx - mn );
    }

    bool CanStep( Int32 fromX, Int32 fromZ, Int32 toX, Int32 toZ, const SPathGridQuerySettings& settings ) const;
    bool FindPathAStarCells( Int32 startX,
                             Int32 startZ,
                             Int32 goalX,
                             Int32 goalZ,
                             SPathGridResult& outResult,
                             const SPathGridQuerySettings& settings,
                             Int32 minX,
                             Int32 minZ,
                             Int32 maxX,
                             Int32 maxZ ) const;
    bool HasUniformCosts( void ) const;
    Int32 Jump( Int32 cx, Int32 cz, Int32 dx, Int32 dz, Int32 goalX, Int32 goalZ, const SPathGridQuerySettings& settings, UInt32& nodesTouched ) const;
    void CollectJpsSuccessors( Int32 cx, Int32 cz, Int32 px, Int32 pz, Int32 goalX, Int32 goalZ, const SPathGridQuerySettings& settings, GUCEF::vector< UInt32 >& outNeighbors, UInt32& nodesTouched ) const;

    void MarkClusterDirtyForCell( Int32 x, Int32 z );
    void EnsureHierarchyReady( void );
    void BuildClusterPortals( void );
    void RebuildDirtyClusters( void );
    void ConnectClusterPortals( UInt32 clusterIndex );
    void RebuildBorderPortalsBetweenClusters( UInt32 clusterA, UInt32 clusterB, bool verticalBorder );
    void MarkClusterAndBordersDirtyForCell( Int32 x, Int32 z );
    Float32 ComputeHeuristicScale( const SPathGridQuerySettings& settings ) const;

    UInt32 m_width;
    UInt32 m_height;
    Float32 m_cellSize;
    Float32 m_originX;
    Float32 m_originZ;
    Float32 m_defaultHeightY;

    GUCEF::vector< UInt8 > m_staticBlocked;
    GUCEF::vector< UInt32 > m_dynamicBlockRefCount;
    GUCEF::vector< Float32 > m_cellCost;
    GUCEF::vector< Float32 > m_cellHeight;
    GUCEF::vector< UInt32 > m_cellAreaFlags;
    GUCEF::vector< UInt32 > m_cellClearance;

    GUCEF::vector< SDynamicObstacle > m_dynamicObstacles;
    UInt32 m_nextObstacleId;
    UInt32 m_nonUniformCostCount;
    Float32 m_minCellCost;

    /* HPA* cluster data */
    UInt32 m_clusterSize;
    UInt32 m_clustersX;
    UInt32 m_clustersZ;
    bool m_hierarchyBuilt;
    bool m_hierarchyNeedsFullRebuild;
    UInt32 m_hierarchyFullRebuildCount;
    UInt32 m_hierarchyIncrementalClusterRebuildCount;
    GUCEF::vector< UInt8 > m_clusterDirty;
    GUCEF::vector< SPortalNode > m_portalNodes;
    GUCEF::vector< GUCEF::vector< UInt32 > > m_clusterPortalIndices;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GEOMETRY */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CPATHGRID2D_H ? */
