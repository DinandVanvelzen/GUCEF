/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterGas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

bool
IsNear( Float32 expected, Float32 actual, Float32 tolerance = 1.0e-4f )
{
    return actual >= expected - tolerance && actual <= expected + tolerance;
}

CAssetGasSimulation
MakeGas( void )
{
    CAssetGasSimulation gas;
    gas.name = "Ninja";
    gas.extents[ 0 ] = 300.0f; gas.extents[ 1 ] = 300.0f; gas.extents[ 2 ] = 300.0f;
    gas.pivot[ 2 ] = 150.0f;
    gas.resolutionMaxAxis = 256;
    gas.deltaTimeScale = 0.4f;
    gas.densityBuoyancy = -200.0f;
    gas.temperatureBuoyancy = 30.0f;
    gas.gravity[ 2 ] = -980.0f;
    gas.vorticityConfinement = 20.0f;
    gas.densityDissipation = 5.0f;
    gas.pressureIterations = 8;
    gas.dissipationModel = "reciprocal";
    gas.openBoundary[ 5 ] = true;                   // +z of the source: up
    gas.turbulence[ 0 ].enabled = true;
    gas.turbulence[ 0 ].frequency = 0.025f;
    gas.turbulence[ 0 ].densityGain = 100.0f;
    CAssetGasSimulation::SSource sphere;
    sphere.radius = 50.0f;
    sphere.density = 10.0f;
    sphere.position[ 2 ] = 20.0f;
    sphere.velocity[ 2 ] = 200.0f;
    sphere.noiseFrequency[ 0 ] = 0.01f;
    gas.sources.push_back( sphere );
    CAssetGasSimulation::SSource particles;
    particles.sourceParticleSystem = 1;
    particles.velocityMult = 0.1f;
    gas.sources.push_back( particles );
    gas.lights[ 0 ].enabled = true;
    gas.lights[ 0 ].direction[ 0 ] = 0.0f; gas.lights[ 0 ].direction[ 1 ] = 0.0f; gas.lights[ 0 ].direction[ 2 ] = 1.0f;
    gas.lights[ 0 ].shadowDensity = 0.02f;
    gas.densityGain = 0.5f;
    gas.temperatureRamp.push_back( CAssetGasSimulation::SRampKey( 0.0f, 0.0f, 0.0f, 0.0f ) );
    gas.temperatureRamp.push_back( CAssetGasSimulation::SRampKey( 1.0f, 1.0f, 0.5f, 0.25f ) );
    gas.source.SetAttribute( "emitter", "Grid3D" );
    return gas;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterGasTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gas simulation: every group survives the sidecar, through canonical JSON, with the node it is attached to" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 gasNode = scene.AddNode( "Gas", (Int32) root );
        scene.m_gasSimulations.push_back( MakeGas() );
        scene.m_nodes[ gasNode ].gasSimulation = 0;

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        GUCEF::vector< CAssetGasSimulation > gases;
        GUCEF::vector< Int32 > nodes;
        ASSERT_TRUE( CConversionSidecar::ReadGasSimulations( parsed, gases, nodes ) );
        ASSERT_TRUE( 1 == gases.size() && 1 == nodes.size() && (Int32) gasNode == nodes[ 0 ] );
        if ( 1 == gases.size() )
        {
            const CAssetGasSimulation& g = gases[ 0 ];
            ASSERT_TRUE( "Ninja" == g.name && IsNear( 300.0f, g.extents[ 1 ] ) && IsNear( 150.0f, g.pivot[ 2 ] ) && 256 == g.resolutionMaxAxis );
            ASSERT_TRUE( IsNear( 0.4f, g.deltaTimeScale ) && !g.overrideDeltaTime && IsNear( -200.0f, g.densityBuoyancy ) && IsNear( 30.0f, g.temperatureBuoyancy ) );
            ASSERT_TRUE( IsNear( -980.0f, g.gravity[ 2 ] ) && IsNear( 20.0f, g.vorticityConfinement ) && IsNear( 5.0f, g.densityDissipation ) && 8 == g.pressureIterations );
            ASSERT_TRUE( "reciprocal" == g.dissipationModel && g.openBoundary[ 5 ] && !g.openBoundary[ 4 ] );
            ASSERT_TRUE( g.turbulence[ 0 ].enabled && !g.turbulence[ 1 ].enabled && IsNear( 0.025f, g.turbulence[ 0 ].frequency ) );
            ASSERT_TRUE( 2 == g.sources.size() && -1 == g.sources[ 0 ].sourceParticleSystem && 1 == g.sources[ 1 ].sourceParticleSystem );
            ASSERT_TRUE( IsNear( 50.0f, g.sources[ 0 ].radius ) && IsNear( 200.0f, g.sources[ 0 ].velocity[ 2 ] ) && IsNear( 0.1f, g.sources[ 1 ].velocityMult ) );
            ASSERT_TRUE( g.lights[ 0 ].enabled && IsNear( 1.0f, g.lights[ 0 ].direction[ 2 ] ) && IsNear( 0.02f, g.lights[ 0 ].shadowDensity ) );
            ASSERT_TRUE( 2 == g.temperatureRamp.size() && IsNear( 0.25f, g.temperatureRamp[ 1 ].colour[ 2 ] ) );
            ASSERT_TRUE( "Grid3D" == g.source.GetAttributeValueOrChildValueByName( "emitter" ).AsString() );
        }

        // a scene without gas keeps the sidecar it had
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "gasSimulations" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gas simulation normalisation: centimetres become metres, source Z up becomes +Y, accelerations scale with the unit, per length values with its inverse" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem::Unreal();
        const UInt32 node = scene.AddNode( "Gas" );
        scene.m_gasSimulations.push_back( MakeGas() );
        scene.m_nodes[ node ].gasSimulation = 0;
        CConversionReport report;
        report.SelectAsset( "gas.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        const CAssetGasSimulation& g = scene.m_gasSimulations[ 0 ];
        ASSERT_TRUE( IsNear( 3.0f, g.extents[ 0 ] ) && IsNear( 3.0f, g.extents[ 1 ] ) && IsNear( 3.0f, g.extents[ 2 ] ) );
        // the pivot of source up 150 cm is 1.5 m along +Y
        ASSERT_TRUE( IsNear( 1.5f, g.pivot[ 1 ] ) && IsNear( 0.0f, g.pivot[ 2 ] ) );
        ASSERT_TRUE( IsNear( -2.0f, g.densityBuoyancy ) && IsNear( 0.3f, g.temperatureBuoyancy ) && IsNear( 20.0f, g.vorticityConfinement ) && IsNear( 5.0f, g.densityDissipation ) );
        ASSERT_TRUE( IsNear( -9.8f, g.gravity[ 1 ] ) && IsNear( 0.0f, g.gravity[ 2 ] ) && 8 == g.pressureIterations && IsNear( 0.4f, g.deltaTimeScale ) );
        // the open face on source +Z (up) is the open face on +Y
        ASSERT_TRUE( g.openBoundary[ 3 ] && !g.openBoundary[ 5 ] && !g.openBoundary[ 2 ] );
        ASSERT_TRUE( IsNear( 2.5f, g.turbulence[ 0 ].frequency ) && IsNear( 1.0f, g.turbulence[ 0 ].densityGain ) );
        ASSERT_TRUE( IsNear( 0.5f, g.sources[ 0 ].radius ) && IsNear( 0.2f, g.sources[ 0 ].position[ 1 ] ) && IsNear( 2.0f, g.sources[ 0 ].velocity[ 1 ] ) && IsNear( 1.0f, g.sources[ 0 ].noiseFrequency[ 0 ] ) );
        ASSERT_TRUE( IsNear( 1.0f, g.lights[ 0 ].direction[ 1 ] ) && IsNear( 2.0f, g.lights[ 0 ].shadowDensity ) && IsNear( 50.0f, g.densityGain ) );
        // the source particle system index is not an axis or a length
        ASSERT_TRUE( 1 == g.sources[ 1 ].sourceParticleSystem && IsNear( 0.1f, g.sources[ 1 ].velocityMult ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
