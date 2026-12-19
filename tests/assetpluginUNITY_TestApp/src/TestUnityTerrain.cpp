/*
 *  assetpluginUNITY_TestApp: Tests of the terrain of Unity: TerrainData, layers and the Terrain component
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnitySerializedFileReader.h"
#include "assetpluginUNITY_CUnityTerrainDataReader.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityProject.h"
#include "assetpluginUNITY_CUnityMaterialReader.h"
#include "AssetConverterLib_CAssetPackContext.h"

#include "TestUnitySupport.h"
#include "TestUnitySerializedFile.h"
#include "TestUnityContent.h"
#include "TestUnityTerrain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const LayerGuid = "aa112233445566778899aabbccddeeff";
const char* const PrefabGuid = "bb112233445566778899aabbccddeeff";


const char* const GuidDiffuse = "d0000000000000000000000000000001";
const char* const GuidNormal = "d0000000000000000000000000000002";
const char* const GuidMask = "d0000000000000000000000000000003";
const char* const GuidMaskedLayer = "d0000000000000000000000000000010";
const char* const GuidPlainLayer = "d0000000000000000000000000000011";
const char* const GuidSmoothLayer = "d0000000000000000000000000000012";
const char* const GuidLegacyLayer = "d0000000000000000000000000000013";
const char* const GuidLostLayer = "d0000000000000000000000000000014";
const char* const GuidTemplate = "d0000000000000000000000000000020";
const char* const GuidUnknownTemplate = "d0000000000000000000000000009999";
const char* const GuidLostTexture = "d0000000000000000000000000009998";
const char* const LayerPackagePath = "terrain/layers.unitypackage";
const char* const LayerHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!1953259897 &8574\nTerrainLayer:\n  m_ObjectHideFlags: 0\n";

CORE::CString
Ref( const char* guid )
{
    return CORE::CString( "{fileID: 2800000, guid: " ) + guid + ", type: 3}";
}

CORE::CString
TextureMeta( const char* guid )
{
    return MakeMeta( guid, "TextureImporter:\n  serializedVersion: 4\n  mipmaps:\n    sRGBTexture: 1\n  textureSettings:\n    wrapMode: 0\n  textureType: 0\n  userData: \n" );
}

CORE::CString
LayerMeta( const char* guid )
{
    return MakeMeta( guid, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 15300000\n  userData: \n" );
}

/** A TerrainLayer text: 'textures' and 'values' are the lines of the members after the name */
CORE::CString
LayerText( const char* name, const CORE::CString& body )
{
    return CORE::CString( LayerHeader ) + "  m_Name: " + name + "\n" + body;
}

bool
WriteLayerPackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "d0000000000000000000000000000100" );
    const char* const textures[ 3 ] = { GuidDiffuse, GuidNormal, GuidMask };
    const char* const names[ 3 ] = { "Assets/Terrain/Ground_d.png", "Assets/Terrain/Ground_n.png", "Assets/Terrain/Ground_m.png" };
    for ( UInt32 t=0; t<3; ++t )
    {
        CORE::CDynamicBuffer png;
        if ( !MakeTestPng( 4, 4, 200, 100, 50, 255, png ) )
            return false;
        project.AddBytes( names[ t ], textures[ t ], png, TextureMeta( textures[ t ] ) );
    }
    const CORE::CString maps = CORE::CString( "  m_DiffuseTexture: " ) + Ref( GuidDiffuse ) + "\n  m_NormalMapTexture: " + Ref( GuidNormal ) + "\n";
    const CORE::CString tiling = "  m_TileSize: {x: 15, y: 20}\n  m_TileOffset: {x: 1, y: 2}\n  m_Specular: {r: 0.1, g: 0.2, b: 0.3, a: 1}\n";
    const CORE::CString remaps = "  m_DiffuseRemapMin: {x: 0, y: 0, z: 0, w: 0}\n  m_DiffuseRemapMax: {x: 0.5, y: 0.6, z: 0.7, w: 1}\n"
                                 "  m_MaskMapRemapMin: {x: 0.1, y: 0.2, z: 0.3, w: 0.4}\n  m_MaskMapRemapMax: {x: 0.9, y: 0.8, z: 0.7, w: 1}\n";
    project.AddText( "Assets/Terrain/Masked.terrainlayer", GuidMaskedLayer,
                     LayerText( "Masked", maps + "  m_MaskMapTexture: " + Ref( GuidMask ) + "\n" + tiling + "  m_Metallic: 0\n  m_Smoothness: 0\n  m_NormalScale: -2\n" + remaps ),
                     LayerMeta( GuidMaskedLayer ) );
    project.AddText( "Assets/Terrain/Plain.terrainlayer", GuidPlainLayer,
                     LayerText( "Plain", "  m_DiffuseTexture: " + Ref( GuidDiffuse ) + "\n  m_NormalMapTexture: {fileID: 0}\n  m_MaskMapTexture: {fileID: 0}\n" + tiling +
                                         "  m_Metallic: 0\n  m_Smoothness: 0\n  m_NormalScale: 1\n" ),
                     LayerMeta( GuidPlainLayer ) );
    project.AddText( "Assets/Terrain/Smooth.terrainlayer", GuidSmoothLayer,
                     LayerText( "Smooth", "  m_DiffuseTexture: " + Ref( GuidDiffuse ) + "\n  m_MaskMapTexture: {fileID: 0}\n" + tiling +
                                          "  m_Metallic: 0.25\n  m_Smoothness: 0.226\n  m_NormalScale: 1\n" ),
                     LayerMeta( GuidSmoothLayer ) );
    project.AddText( "Assets/Terrain/Legacy.terrainlayer", GuidLegacyLayer,
                     CORE::CString( LayerHeader ) + "  texture: " + Ref( GuidDiffuse ) + "\n  normalMap: " + Ref( GuidNormal ) + "\n  tileSize: {x: 8, y: 9}\n  tileOffset: {x: 3, y: 4}\n"
                                                    "  specularMetallic: {x: 0.5, y: 0.5, z: 0.5, w: 0.4}\n  smoothness: 0.3\n",
                     LayerMeta( GuidLegacyLayer ) );
    project.AddText( "Assets/Terrain/Lost.terrainlayer", GuidLostLayer,
                     LayerText( "Lost", "  m_DiffuseTexture: " + Ref( GuidLostTexture ) + "\n" + tiling + "  m_Metallic: 0\n  m_Smoothness: 0\n  m_NormalScale: 1\n" ),
                     LayerMeta( GuidLostLayer ) );
    project.AddText( "Assets/Terrain/M_Terrain.mat", GuidTemplate,
                     "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_Name: M_Terrain\n"
                     "  m_Shader: {fileID: 4800000, guid: 69c1f799d3d4a5a42a7f6f3d6b4d6e0a, type: 3}\n  m_ShaderKeywords: \n  m_SavedProperties:\n    serializedVersion: 3\n"
                     "    m_TexEnvs: []\n    m_Floats:\n    - _EnableHeightBlend: 1\n    - _HeightTransition: 0.15\n    - _NumLayersCount: 1\n    m_Colors: []\n",
                     MakeMeta( GuidTemplate, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 2100000\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( LayerPackagePath ) );
}

bool
OpenLayerPack( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& id )
{
    CAssetPackManifest manifest;
    manifest.id = id;
    manifest.source = CORE::CString( "/work/" ) + LayerPackagePath;
    manifest.importer = "unity";
    manifest.intermediate = "/work/terrain/intermediate";
    return context.Open( manifest ) && importer.IndexPack( context );
}

/** The mapping of the TerrainLayer of an asset of the package; GUCEF_NULL when it is not there */
const CORE::CDataNode*
FindLayerMapping( CUnityProject& project, const CORE::CString& vfsPath )
{
    const CUnityYamlFile* file = project.GetYaml( vfsPath );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 1953259897 );
    return GUCEF_NULL == document ? GUCEF_NULL : &document->body;
}

bool
IsScaleBias( const ASSETCONVERTER::CTextureOperation& operation, UInt32 mask, Float32 scale, Float32 bias )
{
    return ASSETCONVERTER::TEXTUREOPERATION_SCALEBIAS == operation.type && mask == operation.channelMask && Near( scale, operation.scale ) && Near( bias, operation.bias );
}

bool
IsPack( const ASSETCONVERTER::CTextureOperation& operation, const Int32 sources[ 4 ], const UInt32 channels[ 4 ] )
{
    if ( ASSETCONVERTER::TEXTUREOPERATION_PACK != operation.type )
        return false;
    for ( UInt32 c=0; c<4; ++c )
        if ( sources[ c ] != operation.packSources[ c ] || ( sources[ c ] >= 0 && channels[ c ] != operation.packChannels[ c ] ) )
            return false;
    return true;
}


