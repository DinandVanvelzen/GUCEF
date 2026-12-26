/*
 *  AssetConverterLib_TestApp: Tests of the detail layers, the layer surfaces and the normal scale of the terrain model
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#include "AssetConverterLib_CAssetSceneSummary.h"
#define ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#endif /* ASSETCONVERTERLIB_CASSETSCENESUMMARY_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterTerrainDetail.h"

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

CAssetTerrainDetailLayer
MakeDetailLayer( CAssetTerrainDetailLayer::TDensityMode mode, Int32 grassType )
{
    CAssetTerrainDetailLayer layer;
    layer.name = mode == CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE ? "Coverage" : "Counts";
    layer.grassType = grassType;
    layer.grassTypeName = "Tuft";
    layer.density.m_name = "Counts_density";
    layer.density.m_sources.push_back( "work/terrain/counts.png" );
    layer.resolution = 16;
    layer.mode = mode;
    layer.densityScale = 0.5f;
    layer.cullEnd = 80.0f;
    layer.extras.SetAttribute( "noiseSeed", (Int32) 7 );
    return layer;
}

bool
SameDetailLayer( const CAssetTerrainDetailLayer& a, const CAssetTerrainDetailLayer& b )
{
    return a.name == b.name && a.grassType == b.grassType && a.grassTypeName == b.grassTypeName &&
           a.density.m_sources == b.density.m_sources && a.density.m_name == b.density.m_name && a.resolution == b.resolution &&
           a.mode == b.mode && Near( a.densityScale, b.densityScale ) && Near( a.cullEnd, b.cullEnd ) &&
           a.extras.GetAttributeValueOrChildValueByName( "noiseSeed" ).AsInt32( 0 ) == b.extras.GetAttributeValueOrChildValueByName( "noiseSeed" ).AsInt32( 0 );
}

/** Through the canonical text of the sidecar */
bool
ThroughText( const CORE::CDataNode& node, CORE::CDataNode& parsed )
{
    return CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed );
}

/** The result of the normal scale on one RGB texel */
bool
ScaleTexel( UInt8 r, UInt8 g, UInt8 b, Float32 scale, UInt8 out[ 4 ] )
{
    CTextureBaker::TPixelMapVector sources;
    sources.push_back( MakePicture( 2, 2, r, g, b, 200 ) );
    CAssetTexture texture;
    texture.m_operations.push_back( CTextureOperation::NormalScale( scale ) );
    IMAGE::TPixelMapPtr result;
    CORE::CString problem;
    if ( !CTextureBaker::ApplyOperations( texture, sources, result, problem ) )
        return false;
    for ( UInt32 i=0; i<4; ++i )
        out[ i ] = Texels( *result )[ i ];
    return true;
}

