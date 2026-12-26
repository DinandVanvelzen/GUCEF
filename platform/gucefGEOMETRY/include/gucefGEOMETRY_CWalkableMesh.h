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

#ifndef GUCEF_GEOMETRY_CWALKABLEMESH_H
#define GUCEF_GEOMETRY_CWALKABLEMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_GEOMETRY_CTPOLYGONWITHHOLES2D_H
#include "gucefGEOMETRY_CTPolygonWithHoles2D.h"
#define GUCEF_GEOMETRY_CTPOLYGONWITHHOLES2D_H
#endif /* GUCEF_GEOMETRY_CTPOLYGONWITHHOLES2D_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#include "gucefGEOMETRY_CSteppedSurfaceMesh.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#include "gucefGEOMETRY_CTDynamicAabbTree.h"
#define GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H
#endif /* GUCEF_GEOMETRY_CTDYNAMICAABBTREE_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: convex walkable polygon cell in CWalkableMesh
struct SWalkablePolygon
{
    enum { InvalidPoly = 0xFFFFFFFFU };

    GUCEF::vector< UInt32 > vertexIndices;
    GUCEF::vector< UInt32 > neighborPolys;
    MATH::TFloat32Point3D centroid;
    MATH::TFloat32Point3D aabbMin;
    MATH::TFloat32Point3D aabbMax;
    UInt32 baseAreaFlags;
    Float32 baseCostMultiplier;
    UInt32 areaFlags;
    Float32 costMultiplier;
    UInt32 dynamicBlockRefCount;

    SWalkablePolygon( void )
        : vertexIndices()
        , neighborPolys()
        , centroid( 0.0f, 0.0f, 0.0f )
        , aabbMin( 0.0f, 0.0f, 0.0f )
        , aabbMax( 0.0f, 0.0f, 0.0f )
        , baseAreaFlags( 1U )
        , baseCostMultiplier( 1.0f )
        , areaFlags( 1U )
        , costMultiplier( 1.0f )
        , dynamicBlockRefCount( 0U )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: per-query navigation filter (UNavigationQueryFilter / NavMeshQueryFilter equivalent)
struct SWalkableQueryFilter
{
    UInt32 includeAreaMask;
    UInt32 excludeAreaMask;
    Float32 areaCostOverrides[ 32 ];
    Float32 nearestSearchRadius;
    Float32 verticalTolerance;
    UInt32 maxExpandedPolys;
    bool allowPartialPath;

    SWalkableQueryFilter( void )
        : includeAreaMask( 0xFFFFFFFFU )
        , excludeAreaMask( 0U )
        , nearestSearchRadius( 50.0f )
        , verticalTolerance( 2.5f )
        , maxExpandedPolys( 0U )
        , allowPartialPath( false )
    {
        for ( UInt32 i = 0U; i < 32U; ++i )
            areaCostOverrides[ i ] = 1.0f;
    }

    explicit SWalkableQueryFilter( UInt32 allowedMask, bool partial = false )
        : includeAreaMask( allowedMask )
        , excludeAreaMask( 0U )
        , nearestSearchRadius( 50.0f )
        , verticalTolerance( 2.5f )
        , maxExpandedPolys( 0U )
        , allowPartialPath( partial )
    {
        for ( UInt32 i = 0U; i < 32U; ++i )
            areaCostOverrides[ i ] = 1.0f;
    }

    void SetAreaCost( UInt32 areaBitIndex, Float32 cost )
    {
        if ( areaBitIndex < 32U )
            areaCostOverrides[ areaBitIndex ] = cost > 0.001f ? cost : 0.001f;
    }

    Float32 GetAreaCost( UInt32 areaBitIndex ) const
    {
        return areaBitIndex < 32U ? areaCostOverrides[ areaBitIndex ] : 1.0f;
    }

    bool PassesAreaFlags( UInt32 areaFlags ) const
    {
        return ( areaFlags & includeAreaMask ) != 0U && ( areaFlags & excludeAreaMask ) == 0U;
    }

