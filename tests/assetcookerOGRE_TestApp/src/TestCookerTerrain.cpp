/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker plugin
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

#include "AssetConverterLib_CTextureBaker.h"
#include "assetcookerOGRE_CTerrainCooker.h"
#include "pluginglueOGRE_CTerrainDefinition.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookerTerrain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using GUCEF::ASSETCOOKER::OGRE::CTerrainCooker;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const CORE::CString LevelFolder = "pack/Fx/Level/";

/** Writes an 8 bit grey PNG through the VFS */
bool
WriteGreyPng( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const GUCEF::vector< UInt8 >& texels )
{
    const IMAGE::CPixelMap picture( &texels[ 0 ], width, height, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 );
    return CTextureBaker::SavePng( vfsPath, picture );
}

/** The texel (column, row) of a picture of the VFS, its first channel */
bool
ReadTexel( const CORE::CString& vfsPath, UInt32 expectedSize, UInt32 column, UInt32 row, UInt8& value )
{
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    if ( picture->GetWidthInPixels() != expectedSize || picture->GetHeightInPixels() != expectedSize )
        return false;
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    value = static_cast< const UInt8* >( picture->GetDataPtr() )[ ( row * expectedSize + column ) * channels ];
    return true;
}

/** The sample (column, row) of a height file of the VFS */
bool
ReadSample( const CORE::CString& vfsPath, UInt32 columns, UInt32 rows, UInt32 column, UInt32 row, UInt16& value )
{
    GUCEF::vector< UInt16 > samples;
    if ( !CAssetTerrain::ReadHeights( vfsPath, columns, rows, samples ) )
        return false;
    value = samples[ (size_t) row * columns + column ];
    return true;
}

/** The value of the DotScene property with the name, from the text of the scene; empty when the scene has none */
CORE::CString
FindProperty( const CORE::CString& sceneText, const CORE::CString& name )
{
    const CORE::CString key = "name=\"" + name + "\" data=\"";
    const Int32 at = sceneText.HasSubstr( key );
    if ( at < 0 )
        return CORE::CString::Empty;
    const CORE::CString rest = sceneText.CutChars( at + key.Length(), true );
    const Int32 end = rest.HasSubstr( "\"" );
    return end < 0 ? CORE::CString::Empty : rest.SubstrToIndex( end, true );
}

/**
 *  A level with a node "Land" that holds a 9 by 9 terrain of spacing 2 (samples 32768 + 100 * column, scale 0.01, bias -327.68, so the
 *  height is the column number) with 'layerCount' layers whose weights come from 'weightOf'. The layers have a material with
 *  a base colour texture when 'textured'.
 */
typedef UInt8 ( *TWeightFunction )( UInt32 layer, UInt32 column, UInt32 row );

