/*
 *  assetpluginUNITY_TestApp: Tests of the Terrain component and the TerrainData asset in scenes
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

#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CTextureBaker.h"
#include "assetpluginUNITY_CUnityImporter.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityTerrain.h"
#include "TestUnityTerrainScene.h"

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

typedef CORE::CString TText;

const char* const GuidTerrainData = "e0000000000000000000000000000001";
const char* const GuidLayerA = "e0000000000000000000000000000002";
const char* const GuidLayerB = "e0000000000000000000000000000003";
const char* const GuidDiffuse = "e0000000000000000000000000000004";
const char* const GuidPine = "e0000000000000000000000000000005";
const char* const GuidCedar = "e0000000000000000000000000000006";
const char* const GuidWorld = "e0000000000000000000000000000007";
const char* const GuidMissingWorld = "e0000000000000000000000000000008";
const char* const GuidBinaryWorld = "e0000000000000000000000000000009";
const char* const GuidMissingData = "e0000000000000000000000000009999";
const char* const PackagePath = "terrain/world.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/** The TerrainData as text: 3 x 3 heights, a hole, two layers on one alpha texture, one painted detail prototype and three trees on two prototypes */
TText
MakeTerrainDataText( void )
{
    TText text = YamlHeader;
    text += "--- !u!156 &15600000\nTerrainData:\n  serializedVersion: 5\n  m_Name: Hills\n"
            "  m_SplatDatabase:\n    m_TerrainLayers:\n    - {fileID: 15300000, guid: " + TText( GuidLayerA ) + ", type: 2}\n    - {fileID: 15300000, guid: " + TText( GuidLayerB ) + ", type: 2}\n"
            "    m_AlphaTextures:\n    - {fileID: 1101}\n    m_AlphamapResolution: 2\n";
    text += "  m_DetailDatabase:\n    m_DetailPrototypes:\n    - prototype: {fileID: 100100000, guid: " + TText( GuidPine ) + ", type: 3}\n      prototypeTexture: {fileID: 0}\n"
            "      usePrototypeMesh: 1\n      renderMode: 1\n      minWidth: 1\n      maxWidth: 2\n      minHeight: 1.5\n      maxHeight: 2.5\n      noiseSeed: 7\n      noiseSpread: 0.3\n"
            "      healthyColor: {r: 1, g: 1, b: 1, a: 1}\n      dryColor: {r: 0.5, g: 0.5, b: 0.2, a: 1}\n      useInstancing: 0\n      holeTestRadius: 0.1\n"
            "    m_Patches:\n    - layerIndices: 00\n      numberOfObjects: 01020304\n    m_PatchCount: 1\n    m_PatchSamples: 2\n"
            "    m_TreeInstances:\n"
            "    - position: {x: 0.5, y: 0.25, z: 0.75}\n      widthScale: 1\n      heightScale: 1.5\n      rotation: 2\n      color: {rgba: 4291348680}\n      lightmapColor: {rgba: 4294967295}\n      index: 0\n"
            "    - position: {x: 0, y: 0, z: 1}\n      widthScale: 1\n      heightScale: 1\n      rotation: 0\n      color: {rgba: 4291348680}\n      lightmapColor: {rgba: 4294967295}\n      index: 0\n"
            "    - position: {x: 1, y: 1, z: 0}\n      widthScale: 1\n      heightScale: 1\n      rotation: 0\n      color: {rgba: 4291348680}\n      lightmapColor: {rgba: 4294967295}\n      index: 1\n"
            "    m_TreePrototypes:\n    - prefab: {fileID: 100100000, guid: " + TText( GuidPine ) + ", type: 3}\n      bendFactor: 0.5\n      navMeshLod: 1\n"
            "    - prefab: {fileID: 100100000, guid: " + TText( GuidCedar ) + ", type: 3}\n      bendFactor: 0\n      navMeshLod: 0\n";
    // heights 0, 1000, 2000, 3000, 32766, 5000, 6000, 7000, 8000 as little endian hex; one hole at quad 1
    text += "  m_Heightmap:\n    serializedVersion: 5\n    m_Resolution: 3\n    m_Scale: {x: 2, y: 600, z: 4}\n    m_Holes: 01000101\n"
            "    m_Heights: 0000e803d007b80bfe7f88137017581b401f\n";
    // the alpha texture: 2 x 2 RGBA32, R is layer 0 and G layer 1
    text += "--- !u!28 &1101\nTexture2D:\n  m_Name: SplatAlpha 0\n  m_Width: 2\n  m_Height: 2\n  m_TextureFormat: 4\n  m_CompleteImageSize: 16\n"
            "  _typelessdata: ff000000807f000000ff000040bf0000\n";
    return text;
}

