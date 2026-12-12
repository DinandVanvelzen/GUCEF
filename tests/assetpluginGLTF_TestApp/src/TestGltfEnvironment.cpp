/*
 *  assetpluginGLTF_TestApp: Tests of the rect lights in the glTF files of the asset converter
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

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfEnvironment.h"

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
GetPlugins( TAssetImporterPtr& importer, TAssetExporterPtr& exporter )
{
    CAssetPluginRegistry& registry = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    return registry.TryGetImporter( "gltf", importer ) && registry.TryGetExporter( "gltf", exporter );
}

/** Exports the scene into the folder and reads it back; false when a step fails or the report holds errors */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    if ( !GetPlugins( importer, exporter ) )
        return false;
    if ( !exporter->Export( source, folder, report ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, folder, folder + "/inter" ) )
        return false;
    result.name = source.name;
    return importer->Import( folder + "/" + source.name + ".gltf", context, result, report );
}

/** A scene with a triangle and a rect light on the node "Panel" */
void
BuildRectLightScene( CAssetScene& scene, const CORE::CString& name )
{
    BuildTriangleScene( scene, name );
    const UInt32 node = scene.AddNode( "Panel" );
    CAssetLight light;
    light.name = "PanelLight";
    light.type = LIGHTTYPE_RECT;
    light.colour[ 0 ] = 1.0f; light.colour[ 1 ] = 0.5f; light.colour[ 2 ] = 0.25f;
    light.intensity = 4.0f;
    light.range = 10.0f;
    light.sourceWidth = 0.64f;
    light.sourceHeight = 0.32f;
    scene.lights.push_back( light );
    scene.nodes[ node ].light = 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfEnvironmentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RectLight: the glTF carries a rect light as a spot, the sidecar restores its type and size" )
    try
    {
        MakeWorkFolder( "rectlight" );
        CAssetScene source;
        BuildRectLightScene( source, "panel" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/rectlight/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "rectlight/out/panel.gltf" ), problem ) );

        // the glTF holds a spot over the half space
        ASSERT_TRUE( 1 == result.lights.size() && LIGHTTYPE_SPOT == result.lights[ 0 ].type );
        ASSERT_TRUE( Near( 0.0f, result.lights[ 0 ].innerConeAngle ) && Near( 1.57079633f, result.lights[ 0 ].outerConeAngle, 1e-5f ) );
        ASSERT_TRUE( Near( 4.0f, result.lights[ 0 ].intensity ) && Near( 10.0f, result.lights[ 0 ].range ) );
        ASSERT_TRUE( result.nodes[ result.FindNode( "Panel" ) ].light == 0 );

        // the type and the size come from the sidecar, by index
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( source, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        GUCEF::vector< CAssetLight > lights;
        ASSERT_TRUE( CConversionSidecar::ReadLights( parsed, lights ) && 1 == lights.size() );
        ASSERT_TRUE( LIGHTTYPE_RECT == lights[ 0 ].type && Near( 0.64f, lights[ 0 ].sourceWidth ) && Near( 0.32f, lights[ 0 ].sourceHeight ) );
        ASSERT_TRUE( lights[ 0 ].name == result.lights[ 0 ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: the node keeps its decal and a decal material keeps its domain, blend and affects through the glTF, the sidecar holds the decal" )
    try
    {
        MakeWorkFolder( "decal" );
        CAssetScene source;
        BuildTriangleScene( source, "wall" );
        const UInt32 node = source.AddNode( "Wall.decal" );
        CAssetMaterial material;
        material.name = "Dirt";
        material.domain = CAssetMaterial::DOMAIN_DECAL;
        material.decalBlend = CAssetMaterial::DECALBLEND_EMISSIVE;
        material.decalAffects = CAssetDecal::AFFECTS_BASECOLOUR | CAssetDecal::AFFECTS_NORMAL | CAssetDecal::AFFECTS_ROUGHNESS;
        material.emissiveExposureWeight = 0.25f;
        material.alphaMode = ALPHAMODE_BLEND;
        source.materials.push_back( material );
        CAssetDecal decal;
        decal.name = "Stain";
        decal.material = (Int32) source.materials.size() - 1;
        decal.size[ 0 ] = 2.56f; decal.size[ 1 ] = 5.12f; decal.size[ 2 ] = 5.12f;
        decal.offset[ 2 ] = 1.28f;
        decal.sortOrder = -3;
        decal.affects = 7;
        source.decals.push_back( decal );
        source.nodes[ node ].decal = 0;

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/decal/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "decal/out/wall.gltf" ), problem ) );
        ASSERT_TRUE( ReadVfsText( "work/decal/out/wall.gltf" ).HasSubstr( "GUCEF_decal" ) >= 0 );
        ASSERT_TRUE( result.FindNode( "Wall.decal" ) >= 0 && 0 == result.nodes[ result.FindNode( "Wall.decal" ) ].decal );

        const Int32 materialIndex = (Int32) source.materials.size() - 1;
        ASSERT_TRUE( materialIndex < (Int32) result.materials.size() );
        const CAssetMaterial& read = result.materials[ materialIndex ];
        ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == read.domain && CAssetMaterial::DECALBLEND_EMISSIVE == read.decalBlend && 7 == read.decalAffects );
        ASSERT_TRUE( Near( 0.25f, read.emissiveExposureWeight ) && ALPHAMODE_BLEND == read.alphaMode );
        for ( Int32 m=0; m<materialIndex; ++m )
            ASSERT_TRUE( CAssetMaterial::DOMAIN_SURFACE == result.materials[ m ].domain && Near( 1.0f, result.materials[ m ].emissiveExposureWeight ) );

        // the decal itself is the sidecar's: merged by index
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( source, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        CAssetDecal::TDecalVector decals;
        ASSERT_TRUE( CConversionSidecar::ReadDecals( parsed, decals ) && 1 == decals.size() );
        ASSERT_TRUE( "Stain" == decals[ 0 ].name && Near( 5.12f, decals[ 0 ].size[ 1 ] ) && Near( 1.28f, decals[ 0 ].offset[ 2 ] ) && -3 == decals[ 0 ].sortOrder && 7 == decals[ 0 ].affects );
        ASSERT_TRUE( decals[ 0 ].material == materialIndex );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: a scene without decals writes no decal extension and no material extras" )
    try
    {
        MakeWorkFolder( "nodecal" );
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( plain, "work/nodecal/out", result, report ) );
        const CORE::CString text = ReadVfsText( "work/nodecal/out/plain.gltf" );
        ASSERT_TRUE( text.HasSubstr( "GUCEF_decal" ) < 0 && text.HasSubstr( "decalBlend" ) < 0 );
        ASSERT_TRUE( result.decals.empty() );
        for ( size_t n=0; n<result.nodes.size(); ++n )
            ASSERT_TRUE( -1 == result.nodes[ n ].decal );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