void
BuildTerrainScene( CAssetScene& scene, const CORE::CString& caseFolder, UInt32 layerCount, TWeightFunction weightOf, bool textured, bool grass )
{
    const UInt32 root = scene.AddNode( "Land" );
    scene.rootNodes.push_back( root );
    scene.nodes[ root ].terrain = 0;

    const CORE::CString data = "work/" + caseFolder + "/data/";
    GUCEF::vector< UInt16 > samples;
    for ( UInt32 r=0; r<9; ++r )
        for ( UInt32 c=0; c<9; ++c )
            samples.push_back( (UInt16) ( 32768 + 100 * c ) );
    CAssetTerrain terrain;
    terrain.name = "Land";
    terrain.columns = 9;
    terrain.rows = 9;
    terrain.heightFile = data + "land.r16";
    terrain.heightScale = 0.01f;
    terrain.heightBias = -327.68f;
    terrain.spacing[ 0 ] = terrain.spacing[ 1 ] = 2.0f;
    terrain.columnAxis[ 0 ] = 1.0f; terrain.columnAxis[ 1 ] = 0.0f; terrain.columnAxis[ 2 ] = 0.0f;
    terrain.rowAxis[ 0 ] = 0.0f; terrain.rowAxis[ 1 ] = 0.0f; terrain.rowAxis[ 2 ] = 1.0f;
    terrain.upAxis[ 0 ] = 0.0f; terrain.upAxis[ 1 ] = 1.0f; terrain.upAxis[ 2 ] = 0.0f;
    CAssetTerrain::WriteHeights( terrain.heightFile, samples );

    for ( UInt32 l=0; l<layerCount; ++l )
    {
        CAssetTerrainLayer layer;
        layer.name = "L" + CORE::UInt32ToString( l );
        layer.repeatLength[ 0 ] = layer.repeatLength[ 1 ] = 4.0f;
        GUCEF::vector< UInt8 > texels;
        for ( UInt32 r=0; r<9; ++r )
            for ( UInt32 c=0; c<9; ++c )
                texels.push_back( weightOf( l, c, r ) );
        const CORE::CString weights = data + "weights" + CORE::UInt32ToString( l ) + ".png";
        WriteGreyPng( weights, 9, 9, texels );
        layer.weights.name = layer.name + " weights";
        layer.weights.sources.push_back( weights );
        layer.weights.usage = TEXTUREUSAGE_MASK;
        if ( textured )
        {
            const CORE::CString albedo = data + "albedo" + CORE::UInt32ToString( l ) + ".png";
            const CORE::CString normal = data + "normal" + CORE::UInt32ToString( l ) + ".png";
            WriteTestPng( albedo, 4, 4, (UInt8) ( 40 * l + 20 ), 100, 150, 255 );
            WriteTestPng( normal, 4, 4, 128, 128, 255, 255 );
            CAssetTexture albedoTexture;
            albedoTexture.name = "albedo" + CORE::UInt32ToString( l );
            albedoTexture.sources.push_back( albedo );
            CAssetTexture normalTexture;
            normalTexture.name = "normal" + CORE::UInt32ToString( l );
            normalTexture.sources.push_back( normal );
            normalTexture.usage = TEXTUREUSAGE_NORMAL;
            CAssetMaterial material;
            material.name = "M_" + layer.name;
            material.roughnessFactor = 0.25f;
            material.baseColorTexture = CAssetTextureReference( (Int32) scene.textures.size() );
            scene.textures.push_back( albedoTexture );
            material.normalTexture = CAssetTextureReference( (Int32) scene.textures.size() );
            scene.textures.push_back( normalTexture );
            layer.material = (Int32) scene.materials.size();
            scene.materials.push_back( material );
        }
        if ( grass && 1 == l )
        {
            CORE::CDataNode* list = layer.extras.AddChild( "grassTypes" );
            CORE::CDataNode* entry = list->AddChild( "0" );
            entry->SetAttribute( "grassType", "/Game/Grass/GT_Meadow.GT_Meadow" );
            entry->SetAttribute( "input", layer.name );
        }
        terrain.layers.push_back( layer );
    }
    scene.terrains.push_back( terrain );

    if ( grass )
    {
        CAssetGrassType meadow;
        meadow.name = "GT_Meadow";
        CAssetFoliageType blade;
        blade.name = "Blade";
        blade.mesh = "Content/F/SM_Grass.uasset";
        blade.density = 10.0f;
        meadow.varieties.push_back( blade );
        scene.grassTypes.push_back( meadow );
    }
}

UInt8 TwoLayerWeight( UInt32 layer, UInt32 column, UInt32 /*row*/ )
{
    if ( 0 == layer )
        return column >= 4 ? 0 : 255;
    if ( 1 == layer )
        return column >= 4 ? 255 : 0;
    return 0;
}

UInt8 SevenLayerWeight( UInt32 layer, UInt32 /*column*/, UInt32 /*row*/ )
{
    return (UInt8) ( 70 - 10 * layer );
}