bool
WriteTerrainPackage( void )
{
    const TText terrainData = MakeTerrainDataText();

    CTestUnityProject project;
    project.AddFolder( "Assets", "e0000000000000000000000000000100" );
    CORE::CDynamicBuffer png;
    if ( !MakeTestPng( 4, 4, 120, 160, 80, 255, png ) )
        return false;
    project.AddBytes( "Assets/Terrain/Ground_d.png", GuidDiffuse, png,
                      MakeMeta( GuidDiffuse, "TextureImporter:\n  serializedVersion: 4\n  mipmaps:\n    sRGBTexture: 1\n  textureSettings:\n    wrapMode: 0\n  textureType: 0\n  userData: \n" ) );
    const TText layerMeta = "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 15300000\n  userData: \n";
    const TText layerBody = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!1953259897 &15300000\nTerrainLayer:\n  m_ObjectHideFlags: 0\n  m_Name: ";
    const TText layerTail = "  m_DiffuseTexture: {fileID: 2800000, guid: " + TText( GuidDiffuse ) + ", type: 3}\n  m_NormalMapTexture: {fileID: 0}\n  m_MaskMapTexture: {fileID: 0}\n"
                            "  m_TileSize: {x: 15, y: 15}\n  m_TileOffset: {x: 0, y: 0}\n  m_Metallic: 0\n  m_Smoothness: 0\n  m_NormalScale: 1\n";
    project.AddText( "Assets/Terrain/Grass.terrainlayer", GuidLayerA, layerBody + "Grass\n" + layerTail, MakeMeta( GuidLayerA, layerMeta ) );
    project.AddText( "Assets/Terrain/Rock.terrainlayer", GuidLayerB, layerBody + "Rock\n" + layerTail, MakeMeta( GuidLayerB, layerMeta ) );
    project.AddText( "Assets/Terrain/Hills.asset", GuidTerrainData, terrainData,
                     MakeMeta( GuidTerrainData, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 15600000\n  userData: \n" ) );

    // the tree prototypes: a prefab with a root scale of 2, and a SpeedTree file
    project.AddText( "Assets/Trees/Pine.prefab", GuidPine,
                     TText( YamlHeader ) + "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  m_Layer: 0\n  m_Name: Pine\n  m_IsActive: 1\n"
                     "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
                     "  m_LocalScale: {x: 2, y: 2, z: 2}\n  m_Children: []\n  m_Father: {fileID: 0}\n",
                     MakeMeta( GuidPine, "PrefabImporter:\n  userData: \n" ) );
    CORE::CDynamicBuffer tree;
    const char treeBytes[ 4 ] = { 'S', 'P', 'M', 0 };
    tree.CopyFrom( 4, treeBytes );
    project.AddBytes( "Assets/Trees/Cedar.spm", GuidCedar, tree, MakeMeta( GuidCedar, "SpeedTreeImporter:\n  userData: \n" ) );

    // the scene: a rotated node at (10, 5, 20) with the Terrain and its collider
    TText world = YamlHeader;
    world += "--- !u!1 &500\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 501}\n  - component: {fileID: 502}\n  - component: {fileID: 503}\n"
             "  m_Layer: 0\n  m_Name: Ground\n  m_IsActive: 1\n";
    world += "--- !u!4 &501\nTransform:\n  m_GameObject: {fileID: 500}\n  m_LocalRotation: {x: 0, y: 0.70710678, z: 0, w: 0.70710678}\n  m_LocalPosition: {x: 10, y: 5, z: 20}\n"
             "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    world += "--- !u!218 &502\nTerrain:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  serializedVersion: 6\n  m_TerrainData: {fileID: 15600000, guid: " + TText( GuidTerrainData ) + ", type: 2}\n"
             "  m_TreeDistance: 300\n  m_TreeBillboardDistance: 60\n  m_TreeCrossFadeLength: 6\n  m_TreeMaximumFullLODCount: 40\n  m_DetailObjectDistance: 60\n  m_DetailObjectDensity: 0.5\n"
             "  m_HeightmapPixelError: 3\n  m_SplatMapDistance: 800\n  m_ShadowCastingMode: 2\n  m_DrawHeightmap: 1\n  m_DrawTreesAndFoliage: 1\n"
             "  m_MaterialTemplate: {fileID: 0}\n";
    world += "--- !u!154 &503\nTerrainCollider:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  m_Material: {fileID: 0}\n  m_TerrainData: {fileID: 15600000, guid: " + TText( GuidTerrainData ) + ", type: 2}\n"
             "  m_EnableTreeColliders: 1\n";
    project.AddText( "Assets/Scenes/World.unity", GuidWorld, world, MakeMeta( GuidWorld, "DefaultImporter:\n  userData: \n" ) );

    // a scene whose TerrainData is not in the package
    TText missing = YamlHeader;
    missing += "--- !u!1 &500\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 501}\n  - component: {fileID: 502}\n"
               "  m_Layer: 0\n  m_Name: Lost\n  m_IsActive: 1\n";
    missing += "--- !u!4 &501\nTransform:\n  m_GameObject: {fileID: 500}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
               "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    missing += "--- !u!218 &502\nTerrain:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  serializedVersion: 6\n  m_TerrainData: {fileID: 15600000, guid: " + TText( GuidMissingData ) + ", type: 2}\n";
    project.AddText( "Assets/Scenes/Missing.unity", GuidMissingWorld, missing, MakeMeta( GuidMissingWorld, "DefaultImporter:\n  userData: \n" ) );

    // a binary scene with the TerrainData inside the file
    const GUCEF::vector< UInt8 > binary = MakeBinaryTerrainScene();
    CORE::CDynamicBuffer binaryBytes;
    binaryBytes.CopyFrom( (UInt32) binary.size(), &binary[ 0 ] );
    project.AddBytes( "Assets/Scenes/Binary.unity", GuidBinaryWorld, binaryBytes, MakeMeta( GuidBinaryWorld, "DefaultImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

bool
OpenPack( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& id )
{
    CAssetPackManifest manifest;
    manifest.id = id;
    manifest.source = CORE::CString( "/work/" ) + PackagePath;
    manifest.importer = "unity";
    manifest.intermediate = "/work/terrain/intermediate";
    return context.Open( manifest ) && importer.IndexPack( context );
}

bool
ImportAsset( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

/** The grey texels of a picture of the VFS; false when it cannot be read */
bool
LoadGrey( const CORE::CString& vfsPath, UInt32 width, UInt32 height, GUCEF::vector< UInt8 >& texels )
{
    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    if ( picture->GetWidthInPixels() != width || picture->GetHeightInPixels() != height )
        return false;
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* data = static_cast< const UInt8* >( picture->GetDataPtr() );
    texels.clear();
    for ( UInt32 i=0; i<width*height; ++i )
        texels.push_back( data[ (size_t) i * channels ] );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityTerrainSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.TerrainScene" );

    const bool written = WriteTerrainPackage();

    GUCEF_TESTFW_TESTCASE( "Scene with a Terrain and a TerrainCollider on a rotated node: the files, the layers, the details, the trees and the cancelling node" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "terrainscene" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Scenes/World.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "Terrain components" ) );

        // the terrain is on a child node that cancels the rotation of the node: Unity ignores it
        ASSERT_TRUE( 1 == scene.terrains.size() );
        const Int32 ground = FindNode( scene, "Ground" );
        const Int32 child = FindNode( scene, "Terrain" );
        ASSERT_TRUE( ground >= 0 && child >= 0 );
        if ( ground < 0 || child < 0 || scene.terrains.empty() )
            return;
        ASSERT_TRUE( scene.nodes[ ground ].terrain < 0 && 0 == scene.nodes[ child ].terrain && scene.nodes[ child ].parent == ground );
        ASSERT_TRUE( Near( 10.0f, scene.nodes[ ground ].transform.position.x ) && Near( 20.0f, scene.nodes[ ground ].transform.position.z ) );
        ASSERT_TRUE( Near( 0.0f, scene.nodes[ child ].transform.position.x ) && Near( -0.70710678f, scene.nodes[ child ].transform.rotation.y, 1e-3f ) &&
                     Near( 0.70710678f, scene.nodes[ child ].transform.rotation.w, 1e-3f ) );

        const CAssetTerrain& terrain = scene.terrains[ 0 ];
        ASSERT_TRUE( "Ground" == terrain.name && 3 == terrain.columns && 3 == terrain.rows );
        ASSERT_TRUE( Near( 600.0f / 32766.0f, terrain.heightScale, 1e-6f ) && Near( 0.0f, terrain.heightBias ) && Near( 2.0f, terrain.spacing[ 0 ] ) && Near( 4.0f, terrain.spacing[ 1 ] ) );
        ASSERT_TRUE( Near( 1.0f, terrain.columnAxis[ 0 ] ) && Near( 1.0f, terrain.rowAxis[ 2 ] ) && Near( 1.0f, terrain.upAxis[ 1 ] ) );
        ASSERT_TRUE( terrain.castShadows && Near( 3.0f, terrain.maxPixelError ) && Near( 800.0f, terrain.baseMapDistance ) );

        // the heights file: the nine samples, row 0 first
        GUCEF::vector< UInt16 > heights;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( terrain.heightFile, 3, 3, heights ) && 9 == heights.size() );
        if ( 9 == heights.size() )
            ASSERT_TRUE( 0 == heights[ 0 ] && 1000 == heights[ 1 ] && 32766 == heights[ 4 ] && 8000 == heights[ 8 ] );

        // the hole of quad 1
        ASSERT_TRUE( terrain.holesPerQuad && 1 == terrain.holes.sources.size() );
        GUCEF::vector< UInt8 > holes;
        ASSERT_TRUE( !terrain.holes.sources.empty() && LoadGrey( terrain.holes.sources[ 0 ], 2, 2, holes ) && 4 == holes.size() );
        if ( 4 == holes.size() )
            ASSERT_TRUE( 0 == holes[ 0 ] && 255 == holes[ 1 ] && 0 == holes[ 2 ] && 0 == holes[ 3 ] );

        // two layers with their weights on the vertices: the corners of the alpha texture stay
        ASSERT_TRUE( 2 == terrain.layers.size() );
        if ( 2 == terrain.layers.size() )
        {
            ASSERT_TRUE( "Grass" == terrain.layers[ 0 ].name && "Rock" == terrain.layers[ 1 ].name );
            ASSERT_TRUE( terrain.layers[ 0 ].material >= 0 && "Ground_Grass" == scene.materials[ terrain.layers[ 0 ].material ].name );
            ASSERT_TRUE( Near( 15.0f, terrain.layers[ 0 ].repeatLength[ 0 ] ) && TERRAINBLEND_WEIGHT == terrain.layers[ 0 ].blendMode );
            GUCEF::vector< UInt8 > grass, rock;
            ASSERT_TRUE( 1 == terrain.layers[ 0 ].weights.sources.size() && LoadGrey( terrain.layers[ 0 ].weights.sources[ 0 ], 3, 3, grass ) );
            ASSERT_TRUE( 1 == terrain.layers[ 1 ].weights.sources.size() && LoadGrey( terrain.layers[ 1 ].weights.sources[ 0 ], 3, 3, rock ) );
            if ( 9 == grass.size() && 9 == rock.size() )
            {
                ASSERT_TRUE( 255 == grass[ 0 ] && 128 == grass[ 2 ] && 0 == grass[ 6 ] && 64 == grass[ 8 ] );
                ASSERT_TRUE( 0 == rock[ 0 ] && 127 == rock[ 2 ] && 255 == rock[ 6 ] && 191 == rock[ 8 ] );
            }
        }

        // the detail prototype: a grass type of the prefab and a density picture of 2 x 2 cells
        ASSERT_TRUE( 1 == scene.grassTypes.size() && 1 == terrain.details.size() );
        if ( 1 == scene.grassTypes.size() && 1 == terrain.details.size() )
        {
            ASSERT_TRUE( "Pine" == scene.grassTypes[ 0 ].name && 1 == scene.grassTypes[ 0 ].varieties.size() );
            ASSERT_TRUE( !scene.grassTypes[ 0 ].varieties.empty() && scene.grassTypes[ 0 ].varieties[ 0 ].mesh.EndsWith( "Assets/Trees/Pine.prefab" ) );
            const CAssetTerrainDetailLayer& detail = terrain.details[ 0 ];
            ASSERT_TRUE( 0 == detail.grassType && 2 == detail.resolution && CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT == detail.mode );
            ASSERT_TRUE( Near( 0.5f, detail.densityScale ) && Near( 60.0f, detail.cullEnd ) );
            GUCEF::vector< UInt8 > density;
            ASSERT_TRUE( 1 == detail.density.sources.size() && LoadGrey( detail.density.sources[ 0 ], 2, 2, density ) && 4 == density.size() );
            if ( 4 == density.size() )
                ASSERT_TRUE( 1 == density[ 0 ] && 2 == density[ 1 ] && 3 == density[ 2 ] && 4 == density[ 3 ] );
        }

        // the trees: one foliage type and one batch of two instances; the SpeedTree prototype is reported with its tree
        ASSERT_TRUE( 1 == scene.foliageTypes.size() && 1 == scene.instanceBatches.size() );
        if ( 1 == scene.foliageTypes.size() && 1 == scene.instanceBatches.size() )
        {
            ASSERT_TRUE( Near( 300.0f, scene.foliageTypes[ 0 ].cullEnd ) && Near( 60.0f, scene.foliageTypes[ 0 ].extras.GetAttributeValue( "billboardDistance" ).AsFloat32( -1.0f, true ) ) );
            const CAssetInstanceBatch& batch = scene.instanceBatches[ 0 ];
            ASSERT_TRUE( 2 == batch.GetInstanceCount() && 0 == batch.foliageType && batch.source.EndsWith( "Assets/Trees/Pine.prefab" ) );
            ASSERT_TRUE( batch.node < scene.nodes.size() && scene.nodes[ batch.node ].parent == child );
            if ( 2 == batch.GetInstanceCount() )
            {
                Float32 t[ 3 ], r[ 4 ], s[ 3 ];
                batch.GetInstance( 0, t, r, s );
                // the size of the terrain is 4 by 600 by 8: the position 0.5, 0.25, 0.75 is (2, 150, 6)
                ASSERT_TRUE( Near( 2.0f, t[ 0 ] ) && Near( 150.0f, t[ 1 ] ) && Near( 6.0f, t[ 2 ] ) );
                ASSERT_TRUE( Near( 0.0f, r[ 0 ] ) && Near( sinf( 1.0f ), r[ 1 ], 1e-5f ) && Near( 0.0f, r[ 2 ] ) && Near( cosf( 1.0f ), r[ 3 ], 1e-5f ) );
                // (width, height, width) times the scale 2 of the root of the prefab
                ASSERT_TRUE( Near( 2.0f, s[ 0 ] ) && Near( 3.0f, s[ 1 ] ) && Near( 2.0f, s[ 2 ] ) );
                batch.GetInstance( 1, t, r, s );
                ASSERT_TRUE( Near( 0.0f, t[ 0 ] ) && Near( 8.0f, t[ 2 ] ) && Near( 1.0f, r[ 3 ] ) );
            }
        }
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_SKIPPED, "SpeedTree" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "1 trees are left out" ) );

        // the facts of the terrain
        const CORE::CDataNode* collider = terrain.extras.FindChild( "terrainCollider" );
        ASSERT_TRUE( GUCEF_NULL != collider && collider->GetAttributeValue( "enableTreeColliders" ).AsBool( false, true ) );
        ASSERT_TRUE( GuidTerrainData == terrain.extras.GetAttributeValue( "terrainData" ).AsString() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "3x3 heights, 2 layers, 1 detail layers (10 painted instances), 2 trees on 1 prototypes" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A TerrainData asset on its own: one terrain on a root node with the default Terrain settings" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "terrainasset" ) );
        ASSERT_TRUE( importer.CanImport( context.ToVfsPath( "Assets/Terrain/Hills.asset" ), context ) );
        ASSERT_FALSE( importer.CanImport( context.ToVfsPath( "Assets/Terrain/Grass.terrainlayer" ), context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Terrain/Hills.asset", scene, report ) );
        ASSERT_TRUE( 1 == scene.terrains.size() && 1 == scene.rootNodes.size() );
        if ( !scene.terrains.empty() && !scene.rootNodes.empty() )
        {
            ASSERT_TRUE( "Hills" == scene.terrains[ 0 ].name && scene.nodes[ scene.rootNodes[ 0 ] ].terrain == 0 );
            ASSERT_TRUE( Near( 5.0f, scene.terrains[ 0 ].maxPixelError ) && Near( 1000.0f, scene.terrains[ 0 ].baseMapDistance ) && scene.terrains[ 0 ].castShadows );
            ASSERT_TRUE( 2 == scene.terrains[ 0 ].layers.size() && 1 == scene.terrains[ 0 ].details.size() );
            ASSERT_TRUE( Near( 1.0f, scene.terrains[ 0 ].details[ 0 ].densityScale ) && Near( 80.0f, scene.terrains[ 0 ].details[ 0 ].cullEnd ) );
        }
        ASSERT_TRUE( importer.GetVersion() >= 6 );
        TAssetFileKindVector kinds;
        importer.GetFileKinds( kinds );
        bool layerKind = false;
        for ( size_t k=0; k<kinds.size(); ++k )
            layerKind = layerKind || ( "terrainlayer" == kinds[ k ].extension && ASSETKIND_MATERIAL == kinds[ k ].kind );
        ASSERT_TRUE( layerKind );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A binary scene with the TerrainData inside the file: the same terrain from a local reference, the layers that are not in the package are grey" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "terrainbinary" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Scenes/Binary.unity", scene, report ) );
        ASSERT_TRUE( 1 == scene.terrains.size() );
        const Int32 ground = FindNode( scene, "BinGround" );
        ASSERT_TRUE( ground >= 0 && !scene.terrains.empty() );
        if ( ground < 0 || scene.terrains.empty() )
            return;
        // no rotation and scale on the node: the terrain is on the node itself
        ASSERT_TRUE( 0 == scene.nodes[ ground ].terrain && FindNode( scene, "Terrain" ) < 0 );
        ASSERT_TRUE( Near( 3.0f, scene.nodes[ ground ].transform.position.x ) && Near( 5.0f, scene.nodes[ ground ].transform.position.z ) );
        const CAssetTerrain& terrain = scene.terrains[ 0 ];
        ASSERT_TRUE( "BinGround" == terrain.name && 3 == terrain.columns );
        ASSERT_TRUE( Near( 600.0f / 32766.0f, terrain.heightScale, 1e-6f ) && Near( 4.0f, terrain.spacing[ 1 ] ) );
        GUCEF::vector< UInt16 > heights;
        ASSERT_TRUE( CAssetTerrain::ReadHeights( terrain.heightFile, 3, 3, heights ) && 9 == heights.size() );
        if ( 9 == heights.size() )
            ASSERT_TRUE( 0 == heights[ 0 ] && 1007 == heights[ 1 ] && 4007 == heights[ 4 ] && 8014 == heights[ 8 ] );
        ASSERT_TRUE( terrain.holesPerQuad && 1 == terrain.holes.sources.size() );
        ASSERT_TRUE( 2 == terrain.layers.size() );
        if ( 2 == terrain.layers.size() )
        {
            GUCEF::vector< UInt8 > first, second;
            ASSERT_TRUE( LoadGrey( terrain.layers[ 0 ].weights.sources[ 0 ], 3, 3, first ) && LoadGrey( terrain.layers[ 1 ].weights.sources[ 0 ], 3, 3, second ) );
            if ( 9 == first.size() && 9 == second.size() )
                ASSERT_TRUE( 255 == first[ 0 ] && 128 == first[ 2 ] && 64 == first[ 8 ] && 255 == second[ 6 ] && 191 == second[ 8 ] );
        }
        ASSERT_TRUE( 2 == CountItems( report, REPORTITEM_WARNING, "is not in the package: the layer is drawn grey" ) );
        ASSERT_TRUE( Near( 7.0f, terrain.maxPixelError ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A Terrain whose TerrainData is not in the package: an error names the GUID, the scene still converts" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "terrainmissing" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Scenes/Missing.unity", scene, report ) );
        ASSERT_TRUE( scene.terrains.empty() && FindNode( scene, "Lost" ) >= 0 );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_ERROR, GuidMissingData ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
