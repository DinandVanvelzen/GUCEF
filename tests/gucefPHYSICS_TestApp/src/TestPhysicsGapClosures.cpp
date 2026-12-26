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

#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestPhysicsGapClosures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWaveP16TestHelper
{
    public:

    static bool NearAbs( Float64 a, Float64 b, Float64 tol )
    {
        return fabs( a - b ) <= tol;
    }

    static void AppendBox(
        GUCEF::vector< SDecomposerVec3 >& verts,
        GUCEF::vector< UInt32 >& indices,
        Float64 minX, Float64 minY, Float64 minZ,
        Float64 maxX, Float64 maxY, Float64 maxZ )
    {
        const UInt32 base = static_cast< UInt32 >( verts.size() );
        verts.push_back( SDecomposerVec3( minX, minY, minZ ) ); /* 0 */
        verts.push_back( SDecomposerVec3( maxX, minY, minZ ) ); /* 1 */
        verts.push_back( SDecomposerVec3( maxX, maxY, minZ ) ); /* 2 */
        verts.push_back( SDecomposerVec3( minX, maxY, minZ ) ); /* 3 */
        verts.push_back( SDecomposerVec3( minX, minY, maxZ ) ); /* 4 */
        verts.push_back( SDecomposerVec3( maxX, minY, maxZ ) ); /* 5 */
        verts.push_back( SDecomposerVec3( maxX, maxY, maxZ ) ); /* 6 */
        verts.push_back( SDecomposerVec3( minX, maxY, maxZ ) ); /* 7 */

        /* Outward CCW winding */
        const UInt32 tris[ 36 ] =
        {
            0, 2, 1,  0, 3, 2, /* -Z */
            4, 5, 6,  4, 6, 7, /* +Z */
            0, 4, 7,  0, 7, 3, /* -X */
            1, 2, 6,  1, 6, 5, /* +X */
            0, 1, 5,  0, 5, 4, /* -Y */
            3, 7, 6,  3, 6, 2  /* +Y */
        };
        for ( UInt32 i = 0U; i < 36U; ++i )
            indices.push_back( base + tris[ i ] );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPhysicsGapClosuresTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "PhysicsGapClosures" );

    GUCEF_TESTFW_TESTCASE( "HairGroomSimulationAndCollisions" )
        try
        {
            CPhysicsHairGroom groom;
            SHairGroomConfig cfg;
            cfg.gravity = SHairVec3( 0.0, -9.81, 0.0 );
            cfg.wind = SHairVec3( 4.0, 0.0, 0.0 );
            cfg.windTurbulence = 0.5;
            cfg.solverIterations = 10U;
            cfg.maxStretchRatio = 1.05;
            cfg.rootPinStiffness = 1.0;
            groom.SetConfig( cfg );

            SHairStrandDesc strandA;
            for ( UInt32 i = 0U; i < 6U; ++i )
                strandA.restPositions.push_back( SHairVec3( 0.0, 1.0 - 0.1 * static_cast< Float64 >( i ), 0.0 ) );
            strandA.rootToTipStiffnessRoot = 1.0;
            strandA.rootToTipStiffnessTip = 0.3;
            strandA.dampingRoot = 0.08;
            strandA.dampingTip = 0.02;
            const UInt32 gA = groom.AddGuideStrand( strandA );

            SHairStrandDesc strandB = strandA;
            strandB.restPositions.clear();
            for ( UInt32 i = 0U; i < 6U; ++i )
                strandB.restPositions.push_back( SHairVec3( 0.0, 1.0 - 0.1 * static_cast< Float64 >( i ), 0.3 ) );
            strandB.clumpWeight = 0.35;
            strandB.clumpGuideIndex = gA;
            const UInt32 gB = groom.AddGuideStrand( strandB );

            SHairChildStrandBind child;
            child.guideA = gA;
            child.guideB = gB;
            child.weightA = 0.5;
            child.offsetZ = 0.01;
            const UInt32 cIdx = groom.AddChildStrand( child );

            /* Sphere-like capsule placed directly in the hair's wind path */
            SHairCapsuleCollider cap;
            cap.a = SHairVec3( 0.25, 0.55, -0.5 );
            cap.b = SHairVec3( 0.25, 0.55,  0.5 );
            cap.radius = 0.18;
            groom.AddCapsuleCollider( cap );

            for ( UInt32 step = 0U; step < 60U; ++step )
                groom.Step( 1.0 / 60.0 );

            /* Root remains pinned, tip deflects in +X under wind */
            const SHairVec3 rootPos = groom.GetGuideParticlePosition( gA, 0U );
            const SHairVec3 tipPos = groom.GetGuideParticlePosition( gA, 5U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( rootPos.x, 0.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( rootPos.y, 1.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( tipPos.x > 0.02 );
            GUCEF_TESTFW_ASSERT_TRUE( groom.GetMaxStretchError() <= 0.1 );

            /* Clumping brings strand B closer to strand A at tips */
            const SHairVec3 tipB = groom.GetGuideParticlePosition( gB, 5U );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( tipB.z - tipPos.z ) < 0.30 );

            /* Capsule pushout keeps all particles outside capsule radius */
            for ( UInt32 p = 0U; p < 6U; ++p )
            {
                const SHairVec3 pt = groom.GetGuideParticlePosition( gA, p );
                const Float64 dx = pt.x - 0.25;
                const Float64 dy = pt.y - 0.55;
                const Float64 radial = sqrt( dx * dx + dy * dy );
                GUCEF_TESTFW_ASSERT_TRUE( radial >= cap.radius - 1.0e-3 );
            }

            /* Child strand evaluates cleanly with matching particle count */
            GUCEF::vector< SHairVec3 > childPos;
            groom.EvaluateChildStrand( cIdx, childPos );
            GUCEF_TESTFW_ASSERT_TRUE( childPos.size() == 6U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( childPos[ 0 ].z, 0.16, 1.0e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( groom.GetSimTime() > 0.99 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GridFluidAndShallowWaterRipples" )
        try
        {
            /* 1) Eulerian 2D slice (ny == 1) grid fluid with buoyancy & pressure projection */
            CPhysicsGridFluid fluid;
            SGridFluidConfig fcfg;
            fcfg.nx = 16U;
            fcfg.ny = 1U;
            fcfg.nz = 16U;
            fcfg.cellSize = 1.0;
            fcfg.buoyancyAlpha = 0.0;
            fcfg.buoyancyBeta = 1.5;
            fcfg.ambientTemperature = 0.0;
            fcfg.vorticityStrength = 0.2;
            fcfg.velocityDamping = 0.0;
            fcfg.densityDamping = 0.0;
            fcfg.temperatureDamping = 0.0;
            fcfg.pressureIterations = 30U;
            fcfg.useGaussSeidel = true;
            fcfg.closedBounds = true;
            GUCEF_TESTFW_ASSERT_TRUE( fluid.Initialize( fcfg ) );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.GetCellCount() == 256U );

            /* Seed a smooth 3x3 buoyant smoke & heat puff centered at (8, 0, 3) */
            for ( UInt32 dz = 2U; dz <= 4U; ++dz )
            {
                for ( UInt32 dx = 7U; dx <= 9U; ++dx )
                {
                    fluid.AddDensity( dx, 0U, dz, 2.0 );
                    fluid.AddTemperature( dx, 0U, dz, 20.0 );
                }
            }
            const Float64 initialDensity = fluid.ComputeTotalDensity();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( initialDensity, 18.0, 1.0e-9 ) );

            for ( UInt32 step = 0U; step < 12U; ++step )
                fluid.Step( 0.05 );

            /* Buoyant plume rises in +Z and projection keeps divergence small */
            Float64 densityAbove = 0.0;
            Float64 weightedZ = 0.0;
            Float64 totalD = 0.0;
            for ( UInt32 z = 0U; z < 16U; ++z )
            {
                for ( UInt32 x = 0U; x < 16U; ++x )
                {
                    const Float64 d = fluid.GetDensity( x, 0U, z );
                    totalD += d;
                    weightedZ += d * static_cast< Float64 >( z );
                    if ( z > 4U )
                        densityAbove += d;
                }
            }
            const Float64 comZ = ( totalD > 0.0 ) ? ( weightedZ / totalD ) : 0.0;
            GUCEF_TESTFW_ASSERT_TRUE( totalD > 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.ComputeMaxDivergence() < 5.0 );
            GUCEF_TESTFW_ASSERT_TRUE( densityAbove > 0.0 && comZ > 3.0 );

            /* 2) 2D shallow water heightfield wave propagation & CFL safety */
            CPhysicsShallowWater water;
            SShallowWaterConfig wcfg;
            wcfg.nx = 32U;
            wcfg.nz = 32U;
            wcfg.cellSize = 0.5;
            wcfg.waveSpeed = 4.0;
            wcfg.damping = 0.01;
            wcfg.maxCfl = 0.5;
            wcfg.boundaryMode = SHALLOWWATER_BOUNDARY_OPEN;
            GUCEF_TESTFW_ASSERT_TRUE( water.Initialize( wcfg ) );

            water.StampWake( 8.0, 8.0, 1.5, 0.5 );
            const Float64 e0 = water.ComputeTotalEnergy();
            GUCEF_TESTFW_ASSERT_TRUE( e0 > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( water.SampleHeight( 8.0, 8.0 ) > 0.1 );

            for ( UInt32 step = 0U; step < 25U; ++step )
                water.Step( 0.1 ); /* Intentionally large dt to exercise CFL substepping */

            /* Ripple spreads outward and remains bounded/finite */
            GUCEF_TESTFW_ASSERT_TRUE( water.GetMaxAbsHeight() < 5.0 );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( water.SampleHeight( 10.0, 8.0 ) ) > 1.0e-4 );
            Float64 nx = 0.0, ny = 0.0, nz = 0.0;
            water.SampleNormal( 8.5, 8.0, nx, ny, nz );
            const Float64 nLen = sqrt( nx * nx + ny * ny + nz * nz );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( nLen, 1.0, 1.0e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( ny > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CharacterController2DCCDAndComposite" )
        try
        {
            /* 1) CPhysicsSweep2D exact TOI checks */
            const SSweepHit2D ccHit = CPhysicsSweep2D::SweepCircleVsCircle(
                SPhysicsVec2( 0.0, 0.0 ), 1.0, SPhysicsVec2( 10.0, 0.0 ),
                SPhysicsVec2( 6.0, 0.0 ), 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( ccHit.hit );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( ccHit.toi, 0.4, 1.0e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( ccHit.normal.x, -1.0, 1.0e-6 ) );

            const SSweepHit2D cbHit = CPhysicsSweep2D::SweepCircleVsAABB(
                SPhysicsVec2( 0.0, 0.5 ), 0.5, SPhysicsVec2( 5.0, 0.0 ),
                SPhysicsAABB2D( 3.0, 0.0, 5.0, 2.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( cbHit.hit );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( cbHit.toi, 0.5, 1.0e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( cbHit.normal.x, -1.0, 1.0e-6 ) );

            const SSweepHit2D bbHit = CPhysicsSweep2D::SweepAABBVsAABB(
                SPhysicsAABB2D( 0.0, 0.0, 1.0, 1.0 ), SPhysicsVec2( 0.0, -4.0 ),
                SPhysicsAABB2D( -1.0, -3.0, 2.0, -2.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( bbHit.hit );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( bbHit.toi, 0.5, 1.0e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( bbHit.normal.y, 1.0, 1.0e-6 ) );

            /* 2) CCharacterController2D ground, moving platform carry, and step-up */
            CCharacterController2D kcc;
            SCharacterController2DConfig kcfg;
            kcfg.halfWidth = 0.4;
            kcfg.halfHeight = 0.8;
            kcfg.stepUpHeight = 0.4;
            kcfg.snapDownDistance = 0.25;
            kcfg.maxSlopeAngleDeg = 45.0;
            kcc.SetConfig( kcfg );
            kcc.AddStaticAABB( SPhysicsAABB2D( -10.0, -1.0, 20.0, 0.0 ) );
            kcc.AddStaticAABB( SPhysicsAABB2D( 2.0, 0.0, 4.0, 0.3 ) ); /* 0.3m step <= stepUpHeight */
            kcc.SetPosition( SPhysicsVec2( 1.0, 0.8 ) );

            for ( UInt32 i = 0U; i < 30U; ++i )
                kcc.MoveAndSlide( SPhysicsVec2( 3.0, -1.0 ), 1.0 / 60.0 );

            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().onGround );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().position.x > 2.0 );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().position.y >= 1.05 );

            /* Moving platform carry */
            kcc.Reset();
            kcc.ClearObstacles();
            kcc.ClearMovingPlatforms();
            kcc.SetConfig( kcfg );
            kcc.AddMovingPlatform( SMovingPlatform2D( 7U, SPhysicsAABB2D( -2.0, -0.5, 2.0, 0.0 ), SPhysicsVec2( 0.25, 0.0 ) ) );
            kcc.SetPosition( SPhysicsVec2( 0.0, 0.8 ) );
            /* Frame 1 lands on platform 7; frame 2 verifies carry displacement */
            kcc.MoveAndSlide( SPhysicsVec2( 0.0, -0.5 ), 1.0 / 60.0 );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().onGround );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().groundPlatformId == 7U );
            kcc.MoveAndSlide( SPhysicsVec2( 0.0, -0.5 ), 1.0 / 60.0 );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().onGround );
            GUCEF_TESTFW_ASSERT_TRUE( kcc.GetState().groundPlatformId == 7U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( kcc.GetState().position.x, 0.25, 0.02 ) );

            /* 3) CPhysicsCompositeCollider2D greedy tilemap merge + boundary extraction */
            GUCEF::vector< UInt8 > grid( 16U, 0U );
            /* 2x3 solid block + 1x1 attached tab = 7 cells -> merges into 2 boxes */
            grid[ 0 ] = 1U; grid[ 1 ] = 1U; grid[ 2 ] = 1U;
            grid[ 4 ] = 1U; grid[ 5 ] = 1U; grid[ 6 ] = 1U;
            grid[ 8 ] = 1U;
            SCompositeCollider2DResult comp;
            CPhysicsCompositeCollider2D::BuildFromTileGrid( 4U, 4U, 1.0, grid, comp );
            GUCEF_TESTFW_ASSERT_TRUE( comp.occupiedCellCount == 7U );
            GUCEF_TESTFW_ASSERT_TRUE( comp.boxes.size() == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( comp.boundarySegments.size() == 6U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ConvexDecompositionVHACD" )
        try
        {
            /* Build closed L-shaped 3D mesh from two joined boxes (total volume = 2.0 + 1.0 = 3.0) */
            GUCEF::vector< SDecomposerVec3 > verts;
            GUCEF::vector< UInt32 > indices;
            CWaveP16TestHelper::AppendBox( verts, indices, 0.0, 0.0, 0.0, 2.0, 1.0, 1.0 );
            CWaveP16TestHelper::AppendBox( verts, indices, 0.0, 1.0, 0.0, 1.0, 2.0, 1.0 );

            const Float64 meshVol = CPhysicsConvexDecomposer::ComputeMeshVolume( verts, indices );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( meshVol, 3.0, 1.0e-5 ) );

            SConvexHullPart singleHull;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsConvexDecomposer::ComputeConvexHull( verts, singleHull, 64U ) );
            GUCEF_TESTFW_ASSERT_TRUE( singleHull.volume > 3.4 ); /* Wedge fills the L-corner */
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsConvexDecomposer::ComputeConcavity( meshVol, singleHull.volume ) > 0.1 );

            SConvexDecomposerConfig dcfg;
            dcfg.maxHulls = 8U;
            dcfg.maxVerticesPerHull = 32U;
            dcfg.concavityThreshold = 0.02;
            dcfg.maxRecursionDepth = 4U;
            dcfg.minVolume = 0.01;
            GUCEF::vector< SConvexHullPart > hulls;
            SConvexDecomposerStats stats;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsConvexDecomposer::Decompose( verts, indices, dcfg, hulls, &stats ) );
            GUCEF_TESTFW_ASSERT_TRUE( hulls.size() >= 2U );
            GUCEF_TESTFW_ASSERT_TRUE( hulls.size() <= dcfg.maxHulls );
            GUCEF_TESTFW_ASSERT_TRUE( stats.totalHullVolume < singleHull.volume - 0.1 );
            for ( size_t i = 0U; i < hulls.size(); ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( hulls[ i ].vertices.size() <= dcfg.maxVerticesPerHull );
                GUCEF_TESTFW_ASSERT_TRUE( hulls[ i ].indices.size() >= 12U );
                GUCEF_TESTFW_ASSERT_TRUE( hulls[ i ].volume > 0.0 );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DeformableTerrainTerramechanics" )
        try
        {
            CPhysicsDeformableTerrain terrain;
            SDeformableTerrainConfig tcfg;
            tcfg.nx = 64U;
            tcfg.nz = 64U;
            tcfg.cellSize = 0.25;
            tcfg.tileSizeCells = 8U;
            tcfg.initialHeight = 0.0;
            tcfg.soil.kc = 13700.0;
            tcfg.soil.kphi = 814000.0;
            tcfg.soil.n = 1.0;
            tcfg.soil.elastoplasticRecovery = 0.2;
            tcfg.soil.bermRatio = 1.0;
            tcfg.soil.maxSinkage = 0.4;
            GUCEF_TESTFW_ASSERT_TRUE( terrain.Initialize( tcfg ) );

            /* Analytic Bekker-Wong check: p = (kc/b + kphi) * z^n */
            const Float64 b = 0.25;
            const Float64 p = 50000.0;
            const Float64 expectedZ = p / ( tcfg.soil.kc / b + tcfg.soil.kphi );
            const Float64 gotZ = CPhysicsDeformableTerrain::ComputeBekkerWongSinkage( p, b, tcfg.soil );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( gotZ, expectedZ, 1.0e-9 ) );

            /* Wheel rut imprint produces depression, volume-conserving lateral berm, and dirty tiles */
            const SWheelImprintResult rut = terrain.ImprintWheelRut( 8.0, 8.0, 0.45, 0.25, 6500.0, 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( rut.sinkage > 0.01 );
            GUCEF_TESTFW_ASSERT_TRUE( rut.rutDepth > 0.01 );
            GUCEF_TESTFW_ASSERT_TRUE( rut.displacedVolume > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( rut.bermVolumeAdded > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( terrain.SampleHeight( 8.0, 8.0 ) < 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( terrain.GetDirtyTileCount() > 0U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( terrain.ComputeNetVolumeDelta(), 0.0, 1.0e-3 ) );

            terrain.RecomputeDirtyNormals();
            Float64 nx = 0.0, ny = 0.0, nz = 0.0;
            terrain.SampleNormal( 8.0, 8.0, nx, ny, nz );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( sqrt( nx * nx + ny * ny + nz * nz ), 1.0, 1.0e-6 ) );

            terrain.ClearDirtyTiles();
            GUCEF_TESTFW_ASSERT_TRUE( terrain.GetDirtyTileCount() == 0U );

            const Float64 craterVol = terrain.StampCrater( 12.0, 12.0, 1.0, 0.25, 1.0 );
            GUCEF_TESTFW_ASSERT_TRUE( craterVol > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( terrain.SampleHeight( 12.0, 12.0 ) < -0.1 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( terrain.ComputeNetVolumeDelta(), 0.0, 1.0e-2 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContactAudioEmitterEvents" )
        try
        {
            CPhysicsContactAudioEmitter emitter;
            SContactAudioEmitterConfig acfg;
            acfg.impactImpulseThreshold = 1.0;
            acfg.impactImpulseSaturation = 20.0;
            acfg.impactCooldownSeconds = 0.10;
            acfg.slideSpeedThreshold = 0.2;
            acfg.slideSpeedSaturation = 4.0;
            acfg.rollAngularSpeedThreshold = 0.5;
            acfg.rollAngularSpeedSaturation = 10.0;
            acfg.slideEndGraceSeconds = 0.05;
            emitter.SetConfig( acfg );

            GUCEF::vector< SContactAudioSnapshot > snaps;
            GUCEF::vector< SContactAudioEvent > events;

            /* Frame 1: impact + slide start + roll update */
            SContactAudioSnapshot s1;
            s1.bodyIdA = 20U; s1.bodyIdB = 5U; /* Reversed order tests canonicalization */
            s1.materialIdA = 2U; s1.materialIdB = 7U;
            s1.normalImpulse = 10.0;
            s1.tangentialSpeed = 2.0;
            s1.angularSpeed = 5.0;
            s1.contactArea = 0.05;
            snaps.push_back( s1 );
            emitter.ProcessFrame( 0.0, snaps, events );

            bool sawImpact = false, sawSlideStart = false, sawRoll = false;
            for ( size_t i = 0U; i < events.size(); ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( events[ i ].bodyIdA == 5U && events[ i ].bodyIdB == 20U );
                GUCEF_TESTFW_ASSERT_TRUE( events[ i ].intensity01 >= 0.0 && events[ i ].intensity01 <= 1.0 );
                if ( events[ i ].type == CONTACT_AUDIO_IMPACT ) sawImpact = true;
                if ( events[ i ].type == CONTACT_AUDIO_SLIDE_START ) sawSlideStart = true;
                if ( events[ i ].type == CONTACT_AUDIO_ROLL_UPDATE ) sawRoll = true;
            }
            GUCEF_TESTFW_ASSERT_TRUE( sawImpact && sawSlideStart && sawRoll );

            /* Frame 2 (within cooldown): no duplicate impact, emits SLIDE_UPDATE */
            emitter.ProcessFrame( 0.04, snaps, events );
            bool sawImpact2 = false, sawSlideUpdate = false;
            for ( size_t i = 0U; i < events.size(); ++i )
            {
                if ( events[ i ].type == CONTACT_AUDIO_IMPACT ) sawImpact2 = true;
                if ( events[ i ].type == CONTACT_AUDIO_SLIDE_UPDATE ) sawSlideUpdate = true;
            }
            GUCEF_TESTFW_ASSERT_TRUE( !sawImpact2 && sawSlideUpdate );

            /* Frame 3 (contact gone past grace period): emits SLIDE_END */
            snaps.clear();
            emitter.ProcessFrame( 0.25, snaps, events );
            bool sawSlideEnd = false;
            for ( size_t i = 0U; i < events.size(); ++i )
            {
                if ( events[ i ].type == CONTACT_AUDIO_SLIDE_END ) sawSlideEnd = true;
            }
            GUCEF_TESTFW_ASSERT_TRUE( sawSlideEnd );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodStreamingOriginRebaseAndDebuggerSession" )
        try
        {
            /* 1) LOD hysteresis, streaming cells, and Float64->Float32 origin rebase */
            CPhysicsLodAndStreamingManager mgr;
            SPhysicsLodThresholds thr;
            thr.fullMaxDist = 50.0;
            thr.reducedMaxDist = 150.0;
            thr.kinematicMaxDist = 400.0;
            thr.hysteresis = 5.0;
            mgr.SetLodThresholds( thr );
            mgr.SetStreamingCellSize( 100.0 );
            mgr.SetStreamingRadiusCells( 1 ); /* 3x3x3 = 27 cells */
            mgr.SetOriginRebaseThreshold( 1000.0 );

            const SPhysicsLodVec3d obs( 0.0, 0.0, 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.EvaluateBodyLod( 1U, SPhysicsLodVec3d( 48.0, 0.0, 0.0 ), obs ) == PHYSICS_LOD_FULL );
            /* Inside hysteresis band (52 <= 50 + 5): stays FULL */
            GUCEF_TESTFW_ASSERT_TRUE( mgr.EvaluateBodyLod( 1U, SPhysicsLodVec3d( 52.0, 0.0, 0.0 ), obs ) == PHYSICS_LOD_FULL );
            /* Past hysteresis band (56 > 55): drops to REDUCED */
            GUCEF_TESTFW_ASSERT_TRUE( mgr.EvaluateBodyLod( 1U, SPhysicsLodVec3d( 56.0, 0.0, 0.0 ), obs ) == PHYSICS_LOD_REDUCED );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.EvaluateBodyLod( 2U, SPhysicsLodVec3d( 500.0, 0.0, 0.0 ), obs ) == PHYSICS_LOD_FROZEN );

            GUCEF::vector< SPhysicsStreamingCellEvent > cellEvents;
            mgr.UpdateStreamingCells( SPhysicsLodVec3d( 0.0, 0.0, 0.0 ), cellEvents );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetActiveCellCount() == 27U );
            GUCEF_TESTFW_ASSERT_TRUE( cellEvents.size() == 27U );
            mgr.UpdateStreamingCells( SPhysicsLodVec3d( 150.0, 0.0, 0.0 ), cellEvents );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.GetActiveCellCount() == 27U );
            GUCEF_TESTFW_ASSERT_TRUE( cellEvents.size() == 18U ); /* 9 unloaded + 9 loaded */

            SPhysicsOriginRebaseEvent rebase;
            const SPhysicsLodVec3d farPos( 1.0e7, 0.0, 2.0e7 );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.UpdateFloatingOrigin( farPos, rebase ) );
            const SPhysicsLodVec3f local = mgr.WorldToLocalF32( SPhysicsLodVec3d( 1.0e7 + 1.25, 0.5, 2.0e7 - 2.5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( local.x, 1.25, 1.0e-5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( local.y, 0.50, 1.0e-5 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( local.z, -2.50, 1.0e-5 ) );
            const SPhysicsLodVec3d backWorld = mgr.LocalF32ToWorld( local );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( backWorld.x, 1.0e7 + 1.25, 1.0e-4 ) );

            /* 2) Visual debugger session over CPhysicsFrameRecorder binary stream */
            CPhysicsFrameRecorder recorder;
            CORE::CDynamicBuffer traceBuf;
            for ( UInt32 f = 0U; f < 3U; ++f )
            {
                SPhysicsTraceFrame frame;
                frame.m_stepIndex = f;
                frame.m_simTime = static_cast< Float64 >( f ) * ( 1.0 / 60.0 );
                frame.m_dt = 1.0f / 60.0f;

                SPhysicsTraceBodyEntry b0;
                b0.m_bodyIndex = 1U;
                b0.m_shapeId = 100ULL;
                b0.m_pos[ 0 ] = static_cast< Float32 >( f ) * 0.5f;
                b0.m_sleeping = ( f == 2U );
                frame.m_bodies.push_back( b0 );

                SPhysicsTraceBodyEntry b1;
                b1.m_bodyIndex = 2U;
                b1.m_shapeId = 100ULL;
                frame.m_bodies.push_back( b1 );

                SPhysicsTraceContactEntry c0;
                c0.m_bodyA = 1U;
                c0.m_bodyB = 2U;
                c0.m_normalImpulse = static_cast< Float32 >( f + 1U ) * 3.0f;
                frame.m_contacts.push_back( c0 );

                GUCEF_TESTFW_ASSERT_TRUE( recorder.WriteFrame( frame, traceBuf ) );
            }

            CPhysicsVisualDebuggerSession session;
            GUCEF_TESTFW_ASSERT_TRUE( session.LoadFromBuffer( traceBuf ) );
            GUCEF_TESTFW_ASSERT_TRUE( session.GetFrameCount() == 3U );
            GUCEF_TESTFW_ASSERT_TRUE( session.SeekFrame( 0U ) );
            GUCEF_TESTFW_ASSERT_TRUE( session.StepForward() );
            GUCEF_TESTFW_ASSERT_TRUE( session.GetCurrentFrameIndex() == 1U );
            session.Play();
            GUCEF_TESTFW_ASSERT_TRUE( session.IsPlaying() );
            session.AdvancePlayback( 1.0 / 60.0 );
            GUCEF_TESTFW_ASSERT_TRUE( session.GetCurrentFrameIndex() == 2U );
            session.Pause();
            GUCEF_TESTFW_ASSERT_TRUE( !session.IsPlaying() );

            SDebuggerFilter filt;
            filt.filterByBody = true;
            filt.bodyIndex = 1U;
            SPhysicsTraceFrame filtered;
            GUCEF_TESTFW_ASSERT_TRUE( session.GetFilteredCurrentFrame( filt, filtered ) );
            GUCEF_TESTFW_ASSERT_TRUE( filtered.m_bodies.size() == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( filtered.m_bodies[ 0 ].m_bodyIndex == 1U );

            SDebuggerFrameDiff diff;
            GUCEF_TESTFW_ASSERT_TRUE( session.DiffFrames( 0U, 2U, diff ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( diff.maxBodyDisplacement, 1.0, 1.0e-5 ) );

            SDebuggerTimelineStats stats;
            session.ComputeStats( stats );
            GUCEF_TESTFW_ASSERT_TRUE( stats.frameCount == 3U );
            GUCEF_TESTFW_ASSERT_TRUE( stats.totalContacts == 3U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP16TestHelper::NearAbs( stats.peakNormalImpulse, 9.0, 1.0e-5 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WaveP16ComputeBatchKernelsBitExact" )
        try
        {
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();
            Int32 ownerToken = 0;
            CPhysicsBatchKernels::RegisterBuiltInKernels( dispatcher, &ownerToken );

            /* 1) PHYSICS.HairStrandStep.F64 (349) */
            const UInt32 strands = 16U;
            const UInt32 pps = 6U;
            const UInt32 totalP = strands * pps;
            const UInt32 segs = pps - 1U;
            GUCEF::vector< Float64 > posRef( totalP * 3U, 0.0 ), prevRef( totalP * 3U, 0.0 );
            GUCEF::vector< Float64 > restLen( strands * segs, 0.1 );
            for ( UInt32 s = 0U; s < strands; ++s )
            {
                for ( UInt32 p = 0U; p < pps; ++p )
                {
                    const size_t idx = ( static_cast< size_t >( s ) * pps + p ) * 3U;
                    posRef[ idx ] = static_cast< Float64 >( s ) * 0.1;
                    posRef[ idx + 1U ] = 1.0 - static_cast< Float64 >( p ) * 0.1;
                    prevRef[ idx ] = posRef[ idx ];
                    prevRef[ idx + 1U ] = posRef[ idx + 1U ];
                }
            }
            GUCEF::vector< Float64 > posDisp = posRef;
            GUCEF::vector< Float64 > prevDisp = prevRef;
            SPhysicsHairStrandStepF64Args hArgs;
            hArgs.pos = &posRef[ 0 ]; hArgs.prevPos = &prevRef[ 0 ]; hArgs.restLen = &restLen[ 0 ];
            hArgs.gravityX = 0.0; hArgs.gravityY = -9.81; hArgs.gravityZ = 0.0;
            hArgs.windX = 3.0; hArgs.windY = 0.0; hArgs.windZ = 0.5;
            hArgs.damping = 0.05; hArgs.dt = 1.0 / 60.0;
            hArgs.particlesPerStrand = pps; hArgs.solverIterations = 6U; hArgs.count = strands;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::HairStrandStepF64Scalar( GUCEF_NULL, hArgs ) );
            hArgs.pos = &posDisp[ 0 ]; hArgs.prevPos = &prevDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64 ),
                hArgs, strands, 0U, hArgs.pos, hArgs.prevPos ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &posRef[ 0 ], &posDisp[ 0 ], posRef.size() * sizeof( Float64 ) ) );

            /* 2) PHYSICS.ShallowWaterStep.F64 (350) */
            const UInt32 nx = 16U, nz = 16U, cells = nx * nz;
            GUCEF::vector< Float64 > hPrev( cells, 0.0 ), hCurr( cells, 0.0 ), hRef( cells, 0.0 ), hDisp( cells, 0.0 );
            hPrev[ 8U * nx + 8U ] = 1.0; /* Zero initial velocity bump release */
            hCurr[ 8U * nx + 8U ] = 1.0;
            SPhysicsShallowWaterStepF64Args swArgs;
            swArgs.hPrev = &hPrev[ 0 ]; swArgs.hCurr = &hCurr[ 0 ]; swArgs.hNext = &hRef[ 0 ];
            swArgs.cflSq = 0.2; swArgs.dampingFactor = 0.99;
            swArgs.nx = nx; swArgs.nz = nz; swArgs.cellBegin = 0U; swArgs.count = cells;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::ShallowWaterStepF64Scalar( GUCEF_NULL, swArgs ) );
            swArgs.hNext = &hDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64 ),
                swArgs, cells, 0U, swArgs.hCurr, swArgs.hNext ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &hRef[ 0 ], &hDisp[ 0 ], cells * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( hRef[ 8U * nx + 8U ] < 1.0 && hRef[ 8U * nx + 9U ] > 0.0 );

            /* 3) PHYSICS.TerrainImprint.F64 (351) */
            const UInt32 n = 32U;
            GUCEF::vector< Float64 > press( n, 50000.0 ), width( n, 0.25 );
            GUCEF::vector< Float64 > zRef( n, 0.0 ), zDisp( n, 0.0 ), rRef( n, 0.0 ), rDisp( n, 0.0 );
            SPhysicsTerrainImprintF64Args tiArgs;
            tiArgs.contactPressure = &press[ 0 ]; tiArgs.tireWidthB = &width[ 0 ];
            tiArgs.outSinkage = &zRef[ 0 ]; tiArgs.outRutDepth = &rRef[ 0 ];
            tiArgs.kc = 13700.0; tiArgs.kphi = 814000.0; tiArgs.n = 1.0;
            tiArgs.elastoplasticRecovery = 0.2; tiArgs.maxSinkage = 0.5; tiArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::TerrainImprintF64Scalar( GUCEF_NULL, tiArgs ) );
            tiArgs.outSinkage = &zDisp[ 0 ]; tiArgs.outRutDepth = &rDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64 ),
                tiArgs, n, 0U, tiArgs.contactPressure, tiArgs.outSinkage ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &zRef[ 0 ], &zDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &rRef[ 0 ], &rDisp[ 0 ], n * sizeof( Float64 ) ) );

            /* 4) PHYSICS.PhysicsLodEval.F64 (352) */
            GUCEF::vector< Float64 > bPos( n * 3U, 0.0 ), dRef( n, 0.0 ), dDisp( n, 0.0 );
            GUCEF::vector< UInt8 > prevTier( n, 0U ), tRef( n, 0U ), tDisp( n, 0U );
            for ( UInt32 i = 0U; i < n; ++i )
                bPos[ i * 3U ] = static_cast< Float64 >( i ) * 20.0;
            SPhysicsPhysicsLodEvalF64Args lodArgs;
            lodArgs.bodyPos = &bPos[ 0 ]; lodArgs.prevTier = &prevTier[ 0 ];
            lodArgs.outDistance = &dRef[ 0 ]; lodArgs.outTier = &tRef[ 0 ];
            lodArgs.observerX = 0.0; lodArgs.observerY = 0.0; lodArgs.observerZ = 0.0;
            lodArgs.fullMaxDist = 50.0; lodArgs.reducedMaxDist = 150.0; lodArgs.kinematicMaxDist = 400.0;
            lodArgs.hysteresis = 5.0; lodArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::PhysicsLodEvalF64Scalar( GUCEF_NULL, lodArgs ) );
            lodArgs.outDistance = &dDisp[ 0 ]; lodArgs.outTier = &tDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64 ),
                lodArgs, n, 0U, lodArgs.bodyPos, lodArgs.outTier ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &dRef[ 0 ], &dDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &tRef[ 0 ], &tDisp[ 0 ], n * sizeof( UInt8 ) ) );

            /* Verify total kernel count constant */
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSBATCHKERNEL_COUNT == 33 );

            CPhysicsBatchKernels::UnregisterBuiltInKernels( dispatcher, &ownerToken );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