    Float32 ComputeAreaCostMultiplier( UInt32 areaFlags ) const
    {
        const UInt32 matching = areaFlags & includeAreaMask;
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

    Float32 ComputeMinPossibleCostFactor( void ) const
    {
        Float32 minCost = 1.0f;
        for ( UInt32 bit = 0U; bit < 32U; ++bit )
        {
            if ( ( includeAreaMask & ( 1U << bit ) ) != 0U && ( excludeAreaMask & ( 1U << bit ) ) == 0U )
            {
                if ( areaCostOverrides[ bit ] < minCost )
                    minCost = areaCostOverrides[ bit ];
            }
        }
        return minCost > 0.001f ? minCost : 0.001f;
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: configuration for voxelized 3D NavMesh baking (Recast-style parameters)
struct SWalkableMeshBuildSettings
{
    Float32 cellSize;
    Float32 cellHeight;
    Float32 agentRadius;
    Float32 agentHeight;
    Float32 maxClimb;
    Float32 maxSlopeDegrees;
    bool mergeConvexPolygons;
    UInt32 maxVertsPerPoly;
    Float32 autoDropDownHeight;
    Float32 autoJumpAcrossDistance;
    UInt32 areaFlags;

    SWalkableMeshBuildSettings( void )
        : cellSize( 0.3f )
        , cellHeight( 0.2f )
        , agentRadius( 0.5f )
        , agentHeight( 2.0f )
        , maxClimb( 0.5f )
        , maxSlopeDegrees( 45.0f )
        , mergeConvexPolygons( true )
        , maxVertsPerPoly( 6U )
        , autoDropDownHeight( 0.0f )
        , autoJumpAcrossDistance( 0.0f )
        , areaFlags( 1U )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: off-mesh traversal link connecting two walkable polygons (jumps, ladders, doors)
struct SOffMeshLink
{
    enum { InvalidLink = 0xFFFFFFFFU };

    UInt32 linkId;
    MATH::TFloat32Point3D startPos;
    MATH::TFloat32Point3D endPos;
    UInt32 startPoly;
    UInt32 endPoly;
    Float32 radius;
    Float32 cost;
    UInt32 areaFlags;
    bool bidirectional;
    UInt32 userTag;

    SOffMeshLink( void )
        : linkId( 0U )
        , startPos( 0.0f, 0.0f, 0.0f )
        , endPos( 0.0f, 0.0f, 0.0f )
        , startPoly( SWalkablePolygon::InvalidPoly )
        , endPoly( SWalkablePolygon::InvalidPoly )
        , radius( 0.5f )
        , cost( 1.0f )
        , areaFlags( 1U )
        , bidirectional( true )
        , userTag( 0U )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: single step along a polygon corridor produced by A* over CWalkableMesh
struct SWalkableCorridorStep
{
    UInt32 polyIndex;
    UInt32 viaEdgeIndex;
    UInt32 offMeshLinkId;

    SWalkableCorridorStep( void )
        : polyIndex( SWalkablePolygon::InvalidPoly )
        , viaEdgeIndex( 0xFFFFFFFFU )
        , offMeshLinkId( SOffMeshLink::InvalidLink )
    {
    }

    SWalkableCorridorStep( UInt32 p, UInt32 e, UInt32 l )
        : polyIndex( p )
        , viaEdgeIndex( e )
        , offMeshLinkId( l )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: annotated waypoint emitted by CWalkableMesh for off-mesh link metadata
struct SWalkablePathWaypoint
{
    MATH::TFloat32Point3D position;
    bool isOffMeshLinkStart;
    bool isOffMeshLinkEnd;
    UInt32 offMeshLinkId;
    UInt32 offMeshUserTag;
    UInt32 areaFlags;

    SWalkablePathWaypoint( void )
        : position( 0.0f, 0.0f, 0.0f )
        , isOffMeshLinkStart( false )
        , isOffMeshLinkEnd( false )
        , offMeshLinkId( SOffMeshLink::InvalidLink )
        , offMeshUserTag( 0U )
        , areaFlags( 1U )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: complete result of a CWalkableMesh path query
struct SWalkablePathResult
{
    GUCEF::vector< MATH::TFloat32Point3D > waypoints;
    GUCEF::vector< SWalkablePathWaypoint > detailedWaypoints;
    GUCEF::vector< SWalkableCorridorStep > corridor;
    GUCEF::vector< UInt32 > usedOffMeshLinkIds;
    Float32 totalLength;
    UInt32 expandedPolys;
    bool found;
    bool isPartial;

    SWalkablePathResult( void )
        : waypoints()
        , detailedWaypoints()
        , corridor()
        , usedOffMeshLinkIds()
        , totalLength( 0.0f )
        , expandedPolys( 0U )
        , found( false )
        , isPartial( false )
    {
    }

    void Clear( void )
    {
        waypoints.clear();
        detailedWaypoints.clear();
        corridor.clear();
        usedOffMeshLinkIds.clear();
        totalLength = 0.0f;
        expandedPolys = 0U;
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
 *  Convex-polygon walkable surface mesh (NavMesh) supporting:
 *  - Construction from explicit convex polygons, slope-filtered triangle soups,
 *    3D voxelized heightfield with agent radius erosion / ceiling clearance / multi-floor overhangs / auto drop-down & jump links,
 *    CSteppedSurfaceMesh chunks (ground + decks), or CTPolygonWithHoles2D via exact ear clipping
 *  - Convex polygon merging (Recast-style) and BVH spatial indexing (CTDynamicAabbTree)
 *  - Per-query navigation filters (include/exclude masks, per-area cost overrides, vertical tolerance, node budget)
 *  - Dynamic obstacle carving (box/cylinder) and dynamic area/cost modifier volumes
 *  - Off-mesh links (one-way or bidirectional jumps/ladders/teleports) with annotated waypoints
 *  - Nearest-point projection, multi-floor-aware 2D portal-walking raycast, distance-to-wall, random reachable point sampling
 *  - A* polygon corridor search (admissible heuristic + portal-midpoint costs) + Simple Stupid Funnel string-pulling
 *  - CDataNode serialization (SaveToDataNode / LoadFromDataNode)
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CWalkableMesh
{
    public:

    CWalkableMesh( void );
    ~CWalkableMesh();

    void Clear( void );

    UInt32 AddVertex( const MATH::TFloat32Point3D& v );
    UInt32 AddConvexPolygon( const UInt32* vertexIndices,
                             UInt32 vertexCount,
                             UInt32 areaFlags = 1U,
                             Float32 costMultiplier = 1.0f );

    /** Welds coincident vertices (O(V log V) spatial buckets), rebuilds adjacency, and rebuilds BVH spatial index */
    void RebuildAdjacency( Float32 vertexWeldEpsilon = 1e-3f );

    /** Rebuilds the BVH polygon spatial index */
    void RebuildSpatialIndex( void );

    /** Merges adjacent coplanar convex polygons sharing an edge up to maxVertsPerPoly */
    UInt32 MergeCoplanarConvexPolygons( UInt32 maxVertsPerPoly = 6U, Float32 maxNormalAngleDeg = 2.0f );

    /** Builds from an arbitrary triangle soup filtered by max walkable slope angle (degrees) */
    bool BuildFromTriangleSoup( const MATH::TFloat32Point3D* vertices,
                                UInt32 vertexCount,
                                const UInt32* indices,
                                UInt32 indexCount,
                                Float32 maxSlopeDegrees = 45.0f,
                                UInt32 areaFlags = 1U );

    /** Builds a multi-floor voxelized NavMesh with agentRadius erosion, agentHeight clearance, maxClimb, merging, and auto links */
    bool BuildFromGeometryVoxelized( const MATH::TFloat32Point3D* vertices,
                                     UInt32 vertexCount,
                                     const UInt32* indices,
                                     UInt32 indexCount,
                                     const SWalkableMeshBuildSettings& settings = SWalkableMeshBuildSettings() );

    /** Builds from level-0 ground triangles and walkable decks of a CSteppedSurfaceMesh */
    bool BuildFromSteppedSurfaceMesh( const CSteppedSurfaceMesh& mesh,
                                      Float32 maxStepHeight = 0.6f,
                                      Float32 maxSlopeDegrees = 45.0f,
                                      UInt32 groundAreaFlags = 1U,
                                      UInt32 deckAreaFlags = 2U );

    /** Triangulates a 2D polygon with holes onto the XZ plane at heightY using CTPolygonTriangulator */
    bool BuildFromPolygonWithHoles2D( const CTPolygonWithHoles2D< Float32 >& polyWithHoles,
                                      Float32 heightY = 0.0f,
                                      UInt32 areaFlags = 1U );

    /** Off-mesh links */
    UInt32 AddOffMeshLink( const MATH::TFloat32Point3D& startPos,
                           const MATH::TFloat32Point3D& endPos,
                           Float32 radius = 0.5f,
                           Float32 cost = 1.0f,
                           UInt32 areaFlags = 1U,
                           bool bidirectional = true,
                           UInt32 userTag = 0U );
    bool RemoveOffMeshLink( UInt32 linkId );
    UInt32 GetOffMeshLinkCount( void ) const { return static_cast< UInt32 >( m_offMeshLinks.size() ); }
    const SOffMeshLink* GetOffMeshLinkById( UInt32 linkId ) const;

    /** Dynamic obstacle carving */
    UInt32 AddObstacleBox( const MATH::TFloat32Point3D& minCorner, const MATH::TFloat32Point3D& maxCorner );
    UInt32 AddObstacleCylinder( const MATH::TFloat32Point3D& center, Float32 radius, Float32 halfHeight );
    bool RemoveObstacle( UInt32 obstacleId );
    void ClearObstacles( void );

    /** Dynamic area / cost modifier volumes (NavMeshModifierVolume / ANavModifierVolume equivalent) */
    UInt32 AddAreaModifierBox( const MATH::TFloat32Point3D& minCorner,
                               const MATH::TFloat32Point3D& maxCorner,
                               UInt32 areaFlagsOverride,
                               Float32 costMultiplierOverride );
    UInt32 AddAreaModifierCylinder( const MATH::TFloat32Point3D& center,
                                    Float32 radius,
                                    Float32 halfHeight,
                                    UInt32 areaFlagsOverride,
                                    Float32 costMultiplierOverride );
    bool RemoveAreaModifier( UInt32 modifierId );
    void ClearAreaModifiers( void );
    UInt32 GetAreaModifierCount( void ) const { return static_cast< UInt32 >( m_areaModifiers.size() ); }

    /** Spatial bounds query over BVH polygon tree */
    void QueryPolygonsInBounds( const MATH::TFloat32Point3D& minCorner,
                                const MATH::TFloat32Point3D& maxCorner,
                                GUCEF::vector< UInt32 >& outPolys ) const;

    /** Queries */
    bool IsPolygonWalkable( UInt32 polyIndex, UInt32 allowedAreaMask = 0xFFFFFFFFU ) const;
    bool IsPolygonWalkable( UInt32 polyIndex, const SWalkableQueryFilter& filter ) const;
    bool IsPointInPolygonXZ( UInt32 polyIndex, Float32 x, Float32 z ) const;
    Float32 SamplePolygonHeight( UInt32 polyIndex, Float32 x, Float32 z ) const;

    bool FindNearestPoint( const MATH::TFloat32Point3D& point,
                           Float32 maxSearchRadius,
                           MATH::TFloat32Point3D& outNearest,
                           UInt32& outPolyIndex,
                           UInt32 allowedAreaMask = 0xFFFFFFFFU ) const;

    bool FindNearestPoint( const MATH::TFloat32Point3D& point,
                           const SWalkableQueryFilter& filter,
                           MATH::TFloat32Point3D& outNearest,
                           UInt32& outPolyIndex ) const;

    /** Returns true if blocked/hitting boundary before reaching endPos, false if clear */
    bool Raycast2D( const MATH::TFloat32Point3D& startPos,
                    const MATH::TFloat32Point3D& endPos,
                    Float32& outHitFraction,
                    MATH::TFloat32Point3D& outHitPos,
                    UInt32& outHitPoly,
                    UInt32 allowedAreaMask = 0xFFFFFFFFU ) const;

    bool Raycast2D( const MATH::TFloat32Point3D& startPos,
                    const MATH::TFloat32Point3D& endPos,
                    Float32& outHitFraction,
                    MATH::TFloat32Point3D& outHitPos,
                    UInt32& outHitPoly,
                    const SWalkableQueryFilter& filter ) const;

    /** Finds distance and hit point/normal to nearest boundary or blocked edge within maxRadius */
    bool GetDistanceToWall( const MATH::TFloat32Point3D& point,
                            Float32 maxRadius,
                            Float32& outDistance,
                            MATH::TFloat32Point3D& outHitPos,
                            MATH::TFloat32Point3D& outHitNormal,
                            const SWalkableQueryFilter& filter = SWalkableQueryFilter() ) const;

    /** Samples an area-weighted random walkable point on the NavMesh */
    bool FindRandomPoint( MATH::CRandomStream& rng,
                          MATH::TFloat32Point3D& outPoint,
                          UInt32& outPolyIndex,
                          const SWalkableQueryFilter& filter = SWalkableQueryFilter() ) const;

    /** Samples a reachable random point within radius of origin */
    bool FindRandomReachablePointInRadius( const MATH::TFloat32Point3D& origin,
                                           Float32 radius,
                                           MATH::CRandomStream& rng,
                                           MATH::TFloat32Point3D& outPoint,
                                           UInt32& outPolyIndex,
                                           const SWalkableQueryFilter& filter = SWalkableQueryFilter() ) const;

    /** Pathfinding */
    bool FindPolygonCorridor( const MATH::TFloat32Point3D& startPos,
                              const MATH::TFloat32Point3D& goalPos,
                              GUCEF::vector< SWalkableCorridorStep >& outCorridor,
                              UInt32& outExpandedPolys,
                              bool& outIsPartial,
                              UInt32 allowedAreaMask = 0xFFFFFFFFU,
                              bool allowPartialPath = false ) const;

    bool FindPolygonCorridor( const MATH::TFloat32Point3D& startPos,
                              const MATH::TFloat32Point3D& goalPos,
                              GUCEF::vector< SWalkableCorridorStep >& outCorridor,
                              UInt32& outExpandedPolys,
                              bool& outIsPartial,
                              const SWalkableQueryFilter& filter ) const;

    void FunnelSmoothCorridor( const MATH::TFloat32Point3D& startPos,
                               const MATH::TFloat32Point3D& goalPos,
                               const GUCEF::vector< SWalkableCorridorStep >& corridor,
                               GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints ) const;

    bool FindPath( const MATH::TFloat32Point3D& startPos,
                   const MATH::TFloat32Point3D& goalPos,
                   SWalkablePathResult& outResult,
                   UInt32 allowedAreaMask = 0xFFFFFFFFU,
                   bool allowPartialPath = false ) const;

    bool FindPath( const MATH::TFloat32Point3D& startPos,
                   const MATH::TFloat32Point3D& goalPos,
                   SWalkablePathResult& outResult,
                   const SWalkableQueryFilter& filter ) const;

    /** Serialization */
    bool SaveToDataNode( CORE::CDataNode& outNode ) const;
    bool LoadFromDataNode( const CORE::CDataNode& inNode );

    /** Accessors */
    UInt32 GetVertexCount( void ) const { return static_cast< UInt32 >( m_vertices.size() ); }
    UInt32 GetPolygonCount( void ) const { return static_cast< UInt32 >( m_polygons.size() ); }
    const MATH::TFloat32Point3D& GetVertex( UInt32 index ) const { return m_vertices[ index ]; }
    const SWalkablePolygon& GetPolygon( UInt32 index ) const { return m_polygons[ index ]; }

    private:

    // GUCEF_STRUCT_JUSTIFIED: tracks polygon indices blocked by a dynamic obstacle handle
    struct SDynamicObstacle
    {
        UInt32 id;
        GUCEF::vector< UInt32 > blockedPolys;
    };

    // GUCEF_STRUCT_JUSTIFIED: tracks polygon indices affected by a dynamic area/cost modifier volume
    struct SDynamicAreaModifier
    {
        UInt32 id;
        UInt32 areaFlagsOverride;
        Float32 costMultiplierOverride;
        GUCEF::vector< UInt32 > affectedPolys;
    };

    void UpdatePolygonMetadata( SWalkablePolygon& poly );
    void RecomputeEffectivePolygonModifiers( UInt32 polyIndex );
    void RecomputeEffectiveModifiersForList( const GUCEF::vector< UInt32 >& polyIndices );
    const SOffMeshLink* FindOffMeshLinkById( UInt32 linkId ) const;
    MATH::TFloat32Point3D ClosestPointOnPolygonXZ( UInt32 polyIndex, const MATH::TFloat32Point3D& p ) const;
    Float32 ComputePolygonAreaXZ( UInt32 polyIndex ) const;
    MATH::TFloat32Point3D SampleRandomPointInPolygon( UInt32 polyIndex, MATH::CRandomStream& rng ) const;
    void FunnelSmoothSegment( const MATH::TFloat32Point3D& segStart,
                              const MATH::TFloat32Point3D& segGoal,
                              const GUCEF::vector< SWalkableCorridorStep >& corridor,
                              size_t segBegin,
                              size_t segEndInclusive,
                              GUCEF::vector< MATH::TFloat32Point3D >& outWaypoints,
                              GUCEF::vector< SWalkablePathWaypoint >* outDetailed = GUCEF_NULL ) const;

    GUCEF::vector< MATH::TFloat32Point3D > m_vertices;
    GUCEF::vector< SWalkablePolygon > m_polygons;
    GUCEF::vector< SOffMeshLink > m_offMeshLinks;
    GUCEF::vector< SDynamicObstacle > m_dynamicObstacles;
    GUCEF::vector< SDynamicAreaModifier > m_areaModifiers;
    CTDynamicAabbTree< Float32, UInt32 > m_polyTree;
    UInt32 m_nextLinkId;
    UInt32 m_nextObstacleId;
    UInt32 m_nextModifierId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GEOMETRY */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CWALKABLEMESH_H ? */