/** A package of the layer tests opened, with a scene and a report to convert into */
class CLayerFixture
{
    public:

    CAssetPackContext context;
    CUnityImporter importer;
    CAssetScene scene;
    CConversionReport report;

    bool Open( const CORE::CString& id, const CORE::CString& selected )
    {
        if ( !OpenLayerPack( context, importer, id ) )
            return false;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        importer.GetDefaultSettings( settings );
        scene.settings = settings;
        report.SelectAsset( selected );
        return true;
    }
};

/** The nodes of a type tree, built level by level */
class CTestTree
{
    public:

    GUCEF::vector< STestNode > nodes;

    void Add( UInt8 level, const char* type, const char* name, Int32 byteSize, UInt8 flags = 0, Int32 metaFlags = 0 )
    {
        STestNode node = { level, flags, type, name, byteSize, metaFlags };
        nodes.push_back( node );
    }
    void Text( UInt8 level, const char* name )
    {
        Add( level, "string", name, -1, 0, 0x8000 );
        Add( level + 1, "Array", "Array", -1, 1, 0x4000 );
        Add( level + 2, "int", "size", 4 );
        Add( level + 2, "char", "data", 1 );
    }
    void PPtr( UInt8 level, const char* type, const char* name )
    {
        Add( level, type, name, 12 );
        Add( level + 1, "int", "m_FileID", 4 );
        Add( level + 1, "SInt64", "m_PathID", 8 );
    }
    void Vector3( UInt8 level, const char* name )
    {
        Add( level, "Vector3f", name, 12 );
        Add( level + 1, "float", "x", 4 );
        Add( level + 1, "float", "y", 4 );
        Add( level + 1, "float", "z", 4 );
    }
    void Colour( UInt8 level, const char* name )
    {
        Add( level, "ColorRGBA", name, 16 );
        Add( level + 1, "float", "r", 4 );
        Add( level + 1, "float", "g", 4 );
        Add( level + 1, "float", "b", 4 );
        Add( level + 1, "float", "a", 4 );
    }
    void PackedColour( UInt8 level, const char* name )
    {
        Add( level, "ColorRGBA", name, 4 );
        Add( level + 1, "UInt32", "rgba", 4 );
    }
    /** A vector of numbers; its elements are at 'level' + 3 */
    void NumberVector( UInt8 level, const char* name, const char* elementType, Int32 elementSize )
    {
        Add( level, "vector", name, -1 );
        Add( level + 1, "Array", "Array", -1, 1, 0x4000 );
        Add( level + 2, "int", "size", 4 );
        Add( level + 2, elementType, "data", elementSize );
    }
    /** A vector of records: the members of a record go at 'level' + 3 */
    void RecordVector( UInt8 level, const char* name, const char* recordType )
    {
        Add( level, "vector", name, -1 );
        Add( level + 1, "Array", "Array", -1, 1, 0x4000 );
        Add( level + 2, "int", "size", 4 );
        Add( level + 2, recordType, "data", -1 );
    }
};

/** What the synthetic TerrainData has: the layout of the editor of a version, by the members that are there */
class CTerrainLayout
{
    public:

    CTerrainLayout( void ) : legacySplats( false ), widthAndHeight( false ), withHoles( true ), textureCount( 0 ), textureFormat( 4 ) {}

    bool legacySplats;          /**< m_Splats instead of m_TerrainLayers */
    bool widthAndHeight;        /**< m_Width and m_Height instead of m_Resolution, no m_Holes */
    bool withHoles;
    UInt32 textureCount;        /**< alpha textures in the file, of alphamapResolution squared texels */
    Int32 textureFormat;
};

void
WriteTextArray( CTestBytes& out, const char* text )
{
    out.String( text );
}

/**
 *  A synthetic SerializedFile with one TerrainData (path ID 1) and the alpha textures (path IDs 1000 + n); with 'withScene' also a
 *  GameObject "BinGround" (2000) with its Transform (2001) and a Terrain (2002) that names the TerrainData of the file
 */
