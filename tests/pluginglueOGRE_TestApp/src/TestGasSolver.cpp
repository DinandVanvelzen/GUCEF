/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#include "pluginglueOGRE_CGasGridSolver.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H ? */

#include "TestGasSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PLUGINGLUE::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
Near( Float64 expected, Float64 actual, Float64 tolerance )
{
    return fabs( expected - actual ) <= tolerance;
}

/** A gas of 1 metre per cell on a grid of n cells per axis, everything off */
SFX::CGasDefinition
MakeCube( UInt32 n )
{
    SFX::CGasDefinition gas;
    gas.m_extents[ 0 ] = gas.m_extents[ 1 ] = gas.m_extents[ 2 ] = (Float32) n;
    gas.m_resolutionMaxAxis = n;
    gas.m_pressureIterations = 8;
    return gas;
}

SFX::SEffectLayer
MakeGasLayer( const CORE::CString& name )
{
    SFX::SEffectLayer layer;
    layer.name = name;
    layer.kind = SFX::EFFECTLAYERKIND_GAS;
    layer.gas = MakeCube( 16 );
    return layer;
}

/** A pseudo random number in -1..1 that does not depend on the platform */
Float32
Random( UInt32& state )
{
    state = state * 1664525u + 1013904223u;
    return ( (Float32) ( ( state >> 8 ) & 0xFFFF ) / 32767.5f ) - 1.0f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGasSolverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gas definition: an effect with a gas layer of 2 sources and 2 lights round trips as version 2; a version 1 document still reads" )
        try
        {
            SFX::CEffectDefinition def;
            def.m_id = "fx/gas";
            def.m_duration = 4.0f;
            SFX::SEffectLayer sparks;
            sparks.name = "sparks";
            sparks.particleTemplate = "t";
            sparks.meshes.push_back( "debris_a.mesh" );
            sparks.meshes.push_back( "debris_b.mesh" );
            def.m_layers.push_back( sparks );
            SFX::SEffectLayer gasLayer = MakeGasLayer( "fire" );
            SFX::CGasDefinition& gas = gasLayer.gas;
            gas.m_extents[ 0 ] = 3.0f; gas.m_extents[ 1 ] = 4.0f; gas.m_extents[ 2 ] = 5.0f;
            gas.m_pivot[ 1 ] = 2.0f;
            gas.m_resolutionMaxAxis = 48;
            gas.m_densityBuoyancy = -2.0f; gas.m_temperatureBuoyancy = 0.3f;
            gas.m_gravity[ 1 ] = -9.8f;
            gas.m_vorticityConfinement = 20.0f;
            gas.m_densityDissipation = 5.0f; gas.m_temperatureDissipation = 4.0f; gas.m_velocityDissipation = 1.0f;
            gas.m_dissipationModel = SFX::GASDISSIPATION_RECIPROCAL;
            gas.m_pressureIterations = 12; gas.m_pressureRelaxation = 0.8f;
            gas.m_openBoundary[ 3 ] = true;
            gas.m_turbulence[ 1 ].enabled = true; gas.m_turbulence[ 1 ].frequency = 0.25f; gas.m_turbulence[ 1 ].densityGain = 7.0f;
            SFX::CGasDefinition::SSource sphere;
            sphere.position[ 1 ] = -1.0f; sphere.radius = 0.5f; sphere.density = 10.0f; sphere.temperature = 50.0f;
            sphere.noiseExponent[ 0 ] = 2.0f; sphere.noiseFrequency[ 0 ] = 0.5f;
            gas.m_sources.push_back( sphere );
            SFX::CGasDefinition::SSource particles;
            particles.particleLayer = "sparks";
            particles.density = 1.0f; particles.velocityMult = 0.1f; particles.splatCellsVelocity = 2; particles.falloff = false;
            gas.m_sources.push_back( particles );
            gas.m_lights[ 0 ].enabled = true; gas.m_lights[ 0 ].direction[ 0 ] = 1.0f; gas.m_lights[ 0 ].direction[ 1 ] = 1.0f; gas.m_lights[ 0 ].intensity = 3.0f;
            gas.m_lights[ 1 ].enabled = true; gas.m_lights[ 1 ].fromScene = true; gas.m_lights[ 1 ].maxSteps = 9;
            gas.m_temperatureRamp.clear();
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 1.0f, 1.0f, 0.5f, 0.25f ) );
            def.m_layers.push_back( gasLayer );

            CORE::CDataNode node;
            ASSERT_TRUE( def.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "version" ).AsUInt32() && 2 == SFX::CEffectDefinition::FormatVersion );
            SFX::CEffectDefinition back;
            ASSERT_TRUE( back.Deserialize( node, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == back.m_layers.size() && SFX::EFFECTLAYERKIND_GAS == back.m_layers[ 1 ].kind );
            ASSERT_TRUE( 2 == back.m_layers[ 0 ].meshes.size() && "debris_b.mesh" == back.m_layers[ 0 ].meshes[ 1 ] && back.m_layers[ 1 ].meshes.empty() );
            const SFX::CGasDefinition& b = back.m_layers[ 1 ].gas;
            ASSERT_TRUE( 4.0f == b.m_extents[ 1 ] && 5.0f == b.m_extents[ 2 ] && 2.0f == b.m_pivot[ 1 ] && 48 == b.m_resolutionMaxAxis );
            ASSERT_TRUE( -2.0f == b.m_densityBuoyancy && 0.3f == b.m_temperatureBuoyancy && -9.8f == b.m_gravity[ 1 ] && 20.0f == b.m_vorticityConfinement );
            ASSERT_TRUE( 5.0f == b.m_densityDissipation && 4.0f == b.m_temperatureDissipation && 1.0f == b.m_velocityDissipation && SFX::GASDISSIPATION_RECIPROCAL == b.m_dissipationModel );
            ASSERT_TRUE( 12 == b.m_pressureIterations && 0.8f == b.m_pressureRelaxation && b.m_openBoundary[ 3 ] && !b.m_openBoundary[ 2 ] );
            ASSERT_TRUE( !b.m_turbulence[ 0 ].enabled && b.m_turbulence[ 1 ].enabled && 0.25f == b.m_turbulence[ 1 ].frequency && 7.0f == b.m_turbulence[ 1 ].densityGain );
            ASSERT_TRUE( 2 == b.m_sources.size() && b.m_sources[ 0 ].particleLayer.IsNULLOrEmpty() && -1.0f == b.m_sources[ 0 ].position[ 1 ] && 2.0f == b.m_sources[ 0 ].noiseExponent[ 0 ] );
            ASSERT_TRUE( "sparks" == b.m_sources[ 1 ].particleLayer && 2 == b.m_sources[ 1 ].splatCellsVelocity && !b.m_sources[ 1 ].falloff && 0.1f == b.m_sources[ 1 ].velocityMult );
            ASSERT_TRUE( b.m_lights[ 0 ].enabled && 3.0f == b.m_lights[ 0 ].intensity && b.m_lights[ 1 ].fromScene && 9 == b.m_lights[ 1 ].maxSteps );
            ASSERT_TRUE( 2 == b.m_temperatureRamp.size() && 0.25f == b.m_temperatureRamp[ 1 ].colour[ 2 ] );

            // the layer name is the only thing a version 1 document needs of a gas layer: none at all
            CORE::CDataNode v1;
            ASSERT_TRUE( def.m_layers.size() == 2 );
            SFX::CEffectDefinition plain;
            plain.m_id = "fx/plain";
            plain.m_layers.push_back( sparks );
            plain.m_layers[ 0 ].meshes.clear();
            ASSERT_TRUE( plain.Serialize( v1, CORE::CDataNodeSerializableSettings() ) );
            v1.SetAttribute( "version", (UInt32) 1 );
            SFX::CEffectDefinition old;
            ASSERT_TRUE( old.Deserialize( v1, CORE::CDataNodeSerializableSettings() ) && 1 == old.m_layers.size() && old.m_layers[ 0 ].meshes.empty() );
            v1.SetAttribute( "version", (UInt32) 3 );
            SFX::CEffectDefinition future;
            ASSERT_FALSE( future.Deserialize( v1, CORE::CDataNodeSerializableSettings() ) );

            ASSERT_TRUE( "gas" == CORE::CString( SFX::CEffectDefinition::LayerKindToString( SFX::EFFECTLAYERKIND_GAS ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas definition: validation refuses a source of a missing or non particle layer, a flat grid, a coarse grid, a ramp that does not rise" )
        try
        {
            SFX::CEffectDefinition def;
            def.m_id = "fx/gasbad";
            SFX::SEffectLayer sparks;
            sparks.name = "sparks";
            sparks.particleTemplate = "t";
            def.m_layers.push_back( sparks );
            SFX::SEffectLayer gasLayer = MakeGasLayer( "gas" );
            SFX::CGasDefinition::SSource source;
            source.particleLayer = "sparks";
            gasLayer.gas.m_sources.push_back( source );
            def.m_layers.push_back( gasLayer );
            CORE::CString problem;
            ASSERT_TRUE( def.Validate( problem ) );

            def.m_layers[ 1 ].gas.m_sources[ 0 ].particleLayer = "missing";
            ASSERT_FALSE( def.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "missing" ) > -1 );
            def.m_layers[ 1 ].gas.m_sources[ 0 ].particleLayer = "gas";           // a layer that is not a particle layer
            ASSERT_FALSE( def.Validate( problem ) );
            def.m_layers[ 1 ].gas.m_sources[ 0 ].particleLayer = "sparks";
            ASSERT_TRUE( def.Validate( problem ) );

            SFX::CGasDefinition gas = MakeCube( 8 );
            ASSERT_TRUE( gas.Validate( problem ) );
            gas.m_extents[ 2 ] = 0.0f;
            ASSERT_FALSE( gas.Validate( problem ) );
            gas = MakeCube( 8 );
            gas.m_resolutionMaxAxis = 3;
            ASSERT_FALSE( gas.Validate( problem ) );
            gas = MakeCube( 8 );
            gas.m_pressureIterations = 100000;                                  // no upper limit on the iterations
            ASSERT_TRUE( gas.Validate( problem ) );
            gas.m_temperatureRamp.clear();
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.5f, 1.0f, 1.0f, 1.0f ) );
            gas.m_temperatureRamp.push_back( SFX::CGasDefinition::SRampKey( 0.5f, 1.0f, 1.0f, 1.0f ) );
            ASSERT_FALSE( gas.Validate( problem ) );
            gas = MakeCube( 8 );
            gas.m_lights[ 0 ].enabled = true;
            gas.m_lights[ 0 ].direction[ 0 ] = gas.m_lights[ 0 ].direction[ 1 ] = gas.m_lights[ 0 ].direction[ 2 ] = 0.0f;
            ASSERT_FALSE( gas.Validate( problem ) );

            // the time step: the frame, or the static one, times the scale
            gas = MakeCube( 8 );
            gas.m_deltaTimeScale = 0.4f;
            ASSERT_TRUE( Near( 0.04, gas.GetTimeStep( 0.1f ), 1e-6 ) );
            gas.m_overrideDeltaTime = true;
            ASSERT_TRUE( Near( 0.4 / 60.0, gas.GetTimeStep( 0.1f ), 1e-6 ) );

            // the ramp is interpolated and clamped
            gas = MakeCube( 8 );
            Float32 rgb[ 3 ];
            gas.GetRampColour( 0.5f, rgb );
            ASSERT_TRUE( Near( 1.0, rgb[ 0 ], 1e-5 ) && Near( 0.35, rgb[ 1 ], 1e-5 ) );
            gas.GetRampColour( 9.0f, rgb );
            ASSERT_TRUE( Near( 0.85, rgb[ 2 ], 1e-5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: a blob that a uniform velocity of one cell per step carries moves 4 cells in 4 steps and keeps its mass" )
        try
        {
            SFX::CGasDefinition gas = MakeCube( 16 );
            gas.m_openBoundary[ 0 ] = gas.m_openBoundary[ 1 ] = true;
            CGasGridSolver solver;
            ASSERT_TRUE( 16 == solver.Reset( gas, 64 ) );
            CGasGrid& g = solver.GetGrid();
            ASSERT_TRUE( 16 == g.nx && 16 == g.ny && 16 == g.nz && Near( 1.0, g.dx, 1e-6 ) );
            for ( UInt32 k=6; k<10; ++k )
                for ( UInt32 j=6; j<10; ++j )
                    for ( UInt32 i=3; i<6; ++i )
                        g.density[ g.CellIndex( i, j, k ) ] = 1.0f + 0.25f * (Float32) ( i + j );
            for ( size_t f=0; f<g.u.size(); ++f )
                g.u[ f ] = 1.0f;
            const Float64 mass = g.GetTotalDensity();
            Float64 before[ 3 ], after[ 3 ];
            ASSERT_TRUE( g.GetDensityCentroid( before ) );
            CGasGridSolver::TSplatVector none;
            for ( UInt32 s=0; s<4; ++s )
                solver.Step( 1.0f, none );        // dt 1 s at 1 m per second is one cell per step
            ASSERT_TRUE( g.GetDensityCentroid( after ) );
            ASSERT_TRUE( Near( 4.0, after[ 0 ] - before[ 0 ], 0.05 ) && Near( 0.0, after[ 1 ] - before[ 1 ], 0.01 ) && Near( 0.0, after[ 2 ] - before[ 2 ], 0.01 ) );
            ASSERT_TRUE( Near( 1.0, g.GetTotalDensity() / mass, 0.02 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: a Jacobi projection of a divergent field removes the divergence; with a relaxation of 0.9 the residual falls every sweep" )
        try
        {
            // every face open: the pressure is 0 all around, the Jacobi iteration converges with the spectral radius cos( pi / 9 ) = 0.94
            // per sweep, 200 sweeps give 1e-5 of the error
            SFX::CGasDefinition gas = MakeCube( 8 );
            for ( UInt32 face=0; face<6; ++face )
                gas.m_openBoundary[ face ] = true;
            CGasGridSolver solver;
            solver.Reset( gas, 64 );
            CGasGrid& g = solver.GetGrid();
            UInt32 state = 12345;
            for ( size_t f=0; f<g.u.size(); ++f ) g.u[ f ] = Random( state );
            for ( size_t f=0; f<g.v.size(); ++f ) g.v[ f ] = Random( state );
            for ( size_t f=0; f<g.w.size(); ++f ) g.w[ f ] = Random( state );
            solver.EnforceClosedBoundaries();
            solver.ComputeDivergence();
            const Float32 initial = g.GetMaxDivergence();
            ASSERT_TRUE( initial > 0.5f );
            solver.RelaxPressure( 200, 1.0f );
            solver.ApplyPressureGradient();
            ASSERT_TRUE( g.GetMaxDivergence() < 1.0e-3f * initial );

            // one open face only (+y): the closed faces do not move and the divergence still falls (the lowest mode of the
            // iteration has the radius ( cos( pi / 16 ) + 2 ) / 3 = 0.9936: 200 sweeps leave 0.28 of it)
            SFX::CGasDefinition halfOpen = MakeCube( 8 );
            halfOpen.m_openBoundary[ 3 ] = true;
            CGasGridSolver closed;
            closed.Reset( halfOpen, 64 );
            CGasGrid& c = closed.GetGrid();
            state = 4242;
            for ( size_t f=0; f<c.u.size(); ++f ) c.u[ f ] = Random( state );
            for ( size_t f=0; f<c.v.size(); ++f ) c.v[ f ] = Random( state );
            for ( size_t f=0; f<c.w.size(); ++f ) c.w[ f ] = Random( state );
            closed.EnforceClosedBoundaries();
            closed.ComputeDivergence();
            const Float32 closedInitial = c.GetMaxDivergence();
            closed.RelaxPressure( 200, 1.0f );
            closed.ApplyPressureGradient();
            ASSERT_TRUE( c.GetMaxDivergence() < 0.5f * closedInitial );
            ASSERT_TRUE( 0.0f == c.u[ c.UIndex( 0, 3, 3 ) ] && 0.0f == c.u[ c.UIndex( c.nx, 3, 3 ) ] && 0.0f == c.v[ c.VIndex( 3, 0, 3 ) ] );

            // a fresh field: the residual of the pressure equation after each of 8 sweeps of relaxation 0.9
            solver.Reset( halfOpen, 64 );
            CGasGrid& h = solver.GetGrid();
            state = 777;
            for ( size_t f=0; f<h.u.size(); ++f ) h.u[ f ] = Random( state );
            for ( size_t f=0; f<h.v.size(); ++f ) h.v[ f ] = Random( state );
            for ( size_t f=0; f<h.w.size(); ++f ) h.w[ f ] = Random( state );
            solver.EnforceClosedBoundaries();
            solver.ComputeDivergence();
            Float32 residual = solver.ComputePressureResidual();
            for ( UInt32 sweep=0; sweep<8; ++sweep )
            {
                solver.RelaxPressure( 1, 0.9f );
                const Float32 next = solver.ComputePressureResidual();
                ASSERT_TRUE( next < residual );
                residual = next;
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: buoyancy alone gives dt times the temperature buoyancy of upward velocity; density buoyancy pulls the other way" )
        try
        {
            SFX::CGasDefinition gas = MakeCube( 8 );
            gas.m_temperatureBuoyancy = 30.0f;
            gas.m_densityBuoyancy = 10.0f;
            CGasGridSolver solver;
            solver.Reset( gas, 64 );
            solver.SetStageEnabled( GASSTAGE_ADVECTVELOCITY, false );
            solver.SetStageEnabled( GASSTAGE_PROJECT, false );
            solver.SetStageEnabled( GASSTAGE_ADVECTSCALARS, false );
            CGasGrid& g = solver.GetGrid();
            g.temperature[ g.CellIndex( 4, 4, 4 ) ] = 1.0f;
            CGasGridSolver::TSplatVector none;
            solver.Step( 0.1f, none );
            // the face above the cell and the face below it share the force of the cell with the cell next to them: half each
            Float32 centre[ 3 ];
            g.GetCellVelocity( 4, 4, 4, centre );
            ASSERT_TRUE( Near( 0.0, centre[ 0 ], 1e-6 ) && Near( 0.0, centre[ 2 ], 1e-6 ) );
            ASSERT_TRUE( Near( 3.0 * 0.5, centre[ 1 ], 1e-5 ) );
            ASSERT_TRUE( Near( 1.5, g.v[ g.VIndex( 4, 4, 4 ) ], 1e-5 ) && Near( 1.5, g.v[ g.VIndex( 4, 5, 4 ) ], 1e-5 ) );
            // a face between two cells that both carry the force gets all of it
            solver.Reset( gas, 64 );
            solver.SetStageEnabled( GASSTAGE_ADVECTVELOCITY, false );
            solver.SetStageEnabled( GASSTAGE_PROJECT, false );
            solver.SetStageEnabled( GASSTAGE_ADVECTSCALARS, false );
            CGasGrid& h = solver.GetGrid();
            h.temperature[ h.CellIndex( 4, 3, 4 ) ] = 1.0f;
            h.temperature[ h.CellIndex( 4, 4, 4 ) ] = 1.0f;
            solver.Step( 0.1f, none );
            ASSERT_TRUE( Near( 3.0, h.v[ h.VIndex( 4, 4, 4 ) ], 1e-5 ) );
            // density pulls down with a positive density buoyancy
            solver.Reset( gas, 64 );
            solver.SetStageEnabled( GASSTAGE_ADVECTVELOCITY, false );
            solver.SetStageEnabled( GASSTAGE_PROJECT, false );
            solver.SetStageEnabled( GASSTAGE_ADVECTSCALARS, false );
            CGasGrid& d = solver.GetGrid();
            d.density[ d.CellIndex( 4, 3, 4 ) ] = 1.0f;
            d.density[ d.CellIndex( 4, 4, 4 ) ] = 1.0f;
            solver.Step( 0.1f, none );
            ASSERT_TRUE( Near( -1.0, d.v[ d.VIndex( 4, 4, 4 ) ], 1e-5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: dissipation follows the model of the definition; a zero field gets no confinement force" )
        try
        {
            CGasGridSolver::TSplatVector none;
            const SFX::TGasDissipationModel models[ 3 ] = { SFX::GASDISSIPATION_EXPONENTIAL, SFX::GASDISSIPATION_RECIPROCAL, SFX::GASDISSIPATION_LINEAR };
            const Float64 expected[ 3 ] = { exp( -0.5 ), 1.0 / 1.5, 0.5 };
            for ( UInt32 m=0; m<3; ++m )
            {
                SFX::CGasDefinition gas = MakeCube( 8 );
                gas.m_densityDissipation = 5.0f; gas.m_temperatureDissipation = 5.0f; gas.m_velocityDissipation = 5.0f;
                gas.m_dissipationModel = models[ m ];
                CGasGridSolver solver;
                solver.Reset( gas, 64 );
                solver.SetStageEnabled( GASSTAGE_ADVECTVELOCITY, false );
                solver.SetStageEnabled( GASSTAGE_PROJECT, false );
                solver.SetStageEnabled( GASSTAGE_ADVECTSCALARS, false );
                CGasGrid& g = solver.GetGrid();
                g.density[ g.CellIndex( 2, 2, 2 ) ] = 1.0f;
                g.temperature[ g.CellIndex( 2, 2, 2 ) ] = 1.0f;
                g.u[ g.UIndex( 3, 2, 2 ) ] = 1.0f;
                solver.Step( 0.1f, none );
                ASSERT_TRUE( Near( expected[ m ], g.density[ g.CellIndex( 2, 2, 2 ) ], 1e-4 ) );
                ASSERT_TRUE( Near( expected[ m ], g.temperature[ g.CellIndex( 2, 2, 2 ) ], 1e-4 ) );
                ASSERT_TRUE( Near( expected[ m ], g.u[ g.UIndex( 3, 2, 2 ) ], 1e-4 ) );
            }

            SFX::CGasDefinition confine = MakeCube( 8 );
            confine.m_vorticityConfinement = 20.0f;
            CGasGridSolver zero;
            zero.Reset( confine, 64 );
            zero.Step( 0.1f, none );
            const CGasGrid& z = zero.GetGrid();
            Float32 maxVelocity = 0.0f;
            for ( size_t f=0; f<z.u.size(); ++f ) maxVelocity = fabsf( z.u[ f ] ) > maxVelocity ? fabsf( z.u[ f ] ) : maxVelocity;
            for ( size_t f=0; f<z.v.size(); ++f ) maxVelocity = fabsf( z.v[ f ] ) > maxVelocity ? fabsf( z.v[ f ] ) : maxVelocity;
            for ( size_t f=0; f<z.w.size(); ++f ) maxVelocity = fabsf( z.w[ f ] ) > maxVelocity ? fabsf( z.w[ f ] ) : maxVelocity;
            ASSERT_TRUE( 0.0f == maxVelocity );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: density that is carried out of an open face leaves the grid, a closed face keeps it; splats and a sphere source add; two runs give the same bytes" )
        try
        {
            CGasGridSolver::TSplatVector none;
            // an open +y face: a blob carried upward leaves the grid
            {
                SFX::CGasDefinition gas = MakeCube( 8 );
                gas.m_openBoundary[ 3 ] = true;
                CGasGridSolver solver;
                solver.Reset( gas, 64 );
                solver.SetStageEnabled( GASSTAGE_PROJECT, false );
                CGasGrid& g = solver.GetGrid();
                for ( size_t f=0; f<g.v.size(); ++f ) g.v[ f ] = 2.0f;
                g.density[ g.CellIndex( 4, 6, 4 ) ] = 1.0f;
                solver.EnforceClosedBoundaries();
                for ( UInt32 s=0; s<12; ++s )
                    solver.Step( 0.25f, none );
                ASSERT_TRUE( g.GetTotalDensity() < 1.0e-2 );
            }

            // a uniform density carried downward: below an open +y face the density that flows in is 0 (the ghost cells are
            // empty), below a closed face the density at the face is carried in (the field is clamped), so a uniform field
            // stays uniform
            Float64 totals[ 2 ] = { 0.0, 0.0 };
            Float64 initialTotal = 0.0;
            for ( UInt32 mode=0; mode<2; ++mode )
            {
                SFX::CGasDefinition gas = MakeCube( 8 );
                gas.m_openBoundary[ 3 ] = ( 0 == mode );
                CGasGridSolver solver;
                solver.Reset( gas, 64 );
                solver.SetStageEnabled( GASSTAGE_PROJECT, false );
                CGasGrid& g = solver.GetGrid();
                for ( size_t f=0; f<g.v.size(); ++f ) g.v[ f ] = -2.0f;
                for ( size_t c=0; c<g.density.size(); ++c ) g.density[ c ] = 1.0f;
                solver.EnforceClosedBoundaries();
                initialTotal = g.GetTotalDensity();
                for ( UInt32 s=0; s<12; ++s )
                    solver.Step( 0.25f, none );
                totals[ mode ] = g.GetTotalDensity();
            }
            ASSERT_TRUE( totals[ 1 ] > 0.99 * initialTotal );
            ASSERT_TRUE( totals[ 0 ] < 0.5 * totals[ 1 ] );

            // a splat adds its amounts with the weight of the distance; a sphere source adds per second times the time step
            SFX::CGasDefinition gas = MakeCube( 8 );
            CGasGridSolver solver;
            solver.Reset( gas, 64 );
            solver.SetStageEnabled( GASSTAGE_PROJECT, false );
            solver.SetStageEnabled( GASSTAGE_ADVECTSCALARS, false );
            solver.SetStageEnabled( GASSTAGE_ADVECTVELOCITY, false );
            SGasSplat splat;
            splat.position[ 0 ] = splat.position[ 1 ] = splat.position[ 2 ] = 4.5f;
            splat.density = 2.0f;
            splat.cellsDensity = 2;
            splat.cellsTemperature = 0;
            splat.cellsVelocity = 0;
            splat.falloff = false;
            CGasGridSolver::TSplatVector splats;
            splats.push_back( splat );
            solver.Step( 0.01f, splats );
            const CGasGrid& g = solver.GetGrid();
            ASSERT_TRUE( Near( 2.0, g.density[ g.CellIndex( 4, 4, 4 ) ], 1e-5 ) && Near( 0.0, g.density[ g.CellIndex( 0, 0, 0 ) ], 1e-6 ) );
            ASSERT_TRUE( Near( 0.0, g.temperature[ g.CellIndex( 4, 4, 4 ) ], 1e-6 ) );

            SFX::CGasDefinition sphereGas = MakeCube( 8 );
            SFX::CGasDefinition::SSource sphere;
            sphere.radius = 1.5f; sphere.density = 10.0f; sphere.temperature = 5.0f; sphere.falloff = false;
            sphereGas.m_sources.push_back( sphere );
            CGasGridSolver a, b;
            a.Reset( sphereGas, 64 ); b.Reset( sphereGas, 64 );
            for ( UInt32 s=0; s<6; ++s )
            {
                a.Step( 0.05f, none );
                b.Step( 0.05f, none );
            }
            const CGasGrid& ga = a.GetGrid();
            // one step puts 10 per second times 0.05 s into the cell at the centre
            ASSERT_TRUE( ga.density[ ga.CellIndex( 4, 4, 4 ) ] > 0.0f && ga.GetTotalDensity() > 0.0 );
            ASSERT_TRUE( ga.density == b.GetGrid().density && ga.temperature == b.GetGrid().temperature );
            ASSERT_TRUE( ga.u == b.GetGrid().u && ga.v == b.GetGrid().v && ga.w == b.GetGrid().w );
            // the same with turbulence and confinement switched on
            sphereGas.m_vorticityConfinement = 5.0f;
            sphereGas.m_turbulence[ 0 ].enabled = true; sphereGas.m_turbulence[ 0 ].densityGain = 4.0f; sphereGas.m_turbulence[ 0 ].frequency = 0.5f;
            sphereGas.m_temperatureBuoyancy = 3.0f;
            CGasGridSolver c, d;
            c.Reset( sphereGas, 64 ); d.Reset( sphereGas, 64 );
            for ( UInt32 s=0; s<6; ++s )
            {
                c.Step( 0.05f, none );
                d.Step( 0.05f, none );
            }
            ASSERT_TRUE( c.GetGrid().density == d.GetGrid().density && c.GetGrid().v == d.GetGrid().v );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas solver: the resolution is capped, the lighting grid follows its factor, and the transmittance falls behind density" )
        try
        {
            SFX::CGasDefinition gas = MakeCube( 16 );
            gas.m_extents[ 1 ] = 8.0f;
            gas.m_resolutionMaxAxis = 256;
            CGasGridSolver solver;
            ASSERT_TRUE( 32 == solver.Reset( gas, 32 ) );
            const CGasGrid& g = solver.GetGrid();
            ASSERT_TRUE( 32 == g.nx && 16 == g.ny && 32 == g.nz && Near( 0.5, g.dx, 1e-6 ) );
            CGasGrid& m = solver.GetGrid();
            for ( UInt32 k=0; k<m.nz; ++k )
                for ( UInt32 i=0; i<m.nx; ++i )
                    m.density[ m.CellIndex( i, 12, k ) ] = 2.0f;
            const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
            GUCEF::vector< UInt8 > transmittance;
            UInt32 w = 0, h = 0, d = 0;
            solver.BakeLighting( up, 1.0f, 64, transmittance, w, h, d );
            ASSERT_TRUE( 16 == w && 8 == h && 16 == d && transmittance.size() == (size_t) w * h * d );
            // a cell under the slab: 2 per cell over 1 cell of 0.5 m = optical depth 1: 255 exp(-1) = 94; above it: lit
            const UInt8 under = transmittance[ 8 + (size_t) w * ( 2 + (size_t) h * 8 ) ];
            const UInt8 over = transmittance[ 8 + (size_t) w * ( 7 + (size_t) h * 8 ) ];
            ASSERT_TRUE( Near( 255.0 * exp( -1.0 ), under, 12.0 ) );
            ASSERT_TRUE( 255 == over );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
