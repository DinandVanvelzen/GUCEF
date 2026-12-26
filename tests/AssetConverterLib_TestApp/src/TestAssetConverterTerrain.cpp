/*
 *  AssetConverterLib_TestApp: Tests of the terrain of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#include "AssetConverterLib_CAssetTerrain.h"
#define ASSETCONVERTERLIB_CASSETTERRAIN_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterTerrain.h"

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

CAssetTerrain
MakeTerrain( void )
{
    CAssetTerrain terrain;
    terrain.name = "Hills";
    terrain.columns = 3;
    terrain.rows = 2;
    terrain.heightFile = "work/terrain/hills.r16";
    terrain.heightScale = 50.0f / 128.0f;
    terrain.heightBias = -12800.0f;
    terrain.spacing[ 0 ] = 100.0f;
    terrain.spacing[ 1 ] = 100.0f;
    terrain.extras.SetAttribute( "componentSizeQuads", (UInt32) 63 );

    CAssetTerrainLayer grass;
    grass.name = "Grass";
    grass.material = 0;
    grass.materialName = "M_Grass";
    grass.repeatLength[ 0 ] = 800.0f;
    grass.repeatLength[ 1 ] = 800.0f;
    grass.weights.m_name = "Grass_weights";
    grass.weights.m_sources.push_back( "work/terrain/grass.png" );
    grass.extras.SetAttribute( "layerInfo", "/Game/L_Grass" );
    terrain.layers.push_back( grass );

    CAssetTerrainLayer rock;
    rock.name = "Rock";
    rock.material = 1;
    rock.repeatLength[ 0 ] = 400.0f;
    rock.repeatLength[ 1 ] = 200.0f;
    rock.rotation = 0.5f;
    rock.blendMode = TERRAINBLEND_HEIGHT;
    rock.noWeightBlend = true;
    rock.weights.m_name = "Rock_weights";
    rock.weights.m_sources.push_back( "work/terrain/rock.png" );
    terrain.layers.push_back( rock );

    terrain.holes.m_name = "Hills_holes";
    terrain.holes.m_sources.push_back( "work/terrain/holes.png" );
    return terrain;
}

bool
SameLayer( const CAssetTerrainLayer& a, const CAssetTerrainLayer& b )
{
    return a.name == b.name && a.material == b.material && a.materialName == b.materialName &&
           Near( a.repeatLength[ 0 ], b.repeatLength[ 0 ] ) && Near( a.repeatLength[ 1 ], b.repeatLength[ 1 ] ) &&
           Near( a.rotation, b.rotation ) && a.weights.m_sources == b.weights.m_sources && a.weights.m_name == b.weights.m_name &&
           a.blendMode == b.blendMode && a.noWeightBlend == b.noWeightBlend &&
           a.extras.GetAttributeValueOrChildValueByName( "layerInfo" ).AsString() == b.extras.GetAttributeValueOrChildValueByName( "layerInfo" ).AsString();
}

bool
SameTerrain( const CAssetTerrain& a, const CAssetTerrain& b )
{
    if ( a.name != b.name || a.columns != b.columns || a.rows != b.rows || a.heightFile != b.heightFile ||
         !Near( a.heightScale, b.heightScale ) || !Near( a.heightBias, b.heightBias ) ||
         !Near( a.spacing[ 0 ], b.spacing[ 0 ] ) || !Near( a.spacing[ 1 ], b.spacing[ 1 ] ) ||
         a.holes.m_sources != b.holes.m_sources || a.layers.size() != b.layers.size() )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( !Near( a.columnAxis[ i ], b.columnAxis[ i ] ) || !Near( a.rowAxis[ i ], b.rowAxis[ i ] ) || !Near( a.upAxis[ i ], b.upAxis[ i ] ) )
            return false;
    for ( size_t l=0; l<a.layers.size(); ++l )
        if ( !SameLayer( a.layers[ l ], b.layers[ l ] ) )
            return false;
    return a.extras.GetAttributeValueOrChildValueByName( "componentSizeQuads" ).AsUInt32( 0 ) == b.extras.GetAttributeValueOrChildValueByName( "componentSizeQuads" ).AsUInt32( 0 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterTerrainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.Terrain" );

    GUCEF_TESTFW_TESTCASE( "Terrain: blend mode names and defaults" )
    try
    {
        ASSERT_TRUE( ToString( TERRAINBLEND_WEIGHT ) == "weight" && ToString( TERRAINBLEND_ALPHA ) == "alpha" && ToString( TERRAINBLEND_HEIGHT ) == "height" );
        TTerrainBlendMode mode = TERRAINBLEND_WEIGHT;
        ASSERT_TRUE( FromString( "Height", mode ) && TERRAINBLEND_HEIGHT == mode );
        ASSERT_FALSE( FromString( "mix", mode ) );
        const CAssetTerrain terrain;
        ASSERT_FALSE( terrain.IsValid() );
        ASSERT_TRUE( 0 == terrain.columns && terrain.layers.empty() && Near( 1.0f, terrain.columnAxis[ 0 ] ) && Near( 1.0f, terrain.upAxis[ 2 ] ) );
        ASSERT_TRUE( MakeTerrain().IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: serialisation round trip of a terrain with two layers" )
    try
    {
        const CAssetTerrain terrain = MakeTerrain();
        CORE::CDataNode node( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( terrain.Serialize( node ) );

        // through the text form of the sidecar
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetTerrain back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( SameTerrain( terrain, back ) );
        ASSERT_TRUE( 2 == back.layers.size() && TERRAINBLEND_HEIGHT == back.layers[ 1 ].blendMode && back.layers[ 1 ].noWeightBlend );

        // without holes none are written
        CAssetTerrain plain = terrain;
        plain.holes = CAssetTexture();
        CORE::CDataNode plainNode( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) && GUCEF_NULL == plainNode.FindChild( "holes" ) );
        CAssetTerrain plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) && plainBack.holes.m_sources.empty() );

        // an unknown blend mode and an axis with two numbers are refused
        CORE::CDataNode badMode( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( terrain.Serialize( badMode ) );
        badMode.FindChild( "layers" )->GetFirstChild()->SetAttribute( "blendMode", "mix" );
        CAssetTerrain refused;
        ASSERT_FALSE( refused.Deserialize( badMode ) );
        CORE::CDataNode badAxis( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( terrain.Serialize( badAxis ) );
        badAxis.FindChild( "upAxis" )->DelChild( badAxis.FindChild( "upAxis" )->GetFirstChild()->GetName() );
        ASSERT_FALSE( refused.Deserialize( badAxis ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: ConvertSpace to the static mesh coordinate system" )
    try
    {
        CAssetTerrain terrain = MakeTerrain();

        // X to X, Y to Z, Z to Y, column-major
        const Float32 p[ 9 ] = { 1.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f };
        terrain.ConvertSpace( p, 0.01f );
        ASSERT_TRUE( Near( 1.0f, terrain.spacing[ 0 ] ) && Near( 1.0f, terrain.spacing[ 1 ] ) );
        ASSERT_TRUE( Near( 0.00390625f, terrain.heightScale, 1e-7f ) && Near( -128.0f, terrain.heightBias ) );
        ASSERT_TRUE( Near( 1.0f, terrain.columnAxis[ 0 ] ) && Near( 0.0f, terrain.columnAxis[ 1 ] ) && Near( 0.0f, terrain.columnAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 0.0f, terrain.rowAxis[ 0 ] ) && Near( 0.0f, terrain.rowAxis[ 1 ] ) && Near( 1.0f, terrain.rowAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 0.0f, terrain.upAxis[ 0 ] ) && Near( 1.0f, terrain.upAxis[ 1 ] ) && Near( 0.0f, terrain.upAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 8.0f, terrain.layers[ 0 ].repeatLength[ 0 ] ) && Near( 8.0f, terrain.layers[ 0 ].repeatLength[ 1 ] ) );
        ASSERT_TRUE( Near( 4.0f, terrain.layers[ 1 ].repeatLength[ 0 ] ) && Near( 2.0f, terrain.layers[ 1 ].repeatLength[ 1 ] ) );
        ASSERT_TRUE( Near( 0.5f, terrain.layers[ 1 ].rotation ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the height file is written and read little endian" )
    try
    {
        const CORE::CString folder = MakeWorkFolder( "terrain" );
        ASSERT_FALSE( folder.IsNULLOrEmpty() );
        const CORE::CString path = "work/terrain/heights.r16";
        GUCEF::vector< UInt16 > samples;
        samples.push_back( 0 ); samples.push_back( 1 ); samples.push_back( 256 );
        samples.push_back( 65535 ); samples.push_back( 32768 ); samples.push_back( 7 );
        ASSERT_TRUE( CAssetTerrain::WriteHeights( path, samples ) );

        // the bytes on disk: 1 is 01 00 and 256 is 00 01
        CORE::CDynamicBuffer file;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, path, "rb" ) && 12 == file.GetDataSize() );
        const UInt8* bytes = static_cast< const UInt8* >( file.GetConstBufferPtr() );
        ASSERT_TRUE( 1 == bytes[ 2 ] && 0 == bytes[ 3 ] && 0 == bytes[ 4 ] && 1 == bytes[ 5 ] );
        ASSERT_TRUE( 0xFF == bytes[ 6 ] && 0xFF == bytes[ 7 ] );

        GUCEF::vector< UInt16 > back;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( path, 3, 2, back ) );
        ASSERT_TRUE( back == samples );

        // a file of the wrong size and a missing file fail
        ASSERT_FALSE( CAssetTerrain::ReadHeights( path, 4, 2, back ) && !back.empty() );
        ASSERT_FALSE( CAssetTerrain::ReadHeights( path, 2, 2, back ) );
        ASSERT_FALSE( CAssetTerrain::ReadHeights( "work/terrain/none.r16", 3, 2, back ) );
        ASSERT_TRUE( back.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: GetHeight applies scale and bias" )
    try
    {
        CAssetTerrain terrain;
        terrain.columns = 3;
        terrain.rows = 2;
        terrain.heightScale = 0.5f;
        terrain.heightBias = -10.0f;
        GUCEF::vector< UInt16 > samples;
        samples.push_back( 0 ); samples.push_back( 1 ); samples.push_back( 256 );
        samples.push_back( 65535 ); samples.push_back( 32768 ); samples.push_back( 7 );
        Float32 height = 0.0f;
        ASSERT_TRUE( terrain.GetHeight( 2, 1, samples, height ) && Near( -6.5f, height ) );
        ASSERT_TRUE( terrain.GetHeight( 0, 0, samples, height ) && Near( -10.0f, height ) );
        ASSERT_TRUE( terrain.GetHeight( 0, 1, samples, height ) && Near( 32757.5f, height, 1e-2f ) );
        ASSERT_FALSE( terrain.GetHeight( 3, 0, samples, height ) );
        ASSERT_FALSE( terrain.GetHeight( 0, 2, samples, height ) );
        samples.pop_back();
        ASSERT_FALSE( terrain.GetHeight( 2, 1, samples, height ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the layer materials count as used and follow the removal and replacement of materials" )
    try
    {
        CAssetScene scene;
        CAssetMaterial first;
        first.m_name = "M_Rock";
        CAssetMaterial second;
        second.m_name = "M_Grass";
        scene.m_materials.push_back( first );
        scene.m_materials.push_back( second );
        CAssetTerrain terrain = MakeTerrain();
        terrain.layers[ 0 ].material = 1;
        terrain.layers[ 1 ].material = -1;
        scene.m_terrains.push_back( terrain );
        const UInt32 land = scene.AddNode( "Land" );
        scene.m_nodes[ land ].terrain = 0;
        scene.AddNode( "Other" );

        // no mesh uses either material: the terrain keeps the one of its layer
        ASSERT_TRUE( 1 == scene.RemoveUnusedMaterials() );
        ASSERT_TRUE( 1 == scene.m_materials.size() && "M_Grass" == scene.m_materials[ 0 ].m_name );
        ASSERT_TRUE( 0 == scene.m_terrains[ 0 ].layers[ 0 ].material && -1 == scene.m_terrains[ 0 ].layers[ 1 ].material );
        ASSERT_TRUE( 0 == scene.RemoveUnusedMaterials() );

        // removing the material of a layer, and with a material before it
        CAssetMaterial third;
        third.m_name = "M_Sand";
        scene.m_materials.insert( scene.m_materials.begin(), third );
        scene.m_terrains[ 0 ].layers[ 0 ].material = 1;
        scene.m_terrains[ 0 ].layers[ 1 ].material = 0;
        CAssetScene::TUInt32Set remove;
        remove.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( remove ) );
        ASSERT_TRUE( 0 == scene.m_terrains[ 0 ].layers[ 0 ].material && -1 == scene.m_terrains[ 0 ].layers[ 1 ].material );

        // replacing a material
        scene.m_materials.push_back( third );
        scene.ReplaceMaterial( 0, 1 );
        ASSERT_TRUE( 1 == scene.m_terrains[ 0 ].layers[ 0 ].material );

        // the terrain stays when its node is removed: the list of terrains is not renumbered
        CAssetScene::TUInt32Set nodes;
        nodes.insert( land );
        ASSERT_TRUE( 1 == scene.RemoveNodes( nodes ) );
        ASSERT_TRUE( 1 == scene.m_terrains.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the sidecar writes the terrains with the material names of their layers and reads them back" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.AddNode( "Sky", 0 );
        scene.AddNode( "Other", 0 );
        const UInt32 land = scene.AddNode( "Land", 0 );
        ASSERT_TRUE( 3 == land );
        CAssetMaterial rock;
        rock.m_name = "M_Rock";
        CAssetMaterial grass;
        grass.m_name = "M_Grass";
        scene.m_materials.push_back( rock );
        scene.m_materials.push_back( grass );
        CAssetTerrain terrain = MakeTerrain();
        terrain.layers[ 0 ].material = 1;
        terrain.layers[ 0 ].materialName = CORE::CString::Empty;
        terrain.layers[ 1 ].material = 0;
        scene.m_terrains.push_back( terrain );
        scene.m_nodes[ land ].terrain = 0;

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        GUCEF::vector< CAssetTerrain > terrains;
        GUCEF::vector< Int32 > nodes;
        ASSERT_TRUE( CConversionSidecar::ReadTerrains( parsed, terrains, nodes ) );
        ASSERT_TRUE( 1 == terrains.size() && 1 == nodes.size() && 3 == nodes[ 0 ] );
        ASSERT_TRUE( "Land" == parsed.FindChild( "terrains" )->GetFirstChild()->GetAttributeValueOrChildValueByName( "node" ).AsString() );
        ASSERT_TRUE( 2 == terrains[ 0 ].layers.size() && "M_Grass" == terrains[ 0 ].layers[ 0 ].materialName && "M_Rock" == terrains[ 0 ].layers[ 1 ].materialName );
        terrains[ 0 ].layers[ 0 ].materialName = terrain.layers[ 0 ].materialName = "M_Grass";
        terrains[ 0 ].layers[ 1 ].materialName = terrain.layers[ 1 ].materialName = "M_Rock";
        ASSERT_TRUE( SameTerrain( terrain, terrains[ 0 ] ) );

        // a scene without terrains writes no list and no summary count; the summary counts what there is
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "terrains" ) );
        const CORE::CDataNode* plainSummary = plainSidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != plainSummary && GUCEF_NULL == plainSummary->GetAttribute( "terrains" ) && GUCEF_NULL == plainSummary->GetAttribute( "terrainLayers" ) );
        ASSERT_TRUE( CConversionSidecar::ReadTerrains( plainSidecar, terrains, nodes ) && terrains.empty() && nodes.empty() );
        const CORE::CDataNode* summary = sidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 1 == summary->GetAttributeValueOrChildValueByName( "terrains" ).AsUInt32( 0 ) && 2 == summary->GetAttributeValueOrChildValueByName( "terrainLayers" ).AsUInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the normaliser moves the axes, spacing, heights and repeat lengths of a terrain" )
    try
    {
        // Unreal: +Y right, +Z up, +X forward, centimetres. The target: +X right, +Y up, -Z forward, metres.
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem::Unreal();
        scene.m_terrains.push_back( MakeTerrain() );
        scene.AddNode( "Land" );
        scene.m_nodes[ 0 ].terrain = 0;
        CConversionReport report;
        report.SelectAsset( "land.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        const CAssetTerrain& t = scene.m_terrains[ 0 ];
        ASSERT_TRUE( Near( 1.0f, t.spacing[ 0 ] ) && Near( 1.0f, t.spacing[ 1 ] ) );
        ASSERT_TRUE( Near( 0.00390625f, t.heightScale, 1e-7f ) && Near( -128.0f, t.heightBias ) );
        ASSERT_TRUE( Near( 0.0f, t.columnAxis[ 0 ] ) && Near( 0.0f, t.columnAxis[ 1 ] ) && Near( -1.0f, t.columnAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 1.0f, t.rowAxis[ 0 ] ) && Near( 0.0f, t.rowAxis[ 1 ] ) && Near( 0.0f, t.rowAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 0.0f, t.upAxis[ 0 ] ) && Near( 1.0f, t.upAxis[ 1 ] ) && Near( 0.0f, t.upAxis[ 2 ] ) );
        ASSERT_TRUE( Near( 8.0f, t.layers[ 0 ].repeatLength[ 0 ] ) && Near( 8.0f, t.layers[ 0 ].repeatLength[ 1 ] ) );
        ASSERT_TRUE( Near( 4.0f, t.layers[ 1 ].repeatLength[ 0 ] ) && Near( 2.0f, t.layers[ 1 ].repeatLength[ 1 ] ) );
        ASSERT_TRUE( 0 == scene.m_nodes[ 0 ].terrain && 2 == t.layers.size() && 3 == t.columns && 2 == t.rows );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
