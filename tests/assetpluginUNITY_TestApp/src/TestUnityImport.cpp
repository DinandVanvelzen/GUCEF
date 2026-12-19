/*
 *  assetpluginUNITY_TestApp: Test application for the Unity plugin of the asset converter (assetpluginUNITY)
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

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityProject.h"
#include "assetpluginUNITY_CUnityHumanoidFacts.h"
#include "assetpluginUNITY_CUnityModel.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetMorphTarget.h"
#include "assetpluginUNITY_CUnityBuiltins.h"
#include "AssetConverterLib_CAssetAnimationGraphExporter.h"
#include "AssetConverterLib_CAssetAnimationGraph.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityImport.h"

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

const char* const ProjectName = "import";

/** The source of the test project: the package or the folder */
CORE::CString
SourceOf( bool package )
{
    return package ? CORE::CString( "/work/import/test.unitypackage" ) : CORE::CString( "/work/import/project" );
}

/** Imports one asset of the test project the way the pipeline does: the index of the pack, the defaults of the settings, the import */
bool
ImportAsset( bool package, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report, const CORE::CDataNode* rules = GUCEF_NULL )
{
    CAssetPackManifest manifest;
    if ( GUCEF_NULL != rules )
        manifest.rules = *rules;
    manifest.id = package ? "unitypackage" : "unityfolder";
    manifest.source = SourceOf( package );
    manifest.importer = "unity";
    manifest.intermediate = "/work/import/intermediate";
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    CUnityImporter importer;
    if ( !importer.IndexPack( context ) )
        return false;
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    if ( !importer.CanImport( context.ToVfsPath( assetPath ), context ) )
        return false;
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

Int32
MeshOf( const CAssetScene& scene, const char* node )
{
    const Int32 index = scene.FindNode( node );
    return index >= 0 ? scene.nodes[ index ].mesh : -1;
}

Float32
MeshSize( const CAssetScene& scene, const char* node, UInt32 axis )
{
    const Int32 mesh = MeshOf( scene, node );
    if ( mesh < 0 )
        return -1.0f;
    Float32 min[ 3 ], max[ 3 ];
    GetMeshBounds( scene.meshes[ mesh ], min, max );
    return max[ axis ] - min[ axis ];
}

const CAssetMaterial*
MaterialOf( const CAssetScene& scene, const char* node )
{
    const Int32 mesh = MeshOf( scene, node );
    if ( mesh < 0 || scene.meshes[ mesh ].subMeshes.empty() )
        return GUCEF_NULL;
    const Int32 material = scene.meshes[ mesh ].subMeshes[ 0 ].materialIndex;
    return material >= 0 ? &scene.materials[ material ] : GUCEF_NULL;
}

const CAssetTexture*
TextureOf( const CAssetScene& scene, const CAssetTextureReference& reference )
{
    return reference.IsUsed() && (size_t) reference.textureIndex < scene.textures.size() ? &scene.textures[ reference.textureIndex ] : GUCEF_NULL;
}

bool
SourceEndsWith( const CAssetTexture* texture, const char* name )
{
    return GUCEF_NULL != texture && !texture->sources.empty() && texture->sources[ 0 ].EndsWith( name );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestUnityPackRecogniser( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Recogniser: a Unity project is recognised by its editor version file, a package by its .meta files, with entry scenes, grouping and noise" )
    try
    {
        CUnityImporter importer;
        CAssetPackListing project;
        project.AddFile( "ProjectSettings/ProjectVersion.txt", "m_EditorVersion: 2022.3.10f1\nm_EditorVersionWithRevision: 2022.3.10f1 (ff3792e53c62)\n" );
        project.AddFile( "Assets/Scenes/Level1.unity" );
        project.AddFile( "Assets/Scenes/Level1.unity.meta" );
        project.AddFile( "Assets/Demo/DemoScene.unity" );
        project.AddFile( "Assets/Models/Rock.fbx" );
        project.AddFile( "Assets/Models/Rock.fbx.meta" );
        project.AddFile( "Library/Cache/a.bin" );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer.RecognisePack( project, profile ) );
        ASSERT_TRUE( "unity-project" == profile.packType && "Unity project" == profile.packTypeName && "Unity" == profile.engine && "2022.3.10f1" == profile.engineVersion && 90 == profile.confidence );
        ASSERT_TRUE( 2 == profile.showcaseCandidates.size() && "Assets/Demo/DemoScene.unity" == profile.showcaseCandidates[ 0 ] && "Assets/Scenes/Level1.unity" == profile.showcaseCandidates[ 1 ] );
        ASSERT_TRUE( 3 == profile.groupingHints.size() && "Assets/Demo" == profile.groupingHints[ 0 ] );
        ASSERT_TRUE( profile.IsNoise( "Assets/Models/Rock.fbx.meta" ) && profile.IsNoise( "Library/Cache/a.bin" ) && !profile.IsNoise( "Assets/Models/Rock.fbx" ) );

        // a package: no editor version, only the files with their .meta files
        CAssetPackListing package;
        package.AddFile( "Assets/Pack/Tree.prefab" );
        package.AddFile( "Assets/Pack/Tree.prefab.meta" );
        ASSERT_TRUE( importer.RecognisePack( package, profile ) );
        ASSERT_TRUE( "unity-package" == profile.packType && "Unity package" == profile.packTypeName && profile.engineVersion.IsNULLOrEmpty() && 70 == profile.confidence && profile.showcaseCandidates.empty() );
        ASSERT_TRUE( profile.IsNoise( "Assets/Pack/Tree.prefab.meta" ) && !profile.IsNoise( "Library/Cache/a.bin" ) );

        // not a Unity pack
        CAssetPackListing other;
        other.AddFile( "project.godot" );
        other.AddFile( "models/rock.fbx" );
        ASSERT_FALSE( importer.RecognisePack( other, profile ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Recogniser: of the scenes of two packs bundled in one package those of the pack named by the package come first, demo before sample before showcase before overview" )
    try
    {
        CUnityImporter importer;
        CAssetPackListing bundle;
        bundle.SetPackName( "FAKEPACK_Stalls_Unity_2022_3_v1_6_6" );
        const char* const files[] = {
            "Assets/Acme/FakepackGeneric/Scenes/Overview.unity",
            "Assets/Acme/FakepackGeneric/Scenes/Demo.unity",
            "Assets/Acme/FakepackStalls/Scenes/Overview.unity",
            "Assets/Acme/FakepackStalls/Scenes/Demo_Lite.unity",
            "Assets/Acme/FakepackStalls/Scenes/Demo.unity",
            "Assets/Acme/FakepackStalls/Scenes/Sample.unity",
            "Assets/Acme/FakepackStalls/Scenes/Showcase.unity",
            "Assets/Acme/FakepackStalls/Scenes/Level.unity",
            "Assets/Acme/FakepackGeneric/Models/Rock.fbx.meta",
            GUCEF_NULL };
        for ( const char* const* f = files; GUCEF_NULL != *f; ++f )
            bundle.AddFile( *f );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer.RecognisePack( bundle, profile ) );
        ASSERT_TRUE( 8 == profile.showcaseCandidates.size() );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Demo.unity" == profile.showcaseCandidates[ 0 ] );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Demo_Lite.unity" == profile.showcaseCandidates[ 1 ] );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Sample.unity" == profile.showcaseCandidates[ 2 ] );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Showcase.unity" == profile.showcaseCandidates[ 3 ] );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Overview.unity" == profile.showcaseCandidates[ 4 ] );
        ASSERT_TRUE( "Assets/Acme/FakepackStalls/Scenes/Level.unity" == profile.showcaseCandidates[ 5 ] );
        // the scenes of the pack that was bundled come last
        ASSERT_TRUE( "Assets/Acme/FakepackGeneric/Scenes/Demo.unity" == profile.showcaseCandidates[ 6 ] && "Assets/Acme/FakepackGeneric/Scenes/Overview.unity" == profile.showcaseCandidates[ 7 ] );

        // the same listing gives the same order, in whatever order the files were added
        CAssetPackListing reversed;
        reversed.SetPackName( "FAKEPACK_Stalls_Unity_2022_3_v1_6_6" );
        const size_t count = sizeof( files ) / sizeof( files[ 0 ] ) - 1;
        for ( size_t i=count; i>0; --i )
            reversed.AddFile( files[ i - 1 ] );
        CAssetPackProfile again;
        ASSERT_TRUE( importer.RecognisePack( reversed, again ) && 8 == again.showcaseCandidates.size() );
        ASSERT_TRUE( profile.showcaseCandidates[ 0 ] == again.showcaseCandidates[ 0 ] && profile.showcaseCandidates[ 1 ] == again.showcaseCandidates[ 1 ] &&
                     profile.showcaseCandidates[ 4 ] == again.showcaseCandidates[ 4 ] );

        // without a name of the pack the demo scene of the first folder in listing order wins, as before
        CAssetPackListing nameless;
        for ( const char* const* f = files; GUCEF_NULL != *f; ++f )
            nameless.AddFile( *f );
        CAssetPackProfile plain;
        ASSERT_TRUE( importer.RecognisePack( nameless, plain ) && 8 == plain.showcaseCandidates.size() && plain.showcaseCandidates[ 0 ].EndsWith( "Scenes/Demo.unity" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Recogniser: the Unity importer declares its file kinds (scene, prefab, material, animation, shader, package, metadata)" )
    try
    {
        CUnityImporter importer;
        TAssetFileKindVector declared;
        importer.GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:unity" );
        ASSERT_TRUE( ASSETKIND_SCENE == kinds.GetKindOfPath( "Assets/Level.unity" ) && ASSETKIND_PREFAB == kinds.GetKindOfPath( "a.PREFAB" ) && ASSETKIND_MATERIAL == kinds.GetKindOfPath( "a.mat" ) );
        ASSERT_TRUE( ASSETKIND_ANIMATION == kinds.GetKindOfPath( "a.anim" ) && ASSETKIND_ANIMATION == kinds.GetKindOfPath( "a.controller" ) && ASSETKIND_SHADER == kinds.GetKindOfPath( "a.shader" ) );
        ASSERT_TRUE( ASSETKIND_PACKAGE == kinds.GetKindOfPath( "a.unitypackage" ) && ASSETKIND_METADATA == kinds.GetKindOfPath( "a.png.meta" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}


void PerformUnityAnimatorControllerTests( void );

void
PerformUnityImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Import" );

    TestUnityPackRecogniser();

    bool written = false;
    GUCEF_TESTFW_TESTCASE( "Project: the synthetic project is written as a package and as a folder, and both are indexed by GUID" )
    try
    {
        written = WriteTestProject( ProjectName );
        ASSERT_TRUE( written );
        for ( UInt32 p=0; p<2; ++p )
        {
            CAssetPackManifest manifest;
            manifest.id = 0 == p ? "indexpackage" : "indexfolder";
            manifest.source = SourceOf( 0 == p );
            CAssetPackContext context;
            ASSERT_TRUE( context.Open( manifest ) );
            CUnityImporter importer;
            ASSERT_TRUE( importer.IndexPack( context ) );
            ASSERT_TRUE( context.GetIndexSize( CUnityProject::GuidIndexName ) >= 20 );
            CORE::CString path;
            ASSERT_TRUE( context.TryResolve( CUnityProject::GuidIndexName, GuidHousePrefab, path ) && path.EndsWith( "Assets/Prefabs/House.prefab" ) );
            ASSERT_TRUE( importer.CanImport( context.ToVfsPath( "Assets/Prefabs/House.prefab" ), context ) );
            ASSERT_TRUE( importer.CanImport( context.ToVfsPath( "Assets/Models/house.fbx" ), context ) );
            ASSERT_TRUE( importer.CanImport( context.ToVfsPath( "Assets/Scenes/Demo.unity" ), context ) );
            ASSERT_FALSE( importer.CanImport( context.ToVfsPath( "Assets/Materials/Standard.mat" ), context ) );
            ASSERT_FALSE( importer.CanImport( context.ToVfsPath( "Assets/Textures/albedo.png" ), context ) );
        }
        ASSERT_TRUE( "work/x" == CUnityImporter::GetProjectRoot( "/work/x/Assets/Prefabs" ) && "work/x" == CUnityImporter::GetProjectRoot( "/work/x" ) );

        // the GUID of a .meta file, with the line ends of Unix and of Windows, and as the last line without a line end
        ASSERT_TRUE( "abc00000000002027134571601812669" == CUnityImporter::ReadGuid( "fileFormatVersion: 2\nguid: abc00000000002027134571601812669\nPrefabImporter:\n" ) );
        ASSERT_TRUE( "abc00000000002027134571601812669" == CUnityImporter::ReadGuid( "fileFormatVersion: 2\r\nguid: abc00000000002027134571601812669\r\nPrefabImporter:\r\n" ) );
        ASSERT_TRUE( "0123456789abcdef0123456789abcdef" == CUnityImporter::ReadGuid( "fileFormatVersion: 2\r\nguid: 0123456789ABCDEF0123456789ABCDEF \r" ) );
        ASSERT_TRUE( CUnityImporter::ReadGuid( "fileFormatVersion: 2\r\nfolderAsset: yes\r\n" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model IDs: the IDs Unity computes from names and from paths find the GameObjects, components and meshes of a model" )
    try
    {
        // the hash of "Type:<type>-><identifier><collision index>": the root object and its components
        ASSERT_TRUE( 919132149155446097LL == CUnityBuiltins::ComputeModelObjectId( "GameObject", "//RootNode/root" ) );
        ASSERT_TRUE( -8679921383154817045LL == CUnityBuiltins::ComputeModelObjectId( "Transform", "//RootNode/root/Transform" ) );
        ASSERT_TRUE( -7511558181221131132LL == CUnityBuiltins::ComputeModelObjectId( "MeshRenderer", "//RootNode/root/MeshRenderer" ) );

        // Bed (mesh Bed_Mesh) with two children Leg (meshes Leg): the second Leg has collision index 1
        CUnityModel model;
        model.hasMeta = false;
        model.scene.nodes.resize( 3 );
        model.scene.meshes.resize( 3 );
        model.scene.nodes[ 0 ].name = "Bed";
        model.scene.nodes[ 0 ].mesh = 0;
        model.scene.nodes[ 0 ].children.push_back( 1 );
        model.scene.nodes[ 0 ].children.push_back( 2 );
        model.scene.nodes[ 1 ].name = "Leg";
        model.scene.nodes[ 1 ].mesh = 1;
        model.scene.nodes[ 2 ].name = "Leg";
        model.scene.nodes[ 2 ].mesh = 2;
        model.scene.meshes[ 0 ].name = "Bed_Mesh";
        model.scene.meshes[ 1 ].name = "Leg";
        model.scene.meshes[ 2 ].name = "Leg";
        model.scene.rootNodes.push_back( 0 );

        ASSERT_TRUE( 0 == model.FindNode( 919132149155446097LL ) );
        ASSERT_TRUE( 0 == model.FindNode( -8679921383154817045LL ) );
        ASSERT_TRUE( 1 == model.FindNode( -1450400270514423276LL ) );       // GameObject //RootNode/root/Leg
        ASSERT_TRUE( 2 == model.FindNode( -7076094886485346951LL ) );       // the second one
        ASSERT_TRUE( 2 == model.FindNode( 643043797756296295LL ) );         // its MeshRenderer
        ASSERT_TRUE( -1 == model.FindNode( 12345LL ) );

        // the IDs by name: "//RootNode" for the root object, the name of the node for the others, the components alike
        ASSERT_TRUE( 0 == model.FindNode( -927199367670048503LL ) && 0 == model.FindNode( -4216859302048453862LL ) );
        ASSERT_TRUE( CUnityBuiltins::IsModelRootObjectId( -927199367670048503LL ) && CUnityBuiltins::IsModelRootObjectId( 919132149155446097LL ) );
        ASSERT_TRUE( 2 == model.FindNode( -3851162496869260360LL ) );      // GameObject Leg, index 1
        ASSERT_TRUE( 1 == model.FindNode( 5247559756184013540LL ) );       // MeshFilter Leg, index 0

        bool guessed = true;
        ASSERT_TRUE( 2 == model.FindMeshNode( 7659725073227712866LL, CORE::CString::Empty, &guessed ) && !guessed );   // Mesh Leg, index 1
        ASSERT_TRUE( 0 == model.FindMeshNode( 6508942946276188115LL, CORE::CString::Empty, &guessed ) && !guessed );   // Mesh Bed, by the node
        ASSERT_TRUE( 0 == model.FindMeshNode( -6186509797801302002LL, CORE::CString::Empty, &guessed ) && !guessed );  // Mesh Bed_Mesh, by the mesh
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    if ( !written )
        return;

    GUCEF_TESTFW_TESTCASE( "Scale: a centimetre model with globalScale 100 is 16 metres wide, with globalScale 1 0.16 metres, before useFileScale 16, also after the normalisation" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Models/house.fbx", scene, report ) );
        Float32 min[ 3 ], max[ 3 ];
        ASSERT_TRUE( GetSceneBounds( scene, min, max ) );
        // Unity mirrors X: the house goes from -16 to 0 there
        ASSERT_TRUE( Near( min[ 0 ], -16.0f, 1e-3f ) && Near( max[ 0 ], 0.0f, 1e-3f ) && Near( max[ 1 ] - min[ 1 ], 16.0f, 1e-3f ) && Near( max[ 2 ] - min[ 2 ], 16.0f, 1e-3f ) );
        ASSERT_TRUE( MATH::CCoordinateSystem::Unity() == scene.coordinateSystem );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( GetSceneBounds( scene, min, max ) );
        ASSERT_TRUE( Near( max[ 0 ] - min[ 0 ], 16.0f, 1e-3f ) && Near( max[ 1 ] - min[ 1 ], 16.0f, 1e-3f ) && Near( max[ 2 ] - min[ 2 ], 16.0f, 1e-3f ) );

        CAssetScene small;
        ASSERT_TRUE( ImportAsset( false, "Assets/Models/house_small.fbx", small, report ) );
        ASSERT_TRUE( GetSceneBounds( small, min, max ) && Near( max[ 1 ] - min[ 1 ], 0.16f, 1e-5f ) );
        // before useFileScale the units of the file are Unity units
        CAssetScene old;
        ASSERT_TRUE( ImportAsset( true, "Assets/Models/house_old.fbx", old, report ) );
        ASSERT_TRUE( GetSceneBounds( old, min, max ) && Near( max[ 1 ] - min[ 1 ], 16.0f, 1e-3f ) );
        // no materials imported: Unity's default material, the texture path of the file is not followed
        ASSERT_TRUE( 1 == small.materials.size() && "Default-Material" == small.materials[ 0 ].name && small.textures.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prefab (older generation): hierarchy, meshes by the IDs of the .meta with duplicate names, built-ins and unresolved references" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", scene, report ) );
        ASSERT_TRUE( 11 == scene.nodes.size() && 1 == scene.rootNodes.size() && "House" == scene.nodes[ scene.rootNodes[ 0 ] ].name );
        ASSERT_TRUE( 1 == scene.prefabs.size() && scene.prefabs[ 0 ].rootNode == scene.rootNodes[ 0 ] && scene.prefabs[ 0 ].instances.empty() );
        const Int32 house = scene.FindNode( "House" );
        ASSERT_TRUE( house >= 0 && 8 == scene.nodes[ house ].children.size() );
        const Int32 windowA = scene.FindNode( "WindowA" );
        ASSERT_TRUE( windowA >= 0 && Near( scene.nodes[ windowA ].transform.position.x, -5.0f ) && scene.nodes[ windowA ].parent == house );

        // the meshes: 4300004 and 4300006 are both "Window", told apart by the number
        ASSERT_TRUE( Near( MeshSize( scene, "House", 1 ), 16.0f, 1e-3f ) && Near( MeshSize( scene, "Door", 1 ), 2.0f, 1e-3f ) );
        ASSERT_TRUE( Near( MeshSize( scene, "WindowA", 1 ), 1.0f, 1e-3f ) && Near( MeshSize( scene, "WindowB", 1 ), 3.0f, 1e-3f ) );
        ASSERT_TRUE( 24 == scene.meshes[ MeshOf( scene, "Primitive" ) ].GetVertexCount() );
        ASSERT_TRUE( MeshOf( scene, "Lost" ) < 0 && CountItems( report, REPORTITEM_WARNING, "99999999999999999999999999999999" ) >= 1 );
        ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "built-in default material" ) >= 1 );
        const Int32 primitive = scene.FindNode( "Primitive" );
        ASSERT_TRUE( primitive >= 0 && !scene.nodes[ primitive ].extras.GetAttributeValueOrChildValueByName( "active" ).AsBool( true, true ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );

        // the folder gives the same
        CAssetScene folder;
        ASSERT_TRUE( ImportAsset( false, "Assets/Prefabs/House.prefab", folder, report ) );
        ASSERT_TRUE( folder.nodes.size() == scene.nodes.size() && folder.meshes.size() == scene.meshes.size() && folder.materials.size() == scene.materials.size() &&
                     folder.textures.size() == scene.textures.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: Standard with its maps, keywords and alpha mode; the colour space by slot; tiling as texture transform" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", scene, report ) );
        const CAssetMaterial* standard = MaterialOf( scene, "House" );
        ASSERT_TRUE( GUCEF_NULL != standard );
        if ( GUCEF_NULL != standard )
        {
            ASSERT_TRUE( "Standard_Painted" == standard->name && "Standard" == standard->source.shaderName );
            const CAssetTexture* base = TextureOf( scene, standard->baseColorTexture );
            ASSERT_TRUE( SourceEndsWith( base, "albedo.png" ) && TEXTUREUSAGE_COLOUR == base->usage && IMAGE::COLOURSPACE_SRGB == base->GetColourSpace() );
            ASSERT_TRUE( standard->baseColorTexture.hasTransform && Near( standard->baseColorTexture.tiling[ 0 ], 2.0f ) && Near( standard->baseColorTexture.offset[ 0 ], 0.5f ) &&
                         Near( standard->baseColorTexture.offset[ 1 ], -1.0f ) );
            ASSERT_TRUE( IMAGE::WRAPMODE_CLAMP == base->wrapS );
            // the metallic map is flagged sRGB by its importer; the slot makes it linear data, repacked
            const CAssetTexture* metal = TextureOf( scene, standard->metallicRoughnessTexture );
            ASSERT_TRUE( SourceEndsWith( metal, "metal.png" ) && TEXTUREUSAGE_MASK == metal->usage && IMAGE::COLOURSPACE_LINEAR == metal->GetColourSpace() );
            ASSERT_TRUE( GUCEF_NULL != metal && 2 == metal->operations.size() && TEXTUREOPERATION_PACK == metal->operations[ 0 ].type &&
                         TEXTUREOPERATION_SCALEBIAS == metal->operations[ 1 ].type && Near( metal->operations[ 1 ].scale, -0.5f ) );
            ASSERT_TRUE( 1.0f == standard->metallicFactor && 1.0f == standard->roughnessFactor );
            ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "the slot decides" ) >= 1 );
            const CAssetTexture* normal = TextureOf( scene, standard->normalTexture );
            ASSERT_TRUE( SourceEndsWith( normal, "normal.png" ) && TEXTUREUSAGE_NORMAL == normal->usage && Near( standard->normalTexture.scale, 1.5f ) );
            // the Standard shader samples every map with the tiling and offset of _MainTex
            ASSERT_TRUE( standard->normalTexture.hasTransform && Near( standard->normalTexture.tiling[ 0 ], 2.0f ) && standard->metallicRoughnessTexture.hasTransform &&
                         standard->emissiveTexture.hasTransform && Near( standard->emissiveTexture.offset[ 0 ], 0.5f ) );
            // emission with the keyword: HDR colour (2, 1, 0) as factor and strength
            ASSERT_TRUE( SourceEndsWith( TextureOf( scene, standard->emissiveTexture ), "emission.png" ) && standard->emissiveStrength > 4.0f && Near( standard->emissiveFactor[ 0 ], 1.0f ) );
            ASSERT_TRUE( ALPHAMODE_MASK == standard->alphaMode && Near( standard->alphaCutoff, 0.3f ) );
        }
        // without the _EMISSION keyword the emission colour is not used; mode 3 blends
        const CAssetMaterial* noKeyword = MaterialOf( scene, "LOD1" );
        ASSERT_TRUE( GUCEF_NULL != noKeyword && "NoKeyword" == noKeyword->name && 0.0f == noKeyword->emissiveFactor[ 0 ] && ALPHAMODE_BLEND == noKeyword->alphaMode );
        ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "without the _EMISSION keyword" ) >= 1 );
        ASSERT_TRUE( GUCEF_NULL != noKeyword && Near( noKeyword->roughnessFactor, 1.0f ) && Near( noKeyword->baseColorFactor[ 0 ], 0.214f, 1e-3f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: a custom shader by its declared properties, a shader graph, a missing shader, the default material" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", scene, report ) );
        // the custom shader: _Texture is the base colour (not the left-over _MainTex), _Emission the emissive map, _Opacity a colour, alpha:fade blends
        const CAssetMaterial* custom = MaterialOf( scene, "Door" );
        ASSERT_TRUE( GUCEF_NULL != custom );
        if ( GUCEF_NULL != custom )
        {
            ASSERT_TRUE( "Test/Triplanar" == custom->source.shaderName );
            ASSERT_TRUE( SourceEndsWith( TextureOf( scene, custom->baseColorTexture ), "grid.png" ) );
            ASSERT_TRUE( SourceEndsWith( TextureOf( scene, custom->emissiveTexture ), "emission.png" ) && Near( custom->emissiveFactor[ 1 ], 1.0f ) );
            ASSERT_TRUE( ALPHAMODE_BLEND == custom->alphaMode && Near( custom->baseColorFactor[ 3 ], 0.214f, 1e-3f ) );
            ASSERT_TRUE( CountItems( report, REPORTITEM_SKIPPED, "_Overlay" ) >= 1 && CountItems( report, REPORTITEM_APPROXIMATION, "triplanar" ) >= 1 );
            ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "_Tiling" ) >= 1 );
        }
        const CAssetMaterial* graph = MaterialOf( scene, "WindowB" );
        ASSERT_TRUE( GUCEF_NULL != graph && "Shader Graphs/Grid" == graph->source.shaderName && SourceEndsWith( TextureOf( scene, graph->baseColorTexture ), "grid.png" ) );
        const CAssetMaterial* missing = MaterialOf( scene, "WindowA" );
        ASSERT_TRUE( GUCEF_NULL != missing && SourceEndsWith( TextureOf( scene, missing->baseColorTexture ), "albedo.png" ) && Near( missing->roughnessFactor, 0.75f ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "12345678901234567890123456789012" ) >= 1 );
        const CAssetMaterial* fallback = MaterialOf( scene, "Primitive" );
        ASSERT_TRUE( GUCEF_NULL != fallback && "Default-Material" == fallback->name );
        // every original property is kept
        ASSERT_TRUE( GUCEF_NULL != custom && GUCEF_NULL != custom->source.properties.FindChild( "texEnvs" ) && GUCEF_NULL != custom->source.properties.FindChild( "texEnvs" )->FindChild( "_MainTex" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colliders, LOD group and light: box, sphere, capsule along X, a convex mesh of a generated .asset" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", scene, report ) );
        const Int32 house = scene.FindNode( "House" );
        ASSERT_TRUE( house >= 0 && 1 == scene.nodes[ house ].colliders.size() );
        if ( house >= 0 && 1 == scene.nodes[ house ].colliders.size() )
        {
            const CAssetCollider& box = scene.nodes[ house ].colliders[ 0 ];
            ASSERT_TRUE( COLLIDERSHAPE_BOX == box.shape && Near( box.halfExtents[ 0 ], 8.0f ) && Near( box.transform.position.x, -8.0f ) && !box.trigger );
        }
        const Int32 door = scene.FindNode( "Door" );
        ASSERT_TRUE( door >= 0 && 1 == scene.nodes[ door ].colliders.size() && COLLIDERSHAPE_SPHERE == scene.nodes[ door ].colliders[ 0 ].shape &&
                     Near( scene.nodes[ door ].colliders[ 0 ].radius, 0.5f ) && scene.nodes[ door ].colliders[ 0 ].trigger );
        const Int32 window = scene.FindNode( "WindowB" );
        ASSERT_TRUE( window >= 0 && 1 == scene.nodes[ window ].colliders.size() && COLLIDERSHAPE_CAPSULE == scene.nodes[ window ].colliders[ 0 ].shape &&
                     Near( scene.nodes[ window ].colliders[ 0 ].height, 2.0f ) && Near( fabsf( scene.nodes[ window ].colliders[ 0 ].transform.rotation.z ), 0.7071f ) );
        const Int32 collision = scene.FindNode( "Collision" );
        ASSERT_TRUE( collision >= 0 && 1 == scene.nodes[ collision ].colliders.size() );
        if ( collision >= 0 && 1 == scene.nodes[ collision ].colliders.size() )
        {
            const CAssetCollider& convex = scene.nodes[ collision ].colliders[ 0 ];
            ASSERT_TRUE( COLLIDERSHAPE_CONVEX == convex.shape && convex.meshIndex >= 0 );
            if ( convex.meshIndex >= 0 )
            {
                ASSERT_TRUE( 4 == scene.meshes[ convex.meshIndex ].GetVertexCount() && 4 == scene.meshes[ convex.meshIndex ].GetTriangleCount() );
                ASSERT_TRUE( 1.0f == scene.meshes[ convex.meshIndex ].subMeshes[ 0 ].positions[ 3 ] );
            }
        }
        const Int32 lods = scene.FindNode( "Lods" );
        ASSERT_TRUE( lods >= 0 && scene.nodes[ lods ].lodGroup >= 0 );
        if ( lods >= 0 && scene.nodes[ lods ].lodGroup >= 0 )
        {
            const CAssetLodGroup& group = scene.lodGroups[ scene.nodes[ lods ].lodGroup ];
            ASSERT_TRUE( 2 == group.levels.size() && (Int32) group.levels[ 0 ].node == scene.FindNode( "LOD0" ) && Near( group.levels[ 0 ].screenRelativeHeight, 0.5f ) &&
                         Near( group.levels[ 1 ].screenRelativeHeight, 0.1f ) );
        }
        const Int32 lamp = scene.FindNode( "Lamp" );
        ASSERT_TRUE( lamp >= 0 && scene.nodes[ lamp ].light >= 0 && LIGHTTYPE_POINT == scene.lights[ scene.nodes[ lamp ].light ].type &&
                     Near( scene.lights[ scene.nodes[ lamp ].light ].range, 12.0f ) && Near( scene.lights[ scene.nodes[ lamp ].light ].intensity, 2.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prefab instance (2018.3 and later): modifications applied, a removed component, an added child, URP Lit, the record of the instance" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Street.prefab", scene, report ) );
        const Int32 street = scene.FindNode( "Street" );
        const Int32 house = scene.FindNode( "HouseA" );
        ASSERT_TRUE( street >= 0 && house >= 0 && scene.nodes[ house ].parent == street && Near( scene.nodes[ house ].transform.position.x, 5.0f ) );
        ASSERT_TRUE( house >= 0 && scene.nodes[ house ].colliders.empty() );
        const Int32 sign = scene.FindNode( "Sign" );
        ASSERT_TRUE( sign >= 0 && scene.nodes[ sign ].parent == house && Near( scene.nodes[ sign ].transform.position.y, 3.0f ) );
        ASSERT_TRUE( scene.FindNode( "Door" ) >= 0 && scene.nodes[ scene.FindNode( "Door" ) ].parent == house );

        const CAssetMaterial* urp = MaterialOf( scene, "HouseA" );
        ASSERT_TRUE( GUCEF_NULL != urp && "Urp_Glass" == urp->name && "Universal Render Pipeline/Lit" == urp->source.shaderName );
        if ( GUCEF_NULL != urp )
        {
            ASSERT_TRUE( ALPHAMODE_BLEND == urp->alphaMode && urp->doubleSided && Near( urp->roughnessFactor, 0.2f ) && Near( urp->baseColorFactor[ 3 ], 0.5f ) );
            ASSERT_TRUE( SourceEndsWith( TextureOf( scene, urp->baseColorTexture ), "albedo.png" ) );
        }

        ASSERT_TRUE( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() );
        if ( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() )
        {
            const CAssetPrefabInstance& instance = scene.prefabs[ 0 ].instances[ 0 ];
            ASSERT_TRUE( (Int32) instance.node == house && "Assets/Prefabs/House.prefab" == instance.sourcePrefab );
            CORE::CString::StringVector materials;
            instance.overrides.GetValuesOfChildByName( "materials", materials );
            ASSERT_TRUE( 1 == materials.size() && "Urp_Glass" == materials[ 0 ] );
            const CORE::CDataNode* modifications = instance.overrides.FindChild( "modifications" );
            ASSERT_TRUE( GUCEF_NULL != modifications && 4 == modifications->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( 1 == instance.overrides.GetAttributeValueOrChildValueByName( "unapplied" ).AsInt32( 0, true ) );
        }
        ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "modification(s) of the prefab instance" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Relations: the GUIDs the importer resolves become relations of their kinds with the GUID as the original reference; a GUID that is not in the package is kept unresolved" )
    try
    {
        CAssetScene street;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Street.prefab", street, report ) );
        UInt32 instances = 0, materials = 0, textures = 0, unresolved = 0;
        for ( size_t r=0; r<street.references.size(); ++r )
        {
            const CAssetReference& reference = street.references[ r ];
            if ( !reference.IsResolved() )
            {
                ++unresolved;
                continue;
            }
            ASSERT_TRUE( reference.via.StartsWith( "guid:" ) && reference.via.Lowercase() == reference.via );
            if ( CAssetReference::KindInstancesPrefab == reference.kind && reference.target.EndsWith( "Assets/Prefabs/House.prefab" ) )
                ++instances;
            if ( CAssetReference::KindUsesMaterial == reference.kind && reference.target.EndsWith( ".mat" ) )
                ++materials;
            if ( CAssetReference::KindUsesTexture == reference.kind && reference.target.EndsWith( "albedo.png" ) )
                ++textures;
            ASSERT_FALSE( reference.target.EndsWith( "Street.prefab" ) );
        }
        ASSERT_TRUE( 1 == instances && materials >= 1 && textures >= 1 );

        // the mesh of an unknown GUID: unresolved, with the GUID
        CAssetScene house;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", house, report ) );
        bool lost = false;
        bool mesh = false;
        for ( size_t r=0; r<house.references.size(); ++r )
        {
            if ( !house.references[ r ].IsResolved() && CAssetReference::KindUsesMesh == house.references[ r ].kind && "guid:99999999999999999999999999999999" == house.references[ r ].via )
                lost = true;
            if ( house.references[ r ].IsResolved() && CAssetReference::KindUsesMesh == house.references[ r ].kind )
                mesh = true;
        }
        ASSERT_TRUE( lost && mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: an instance of the older generation with its modifications, scene settings, a directional light" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( false, "Assets/Scenes/Demo.unity", scene, report ) );
        ASSERT_TRUE( 1 == scene.rootNodes.size() && "Demo" == scene.nodes[ scene.rootNodes[ 0 ] ].name );
        const Int32 house = scene.FindNode( "House" );
        ASSERT_TRUE( house >= 0 && scene.nodes[ house ].parent == (Int32) scene.rootNodes[ 0 ] && Near( scene.nodes[ house ].transform.position.z, 3.0f ) &&
                     Near( scene.nodes[ house ].transform.rotation.y, 0.7071f ) );
        const Int32 sun = scene.FindNode( "Sun" );
        ASSERT_TRUE( sun >= 0 && scene.nodes[ sun ].light >= 0 && LIGHTTYPE_DIRECTIONAL == scene.lights[ scene.nodes[ sun ].light ].type );
        ASSERT_TRUE( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Later ID table: a prefab that names its mesh by an internalIDToNameTable ID" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/NewHouse.prefab", scene, report ) );
        // globalScale .00999999978 over a centimetre file
        ASSERT_TRUE( MeshOf( scene, "NewHouse" ) >= 0 && Near( MeshSize( scene, "NewHouse", 1 ), 0.0016f, 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Overlay packages: a package inside the pack named by the rules replaces the assets of its GUIDs" )
    try
    {
        CORE::CDataNode rules;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"unity\": { \"overlayPackages\": [ \"**/URP_ExtractMe.unitypackage\" ] } }", rules ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", scene, report, &rules ) );
        const CAssetMaterial* material = MaterialOf( scene, "House" );
        ASSERT_TRUE( GUCEF_NULL != material && "Standard_Urp" == material->name && "Universal Render Pipeline/Lit" == material->source.shaderName );
        ASSERT_TRUE( GUCEF_NULL != material && SourceEndsWith( TextureOf( scene, material->baseColorTexture ), "grid.png" ) );
        // without the rule the material of the pack itself
        CAssetScene plain;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/House.prefab", plain, report ) );
        ASSERT_TRUE( GUCEF_NULL != MaterialOf( plain, "House" ) && "Standard_Painted" == MaterialOf( plain, "House" )->name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Later ID scheme: an instance of a model through the IDs of its root objects, meshes named by computed IDs" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Crate.prefab", scene, report ) );
        const Int32 crate = scene.FindNode( "CrateA" );
        ASSERT_TRUE( crate >= 0 && Near( scene.nodes[ crate ].transform.position.x, 2.0f ) && Near( MeshSize( scene, "CrateA", 1 ), 1.0f, 1e-4f ) );
        const CAssetMaterial* material = MaterialOf( scene, "CrateA" );
        ASSERT_TRUE( GUCEF_NULL != material && "Standard_Painted" == material->name );
        ASSERT_TRUE( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() && "Assets/Models/crate.fbx" == scene.prefabs[ 0 ].instances[ 0 ].sourcePrefab );
        if ( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() )
        {
            ASSERT_TRUE( 0 == scene.prefabs[ 0 ].instances[ 0 ].overrides.GetAttributeValueOrChildValueByName( "unapplied" ).AsInt32( 1, true ) );
            CORE::CString::StringVector materials;
            scene.prefabs[ 0 ].instances[ 0 ].overrides.GetValuesOfChildByName( "materials", materials );
            ASSERT_TRUE( 1 == materials.size() && "Standard_Painted" == materials[ 0 ] );
        }

        // a computed mesh ID of a model with two meshes: the mesh of the node with the name of the GameObject
        CAssetScene pair;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Pair.prefab", pair, report ) );
        ASSERT_TRUE( Near( MeshSize( pair, "Right", 1 ), 2.0f, 1e-4f ) && CountItems( report, REPORTITEM_APPROXIMATION, "computed from names" ) >= 1 );

        // a modification that gives the instance a Mesh of the instancing file (a reference without a GUID)
        CAssetScene patched;
        CConversionReport patchedReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Patched.prefab", patched, patchedReport ) );
        const Int32 patchedMesh = MeshOf( patched, "Patched" );
        ASSERT_TRUE( patchedMesh >= 0 && 4 == patched.meshes[ patchedMesh ].GetVertexCount() && Near( MeshSize( patched, "Patched", 1 ), 1.0f, 1e-4f ) );
        ASSERT_TRUE( 0 == CountItems( patchedReport, REPORTITEM_WARNING, "no Mesh object" ) );

        // modifications and a placeholder that name the objects of a model by the IDs computed from the node names
        CAssetScene pairInstance;
        CConversionReport pairReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/PairInstance.prefab", pairInstance, pairReport ) );
        const Int32 renamed = pairInstance.FindNode( "RightRenamed" );
        const Int32 left = pairInstance.FindNode( "Left" );
        const Int32 tag = pairInstance.FindNode( "Tag" );
        ASSERT_TRUE( renamed >= 0 && left >= 0 && tag >= 0 && pairInstance.nodes[ tag ].parent == left );
        ASSERT_TRUE( left >= 0 && pairInstance.nodes[ left ].parent >= 0 && Near( pairInstance.nodes[ pairInstance.nodes[ left ].parent ].transform.position.x, 3.0f ) );
        ASSERT_TRUE( 0 == CountItems( pairReport, REPORTITEM_WARNING, "not known" ) && 0 == CountItems( pairReport, REPORTITEM_WARNING, "placeholder" ) );

        // a placeholder of an object of a nested instance: the ID in its source XOR the ID of the instance, without the sign bit
        ASSERT_TRUE( 6 == CUnityBuiltins::CombineNestedObjectId( 5, 3 ) && 0x7FFFFFFFFFFFFFFELL == CUnityBuiltins::CombineNestedObjectId( -1, 1 ) );
        CAssetScene nested;
        CConversionReport nestedReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Nested.prefab", nested, nestedReport ) );
        const Int32 marker = nested.FindNode( "Marker" );
        const Int32 right = nested.FindNode( "Right" );
        ASSERT_TRUE( marker >= 0 && right >= 0 && nested.nodes[ marker ].parent == right );
        ASSERT_TRUE( 0 == CountItems( nestedReport, REPORTITEM_WARNING, "placeholder" ) );

        // the LOD group Unity makes for the nodes named _LOD<n>: the heights of the .meta file, in the model and in an
        // instance, whose modifications of the LODGroup of the root change a height and approximate the size
        CORE::CString baseName;
        UInt32 level = 0;
        ASSERT_TRUE( CUnityModel::ParseLodName( "Chair_lod12", baseName, level ) && "Chair" == baseName && 12 == level );
        ASSERT_FALSE( CUnityModel::ParseLodName( "Chair_LOD", baseName, level ) || CUnityModel::ParseLodName( "Chair_LOD1a", baseName, level ) || CUnityModel::ParseLodName( "ChairLOD1", baseName, level ) );
        ASSERT_TRUE( CUnityBuiltins::IsModelRootObjectId( 5551014577142218206LL ) );
        CAssetScene chair;
        CConversionReport chairReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Models/chair.fbx", chair, chairReport ) );
        ASSERT_TRUE( 1 == chair.lodGroups.size() );
        if ( 1 == chair.lodGroups.size() )
        {
            const CAssetLodGroup& group = chair.lodGroups[ 0 ];
            ASSERT_TRUE( 3 == group.levels.size() && "Chair_LOD0" == chair.nodes[ group.levels[ 0 ].node ].name && "Chair_LOD2" == chair.nodes[ group.levels[ 2 ].node ].name );
            ASSERT_TRUE( 3 == group.levels.size() && Near( group.levels[ 0 ].screenRelativeHeight, 0.5f ) && Near( group.levels[ 1 ].screenRelativeHeight, 0.25f ) && Near( group.levels[ 2 ].screenRelativeHeight, 0.1f ) );
        }
        ASSERT_TRUE( 0 == CountItems( chairReport, REPORTITEM_APPROXIMATION, "no heights in the .meta file" ) );
        // without heights in the .meta file: those of Unity's automatic groups
        CAssetScene plain;
        CConversionReport plainReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Models/chair_plain.fbx", plain, plainReport ) );
        ASSERT_TRUE( 1 == plain.lodGroups.size() && 3 == plain.lodGroups[ 0 ].levels.size() );
        if ( 1 == plain.lodGroups.size() && 3 == plain.lodGroups[ 0 ].levels.size() )
            ASSERT_TRUE( Near( plain.lodGroups[ 0 ].levels[ 0 ].screenRelativeHeight, 0.25f ) && Near( plain.lodGroups[ 0 ].levels[ 1 ].screenRelativeHeight, 0.125f ) &&
                         Near( plain.lodGroups[ 0 ].levels[ 2 ].screenRelativeHeight, 0.01f ) );
        ASSERT_TRUE( 1 == CountItems( plainReport, REPORTITEM_APPROXIMATION, "no heights in the .meta file" ) );
        CAssetScene chairInstance;
        CConversionReport chairInstanceReport;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/ChairInstance.prefab", chairInstance, chairInstanceReport ) );
        ASSERT_TRUE( 1 == chairInstance.lodGroups.size() );
        if ( 1 == chairInstance.lodGroups.size() )
        {
            const CAssetLodGroup& group = chairInstance.lodGroups[ 0 ];
            ASSERT_TRUE( 3 == group.levels.size() && "Chair_LOD1" == chairInstance.nodes[ group.levels[ 1 ].node ].name );
            ASSERT_TRUE( 3 == group.levels.size() && Near( group.levels[ 1 ].screenRelativeHeight, 0.3f ) && Near( group.levels[ 2 ].screenRelativeHeight, 0.1f ) );
        }
        ASSERT_TRUE( 0 == CountItems( chairInstanceReport, REPORTITEM_WARNING, "not known" ) );
        ASSERT_TRUE( 1 == CountItems( chairInstanceReport, REPORTITEM_APPROXIMATION, "size and reference point" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blend shapes: the weights of a SkinnedMeshRenderer in percent become the morph weights of its node, all zero leaves them empty" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Prefabs/Morph.prefab", scene, report ) );
        const Int32 face = scene.FindNode( "Face" );
        const Int32 calm = scene.FindNode( "Calm" );
        ASSERT_TRUE( face >= 0 && calm >= 0 );
        if ( face >= 0 && calm >= 0 )
        {
            ASSERT_TRUE( 2 == scene.nodes[ face ].morphWeights.size() );
            if ( 2 == scene.nodes[ face ].morphWeights.size() )
                ASSERT_TRUE( Near( scene.nodes[ face ].morphWeights[ 0 ], 0.25f ) && Near( scene.nodes[ face ].morphWeights[ 1 ], 0.0f ) );
            ASSERT_TRUE( scene.nodes[ calm ].morphWeights.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blend shapes: importBlendShapes 0 of the .meta file drops the morph targets and the weights channels, 1 keeps them" )
    try
    {
        for ( int import=0; import<2; ++import )
        {
            CUnityModel model;
            CORE::CString problem;
            ASSERT_TRUE( model.meta.Parse( "fileFormatVersion: 2\nguid: b00000000000000000000000000000f1\nModelImporter:\n  serializedVersion: 19\n"
                                           "  meshes:\n    globalScale: 1\n    importBlendShapes: " + CORE::Int32ToString( import ) + "\n  importAnimation: 1\n", problem ) );
            ASSERT_TRUE( 0 != import == model.meta.importBlendShapes );
            model.hasMeta = true;
            model.vfsPath = "Assets/Models/face.fbx";
            CAssetMesh mesh;
            mesh.subMeshes.push_back( CAssetSubMesh() );
            mesh.subMeshes[ 0 ].morphTargets.push_back( CAssetMorphTarget() );
            model.scene.meshes.push_back( mesh );
            const UInt32 node = model.scene.AddNode( "Body", -1 );
            CAssetAnimation take;
            take.name = "Take 001";
            CAssetAnimationChannel weights;
            weights.targetNode = node;
            weights.path = ANIMATIONPATH_WEIGHTS;
            weights.interpolation = ANIMATIONINTERPOLATION_LINEAR;
            weights.times.push_back( 0.0f );
            weights.values.push_back( 0.0f );
            CAssetAnimationChannel move;
            move.targetNode = node;
            move.path = ANIMATIONPATH_TRANSLATION;
            move.interpolation = ANIMATIONINTERPOLATION_LINEAR;
            move.times.push_back( 0.0f );
            move.values.assign( 3, 0.0f );
            take.channels.push_back( weights );
            take.channels.push_back( move );
            model.scene.animations.push_back( take );

            CAssetScene scene;
            CConversionReport report;
            CAssetPackContext context;
            CUnityProject project( context, scene, report, "Assets/Models/face.fbx" );
            CORE::CDataNode clipIds;
            model.ApplyClips( project, clipIds );
            ASSERT_TRUE( 1 == model.scene.animations.size() );
            if ( 1 == model.scene.animations.size() )
                ASSERT_TRUE( ( 0 != import ? 2 : 1 ) == model.scene.animations[ 0 ].channels.size() );
            ASSERT_TRUE( ( 0 != import ? 1 : 0 ) == model.scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Clips: the take of a model split by clipAnimations into named clips with their loop flags and IDs" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Models/mover.fbx", scene, report ) );
        ASSERT_TRUE( 2 == scene.animations.size() );
        if ( 2 == scene.animations.size() )
        {
            ASSERT_TRUE( "Open" == scene.animations[ 0 ].name && "Close" == scene.animations[ 1 ].name && "Take 001" == scene.animations[ 0 ].sourceTake );
            ASSERT_TRUE( Near( scene.animations[ 0 ].GetDuration(), 1.0f, 1e-3f ) && Near( scene.animations[ 1 ].GetDuration(), 1.0f, 1e-3f ) );
            ASSERT_TRUE( scene.animations[ 0 ].loop && !scene.animations[ 1 ].loop );
            // the second clip starts where the first ends: at 50 file units, 0.5 m with the scale of 0.01, mirrored on X
            const CAssetAnimationChannel& channel = scene.animations[ 1 ].channels[ 0 ];
            ASSERT_TRUE( ANIMATIONPATH_TRANSLATION == channel.path && Near( fabsf( channel.values[ 0 ] ), 0.5f, 1e-3f ) );
        }
        // the event of the Close clip: its time is a fraction of the clip, here half of a clip of one second
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "animation event" ) );
        ASSERT_TRUE( 2 == scene.animations.size() && scene.animations[ 0 ].events.empty() && 1 == scene.animations[ 1 ].events.size() );
        if ( 2 == scene.animations.size() && 1 == scene.animations[ 1 ].events.size() )
            ASSERT_TRUE( "OnClosed" == scene.animations[ 1 ].events[ 0 ].name && Near( scene.animations[ 1 ].events[ 0 ].time, 0.5f, 1e-3f ) && !scene.animations[ 1 ].events[ 0 ].IsState() );
        const CORE::CDataNode* facts = scene.extras.FindChild( "unity" );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 2 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation clips (.anim): exact Hermite rotations as cubic splines, stepped positions, sampled float curves, muscle curves kept in the rig facts" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( true, "Assets/Animation/Spin.anim", scene, report ) );
        ASSERT_TRUE( 1 == scene.animations.size() && scene.FindNode( "Arm" ) >= 0 && scene.FindNode( "Hand" ) >= 0 );
        if ( 1 == scene.animations.size() )
        {
            const CAssetAnimation& clip = scene.animations[ 0 ];
            ASSERT_TRUE( "Spin" == clip.name && clip.loop && 3 == clip.channels.size() );
            UInt32 checked = 0;
            for ( size_t c=0; c<clip.channels.size(); ++c )
            {
                const CAssetAnimationChannel& channel = clip.channels[ c ];
                if ( ANIMATIONPATH_ROTATION == channel.path )
                {
                    ASSERT_TRUE( ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation && 2 == channel.times.size() && 24 == channel.values.size() );
                    ASSERT_TRUE( Near( channel.values[ 9 ], 0.785398f ) );    // the out tangent of the first key
                    ++checked;
                }
                else
                if ( ANIMATIONPATH_TRANSLATION == channel.path )
                {
                    ASSERT_TRUE( ANIMATIONINTERPOLATION_STEP == channel.interpolation && 6 == channel.values.size() && (Int32) channel.targetNode == scene.FindNode( "Hand" ) );
                    ++checked;
                }
                else
                if ( ANIMATIONPATH_SCALE == channel.path )
                {
                    ASSERT_TRUE( ANIMATIONINTERPOLATION_LINEAR == channel.interpolation && 31 == channel.times.size() && Near( channel.values.back() , 1.0f ) && Near( channel.values[ channel.values.size() - 3 ], 2.0f ) );
                    ++checked;
                }
            }
            ASSERT_TRUE( 3 == checked );
        }
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "humanoid muscle" ) );
        // m_Events: the time in seconds, the function name, the string, float and int parameters; an item without a function name is left out
        if ( 1 == scene.animations.size() )
        {
            const CAssetAnimation& eventClip = scene.animations[ 0 ];
            ASSERT_TRUE( 1 == eventClip.events.size() );
            if ( 1 == eventClip.events.size() )
                ASSERT_TRUE( "Hit" == eventClip.events[ 0 ].name && Near( eventClip.events[ 0 ].time, 0.25f ) && 3 == eventClip.events[ 0 ].intValue && Near( eventClip.events[ 0 ].floatValue, 1.5f ) && "left" == eventClip.events[ 0 ].stringValue );
            ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "have no function name" ) >= 1 );
        }
        const CORE::CDataNode* humanoidClips = CUnityHumanoidFacts::FindClips( scene );
        ASSERT_TRUE( GUCEF_NULL != humanoidClips && 1 == humanoidClips->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != humanoidClips && 1 == humanoidClips->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& humanoidClip = *(*humanoidClips->ConstBegin());
            ASSERT_TRUE( "Spin" == humanoidClip.GetAttributeValueOrChildValueByName( "animation" ).AsString() );
            const CORE::CDataNode* curves = humanoidClip.FindChild( "curves" );
            ASSERT_TRUE( GUCEF_NULL != curves && 1 == curves->GetNrOfDirectChildNodes() &&
                         "RootT.x" == (*curves->ConstBegin())->GetAttributeValueOrChildValueByName( "name" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PerformUnityAnimatorControllerTests();
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const GuidCtrlIdle = "e2000000000000000000000000000001";
const char* const GuidCtrlWalk = "e2000000000000000000000000000002";
const char* const GuidCtrlRun = "e2000000000000000000000000000003";
const char* const GuidCtrlJump = "e2000000000000000000000000000004";
const char* const GuidCtrlIdle2 = "e2000000000000000000000000000005";
const char* const GuidCtrlHero = "e2000000000000000000000000000006";
const char* const GuidCtrlOverride = "e2000000000000000000000000000007";
const char* const GuidCtrlCensus = "e2000000000000000000000000000008";
const char* const GuidCtrlTwoLayers = "e2000000000000000000000000000009";
const char* const GuidCtrlMask = "e2000000000000000000000000000010";

const char* const CtrlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/** An AnimationClip file; 'muscle' adds a humanoid curve */
CORE::CString
CtrlClip( const char* name, bool muscle )
{
    CORE::CString text = CORE::CString( CtrlHeader ) + "--- !u!74 &7400000\nAnimationClip:\n  m_ObjectHideFlags: 0\n  m_Name: " + name + "\n  serializedVersion: 6\n  m_Legacy: 0\n";
    if ( muscle )
        text += "  m_FloatCurves:\n  - curve:\n      serializedVersion: 2\n      m_Curve: []\n    attribute: RootT.x\n    path: \n    classID: 95\n    script: {fileID: 0}\n";
    else
        text += "  m_FloatCurves: []\n";
    return text;
}

CORE::CString
CtrlRef( const char* guid, const char* fileId = "7400000" )
{
    return CORE::CString( "{fileID: " ) + fileId + ", guid: " + guid + ", type: 2}";
}

CORE::CString
CtrlState( const char* fileId, const char* name, const char* transitions, const CORE::CString& motion, const char* extra = "" )
{
    return CORE::CString( "--- !u!1102 &" ) + fileId + "\nAnimatorState:\n  m_ObjectHideFlags: 1\n  m_Name: " + name + "\n  m_Speed: 1\n  m_CycleOffset: 0\n  m_Transitions:" + ( '\0' == *transitions ? CORE::CString( " []\n" ) : CORE::CString( "\n" ) + transitions ) +
           "  m_StateMachineBehaviours: []\n  m_Position: {x: 50, y: 50, z: 0}\n  m_Motion: " + motion + "\n  m_Tag: \n  m_SpeedParameterActive: 0\n  m_MirrorParameterActive: 0\n" +
           "  m_CycleOffsetParameterActive: 0\n  m_TimeParameterActive: 0\n  m_SpeedParameter: \n" + extra;
}

/** An AnimatorStateTransition */
CORE::CString
CtrlTransition( const char* fileId, const char* conditions, const char* destination, bool exitTime, const char* exitValue, bool fixed, const char* duration, int interruption, bool self, const char* offset = "0" )
{
    return CORE::CString( "--- !u!1101 &" ) + fileId + "\nAnimatorStateTransition:\n  m_ObjectHideFlags: 1\n  m_Name: \n  m_Conditions:" + ( '\0' == *conditions ? " []\n" : CORE::CString( "\n" ) + conditions ) +
           "  m_DstStateMachine: {fileID: 0}\n  m_DstState: {fileID: " + destination + "}\n  m_Solo: 0\n  m_Mute: 0\n  m_IsExit: 0\n  serializedVersion: 3\n  m_TransitionDuration: " + duration +
           "\n  m_TransitionOffset: " + offset + "\n  m_ExitTime: " + exitValue + "\n  m_HasExitTime: " + ( exitTime ? "1" : "0" ) + "\n  m_HasFixedDuration: " + ( fixed ? "1" : "0" ) +
           "\n  m_InterruptionSource: " + CORE::Int32ToString( interruption ) + "\n  m_OrderedInterruption: 1\n  m_CanTransitionToSelf: " + ( self ? "1" : "0" ) + "\n";
}

CORE::CString
CtrlCondition( int mode, const char* parameter, const char* threshold )
{
    return CORE::CString( "  - m_ConditionMode: " ) + CORE::Int32ToString( mode ) + "\n    m_ConditionEvent: " + parameter + "\n    m_EventTreshold: " + threshold + "\n";
}

CORE::CString
CtrlMachine( const char* fileId, const char* name, const char* states, const char* anyTransitions, const char* defaultState )
{
    return CORE::CString( "--- !u!1107 &" ) + fileId + "\nAnimatorStateMachine:\n  m_ObjectHideFlags: 1\n  m_Name: " + name + "\n  m_ChildStates:\n" + states +
           "  m_ChildStateMachines: []\n  m_AnyStateTransitions:" + ( '\0' == *anyTransitions ? " []\n" : CORE::CString( "\n" ) + anyTransitions ) +
           "  m_EntryTransitions: []\n  m_StateMachineTransitions: {}\n  m_DefaultState: {fileID: " + defaultState + "}\n";
}

CORE::CString
CtrlChildState( const char* fileId )
{
    return CORE::CString( "  - serializedVersion: 1\n    m_State: {fileID: " ) + fileId + "}\n    m_Position: {x: 200, y: 0, z: 0}\n";
}

CORE::CString
CtrlHead( const char* name, const char* parameters, const char* layers )
{
    return CORE::CString( CtrlHeader ) + "--- !u!91 &9100000\nAnimatorController:\n  m_ObjectHideFlags: 0\n  m_Name: " + name + "\n  serializedVersion: 5\n  m_AnimatorParameters:" +
           ( '\0' == *parameters ? " []\n" : CORE::CString( "\n" ) + parameters ) + "  m_AnimatorLayers:\n" + layers;
}

CORE::CString
CtrlLayer( const char* name, const char* machine, int blending, const char* weight, const char* mask = "{fileID: 0}" )
{
    return CORE::CString( "  - serializedVersion: 5\n    m_Name: " ) + name + "\n    m_StateMachine: {fileID: " + machine + "}\n    m_Mask: " + mask + "\n    m_Motions: []\n    m_Behaviours: []\n" +
           "    m_BlendingMode: " + CORE::Int32ToString( blending ) + "\n    m_SyncedLayerIndex: -1\n    m_DefaultWeight: " + weight + "\n    m_IKPass: 0\n    m_SyncedLayerAffectsTiming: 0\n    m_Controller: {fileID: 9100000}\n";
}

CORE::CString
CtrlParameter( const char* name, int type )
{
    return CORE::CString( "  - m_Name: " ) + name + "\n    m_Type: " + CORE::Int32ToString( type ) + "\n    m_DefaultFloat: 0\n    m_DefaultInt: 0\n    m_DefaultBool: 0\n    m_Controller: {fileID: 9100000}\n";
}

CORE::CString
CtrlMeta( const char* guid )
{
    return MakeMeta( guid, "NativeFormatImporter:\n  mainObjectFileID: 9100000\n  userData: \n" );
}

CORE::CString
CtrlClipMeta( const char* guid )
{
    return MakeMeta( guid, "NativeFormatImporter:\n  mainObjectFileID: 7400000\n  userData: \n" );
}

/** The controllers of the tests */
bool
WriteControllerProject( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "c0000000000000000000000000000020" );
    project.AddFolder( "Assets/Animation", "c0000000000000000000000000000021" );
    project.AddText( "Assets/Animation/Idle.anim", GuidCtrlIdle, CtrlClip( "Idle", false ), CtrlClipMeta( GuidCtrlIdle ) );
    project.AddText( "Assets/Animation/Walk.anim", GuidCtrlWalk, CtrlClip( "Walk", false ), CtrlClipMeta( GuidCtrlWalk ) );
    project.AddText( "Assets/Animation/Run.anim", GuidCtrlRun, CtrlClip( "Run", true ), CtrlClipMeta( GuidCtrlRun ) );
    project.AddText( "Assets/Animation/Jump.anim", GuidCtrlJump, CtrlClip( "Jump", false ), CtrlClipMeta( GuidCtrlJump ) );
    project.AddText( "Assets/Animation/Idle2.anim", GuidCtrlIdle2, CtrlClip( "Idle2", false ), CtrlClipMeta( GuidCtrlIdle2 ) );

    // Idle, Run (a blend tree on Speed) and Jump, with an Any State transition to Jump
    CORE::CString hero = CtrlHead( "Hero", ( CtrlParameter( "Speed", 1 ) + CtrlParameter( "Jump", 9 ) ).C_String(), CtrlLayer( "Base Layer", "1107000000", 0, "0" ).C_String() );
    hero += CtrlMachine( "1107000000", "Base Layer", ( CtrlChildState( "1102000001" ) + CtrlChildState( "1102000002" ) + CtrlChildState( "1102000003" ) ).C_String(), "  - {fileID: 1101000004}\n", "1102000001" );
    hero += CtrlState( "1102000001", "Idle", "  - {fileID: 1101000001}\n", CtrlRef( GuidCtrlIdle ), "  m_IKOnFeet: 1\n" );
    hero += CtrlState( "1102000002", "Run", "  - {fileID: 1101000002}\n", "{fileID: 2060000001}", "  m_IKOnFeet: 1\n" );
    hero += CtrlState( "1102000003", "Jump", "  - {fileID: 1101000003}\n", CtrlRef( GuidCtrlJump ) );
    hero += CtrlTransition( "1101000001", CtrlCondition( 3, "Speed", "0.1" ).C_String(), "1102000002", false, "0.75", true, "0.25", 0, true );
    hero += CtrlTransition( "1101000002", CtrlCondition( 4, "Speed", "0.1" ).C_String(), "1102000001", false, "0.75", true, "0.25", 0, true );
    hero += CtrlTransition( "1101000003", "", "1102000001", true, "0.9", true, "0.2", 1, true );
    hero += CtrlTransition( "1101000004", CtrlCondition( 1, "Jump", "0" ).C_String(), "1102000003", false, "0.75", true, "0.1", 0, false );
    hero += CORE::CString( "--- !u!206 &2060000001\nBlendTree:\n  m_ObjectHideFlags: 1\n  m_Name: Blend Tree\n  m_Childs:\n"
                           "  - serializedVersion: 2\n    m_Motion: " ) + CtrlRef( GuidCtrlWalk ) + "\n    m_Threshold: 1\n    m_Position: {x: 0, y: 0}\n    m_TimeScale: 1\n    m_CycleOffset: 0\n    m_DirectBlendParameter: \n    m_Mirror: 0\n"
            "  - serializedVersion: 2\n    m_Motion: " + CtrlRef( GuidCtrlRun ) + "\n    m_Threshold: 3\n    m_Position: {x: 0, y: 0}\n    m_TimeScale: 1.5\n    m_CycleOffset: 0\n    m_DirectBlendParameter: \n    m_Mirror: 0\n"
            "  m_BlendParameter: Speed\n  m_BlendParameterY: Blend\n  m_MinThreshold: 1\n  m_MaxThreshold: 3\n  m_UseAutomaticThresholds: 0\n  m_NormalizedBlendValues: 0\n  m_BlendType: 0\n";
    project.AddText( "Assets/Animation/Hero.controller", GuidCtrlHero, hero, CtrlMeta( GuidCtrlHero ) );

    // the controller of the census: states that play one clip each, exit time transitions only, one relative duration
    CORE::CString census = CtrlHead( "Census", "", CtrlLayer( "Base Layer", "1107000000", 0, "0" ).C_String() );
    census += CtrlMachine( "1107000000", "Base Layer", ( CtrlChildState( "1102000001" ) + CtrlChildState( "1102000002" ) ).C_String(), "", "1102000001" );
    census += CtrlState( "1102000001", "Stand", "  - {fileID: 1101000001}\n", CtrlRef( GuidCtrlIdle ) );
    census += CtrlState( "1102000002", "Step", "  - {fileID: 1101000002}\n", CtrlRef( GuidCtrlWalk ) );
    census += CtrlTransition( "1101000001", "", "1102000002", true, "0.78", true, "0.25", 0, true );
    census += CtrlTransition( "1101000002", "", "1102000001", true, "0.98", false, "0.25", 0, true );
    project.AddText( "Assets/Animation/Census.controller", GuidCtrlCensus, census, CtrlMeta( GuidCtrlCensus ) );

    // an override of the Hero controller that replaces Idle by Idle2 and leaves Walk
    CORE::CString overrideText = CORE::CString( CtrlHeader ) + "--- !u!221 &22100000\nAnimatorOverrideController:\n  m_ObjectHideFlags: 0\n  m_Name: HeroOverride\n  m_Controller: " +
                                 CtrlRef( GuidCtrlHero, "9100000" ) + "\n  m_Clips:\n  - m_OriginalClip: " + CtrlRef( GuidCtrlIdle ) + "\n    m_OverrideClip: " + CtrlRef( GuidCtrlIdle2 ) +
                                 "\n  - m_OriginalClip: " + CtrlRef( GuidCtrlWalk ) + "\n    m_OverrideClip: {fileID: 0}\n";
    project.AddText( "Assets/Animation/HeroOverride.overrideController", GuidCtrlOverride, overrideText, MakeMeta( GuidCtrlOverride, "NativeFormatImporter:\n  mainObjectFileID: 22100000\n  userData: \n" ) );

    // two layers: the second is additive, weighted and masked
    CORE::CString mask = CORE::CString( CtrlHeader ) + "--- !u!319 &31900000\nAvatarMask:\n  m_ObjectHideFlags: 0\n  m_Name: Arms\n  m_Elements:\n  - m_Path: \n    m_Weight: 1\n  - m_Path: Hips/Spine/Arm\n    m_Weight: 1\n  - m_Path: Hips/Leg\n    m_Weight: 0\n";
    project.AddText( "Assets/Animation/Arms.mask", GuidCtrlMask, mask, MakeMeta( GuidCtrlMask, "NativeFormatImporter:\n  mainObjectFileID: 31900000\n  userData: \n" ) );
    CORE::CString layered = CtrlHead( "Layered", "", ( CtrlLayer( "Base Layer", "1107000000", 0, "1" ) + CtrlLayer( "Upper", "1107000001", 1, "0.5", ( "{fileID: 31900000, guid: " + CORE::CString( GuidCtrlMask ) + ", type: 2}" ).C_String() ) ).C_String() );
    layered += CtrlMachine( "1107000000", "Base Layer", CtrlChildState( "1102000001" ).C_String(), "", "1102000001" );
    layered += CtrlMachine( "1107000001", "Upper", CtrlChildState( "1102000002" ).C_String(), "", "1102000002" );
    layered += CtrlState( "1102000001", "Stand", "", CtrlRef( GuidCtrlIdle ) );
    layered += CtrlState( "1102000002", "Wave", "", CtrlRef( GuidCtrlJump ) );
    project.AddText( "Assets/Animation/Layered.controller", GuidCtrlTwoLayers, layered, CtrlMeta( GuidCtrlTwoLayers ) );

    MakeWorkFolder( "animctl" );
    return project.WriteFolder( WorkDiskPath( "animctl/project" ) );
}

/** The whole import of an asset of the controller project, as the pipeline does it */
bool
ImportController( const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    CAssetPackManifest manifest;
    manifest.id = "unityfolder";
    manifest.source = "/work/animctl/project";
    manifest.importer = "unity";
    manifest.intermediate = "/work/animctl/intermediate";
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    CUnityImporter importer;
    if ( !importer.IndexPack( context ) )
        return false;
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    if ( !importer.CanImport( context.ToVfsPath( assetPath ), context ) )
        return false;
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

CORE::CString
GraphText( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

Float32
GraphNumber( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{
    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/** The clip a token of the graph names: the path of the asset and the animation name */
bool
ClipOfToken( const CAssetAnimationGraph& graph, const CORE::CString& token, CORE::CString& assetPath, CORE::CString& animation )
{
    UInt32 index = 0;
    if ( !CAssetAnimationGraph::ParseClipToken( token, index ) || index >= graph.clips.size() )
        return false;
    assetPath = graph.clips[ index ].assetPath;
    animation = graph.clips[ index ].animationName;
    return true;
}

/** The transition of the machine from one state to another */
const CORE::CDataNode*
FindTransition( const CAssetAnimationGraph& graph, const char* from, const char* to )
{
    const CORE::CDataNode* machine = graph.FindNode( graph.root );
    const CORE::CDataNode* transitions = GUCEF_NULL == machine ? GUCEF_NULL : machine->FindChild( "transitions" );
    if ( GUCEF_NULL == transitions )
        return GUCEF_NULL;
    for ( CORE::CDataNode::const_iterator i = transitions->ConstBegin(); i != transitions->ConstEnd(); ++i )
        if ( GraphText( *(*i), "from" ) == from && GraphText( *(*i), "to" ) == to )
            return *i;
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------*/

void
PerformUnityAnimatorControllerTests( void )
{GUCEF_TRACE;

    bool written = false;
    GUCEF_TESTFW_TESTCASE( "Animator controller: the project with controllers, clips, an override controller and an avatar mask is written" )
    try
    {
        written = WriteControllerProject();
        ASSERT_TRUE( written );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    if ( !written )
        return;

    GUCEF_TESTFW_TESTCASE( "Animator controller: parameters, states with a clip and with a Simple1D blend tree, the transitions with conditions, exit time, duration, interruption and Any State" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportController( "Assets/Animation/Hero.controller", scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        if ( 1 == scene.animationGraphs.size() )
        {
            const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
            ASSERT_TRUE( "Hero" == graph.name && "source:unity" == graph.units && "Base Layer" == graph.root );
            ASSERT_TRUE( "humanoid" == graph.profile );    // Run.anim holds a muscle curve
            ASSERT_TRUE( 2 == graph.parameters.size() );
            if ( 2 == graph.parameters.size() )
            {
                ASSERT_TRUE( "Speed" == graph.parameters[ 0 ].name && "float" == graph.parameters[ 0 ].type );
                ASSERT_TRUE( "Jump" == graph.parameters[ 1 ].name && "trigger" == graph.parameters[ 1 ].type );
            }
            const CORE::CDataNode* machine = graph.FindNode( "Base Layer" );
            ASSERT_TRUE( GUCEF_NULL != machine && "stateMachine" == GraphText( *machine, "kind" ) && "Idle" == GraphText( *machine, "entry" ) );
            const CORE::CDataNode* states = GUCEF_NULL == machine ? GUCEF_NULL : machine->FindChild( "states" );
            ASSERT_TRUE( GUCEF_NULL != states && 3 == states->GetNrOfDirectChildNodes() );

            const CORE::CDataNode* idle = graph.FindNode( "Idle" );
            ASSERT_TRUE( GUCEF_NULL != idle && "clip" == GraphText( *idle, "kind" ) );
            CORE::CString assetPath;
            CORE::CString animation;
            ASSERT_TRUE( GUCEF_NULL != idle && ClipOfToken( graph, GraphText( *idle, "clip" ), assetPath, animation ) && "Idle" == animation && assetPath.HasSubstr( "Animation/Idle.anim" ) >= 0 );

            const CORE::CDataNode* run = graph.FindNode( "Run" );
            ASSERT_TRUE( GUCEF_NULL != run && "blendSpace1D" == GraphText( *run, "kind" ) && "Speed" == GraphText( *run, "parameter" ) );
            const CORE::CDataNode* samples = GUCEF_NULL == run ? GUCEF_NULL : run->FindChild( "samples" );
            ASSERT_TRUE( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() )
            {
                const CORE::CDataNode& walk = *(*samples->ConstBegin());
                const CORE::CDataNode& fast = *(*( ++samples->ConstBegin() ));
                ASSERT_TRUE( Near( 1.0f, GraphNumber( walk, "at", -1.0f ) ) && Near( 3.0f, GraphNumber( fast, "at", -1.0f ) ) );
                ASSERT_TRUE( walk.GetAttributeValueOrChildValueByName( "speed" ).IsNULLOrEmpty() );
                ASSERT_TRUE( Near( 1.5f, GraphNumber( fast, "speed", 0.0f ) ) );
                ASSERT_TRUE( ClipOfToken( graph, GraphText( fast, "clip" ), assetPath, animation ) && "Run" == animation );
            }
            const CORE::CDataNode* jump = graph.FindNode( "Jump" );
            ASSERT_TRUE( GUCEF_NULL != jump && "clip" == GraphText( *jump, "kind" ) );
            // IK On Feet puts the feet on the foot goals of a humanoid motion; a motion without them is reported
            ASSERT_TRUE( "true" == GraphText( *run, "footIK" ) );
            ASSERT_TRUE( GUCEF_NULL != idle && GraphText( *idle, "footIK" ).IsNULLOrEmpty() );
            ASSERT_TRUE( GUCEF_NULL != jump && GraphText( *jump, "footIK" ).IsNULLOrEmpty() );
            ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "IK On Feet" ) >= 1 );

            const CORE::CDataNode* idleRun = FindTransition( graph, "Idle", "Run" );
            ASSERT_TRUE( GUCEF_NULL != idleRun );
            if ( GUCEF_NULL != idleRun )
            {
                ASSERT_TRUE( Near( 0.25f, GraphNumber( *idleRun, "duration", 0.0f ) ) && idleRun->GetAttributeValueOrChildValueByName( "exitTime" ).IsNULLOrEmpty() );
                const CORE::CDataNode* when = idleRun->FindChild( "when" );
                ASSERT_TRUE( GUCEF_NULL != when && 1 == when->GetNrOfDirectChildNodes() );
                if ( GUCEF_NULL != when && 1 == when->GetNrOfDirectChildNodes() )
                {
                    const CORE::CDataNode& group = *(*when->ConstBegin());
                    ASSERT_TRUE( 1 == group.GetNrOfDirectChildNodes() );
                    const CORE::CDataNode& atom = *(*group.ConstBegin());
                    ASSERT_TRUE( "Speed" == GraphText( atom, "param" ) && ">" == GraphText( atom, "op" ) && Near( 0.1f, GraphNumber( atom, "value", 0.0f ) ) );
                }
            }
            const CORE::CDataNode* runIdle = FindTransition( graph, "Run", "Idle" );
            ASSERT_TRUE( GUCEF_NULL != runIdle );
            if ( GUCEF_NULL != runIdle )
            {
                const CORE::CDataNode* when = runIdle->FindChild( "when" );
                ASSERT_TRUE( GUCEF_NULL != when && 1 == when->GetNrOfDirectChildNodes() && "<" == GraphText( *(*(*when->ConstBegin())->ConstBegin()), "op" ) );
            }
            const CORE::CDataNode* jumpIdle = FindTransition( graph, "Jump", "Idle" );
            ASSERT_TRUE( GUCEF_NULL != jumpIdle );
            if ( GUCEF_NULL != jumpIdle )
            {
                ASSERT_TRUE( Near( 0.9f, GraphNumber( *jumpIdle, "exitTime", 0.0f ) ) && Near( 0.2f, GraphNumber( *jumpIdle, "duration", 0.0f ) ) );
                ASSERT_TRUE( "source" == GraphText( *jumpIdle, "interruption" ) && GUCEF_NULL == jumpIdle->FindChild( "when" ) );
            }
            const CORE::CDataNode* anyJump = FindTransition( graph, "any", "Jump" );
            ASSERT_TRUE( GUCEF_NULL != anyJump );
            if ( GUCEF_NULL != anyJump )
            {
                const CORE::CDataNode* when = anyJump->FindChild( "when" );
                ASSERT_TRUE( GUCEF_NULL != when && 1 == when->GetNrOfDirectChildNodes() );
                if ( GUCEF_NULL != when && 1 == when->GetNrOfDirectChildNodes() )
                {
                    const CORE::CDataNode& atom = *(*(*when->ConstBegin())->ConstBegin());
                    ASSERT_TRUE( "Jump" == GraphText( atom, "param" ) && GraphText( atom, "op" ).IsNULLOrEmpty() );
                }
                ASSERT_TRUE( Near( 0.1f, GraphNumber( *anyJump, "duration", 0.0f ) ) );
            }

            // the exporter checks the graph against the runtime
            CAssetScene exported;
            exported.animationGraphs.push_back( graph );
            CConversionReport exportReport;
            exportReport.SelectAsset( "Assets/Animation/Hero.controller" );
            ASSERT_TRUE( CAssetAnimationGraphExporter::Export( exported, "work/animctl/intermediate", "Assets/Animation/Hero.controller", exportReport ) );
            ASSERT_TRUE( 0 == exportReport.GetItemCount( REPORTITEM_ERROR ) && !exported.animationGraphs[ 0 ].exportedPath.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animator controller: the form of the census (exit time transitions only) gives exitTime and duration only, a relative duration gives durationFraction" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportController( "Assets/Animation/Census.controller", scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        if ( 1 == scene.animationGraphs.size() )
        {
            const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
            ASSERT_TRUE( graph.parameters.empty() && graph.profile.IsNULLOrEmpty() );
            const CORE::CDataNode* forward = FindTransition( graph, "Stand", "Step" );
            ASSERT_TRUE( GUCEF_NULL != forward );
            if ( GUCEF_NULL != forward )
            {
                ASSERT_TRUE( Near( 0.78f, GraphNumber( *forward, "exitTime", 0.0f ) ) && Near( 0.25f, GraphNumber( *forward, "duration", 0.0f ) ) );
                ASSERT_TRUE( GUCEF_NULL == forward->FindChild( "when" ) && forward->GetAttributeValueOrChildValueByName( "interruption" ).IsNULLOrEmpty() );
            }
            const CORE::CDataNode* back = FindTransition( graph, "Step", "Stand" );
            ASSERT_TRUE( GUCEF_NULL != back );
            if ( GUCEF_NULL != back )
            {
                ASSERT_TRUE( Near( 0.98f, GraphNumber( *back, "exitTime", 0.0f ) ) && Near( 0.25f, GraphNumber( *back, "durationFraction", 0.0f ) ) );
                ASSERT_TRUE( back->GetAttributeValueOrChildValueByName( "duration" ).IsNULLOrEmpty() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animator controller: an override controller reads the controller it overrides and plays the replacement clips" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportController( "Assets/Animation/HeroOverride.overrideController", scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        if ( 1 == scene.animationGraphs.size() )
        {
            const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
            ASSERT_TRUE( "HeroOverride" == graph.name && 2 == graph.parameters.size() );
            const CORE::CDataNode* idle = graph.FindNode( "Idle" );
            CORE::CString assetPath;
            CORE::CString animation;
            ASSERT_TRUE( GUCEF_NULL != idle && ClipOfToken( graph, GraphText( *idle, "clip" ), assetPath, animation ) );
            ASSERT_TRUE( "Idle2" == animation && assetPath.HasSubstr( "Animation/Idle2.anim" ) >= 0 );
            // Walk has no replacement
            const CORE::CDataNode* run = graph.FindNode( "Run" );
            const CORE::CDataNode* samples = GUCEF_NULL == run ? GUCEF_NULL : run->FindChild( "samples" );
            ASSERT_TRUE( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() )
                ASSERT_TRUE( ClipOfToken( graph, GraphText( *(*samples->ConstBegin()), "clip" ), assetPath, animation ) && "Walk" == animation );
            ASSERT_TRUE( GUCEF_NULL != FindTransition( graph, "any", "Jump" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animator controller: more layers become a layer node with the blend mode, the default weight and the bones of the avatar mask" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportController( "Assets/Animation/Layered.controller", scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        if ( 1 == scene.animationGraphs.size() )
        {
            const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
            const CORE::CDataNode* root = graph.FindNode( graph.root );
            ASSERT_TRUE( GUCEF_NULL != root && "layer" == GraphText( *root, "kind" ) && "Base Layer" == GraphText( *root, "base" ) );
            const CORE::CDataNode* layers = GUCEF_NULL == root ? GUCEF_NULL : root->FindChild( "layers" );
            ASSERT_TRUE( GUCEF_NULL != layers && 1 == layers->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != layers && 1 == layers->GetNrOfDirectChildNodes() )
            {
                const CORE::CDataNode& upper = *(*layers->ConstBegin());
                ASSERT_TRUE( "Upper" == GraphText( upper, "input" ) && "additive" == GraphText( upper, "mode" ) && Near( 0.5f, GraphNumber( upper, "weight", 0.0f ) ) );
                const CORE::CDataNode* mask = upper.FindChild( "mask" );
                const CORE::CDataNode* include = GUCEF_NULL == mask ? GUCEF_NULL : mask->FindChild( "include" );
                ASSERT_TRUE( GUCEF_NULL != include && 1 == include->GetNrOfDirectChildNodes() );
                if ( GUCEF_NULL != include && 1 == include->GetNrOfDirectChildNodes() )
                    ASSERT_TRUE( "Arm" == GraphText( *(*include->ConstBegin()), "bone" ) );
            }
            CAssetScene exported;
            exported.animationGraphs.push_back( graph );
            CConversionReport exportReport;
            exportReport.SelectAsset( "Assets/Animation/Layered.controller" );
            CAssetAnimationGraphExporter::Export( exported, "work/animctl/intermediate", "Assets/Animation/Layered.controller", exportReport );
            ASSERT_TRUE( 0 == exportReport.GetItemCount( REPORTITEM_ERROR ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