GUCEF::vector< UInt8 >
MakeTerrainFile( const CUnityTerrainData& in, const CTerrainLayout& layout, const GUCEF::vector< GUCEF::vector< UInt8 > >& textureBytes, bool withScene = false )
{
    CTestTree tree;
    tree.Add( 0, "TerrainData", "Base", -1 );
    tree.Text( 1, "m_Name" );
    tree.Add( 1, "SplatDatabase", "m_SplatDatabase", -1 );
    if ( layout.legacySplats )
    {
        tree.RecordVector( 2, "m_Splats", "SplatPrototype" );
        tree.PPtr( 5, "PPtr<Texture2D>", "texture" );
        tree.PPtr( 5, "PPtr<Texture2D>", "normalMap" );
        tree.Add( 5, "Vector2f", "tileSize", 8 );
        tree.Add( 6, "float", "x", 4 );
        tree.Add( 6, "float", "y", 4 );
        tree.Add( 5, "float", "smoothness", 4 );
    }
    else
    {
        tree.RecordVector( 2, "m_TerrainLayers", "PPtr<TerrainLayer>" );
        tree.Add( 5, "int", "m_FileID", 4 );
        tree.Add( 5, "SInt64", "m_PathID", 8 );
    }
    tree.RecordVector( 2, "m_AlphaTextures", "PPtr<Texture2D>" );
    tree.Add( 5, "int", "m_FileID", 4 );
    tree.Add( 5, "SInt64", "m_PathID", 8 );
    tree.Add( 2, "int", "m_AlphamapResolution", 4 );
    tree.Add( 1, "DetailDatabase", "m_DetailDatabase", -1 );
    tree.RecordVector( 2, "m_Patches", "DetailPatch" );
    tree.NumberVector( 5, "layerIndices", "UInt8", 1 );
    tree.NumberVector( 5, "numberOfObjects", "UInt8", 1 );
    tree.RecordVector( 2, "m_DetailPrototypes", "DetailPrototype" );
    tree.PPtr( 5, "PPtr<GameObject>", "prototype" );
    tree.PPtr( 5, "PPtr<Texture2D>", "prototypeTexture" );
    tree.Add( 5, "float", "minWidth", 4 );
    tree.Add( 5, "float", "maxWidth", 4 );
    tree.Add( 5, "float", "minHeight", 4 );
    tree.Add( 5, "float", "maxHeight", 4 );
    tree.Add( 5, "int", "noiseSeed", 4 );
    tree.Add( 5, "float", "noiseSpread", 4 );
    tree.Add( 5, "float", "holeTestRadius", 4 );
    tree.Colour( 5, "healthyColor" );
    tree.Colour( 5, "dryColor" );
    tree.Add( 5, "int", "renderMode", 4 );
    tree.Add( 5, "int", "usePrototypeMesh", 4 );
    tree.Add( 5, "int", "useInstancing", 4 );
    tree.Add( 5, "float", "alignToGround", 4 );
    tree.Add( 2, "int", "m_PatchCount", 4 );
    tree.Add( 2, "int", "m_PatchSamples", 4 );
    tree.Colour( 2, "WavingGrassTint" );
    tree.Add( 2, "float", "m_WavingGrassStrength", 4 );
    tree.Add( 2, "float", "m_WavingGrassAmount", 4 );
    tree.Add( 2, "float", "m_WavingGrassSpeed", 4 );
    tree.RecordVector( 2, "m_TreeInstances", "TreeInstance" );
    tree.Vector3( 5, "position" );
    tree.Add( 5, "float", "widthScale", 4 );
    tree.Add( 5, "float", "heightScale", 4 );
    tree.Add( 5, "float", "rotation", 4 );
    tree.PackedColour( 5, "color" );
    tree.PackedColour( 5, "lightmapColor" );
    tree.Add( 5, "int", "index", 4 );
    tree.RecordVector( 2, "m_TreePrototypes", "TreePrototype" );
    tree.PPtr( 5, "PPtr<GameObject>", "prefab" );
    tree.Add( 5, "float", "bendFactor", 4 );
    tree.Add( 5, "int", "navMeshLod", 4 );
    tree.Add( 1, "Heightmap", "m_Heightmap", -1 );
    tree.NumberVector( 2, "m_Heights", "SInt16", 2 );
    if ( layout.withHoles && !layout.widthAndHeight )
        tree.NumberVector( 2, "m_Holes", "UInt8", 1 );
    if ( layout.widthAndHeight )
    {
        tree.Add( 2, "int", "m_Width", 4 );
        tree.Add( 2, "int", "m_Height", 4 );
    }
    else
        tree.Add( 2, "int", "m_Resolution", 4 );
    tree.Vector3( 2, "m_Scale" );

    static const STestNode texture[] = {
        { 0, 0, "Texture2D", "Base", -1, 0 },
        { 1, 0, "int", "m_Width", 4, 0 },
        { 1, 0, "int", "m_Height", 4, 0 },
        { 1, 0, "int", "m_TextureFormat", 4, 0 },
        { 1, 0, "StreamingInfo", "m_StreamData", -1, 0 },
        { 2, 0, "string", "path", -1, 0x8000 },
        { 3, 1, "Array", "Array", -1, 0x4000 },
        { 4, 0, "int", "size", 4, 0 },
        { 4, 0, "char", "data", 1, 0 },
        { 1, 0, "TypelessData", "image data", -1, 0 },
        { 2, 0, "int", "size", 4, 0 },
        { 2, 0, "UInt8", "data", 1, 0 }
    };

    CTestSerializedFileBuilder builder;
    const UInt32 terrainType = builder.AddType( 156, false, &tree.nodes[ 0 ], (UInt32) tree.nodes.size() );
    const UInt32 textureType = builder.AddType( 28, false, texture, sizeof( texture ) / sizeof( texture[ 0 ] ) );
    const UInt32 layerFile = builder.AddExternal( LayerGuid, 2 );
    const UInt32 prefabFile = builder.AddExternal( PrefabGuid, 2 );

    CTestBytes data;
    WriteTextArray( data, in.name.C_String() );

    // the layers
    data.Unsigned( (UInt32) in.layers.size(), 4 );
    for ( size_t l=0; l<in.layers.size(); ++l )
    {
        if ( layout.legacySplats )
        {
            data.Unsigned( 0, 4 );
            data.Unsigned( 1100 + l, 8 );
            data.Unsigned( 0, 4 );
            data.Unsigned( 0, 8 );
            data.Float( 2.0f * ( l + 1 ) );
            data.Float( 3.0f * ( l + 1 ) );
            data.Float( 0.5f );
        }
        else
        {
            data.Unsigned( layerFile, 4 );
            data.Unsigned( 4900000 + l, 8 );
        }
    }
    data.Align();
    data.Unsigned( layout.textureCount, 4 );
    for ( UInt32 t=0; t<layout.textureCount; ++t )
    {
        data.Unsigned( 0, 4 );
        data.Unsigned( 1000 + t, 8 );
    }
    data.Align();
    data.Unsigned( in.alphamapResolution, 4 );

    // the detail database: the patches are written by the caller through the prototype density
    const UInt32 patchCount = in.detailResolution > 0 ? 2 : 0;
    const UInt32 samples = patchCount > 0 ? in.detailResolution / patchCount : 0;
    data.Unsigned( patchCount * patchCount, 4 );
    for ( UInt32 k=0; k<patchCount * patchCount; ++k )
    {
        const UInt32 patchColumn = k % patchCount;
        const UInt32 patchRow = k / patchCount;
        GUCEF::vector< UInt8 > layers;
        CTestBytes counts;
        for ( size_t p=0; p<in.detailDensity.size(); ++p )
        {
            if ( in.detailDensity[ p ].empty() )
                continue;
            // a block is written for a prototype that paints something in this patch
            CTestBytes block;
            bool any = false;
            for ( UInt32 cell=0; cell<samples * samples; ++cell )
            {
                const UInt8 value = in.detailDensity[ p ][ ( patchRow * samples + cell / samples ) * in.detailResolution + patchColumn * samples + cell % samples ];
                any = any || value > 0;
                block.Unsigned( value, 1 );
            }
            if ( any )
            {
                layers.push_back( (UInt8) p );
                counts.Append( block );
            }
        }
        data.Unsigned( (UInt32) layers.size(), 4 );
        for ( size_t b=0; b<layers.size(); ++b )
            data.Unsigned( layers[ b ], 1 );
        data.Align();
        data.Unsigned( (UInt32) counts.bytes.size(), 4 );
        data.Append( counts );
        data.Align();
    }
    data.Unsigned( (UInt32) in.detailPrototypes.size(), 4 );
    for ( size_t p=0; p<in.detailPrototypes.size(); ++p )
    {
        const CUnityTerrainData::SDetailPrototype& prototype = in.detailPrototypes[ p ];
        data.Unsigned( prototype.prototype.IsNull() ? 0 : prefabFile, 4 );
        data.Unsigned( (UInt64) prototype.prototype.fileId, 8 );
        data.Unsigned( 0, 4 );
        data.Unsigned( 0, 8 );
        data.Float( prototype.minWidth );
        data.Float( prototype.maxWidth );
        data.Float( prototype.minHeight );
        data.Float( prototype.maxHeight );
        data.Unsigned( (UInt32) prototype.noiseSeed, 4 );
        data.Float( prototype.noiseSpread );
        data.Float( prototype.holeTestRadius );
        for ( UInt32 c=0; c<4; ++c )
            data.Float( prototype.healthyColour[ c ] );
        for ( UInt32 c=0; c<4; ++c )
            data.Float( prototype.dryColour[ c ] );
        data.Unsigned( (UInt32) prototype.renderMode, 4 );
        data.Unsigned( prototype.usePrototypeMesh ? 1 : 0, 4 );
        data.Unsigned( prototype.useInstancing ? 1 : 0, 4 );
        data.Float( 0.75f );
    }
    data.Align();
    data.Unsigned( in.detailResolution > 0 ? 2 : 0, 4 );
    data.Unsigned( in.detailResolution > 0 ? in.detailResolution / 2 : 0, 4 );
    for ( UInt32 c=0; c<4; ++c )
        data.Float( in.wavingGrassTint[ c ] );
    data.Float( in.wavingGrassStrength );
    data.Float( in.wavingGrassAmount );
    data.Float( in.wavingGrassSpeed );
    data.Unsigned( (UInt32) in.trees.size(), 4 );
    for ( size_t t=0; t<in.trees.size(); ++t )
    {
        const CUnityTerrainData::STreeInstance& instance = in.trees[ t ];
        for ( UInt32 c=0; c<3; ++c )
            data.Float( instance.position[ c ] );
        data.Float( instance.widthScale );
        data.Float( instance.heightScale );
        data.Float( instance.rotation );
        data.Unsigned( instance.colour, 4 );
        data.Unsigned( instance.lightmapColour, 4 );
        data.Unsigned( (UInt32) instance.prototype, 4 );
    }
    data.Align();
    data.Unsigned( (UInt32) in.treePrototypes.size(), 4 );
    for ( size_t p=0; p<in.treePrototypes.size(); ++p )
    {
        data.Unsigned( prefabFile, 4 );
        data.Unsigned( (UInt64) in.treePrototypes[ p ].prefab.fileId, 8 );
        data.Float( in.treePrototypes[ p ].bendFactor );
        data.Unsigned( (UInt32) in.treePrototypes[ p ].navMeshLod, 4 );
    }
    data.Align();

    // the heightmap
    data.Unsigned( (UInt32) in.heights.size(), 4 );
    for ( size_t i=0; i<in.heights.size(); ++i )
        data.Unsigned( in.heights[ i ], 2 );
    data.Align();
    if ( layout.withHoles && !layout.widthAndHeight )
    {
        data.Unsigned( (UInt32) in.holes.size(), 4 );
        for ( size_t i=0; i<in.holes.size(); ++i )
            data.Unsigned( in.holes[ i ], 1 );
        data.Align();
    }
    if ( layout.widthAndHeight )
    {
        data.Unsigned( in.resolution, 4 );
        data.Unsigned( in.resolution, 4 );
    }
    else
        data.Unsigned( in.resolution, 4 );
    for ( UInt32 c=0; c<3; ++c )
        data.Float( in.scale[ c ] );
    builder.AddObject( 1, terrainType, data );

    for ( UInt32 t=0; t<layout.textureCount; ++t )
    {
        CTestBytes pixels;
        pixels.Unsigned( in.alphamapResolution, 4 );
        pixels.Unsigned( in.alphamapResolution, 4 );
        pixels.Unsigned( (UInt32) layout.textureFormat, 4 );
        pixels.String( "" );
        pixels.Unsigned( (UInt32) textureBytes[ t ].size(), 4 );
        pixels.bytes.insert( pixels.bytes.end(), textureBytes[ t ].begin(), textureBytes[ t ].end() );
        pixels.Align();
        builder.AddObject( 1000 + t, textureType, pixels );
    }
    if ( withScene )
    {
        CTestTree gameObject;
        gameObject.Add( 0, "GameObject", "Base", -1 );
        gameObject.RecordVector( 1, "m_Component", "ComponentPair" );
        gameObject.PPtr( 4, "PPtr<Component>", "component" );
        gameObject.Add( 1, "unsigned int", "m_Layer", 4 );
        gameObject.Text( 1, "m_Name" );
        gameObject.Add( 1, "UInt16", "m_Tag", 2 );
        gameObject.Add( 1, "bool", "m_IsActive", 1, 0, 0x4000 );
        CTestTree transform;
        transform.Add( 0, "Transform", "Base", -1 );
        transform.PPtr( 1, "PPtr<GameObject>", "m_GameObject" );
        transform.Add( 1, "Quaternionf", "m_LocalRotation", 16 );
        transform.Add( 2, "float", "x", 4 );
        transform.Add( 2, "float", "y", 4 );
        transform.Add( 2, "float", "z", 4 );
        transform.Add( 2, "float", "w", 4 );
        transform.Vector3( 1, "m_LocalPosition" );
        transform.Vector3( 1, "m_LocalScale" );
        transform.RecordVector( 1, "m_Children", "PPtr<Transform>" );
        transform.Add( 4, "int", "m_FileID", 4 );
        transform.Add( 4, "SInt64", "m_PathID", 8 );
        transform.PPtr( 1, "PPtr<Transform>", "m_Father" );
        CTestTree terrain;
        terrain.Add( 0, "Terrain", "Base", -1 );
        terrain.PPtr( 1, "PPtr<GameObject>", "m_GameObject" );
        terrain.Add( 1, "bool", "m_Enabled", 1, 0, 0x4000 );
        terrain.PPtr( 1, "PPtr<TerrainData>", "m_TerrainData" );
        terrain.Add( 1, "float", "m_TreeDistance", 4 );
        terrain.Add( 1, "float", "m_HeightmapPixelError", 4 );
        const UInt32 gameObjectType = builder.AddType( 1, false, &gameObject.nodes[ 0 ], (UInt32) gameObject.nodes.size() );
        const UInt32 transformType = builder.AddType( 4, false, &transform.nodes[ 0 ], (UInt32) transform.nodes.size() );
        const UInt32 terrainComponentType = builder.AddType( 218, false, &terrain.nodes[ 0 ], (UInt32) terrain.nodes.size() );

        CTestBytes object;
        object.Unsigned( 2, 4 );
        object.Unsigned( 0, 4 );
        object.Unsigned( 2001, 8 );
        object.Unsigned( 0, 4 );
        object.Unsigned( 2002, 8 );
        object.Unsigned( 0, 4 );
        WriteTextArray( object, "BinGround" );
        object.Unsigned( 0, 2 );
        object.Unsigned( 1, 1 );
        object.Align();
        builder.AddObject( 2000, gameObjectType, object );

        CTestBytes placement;
        placement.Unsigned( 0, 4 );
        placement.Unsigned( 2000, 8 );
        const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        for ( UInt32 c=0; c<4; ++c )
            placement.Float( rotation[ c ] );
        const Float32 position[ 3 ] = { 3.0f, 4.0f, 5.0f };
        for ( UInt32 c=0; c<3; ++c )
            placement.Float( position[ c ] );
        for ( UInt32 c=0; c<3; ++c )
            placement.Float( 1.0f );
        placement.Unsigned( 0, 4 );
        placement.Unsigned( 0, 4 );
        placement.Unsigned( 0, 8 );
        builder.AddObject( 2001, transformType, placement );

        CTestBytes component;
        component.Unsigned( 0, 4 );
        component.Unsigned( 2000, 8 );
        component.Unsigned( 1, 1 );
        component.Align();
        component.Unsigned( 0, 4 );
        component.Unsigned( 1, 8 );
        component.Float( 400.0f );
        component.Float( 7.0f );
        builder.AddObject( 2002, terrainComponentType, component );
    }
    return builder.Build();
}