/** The cooked terrain definition of the case "terrain"; its resource name and VFS path */
bool
LoadCooked( const CORE::CString& caseFolder, const CORE::CString& sceneText, PLUGINGLUE::OGRE::CTerrainDefinition& definition, CORE::CString& name )
{
    name = FindProperty( sceneText, "terrain" );
    if ( name.IsNULLOrEmpty() )
        return false;
    CORE::CString problem;
    return PLUGINGLUE::OGRE::CTerrainDefinition::Load( GetProfileDir( caseFolder ) + "/" + name, definition, problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookerTerrainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Terrain" );

    GUCEF_TESTFW_TESTCASE( "Terrain: the page layout of grids of the sizes of landscapes" )
    try
    {
        UInt32 q = 0, px = 0, pz = 0;
        CTerrainCooker::ComputePages( 2041, 2041, q, px, pz );
        ASSERT_TRUE( 512 == q && 4 == px && 4 == pz );
        CTerrainCooker::ComputePages( 505, 505, q, px, pz );
        ASSERT_TRUE( 512 == q && 1 == px && 1 == pz );
        CTerrainCooker::ComputePages( 1271, 1017, q, px, pz );
        ASSERT_TRUE( 512 == q && 3 == px && 2 == pz );
        CTerrainCooker::ComputePages( 4319, 4319, q, px, pz );
        ASSERT_TRUE( 512 == q && 9 == px && 9 == pz );
        CTerrainCooker::ComputePages( 127, 127, q, px, pz );
        ASSERT_TRUE( 128 == q && 1 == px && 1 == pz );
        CTerrainCooker::ComputePages( 9, 9, q, px, pz );
        ASSERT_TRUE( 8 == q && 1 == px && 1 == pz );
        CTerrainCooker::ComputePages( 2, 2, q, px, pz );
        ASSERT_TRUE( 2 == q && 1 == px && 1 == pz );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: weights are converted to the sequential blend of Ogre" )
    try
    {
        const UInt8 weights[ 3 ] = { 102, 102, 51 };
        const UInt8 noAlpha[ 3 ] = { 0, 0, 0 };
        UInt8 blend[ 2 ] = { 0, 0 };
        CTerrainCooker::ConvertWeights( weights, noAlpha, 3, blend );
        ASSERT_TRUE( 128 == blend[ 0 ] && 51 == blend[ 1 ] );

        // nothing painted: the base shows
        const UInt8 none[ 3 ] = { 0, 0, 0 };
        CTerrainCooker::ConvertWeights( none, noAlpha, 3, blend );
        ASSERT_TRUE( 0 == blend[ 0 ] && 0 == blend[ 1 ] );

        // only the top layer painted: it covers everything
        const UInt8 top[ 3 ] = { 0, 0, 7 };
        CTerrainCooker::ConvertWeights( top, noAlpha, 3, blend );
        ASSERT_TRUE( 0 == blend[ 0 ] && 255 == blend[ 1 ] );

        // an alpha layer keeps its own weight and takes no part in the share of the others
        const UInt8 alphaWeights[ 3 ] = { 100, 200, 51 };
        const UInt8 alphaFlags[ 3 ] = { 0, 0, 1 };
        CTerrainCooker::ConvertWeights( alphaWeights, alphaFlags, 3, blend );
        ASSERT_TRUE( 51 == blend[ 1 ] && 170 == blend[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the layers of a page: the smallest sums go beyond the limit, a page without weight keeps the first layer" )
    try
    {
        GUCEF::vector< Float64 > sums;
        for ( UInt32 l=0; l<7; ++l )
            sums.push_back( (Float64) ( 7 - l ) );
        GUCEF::vector< UInt32 > kept, dropped;
        CTerrainCooker::SelectLayers( sums, 5, kept, dropped );
        ASSERT_TRUE( 5 == kept.size() && 2 == dropped.size() && 5 == dropped[ 0 ] && 6 == dropped[ 1 ] );
        sums[ 1 ] = 0.0;
        CTerrainCooker::SelectLayers( sums, 5, kept, dropped );
        ASSERT_TRUE( 5 == kept.size() && 1 == dropped.size() && 6 == dropped[ 0 ] && 0 == kept[ 0 ] && 2 == kept[ 1 ] );
        const GUCEF::vector< Float64 > empty( 3, 0.0 );
        CTerrainCooker::SelectLayers( empty, 5, kept, dropped );
        ASSERT_TRUE( 1 == kept.size() && 0 == kept[ 0 ] && dropped.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a 9 by 9 terrain with 3 layers is cooked into a .gupterrain, a height file, a blend image, layer textures and the DotScene properties" )
    try
    {
        MakeWorkFolder( "terrain" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrain", 3, &TwoLayerWeight, true, true );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrain", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrain", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrain" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrain", sceneText, definition, name ) );
        ASSERT_TRUE( ReportHasFile( report, GetProfileDir( "terrain" ) + "/" + name ) );
        ASSERT_TRUE( 8 == definition.pageQuads && 1 == definition.pagesX && 1 == definition.pagesZ && 1 == definition.pages.size() );
        ASSERT_TRUE( 9 == definition.columns && 9 == definition.rows && Near( definition.spacing, 2.0f, 1.0e-6f ) );
        ASSERT_TRUE( Near( definition.heightScale, 0.01f, 1.0e-6f ) && Near( definition.heightBias, -327.68f, 1.0e-3f ) );
        ASSERT_TRUE( 3 == definition.layers.size() && "L0" == definition.layers[ 0 ].name && Near( definition.layers[ 0 ].repeat, 4.0f, 1.0e-6f ) );
        ASSERT_TRUE( 2 == definition.pages[ 0 ].layers.size() && 0 == definition.pages[ 0 ].layers[ 0 ] && 1 == definition.pages[ 0 ].layers[ 1 ] );
        ASSERT_TRUE( 1 == definition.pages[ 0 ].blend.size() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "left out of pages" ) );

        // the heights: copied, little endian, the height of a vertex is its column
        const CORE::CString heights = GetProfileDir( "terrain" ) + "/" + definition.heightFile;
        ASSERT_TRUE( ReportHasFile( report, heights ) );
        UInt16 sample = 0;
        ASSERT_TRUE( ReadSample( heights, 9, 9, 5, 3, sample ) && 32768 + 500 == sample );
        ASSERT_TRUE( ReadSample( heights, 9, 9, 0, 8, sample ) && 32768 == sample );

        // the blend image of the second layer: 255 where it is painted
        const CORE::CString blend = GetProfileDir( "terrain" ) + "/" + definition.pages[ 0 ].blend[ 0 ];
        UInt8 texel = 99;
        ASSERT_TRUE( ReportHasFile( report, blend ) );
        ASSERT_TRUE( ReadTexel( blend, 9, 3, 0, texel ) && 0 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 4, 0, texel ) && 255 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 8, 8, texel ) && 255 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 0, 8, texel ) && 0 == texel );

        // the layer textures: albedo with the specular (1 - roughness 0.25) in alpha, and the normal map
        UInt32 width = 0, height = 0;
        UInt8 first[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terrain" ) + "/" + definition.layers[ 1 ].albedoSpecular, width, height, first ) );
        ASSERT_TRUE( 4 == width && 4 == height && 60 == first[ 0 ] && 100 == first[ 1 ] && 150 == first[ 2 ] && ( first[ 3 ] >= 190 && first[ 3 ] <= 192 ) );
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terrain" ) + "/" + definition.layers[ 1 ].normalHeight, width, height, first ) );
        ASSERT_TRUE( 128 == first[ 0 ] && 128 == first[ 1 ] && 255 == first[ 2 ] && 255 == first[ 3 ] );

        // the grass type of the layer is linked by name to the foliage definition of the asset
        ASSERT_TRUE( !definition.foliageFile.IsNULLOrEmpty() && VfsFileExists( GetProfileDir( "terrain" ) + "/" + definition.foliageFile ) );
        ASSERT_TRUE( 1 == definition.layers[ 1 ].grassTypes.size() && "GT_Meadow" == definition.layers[ 1 ].grassTypes[ 0 ] && definition.layers[ 0 ].grassTypes.empty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "9 by 9 vertices, 8 quads per page, 1 by 1 page(s), 3 layer(s)" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: seven layers on one page with the limit of five: the two smallest are left out and reported once" )
    try
    {
        MakeWorkFolder( "terraincap" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terraincap", 7, &SevenLayerWeight, false, false );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terraincap", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terraincap", settings, report ) );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terraincap" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terraincap", sceneText, definition, name ) );
        ASSERT_TRUE( 7 == definition.layers.size() && 1 == definition.pages.size() );
        ASSERT_TRUE( 5 == definition.pages[ 0 ].layers.size() && 4 == definition.pages[ 0 ].blend.size() );
        ASSERT_TRUE( 4 == definition.pages[ 0 ].layers[ 4 ] );
        ASSERT_TRUE( 1 == definition.approximations.size() && definition.approximations[ 0 ].HasSubstr( "L5, L6" ) >= 0 );
        UInt32 reported = 0;
        const CConversionReport::TEntryVector& entries = report.GetEntries();
        for ( size_t e=0; e<entries.size(); ++e )
            for ( size_t i=0; i<entries[ e ].items.size(); ++i )
                if ( REPORTITEM_APPROXIMATION == entries[ e ].items[ i ].kind && entries[ e ].items[ i ].message.HasSubstr( "left out of pages" ) >= 0 )
                    ++reported;
        ASSERT_TRUE( 1 == reported );
        // without materials the layers get flat surfaces, reported
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "has no material" ) );
        UInt32 width = 0, height = 0;
        UInt8 first[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terraincap" ) + "/" + definition.layers[ 0 ].normalHeight, width, height, first ) );
        ASSERT_TRUE( 128 == first[ 0 ] && 255 == first[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a terrain whose columns run against +X is read mirrored and its node gets the offset" )
    try
    {
        MakeWorkFolder( "terrainmirror" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainmirror", 2, &TwoLayerWeight, false, false );
        scene.terrains[ 0 ].columnAxis[ 0 ] = -1.0f;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainmirror", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainmirror", settings, report ) );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrainmirror" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainmirror", sceneText, definition, name ) );
        UInt16 sample = 0;
        ASSERT_TRUE( ReadSample( GetProfileDir( "terrainmirror" ) + "/" + definition.heightFile, 9, 9, 0, 0, sample ) && 32768 + 800 == sample );
        ASSERT_TRUE( ReadSample( GetProfileDir( "terrainmirror" ) + "/" + definition.heightFile, 9, 9, 8, 0, sample ) && 32768 == sample );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"terrainOffsetX\"" ) >= 0 && FindProperty( sceneText, "terrainOffsetX" ).HasSubstr( "-16" ) >= 0 );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"terrainOffsetZ\"" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: axes the cooker cannot read are an error and no definition is written" )
    try
    {
        MakeWorkFolder( "terrainaxes" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainaxes", 2, &TwoLayerWeight, false, false );
        scene.terrains[ 0 ].upAxis[ 1 ] = 0.0f;
        scene.terrains[ 0 ].upAxis[ 2 ] = 1.0f;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainaxes", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        CookIntermediate( "terrainaxes", settings, report );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "terrain axes not supported" ) );
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrainaxes" ) + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( FindProperty( sceneText, "terrain" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a scene without a terrain writes no .gupterrain" )
    try
    {
        MakeWorkFolder( "terrainnone" );
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Empty" );
        scene.rootNodes.push_back( root );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainnone", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainnone", settings, report ) );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_INFO, "quads per page" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
