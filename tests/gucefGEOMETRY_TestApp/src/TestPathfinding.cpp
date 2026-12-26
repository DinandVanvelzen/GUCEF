/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_H
#include "gucefGEOMETRY.h"
#define GUCEF_GEOMETRY_H
#endif /* GUCEF_GEOMETRY_H ? */

#include "TestPathfinding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATH;
using namespace GUCEF::GEOMETRY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
ComputePolylineLength( const GUCEF::vector< TFloat32Point3D >& pts )
{
    Float32 total = 0.0f;
    for ( size_t i = 1U; i < pts.size(); ++i )
    {
        const Float32 dx = pts[ i ].x - pts[ i - 1U ].x;
        const Float32 dy = pts[ i ].y - pts[ i - 1U ].y;
        const Float32 dz = pts[ i ].z - pts[ i - 1U ].z;
        total += static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
    }
    return total;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPathfindingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Pathfinding" );

    GUCEF_TESTFW_TESTCASE( "PathGrid2D: A* obstacle avoidance, weighted cost, corner cutting, partial path" )
    try
    {
        CPathGrid2D grid;
        ASSERT_TRUE( grid.Initialize( 20U, 20U, 1.0f, 0.0f, 0.0f, 0.0f ) );

        /* Vertical wall with a gap at z = 15 */
        for ( Int32 z = 0; z < 15; ++z )
            grid.SetBlocked( 10, z, true );

        SPathGridResult res;
        ASSERT_TRUE( grid.FindPathAStar( TFloat32Point3D( 2.5f, 0.0f, 5.5f ), TFloat32Point3D( 16.5f, 0.0f, 5.5f ), res ) );
        ASSERT_TRUE( res.found );
        ASSERT_FALSE( res.isPartial );
        ASSERT_TRUE( res.cells.size() > 14U );

        bool passedThroughGap = false;
        for ( size_t i = 0U; i < res.cells.size(); ++i )
        {
            ASSERT_TRUE( grid.IsCellWalkable( res.cells[ i ].x, res.cells[ i ].z ) );
            if ( res.cells[ i ].x == 10 && res.cells[ i ].z >= 15 )
                passedThroughGap = true;
        }
        ASSERT_TRUE( passedThroughGap );

        /* Corner-cutting prevention check */
        CPathGrid2D cornerGrid;
        ASSERT_TRUE( cornerGrid.Initialize( 5U, 5U, 1.0f ) );
        cornerGrid.SetBlocked( 1, 0, true );
        cornerGrid.SetBlocked( 0, 1, true );
        SPathGridQuerySettings noCut;
        noCut.allowDiagonal = true;
        noCut.preventCornerCutting = true;
        ASSERT_FALSE( cornerGrid.FindPathAStar( TFloat32Point3D( 0.5f, 0.0f, 0.5f ), TFloat32Point3D( 1.5f, 0.0f, 1.5f ), res, noCut ) );

        /* Partial path toward unreachable goal */
        SPathGridQuerySettings allowPartial = noCut;
        allowPartial.allowPartialPath = true;
        ASSERT_TRUE( cornerGrid.FindPathAStar( TFloat32Point3D( 0.5f, 0.0f, 0.5f ), TFloat32Point3D( 3.5f, 0.0f, 3.5f ), res, allowPartial ) );
        ASSERT_TRUE( res.found );
        ASSERT_TRUE( res.isPartial );

        /* Weighted cost detour preference */
        CPathGrid2D costGrid;
        ASSERT_TRUE( costGrid.Initialize( 10U, 5U, 1.0f ) );
        for ( Int32 x = 2; x <= 7; ++x )
            costGrid.SetCellCost( x, 2, 100.0f );
        ASSERT_TRUE( costGrid.FindPathAStar( TFloat32Point3D( 0.5f, 0.0f, 2.5f ), TFloat32Point3D( 9.5f, 0.0f, 2.5f ), res ) );
        ASSERT_TRUE( res.totalCost < 30.0f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathGrid2D: JPS matches optimal A* cost with fewer expansions, Theta* produces shorter any-angle path" )
    try
    {
        CPathGrid2D grid;
        ASSERT_TRUE( grid.Initialize( 32U, 32U, 1.0f ) );
        for ( Int32 z = 4; z <= 22; ++z )
            grid.SetBlocked( 16, z, true );

        SPathGridResult astarRes;
        SPathGridResult jpsRes;
        SPathGridResult thetaRes;
        const TFloat32Point3D start( 2.5f, 0.0f, 8.5f );
        const TFloat32Point3D goal( 28.5f, 0.0f, 8.5f );

        ASSERT_TRUE( grid.FindPathAStar( start, goal, astarRes ) );
        ASSERT_TRUE( grid.FindPathJps( start, goal, jpsRes ) );
        ASSERT_TRUE( grid.FindPathThetaStar( start, goal, thetaRes ) );

        ASSERT_TRUE( fabs( jpsRes.totalCost - astarRes.totalCost ) < 1e-2f );
        ASSERT_TRUE( jpsRes.expandedNodes < astarRes.expandedNodes );

        const Float32 astarLen = ComputePolylineLength( astarRes.waypoints );
        const Float32 thetaLen = ComputePolylineLength( thetaRes.waypoints );
        ASSERT_TRUE( thetaLen <= astarLen + 1e-3f );
        ASSERT_TRUE( thetaRes.waypoints.size() < astarRes.waypoints.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathGrid2D: HPA* hierarchy and dynamic obstacle add/remove round-trip" )
    try
    {
        CPathGrid2D grid;
        ASSERT_TRUE( grid.Initialize( 40U, 40U, 1.0f ) );
        grid.ConfigureHierarchy( 10U );
        grid.RebuildHierarchy();

        SPathGridResult res;
        const TFloat32Point3D start( 1.5f, 0.0f, 20.5f );
        const TFloat32Point3D goal( 38.5f, 0.0f, 20.5f );
        ASSERT_TRUE( grid.FindPathHierarchical( start, goal, res ) );
        ASSERT_TRUE( res.found );
        const Float32 openCost = res.totalCost;

        /* Seal a wall across z = 10..30 at x = 20 using a dynamic rectangle */
        const UInt32 obsId = grid.AddDynamicObstacleRect( 19.1f, 10.1f, 20.9f, 30.9f );
        ASSERT_TRUE( obsId != 0U );
        ASSERT_TRUE( grid.FindPathHierarchical( start, goal, res ) );
        ASSERT_TRUE( res.totalCost > openCost + 2.0f );

        /* Remove obstacle and confirm open path returns */
        ASSERT_TRUE( grid.RemoveDynamicObstacle( obsId ) );
        ASSERT_TRUE( grid.FindPathHierarchical( start, goal, res ) );
        ASSERT_TRUE( fabs( res.totalCost - openCost ) < 1e-2f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WalkableMesh: BuildFromTriangleSoup rejects steep walls and supports raycast & dynamic carving" )
    try
    {
        const TFloat32Point3D verts[ 8 ] = {
            TFloat32Point3D(  0.0f, 0.0f,  0.0f ),
            TFloat32Point3D( 10.0f, 0.0f,  0.0f ),
            TFloat32Point3D( 10.0f, 0.0f, 10.0f ),
            TFloat32Point3D(  0.0f, 0.0f, 10.0f ),
            /* Vertical wall quad */
            TFloat32Point3D(  5.0f, 0.0f,  0.0f ),
            TFloat32Point3D(  5.0f, 5.0f,  0.0f ),
            TFloat32Point3D(  5.0f, 5.0f, 10.0f ),
            TFloat32Point3D(  5.0f, 0.0f, 10.0f )
        };
        const UInt32 indices[ 12 ] = {
            0, 2, 1,  0, 3, 2,
            4, 5, 6,  4, 6, 7
        };

        CWalkableMesh mesh;
        ASSERT_TRUE( mesh.BuildFromTriangleSoup( verts, 8U, indices, 12U, 45.0f, 1U ) );
        ASSERT_TRUE( mesh.GetPolygonCount() == 2U );

        Float32 hitFrac = 0.0f;
        TFloat32Point3D hitPos;
        UInt32 hitPoly = 0U;
        ASSERT_FALSE( mesh.Raycast2D( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 9.0f, 0.0f, 9.0f ), hitFrac, hitPos, hitPoly ) );
        ASSERT_TRUE( mesh.Raycast2D( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 15.0f, 0.0f, 1.0f ), hitFrac, hitPos, hitPoly ) );
        ASSERT_TRUE( hitFrac > 0.0f && hitFrac < 1.0f );

        const UInt32 boxObs = mesh.AddObstacleBox( TFloat32Point3D( 0.0f, -1.0f, 0.0f ), TFloat32Point3D( 10.0f, 1.0f, 10.0f ) );
        SWalkablePathResult blockedRes;
        ASSERT_FALSE( mesh.FindPath( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 9.0f, 0.0f, 9.0f ), blockedRes ) );
        ASSERT_TRUE( mesh.RemoveObstacle( boxObs ) );
        ASSERT_TRUE( mesh.FindPath( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 9.0f, 0.0f, 9.0f ), blockedRes ) );
        ASSERT_TRUE( blockedRes.found );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WalkableMesh: BuildFromPolygonWithHoles2D funnel smoothing hugs obstacle hole corners" )
    try
    {
        CTPolygonWithHoles2D< Float32 > floor;
        floor.outer.AddPoint( TFloat32Point2D( -10.0f, -10.0f ) );
        floor.outer.AddPoint( TFloat32Point2D(  10.0f, -10.0f ) );
        floor.outer.AddPoint( TFloat32Point2D(  10.0f,  10.0f ) );
        floor.outer.AddPoint( TFloat32Point2D( -10.0f,  10.0f ) );

        CTPolygon2D< Float32 > pillar;
        pillar.AddPoint( TFloat32Point2D( -2.0f, -2.0f ) );
        pillar.AddPoint( TFloat32Point2D( -2.0f,  2.0f ) );
        pillar.AddPoint( TFloat32Point2D(  2.0f,  2.0f ) );
        pillar.AddPoint( TFloat32Point2D(  2.0f, -2.0f ) );
        floor.AddHole( pillar );

        CWalkableMesh mesh;
        ASSERT_TRUE( mesh.BuildFromPolygonWithHoles2D( floor, 0.0f, 1U ) );
        ASSERT_TRUE( mesh.GetPolygonCount() >= 8U );

        SWalkablePathResult res;
        ASSERT_TRUE( mesh.FindPath( TFloat32Point3D( -8.0f, 0.0f, 0.0f ), TFloat32Point3D( 8.0f, 0.0f, 0.0f ), res ) );
        ASSERT_TRUE( res.found );
        ASSERT_TRUE( res.waypoints.size() >= 3U );
        /* Path must detour around the central [-2, 2] x [-2, 2] pillar hole */
        ASSERT_TRUE( res.totalLength > 16.3f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WalkableMesh: BuildFromSteppedSurfaceMesh and off-mesh links" )
    try
    {
        CSteppedSurfaceMesh stepped;
        stepped.Clear( 0, 0, 4U, 2.0f );
        CSteppedSurfaceMeshPart::SVertex v;
        v.normal[ 0 ] = 0.0f; v.normal[ 1 ] = 1.0f; v.normal[ 2 ] = 0.0f;
        v.values[ 0 ] = v.values[ 1 ] = v.values[ 2 ] = v.values[ 3 ] = 255U;

        v.position[ 0 ] = 0.0f; v.position[ 1 ] = 0.0f; v.position[ 2 ] = 0.0f;
        const UInt32 a = stepped.EditGround( 0U ).AddVertex( v );
        v.position[ 0 ] = 4.0f; v.position[ 1 ] = 0.0f; v.position[ 2 ] = 0.0f;
        const UInt32 b = stepped.EditGround( 0U ).AddVertex( v );
        v.position[ 0 ] = 4.0f; v.position[ 1 ] = 0.0f; v.position[ 2 ] = 4.0f;
        const UInt32 c = stepped.EditGround( 0U ).AddVertex( v );
        v.position[ 0 ] = 0.0f; v.position[ 1 ] = 0.0f; v.position[ 2 ] = 4.0f;
        const UInt32 d = stepped.EditGround( 0U ).AddVertex( v );
        stepped.EditGround( 0U ).AddTriangle( a, c, b );
        stepped.EditGround( 0U ).AddTriangle( a, d, c );

        CSteppedSurfaceDeck deck;
        deck.SetI( 2U );
        deck.SetJ( 0U );
        deck.SetHeight( 0U, 0.2f ); deck.SetHeight( 1U, 0.2f );
        deck.SetHeight( 2U, 0.2f ); deck.SetHeight( 3U, 0.2f );
        stepped.AddDeck( deck );

        CWalkableMesh sm;
        ASSERT_TRUE( sm.BuildFromSteppedSurfaceMesh( stepped, 0.6f, 45.0f, 1U, 2U ) );
        ASSERT_TRUE( sm.GetPolygonCount() == 3U );
        ASSERT_TRUE( sm.GetOffMeshLinkCount() >= 1U );

        /* Two disconnected islands bridged by a one-way off-mesh link */
        CWalkableMesh islands;
        const UInt32 ia0 = islands.AddVertex( TFloat32Point3D(  0.0f, 0.0f, 0.0f ) );
        const UInt32 ia1 = islands.AddVertex( TFloat32Point3D(  4.0f, 0.0f, 0.0f ) );
        const UInt32 ia2 = islands.AddVertex( TFloat32Point3D(  4.0f, 0.0f, 4.0f ) );
        const UInt32 ia3 = islands.AddVertex( TFloat32Point3D(  0.0f, 0.0f, 4.0f ) );
        const UInt32 quadA[ 4 ] = { ia0, ia3, ia2, ia1 };
        islands.AddConvexPolygon( quadA, 4U, 1U );

        const UInt32 ib0 = islands.AddVertex( TFloat32Point3D( 10.0f, 0.0f, 0.0f ) );
        const UInt32 ib1 = islands.AddVertex( TFloat32Point3D( 14.0f, 0.0f, 0.0f ) );
        const UInt32 ib2 = islands.AddVertex( TFloat32Point3D( 14.0f, 0.0f, 4.0f ) );
        const UInt32 ib3 = islands.AddVertex( TFloat32Point3D( 10.0f, 0.0f, 4.0f ) );
        const UInt32 quadB[ 4 ] = { ib0, ib3, ib2, ib1 };
        islands.AddConvexPolygon( quadB, 4U, 1U );
        islands.RebuildAdjacency();

        SWalkablePathResult res;
        ASSERT_FALSE( islands.FindPath( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), TFloat32Point3D( 12.0f, 0.0f, 2.0f ), res ) );

        const UInt32 linkId = islands.AddOffMeshLink( TFloat32Point3D( 3.5f, 0.0f, 2.0f ),
                                                      TFloat32Point3D( 10.5f, 0.0f, 2.0f ),
                                                      1.0f, 7.0f, 1U, false, 42U );
        ASSERT_TRUE( linkId != 0U );
        ASSERT_TRUE( islands.FindPath( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), TFloat32Point3D( 12.0f, 0.0f, 2.0f ), res ) );
        ASSERT_TRUE( res.usedOffMeshLinkIds.size() == 1U && res.usedOffMeshLinkIds[ 0 ] == linkId );
        /* Reverse direction must fail because link is one-way */
        ASSERT_FALSE( islands.FindPath( TFloat32Point3D( 12.0f, 0.0f, 2.0f ), TFloat32Point3D( 2.0f, 0.0f, 2.0f ), res ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WalkableMesh: voxelized multi-floor baking, ceiling rejection, merging, raycast Y, and auto drop-down links" )
    try
    {
        /* Lower floor [0,12] x [0,12] at y=0, elevated ledge [0,4] x [0,4] at y=1.5, low ceiling over [8,12] x [0,4] at y=1.0 */
        const TFloat32Point3D verts[ 12 ] = {
            /* Ground */
            TFloat32Point3D(  0.0f, 0.0f,  0.0f ),
            TFloat32Point3D( 12.0f, 0.0f,  0.0f ),
            TFloat32Point3D( 12.0f, 0.0f, 12.0f ),
            TFloat32Point3D(  0.0f, 0.0f, 12.0f ),
            /* Upper ledge at y = 1.5 (drop of 1.5m to ground) */
            TFloat32Point3D(  0.0f, 1.5f,  0.0f ),
            TFloat32Point3D(  4.0f, 1.5f,  0.0f ),
            TFloat32Point3D(  4.0f, 1.5f,  4.0f ),
            TFloat32Point3D(  0.0f, 1.5f,  4.0f ),
            /* Low ceiling at y = 1.0 (only 1.0m headroom < agentHeight 2.0m) */
            TFloat32Point3D(  8.0f, 1.0f,  0.0f ),
            TFloat32Point3D( 12.0f, 1.0f,  0.0f ),
            TFloat32Point3D( 12.0f, 1.0f,  4.0f ),
            TFloat32Point3D(  8.0f, 1.0f,  4.0f )
        };
        const UInt32 indices[ 18 ] = {
            0, 2, 1,  0, 3, 2,
            4, 6, 5,  4, 7, 6,
            8, 10, 9, 8, 11, 10
        };

        SWalkableMeshBuildSettings rawCfg;
        rawCfg.cellSize = 0.5f;
        rawCfg.cellHeight = 0.25f;
        rawCfg.agentRadius = 0.5f;
        rawCfg.agentHeight = 2.0f;
        rawCfg.maxClimb = 0.5f;
        rawCfg.maxSlopeDegrees = 45.0f;
        rawCfg.mergeConvexPolygons = false;
        rawCfg.autoDropDownHeight = 2.5f;

        CWalkableMesh rawMesh;
        ASSERT_TRUE( rawMesh.BuildFromGeometryVoxelized( verts, 12U, indices, 18U, rawCfg ) );
        const UInt32 rawCount = rawMesh.GetPolygonCount();

        SWalkableMeshBuildSettings mergedCfg = rawCfg;
        mergedCfg.mergeConvexPolygons = true;
        mergedCfg.maxVertsPerPoly = 6U;
        CWalkableMesh mesh;
        ASSERT_TRUE( mesh.BuildFromGeometryVoxelized( verts, 12U, indices, 18U, mergedCfg ) );
        ASSERT_TRUE( mesh.GetPolygonCount() < rawCount );
        ASSERT_TRUE( mesh.GetOffMeshLinkCount() >= 1U );

        /* Verify low ceiling culled the lower floor under [9,11] x [1,3] */
        SWalkableQueryFilter strictY;
        strictY.nearestSearchRadius = 0.4f;
        TFloat32Point3D snap;
        UInt32 polyIdx = 0U;
        ASSERT_FALSE( mesh.FindNearestPoint( TFloat32Point3D( 10.0f, 0.0f, 2.0f ), strictY, snap, polyIdx ) );

        /* Multi-floor Raycast2D rejects clear LOS between y=0 and y=5 at same XZ */
        Float32 hitFrac = 0.0f;
        TFloat32Point3D hitPos;
        UInt32 hitPoly = 0U;
        strictY.verticalTolerance = 1.0f;
        ASSERT_TRUE( mesh.Raycast2D( TFloat32Point3D( 6.0f, 0.0f, 8.0f ), TFloat32Point3D( 6.5f, 5.0f, 8.0f ), hitFrac, hitPos, hitPoly, strictY ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WalkableMesh: query filter costs, dynamic modifier volumes, wall distance, random reachable, and serialization" )
    try
    {
        /* 3 parallel strips along X in [0,15]: z in [0,3] road (bit 1), [3,6] mud (bit 2), [6,9] grass (bit 0) */
        CWalkableMesh mesh;
        for ( int row = 0; row < 3; ++row )
        {
            const Float32 z0 = static_cast< Float32 >( row * 3 );
            const Float32 z1 = z0 + 3.0f;
            const UInt32 area = ( row == 0 ) ? ( 1U << 1 ) : ( ( row == 1 ) ? ( 1U << 2 ) : ( 1U << 0 ) );
            for ( int col = 0; col < 5; ++col )
            {
                const Float32 x0 = static_cast< Float32 >( col * 3 );
                const Float32 x1 = x0 + 3.0f;
                const UInt32 v0 = mesh.AddVertex( TFloat32Point3D( x0, 0.0f, z0 ) );
                const UInt32 v1 = mesh.AddVertex( TFloat32Point3D( x0, 0.0f, z1 ) );
                const UInt32 v2 = mesh.AddVertex( TFloat32Point3D( x1, 0.0f, z1 ) );
                const UInt32 v3 = mesh.AddVertex( TFloat32Point3D( x1, 0.0f, z0 ) );
                const UInt32 q[ 4 ] = { v0, v1, v2, v3 };
                mesh.AddConvexPolygon( q, 4U, area, 1.0f );
            }
        }
        mesh.RebuildAdjacency();

        /* Query filter makes mud (bit 2) expensive and road (bit 1) cheap */
        SWalkableQueryFilter filter;
        filter.SetAreaCost( 1U, 0.5f );
        filter.SetAreaCost( 2U, 20.0f );
        SWalkablePathResult res;
        ASSERT_TRUE( mesh.FindPath( TFloat32Point3D( 1.5f, 0.0f, 4.5f ), TFloat32Point3D( 13.5f, 0.0f, 4.5f ), res, filter ) );
        ASSERT_TRUE( res.found );
        bool usedRoad = false;
        for ( size_t i = 0U; i < res.corridor.size(); ++i )
        {
            if ( ( mesh.GetPolygon( res.corridor[ i ].polyIndex ).areaFlags & ( 1U << 1 ) ) != 0U )
                usedRoad = true;
        }
        ASSERT_TRUE( usedRoad );

        /* Dynamic area modifier overrides road strip [0..3] via exclude mask and removes cleanly */
        const UInt32 modId = mesh.AddAreaModifierBox( TFloat32Point3D( 0.0f, -1.0f, 0.0f ), TFloat32Point3D( 15.0f, 1.0f, 2.5f ), ( 1U << 3 ), 50.0f );
        ASSERT_TRUE( modId != 0U );
        SWalkableQueryFilter excludeRoad;
        excludeRoad.excludeAreaMask = ( 1U << 3 );
        excludeRoad.nearestSearchRadius = 1.0f;
        SWalkablePathResult modRes;
        ASSERT_FALSE( mesh.FindPath( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 13.5f, 0.0f, 1.5f ), modRes, excludeRoad ) );
        ASSERT_TRUE( mesh.RemoveAreaModifier( modId ) );
        ASSERT_TRUE( mesh.FindPath( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 13.5f, 0.0f, 1.5f ), modRes, excludeRoad ) );

        /* Distance to wall */
        Float32 wallDist = 0.0f;
        TFloat32Point3D wallHit, wallNorm;
        ASSERT_TRUE( mesh.GetDistanceToWall( TFloat32Point3D( 7.5f, 0.0f, 1.0f ), 5.0f, wallDist, wallHit, wallNorm ) );
        ASSERT_TRUE( fabs( wallDist - 1.0f ) < 0.05f );

        /* Random reachable points */
        CRandomStream rng;
        rng.GetGenerator().Seed( 777ULL, 1ULL );
        for ( int s = 0; s < 10; ++s )
        {
            TFloat32Point3D rp;
            UInt32 rPoly = 0U;
            ASSERT_TRUE( mesh.FindRandomReachablePointInRadius( TFloat32Point3D( 7.5f, 0.0f, 4.5f ), 4.0f, rng, rp, rPoly ) );
            const Float32 dx = rp.x - 7.5f;
            const Float32 dz = rp.z - 4.5f;
            ASSERT_TRUE( sqrt( dx * dx + dz * dz ) <= 4.01f );
        }

        /* SaveToDataNode / LoadFromDataNode round-trip */
        CORE::CDataNode saved;
        ASSERT_TRUE( mesh.SaveToDataNode( saved ) );
        CWalkableMesh loaded;
        ASSERT_TRUE( loaded.LoadFromDataNode( saved ) );
        ASSERT_TRUE( loaded.GetPolygonCount() == mesh.GetPolygonCount() );
        SWalkablePathResult loadedRes;
        ASSERT_TRUE( loaded.FindPath( TFloat32Point3D( 1.5f, 0.0f, 4.5f ), TFloat32Point3D( 13.5f, 0.0f, 4.5f ), loadedRes, filter ) );
        ASSERT_TRUE( fabs( loadedRes.totalLength - res.totalLength ) < 1e-2f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathGrid2D: incremental HPA* updates, area cost overrides, and multi-radius clearance field" )
    try
    {
        /* 1) Incremental HPA* dirty-cluster rebuild on dynamic obstacle add/remove */
        CPathGrid2D hpa;
        ASSERT_TRUE( hpa.Initialize( 32U, 32U, 1.0f ) );
        hpa.ConfigureHierarchy( 8U );
        hpa.RebuildHierarchy();
        const UInt32 baseFullRebuilds = hpa.GetHierarchyFullRebuildCount();
        ASSERT_TRUE( baseFullRebuilds == 1U );

        SPathGridResult res;
        ASSERT_TRUE( hpa.FindPathHierarchical( TFloat32Point3D( 1.5f, 0.0f, 16.5f ), TFloat32Point3D( 30.5f, 0.0f, 16.5f ), res ) );
        const Float32 openCost = res.totalCost;

        const UInt32 obsId = hpa.AddDynamicObstacleRect( 15.1f, 8.1f, 16.9f, 24.9f );
        ASSERT_TRUE( obsId != 0U );
        ASSERT_TRUE( hpa.FindPathHierarchical( TFloat32Point3D( 1.5f, 0.0f, 16.5f ), TFloat32Point3D( 30.5f, 0.0f, 16.5f ), res ) );
        ASSERT_TRUE( res.totalCost > openCost + 2.0f );
        ASSERT_TRUE( hpa.GetHierarchyFullRebuildCount() == baseFullRebuilds );
        ASSERT_TRUE( hpa.GetHierarchyIncrementalClusterRebuildCount() > 0U );

        ASSERT_TRUE( hpa.RemoveDynamicObstacle( obsId ) );
        ASSERT_TRUE( hpa.FindPathHierarchical( TFloat32Point3D( 1.5f, 0.0f, 16.5f ), TFloat32Point3D( 30.5f, 0.0f, 16.5f ), res ) );
        ASSERT_TRUE( fabs( res.totalCost - openCost ) < 1e-2f );
        ASSERT_TRUE( hpa.GetHierarchyFullRebuildCount() == baseFullRebuilds );

        /* 2) Multi-radius clearance field: large unit (minClearanceCells=2) avoids 1-cell gap */
        CPathGrid2D clearGrid;
        ASSERT_TRUE( clearGrid.Initialize( 16U, 16U, 1.0f ) );
        for ( Int32 z = 0; z < 16; ++z )
        {
            if ( z == 3 ) continue;                  /* 1-cell narrow doorway */
            if ( z >= 10 && z <= 13 ) continue;      /* 4-cell wide doorway */
            clearGrid.SetBlocked( 8, z, true );
        }
        clearGrid.ComputeClearanceField();

        SPathGridQuerySettings wideUnit;
        wideUnit.minClearanceCells = 2U;
        ASSERT_TRUE( clearGrid.FindPathAStar( TFloat32Point3D( 2.5f, 0.0f, 3.5f ), TFloat32Point3D( 12.5f, 0.0f, 3.5f ), res, wideUnit ) );
        bool usedWideDoor = false;
        for ( size_t i = 0U; i < res.cells.size(); ++i )
        {
            ASSERT_TRUE( !( res.cells[ i ].x == 8 && res.cells[ i ].z == 3 ) );
            if ( res.cells[ i ].x == 8 && res.cells[ i ].z >= 10 && res.cells[ i ].z <= 13 )
                usedWideDoor = true;
        }
        ASSERT_TRUE( usedWideDoor );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pathfinding: CWalkableMesh obstacles, modifiers, off-mesh links, random sampling, ramps, bounds, and guards" )
    try
    {
        /* 1) Overlapping ref-counted box + cylinder obstacles & ClearObstacles */
        CWalkableMesh mesh;
        const UInt32 v0 = mesh.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 0.0f ) );
        const UInt32 v1 = mesh.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 4.0f ) );
        const UInt32 v2 = mesh.AddVertex( TFloat32Point3D( 4.0f, 0.0f, 4.0f ) );
        const UInt32 v3 = mesh.AddVertex( TFloat32Point3D( 4.0f, 0.0f, 0.0f ) );
        const UInt32 quad[ 4 ] = { v0, v1, v2, v3 };
        const UInt32 pIdx = mesh.AddConvexPolygon( quad, 4U, 1U, 1.0f );
        ASSERT_TRUE( pIdx == 0U );
        mesh.RebuildAdjacency();

        const UInt32 obsBox = mesh.AddObstacleBox( TFloat32Point3D( 1.0f, -1.0f, 1.0f ), TFloat32Point3D( 3.0f, 1.0f, 3.0f ) );
        const UInt32 obsCyl = mesh.AddObstacleCylinder( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), 1.0f, 1.0f );
        ASSERT_TRUE( obsBox != 0U && obsCyl != 0U );
        ASSERT_FALSE( mesh.IsPolygonWalkable( pIdx ) );
        ASSERT_TRUE( mesh.RemoveObstacle( obsBox ) );
        ASSERT_FALSE( mesh.IsPolygonWalkable( pIdx ) ); /* cylinder still holds ref */
        ASSERT_TRUE( mesh.RemoveObstacle( obsCyl ) );
        ASSERT_TRUE( mesh.IsPolygonWalkable( pIdx ) );

        mesh.AddObstacleBox( TFloat32Point3D( 1.0f, -1.0f, 1.0f ), TFloat32Point3D( 3.0f, 1.0f, 3.0f ) );
        mesh.AddObstacleCylinder( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), 0.5f, 1.0f );
        ASSERT_FALSE( mesh.IsPolygonWalkable( pIdx ) );
        mesh.ClearObstacles();
        ASSERT_TRUE( mesh.IsPolygonWalkable( pIdx ) );

        /* 2) Stacked/overlapping area modifiers (box + cylinder) & ClearAreaModifiers */
        const UInt32 mod1 = mesh.AddAreaModifierBox( TFloat32Point3D( 1.0f, -1.0f, 1.0f ), TFloat32Point3D( 3.0f, 1.0f, 3.0f ), ( 1U << 2 ), 4.0f );
        const UInt32 mod2 = mesh.AddAreaModifierCylinder( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), 1.0f, 1.0f, ( 1U << 3 ), 10.0f );
        ASSERT_TRUE( mod1 != 0U && mod2 != 0U );
        ASSERT_TRUE( mesh.GetAreaModifierCount() == 2U );
        ASSERT_TRUE( mesh.GetPolygon( pIdx ).areaFlags == ( 1U << 3 ) );
        ASSERT_TRUE( fabs( mesh.GetPolygon( pIdx ).costMultiplier - 10.0f ) < 1e-4f );
        ASSERT_TRUE( mesh.RemoveAreaModifier( mod2 ) );
        ASSERT_TRUE( mesh.GetAreaModifierCount() == 1U );
        ASSERT_TRUE( mesh.GetPolygon( pIdx ).areaFlags == ( 1U << 2 ) );
        ASSERT_TRUE( fabs( mesh.GetPolygon( pIdx ).costMultiplier - 4.0f ) < 1e-4f );
        mesh.ClearAreaModifiers();
        ASSERT_TRUE( mesh.GetAreaModifierCount() == 0U );
        ASSERT_TRUE( mesh.GetPolygon( pIdx ).areaFlags == 1U );
        ASSERT_TRUE( fabs( mesh.GetPolygon( pIdx ).costMultiplier - 1.0f ) < 1e-4f );

        /* 3) Off-mesh links: bidirectional, detailedWaypoints, GetOffMeshLinkById, serialization, RemoveOffMeshLink */
        CWalkableMesh islands;
        const UInt32 a0 = islands.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 0.0f ) );
        const UInt32 a1 = islands.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 4.0f ) );
        const UInt32 a2 = islands.AddVertex( TFloat32Point3D( 4.0f, 0.0f, 4.0f ) );
        const UInt32 a3 = islands.AddVertex( TFloat32Point3D( 4.0f, 0.0f, 0.0f ) );
        const UInt32 b0 = islands.AddVertex( TFloat32Point3D( 8.0f, 1.0f, 0.0f ) );
        const UInt32 b1 = islands.AddVertex( TFloat32Point3D( 8.0f, 1.0f, 4.0f ) );
        const UInt32 b2 = islands.AddVertex( TFloat32Point3D( 12.0f, 1.0f, 4.0f ) );
        const UInt32 b3 = islands.AddVertex( TFloat32Point3D( 12.0f, 1.0f, 0.0f ) );
        const UInt32 qA[ 4 ] = { a0, a1, a2, a3 };
        const UInt32 qB[ 4 ] = { b0, b1, b2, b3 };
        islands.AddConvexPolygon( qA, 4U, ( 1U << 0 ), 1.0f );
        islands.AddConvexPolygon( qB, 4U, ( 1U << 1 ), 1.0f );
        islands.RebuildAdjacency();

        /* Partial path to disconnected island before link is added */
        SWalkablePathResult partRes;
        ASSERT_TRUE( islands.FindPath( TFloat32Point3D( 2.0f, 0.0f, 2.0f ), TFloat32Point3D( 10.0f, 1.0f, 2.0f ), partRes, 0xFFFFFFFFU, true ) );
        ASSERT_TRUE( partRes.found && partRes.isPartial );

        const UInt32 linkId = islands.AddOffMeshLink( TFloat32Point3D( 3.5f, 0.0f, 2.0f ),
                                                      TFloat32Point3D( 8.5f, 1.0f, 2.0f ),
                                                      0.5f, 5.0f, 1U, true, 42U );
        const SOffMeshLink* lkPtr = islands.GetOffMeshLinkById( linkId );
        ASSERT_TRUE( lkPtr != GUCEF_NULL && lkPtr->bidirectional && lkPtr->userTag == 42U );

        SWalkablePathResult fwdRes, revRes;
        ASSERT_TRUE( islands.FindPath( TFloat32Point3D( 1.0f, 0.0f, 2.0f ), TFloat32Point3D( 11.0f, 1.0f, 2.0f ), fwdRes ) );
        ASSERT_FALSE( fwdRes.isPartial );
        bool sawStart = false, sawEnd = false;
        for ( size_t i = 0U; i < fwdRes.detailedWaypoints.size(); ++i )
        {
            if ( fwdRes.detailedWaypoints[ i ].isOffMeshLinkStart &&
                 fwdRes.detailedWaypoints[ i ].offMeshLinkId == linkId &&
                 fwdRes.detailedWaypoints[ i ].offMeshUserTag == 42U )
                sawStart = true;
            if ( fwdRes.detailedWaypoints[ i ].isOffMeshLinkEnd &&
                 fwdRes.detailedWaypoints[ i ].offMeshLinkId == linkId &&
                 fwdRes.detailedWaypoints[ i ].offMeshUserTag == 42U )
                sawEnd = true;
        }
        ASSERT_TRUE( sawStart && sawEnd );

        ASSERT_TRUE( islands.FindPath( TFloat32Point3D( 11.0f, 1.0f, 2.0f ), TFloat32Point3D( 1.0f, 0.0f, 2.0f ), revRes ) );
        ASSERT_FALSE( revRes.isPartial );
        ASSERT_TRUE( revRes.usedOffMeshLinkIds.size() == 1U && revRes.usedOffMeshLinkIds[ 0 ] == linkId );

        /* Serialization preserves off-mesh link */
        CORE::CDataNode savedIslands;
        ASSERT_TRUE( islands.SaveToDataNode( savedIslands ) );
        CWalkableMesh loadedIslands;
        ASSERT_TRUE( loadedIslands.LoadFromDataNode( savedIslands ) );
        ASSERT_TRUE( loadedIslands.GetOffMeshLinkCount() == 1U );
        SWalkablePathResult loadedLinkRes;
        ASSERT_TRUE( loadedIslands.FindPath( TFloat32Point3D( 1.0f, 0.0f, 2.0f ), TFloat32Point3D( 11.0f, 1.0f, 2.0f ), loadedLinkRes ) );
        ASSERT_FALSE( loadedLinkRes.isPartial );
        ASSERT_TRUE( loadedLinkRes.usedOffMeshLinkIds.size() == 1U );

        ASSERT_TRUE( islands.RemoveOffMeshLink( linkId ) );
        ASSERT_TRUE( islands.GetOffMeshLinkById( linkId ) == GUCEF_NULL );
        ASSERT_FALSE( islands.FindPath( TFloat32Point3D( 1.0f, 0.0f, 2.0f ), TFloat32Point3D( 11.0f, 1.0f, 2.0f ), fwdRes ) );

        /* 4) FindRandomPoint respects includeAreaMask / excludeAreaMask */
        CRandomStream rng;
        rng.GetGenerator().Seed( 12345ULL, 1ULL );
        SWalkableQueryFilter onlyB;
        onlyB.includeAreaMask = ( 1U << 1 );
        onlyB.excludeAreaMask = ( 1U << 0 );
        for ( int s = 0; s < 20; ++s )
        {
            TFloat32Point3D rp;
            UInt32 rPoly = 0U;
            ASSERT_TRUE( islands.FindRandomPoint( rng, rp, rPoly, onlyB ) );
            ASSERT_TRUE( rPoly == 1U && rp.x >= 7.99f && rp.x <= 12.01f );
        }

        /* 5) QueryPolygonsInBounds returns only overlapping polygons */
        GUCEF::vector< UInt32 > hitPolys;
        islands.QueryPolygonsInBounds( TFloat32Point3D( -1.0f, -1.0f, -1.0f ), TFloat32Point3D( 2.0f, 1.0f, 2.0f ), hitPolys );
        ASSERT_TRUE( hitPolys.size() == 1U && hitPolys[ 0 ] == 0U );

        /* 6) maxExpandedPolys budget cutoff on long chain */
        CWalkableMesh chain;
        for ( int i = 0; i < 10; ++i )
        {
            const Float32 x0 = static_cast< Float32 >( i * 2 );
            const Float32 x1 = x0 + 2.0f;
            const UInt32 c0 = chain.AddVertex( TFloat32Point3D( x0, 0.0f, 0.0f ) );
            const UInt32 c1 = chain.AddVertex( TFloat32Point3D( x0, 0.0f, 2.0f ) );
            const UInt32 c2 = chain.AddVertex( TFloat32Point3D( x1, 0.0f, 2.0f ) );
            const UInt32 c3 = chain.AddVertex( TFloat32Point3D( x1, 0.0f, 0.0f ) );
            const UInt32 cq[ 4 ] = { c0, c1, c2, c3 };
            chain.AddConvexPolygon( cq, 4U, 1U, 1.0f );
        }
        chain.RebuildAdjacency();
        SWalkableQueryFilter budgetFilter;
        budgetFilter.maxExpandedPolys = 1U;
        budgetFilter.allowPartialPath = false;
        SWalkablePathResult budgetRes;
        ASSERT_FALSE( chain.FindPath( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 19.0f, 0.0f, 1.0f ), budgetRes, budgetFilter ) );
        budgetFilter.allowPartialPath = true;
        ASSERT_TRUE( chain.FindPath( TFloat32Point3D( 1.0f, 0.0f, 1.0f ), TFloat32Point3D( 19.0f, 0.0f, 1.0f ), budgetRes, budgetFilter ) );
        ASSERT_TRUE( budgetRes.isPartial );

        /* 7) Sloped ramp 3D height sampling and waypoint Y elevation */
        CWalkableMesh ramp;
        const UInt32 rv0 = ramp.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 0.0f ) );
        const UInt32 rv1 = ramp.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 4.0f ) );
        const UInt32 rv2 = ramp.AddVertex( TFloat32Point3D( 10.0f, 3.0f, 4.0f ) );
        const UInt32 rv3 = ramp.AddVertex( TFloat32Point3D( 10.0f, 3.0f, 0.0f ) );
        const UInt32 rq[ 4 ] = { rv0, rv1, rv2, rv3 };
        ramp.AddConvexPolygon( rq, 4U, 1U, 1.0f );
        ramp.RebuildAdjacency();
        ASSERT_TRUE( fabs( ramp.SamplePolygonHeight( 0U, 5.0f, 2.0f ) - 1.5f ) < 0.05f );
        SWalkablePathResult rampRes;
        ASSERT_TRUE( ramp.FindPath( TFloat32Point3D( 1.0f, 0.0f, 2.0f ), TFloat32Point3D( 9.0f, 3.0f, 2.0f ), rampRes ) );
        ASSERT_TRUE( rampRes.waypoints.size() >= 2U );
        ASSERT_TRUE( fabs( rampRes.waypoints.front().y - 0.3f ) < 0.05f );
        ASSERT_TRUE( fabs( rampRes.waypoints.back().y - 2.7f ) < 0.05f );

        /* 8) Voxelized auto jump-across bidirectional off-mesh links */
        const TFloat32Point3D gapVerts[ 8 ] = {
            TFloat32Point3D( 0.0f, 0.0f, 0.0f ), TFloat32Point3D( 4.0f, 0.0f, 0.0f ),
            TFloat32Point3D( 4.0f, 0.0f, 4.0f ), TFloat32Point3D( 0.0f, 0.0f, 4.0f ),
            TFloat32Point3D( 5.5f, 0.0f, 0.0f ), TFloat32Point3D( 9.5f, 0.0f, 0.0f ),
            TFloat32Point3D( 9.5f, 0.0f, 4.0f ), TFloat32Point3D( 5.5f, 0.0f, 4.0f )
        };
        const UInt32 gapIdx[ 12 ] = { 0, 2, 1, 0, 3, 2, 4, 6, 5, 4, 7, 6 };
        SWalkableMeshBuildSettings jumpSettings;
        jumpSettings.cellSize = 0.5f;
        jumpSettings.cellHeight = 0.25f;
        jumpSettings.agentRadius = 0.0f;
        jumpSettings.maxClimb = 0.5f;
        jumpSettings.autoJumpAcrossDistance = 2.5f;
        jumpSettings.mergeConvexPolygons = true;
        CWalkableMesh jumpMesh;
        ASSERT_TRUE( jumpMesh.BuildFromGeometryVoxelized( gapVerts, 8U, gapIdx, 12U, jumpSettings ) );
        ASSERT_TRUE( jumpMesh.GetOffMeshLinkCount() >= 1U );
        SWalkablePathResult jumpFwd, jumpRev;
        ASSERT_TRUE( jumpMesh.FindPath( TFloat32Point3D( 1.5f, 0.0f, 2.0f ), TFloat32Point3D( 8.0f, 0.0f, 2.0f ), jumpFwd ) );
        ASSERT_TRUE( jumpMesh.FindPath( TFloat32Point3D( 8.0f, 0.0f, 2.0f ), TFloat32Point3D( 1.5f, 0.0f, 2.0f ), jumpRev ) );
        ASSERT_TRUE( !jumpFwd.usedOffMeshLinkIds.empty() && !jumpRev.usedOffMeshLinkIds.empty() );

        /* 9) Negative / invalid input guards */
        CWalkableMesh emptyMesh;
        ASSERT_FALSE( emptyMesh.BuildFromTriangleSoup( GUCEF_NULL, 0U, GUCEF_NULL, 0U ) );
        const UInt32 badIdx[ 2 ] = { 0U, 1U };
        ASSERT_TRUE( emptyMesh.AddConvexPolygon( badIdx, 2U ) == SWalkablePolygon::InvalidPoly );
        emptyMesh.AddVertex( TFloat32Point3D( 0.0f, 0.0f, 0.0f ) );
        const UInt32 oobIdx[ 3 ] = { 0U, 5U, 9U };
        ASSERT_TRUE( emptyMesh.AddConvexPolygon( oobIdx, 3U ) == SWalkablePolygon::InvalidPoly );
        CORE::CDataNode emptyNode;
        ASSERT_FALSE( emptyMesh.LoadFromDataNode( emptyNode ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pathfinding: CPathGrid2D dynamic circles, ref-counting, cell properties, area costs, 4-way, smoothing, and algorithm edge cases" )
    try
    {
        /* 1) Dynamic circle obstacles, overlapping ref-counting, and ClearDynamicObstacles */
        CPathGrid2D grid;
        ASSERT_TRUE( grid.Initialize( 16U, 16U, 1.0f ) );
        const UInt32 c1 = grid.AddDynamicObstacleCircle( 8.0f, 8.0f, 1.5f );
        const UInt32 c2 = grid.AddDynamicObstacleCircle( 8.0f, 8.0f, 2.0f );
        ASSERT_TRUE( c1 != 0U && c2 != 0U );
        ASSERT_TRUE( grid.GetDynamicObstacleCount() == 2U );
        ASSERT_FALSE( grid.IsCellWalkable( 8, 8 ) );
        ASSERT_TRUE( grid.RemoveDynamicObstacle( c1 ) );
        ASSERT_FALSE( grid.IsCellWalkable( 8, 8 ) ); /* c2 still covers (8,8) */
        ASSERT_TRUE( grid.RemoveDynamicObstacle( c2 ) );
        ASSERT_TRUE( grid.IsCellWalkable( 8, 8 ) );

        grid.AddDynamicObstacleCircle( 4.0f, 4.0f, 1.0f );
        grid.AddDynamicObstacleRect( 10.0f, 10.0f, 12.0f, 12.0f );
        ASSERT_TRUE( grid.GetDynamicObstacleCount() == 2U );
        grid.ClearDynamicObstacles();
        ASSERT_TRUE( grid.GetDynamicObstacleCount() == 0U );
        ASSERT_TRUE( grid.IsCellWalkable( 4, 4 ) && grid.IsCellWalkable( 11, 11 ) );

        /* 2) Cell height, area flags, static blocked, cost, out-of-bounds WorldToCell */
        grid.SetCellHeight( 3, 3, 2.75f );
        ASSERT_TRUE( fabs( grid.GetCellHeight( 3, 3 ) - 2.75f ) < 1e-4f );
        grid.SetCellAreaFlags( 3, 3, ( 1U << 3 ) );
        ASSERT_TRUE( grid.GetCellAreaFlags( 3, 3 ) == ( 1U << 3 ) );
        grid.SetCellCost( 3, 3, 2.5f );
        ASSERT_TRUE( fabs( grid.GetCellCost( 3, 3 ) - 2.5f ) < 1e-4f );
        grid.SetBlocked( 1, 1, true );
        ASSERT_TRUE( grid.IsStaticBlocked( 1, 1 ) );
        grid.SetBlocked( 1, 1, false );
        ASSERT_FALSE( grid.IsStaticBlocked( 1, 1 ) );
        Int32 ox = 0, oz = 0;
        ASSERT_FALSE( grid.WorldToCell( -5.0f, 2.0f, ox, oz ) );
        ASSERT_FALSE( grid.WorldToCell( 20.0f, 2.0f, ox, oz ) );

        /* Verify cell height is preserved in A* output waypoints */
        SPathGridResult hRes;
        ASSERT_TRUE( grid.FindPathAStar( TFloat32Point3D( 3.5f, 0.0f, 3.5f ), TFloat32Point3D( 6.5f, 0.0f, 3.5f ), hRes ) );
        ASSERT_TRUE( !hRes.waypoints.empty() && fabs( hRes.waypoints.front().y - 2.75f ) < 1e-4f );

        /* 3) 4-way Manhattan (allowDiagonal=false), corner-cutting toggle, maxExpansions */
        CPathGrid2D cornerGrid;
        ASSERT_TRUE( cornerGrid.Initialize( 10U, 10U, 1.0f ) );
        SPathGridQuerySettings manhattan;
        manhattan.allowDiagonal = false;
        SPathGridResult mRes;
        ASSERT_TRUE( cornerGrid.FindPathAStar( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 5.5f, 0.0f, 5.5f ), mRes, manhattan ) );
        for ( size_t i = 1U; i < mRes.cells.size(); ++i )
        {
            const Int32 dx = abs( mRes.cells[ i ].x - mRes.cells[ i - 1U ].x );
            const Int32 dz = abs( mRes.cells[ i ].z - mRes.cells[ i - 1U ].z );
            ASSERT_TRUE( dx + dz == 1 );
        }

        /* Corner pinch: (4,5) and (5,4) blocked */
        cornerGrid.SetBlocked( 4, 5, true );
        cornerGrid.SetBlocked( 5, 4, true );
        ASSERT_FALSE( cornerGrid.HasGridLineOfSight( 3, 3, 6, 6 ) );

        SPathGridQuerySettings noCut, yesCut;
        noCut.preventCornerCutting = true;
        yesCut.preventCornerCutting = false;
        SPathGridResult cutResA, cutResB;
        ASSERT_TRUE( cornerGrid.FindPathAStar( TFloat32Point3D( 4.5f, 0.0f, 4.5f ), TFloat32Point3D( 5.5f, 0.0f, 5.5f ), cutResA, noCut ) );
        ASSERT_TRUE( cornerGrid.FindPathAStar( TFloat32Point3D( 4.5f, 0.0f, 4.5f ), TFloat32Point3D( 5.5f, 0.0f, 5.5f ), cutResB, yesCut ) );
        ASSERT_TRUE( cutResB.totalCost < cutResA.totalCost ); /* direct diagonal squeeze vs detour */

        SPathGridQuerySettings budget;
        budget.maxExpansions = 2U;
        ASSERT_FALSE( cornerGrid.FindPathAStar( TFloat32Point3D( 0.5f, 0.0f, 0.5f ), TFloat32Point3D( 9.5f, 0.0f, 9.5f ), mRes, budget ) );

        /* SmoothPath reduces collinear run to endpoints */
        GUCEF::vector< SPathGridCell > rawCells;
        for ( Int32 x = 0; x <= 6; ++x )
            rawCells.push_back( SPathGridCell( x, 0 ) );
        GUCEF::vector< TFloat32Point3D > smoothed;
        cornerGrid.SmoothPath( rawCells, smoothed );
        ASSERT_TRUE( smoothed.size() == 2U );

        /* 4) excludedAreaMask & SetAreaCost override on CPathGrid2D */
        CPathGrid2D areaGrid;
        ASSERT_TRUE( areaGrid.Initialize( 12U, 9U, 1.0f ) );
        for ( Int32 x = 0; x < 12; ++x )
        {
            for ( Int32 z = 0; z < 3; ++z )
                areaGrid.SetCellAreaFlags( x, z, ( 1U << 1 ) ); /* road */
            for ( Int32 z = 3; z < 6; ++z )
                areaGrid.SetCellAreaFlags( x, z, ( 1U << 2 ) ); /* mud */
            for ( Int32 z = 6; z < 9; ++z )
                areaGrid.SetCellAreaFlags( x, z, ( 1U << 0 ) ); /* grass */
        }
        SPathGridQuerySettings costSettings;
        costSettings.SetAreaCost( 1U, 0.5f );
        costSettings.SetAreaCost( 2U, 20.0f );
        SPathGridResult costRes;
        ASSERT_TRUE( areaGrid.FindPathAStar( TFloat32Point3D( 1.5f, 0.0f, 4.5f ), TFloat32Point3D( 10.5f, 0.0f, 4.5f ), costRes, costSettings ) );
        bool usedRoad = false;
        for ( size_t i = 0U; i < costRes.cells.size(); ++i )
        {
            if ( costRes.cells[ i ].z < 3 )
                usedRoad = true;
        }
        ASSERT_TRUE( usedRoad );

        SPathGridQuerySettings exclMud;
        exclMud.excludedAreaMask = ( 1U << 2 );
        ASSERT_TRUE( areaGrid.FindPathAStar( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 10.5f, 0.0f, 7.5f ), costRes, exclMud ) == false );

        /* 5) JPS automatic fallback cases: non-uniform cost, 4-way, partial path, minClearanceCells */
        CPathGrid2D algGrid;
        ASSERT_TRUE( algGrid.Initialize( 16U, 16U, 1.0f ) );
        algGrid.SetCellCost( 5, 5, 3.0f );
        SPathGridResult algRes;
        ASSERT_TRUE( algGrid.FindPathJps( TFloat32Point3D( 1.5f, 0.0f, 5.5f ), TFloat32Point3D( 12.5f, 0.0f, 5.5f ), algRes ) );
        ASSERT_TRUE( algRes.found );

        SPathGridQuerySettings fourWay;
        fourWay.allowDiagonal = false;
        ASSERT_TRUE( algGrid.FindPathJps( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 8.5f, 0.0f, 8.5f ), algRes, fourWay ) );
        ASSERT_TRUE( algRes.found );

        for ( Int32 x = 11; x <= 13; ++x )
            for ( Int32 z = 11; z <= 13; ++z )
                if ( !( x == 12 && z == 12 ) )
                    algGrid.SetBlocked( x, z, true );
        SPathGridQuerySettings partialSet;
        partialSet.allowPartialPath = true;
        ASSERT_TRUE( algGrid.FindPathJps( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 12.5f, 0.0f, 12.5f ), algRes, partialSet ) );
        ASSERT_TRUE( algRes.found && algRes.isPartial );

        algGrid.ComputeClearanceField();
        SPathGridQuerySettings clearSet;
        clearSet.minClearanceCells = 2U;
        ASSERT_TRUE( algGrid.FindPathJps( TFloat32Point3D( 3.5f, 0.0f, 3.5f ), TFloat32Point3D( 8.5f, 0.0f, 3.5f ), algRes, clearSet ) );
        ASSERT_TRUE( algRes.found );

        /* 6) Theta* partial path, non-uniform cost, 4-way */
        ASSERT_TRUE( algGrid.FindPathThetaStar( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 12.5f, 0.0f, 12.5f ), algRes, partialSet ) );
        ASSERT_TRUE( algRes.found && algRes.isPartial );
        ASSERT_TRUE( algGrid.FindPathThetaStar( TFloat32Point3D( 1.5f, 0.0f, 5.5f ), TFloat32Point3D( 9.5f, 0.0f, 5.5f ), algRes ) );
        ASSERT_TRUE( algRes.found );
        ASSERT_TRUE( algGrid.FindPathThetaStar( TFloat32Point3D( 1.5f, 0.0f, 1.5f ), TFloat32Point3D( 8.5f, 0.0f, 8.5f ), algRes, fourWay ) );
        ASSERT_TRUE( algRes.found );

        /* 7) HPA* same-cluster, unreachable goal, and excludedAreaMask/clearance fallback */
        algGrid.ConfigureHierarchy( 8U );
        algGrid.RebuildHierarchy();
        ASSERT_TRUE( algGrid.FindPathHierarchical( TFloat32Point3D( 2.5f, 0.0f, 2.5f ), TFloat32Point3D( 5.5f, 0.0f, 5.5f ), algRes ) );
        ASSERT_TRUE( algRes.found );
        ASSERT_FALSE( algGrid.FindPathHierarchical( TFloat32Point3D( 2.5f, 0.0f, 2.5f ), TFloat32Point3D( 12.5f, 0.0f, 12.5f ), algRes ) );
        ASSERT_TRUE( algGrid.FindPathHierarchical( TFloat32Point3D( 3.5f, 0.0f, 3.5f ), TFloat32Point3D( 8.5f, 0.0f, 3.5f ), algRes, clearSet ) );
        ASSERT_TRUE( algRes.found );

        algGrid.Clear();
        ASSERT_TRUE( algGrid.GetWidth() == 0U && algGrid.GetHeight() == 0U );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
