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

#include <exception>

#include "AssetConverterLib_CTextureBaker.h"
#include "assetcookerOGRE_CTerrainCooker.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#include "pluginglueOGRE_CTerrainDefinition.h"
#include "pluginglueOGRE_CGupTerrainSurface.h"
#include "pluginglueOGRE_CTerrainMeshBuilder.h"
#include "pluginglueOGRE_CGrassField.h"
#include "pluginglueOGRE_CGrassCellJob.h"
#include "gucefSFX_CFoliageDefinition.h"
#include "AssetConverterLib_CAssetMaterialGraph.h"
#include "AssetConverterLib_CMaterialGraphExporter.h"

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
using GUCEF::ASSETCOOKER::OGRECOMMON::CCookedAssetNames;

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

/** Writes an RGBA PNG of 2 by 2 texels through the VFS: 'texels' holds 16 bytes, row 0 first */
bool
WriteRgba2x2( const CORE::CString& vfsPath, const UInt8 texels[ 16 ] )
{
    const IMAGE::CPixelMap picture( texels, 2, 2, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    return CTextureBaker::SavePng( vfsPath, picture );
}

/** The texels of a picture of the VFS as RGBA (missing channels: 0, alpha 255) */
bool
ReadRgba( const CORE::CString& vfsPath, UInt32& width, UInt32& height, GUCEF::vector< UInt8 >& rgba )
{
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    width = picture->GetWidthInPixels();
    height = picture->GetHeightInPixels();
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    rgba.assign( (size_t) width * height * 4, 0 );
    for ( size_t t=0; t<(size_t) width * height; ++t )
    {
        rgba[ t * 4 + 3 ] = 255;
        for ( UInt32 c=0; c<channels && c<4; ++c )
            rgba[ t * 4 + c ] = texels[ t * channels + c ];
        if ( 1 == channels )
            rgba[ t * 4 + 1 ] = rgba[ t * 4 + 2 ] = rgba[ t * 4 ];
    }
    return true;
}

bool
NearByte( UInt8 value, Int32 expected, Int32 tolerance )
{
    const Int32 difference = (Int32) value - expected;
    return difference <= tolerance && difference >= -tolerance;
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

/** Painted weights of the alpha round trip: a base of 255 - 28 c, a second weight layer 28 c, a third layer 16 c (c: the column, 0..8) */
UInt8 AlphaScenePaint( UInt32 layer, UInt32 column, UInt32 /*row*/ )
{
    if ( 0 == layer )
        return (UInt8) ( 255 - 28 * column );
    if ( 1 == layer )
        return (UInt8) ( 28 * column );
    return (UInt8) ( 16 * column );
}

/**
 *  Cooks a 3 layer terrain whose layer 'alphaLayer' is an alpha layer (blend mode alpha, or 'noWeightBlend') painted by
 *  AlphaScenePaint(), loads the cooked definition and the blend images, and compares the shares that the runtime blend of
 *  CGupTerrainSurface::GetLayerWeights() gives per vertex with the shares expected from the painted weights: the layers that
 *  are not alpha layers normalised among themselves, then the alpha layer lerped over them with its painted value
 */
bool
CheckAlphaRoundTrip( const CORE::CString& caseFolder, UInt32 alphaLayer, bool noWeightBlend, CORE::CString& problem )
{
    MakeWorkFolder( caseFolder );
    CAssetScene scene;
    BuildTerrainScene( scene, caseFolder, 3, &AlphaScenePaint, false, false );
    if ( noWeightBlend )
        scene.terrains[ 0 ].layers[ alphaLayer ].noWeightBlend = true;
    else
        scene.terrains[ 0 ].layers[ alphaLayer ].blendMode = TERRAINBLEND_ALPHA;
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
    {
        problem = "the intermediate cannot be made";
        return false;
    }
    settings.assets.push_back( asset );
    CConversionReport report;
    if ( !CookIntermediate( caseFolder, settings, report ) || report.HasFailures() )
    {
        problem = "the cook failed";
        return false;
    }
    const CORE::CString sceneText = ReadVfsText( GetProfileDir( caseFolder ) + "/" + LevelFolder + "Level.scene" );
    PLUGINGLUE::OGRE::CTerrainDefinition definition;
    CORE::CString name;
    if ( !LoadCooked( caseFolder, sceneText, definition, name ) || 3 != definition.layers.size() || 1 != definition.pages.size() ||
         3 != definition.pages[ 0 ].GetLayers().size() || 2 != definition.pages[ 0 ].GetBlend().size() )
    {
        problem = "the cooked definition has no 3 layers on one page";
        return false;
    }
    UInt32 modes[ 3 ];
    Float32 heights[ 3 ] = { 1.0f, 1.0f, 1.0f };
    Float32 transitions[ 3 ] = { 0.1f, 0.1f, 0.1f };
    for ( UInt32 l=0; l<3; ++l )
    {
        const bool isAlpha = l == alphaLayer;
        if ( isAlpha != ( PLUGINGLUE::OGRE::CTerrainDefinition::BlendAlpha == definition.layers[ l ].GetBlend() ) )
        {
            problem = "the blend name of layer " + CORE::UInt32ToString( l ) + " is " + definition.layers[ l ].GetBlend();
            return false;
        }
        modes[ l ] = PLUGINGLUE::OGRE::CGupTerrainSurface::GetBlendMode( definition.layers[ l ].GetBlend() );
    }
    for ( UInt32 row=0; row<9; ++row )
    {
        for ( UInt32 column=0; column<9; ++column )
        {
            Float32 blend[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 k=1; k<3; ++k )
            {
                UInt8 texel = 0;
                if ( !ReadTexel( GetProfileDir( caseFolder ) + "/" + definition.pages[ 0 ].GetBlend()[ k - 1 ], 9, column, row, texel ) )
                {
                    problem = "a blend image cannot be read";
                    return false;
                }
                blend[ k ] = texel / 255.0f;
            }
            Float32 shares[ 3 ];
            PLUGINGLUE::OGRE::CGupTerrainSurface::GetLayerWeights( 3, blend, modes, heights, transitions, shares );

            Float64 painted[ 3 ];
            Float64 total = 0.0;
            for ( UInt32 l=0; l<3; ++l )
            {
                painted[ l ] = AlphaScenePaint( l, column, row );
                if ( l != alphaLayer )
                    total += painted[ l ];
            }
            const Float64 alpha = painted[ alphaLayer ] / 255.0;
            for ( UInt32 l=0; l<3; ++l )
            {
                const Float64 expected = l == alphaLayer ? alpha : ( total > 0.0 ? painted[ l ] / total : ( 0 == l ? 1.0 : 0.0 ) ) * ( 1.0 - alpha );
                if ( fabs( expected - shares[ l ] ) > 0.01 )
                {
                    problem = "column " + CORE::UInt32ToString( column ) + " layer " + CORE::UInt32ToString( l ) + ": expected " + CORE::DoubleToString( expected ) + " got " + CORE::DoubleToString( shares[ l ] );
                    return false;
                }
            }
        }
    }
    return true;
}

/** The cooked definition of the case "terrain" as the raw document: the keys that CTerrainDefinition does not read are in it */
bool
LoadCookedDocument( const CORE::CString& caseFolder, const CORE::CString& definitionName, CORE::CDataNode& document )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( document, GetProfileDir( caseFolder ) + "/" + definitionName, "json" );
}

/** The grass map entry of the document with the grass type name; GUCEF_NULL for none */
const CORE::CDataNode*
FindGrassMap( const CORE::CDataNode& document, const CORE::CString& grassType )
{
    const CORE::CDataNode* maps = document.FindChild( "grassMaps" );
    if ( GUCEF_NULL == maps )
        return GUCEF_NULL;
    for ( const CORE::CDataNode* node = maps->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        if ( node->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == grassType )
            return node;
    return GUCEF_NULL;
}

/** The count of the children of a child node of the document */
UInt32
CountChildren( const CORE::CDataNode* node )
{
    UInt32 count = 0;
    if ( GUCEF_NULL != node )
        for ( const CORE::CDataNode* child = node->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
            ++count;
    return count;
}

/** The grass density of the lerp test: 0.75 of the weight of layer 0 and 0.25 of the weight of layer 1 at a vertex, in 0..255 */
UInt8
LerpDensity( UInt32 column, UInt32 row )
{
    const Float32 a = TwoLayerWeight( 0, column, row ) / 255.0f;
    const Float32 b = TwoLayerWeight( 1, column, row ) / 255.0f;
    return (UInt8) ( ( 0.75f * a + 0.25f * b ) * 255.0f + 0.5f );
}

/** Reads the picture of a resource name of the cooked profile (the user is the profile path) as RGBA, the way the runtime reads the layer pictures */
bool
ReadProfileColour( void* user, const CORE::CString& resourceName, const CORE::CString& /*group*/, GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem )
{
    if ( ReadRgba( *static_cast< const CORE::CString* >( user ) + resourceName, width, height, rgba ) )
        return true;
    problem = "cannot read " + resourceName;
    return false;
}

/** The same for an 8 bit grey picture (a blend image) */
bool
ReadProfileGrey( void* user, const CORE::CString& resourceName, const CORE::CString& /*group*/, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( *static_cast< const CORE::CString* >( user ) + resourceName, picture ) || picture.IsNULL() || picture->GetWidthInPixels() != picture->GetHeightInPixels() )
    {
        problem = "cannot read " + resourceName;
        return false;
    }
    size = picture->GetWidthInPixels();
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    bytes.resize( (size_t) size * size );
    for ( size_t t=0; t<bytes.size(); ++t )
        bytes[ t ] = texels[ t * channels ];
    return true;
}

/** The first channel of a square 8 bit picture of the VFS */
bool
ReadGreyBytes( const CORE::CString& vfsPath, GUCEF::vector< UInt8 >& bytes, UInt32& size )
{
    CORE::CString none, problem;
    return ReadProfileGrey( &none, vfsPath, CORE::CString::Empty, bytes, size, problem );
}

/** The foliage definition of a resource name of the cooked profile (the user is the profile path) */
bool
FindCookedFoliage( void* user, const CORE::CString& resourceName, SFX::CFoliageDefinition& out, CORE::CString& problem )
{
    return SFX::CFoliageDefinition::Load( *static_cast< const CORE::CString* >( user ) + resourceName, out, problem );
}

/** The number of instances of a batch inside the rectangle x0..x1, z0..z1 of the terrain, 'origin' is the origin of the batch */
UInt32
CountInstancesIn( const SFX::CInstanceBatchFile::SBatch& batch, Float32 x0, Float32 z0, Float32 x1, Float32 z1 )
{
    UInt32 count = 0;
    for ( size_t i=0; i<batch.transforms.size(); i+=SFX::CInstanceBatchFile::FloatsPerInstance )
    {
        const Float64 x = batch.origin[ 0 ] + batch.transforms[ i ];
        const Float64 z = batch.origin[ 2 ] + batch.transforms[ i + 2 ];
        if ( x >= x0 && x <= x1 && z >= z0 && z <= z1 )
            ++count;
    }
    return count;
}

/** The job of a cell of a detail source of a cooked terrain, set up the way CGrassField::StartJob() does */
void
PrepareDetailJob( PLUGINGLUE::OGRE::CGrassCellJob& job, const PLUGINGLUE::OGRE::CTerrainDefinition& definition, const PLUGINGLUE::OGRE::CGrassField::SSource& source,
                  const GUCEF::vector< UInt16 >& samples, const GUCEF::vector< UInt8 >& density, const GUCEF::vector< UInt8 >& holes, Float32 cellSize, Int32 cellX, Int32 cellZ )
{
    job.Reset();
    job.seedTerrain = definition.name;
    job.seedGrassType = source.seedName;
    job.variety = source.varieties[ 0 ];
    job.cellSize = cellSize;
    job.cellX = cellX;
    job.cellZ = cellZ;
    job.sampler = PLUGINGLUE::OGRE::CTerrainHeightSampler( definition, samples );
    job.spacing = definition.spacing;
    job.pageQuads = definition.pageQuads;
    job.pagesX = definition.pagesX;
    job.pagesZ = definition.pagesZ;
    job.holesPerQuad = definition.holesPerQuad;
    job.holeMinimum = definition.GetHoleMinimum();
    job.maxInstances = 0;
    PLUGINGLUE::OGRE::CGrassCellJob::SPage page;
    page.x = 0;
    page.z = 0;
    page.weights = GUCEF_NULL;
    page.holes = holes.empty() ? GUCEF_NULL : &holes;
    job.pages.push_back( page );
    job.detail = &density;
    job.detailResolution = source.detailResolution;
    job.detailExtent[ 0 ] = source.detailExtent[ 0 ];
    job.detailExtent[ 1 ] = source.detailExtent[ 1 ];
    job.detailAsCount = source.detailAsCount;
    job.detailScale = source.detailScale;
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
        ASSERT_TRUE( 3 == definition.layers.size() && "L0" == definition.layers[ 0 ].GetName() && Near( definition.layers[ 0 ].GetRepeat(), 4.0f, 1.0e-6f ) );
        ASSERT_TRUE( 2 == definition.pages[ 0 ].GetLayers().size() && 0 == definition.pages[ 0 ].GetLayers()[ 0 ] && 1 == definition.pages[ 0 ].GetLayers()[ 1 ] );
        ASSERT_TRUE( 1 == definition.pages[ 0 ].GetBlend().size() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "left out of pages" ) );

        // the heights: copied, little endian, the height of a vertex is its column
        const CORE::CString heights = GetProfileDir( "terrain" ) + "/" + definition.heightFile;
        ASSERT_TRUE( ReportHasFile( report, heights ) );
        UInt16 sample = 0;
        ASSERT_TRUE( ReadSample( heights, 9, 9, 5, 3, sample ) && 32768 + 500 == sample );
        ASSERT_TRUE( ReadSample( heights, 9, 9, 0, 8, sample ) && 32768 == sample );

        // the blend image of the second layer: 255 where it is painted
        const CORE::CString blend = GetProfileDir( "terrain" ) + "/" + definition.pages[ 0 ].GetBlend()[ 0 ];
        UInt8 texel = 99;
        ASSERT_TRUE( ReportHasFile( report, blend ) );
        ASSERT_TRUE( ReadTexel( blend, 9, 3, 0, texel ) && 0 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 4, 0, texel ) && 255 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 8, 8, texel ) && 255 == texel );
        ASSERT_TRUE( ReadTexel( blend, 9, 0, 8, texel ) && 0 == texel );

        // the layer textures: albedo with the specular (1 - roughness 0.25) in alpha, and the normal map
        UInt32 width = 0, height = 0;
        UInt8 first[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terrain" ) + "/" + definition.layers[ 1 ].GetAlbedoSpecular(), width, height, first ) );
        ASSERT_TRUE( 4 == width && 4 == height && 60 == first[ 0 ] && 100 == first[ 1 ] && 150 == first[ 2 ] && ( first[ 3 ] >= 190 && first[ 3 ] <= 192 ) );
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terrain" ) + "/" + definition.layers[ 1 ].GetNormalHeight(), width, height, first ) );
        ASSERT_TRUE( 128 == first[ 0 ] && 128 == first[ 1 ] && 255 == first[ 2 ] && 255 == first[ 3 ] );

        // the grass type of the layer is linked by name to the foliage definition of the asset
        ASSERT_TRUE( !definition.foliageFile.IsNULLOrEmpty() && VfsFileExists( GetProfileDir( "terrain" ) + "/" + definition.foliageFile ) );
        ASSERT_TRUE( 1 == definition.layers[ 1 ].GetGrassTypes().size() && "GT_Meadow" == definition.layers[ 1 ].GetGrassTypes()[ 0 ] && definition.layers[ 0 ].GetGrassTypes().empty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "9 by 9 vertices, 8 quads per page, 1 by 1 page(s), 3 layer(s)" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: seven layers on one page with the setting terrainMaxLayers 5: the two smallest are left out and reported once" )
    try
    {
        MakeWorkFolder( "terraincap" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terraincap", 7, &SevenLayerWeight, false, false );
        CCookSettings settings;
        settings.settings.SetAttribute( "terrainMaxLayers", (UInt32) 5 );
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
        ASSERT_TRUE( 5 == definition.pages[ 0 ].GetLayers().size() && 4 == definition.pages[ 0 ].GetBlend().size() );
        ASSERT_TRUE( 4 == definition.pages[ 0 ].GetLayers()[ 4 ] );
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
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "terraincap" ) + "/" + definition.layers[ 0 ].GetNormalHeight(), width, height, first ) );
        ASSERT_TRUE( 128 == first[ 0 ] && 255 == first[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: without a setting there is no layer cap: seven layers stay on the page and no layer is reported as left out" )
    try
    {
        MakeWorkFolder( "terrainnocap" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainnocap", 7, &SevenLayerWeight, false, false );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainnocap", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainnocap", settings, report ) );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrainnocap" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainnocap", sceneText, definition, name ) );
        ASSERT_TRUE( 7 == definition.layers.size() && 1 == definition.pages.size() );
        ASSERT_TRUE( 7 == definition.pages[ 0 ].GetLayers().size() && 6 == definition.pages[ 0 ].GetBlend().size() );
        ASSERT_TRUE( definition.approximations.empty() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "left out of pages" ) );
        ASSERT_TRUE( 0 == definition.textureArraySize );

        // no limit as the function argument as well
        GUCEF::vector< Float64 > sums( 12, 1.0 );
        GUCEF::vector< UInt32 > kept, dropped;
        CTerrainCooker::SelectLayers( sums, 0, kept, dropped );
        ASSERT_TRUE( 12 == kept.size() && dropped.empty() );
        ASSERT_TRUE( 0 == CTerrainCooker::DefaultMaxLayers );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: an alpha layer is cooked as blend name alpha with its painted alpha as blend image, the other layers convert without it, textureArraySize is written" )
    try
    {
        MakeWorkFolder( "terrainalpha" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainalpha", 3, &AlphaScenePaint, false, false );
        scene.terrains[ 0 ].layers[ 2 ].blendMode = TERRAINBLEND_ALPHA;
        scene.terrains[ 0 ].layers[ 1 ].blendMode = TERRAINBLEND_HEIGHT;
        CCookSettings settings;
        settings.settings.SetAttribute( "terrainTextureArraySize", (UInt32) 64 );
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainalpha", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainalpha", settings, report ) );

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrainalpha" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainalpha", sceneText, definition, name ) );
        ASSERT_TRUE( 64 == definition.textureArraySize );
        ASSERT_TRUE( 3 == definition.layers.size() && 3 == definition.pages[ 0 ].GetLayers().size() );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CTerrainDefinition::BlendWeight == definition.layers[ 0 ].GetBlend() );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CTerrainDefinition::BlendHeight == definition.layers[ 1 ].GetBlend() );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CTerrainDefinition::BlendAlpha == definition.layers[ 2 ].GetBlend() );

        // the alpha layer: its painted value, 16 c; the second layer: 28 c over the two non alpha layers = 28 c / 255 of the sequential blend
        UInt8 texel = 0;
        const CORE::CString second = GetProfileDir( "terrainalpha" ) + "/" + definition.pages[ 0 ].GetBlend()[ 0 ];
        const CORE::CString alphaImage = GetProfileDir( "terrainalpha" ) + "/" + definition.pages[ 0 ].GetBlend()[ 1 ];
        ASSERT_TRUE( ReadTexel( alphaImage, 9, 5, 2, texel ) && 80 == texel );
        ASSERT_TRUE( ReadTexel( alphaImage, 9, 0, 2, texel ) && 0 == texel );
        ASSERT_TRUE( ReadTexel( alphaImage, 9, 8, 8, texel ) && 128 == texel );
        ASSERT_TRUE( ReadTexel( second, 9, 5, 2, texel ) && 140 == texel );
        ASSERT_TRUE( ReadTexel( second, 9, 8, 0, texel ) && 224 == texel );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the pictures of the layers get compressed slices of one size with mipmaps; the setting terrainLayerSlices turns them off" )
    try
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const CORE::CString plugin( "$MODULEDIR$/imgcompresspluginSQUISH" ), group( "cookedrenderingcompressors" );
        ASSERT_TRUE( pluginControl.AddPluginFromDir( plugin + "_d", group, true ) || pluginControl.AddPluginFromDir( plugin, group, true ) );
        // the group of the rendering tests, which use the plugin after this and unload it: a plugin that is added to a group again is in it twice
        for ( UInt32 run=0; run<2; ++run )
        {
            const CORE::CString folder = "terrainslices" + CORE::UInt32ToString( run );
            MakeWorkFolder( folder );
            CAssetScene scene;
            BuildTerrainScene( scene, folder, 3, &TwoLayerWeight, true, false );
            // the first two layers have a roughness texture, the normals of the first one lose their relief at the size of the slices
            const CORE::CString data = "work/" + folder + "/data/";
            ASSERT_TRUE( WriteTestPng( data + "mask.png", 64, 64, 255, 77, 0, 255 ) && WriteReliefPng( data + "normal0.png", 64, 80 ) );
            CAssetTexture mask;
            mask.name = "mask";
            mask.usage = TEXTUREUSAGE_MASK;
            mask.sources.push_back( data + "mask.png" );
            for ( UInt32 l=0; l<2; ++l )
            {
                CAssetMaterial& material = scene.materials[ scene.terrains[ 0 ].layers[ l ].material ];
                material.roughnessFactor = 1.0f;
                material.metallicRoughnessTexture = CAssetTextureReference( (Int32) scene.textures.size() );
            }
            scene.textures.push_back( mask );
            CCookSettings settings;
            settings.profile = CCookProfile( "web" );
            settings.profile.name = "desktop";      // the folder that LoadCooked() reads
            settings.settings.SetAttribute( "terrainTextureArraySize", (UInt32) 32 );
            settings.settings.SetAttribute( "terrainLayerSlices", 0 == run );
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, folder, "Fx/Level.tscn", asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( CookIntermediate( folder, settings, report ) && !report.HasFailures() );
            const CORE::CString profileDir = GetProfileDir( folder );
            PLUGINGLUE::OGRE::CTerrainDefinition definition;
            CORE::CString name;
            ASSERT_TRUE( LoadCooked( folder, ReadVfsText( profileDir + "/" + LevelFolder + "Level.scene" ), definition, name ) && 3 == definition.layers.size() );
            if ( 3 != definition.layers.size() )
                continue;
            for ( size_t l=0; l<definition.layers.size(); ++l )
            {
                const PLUGINGLUE::OGRE::CTerrainDefinition::CLayer& layer = definition.layers[ l ];
                ASSERT_TRUE( ( 1 == run ) == layer.GetAlbedoSpecularSlice().IsNULLOrEmpty() && ( 1 == run ) == layer.GetNormalHeightSlice().IsNULLOrEmpty() );
                ASSERT_TRUE( ( 1 == run || layer.GetSurface().IsNULLOrEmpty() ) == layer.GetSurfaceSlice().IsNULLOrEmpty() && VfsFileExists( profileDir + "/" + layer.GetAlbedoSpecular() ) );
                if ( 1 == run )
                    continue;
                ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + layer.GetAlbedoSpecularSlice() ) );
                CORE::CDynamicBuffer bytes;
                ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, profileDir + "/" + layer.GetAlbedoSpecularSlice(), "rb" ) );
                CORE::CDynamicBufferAccess access( &bytes, false );
                IMAGE::CDdsFile dds;
                ASSERT_TRUE( dds.Load( access ) && 32 == dds.GetWidth() && 32 == dds.GetHeight() && 6 == dds.GetMipCount() );
                ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_BC3_SRGB == dds.GetFormat() );
            }
            if ( 0 == run )
            {
                // green is the roughness
                UInt32 width = 0, height = 0;
                GUCEF::vector< UInt8 > relief, even;
                ASSERT_TRUE( ReadRgba( profileDir + "/" + definition.layers[ 0 ].GetSurfaceSlice(), width, height, relief ) && 32 == width && 32 == height );
                ASSERT_TRUE( ReadRgba( profileDir + "/" + definition.layers[ 1 ].GetSurfaceSlice(), width, height, even ) );
                ASSERT_TRUE( !relief.empty() && !even.empty() && NearByte( even[ 1 ], 77, 6 ) && relief[ 1 ] > even[ 1 ] + 40 );
            }
            if ( 0 == run )
                ASSERT_TRUE( definition.layers[ 0 ].GetAlbedoSpecularSlice() != definition.layers[ 1 ].GetAlbedoSpecularSlice() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: cooked alpha layer blends equal the runtime layer weights (CGupTerrainSurface::GetLayerWeights): alpha on top, alpha in the middle, no weight blend" )
    try
    {
        CORE::CString problem;
        ASSERT_TRUE( CheckAlphaRoundTrip( "terrainalphatop", 2, false, problem ) );
        ASSERT_TRUE( problem.IsNULLOrEmpty() );
        ASSERT_TRUE( CheckAlphaRoundTrip( "terrainalphamid", 1, false, problem ) );
        ASSERT_TRUE( CheckAlphaRoundTrip( "terrainalphanowb", 2, true, problem ) );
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

    GUCEF_TESTFW_TESTCASE( "Terrain: a derived metallic roughness texture is baked before use: specular, surface, height and a flipped normal of the layer textures" )
    try
    {
        MakeWorkFolder( "terrainsurface" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainsurface", 2, &TwoLayerWeight, true, false );
        const CORE::CString data = "work/terrainsurface/data/";

        // 2 by 2 pictures: base colour, a mask (R metallic, A smoothness), occlusion, a normal map, a height picture
        WriteTestPng( data + "albedo1.png", 2, 2, 60, 100, 150, 255 );
        const UInt8 mask[ 16 ] = { 0, 0, 0, 0,   100, 0, 0, 64,   200, 0, 0, 128,   255, 0, 0, 255 };
        ASSERT_TRUE( WriteRgba2x2( data + "mask.png", mask ) );
        WriteTestPng( data + "occlusion.png", 2, 2, 200, 200, 200, 255 );
        WriteTestPng( data + "normal1.png", 2, 2, 200, 128, 255, 255 );
        GUCEF::vector< UInt8 > heightTexels( 4, 77 );
        ASSERT_TRUE( WriteGreyPng( data + "height1.png", 2, 2, heightTexels ) );

        // metallic roughness of the mask: B = R (metallic), G = 1 - (0.2 + 0.4 A) (roughness of a remapped smoothness)
        CAssetTexture packed;
        packed.name = "mask metallic roughness";
        packed.sources.push_back( data + "mask.png" );
        packed.usage = TEXTUREUSAGE_MASK;
        const Int32 packSources[ 4 ] = { -1, 0, 0, -1 };
        const UInt32 packChannels[ 4 ] = { 0, 3, 0, 3 };
        packed.operations.push_back( CTextureOperation::Pack( packSources, packChannels ) );
        packed.operations.push_back( CTextureOperation::ScaleBias( 0x2, 0.4f, 0.2f ) );
        packed.operations.push_back( CTextureOperation::Invert( 0x2 ) );
        // the conversion bakes the texel operations before the intermediate is written: the intermediate references the baked picture
        {
            IMAGE::TPixelMapPtr maskPicture, bakedPicture;
            CORE::CString problem;
            ASSERT_TRUE( CTextureBaker::LoadPicture( packed.sources[ 0 ], maskPicture, problem ) );
            CTextureBaker::TPixelMapVector bakeSources;
            bakeSources.push_back( maskPicture );
            ASSERT_TRUE( CTextureBaker::ApplyOperations( packed, bakeSources, bakedPicture, problem ) && !bakedPicture.IsNULL() );
            if ( !bakedPicture.IsNULL() )
                ASSERT_TRUE( CTextureBaker::SavePng( data + "mask_metallic_roughness.png", *bakedPicture ) );
            packed.bakedPath = data + "mask_metallic_roughness.png";
        }
        CAssetTexture occlusion;
        occlusion.name = "occlusion";
        occlusion.sources.push_back( data + "occlusion.png" );
        occlusion.usage = TEXTUREUSAGE_MASK;

        scene.materials[ scene.terrains[ 0 ].layers[ 0 ].material ].metallicFactor = 0.0f;     // a dielectric without textures: no surface texture
        CAssetMaterial& material = scene.materials[ scene.terrains[ 0 ].layers[ 1 ].material ];
        material.roughnessFactor = 1.0f;
        material.metallicFactor = 1.0f;
        material.metallicRoughnessTexture = CAssetTextureReference( (Int32) scene.textures.size() );
        scene.textures.push_back( packed );
        material.occlusionTexture = CAssetTextureReference( (Int32) scene.textures.size() );
        scene.textures.push_back( occlusion );
        material.normalTexture.scale = -1.0f;
        CAssetTerrainLayer& layer = scene.terrains[ 0 ].layers[ 1 ];
        layer.height.name = "height1";
        layer.height.sources.push_back( data + "height1.png" );
        layer.height.usage = TEXTUREUSAGE_MASK;
        layer.blendMode = TERRAINBLEND_HEIGHTTRANSITION;
        layer.heightTransition = 0.2f;
        layer.offset[ 0 ] = 1.5f;
        layer.repeatLength[ 1 ] = 6.0f;

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainsurface", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainsurface", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString profile = GetProfileDir( "terrainsurface" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainsurface", sceneText, definition, name ) );
        ASSERT_TRUE( name.HasSubstr( ".gupterrain.json" ) > 0 );
        ASSERT_TRUE( 2 == definition.layers.size() );
        const PLUGINGLUE::OGRE::CTerrainDefinition::CLayer& cooked = definition.layers[ 1 ];
        ASSERT_TRUE( cooked.GetBlend() == PLUGINGLUE::OGRE::CTerrainDefinition::BlendHeightTransition && Near( cooked.GetHeightTransition(), 0.2f ) );
        ASSERT_TRUE( Near( cooked.GetOffset( 0 ), 1.5f ) && Near( cooked.GetRepeat(), 4.0f ) && Near( cooked.GetRepeatZ(), 6.0f ) );
        ASSERT_TRUE( definition.layers[ 0 ].GetSurface().IsNULLOrEmpty() );
        ASSERT_FALSE( cooked.GetSurface().IsNULLOrEmpty() );

        // the specular of albedo_specular is 1 - roughness = the remapped smoothness of the mask
        UInt32 width = 0, height = 0;
        GUCEF::vector< UInt8 > rgba;
        ASSERT_TRUE( ReadRgba( profile + cooked.GetAlbedoSpecular(), width, height, rgba ) && 2 == width && 2 == height );
        ASSERT_TRUE( NearByte( rgba[ 3 ], 51, 1 ) && NearByte( rgba[ 7 ], 77, 1 ) && NearByte( rgba[ 11 ], 102, 1 ) && NearByte( rgba[ 15 ], 153, 1 ) );
        ASSERT_TRUE( 60 == rgba[ 0 ] && 100 == rgba[ 1 ] && 150 == rgba[ 2 ] );

        // the surface: R metallic, G roughness, B occlusion
        ASSERT_TRUE( ReadRgba( profile + cooked.GetSurface(), width, height, rgba ) && 2 == width && 2 == height );
        ASSERT_TRUE( 0 == rgba[ 0 ] && 100 == rgba[ 4 ] && 200 == rgba[ 8 ] && 255 == rgba[ 12 ] );
        ASSERT_TRUE( NearByte( rgba[ 1 ], 255 - 51, 1 ) && NearByte( rgba[ 13 ], 255 - 153, 1 ) );
        ASSERT_TRUE( 200 == rgba[ 2 ] && 200 == rgba[ 14 ] );

        // normal_height: x flipped by the normal scale -1, y and z kept, the height in A
        ASSERT_TRUE( ReadRgba( profile + cooked.GetNormalHeight(), width, height, rgba ) && 2 == width && 2 == height );
        ASSERT_TRUE( NearByte( rgba[ 0 ], 55, 1 ) && NearByte( rgba[ 1 ], 128, 1 ) && 77 == rgba[ 3 ] );
        ASSERT_TRUE( rgba[ 2 ] > 200 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a grid of unequal spacing is resampled to the smaller spacing" )
    try
    {
        UInt32 columns = 0, rows = 0;
        Float32 spacing = 0.0f;
        CTerrainCooker::ComputeSquareGrid( 3, 2, 1.0f, 2.0f, columns, rows, spacing );
        ASSERT_TRUE( 3 == columns && 3 == rows && Near( spacing, 1.0f ) );
        GUCEF::vector< Float32 > source, out;
        const Float32 values[ 6 ] = { 0.0f, 10.0f, 20.0f, 100.0f, 110.0f, 120.0f };
        source.assign( values, values + 6 );
        CTerrainCooker::ResampleToSquare( source, 3, 2, 1.0f, 2.0f, 3, 3, 1.0f, false, false, out );
        ASSERT_TRUE( 9 == out.size() && Near( out[ 0 ], 0.0f ) && Near( out[ 3 ], 50.0f ) && Near( out[ 5 ], 70.0f ) && Near( out[ 8 ], 120.0f ) );
        // nearest cells: 2 by 1 cells of 1 by 2 metres -> 2 by 2 cells of 1 metre
        const Float32 cellValues[ 2 ] = { 0.0f, 255.0f };
        source.assign( cellValues, cellValues + 2 );
        CTerrainCooker::ResampleToSquare( source, 2, 1, 1.0f, 2.0f, 2, 2, 1.0f, true, true, out );
        ASSERT_TRUE( 4 == out.size() && 0.0f == out[ 0 ] && 255.0f == out[ 1 ] && 0.0f == out[ 2 ] && 255.0f == out[ 3 ] );

        // a cooked 3 by 2 terrain of spacing (1, 2)
        MakeWorkFolder( "terrainaniso" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainaniso", 1, &TwoLayerWeight, false, false );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        GUCEF::vector< UInt16 > samples;
        for ( UInt32 r=0; r<2; ++r )
            for ( UInt32 c=0; c<3; ++c )
                samples.push_back( (UInt16) ( 1000 * r + 10 * c ) );
        terrain.columns = 3;
        terrain.rows = 2;
        terrain.spacing[ 0 ] = 1.0f;
        terrain.spacing[ 1 ] = 2.0f;
        terrain.heightFile = "work/terrainaniso/data/aniso.r16";
        CAssetTerrain::WriteHeights( terrain.heightFile, samples );
        terrain.layers[ 0 ].weights.sources.clear();
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainaniso", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainaniso", settings, report ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "is resampled to 3 by 3 vertices of spacing 1" ) );
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "terrainaniso" ) + "/" + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainaniso", sceneText, definition, name ) );
        ASSERT_TRUE( Near( definition.spacing, 1.0f ) && 3 == definition.columns && 3 == definition.rows );
        UInt16 sample = 0;
        ASSERT_TRUE( ReadSample( GetProfileDir( "terrainaniso" ) + "/" + definition.heightFile, 3, 3, 1, 1, sample ) && 510 == sample );
        ASSERT_TRUE( ReadSample( GetProfileDir( "terrainaniso" ) + "/" + definition.heightFile, 3, 3, 2, 2, sample ) && 1020 == sample );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: holes are cut per page, per quad and per vertex" )
    try
    {
        // a 5 by 5 grid in 2 by 2 pages of 2 quads: holes per quad (4 by 4 quads)
        GUCEF::vector< UInt8 > quads( 16, 0 ), page;
        quads[ 0 * 4 + 1 ] = 255;
        quads[ 3 * 4 + 2 ] = 255;
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 0, 0, page ) );
        ASSERT_TRUE( 4 == page.size() && 0 == page[ 0 ] && 255 == page[ 1 ] && 0 == page[ 2 ] && 0 == page[ 3 ] );
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 1, 1, page ) );
        ASSERT_TRUE( 4 == page.size() && 0 == page[ 0 ] && 0 == page[ 1 ] && 255 == page[ 2 ] && 0 == page[ 3 ] );
        ASSERT_FALSE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 1, 0, page ) );
        ASSERT_TRUE( 4 == page.size() && 0 == page[ 0 ] && 0 == page[ 3 ] );

        // holes per vertex (5 by 5): the vertex on the page border is in both pages
        GUCEF::vector< UInt8 > vertices( 25, 0 );
        vertices[ 2 * 5 + 2 ] = 255;
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( vertices, 5, 5, false, 2, 0, 0, page ) );
        ASSERT_TRUE( 9 == page.size() && 255 == page[ 8 ] && 0 == page[ 0 ] );
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( vertices, 5, 5, false, 2, 1, 1, page ) );
        ASSERT_TRUE( 9 == page.size() && 255 == page[ 0 ] && 0 == page[ 8 ] );
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( vertices, 5, 5, false, 2, 1, 0, page ) );
        ASSERT_TRUE( 255 == page[ 2 * 3 + 0 ] );
        // a page beyond the holes (padding) has none
        ASSERT_FALSE( CTerrainCooker::CutPageHoles( vertices, 5, 5, false, 2, 2, 2, page ) );

        // a cooked 9 by 9 terrain with one hole quad and a detail layer
        MakeWorkFolder( "terrainholes" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainholes", 2, &TwoLayerWeight, false, true );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainholes/data/";
        GUCEF::vector< UInt8 > holeTexels( 64, 0 );
        holeTexels[ 5 * 8 + 3 ] = 255;
        ASSERT_TRUE( WriteGreyPng( data + "holes.png", 8, 8, holeTexels ) );
        terrain.holes.name = "holes";
        terrain.holes.sources.push_back( data + "holes.png" );
        terrain.holes.usage = TEXTUREUSAGE_MASK;
        terrain.holesPerQuad = true;
        terrain.castShadows = false;
        terrain.maxPixelError = 5.0f;
        terrain.baseMapDistance = 1000.0f;
        GUCEF::vector< UInt8 > densityTexels( 16, 0 );
        for ( UInt32 j=0; j<4; ++j )
            for ( UInt32 i=0; i<4; ++i )
                densityTexels[ j * 4 + i ] = (UInt8) ( 10 * j + i );
        ASSERT_TRUE( WriteGreyPng( data + "density.png", 4, 4, densityTexels ) );
        CAssetTerrainDetailLayer detail;
        detail.name = "Meadow detail";
        detail.grassType = 0;
        detail.density.name = "density";
        detail.density.sources.push_back( data + "density.png" );
        detail.density.usage = TEXTUREUSAGE_MASK;
        detail.resolution = 4;
        detail.mode = CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE;
        detail.densityScale = 0.5f;
        detail.cullEnd = 50.0f;
        terrain.details.push_back( detail );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainholes", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainholes", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "terrainholes" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainholes", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) );
        ASSERT_TRUE( definition.holesPerQuad && !definition.castShadows && Near( definition.maxPixelError, 5.0f ) && Near( definition.compositeMapDistance, 1000.0f ) );
        ASSERT_TRUE( 1 == definition.pages.size() && !definition.pages[ 0 ].GetHoles().IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHasFile( report, profile + definition.pages[ 0 ].GetHoles() ) );
        UInt8 texel = 0;
        ASSERT_TRUE( ReadTexel( profile + definition.pages[ 0 ].GetHoles(), 8, 3, 5, texel ) && 255 == texel );
        ASSERT_TRUE( ReadTexel( profile + definition.pages[ 0 ].GetHoles(), 8, 4, 5, texel ) && 0 == texel );

        ASSERT_TRUE( 1 == definition.details.size() );
        const PLUGINGLUE::OGRE::CTerrainDefinition::CDetail& cooked = definition.details[ 0 ];
        ASSERT_TRUE( "GT_Meadow" == cooked.GetGrassType() && 4 == cooked.GetResolution() && cooked.GetMode() == PLUGINGLUE::OGRE::CTerrainDefinition::DensityCoverage );
        ASSERT_TRUE( Near( cooked.GetExtent( 0 ), 16.0f ) && Near( cooked.GetExtent( 1 ), 16.0f ) && Near( cooked.GetDensityScale(), 0.5f ) && Near( cooked.GetVisibleTo(), 50.0f ) );
        ASSERT_TRUE( ReportHasFile( report, profile + cooked.GetDensity() ) );
        ASSERT_TRUE( ReadTexel( profile + cooked.GetDensity(), 4, 1, 2, texel ) && 21 == texel );
        ASSERT_TRUE( ReadVfsText( profile + name ).HasSubstr( cooked.GetDensity() ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: CutPageWeights cuts the vertices of a page, 0 beyond the grid; FoliageOf names the foliage definition of an asset" )
    try
    {
        // a 5 by 5 grid in 2 by 2 pages of 2 quads: the value is 10 * row + column + 1
        GUCEF::vector< UInt8 > weights( 25 ), page;
        for ( UInt32 r=0; r<5; ++r )
            for ( UInt32 c=0; c<5; ++c )
                weights[ r * 5 + c ] = (UInt8) ( 10 * r + c + 1 );
        ASSERT_TRUE( CTerrainCooker::CutPageWeights( weights, 5, 5, 2, 0, 0, page ) );
        ASSERT_TRUE( 9 == page.size() && 1 == page[ 0 ] && 3 == page[ 2 ] && 21 == page[ 6 ] && 23 == page[ 8 ] );
        // the vertices on the border of the pages belong to both
        ASSERT_TRUE( CTerrainCooker::CutPageWeights( weights, 5, 5, 2, 1, 1, page ) );
        ASSERT_TRUE( 23 == page[ 0 ] && 25 == page[ 2 ] && 43 == page[ 6 ] && 45 == page[ 8 ] );
        ASSERT_TRUE( CTerrainCooker::CutPageWeights( weights, 5, 5, 2, 1, 0, page ) );
        ASSERT_TRUE( 3 == page[ 0 ] && 5 == page[ 2 ] && 23 == page[ 6 ] );
        // a page beyond the grid has no weight; a page over the edge has 0 beyond it
        ASSERT_FALSE( CTerrainCooker::CutPageWeights( weights, 5, 5, 2, 3, 3, page ) );
        ASSERT_TRUE( 9 == page.size() && 0 == page[ 0 ] && 0 == page[ 8 ] );
        ASSERT_TRUE( CTerrainCooker::CutPageWeights( weights, 5, 5, 4, 1, 0, page ) );
        ASSERT_TRUE( 25 == page.size() && 5 == page[ 0 ] && 0 == page[ 1 ] && 45 == page[ 20 ] && 0 == page[ 21 ] );
        // all zero weights: no weight
        GUCEF::vector< UInt8 > zero( 25, 0 );
        ASSERT_FALSE( CTerrainCooker::CutPageWeights( zero, 5, 5, 2, 0, 0, page ) );

        // the entries of the pages of a grass map keep their place through the data store: an empty entry is a page without grass
        MakeWorkFolder( "terrainpagesempty" );
        CORE::CDataNode tree( "grassMaps", GUCEF_DATATYPE_OBJECT );
        CORE::CString::StringVector entries, loaded;
        entries.push_back( "a.png" );
        entries.push_back( CORE::CString::Empty );
        entries.push_back( "layer:2" );
        ASSERT_TRUE( tree.SetValuesOfChildByName( "pages", entries ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/terrainpagesempty/pages.json", tree, "json", true ) );
        CORE::CDataNode reread;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( reread, "work/terrainpagesempty/pages.json", "json" ) );
        ASSERT_TRUE( reread.GetValuesOfChildByName( "pages", loaded ) && 3 == loaded.size() && "a.png" == loaded[ 0 ] && loaded[ 1 ].IsNULLOrEmpty() && "layer:2" == loaded[ 2 ] );

        // the foliage definition of a grass type asset is the one ASSETCOOKER::OGRECOMMON::CFoliageCook writes for that asset
        const CORE::CString foliage = ASSETCOOKER::OGRECOMMON::CCookedAssetNames::DataFileOf( "site/Pack", "Content/Grass/GT_Meadow.uasset", SFX::CFoliageDefinition::FileExtension, "json" );
        ASSERT_TRUE( "site/Pack/Content/Grass/GT_Meadow/GT_Meadow.gupfoliage.json" == foliage );
        ASSERT_TRUE( ASSETCOOKER::OGRECOMMON::CCookedAssetNames::DataFileOf( "site/Pack", CORE::CString::Empty, SFX::CFoliageDefinition::FileExtension, "json" ).IsNULLOrEmpty() );
        ASSERT_TRUE( ASSETCOOKER::OGRECOMMON::CCookedAssetNames::SceneOf( "site/Pack", "Content/Grass/GT_Meadow.uasset" ) == "site/Pack/Content/Grass/GT_Meadow/GT_Meadow.scene" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: grass maps are cooked into the grassMaps of the definition: a page picture per density map (a lerp of two layer weights), a layer reference, a link of a layer through the foliage of the grass type asset, unlinkable and empty maps are left out" )
    try
    {
        MakeWorkFolder( "terrainmaps" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainmaps", 3, &TwoLayerWeight, false, true );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainmaps/data/";

        // a grass type of another asset of the pack, grown on the lerp of the weights of layer 0 and 1 at every vertex
        GUCEF::vector< UInt8 > lerp;
        for ( UInt32 r=0; r<9; ++r )
            for ( UInt32 c=0; c<9; ++c )
                lerp.push_back( LerpDensity( c, r ) );
        ASSERT_TRUE( WriteGreyPng( data + "lerp.png", 9, 9, lerp ) );
        CAssetTerrainGrassMap lerpMap;
        lerpMap.grassType = "/Game/Grass/GT_Lerp.GT_Lerp";
        lerpMap.grassTypeVfsPath = "Content/Grass/GT_Lerp.uasset";
        lerpMap.input = "GrassTypes_0";
        lerpMap.density.name = "lerp";
        lerpMap.density.sources.push_back( data + "lerp.png" );
        lerpMap.density.usage = TEXTUREUSAGE_MASK;
        terrain.grassMaps.push_back( lerpMap );

        // the weights of layer 1: a layer reference to a grass type of the pack
        CAssetTerrainGrassMap layerMap;
        layerMap.grassType = "/Game/Grass/GT_Clover.GT_Clover";
        layerMap.grassTypeVfsPath = "Content/Grass/GT_Clover.uasset";
        layerMap.input = "GrassTypes_1";
        layerMap.layer = 1;
        terrain.grassMaps.push_back( layerMap );

        // a layer without weight on the terrain: no grass; a grass type that is not in the pack or the foliage: not cooked
        CAssetTerrainGrassMap emptyMap = layerMap;
        emptyMap.grassType = "/Game/Grass/GT_Empty.GT_Empty";
        emptyMap.grassTypeVfsPath = "Content/Grass/GT_Empty.uasset";
        emptyMap.layer = 2;
        terrain.grassMaps.push_back( emptyMap );
        CAssetTerrainGrassMap unlinked = layerMap;
        unlinked.grassType = "/Game/Grass/GT_Lost.GT_Lost";
        unlinked.grassTypeVfsPath.Clear();
        terrain.grassMaps.push_back( unlinked );

        // a grass type of the foliage of the level itself (no path in the pack) on the layer 0
        CAssetTerrainGrassMap local = layerMap;
        local.grassType = "/Game/Grass/GT_Meadow.GT_Meadow";
        local.grassTypeVfsPath.Clear();
        local.layer = 0;
        terrain.grassMaps.push_back( local );

        // the layer 0 lists a grass type of the pack in its extras
        {
            CORE::CDataNode* list = terrain.layers[ 0 ].extras.AddChild( "grassTypes" );
            CORE::CDataNode* entry = list->AddChild( "0" );
            entry->SetAttribute( "grassType", "/Game/Grass/GT_Lerp.GT_Lerp" );
            entry->SetAttribute( "vfsPath", "Content/Grass/GT_Lerp.uasset" );
        }

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainmaps", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainmaps", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "GT_Lost" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "has no weight on the terrain" ) );

        const CORE::CString profile = GetProfileDir( "terrainmaps" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainmaps", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) );

        // the runtime reads the definition as before: the grass keys it does not know do not disturb it
        ASSERT_TRUE( 3 == definition.layers.size() && 1 == definition.pages.size() && 2 == definition.pages[ 0 ].GetLayers().size() );
        ASSERT_TRUE( 1 == definition.layers[ 1 ].GetGrassTypes().size() && "GT_Meadow" == definition.layers[ 1 ].GetGrassTypes()[ 0 ] );

        CORE::CDataNode document;
        ASSERT_TRUE( LoadCookedDocument( "terrainmaps", name, document ) );
        const CORE::CDataNode* maps = document.FindChild( "grassMaps" );
        ASSERT_TRUE( 3 == CountChildren( maps ) );

        // the lerp map: foliage of the grass type asset, mode weight, the picture of the only page is the intermediate map
        const CORE::CDataNode* lerpNode = FindGrassMap( document, "GT_Lerp" );
        ASSERT_TRUE( GUCEF_NULL != lerpNode );
        ASSERT_TRUE( lerpNode->GetAttributeValueOrChildValueByName( "foliage" ).AsString().HasSubstr( "Content/Grass/GT_Lerp/GT_Lerp.gupfoliage.json" ) >= 0 );
        ASSERT_TRUE( "weight" == lerpNode->GetAttributeValueOrChildValueByName( "mode" ).AsString() );
        CORE::CString::StringVector pages;
        ASSERT_TRUE( lerpNode->GetValuesOfChildByName( "pages", pages ) && 1 == pages.size() && !pages[ 0 ].IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHasFile( report, profile + pages[ 0 ] ) );
        UInt8 texel = 0;
        for ( UInt32 r=0; r<9; ++r )
            for ( UInt32 c=0; c<9; ++c )
            {
                ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 9, c, r, texel ) );
                ASSERT_TRUE( lerp[ r * 9 + c ] == texel );
            }
        // 0.75 of layer 0 (255 for column < 4) and 0.25 of layer 1 (255 from column 4)
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 9, 0, 3, texel ) && NearByte( texel, 191, 1 ) );
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 9, 5, 3, texel ) && NearByte( texel, 64, 1 ) );

        // the layer reference: the page uses the layer
        const CORE::CDataNode* cloverNode = FindGrassMap( document, "GT_Clover" );
        ASSERT_TRUE( GUCEF_NULL != cloverNode );
        ASSERT_TRUE( cloverNode->GetAttributeValueOrChildValueByName( "foliage" ).AsString().HasSubstr( "Content/Grass/GT_Clover/GT_Clover.gupfoliage.json" ) >= 0 );
        ASSERT_TRUE( cloverNode->GetValuesOfChildByName( "pages", pages ) && 1 == pages.size() && "layer:1" == pages[ 0 ] );

        // the grass type of the foliage of the level itself
        const CORE::CDataNode* meadowNode = FindGrassMap( document, "GT_Meadow" );
        ASSERT_TRUE( GUCEF_NULL != meadowNode );
        ASSERT_TRUE( meadowNode->GetAttributeValueOrChildValueByName( "foliage" ).AsString().HasSubstr( "Level.gupfoliage.json" ) >= 0 );
        ASSERT_TRUE( meadowNode->GetValuesOfChildByName( "pages", pages ) && 1 == pages.size() && "layer:0" == pages[ 0 ] );
        ASSERT_TRUE( GUCEF_NULL == FindGrassMap( document, "GT_Empty" ) && GUCEF_NULL == FindGrassMap( document, "GT_Lost" ) );

        // the links of the layers: layer 0: the grass type of its extras and of the map that names it, layer 1: the meadow of its extras and the clover
        const CORE::CDataNode* layers = document.FindChild( "layers" );
        ASSERT_TRUE( GUCEF_NULL != layers && 3 == CountChildren( layers ) );
        const CORE::CDataNode* layer0 = layers->GetFirstChild();
        const CORE::CDataNode* layer1 = layer0->GetNext();
        const CORE::CDataNode* layer2 = layer1->GetNext();
        const CORE::CDataNode* links0 = layer0->FindChild( "grass" );
        ASSERT_TRUE( 2 == CountChildren( links0 ) );
        ASSERT_TRUE( links0->GetFirstChild()->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == "GT_Lerp" );
        ASSERT_TRUE( links0->GetFirstChild()->GetAttributeValueOrChildValueByName( "foliage" ).AsString().HasSubstr( "Content/Grass/GT_Lerp/GT_Lerp.gupfoliage.json" ) >= 0 );
        ASSERT_TRUE( links0->GetFirstChild()->GetNext()->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == "GT_Meadow" );
        const CORE::CDataNode* links1 = layer1->FindChild( "grass" );
        ASSERT_TRUE( 2 == CountChildren( links1 ) );
        ASSERT_TRUE( links1->GetFirstChild()->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == "GT_Meadow" );
        ASSERT_TRUE( links1->GetFirstChild()->GetNext()->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == "GT_Clover" );
        // a layer that has no weight on the terrain keeps the link of the grass type that grows on it
        const CORE::CDataNode* links2 = layer2->FindChild( "grass" );
        ASSERT_TRUE( 1 == CountChildren( links2 ) && links2->GetFirstChild()->GetAttributeValueOrChildValueByName( "grassType" ).AsString() == "GT_Empty" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a grass map of a grid of unequal spacing is resampled with the grid" )
    try
    {
        MakeWorkFolder( "terrainmapsaniso" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainmapsaniso", 1, &TwoLayerWeight, false, false );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainmapsaniso/data/";
        GUCEF::vector< UInt16 > samples;
        for ( UInt32 r=0; r<2; ++r )
            for ( UInt32 c=0; c<3; ++c )
                samples.push_back( (UInt16) ( 1000 * r + 10 * c ) );
        terrain.columns = 3;
        terrain.rows = 2;
        terrain.spacing[ 0 ] = 1.0f;
        terrain.spacing[ 1 ] = 2.0f;
        terrain.heightFile = data + "aniso.r16";
        CAssetTerrain::WriteHeights( terrain.heightFile, samples );
        terrain.layers[ 0 ].weights.sources.clear();
        const UInt8 densityTexels[ 6 ] = { 0, 100, 200, 50, 150, 250 };
        GUCEF::vector< UInt8 > density( densityTexels, densityTexels + 6 );
        ASSERT_TRUE( WriteGreyPng( data + "density.png", 3, 2, density ) );
        CAssetTerrainGrassMap map;
        map.grassType = "/Game/Grass/GT_Meadow.GT_Meadow";
        map.grassTypeVfsPath = "Content/Grass/GT_Meadow.uasset";
        map.input = "GrassTypes_0";
        map.density.name = "density";
        map.density.sources.push_back( data + "density.png" );
        map.density.usage = TEXTUREUSAGE_MASK;
        terrain.grassMaps.push_back( map );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainmapsaniso", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainmapsaniso", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "terrainmapsaniso" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainmapsaniso", sceneText, definition, name ) );
        ASSERT_TRUE( 3 == definition.columns && 3 == definition.rows && 2 == definition.pageQuads );
        CORE::CDataNode document;
        ASSERT_TRUE( LoadCookedDocument( "terrainmapsaniso", name, document ) );
        const CORE::CDataNode* node = FindGrassMap( document, "GT_Meadow" );
        CORE::CString::StringVector pages;
        ASSERT_TRUE( GUCEF_NULL != node && node->GetValuesOfChildByName( "pages", pages ) && 1 == pages.size() && !pages[ 0 ].IsNULLOrEmpty() );
        // the rows of the picture were 2 m apart, the grid is cooked at 1 m: row 1 is the mean of both rows
        UInt8 texel = 0;
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 3, 0, 0, texel ) && 0 == texel );
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 3, 1, 1, texel ) && NearByte( texel, 125, 1 ) );
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 3, 2, 2, texel ) && 250 == texel );
        ASSERT_TRUE( ReadTexel( profile + pages[ 0 ], 3, 0, 1, texel ) && NearByte( texel, 25, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the height of a layer from the extension GUCEF_terrain_layer of its material goes into A of normal_height: a constant, a channel of a texture" )
    try
    {
        MakeWorkFolder( "terrainheightext" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainheightext", 3, &TwoLayerWeight, true, false );
        const CORE::CString data = "work/terrainheightext/data/";

        // layer 0: a constant of 0.3 beside its normal texture; layer 1: the G channel of a 2 by 2 picture; layer 2: a constant and no normal texture
        {
            CAssetMaterial& material = scene.materials[ scene.terrains[ 0 ].layers[ 0 ].material ];
            CORE::CDataNode* extension = material.extensions.AddChild( "GUCEF_terrain_layer" );
            extension->SetAttribute( "heightConstant", 0.3f );
        }
        {
            const UInt8 height[ 16 ] = { 0, 10, 0, 255,   0, 100, 0, 255,   0, 200, 0, 255,   0, 250, 0, 255 };
            ASSERT_TRUE( WriteRgba2x2( data + "heightmap.png", height ) );
            CAssetTexture texture;
            texture.name = "heightmap";
            texture.sources.push_back( data + "heightmap.png" );
            texture.usage = TEXTUREUSAGE_MASK;
            CAssetMaterial& material = scene.materials[ scene.terrains[ 0 ].layers[ 1 ].material ];
            material.normalTexture = CAssetTextureReference();
            CORE::CDataNode* extension = material.extensions.AddChild( "GUCEF_terrain_layer" );
            extension->SetAttribute( "heightTexture", (Int32) scene.textures.size() );
            extension->SetAttribute( "heightChannel", (UInt32) 1 );
            scene.textures.push_back( texture );
        }
        {
            CAssetMaterial& material = scene.materials[ scene.terrains[ 0 ].layers[ 2 ].material ];
            material.normalTexture = CAssetTextureReference();
            CORE::CDataNode* extension = material.extensions.AddChild( "GUCEF_terrain_layer" );
            extension->SetAttribute( "heightConstant", 0.5f );
        }

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainheightext", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainheightext", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "terrainheightext" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name;
        ASSERT_TRUE( LoadCooked( "terrainheightext", sceneText, definition, name ) );
        ASSERT_TRUE( 3 == definition.layers.size() );
        UInt32 width = 0, height = 0;
        GUCEF::vector< UInt8 > rgba;
        // the constant: 0.3 * 255 = 76.5, the normal of the texture stays
        ASSERT_TRUE( ReadRgba( profile + definition.layers[ 0 ].GetNormalHeight(), width, height, rgba ) && width > 0 && height > 0 );
        ASSERT_TRUE( NearByte( rgba[ 3 ], 77, 1 ) && NearByte( rgba[ 0 ], 128, 1 ) && rgba[ 2 ] > 200 );
        // the G channel of the picture: 10, 100, 200, 250 (texels read in the order of the picture); no normal texture: a flat normal
        ASSERT_TRUE( ReadRgba( profile + definition.layers[ 1 ].GetNormalHeight(), width, height, rgba ) && width > 0 && height > 0 );
        ASSERT_TRUE( 2 == width && 2 == height && NearByte( rgba[ 3 ], 10, 1 ) && NearByte( rgba[ 7 ], 100, 1 ) && NearByte( rgba[ 11 ], 200, 1 ) && NearByte( rgba[ 15 ], 250, 1 ) );
        // a constant without a normal texture: a flat normal with the constant height
        ASSERT_TRUE( ReadRgba( profile + definition.layers[ 2 ].GetNormalHeight(), width, height, rgba ) );
        ASSERT_TRUE( NearByte( rgba[ 3 ], 128, 1 ) && NearByte( rgba[ 0 ], 128, 1 ) && rgba[ 2 ] > 250 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the hole threshold keeps the weights of the holes picture; a page has a hole from the threshold value" )
    try
    {
        // graded weights: the page keeps them, 'minimum' decides whether the page has a hole
        GUCEF::vector< UInt8 > quads( 16, 0 ), page;
        quads[ 1 ] = 150;
        quads[ 14 ] = 200;
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 0, 0, page ) );
        ASSERT_TRUE( 4 == page.size() && 150 == page[ 1 ] );
        ASSERT_FALSE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 0, 0, page, 171 ) );
        ASSERT_TRUE( CTerrainCooker::CutPageHoles( quads, 4, 4, true, 2, 1, 1, page, 171 ) && 200 == page[ 2 ] );

        // cooked: the weights stay in the picture, the definition carries the threshold
        MakeWorkFolder( "terrainholethreshold" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainholethreshold", 2, &TwoLayerWeight, false, false );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainholethreshold/data/";
        GUCEF::vector< UInt8 > holeTexels( 64, 0 );
        holeTexels[ 5 * 8 + 3 ] = 200;
        holeTexels[ 1 * 8 + 6 ] = 120;
        ASSERT_TRUE( WriteGreyPng( data + "holes.png", 8, 8, holeTexels ) );
        terrain.holes.name = "holes";
        terrain.holes.sources.push_back( data + "holes.png" );
        terrain.holes.usage = TEXTUREUSAGE_MASK;
        terrain.holesPerQuad = true;
        terrain.holeThreshold = 0.667f;

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainholethreshold", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainholethreshold", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "terrainholethreshold" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainholethreshold", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) && Near( definition.holeThreshold, 0.667f ) );
        ASSERT_TRUE( 1 == definition.pages.size() && !definition.pages[ 0 ].GetHoles().IsNULLOrEmpty() );
        UInt8 texel = 0;
        ASSERT_TRUE( ReadTexel( profile + definition.pages[ 0 ].GetHoles(), 8, 3, 5, texel ) && 200 == texel );
        ASSERT_TRUE( ReadTexel( profile + definition.pages[ 0 ].GetHoles(), 8, 6, 1, texel ) && 120 == texel );

        // above every weight: no hole, no picture
        terrain.holeThreshold = 0.9f;
        MakeWorkFolder( "terrainholethresholdhigh" );
        CAssetScene sceneHigh;
        BuildTerrainScene( sceneHigh, "terrainholethresholdhigh", 2, &TwoLayerWeight, false, false );
        CAssetTerrain& high = sceneHigh.terrains[ 0 ];
        ASSERT_TRUE( WriteGreyPng( "work/terrainholethresholdhigh/data/holes.png", 8, 8, holeTexels ) );
        high.holes = terrain.holes;
        high.holes.sources.assign( 1, "work/terrainholethresholdhigh/data/holes.png" );
        high.holesPerQuad = true;
        high.holeThreshold = 0.9f;
        CCookSettings settingsHigh;
        CCookSettings::SAsset assetHigh;
        ASSERT_TRUE( MakeIntermediate( sceneHigh, "terrainholethresholdhigh", "Fx/Level.tscn", assetHigh ) );
        settingsHigh.assets.push_back( assetHigh );
        CConversionReport reportHigh;
        ASSERT_TRUE( CookIntermediate( "terrainholethresholdhigh", settingsHigh, reportHigh ) );
        const CORE::CString profileHigh = GetProfileDir( "terrainholethresholdhigh" ) + "/";
        PLUGINGLUE::OGRE::CTerrainDefinition definitionHigh;
        CORE::CString nameHigh;
        ASSERT_TRUE( LoadCooked( "terrainholethresholdhigh", ReadVfsText( profileHigh + LevelFolder + "Level.scene" ), definitionHigh, nameHigh ) );
        ASSERT_TRUE( Near( definitionHigh.holeThreshold, 0.9f ) && 1 == definitionHigh.pages.size() && definitionHigh.pages[ 0 ].GetHoles().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a layer whose material has a terrain layer graph gets the graph and its textures; a graph the terrain layer stage refuses keeps the pictures" )
    try
    {
        MakeWorkFolder( "terrainlayergraph" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainlayergraph", 2, &TwoLayerWeight, true, false );

        // layer 0: base colour from the texture of the layer (bound to the scene texture of its albedo), roughness 0.4, the height from the local position
        {
            CAssetMaterialGraph graph;
            graph.name = "Layer0";
            graph.source = "unreal";
            graph.AddTexture( "tile", "2d", true );
            const Float32 rough = 0.4f;
            graph.AddParameter( "rough", "float", &rough, 1 );
            CORE::CDataNode texCoord;
            texCoord.SetAttribute( "set", 0 );
            const Int32 uv = graph.AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &texCoord );
            GUCEF::vector< Int32 > sampleInputs;
            sampleInputs.push_back( graph.AddTextureNode( "tile" ) );
            sampleInputs.push_back( uv );
            const Int32 sampled = graph.AddNode( "sample2d", sampleInputs, 4 );
            CORE::CDataNode xyz;
            xyz.SetAttribute( "mask", "xyz" );
            GUCEF::vector< Int32 > one( 1, sampled );
            graph.outputs[ "baseColor" ] = graph.AddNode( "swizzle", one, 3, &xyz );
            graph.outputs[ "roughness" ] = graph.AddParameterNode( "rough" );
            CORE::CDataNode position;
            position.SetAttribute( "set", 1 );
            const Int32 local = graph.AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &position );
            CORE::CDataNode x;
            x.SetAttribute( "mask", "x" );
            GUCEF::vector< Int32 > localInput( 1, local );
            graph.outputs[ "layerHeight" ] = graph.AddNode( "swizzle", localInput, 1, &x );
            ASSERT_TRUE( scene.SetMaterialGraph( 0, graph ) );
            CORE::CDataNode* extension = scene.materials[ 0 ].extensions.FindChild( "GUCEF_material_graph" );
            ASSERT_TRUE( GUCEF_NULL != extension );
            extension->SetAttribute( "terrainLayer", true );
            CORE::CDataNode* bindings = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* entry = bindings->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", "tile" );
            entry->SetAttribute( "texture", scene.materials[ 0 ].baseColorTexture.textureIndex );
        }
        // layer 1: an emissive output, which the terrain layer stage refuses
        {
            CAssetMaterialGraph graph;
            graph.name = "Layer1";
            graph.source = "unreal";
            const Float32 colour[ 3 ] = { 0.5f, 0.5f, 0.5f };
            graph.outputs[ "baseColor" ] = graph.AddConstant( colour, 3 );
            graph.outputs[ "emissive" ] = graph.AddConstant( colour, 3 );
            ASSERT_TRUE( scene.SetMaterialGraph( 1, graph ) );
            scene.materials[ 1 ].extensions.FindChild( "GUCEF_material_graph" )->SetAttribute( "terrainLayer", true );
        }

        // the graph files, as the pipeline writes them
        CConversionReport exportReport;
        exportReport.SelectAsset( "Fx/Level.tscn" );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, "work/terrainlayergraph/inter", "Fx/Level.tscn", exportReport ) );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainlayergraph", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainlayergraph", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "terrainlayergraph" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainlayergraph", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) && 2 == definition.layers.size() );

        // layer 0: the graph file written, its texture cooked and named by its resource, the pictures stay
        ASSERT_TRUE( !definition.layers[ 0 ].GetMaterialGraph().IsNULLOrEmpty() && definition.layers[ 0 ].GetMaterialGraph().HasSubstr( ".gupmatgraph." ) >= 0 );
        ASSERT_TRUE( ReportHasFile( report, profile + definition.layers[ 0 ].GetMaterialGraph() ) );
        const CORE::CString graphText = ReadVfsText( profile + definition.layers[ 0 ].GetMaterialGraph() );
        ASSERT_TRUE( graphText.HasSubstr( "layerHeight" ) >= 0 && graphText.HasSubstr( "\"default\"" ) >= 0 );
        ASSERT_TRUE( !definition.layers[ 0 ].GetAlbedoSpecular().IsNULLOrEmpty() && !definition.layers[ 0 ].GetNormalHeight().IsNULLOrEmpty() );
        ASSERT_TRUE( ReadVfsText( profile + name ).HasSubstr( definition.layers[ 0 ].GetMaterialGraph() ) >= 0 );

        // layer 1: refused with the reason, no graph, the pictures
        ASSERT_TRUE( definition.layers[ 1 ].GetMaterialGraph().IsNULLOrEmpty() && !definition.layers[ 1 ].GetAlbedoSpecular().IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the layer keeps its pictures" ) );

        // the graphs of terrain layers are not cooked as the surface of a material
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "the surface outputs of the material graph" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: every page gets a composite picture that is the runtime blend of its layers: 2 texels per quad by default, terrainCompositeTexelsPerQuad changes it, 0 leaves the blend to the runtime" )
    try
    {
        MakeWorkFolder( "terraincomposite" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terraincomposite", 3, &TwoLayerWeight, true, false );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terraincomposite", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terraincomposite", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString profile = GetProfileDir( "terraincomposite" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terraincomposite", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) && 2 == definition.formatVersion );
        ASSERT_TRUE( 2 == definition.compositeTexelsPerQuad && 1 == definition.pages.size() && !definition.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHasFile( report, profile + definition.pages[ 0 ].GetComposite() ) );
        ASSERT_TRUE( ReadVfsText( profile + name ).HasSubstr( definition.pages[ 0 ].GetComposite() ) >= 0 );

        // 8 quads of 2 texels: 16 by 16; the left of the page is the colour of layer 0, the right that of layer 1 (the weights flip at column 4)
        UInt32 width = 0, height = 0;
        GUCEF::vector< UInt8 > cooked;
        ASSERT_TRUE( ReadRgba( profile + definition.pages[ 0 ].GetComposite(), width, height, cooked ) );
        ASSERT_TRUE( 16 == width && 16 == height );
        ASSERT_TRUE( NearByte( cooked[ ( 5 * 16 + 0 ) * 4 + 0 ], 20, 2 ) && NearByte( cooked[ ( 5 * 16 + 0 ) * 4 + 1 ], 100, 2 ) && NearByte( cooked[ ( 5 * 16 + 0 ) * 4 + 2 ], 150, 2 ) );
        ASSERT_TRUE( NearByte( cooked[ ( 5 * 16 + 15 ) * 4 + 0 ], 60, 2 ) && NearByte( cooked[ ( 5 * 16 + 15 ) * 4 + 1 ], 100, 2 ) && NearByte( cooked[ ( 5 * 16 + 15 ) * 4 + 2 ], 150, 2 ) );

        // the same bytes as the runtime composes from the cooked layer textures and blend images
        PLUGINGLUE::OGRE::CTerrainMeshBuilder builder;
        PLUGINGLUE::OGRE::CTerrainMeshBuilder::SOptions options;
        options.compositeTexelsPerQuad = definition.compositeTexelsPerQuad;
        options.colourReader = &ReadProfileColour;
        options.greyReader = &ReadProfileGrey;
        options.readerUser = const_cast< CORE::CString* >( &profile );
        builder.SetOptions( options );
        GUCEF::vector< UInt8 > composed;
        UInt32 size = 0;
        ASSERT_TRUE( builder.ComposePage( definition, 0, CORE::CString::Empty, composed, size, problem ) );
        ASSERT_TRUE( 16 == size && composed == cooked );

        // 4 texels per quad
        MakeWorkFolder( "terraincomposite4" );
        CAssetScene scene4;
        BuildTerrainScene( scene4, "terraincomposite4", 3, &TwoLayerWeight, true, false );
        CCookSettings settings4;
        settings4.settings.SetAttribute( "terrainCompositeTexelsPerQuad", (UInt32) 4 );
        CCookSettings::SAsset asset4;
        ASSERT_TRUE( MakeIntermediate( scene4, "terraincomposite4", "Fx/Level.tscn", asset4 ) );
        settings4.assets.push_back( asset4 );
        CConversionReport report4;
        ASSERT_TRUE( CookIntermediate( "terraincomposite4", settings4, report4 ) );
        PLUGINGLUE::OGRE::CTerrainDefinition definition4;
        ASSERT_TRUE( LoadCooked( "terraincomposite4", ReadVfsText( GetProfileDir( "terraincomposite4" ) + "/" + LevelFolder + "Level.scene" ), definition4, name ) );
        ASSERT_TRUE( 4 == definition4.compositeTexelsPerQuad && !definition4.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
        ASSERT_TRUE( ReadRgba( GetProfileDir( "terraincomposite4" ) + "/" + definition4.pages[ 0 ].GetComposite(), width, height, cooked ) && 32 == width && 32 == height );

        // 0: no composite picture, the runtime blends
        MakeWorkFolder( "terraincomposite0" );
        CAssetScene scene0;
        BuildTerrainScene( scene0, "terraincomposite0", 3, &TwoLayerWeight, true, false );
        CCookSettings settings0;
        settings0.settings.SetAttribute( "terrainCompositeTexelsPerQuad", (UInt32) 0 );
        CCookSettings::SAsset asset0;
        ASSERT_TRUE( MakeIntermediate( scene0, "terraincomposite0", "Fx/Level.tscn", asset0 ) );
        settings0.assets.push_back( asset0 );
        CConversionReport report0;
        ASSERT_TRUE( CookIntermediate( "terraincomposite0", settings0, report0 ) );
        PLUGINGLUE::OGRE::CTerrainDefinition definition0;
        ASSERT_TRUE( LoadCooked( "terraincomposite0", ReadVfsText( GetProfileDir( "terraincomposite0" ) + "/" + LevelFolder + "Level.scene" ), definition0, name ) );
        ASSERT_TRUE( 0 == definition0.compositeTexelsPerQuad && definition0.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: the cook setting terrainFormatVersion 1 writes a version 1 document without the version 2 members and names each of them as left out" )
    try
    {
        MakeWorkFolder( "terrainv1" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainv1", 2, &TwoLayerWeight, true, true );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainv1/data/";
        GUCEF::vector< UInt8 > holeTexels( 64, 0 );
        holeTexels[ 5 * 8 + 3 ] = 255;
        ASSERT_TRUE( WriteGreyPng( data + "holes.png", 8, 8, holeTexels ) );
        terrain.holes.name = "holes";
        terrain.holes.sources.push_back( data + "holes.png" );
        terrain.holes.usage = TEXTUREUSAGE_MASK;
        terrain.holesPerQuad = true;
        terrain.holeThreshold = 0.9f;
        terrain.castShadows = false;
        terrain.maxPixelError = 5.0f;
        terrain.lod0ScreenSize = 0.5f;
        GUCEF::vector< UInt8 > densityTexels( 16, 7 );
        ASSERT_TRUE( WriteGreyPng( data + "density.png", 4, 4, densityTexels ) );
        CAssetTerrainDetailLayer detail;
        detail.name = "Meadow detail";
        detail.grassType = 0;
        detail.density.name = "density";
        detail.density.sources.push_back( data + "density.png" );
        detail.density.usage = TEXTUREUSAGE_MASK;
        detail.resolution = 4;
        detail.mode = CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT;
        terrain.details.push_back( detail );

        CCookSettings settings;
        settings.settings.SetAttribute( "terrainFormatVersion", (UInt32) 1 );
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainv1", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainv1", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "terrainFormatVersion 1 writes a version 1 document, which cannot hold the holes" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "which cannot hold the hole settings" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "which cannot hold the 1 detail density map(s)" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "which cannot hold the shadow setting" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "which cannot hold the level of detail settings" ) );

        const CORE::CString profile = GetProfileDir( "terrainv1" ) + "/";
        const CORE::CString sceneText = ReadVfsText( profile + LevelFolder + "Level.scene" );
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainv1", sceneText, definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) && 1 == definition.formatVersion );

        // the version 1 members stay: the heights, the layers with the names of their grass types, the foliage file, the pages with blend images
        ASSERT_TRUE( 2 == definition.layers.size() && 1 == definition.pages.size() && 1 == definition.pages[ 0 ].GetBlend().size() );
        ASSERT_TRUE( !definition.foliageFile.IsNULLOrEmpty() && 1 == definition.layers[ 1 ].GetGrassTypes().size() && "GT_Meadow" == definition.layers[ 1 ].GetGrassTypes()[ 0 ] );

        // the members of version 2 read their defaults
        ASSERT_TRUE( definition.details.empty() && definition.grassMaps.empty() && definition.pages[ 0 ].GetHoles().IsNULLOrEmpty() && definition.pages[ 0 ].GetComposite().IsNULLOrEmpty() );
        ASSERT_TRUE( !definition.holesPerQuad && Near( definition.holeThreshold, 0.5f ) && definition.castShadows && Near( definition.maxPixelError, 0.0f ) && Near( definition.lod0ScreenSize, 0.0f ) );
        ASSERT_TRUE( 0 == definition.compositeTexelsPerQuad && definition.layers[ 1 ].GetGrass().empty() );
        const CORE::CString text = ReadVfsText( profile + name );
        ASSERT_TRUE( text.HasSubstr( "\"details\"" ) < 0 && text.HasSubstr( "\"grassMaps\"" ) < 0 && text.HasSubstr( "composite" ) < 0 && text.HasSubstr( "holeThreshold" ) < 0 );

        // what was left out is in the definition as text
        UInt32 named = 0;
        for ( size_t a=0; a<definition.approximations.size(); ++a )
            named += definition.approximations[ a ].HasSubstr( "terrainFormatVersion 1" ) >= 0 ? 1 : 0;
        ASSERT_TRUE( named >= 5 );

        // the same scene at the default version keeps all of it
        MakeWorkFolder( "terrainv2" );
        CAssetScene scene2;
        BuildTerrainScene( scene2, "terrainv2", 2, &TwoLayerWeight, true, true );
        scene2.terrains[ 0 ] = terrain;
        CCookSettings settings2;
        CCookSettings::SAsset asset2;
        ASSERT_TRUE( MakeIntermediate( scene2, "terrainv2", "Fx/Level.tscn", asset2 ) );
        settings2.assets.push_back( asset2 );
        CConversionReport report2;
        ASSERT_TRUE( CookIntermediate( "terrainv2", settings2, report2 ) );
        ASSERT_FALSE( ReportHas( report2, REPORTITEM_APPROXIMATION, "terrainFormatVersion" ) );
        PLUGINGLUE::OGRE::CTerrainDefinition definition2;
        ASSERT_TRUE( LoadCooked( "terrainv2", ReadVfsText( GetProfileDir( "terrainv2" ) + "/" + LevelFolder + "Level.scene" ), definition2, name ) );
        ASSERT_TRUE( 2 == definition2.formatVersion && 1 == definition2.details.size() && !definition2.pages[ 0 ].GetHoles().IsNULLOrEmpty() && !definition2.castShadows );
        ASSERT_TRUE( Near( definition2.holeThreshold, 0.9f ) && Near( definition2.lod0ScreenSize, 0.5f ) && 1 == definition2.layers[ 1 ].GetGrass().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a cooked terrain with holes, detail counts and grass reaches the runtime grass: the layer grass, the level of detail values, the counts per cell and the hole threshold" )
    try
    {
        MakeWorkFolder( "terrainchain" );
        CAssetScene scene;
        BuildTerrainScene( scene, "terrainchain", 2, &TwoLayerWeight, true, true );
        CAssetTerrain& terrain = scene.terrains[ 0 ];
        const CORE::CString data = "work/terrainchain/data/";

        // the hole quads (3,5) (255) and (2,5) (200) lie in the detail cell (1,2); the threshold 0.9 makes only the first a hole
        GUCEF::vector< UInt8 > holeTexels( 64, 0 );
        holeTexels[ 5 * 8 + 3 ] = 255;
        holeTexels[ 5 * 8 + 2 ] = 200;
        ASSERT_TRUE( WriteGreyPng( data + "holes.png", 8, 8, holeTexels ) );
        terrain.holes.name = "holes";
        terrain.holes.sources.push_back( data + "holes.png" );
        terrain.holes.usage = TEXTUREUSAGE_MASK;
        terrain.holesPerQuad = true;
        terrain.holeThreshold = 0.9f;
        terrain.lod0ScreenSize = 0.5f;
        terrain.lod0Distribution = 2.0f;
        terrain.lodDistribution = 3.0f;

        // 40 instances in the cell (1,2) of 4 metres, 6 in the cell (2,1)
        GUCEF::vector< UInt8 > counts( 16, 0 );
        counts[ 2 * 4 + 1 ] = 40;
        counts[ 1 * 4 + 2 ] = 6;
        ASSERT_TRUE( WriteGreyPng( data + "counts.png", 4, 4, counts ) );
        CAssetTerrainDetailLayer detail;
        detail.name = "Meadow detail";
        detail.grassType = 0;
        detail.density.name = "counts";
        detail.density.sources.push_back( data + "counts.png" );
        detail.density.usage = TEXTUREUSAGE_MASK;
        detail.resolution = 4;
        detail.mode = CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT;
        terrain.details.push_back( detail );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "terrainchain", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "terrainchain", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString profile = GetProfileDir( "terrainchain" ) + "/";
        PLUGINGLUE::OGRE::CTerrainDefinition definition;
        CORE::CString name, problem;
        ASSERT_TRUE( LoadCooked( "terrainchain", ReadVfsText( profile + LevelFolder + "Level.scene" ), definition, name ) );
        ASSERT_TRUE( definition.Validate( problem ) );
        ASSERT_TRUE( Near( definition.lod0ScreenSize, 0.5f ) && Near( definition.lod0Distribution, 2.0f ) && Near( definition.lodDistribution, 3.0f ) );
        ASSERT_TRUE( 230 == definition.GetHoleMinimum() && 1 == definition.details.size() && PLUGINGLUE::OGRE::CTerrainDefinition::DensityInstanceCount == definition.details[ 0 ].GetMode() );
        ASSERT_TRUE( 1 == definition.layers[ 1 ].GetGrass().size() && "GT_Meadow" == definition.layers[ 1 ].GetGrass()[ 0 ].GetGrassType() && definition.layers[ 1 ].GetGrass()[ 0 ].GetFoliage() == definition.foliageFile );

        // the sources of the runtime grass: the grass of the layer and the detail layer
        PLUGINGLUE::OGRE::CGrassField::TSourceVector sources;
        CORE::CString::StringVector refusals;
        PLUGINGLUE::OGRE::CGrassField::BuildSources( definition, &FindCookedFoliage, const_cast< CORE::CString* >( &profile ), sources, refusals );
        ASSERT_TRUE( refusals.empty() && 2 == sources.size() );
        if ( 2 != sources.size() )
            throw std::exception();
        ASSERT_TRUE( -1 == sources[ 0 ].detail && 0 == sources[ 1 ].detail && sources[ 1 ].detailAsCount && 4 == sources[ 1 ].detailResolution );
        ASSERT_TRUE( Near( sources[ 1 ].detailExtent[ 0 ], 16.0f ) && Near( sources[ 1 ].detailExtent[ 1 ], 16.0f ) && !sources[ 1 ].varieties.empty() );

        GUCEF::vector< UInt16 > samples;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( profile + definition.heightFile, definition.columns, definition.rows, samples ) );
        GUCEF::vector< UInt8 > density, holes;
        UInt32 size = 0;
        ASSERT_TRUE( ReadGreyBytes( profile + definition.details[ 0 ].GetDensity(), density, size ) && 4 == size && 40 == density[ 2 * 4 + 1 ] );
        ASSERT_TRUE( ReadGreyBytes( profile + definition.pages[ 0 ].GetHoles(), holes, size ) && 8 == size );

        // the cell (2,1) has no hole: its count
        PLUGINGLUE::OGRE::CGrassCellJob job;
        PrepareDetailJob( job, definition, sources[ 1 ], samples, density, holes, 4.0f, 2, 1 );
        job.Run();
        ASSERT_TRUE( job.isDone && 6 == job.instanceCount );

        // the cell (1,2): the quad of 255 is a hole, the quad of 200 is none at the threshold 0.9
        PrepareDetailJob( job, definition, sources[ 1 ], samples, density, holes, 4.0f, 1, 2 );
        job.Run();
        ASSERT_TRUE( job.isDone && job.instanceCount > 0 && job.instanceCount < 40 );
        ASSERT_TRUE( 0 == CountInstancesIn( job.batch, 6.0f, 10.0f, 8.0f, 12.0f ) );
        ASSERT_TRUE( CountInstancesIn( job.batch, 4.0f, 10.0f, 6.0f, 12.0f ) > 0 );

        // at the threshold 0.5 both quads are holes
        PLUGINGLUE::OGRE::CTerrainDefinition lowered = definition;
        lowered.holeThreshold = 0.5f;
        PrepareDetailJob( job, lowered, sources[ 1 ], samples, density, holes, 4.0f, 1, 2 );
        job.Run();
        ASSERT_TRUE( job.isDone && job.instanceCount > 0 && 0 == CountInstancesIn( job.batch, 4.0f, 10.0f, 8.0f, 12.0f ) );

        // a cell of the detail layer without count has none
        PrepareDetailJob( job, definition, sources[ 1 ], samples, density, holes, 4.0f, 0, 0 );
        job.Run();
        ASSERT_TRUE( job.isDone && 0 == job.instanceCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