bool
Within( UInt8 value, Int32 expected, Int32 tolerance )
{
    const Int32 difference = (Int32) value - expected;
    return difference <= tolerance && difference >= -tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterTerrainDetailTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.TerrainDetail" );

    GUCEF_TESTFW_TESTCASE( "Terrain detail layer: round trip of both density modes and an unknown mode" )
    try
    {
        const CAssetTerrainDetailLayer defaults;
        ASSERT_TRUE( -1 == defaults.grassType && 0 == defaults.resolution && CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT == defaults.mode &&
                     Near( 1.0f, defaults.densityScale ) && Near( 0.0f, defaults.cullEnd ) );

        for ( UInt32 m=0; m<2; ++m )
        {
            const CAssetTerrainDetailLayer layer = MakeDetailLayer( 0 == m ? CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT : CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE, 3 );
            CORE::CDataNode node( "detail", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( layer.Serialize( node ) );
            ASSERT_TRUE( node.GetAttributeValueOrChildValueByName( "mode" ).AsString() == ( 0 == m ? "instanceCount" : "coverage" ) );
            CORE::CDataNode parsed;
            ASSERT_TRUE( ThroughText( node, parsed ) );
            CAssetTerrainDetailLayer back;
            ASSERT_TRUE( back.Deserialize( parsed ) );
            ASSERT_TRUE( SameDetailLayer( layer, back ) );
        }

        CAssetTerrainDetailLayer layer = MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE, 0 );
        CORE::CDataNode bad( "detail", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( layer.Serialize( bad ) );
        bad.SetAttribute( "mode", "scatter" );
        CAssetTerrainDetailLayer refused;
        ASSERT_FALSE( refused.Deserialize( bad ) );

        // the cull distance follows the unit of length
        layer.ConvertSpace( 0.01f );
        ASSERT_TRUE( Near( 0.8f, layer.cullEnd ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain detail layer: terrain members round trip, a terrain without them reads the defaults" )
    try
    {
        CAssetTerrain terrain;
        terrain.name = "Plain";
        terrain.columns = 5;
        terrain.rows = 5;
        terrain.heightFile = "work/terrain/plain.r16";
        terrain.holesPerQuad = true;
        terrain.holeThreshold = 0.667f;
        terrain.holes.m_name = "Plain_holes";
        terrain.holes.m_sources.push_back( "work/terrain/plain_holes.png" );
        terrain.castShadows = false;
        terrain.maxPixelError = 5.0f;
        terrain.baseMapDistance = 1000.0f;
        terrain.lod0ScreenSize = 1.25f;
        terrain.lod0Distribution = 2.5f;
        terrain.lodDistribution = 3.5f;
        terrain.details.push_back( MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT, 0 ) );
        terrain.details.push_back( MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE, 1 ) );

        CORE::CDataNode node( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( terrain.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughText( node, parsed ) );
        CAssetTerrain back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( back.holesPerQuad && Near( 0.667f, back.holeThreshold ) && !back.castShadows && Near( 5.0f, back.maxPixelError ) && Near( 1000.0f, back.baseMapDistance ) );
        ASSERT_TRUE( Near( 1.25f, back.lod0ScreenSize ) && Near( 2.5f, back.lod0Distribution ) && Near( 3.5f, back.lodDistribution ) );
        ASSERT_TRUE( 2 == back.details.size() && SameDetailLayer( terrain.details[ 0 ], back.details[ 0 ] ) && SameDetailLayer( terrain.details[ 1 ], back.details[ 1 ] ) );

        // a terrain node as it was written without any of the members reads the defaults
        CORE::CDataNode older( "terrain", GUCEF_DATATYPE_OBJECT );
        older.SetAttribute( "name", "Old" );
        older.SetAttribute( "columns", (UInt32) 3 );
        older.SetAttribute( "rows", (UInt32) 3 );
        older.SetAttribute( "heightFile", "work/terrain/old.r16" );
        CORE::CDataNode* layers = older.AddChild( "layers", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* layerNode = layers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        layerNode->SetAttribute( "name", "Soil" );
        CAssetTerrain read;
        ASSERT_TRUE( read.Deserialize( older ) );
        ASSERT_FALSE( read.holesPerQuad );
        ASSERT_TRUE( Near( 0.5f, read.holeThreshold ) );
        ASSERT_TRUE( read.castShadows && Near( 0.0f, read.maxPixelError ) && Near( 0.0f, read.baseMapDistance ) && read.details.empty() );
        ASSERT_TRUE( Near( 0.0f, read.lod0ScreenSize ) && Near( 0.0f, read.lod0Distribution ) && Near( 0.0f, read.lodDistribution ) );
        ASSERT_TRUE( 1 == read.layers.size() && Near( 0.0f, read.layers[ 0 ].offset[ 0 ] ) && Near( 0.0f, read.layers[ 0 ].offset[ 1 ] ) &&
                     read.layers[ 0 ].height.m_sources.empty() && Near( 0.1f, read.layers[ 0 ].heightTransition ) );

        // without details none are written
        CAssetTerrain without = terrain;
        without.details.clear();
        CORE::CDataNode withoutNode( "terrain", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( without.Serialize( withoutNode ) && GUCEF_NULL == withoutNode.FindChild( "details" ) );

        // an unreadable detail layer refuses the terrain
        node.FindChild( "details" )->GetFirstChild()->SetAttribute( "mode", "scatter" );
        CAssetTerrain refused;
        ASSERT_FALSE( refused.Deserialize( node ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain layer surface: offset, height picture and height transition round trip, the blend mode name" )
    try
    {
        ASSERT_TRUE( ToString( TERRAINBLEND_HEIGHTTRANSITION ) == "heightTransition" );
        TTerrainBlendMode mode = TERRAINBLEND_WEIGHT;
        ASSERT_TRUE( FromString( "heightTransition", mode ) && TERRAINBLEND_HEIGHTTRANSITION == mode );
        ASSERT_TRUE( ToString( TERRAINBLEND_HEIGHT ) == "height" );

        CAssetTerrainLayer layer;
        layer.name = "Moss";
        layer.repeatLength[ 0 ] = 4.0f;
        layer.repeatLength[ 1 ] = 8.0f;
        layer.offset[ 0 ] = 1.5f;
        layer.offset[ 1 ] = -2.0f;
        layer.blendMode = TERRAINBLEND_HEIGHTTRANSITION;
        layer.heightTransition = 0.25f;
        layer.height.m_name = "Moss_height";
        layer.height.m_sources.push_back( "work/terrain/moss_height.png" );
        CORE::CDataNode node( "layer", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( layer.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughText( node, parsed ) );
        CAssetTerrainLayer back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( Near( 1.5f, back.offset[ 0 ] ) && Near( -2.0f, back.offset[ 1 ] ) && TERRAINBLEND_HEIGHTTRANSITION == back.blendMode &&
                     Near( 0.25f, back.heightTransition ) && back.height.m_sources == layer.height.m_sources && back.height.m_name == "Moss_height" );

        // without a height picture none is written
        CAssetTerrainLayer plain;
        CORE::CDataNode plainNode( "layer", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) && GUCEF_NULL == plainNode.FindChild( "height" ) );

        // the unit of length scales the offset and the base map distance, the transition stays
        CAssetTerrain terrain;
        terrain.baseMapDistance = 1000.0f;
        terrain.layers.push_back( layer );
        const Float32 identity[ 9 ] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
        terrain.ConvertSpace( identity, 0.01f );
        ASSERT_TRUE( Near( 0.015f, terrain.layers[ 0 ].offset[ 0 ] ) && Near( -0.02f, terrain.layers[ 0 ].offset[ 1 ] ) &&
                     Near( 0.04f, terrain.layers[ 0 ].repeatLength[ 0 ] ) && Near( 0.25f, terrain.layers[ 0 ].heightTransition ) &&
                     Near( 10.0f, terrain.baseMapDistance ) );

        // a permuting matrix changes the axes, the columns stay the columns: the offsets keep their place
        const Float32 swapYZ[ 9 ] = { 1, 0, 0, 0, 0, 1, 0, 1, 0 };
        CAssetTerrain permuted;
        permuted.layers.push_back( layer );
        permuted.details.push_back( MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE, 0 ) );
        permuted.ConvertSpace( swapYZ, 2.0f );
        ASSERT_TRUE( Near( 3.0f, permuted.layers[ 0 ].offset[ 0 ] ) && Near( -4.0f, permuted.layers[ 0 ].offset[ 1 ] ) &&
                     Near( 8.0f, permuted.layers[ 0 ].repeatLength[ 0 ] ) && Near( 16.0f, permuted.layers[ 0 ].repeatLength[ 1 ] ) &&
                     Near( 160.0f, permuted.details[ 0 ].cullEnd ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture operations: the normal scale of a normal map" )
    try
    {
        const CTextureOperation op = CTextureOperation::NormalScale( -2.0f );
        ASSERT_TRUE( TEXTUREOPERATION_NORMALSCALE == op.type && ToString( op.type ) == "normalScale" && op.ChangesTexels() );
        ASSERT_TRUE( op.ToKeyText() != CTextureOperation::NormalScale( 2.0f ).ToKeyText() && op == CTextureOperation::NormalScale( -2.0f ) );
        CORE::CDataNode node( "operation", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( op.Serialize( node ) );
        CTextureOperation back;
        ASSERT_TRUE( back.Deserialize( node ) && back == op && Near( -2.0f, back.scale ) );

        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };

        // the flat normal stays flat at any scale: the stored 128 is 0.4 % off the centre, which the scale of 3 turns into two steps
        const Float32 scales[ 4 ] = { 0.0f, 1.0f, 2.0f, -3.0f };
        for ( UInt32 s=0; s<4; ++s )
        {
            ASSERT_TRUE( ScaleTexel( 128, 128, 255, scales[ s ], texel ) );
            ASSERT_TRUE( Within( texel[ 0 ], 128, 2 ) && Within( texel[ 1 ], 128, 2 ) && Within( texel[ 2 ], 255, 1 ) && 200 == texel[ 3 ] );
        }

        // x of 0.5 scaled by -2 is -1: stored 0, and the z of the unit vector is 0: stored 0.5
        ASSERT_TRUE( ScaleTexel( 192, 128, 255, -2.0f, texel ) );
        ASSERT_TRUE( Within( texel[ 0 ], 0, 1 ) && Within( texel[ 1 ], 127, 1 ) && Within( texel[ 2 ], 128, 1 ) && 200 == texel[ 3 ] );

        // scale 1 keeps a unit normal (0.6, 0, 0.8)
        ASSERT_TRUE( ScaleTexel( 204, 128, 230, 1.0f, texel ) );
        ASSERT_TRUE( Within( texel[ 0 ], 204, 1 ) && Within( texel[ 1 ], 128, 1 ) && Within( texel[ 2 ], 230, 1 ) );

        // scale 0 flattens it
        ASSERT_TRUE( ScaleTexel( 204, 128, 230, 0.0f, texel ) );
        ASSERT_TRUE( Within( texel[ 0 ], 128, 1 ) && Within( texel[ 2 ], 255, 1 ) );

        // a picture of one channel has no normal
        CTextureBaker::TPixelMapVector sources;
        sources.push_back( MakePicture( 2, 2, 10, 20, 30, 40 ) );
        CAssetTexture single;
        single.m_operations.push_back( CTextureOperation::ExtractChannel( 0 ) );
        single.m_operations.push_back( CTextureOperation::NormalScale( 1.0f ) );
        IMAGE::TPixelMapPtr result;
        CORE::CString problem;
        ASSERT_FALSE( CTextureBaker::ApplyOperations( single, sources, result, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain detail layer: removing grass types renumbers the detail layers and counts them in the summary" )
    try
    {
        CAssetScene scene;
        for ( UInt32 g=0; g<4; ++g )
        {
            CAssetGrassType grass;
            grass.name = "Grass" + CORE::UInt32ToString( g );
            scene.m_grassTypes.push_back( grass );
        }
        CAssetTerrain terrain;
        terrain.name = "Fields";
        terrain.columns = 3;
        terrain.rows = 3;
        terrain.heightFile = "work/terrain/fields.r16";
        for ( Int32 g=0; g<4; ++g )
            terrain.details.push_back( MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT, g ) );
        terrain.details.push_back( MakeDetailLayer( CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE, -1 ) );
        scene.m_terrains.push_back( terrain );

        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 1 == summary.terrainCount && 5 == summary.terrainDetailLayerCount && 4 == summary.grassTypeCount );
        CORE::CDataNode summaryNode( "summary", GUCEF_DATATYPE_OBJECT );
        summary.Serialize( summaryNode );
        ASSERT_TRUE( 5 == summaryNode.GetAttributeValueOrChildValueByName( "terrainDetailLayers" ).AsUInt32( 0 ) );

        CAssetScene::TUInt32Set removed;
        removed.insert( 1 );
        removed.insert( 2 );
        ASSERT_TRUE( 2 == scene.RemoveGrassTypes( removed ) );
        ASSERT_TRUE( 2 == scene.m_grassTypes.size() && scene.m_grassTypes[ 0 ].name == "Grass0" && scene.m_grassTypes[ 1 ].name == "Grass3" );
        const CAssetTerrainDetailLayer::TDetailLayerVector& details = scene.m_terrains[ 0 ].details;
        ASSERT_TRUE( 5 == details.size() && 0 == details[ 0 ].grassType && -1 == details[ 1 ].grassType && -1 == details[ 2 ].grassType &&
                     1 == details[ 3 ].grassType && -1 == details[ 4 ].grassType );

        // nothing to remove changes nothing
        ASSERT_TRUE( 0 == scene.RemoveGrassTypes( CAssetScene::TUInt32Set() ) && 1 == scene.m_terrains[ 0 ].details[ 3 ].grassType );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