/** The reader on the bytes of a file; the terrain is object 1 */
bool
ReadTerrainFile( const GUCEF::vector< UInt8 >& bytes, CUnityTerrainData& out, CORE::CString::StringVector& notes, CORE::CString& problem )
{
    CUnityYamlFile file;
    CORE::CString parseProblem;
    if ( !CUnitySerializedFileReader::Parse( reinterpret_cast< const char* >( &bytes[ 0 ] ), (UInt32) bytes.size(), file, parseProblem ) )
    {
        problem = "parse: " + parseProblem;
        return false;
    }
    return CUnityTerrainDataReader::Read( file, 1, out, notes, problem );
}

/** A terrain of 3 x 3 heights with an asymmetric pattern, 2 x 2 holes, 2 layers and a scale of (2, 600, 4) */
CUnityTerrainData
MakeTerrain( void )
{
    CUnityTerrainData terrain;
    terrain.name = "Hills";
    terrain.resolution = 3;
    terrain.scale[ 0 ] = 2.0f;
    terrain.scale[ 1 ] = 600.0f;
    terrain.scale[ 2 ] = 4.0f;
    for ( UInt32 i=0; i<9; ++i )
        terrain.heights.push_back( (UInt16) ( i * 1000 + ( i % 3 ) * 7 ) );
    terrain.holes.push_back( 255 );
    terrain.holes.push_back( 0 );
    terrain.holes.push_back( 255 );
    terrain.holes.push_back( 255 );
    terrain.alphamapResolution = 2;
    CUnityTerrainData::SLayer layer;
    layer.terrainLayer = CUnityReference( 4800000, "", 2 );
    terrain.layers.push_back( layer );
    terrain.layers.push_back( layer );
    return terrain;
}

}

GUCEF::vector< UInt8 >
MakeBinaryTerrainScene( void )
{GUCEF_TRACE;

    CTerrainLayout layout;
    layout.textureCount = 1;
    GUCEF::vector< GUCEF::vector< UInt8 > > textures( 1 );
    // 2 x 2 RGBA32 texels: R is layer 0 and G is layer 1
    const UInt8 texels[ 16 ] = { 255, 0, 0, 0, 128, 127, 0, 0, 0, 255, 0, 0, 64, 191, 0, 0 };
    textures[ 0 ].assign( texels, texels + 16 );
    return MakeTerrainFile( MakeTerrain(), layout, textures, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityTerrainDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.TerrainData" );

    GUCEF_TESTFW_TESTCASE( "TerrainData: heights in rows along z, the holes, the scale and the size" )
    try
    {
        const CUnityTerrainData terrain = MakeTerrain();
        CTerrainLayout layout;
        const GUCEF::vector< UInt8 > bytes = MakeTerrainFile( terrain, layout, GUCEF::vector< GUCEF::vector< UInt8 > >() );
        CUnityTerrainData read;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( ReadTerrainFile( bytes, read, notes, problem ) );
        if ( !problem.IsNULLOrEmpty() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainData test: " << problem );
        ASSERT_TRUE( "Hills" == read.name && 3 == read.resolution && 9 == read.heights.size() );
        ASSERT_TRUE( read.heights == terrain.heights );
        // row = z: the height at x 2, z 1 is entry 5
        ASSERT_TRUE( 5000 + 2 * 7 == read.heights[ 1 * 3 + 2 ] && 3000 == read.heights[ 3 ] );
        ASSERT_TRUE( 4 == read.holes.size() && 0 == read.holes[ 1 ] && 255 == read.holes[ 0 ] && 255 == read.holes[ 3 ] );
        ASSERT_TRUE( 2.0f == read.scale[ 0 ] && 600.0f == read.scale[ 1 ] && 4.0f == read.scale[ 2 ] );
        Float32 size[ 3 ] = { 0.0f, 0.0f, 0.0f };
        read.GetSize( size );
        ASSERT_TRUE( 4.0f == size[ 0 ] && 600.0f == size[ 1 ] && 8.0f == size[ 2 ] );
        ASSERT_TRUE( 2 == read.layers.size() && !read.layers[ 0 ].isLegacySplat && LayerGuid == read.layers[ 1 ].terrainLayer.guid && 4900001 == read.layers[ 1 ].terrainLayer.fileId );
        // no alpha texture in the file: the layers have no weights and the notes say so
        ASSERT_TRUE( 2 == read.weights.size() && read.weights[ 0 ].empty() && 2 == notes.size() );

        // an object that is no TerrainData
        CUnityYamlFile file;
        ASSERT_TRUE( CUnitySerializedFileReader::Parse( reinterpret_cast< const char* >( &bytes[ 0 ] ), (UInt32) bytes.size(), file, problem ) );
        ASSERT_FALSE( CUnityTerrainDataReader::Read( file, 77, read, notes, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: five layers on two alpha textures, ARGB32 swizzled, an unknown format is a note" )
    try
    {
        CUnityTerrainData terrain = MakeTerrain();
        terrain.layers.resize( 5, terrain.layers[ 0 ] );

        // two textures of 2 x 2 RGBA32 texels: texture 0 has the value (t * 4 + texel) in channel c as 10 * c + texel
        GUCEF::vector< GUCEF::vector< UInt8 > > textures( 2 );
        for ( UInt32 t=0; t<2; ++t )
            for ( UInt32 texel=0; texel<4; ++texel )
                for ( UInt32 c=0; c<4; ++c )
                    textures[ t ].push_back( (UInt8) ( 100 * t + 10 * c + texel ) );
        CTerrainLayout layout;
        layout.textureCount = 2;
        CUnityTerrainData read;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, layout, textures ), read, notes, problem ) );
        ASSERT_TRUE( 2 == read.alphamapResolution && 5 == read.weights.size() );
        for ( UInt32 l=0; l<5; ++l )
            ASSERT_TRUE( 4 == read.weights[ l ].size() );
        // layer 4 is channel R of texture 1; layer 2 channel B of texture 0
        ASSERT_TRUE( 100 == read.weights[ 4 ][ 0 ] && 103 == read.weights[ 4 ][ 3 ] && 20 == read.weights[ 2 ][ 0 ] && 23 == read.weights[ 2 ][ 3 ] && 31 == read.weights[ 3 ][ 1 ] );

        // ARGB32 stores the alpha first: the channels are rotated into RGBA
        layout.textureFormat = 5;
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, layout, textures ), read, notes, problem ) );
        ASSERT_TRUE( 10 == read.weights[ 0 ][ 0 ] && 20 == read.weights[ 1 ][ 0 ] && 30 == read.weights[ 2 ][ 0 ] && 0 == read.weights[ 3 ][ 0 ] );

        // a compressed format cannot be read: the weights are left out and a note names the reason
        layout.textureFormat = 12;
        notes.clear();
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, layout, textures ), read, notes, problem ) );
        ASSERT_TRUE( read.weights[ 0 ].empty() && !notes.empty() );
        bool named = false;
        for ( size_t n=0; n<notes.size(); ++n )
            named = named || notes[ n ].HasSubstr( "texture format 12" ) >= 0;
        ASSERT_TRUE( named );

        // the same through the pixel reader
        CORE::CDataNode body( "Texture2D", GUCEF_DATATYPE_OBJECT );
        body.SetAttribute( "m_Width", "2" );
        body.SetAttribute( "m_Height", "1" );
        body.SetAttribute( "m_TextureFormat", "5" );
        body.SetAttribute( "image data", "ff0a141e" "80000102" );
        UInt32 width = 0, height = 0;
        GUCEF::vector< UInt8 > rgba;
        ASSERT_TRUE( CUnityTerrainDataReader::ReadTexturePixels( body, width, height, rgba, problem ) );
        ASSERT_TRUE( 2 == width && 1 == height && 8 == rgba.size() && 10 == rgba[ 0 ] && 20 == rgba[ 1 ] && 30 == rgba[ 2 ] && 255 == rgba[ 3 ] && 0 == rgba[ 4 ] && 1 == rgba[ 5 ] && 2 == rgba[ 6 ] && 128 == rgba[ 7 ] );
        body.SetAttribute( "m_TextureFormat", "12" );
        ASSERT_FALSE( CUnityTerrainDataReader::ReadTexturePixels( body, width, height, rgba, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        body.SetAttribute( "m_TextureFormat", "1" );
        body.SetAttribute( "image data", "01" );
        ASSERT_FALSE( CUnityTerrainDataReader::ReadTexturePixels( body, width, height, rgba, problem ) );
        body.SetAttribute( "image data", "2040" );
        ASSERT_TRUE( CUnityTerrainDataReader::ReadTexturePixels( body, width, height, rgba, problem ) && 255 == rgba[ 0 ] && 0x20 == rgba[ 3 ] && 0x40 == rgba[ 7 ] );

        // the data of a texture that lives in a resource file is not in the asset
        CORE::CDataNode* stream = body.AddChild( "m_StreamData", GUCEF_DATATYPE_OBJECT );
        stream->SetAttribute( "path", "archive:/CAB-1234/CAB-1234.resS" );
        ASSERT_FALSE( CUnityTerrainDataReader::ReadTexturePixels( body, width, height, rgba, problem ) );
        ASSERT_TRUE( "streamed texture data is not in the asset" == problem );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: detail density of the patches, detail prototypes with unknown fields, waving grass" )
    try
    {
        CUnityTerrainData terrain = MakeTerrain();
        terrain.detailResolution = 4;
        CUnityTerrainData::SDetailPrototype unpainted, painted;
        painted.prototype = CUnityReference( 100100000, PrefabGuid, 2 );
        painted.usePrototypeMesh = true;
        painted.renderMode = 1;
        painted.minWidth = 0.5f;
        painted.maxWidth = 1.5f;
        painted.minHeight = 1.0f;
        painted.maxHeight = 2.0f;
        painted.noiseSeed = 42;
        painted.noiseSpread = 0.25f;
        painted.holeTestRadius = 0.125f;
        painted.healthyColour[ 0 ] = 0.5f;
        painted.dryColour[ 1 ] = 0.25f;
        painted.useInstancing = true;
        terrain.detailPrototypes.push_back( unpainted );
        terrain.detailPrototypes.push_back( painted );
        // the patch at column 1, row 0 holds prototype 1: counts 1 2 3 4 in the cells (x 2, z 0), (3, 0), (2, 1), (3, 1)
        terrain.detailDensity.resize( 2 );
        terrain.detailDensity[ 1 ].assign( 16, 0 );
        terrain.detailDensity[ 1 ][ 0 * 4 + 2 ] = 1;
        terrain.detailDensity[ 1 ][ 0 * 4 + 3 ] = 2;
        terrain.detailDensity[ 1 ][ 1 * 4 + 2 ] = 3;
        terrain.detailDensity[ 1 ][ 1 * 4 + 3 ] = 4;
        terrain.wavingGrassTint[ 0 ] = 0.5f;
        terrain.wavingGrassStrength = 0.25f;
        terrain.wavingGrassAmount = 0.5f;
        terrain.wavingGrassSpeed = 0.75f;

        CUnityTerrainData read;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, CTerrainLayout(), GUCEF::vector< GUCEF::vector< UInt8 > >() ), read, notes, problem ) );
        ASSERT_TRUE( 4 == read.detailResolution && 0 == read.detailScatterMode && 2 == read.detailPrototypes.size() && 2 == read.detailDensity.size() );
        ASSERT_TRUE( read.detailDensity[ 0 ].empty() && 16 == read.detailDensity[ 1 ].size() );
        ASSERT_TRUE( read.detailDensity[ 1 ] == terrain.detailDensity[ 1 ] );
        ASSERT_TRUE( 1 == read.detailDensity[ 1 ][ 0 * 4 + 2 ] && 2 == read.detailDensity[ 1 ][ 0 * 4 + 3 ] && 3 == read.detailDensity[ 1 ][ 1 * 4 + 2 ] && 4 == read.detailDensity[ 1 ][ 1 * 4 + 3 ] && 0 == read.detailDensity[ 1 ][ 0 ] );

        const CUnityTerrainData::SDetailPrototype& prototype = read.detailPrototypes[ 1 ];
        ASSERT_TRUE( 100100000 == prototype.prototype.fileId && PrefabGuid == prototype.prototype.guid && prototype.usePrototypeMesh && 1 == prototype.renderMode );
        ASSERT_TRUE( 0.5f == prototype.minWidth && 1.5f == prototype.maxWidth && 1.0f == prototype.minHeight && 2.0f == prototype.maxHeight && 42 == prototype.noiseSeed );
        ASSERT_TRUE( 0.25f == prototype.noiseSpread && 0.125f == prototype.holeTestRadius && 0.5f == prototype.healthyColour[ 0 ] && 0.25f == prototype.dryColour[ 1 ] && prototype.useInstancing );
        // a field the reader has no member for stays under its name
        ASSERT_TRUE( 0.75f == CUnityYamlReader::GetFloat( prototype.extras, "alignToGround", 0.0f ) );
        ASSERT_TRUE( read.detailPrototypes[ 0 ].prototype.IsNull() );
        ASSERT_TRUE( 0.5f == read.wavingGrassTint[ 0 ] && 0.25f == read.wavingGrassStrength && 0.5f == read.wavingGrassAmount && 0.75f == read.wavingGrassSpeed );

        // the assembly on its own: a patch that holds more counts than its layers have cells is refused
        CORE::CDataNode database( "m_DetailDatabase", GUCEF_DATATYPE_OBJECT );
        database.SetAttribute( "m_PatchCount", "2" );
        database.SetAttribute( "m_PatchSamples", "2" );
        CORE::CDataNode* patches = database.AddChild( "m_Patches", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* patch = patches->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        patch->SetAttribute( "layerIndices", "01" );
        patch->SetAttribute( "numberOfObjects", "010203" );
        UInt32 resolution = 0;
        GUCEF::vector< GUCEF::vector< UInt8 > > density;
        ASSERT_FALSE( CUnityTerrainDataReader::AssembleDetailDensity( database, 2, resolution, density, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        patch->SetAttribute( "numberOfObjects", "01020304" );
        ASSERT_TRUE( CUnityTerrainDataReader::AssembleDetailDensity( database, 2, resolution, density, problem ) );
        ASSERT_TRUE( 4 == resolution && 2 == density.size() && density[ 0 ].empty() && 16 == density[ 1 ].size() && 1 == density[ 1 ][ 0 ] && 2 == density[ 1 ][ 1 ] && 3 == density[ 1 ][ 4 ] && 4 == density[ 1 ][ 5 ] );
        // a prototype past the list is not painted
        patch->SetAttribute( "layerIndices", "09" );
        ASSERT_TRUE( CUnityTerrainDataReader::AssembleDetailDensity( database, 2, resolution, density, problem ) && density[ 0 ].empty() && density[ 1 ].empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: trees with their colours and prototypes" )
    try
    {
        CUnityTerrainData terrain = MakeTerrain();
        CUnityTerrainData::STreeInstance tree;
        tree.position[ 0 ] = 0.25f;
        tree.position[ 1 ] = 0.5f;
        tree.position[ 2 ] = 0.75f;
        tree.widthScale = 0.9f;
        tree.heightScale = 1.1f;
        tree.rotation = 3.0f;
        tree.colour = 0xFFC8C8C8u;
        tree.lightmapColour = 0xFFFFFFFFu;
        tree.prototype = 1;
        terrain.trees.push_back( tree );
        tree.position[ 0 ] = 1.0f;
        tree.colour = 0x80102030u;
        tree.prototype = 0;
        terrain.trees.push_back( tree );
        CUnityTerrainData::STreePrototype prototype;
        prototype.prefab = CUnityReference( 100100000, PrefabGuid, 2 );
        prototype.bendFactor = 0.5f;
        prototype.navMeshLod = 2147483647;
        terrain.treePrototypes.push_back( prototype );
        prototype.prefab = CUnityReference( 100200000, PrefabGuid, 2 );
        prototype.bendFactor = 0.0f;
        terrain.treePrototypes.push_back( prototype );

        CUnityTerrainData read;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, CTerrainLayout(), GUCEF::vector< GUCEF::vector< UInt8 > >() ), read, notes, problem ) );
        ASSERT_TRUE( 2 == read.trees.size() && 2 == read.treePrototypes.size() );
        const CUnityTerrainData::STreeInstance& first = read.trees[ 0 ];
        ASSERT_TRUE( 0.25f == first.position[ 0 ] && 0.5f == first.position[ 1 ] && 0.75f == first.position[ 2 ] && 0.9f == first.widthScale && 1.1f == first.heightScale && 3.0f == first.rotation );
        ASSERT_TRUE( 0xFFC8C8C8u == first.colour && 0xFFFFFFFFu == first.lightmapColour && 1 == first.prototype );
        ASSERT_TRUE( 0x80102030u == read.trees[ 1 ].colour && 1.0f == read.trees[ 1 ].position[ 0 ] && 0 == read.trees[ 1 ].prototype );
        // the colour is r | g << 8 | b << 16 | a << 24
        ASSERT_TRUE( 0xC8 == ( first.colour & 0xFF ) && 0xFF == ( first.colour >> 24 ) );
        ASSERT_TRUE( 100100000 == read.treePrototypes[ 0 ].prefab.fileId && PrefabGuid == read.treePrototypes[ 0 ].prefab.guid && 0.5f == read.treePrototypes[ 0 ].bendFactor && 2147483647 == read.treePrototypes[ 0 ].navMeshLod );
        ASSERT_TRUE( 100200000 == read.treePrototypes[ 1 ].prefab.fileId );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: the layouts of other versions: SplatPrototype layers, a heightmap of m_Width and m_Height" )
    try
    {
        CUnityTerrainData terrain = MakeTerrain();
        CTerrainLayout layout;
        layout.legacySplats = true;
        layout.widthAndHeight = true;
        CUnityTerrainData read;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( ReadTerrainFile( MakeTerrainFile( terrain, layout, GUCEF::vector< GUCEF::vector< UInt8 > >() ), read, notes, problem ) );
        ASSERT_TRUE( 3 == read.resolution && read.heights == terrain.heights && read.holes.empty() );
        ASSERT_TRUE( 2 == read.layers.size() && read.layers[ 0 ].isLegacySplat && read.layers[ 1 ].isLegacySplat );
        const CORE::CDataNode& splat = read.layers[ 1 ].legacySplat;
        ASSERT_TRUE( 1101 == CUnityReference::Get( splat, "texture" ).fileId && 0.5f == CUnityYamlReader::GetFloat( splat, "smoothness", 0.0f ) );
        Float32 tileSize[ 2 ] = { 0.0f, 0.0f };
        ASSERT_TRUE( CUnityYamlReader::GetComponents( splat, "tileSize", "xy", tileSize ) && 4.0f == tileSize[ 0 ] && 6.0f == tileSize[ 1 ] );

        // a heightmap with fewer heights than its size is a problem
        terrain.resolution = 4;
        CUnityTerrainData refused;
        ASSERT_FALSE( ReadTerrainFile( MakeTerrainFile( terrain, CTerrainLayout(), GUCEF::vector< GUCEF::vector< UInt8 > >() ), refused, notes, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: a text file with the heights as a sequence and as hexadecimal text gives the same terrain" )
    try
    {
        const CORE::CString head = "--- !u!156 &15600000\nTerrainData:\n  serializedVersion: 5\n  m_Name: TextHills\n"
                                   "  m_SplatDatabase:\n    m_TerrainLayers:\n    - {fileID: 4800000, guid: aa112233445566778899aabbccddeeff, type: 2}\n"
                                   "    m_AlphaTextures: []\n    m_AlphamapResolution: 2\n"
                                   "  m_DetailDatabase:\n    m_DetailPrototypes: []\n    m_Patches: []\n    m_PatchCount: 0\n    m_PatchSamples: 0\n"
                                   "    m_TreeInstances:\n    - position: {x: 0.5, y: 0.25, z: 0.75}\n      widthScale: 1\n      heightScale: 1.5\n      rotation: 2\n"
                                   "      color: {rgba: 4291348680}\n      lightmapColor: {rgba: 4294967295}\n      index: 0\n"
                                   "    m_TreePrototypes:\n    - prefab: {fileID: 100100000, guid: bb112233445566778899aabbccddeeff, type: 3}\n      bendFactor: 0\n      navMeshLod: 2\n"
                                   "  m_Heightmap:\n    serializedVersion: 5\n    m_Resolution: 3\n    m_Scale: {x: 2, y: 600, z: 4}\n    m_Holes:\n";
        // heights 0, 1, -5, 32766, 100, 200, 300, 400, 500: as a block sequence and as hex of the little endian values
        const CORE::CString sequence = head + "    m_Heights:\n    - 0\n    - 1\n    - -5\n    - 32766\n    - 100\n    - 200\n    - 300\n    - 400\n    - 500\n";
        const CORE::CString hexText = head + "    m_Heights: 00000100fbfffe7f6400c8002c019001f401\n";
        CUnityTerrainData fromSequence, fromHex;
        for ( UInt32 form=0; form<2; ++form )
        {
            CUnityYamlFile file;
            CORE::CString problem;
            ASSERT_TRUE( CUnityYamlReader::Parse( 0 == form ? sequence : hexText, file, problem ) );
            CORE::CString::StringVector notes;
            ASSERT_TRUE( CUnityTerrainDataReader::Read( file, 15600000, 0 == form ? fromSequence : fromHex, notes, problem ) );
            // the negative height is set to 0 and said so
            bool said = false;
            for ( size_t n=0; n<notes.size(); ++n )
                said = said || notes[ n ].HasSubstr( "negative heights" ) >= 0;
            ASSERT_TRUE( said );
        }
        ASSERT_TRUE( 9 == fromSequence.heights.size() && fromSequence.heights == fromHex.heights );
        ASSERT_TRUE( 0 == fromSequence.heights[ 2 ] && 32766 == fromSequence.heights[ 3 ] && 500 == fromSequence.heights[ 8 ] );
        ASSERT_TRUE( "TextHills" == fromSequence.name && 3 == fromSequence.resolution && 600.0f == fromSequence.scale[ 1 ] && fromSequence.holes.empty() );
        ASSERT_TRUE( 1 == fromSequence.layers.size() && 1 == fromSequence.trees.size() && 0xFFC8C8C8u == fromSequence.trees[ 0 ].colour && 1.5f == fromSequence.trees[ 0 ].heightScale );
        ASSERT_TRUE( 1 == fromSequence.treePrototypes.size() && 2 == fromSequence.treePrototypes[ 0 ].navMeshLod );
        ASSERT_TRUE( fromHex.trees.size() == 1 && fromHex.layers.size() == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainData: resampling a corner aligned picture" )
    try
    {
        // 2 x 2 to 3 x 3: the corners stay, the middle texel is the mean of the four
        const UInt8 source[ 4 ] = { 0, 100, 100, 200 };
        GUCEF::vector< UInt8 > out;
        CUnityTerrainDataReader::ResampleCornerAligned( source, 2, 3, out );
        ASSERT_TRUE( 9 == out.size() );
        ASSERT_TRUE( 0 == out[ 0 ] && 100 == out[ 2 ] && 100 == out[ 6 ] && 200 == out[ 8 ] && 100 == out[ 4 ] && 50 == out[ 1 ] && 50 == out[ 3 ] && 150 == out[ 5 ] && 150 == out[ 7 ] );

        // the same size is the same picture, a single texel fills the target
        CUnityTerrainDataReader::ResampleCornerAligned( source, 2, 2, out );
        ASSERT_TRUE( 4 == out.size() && 0 == out[ 0 ] && 100 == out[ 1 ] && 100 == out[ 2 ] && 200 == out[ 3 ] );
        const UInt8 one[ 1 ] = { 77 };
        CUnityTerrainDataReader::ResampleCornerAligned( one, 1, 3, out );
        ASSERT_TRUE( 9 == out.size() && 77 == out[ 4 ] );

        // down: 3 x 3 to 2 x 2 keeps the corners
        const UInt8 nine[ 9 ] = { 10, 20, 30, 40, 50, 60, 70, 80, 90 };
        CUnityTerrainDataReader::ResampleCornerAligned( nine, 3, 2, out );
        ASSERT_TRUE( 4 == out.size() && 10 == out[ 0 ] && 30 == out[ 1 ] && 70 == out[ 2 ] && 90 == out[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
PerformUnityTerrainLayerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.TerrainLayer" );

    const bool written = WriteLayerPackage();

    GUCEF_TESTFW_TESTCASE( "TerrainLayer with a mask map: the remaps become the exact operation lists, the height is the B of the mask, height blend comes from the template" )
    try
    {
        ASSERT_TRUE( written );
        CLayerFixture fixture;
        ASSERT_TRUE( fixture.Open( "layermask", "Assets/Terrain/Masked.terrainlayer" ) );
        const CORE::CString path = fixture.context.ToVfsPath( "Assets/Terrain/Masked.terrainlayer" );
        CUnityProject project( fixture.context, fixture.scene, fixture.report, path );
        CUnityMaterialReader materials( project );
        const CORE::CDataNode* mapping = FindLayerMapping( project, path );
        ASSERT_TRUE( GUCEF_NULL != mapping );
        if ( GUCEF_NULL == mapping )
            return;

        CUnityMaterialReader::STerrainSurface surface;
        CAssetMaterial material;
        CAssetTerrainLayer layer;
        ASSERT_TRUE( materials.MapTerrainLayer( *mapping, false, path, surface, material, layer ) );
        ASSERT_TRUE( "Masked" == material.name && "Masked" == layer.name );
        ASSERT_TRUE( Near( 0.5f, material.baseColorFactor[ 0 ] ) && Near( 0.6f, material.baseColorFactor[ 1 ] ) && Near( 0.7f, material.baseColorFactor[ 2 ] ) && Near( 1.0f, material.baseColorFactor[ 3 ] ) );
        ASSERT_TRUE( Near( 1.0f, material.metallicFactor ) && Near( 1.0f, material.roughnessFactor ) );
        ASSERT_TRUE( material.baseColorTexture.IsUsed() && material.normalTexture.IsUsed() && material.metallicRoughnessTexture.IsUsed() && material.occlusionTexture.IsUsed() );
        ASSERT_TRUE( Near( -2.0f, material.normalTexture.scale ) );
        ASSERT_TRUE( Near( 15.0f, layer.repeatLength[ 0 ] ) && Near( 20.0f, layer.repeatLength[ 1 ] ) && Near( 1.0f, layer.offset[ 0 ] ) && Near( 2.0f, layer.offset[ 1 ] ) );

        // B <- R and G <- A, B scaled by x of the remap, G by w, then G inverted to roughness
        ASSERT_TRUE( material.metallicRoughnessTexture.textureIndex >= 0 );
        if ( material.metallicRoughnessTexture.textureIndex >= 0 )
        {
            const CAssetTexture& texture = fixture.scene.textures[ material.metallicRoughnessTexture.textureIndex ];
            const Int32 packSources[ 4 ] = { -1, 0, 0, -1 };
            const UInt32 packChannels[ 4 ] = { 0, 3, 0, 0 };
            ASSERT_TRUE( 1 == texture.sources.size() && texture.sources[ 0 ].EndsWith( "Ground_m.png" ) );
            ASSERT_TRUE( 4 == texture.operations.size() );
            if ( 4 == texture.operations.size() )
            {
                ASSERT_TRUE( IsPack( texture.operations[ 0 ], packSources, packChannels ) );
                ASSERT_TRUE( IsScaleBias( texture.operations[ 1 ], 0x4, 0.8f, 0.1f ) );
                ASSERT_TRUE( IsScaleBias( texture.operations[ 2 ], 0x2, 0.6f, 0.4f ) );
                ASSERT_TRUE( TEXTUREOPERATION_INVERT == texture.operations[ 3 ].type && 0x2 == texture.operations[ 3 ].channelMask );
            }
            ASSERT_TRUE( TEXTUREUSAGE_MASK == texture.usage );
        }

        // the occlusion is G of the mask with its remap, the height B
        if ( material.occlusionTexture.textureIndex >= 0 )
        {
            const CAssetTexture& texture = fixture.scene.textures[ material.occlusionTexture.textureIndex ];
            const Int32 packSources[ 4 ] = { 0, -1, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 1, 0, 0, 0 };
            ASSERT_TRUE( 2 == texture.operations.size() );
            if ( 2 == texture.operations.size() )
            {
                ASSERT_TRUE( IsPack( texture.operations[ 0 ], packSources, packChannels ) );
                ASSERT_TRUE( IsScaleBias( texture.operations[ 1 ], 0x1, 0.6f, 0.2f ) );
            }
        }
        ASSERT_TRUE( 1 == layer.height.sources.size() && 2 == layer.height.operations.size() );
        if ( 2 == layer.height.operations.size() )
        {
            const Int32 packSources[ 4 ] = { 0, -1, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 2, 0, 0, 0 };
            ASSERT_TRUE( IsPack( layer.height.operations[ 0 ], packSources, packChannels ) );
            ASSERT_TRUE( IsScaleBias( layer.height.operations[ 1 ], 0x1, 0.4f, 0.3f ) );
        }

        // without height blend in the template the layers blend by weight; the layer holds the template's transition either way
        ASSERT_TRUE( TERRAINBLEND_WEIGHT == layer.blendMode );

        // the template of the package: height blend with its transition
        const CORE::CString templatePath = fixture.context.ToVfsPath( "Assets/Terrain/M_Terrain.mat" );
        CUnityMaterialReader::STerrainSurface blended;
        ASSERT_TRUE( materials.ReadTerrainTemplate( CUnityReference( 2100000, GuidTemplate, 2 ), blended ) );
        ASSERT_TRUE( blended.templateFound && blended.heightBlend && Near( 0.15f, blended.heightTransition ) );
        CAssetMaterial blendedMaterial;
        CAssetTerrainLayer blendedLayer;
        ASSERT_TRUE( materials.MapTerrainLayer( *mapping, false, path, blended, blendedMaterial, blendedLayer ) );
        ASSERT_TRUE( TERRAINBLEND_HEIGHTTRANSITION == blendedLayer.blendMode && Near( 0.15f, blendedLayer.heightTransition ) );
        ASSERT_TRUE( !templatePath.IsNULLOrEmpty() );

        // the textures of equal sources and operations are shared by the layers
        const size_t textureCount = fixture.scene.textures.size();
        CAssetMaterial again;
        CAssetTerrainLayer againLayer;
        ASSERT_TRUE( materials.MapTerrainLayer( *mapping, false, path, blended, again, againLayer ) );
        ASSERT_TRUE( textureCount == fixture.scene.textures.size() );

        // the facts of the layer that have no slot are kept
        ASSERT_TRUE( "TerrainLayer" == material.source.shaderName );
        const CORE::CDataNode* specular = material.source.properties.FindChild( "specular" );
        ASSERT_TRUE( GUCEF_NULL != specular && Near( 0.3f, specular->GetAttributeValue( "b" ).AsFloat32( -1.0f, true ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainLayer without a mask map: metallic factor, roughness from the alpha of the diffuse map, weight blending" )
    try
    {
        ASSERT_TRUE( written );
        CLayerFixture fixture;
        ASSERT_TRUE( fixture.Open( "layersmooth", "Assets/Terrain/Smooth.terrainlayer" ) );
        const CORE::CString path = fixture.context.ToVfsPath( "Assets/Terrain/Smooth.terrainlayer" );
        CUnityProject project( fixture.context, fixture.scene, fixture.report, path );
        CUnityMaterialReader materials( project );
        const CORE::CDataNode* mapping = FindLayerMapping( project, path );
        ASSERT_TRUE( GUCEF_NULL != mapping );
        if ( GUCEF_NULL == mapping )
            return;

        // a smoothness of 0.226 and a metallic of 0.25: the roughness picture is G = 1 - 0.226 * alpha, B is 1 so the factor 0.25 is the metallic
        CUnityMaterialReader::STerrainSurface surface;
        CAssetMaterial material;
        CAssetTerrainLayer layer;
        ASSERT_TRUE( materials.MapTerrainLayer( *mapping, false, path, surface, material, layer ) );
        ASSERT_TRUE( Near( 0.25f, material.metallicFactor ) && Near( 1.0f, material.roughnessFactor ) );
        ASSERT_TRUE( material.baseColorTexture.IsUsed() && !material.normalTexture.IsUsed() && !material.occlusionTexture.IsUsed() );
        ASSERT_TRUE( layer.height.sources.empty() && TERRAINBLEND_WEIGHT == layer.blendMode );
        ASSERT_TRUE( material.metallicRoughnessTexture.IsUsed() && material.metallicRoughnessTexture.textureIndex >= 0 );
        if ( material.metallicRoughnessTexture.IsUsed() && material.metallicRoughnessTexture.textureIndex >= 0 )
        {
            const CAssetTexture& texture = fixture.scene.textures[ material.metallicRoughnessTexture.textureIndex ];
            const Int32 packSources[ 4 ] = { -1, 0, -1, -1 };
            const UInt32 packChannels[ 4 ] = { 0, 3, 0, 0 };
            ASSERT_TRUE( 1 == texture.sources.size() && texture.sources[ 0 ].EndsWith( "Ground_d.png" ) );
            ASSERT_TRUE( 4 == texture.operations.size() );
            if ( 4 == texture.operations.size() )
            {
                ASSERT_TRUE( IsPack( texture.operations[ 0 ], packSources, packChannels ) );
                ASSERT_TRUE( IsScaleBias( texture.operations[ 1 ], 0x4, 0.0f, 1.0f ) );
                ASSERT_TRUE( IsScaleBias( texture.operations[ 2 ], 0x2, 0.226f, 0.0f ) );
                ASSERT_TRUE( TEXTUREOPERATION_INVERT == texture.operations[ 3 ].type && 0x2 == texture.operations[ 3 ].channelMask );
            }
        }

        // a smoothness of 0 needs no picture: the roughness is 1
        const CORE::CString plainPath = fixture.context.ToVfsPath( "Assets/Terrain/Plain.terrainlayer" );
        const CORE::CDataNode* plainMapping = FindLayerMapping( project, plainPath );
        ASSERT_TRUE( GUCEF_NULL != plainMapping );
        if ( GUCEF_NULL != plainMapping )
        {
            CAssetMaterial plain;
            CAssetTerrainLayer plainLayer;
            ASSERT_TRUE( materials.MapTerrainLayer( *plainMapping, false, plainPath, surface, plain, plainLayer ) );
            ASSERT_TRUE( !plain.metallicRoughnessTexture.IsUsed() && Near( 0.0f, plain.metallicFactor ) && Near( 1.0f, plain.roughnessFactor ) );
            ASSERT_TRUE( Near( 1.0f, plain.normalTexture.scale ) && !plain.normalTexture.IsUsed() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainLayer as SplatPrototype: tile size, offset, metallic and smoothness of the legacy members; a missing texture is a warning naming the GUID" )
    try
    {
        ASSERT_TRUE( written );
        CLayerFixture fixture;
        ASSERT_TRUE( fixture.Open( "layerlegacy", "Assets/Terrain/Legacy.terrainlayer" ) );
        const CORE::CString path = fixture.context.ToVfsPath( "Assets/Terrain/Legacy.terrainlayer" );
        CUnityProject project( fixture.context, fixture.scene, fixture.report, path );
        CUnityMaterialReader materials( project );
        const CORE::CDataNode* mapping = FindLayerMapping( project, path );
        ASSERT_TRUE( GUCEF_NULL != mapping );
        if ( GUCEF_NULL == mapping )
            return;
        CUnityMaterialReader::STerrainSurface surface;
        CAssetMaterial material;
        CAssetTerrainLayer layer;
        ASSERT_TRUE( materials.MapTerrainLayer( *mapping, true, path, surface, material, layer ) );
        ASSERT_TRUE( Near( 8.0f, layer.repeatLength[ 0 ] ) && Near( 9.0f, layer.repeatLength[ 1 ] ) && Near( 3.0f, layer.offset[ 0 ] ) && Near( 4.0f, layer.offset[ 1 ] ) );
        ASSERT_TRUE( Near( 0.4f, material.metallicFactor ) && material.baseColorTexture.IsUsed() && material.normalTexture.IsUsed() );
        ASSERT_TRUE( Near( 1.0f, material.normalTexture.scale ) && TERRAINBLEND_WEIGHT == layer.blendMode && layer.height.sources.empty() );
        ASSERT_TRUE( material.metallicRoughnessTexture.IsUsed() && Near( 1.0f, material.roughnessFactor ) );

        // a texture that is not in the package: the layer is grey, a warning names the GUID
        const CORE::CString lostPath = fixture.context.ToVfsPath( "Assets/Terrain/Lost.terrainlayer" );
        const CORE::CDataNode* lostMapping = FindLayerMapping( project, lostPath );
        ASSERT_TRUE( GUCEF_NULL != lostMapping );
        if ( GUCEF_NULL != lostMapping )
        {
            CAssetMaterial lost;
            CAssetTerrainLayer lostLayer;
            ASSERT_TRUE( materials.MapTerrainLayer( *lostMapping, false, lostPath, surface, lost, lostLayer ) );
            ASSERT_TRUE( !lost.baseColorTexture.IsUsed() && Near( 1.0f, lost.roughnessFactor ) );
            ASSERT_TRUE( 1 == CountItems( fixture.report, REPORTITEM_WARNING, GuidLostTexture ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material template of a Terrain: a known default is found, an unknown GUID gives weight blending and an info, no template gives the defaults" )
    try
    {
        ASSERT_TRUE( written );
        CLayerFixture fixture;
        ASSERT_TRUE( fixture.Open( "layertemplate", "Assets/Terrain/Plain.terrainlayer" ) );
        CUnityProject project( fixture.context, fixture.scene, fixture.report, fixture.context.ToVfsPath( "Assets/Terrain/Plain.terrainlayer" ) );
        CUnityMaterialReader materials( project );

        CUnityMaterialReader::STerrainSurface urp;
        ASSERT_TRUE( materials.ReadTerrainTemplate( CUnityReference( 2100000, "594ea882c5a793440b60ff72d896021e", 2 ), urp ) );
        ASSERT_TRUE( urp.templateFound && !urp.heightBlend && !urp.shaderName.IsNULLOrEmpty() );
        CUnityMaterialReader::STerrainSurface hdrp;
        ASSERT_TRUE( materials.ReadTerrainTemplate( CUnityReference( 2100000, "22ff8771d87ef27429e670136399094b", 2 ), hdrp ) );
        ASSERT_TRUE( hdrp.templateFound && !hdrp.heightBlend );
        ASSERT_TRUE( 0 == CountItems( fixture.report, REPORTITEM_INFO, "material template" ) );

        CUnityMaterialReader::STerrainSurface unknown;
        ASSERT_FALSE( materials.ReadTerrainTemplate( CUnityReference( 2100000, GuidUnknownTemplate, 2 ), unknown ) );
        ASSERT_TRUE( !unknown.templateFound && !unknown.heightBlend );
        ASSERT_TRUE( 1 == CountItems( fixture.report, REPORTITEM_INFO, GuidUnknownTemplate ) );

        CUnityMaterialReader::STerrainSurface none;
        ASSERT_FALSE( materials.ReadTerrainTemplate( CUnityReference(), none ) );
        ASSERT_TRUE( !none.templateFound && !none.heightBlend && Near( 0.1f, none.heightTransition ) );
        ASSERT_TRUE( 1 == CountItems( fixture.report, REPORTITEM_INFO, "material template" ) );

        const CUnityBuiltins::SDefaultTerrainMaterial* found = CUnityBuiltins::FindDefaultTerrainMaterial( "594ea882c5a793440b60ff72d896021e" );
        ASSERT_TRUE( GUCEF_NULL != found && GUCEF_NULL == CUnityBuiltins::FindDefaultTerrainMaterial( GuidUnknownTemplate ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
