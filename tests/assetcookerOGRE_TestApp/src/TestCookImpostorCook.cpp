/*
 *  assetcookerOGRE_TestApp: tests of the cooker of the intermediate into Ogre 1.x runtime files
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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetcookerOGRECOMMON_CImpostorBaker.h"
#include "assetcookerOGRE_CImpostorCook.h"
#include "gucefSFX_CImpostorDefinition.h"
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "pluginglueOGRE_CImpostorSubRenderState.h"

#include "TestCookerSupport.h"
#include "TestCookerScenes.h"
#include "TestCookImpostorCook.h"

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

typedef GUCEF::ASSETCOOKER::OGRE::CImpostorCook TCook;
typedef GUCEF::ASSETCOOKER::OGRECOMMON::CImpostorBaker TBaker;

const char* const Group = "ImpostorCookGroup";

/** A sphere of 'rings' x 'segments' with texture coordinates, 2 * segments + ( rings - 2 ) * segments * 2 triangles */
void
FillSphere( CAssetSubMesh& subMesh, UInt32 rings, UInt32 segments, Float32 radius )
{
    for ( UInt32 r=0; r<=rings; ++r )
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 theta = 3.14159265f * (Float32) r / (Float32) rings, phi = 6.28318531f * (Float32) s / (Float32) segments;
            const Float32 x = sinf( theta ) * cosf( phi ), y = cosf( theta ), z = sinf( theta ) * sinf( phi );
            subMesh.positions.push_back( x * radius ); subMesh.positions.push_back( y * radius ); subMesh.positions.push_back( z * radius );
            subMesh.normals.push_back( x ); subMesh.normals.push_back( y ); subMesh.normals.push_back( z );
            subMesh.uvSets[ 0 ].push_back( (Float32) s / (Float32) segments ); subMesh.uvSets[ 0 ].push_back( (Float32) r / (Float32) rings );
        }
    for ( UInt32 r=0; r<rings; ++r )
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt32 a = r * ( segments + 1 ) + s, b = a + segments + 1;
            if ( r > 0 ) { subMesh.indices.push_back( a ); subMesh.indices.push_back( b ); subMesh.indices.push_back( a + 1 ); }
            if ( r + 1 < rings ) { subMesh.indices.push_back( a + 1 ); subMesh.indices.push_back( b ); subMesh.indices.push_back( b + 1 ); }
        }
}

/** A scene with the node "Tree" (a sphere of 'treeRadius' with the material "Leaf") and the node "Pebble" (a sphere of radius 0.2 with the material "Stone"); 'leafTexture' is the green picture of Leaf, if any */
void
BuildScene( CAssetScene& scene, Float32 treeRadius, UInt32 rings, UInt32 segments, const CORE::CString& leafTexture, const CAssetMaterial* leaf )
{
    CAssetMaterial leafMaterial;
    if ( GUCEF_NULL != leaf )
        leafMaterial = *leaf;
    leafMaterial.name = "Leaf";
    if ( !leafTexture.IsNULLOrEmpty() )
    {
        CAssetTexture texture;
        texture.name = "leaf";
        texture.sources.push_back( leafTexture );
        texture.usage = TEXTUREUSAGE_COLOUR;
        scene.textures.push_back( texture );
        leafMaterial.baseColorTexture = CAssetTextureReference( 0 );
    }
    scene.materials.push_back( leafMaterial );
    CAssetMaterial stone;
    stone.name = "Stone";
    scene.materials.push_back( stone );
    const Float32 radii[ 2 ] = { treeRadius, 0.2f };
    const char* const nodeNames[ 2 ] = { "Tree", "Pebble" };
    const char* const meshNames[ 2 ] = { "TreeMesh", "PebbleMesh" };
    for ( UInt32 m=0; m<2; ++m )
    {
        const UInt32 node = scene.AddNode( nodeNames[ m ] );
        CAssetMesh mesh;
        mesh.name = meshNames[ m ];
        CAssetSubMesh subMesh;
        FillSphere( subMesh, 0 == m ? rings : 8, 0 == m ? segments : 12, radii[ m ] );
        subMesh.materialIndex = (Int32) m;
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
        scene.nodes[ node ].mesh = (Int32) m;
    }
}

/** A tree of cards with a level of its own that has another material: the nodes, the LOD group, and the rules without the word "enabled" */
void
BuildCardTree( CAssetScene& scene )
{GUCEF_TRACE;

    const char* const names[ 2 ] = { "Leaves", "Clusters" };
    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetMaterial material;
        material.name = names[ m ];
        material.alphaMode = ALPHAMODE_MASK;
        scene.materials.push_back( material );
        CAssetMesh mesh;
        mesh.name = 0 == m ? "CardTree" : "CardTreeClusters";
        CAssetSubMesh subMesh;
        subMesh.materialIndex = (Int32) scene.materials.size() - 1;
        const UInt32 cards = 0 == m ? 120 : 6;
        for ( UInt32 c=0; c<cards; ++c )
        {
            const Float32 turn = 2.399963f * (Float32) c, up = 6.0f * (Float32) c / (Float32) cards;
            for ( UInt32 v=0; v<4; ++v )
            {
                const Float32 s = 0 == ( v & 1 ) ? 1.0f : 1.8f, t = 0 == ( v & 2 ) ? 0.0f : 0.8f;
                const Float32 position[ 3 ] = { cosf( turn ) * s, up + t, sinf( turn ) * s }, normal[ 3 ] = { -sinf( turn ), 0.0f, cosf( turn ) };
                subMesh.positions.insert( subMesh.positions.end(), position, position + 3 );
                subMesh.normals.insert( subMesh.normals.end(), normal, normal + 3 );
                subMesh.uvSets[ 0 ].push_back( (Float32) ( v & 1 ) );
                subMesh.uvSets[ 0 ].push_back( (Float32) ( v >> 1 ) );
            }
            const UInt32 corners[ 6 ] = { c*4, c*4+1, c*4+2, c*4+2, c*4+1, c*4+3 };
            subMesh.indices.insert( subMesh.indices.end(), corners, corners + 6 );
        }
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
        const UInt32 node = scene.AddNode( mesh.name );
        scene.nodes[ node ].mesh = (Int32) scene.meshes.size() - 1;
    }
    CAssetLodGroup group;
    group.name = "CardTree";
    group.AddLevel( (UInt32) scene.nodes.size() - 2, -1.0f );
    group.AddLevel( (UInt32) scene.nodes.size() - 1, 0.22f );
    scene.lodGroups.push_back( group );
}

/*-------------------------------------------------------------------------*/

/** The "lod" rules with the impostor settings of the tests: 2 x 2 frames in 64 texel atlases */
void
MakeLodRules( CORE::CDataNode& lod, bool enabled, Float32 minRadius )
{
    CORE::CDataNode* impostor = lod.AddChild( "impostor", GUCEF_DATATYPE_OBJECT );
    impostor->SetAttribute( "enabled", enabled );
    impostor->SetAttribute( "minRadius", minRadius );
    impostor->SetAttribute( "framesPerSide", (UInt32) 2 );
    impostor->SetAttribute( "atlasSize", (UInt32) 64 );
    impostor->SetAttribute( "screenRelativeHeight", 0.1f );
}

/** Cooks the scene as "Props/Tree.fbx" with the LOD policy and rules into "work/<folder>" */
bool
CookTree( const CORE::CString& folder, const CORE::CString& policy, const CORE::CDataNode* lodRules, const CAssetScene& scene, CConversionReport& report )
{
    MakeWorkFolder( folder );
    if ( !WriteTestPng( "work/" + folder + "/src/leaf.png", 4, 4, 30, 160, 40, 255 ) )
        return false;
    CCookSettings settings;
    settings.lodPolicy = policy;
    if ( GUCEF_NULL != lodRules )
        settings.lodSettings = *lodRules;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Tree.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    const bool cooked = CookIntermediate( folder, settings, report ) && !report.HasFailures();
    if ( !cooked )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, folder << ": " << report.ToSummaryText() );
    return cooked;
}

CORE::CString
FilePath( const CORE::CString& folder, const CORE::CString& name )
{
    return GetProfileDir( folder ) + "/pack/Props/Tree/" + name;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookImpostorCookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.ImpostorCook" );

    GUCEF_TESTFW_TESTCASE( "Trees: a tree of cards has an impostor behind its own level without a word in the rules, a solid mesh has none, and the rules switch it off" )
    try
    {
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene;
            BuildScene( scene, 3.0f, 8, 12, CORE::CString::Empty, GUCEF_NULL );
            BuildCardTree( scene );
            CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* const impostor = rules.AddChild( "impostor", GUCEF_DATATYPE_OBJECT );
            impostor->SetAttribute( "framesPerSide", (UInt32) 2 );
            impostor->SetAttribute( "atlasSize", (UInt32) 64 );
            if ( 1 == r )
                impostor->SetAttribute( "enabled", false );
            const CORE::CString folder = 0 == r ? "impostortrees" : "impostortreesoff";
            CConversionReport report;
            ASSERT_TRUE( CookTree( folder, "source", &rules, scene, report ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( ( 0 == r ) == vfs.FileExists( FilePath( folder, "CardTree_impostor.mesh" ) ) );
            ASSERT_TRUE( vfs.FileExists( FilePath( folder, "CardTreeClusters.mesh" ) ) );
            ASSERT_FALSE( vfs.FileExists( FilePath( folder, "CardTreeClusters_impostor.mesh" ) ) );
            ASSERT_FALSE( vfs.FileExists( FilePath( folder, "TreeMesh_impostor.mesh" ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: for trees by default, read from the impostor rules of the LOD settings, bad values refused with the reason, the radius of a mesh" )
    try
    {
        TCook::SSettings settings;
        CORE::CString problem;
        ASSERT_TRUE( settings.enabled && settings.isForTreesOnly );
        ASSERT_TRUE( Near( 2.0f, settings.minRadius ) && Near( 0.1f, settings.screenRelativeHeight ) );
        CORE::CDataNode empty( "lod", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( settings.Read( empty, problem ) && settings.enabled && settings.isForTreesOnly );
        CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( rules, true, 5.0f );
        rules.FindChild( "impostor" )->SetAttribute( "mapping", "octahedral" );
        ASSERT_TRUE( settings.Read( rules, problem ) );
        ASSERT_TRUE( settings.enabled && !settings.isForTreesOnly && Near( 5.0f, settings.minRadius ) && 2 == settings.framesPerSide && 64 == settings.atlasSize );
        ASSERT_TRUE( SFX::CImpostorMath::MAPPING_OCTAHEDRAL == settings.mapping );
        rules.FindChild( "impostor" )->SetAttribute( "mapping", "spherical" );
        ASSERT_FALSE( settings.Read( rules, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "spherical" ) >= 0 );
        rules.FindChild( "impostor" )->SetAttribute( "mapping", "octahedral" );
        rules.FindChild( "impostor" )->SetAttribute( "atlasSize", (UInt32) 65 );
        ASSERT_FALSE( settings.Read( rules, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "multiple" ) >= 0 );

        CAssetScene scene;
        BuildScene( scene, 0.5f, 8, 12, CORE::CString::Empty, GUCEF_NULL );
        ASSERT_TRUE( Near( 0.5f * sqrtf( 3.0f ), TCook::GetBoundingRadius( scene.meshes[ 0 ] ), 0.01f ) );
        CAssetMesh nothing;
        ASSERT_TRUE( Near( 0.0f, TCook::GetBoundingRadius( nothing ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook: the mesh above the radius gets an impostor as its last manual LOD level and the files that the runtime classes read back; the small mesh and a pack without the setting get none" )
    try
    {
        CAssetScene scene;
        BuildScene( scene, 3.0f, 12, 16, "work/impostorcook/src/leaf.png", GUCEF_NULL );
        CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( rules, true, 1.0f );
        CConversionReport report;
        ASSERT_TRUE( CookTree( "impostorcook", "auto", &rules, scene, report ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "impostor of 2x2 frames in 64 texel atlases (lit)" ) );
        const CORE::CString files[ 5 ] = { "TreeMesh_impostor_albedo.dds", "TreeMesh_impostor_normal.dds", "TreeMesh_impostor.gupimpostor.json", "TreeMesh_impostor.material", "TreeMesh_impostor.mesh" };
        for ( UInt32 f=0; f<5; ++f )
        {
            ASSERT_TRUE( VfsFileExists( FilePath( "impostorcook", files[ f ] ) ) );
            ASSERT_TRUE( ReportHasFile( report, FilePath( "impostorcook", files[ f ] ) ) );
        }
        ASSERT_FALSE( VfsFileExists( FilePath( "impostorcook", "PebbleMesh_impostor.mesh" ) ) );

        // the runtime reads the definition through its resource group and the atlases it names
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "impostorcook" ) ) );
        CORE::CDataNode document;
        CORE::CString problem;
        ASSERT_TRUE( PLUGINGLUE::OGRE::CMaterialGraphLibrary::LoadDocument( "pack/Props/Tree/TreeMesh_impostor.gupimpostor.json", Group, document, problem ) );
        SFX::CImpostorDefinition definition;
        ASSERT_TRUE( definition.Deserialize( document, problem ) && definition.IsValid( problem ) );
        ASSERT_TRUE( 2 == definition.GetFramesPerSide() && 64 == definition.GetAtlasSize() && Near( 0.5f, definition.GetAlphaCutoff() ) );
        ASSERT_TRUE( SFX::CImpostorMath::MAPPING_HEMI_OCTAHEDRAL == definition.GetMapping() );
        ASSERT_TRUE( definition.GetAlbedoAlphaTexture() == "pack/Props/Tree/TreeMesh_impostor_albedo.dds" && definition.GetNormalDepthTexture() == "pack/Props/Tree/TreeMesh_impostor_normal.dds" );
        ASSERT_TRUE( Near( 3.0f, definition.GetRadius(), 0.03f ) && Near( 0.0f, definition.GetCentre().x, 0.01f ) );
        // the state that the script "gucef_impostor definition <resource>" makes takes the same document through its own parameter
        PLUGINGLUE::OGRE::CImpostorSubRenderState state;
        ASSERT_TRUE( state.setParameter( "definition", "pack/Props/Tree/TreeMesh_impostor.gupimpostor.json" ) );
        ASSERT_TRUE( 2 == state.GetDefinition().GetFramesPerSide() && state.GetDefinition().GetNormalDepthTexture() == definition.GetNormalDepthTexture() );
        CORE::CDynamicBuffer atlasFile;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( atlasFile, FilePath( "impostorcook", "TreeMesh_impostor_albedo.dds" ), "rb" ) );
        UInt32 size = 0;
        GUCEF::vector< UInt8 > texels;
        ASSERT_TRUE( TBaker::ReadAtlas( atlasFile, size, texels ) && 64 == size );
        if ( 64 == size )
        {
            // the middle of the first frame (32 x 32 texels) sees the sphere: the green of the picture and full coverage
            const UInt8* middle = &texels[ ( (size_t) 16 * 64 + 16 ) * 4 ];
            ASSERT_TRUE( abs( (Int32) middle[ 0 ] - 30 ) <= 2 && abs( (Int32) middle[ 1 ] - 160 ) <= 2 && abs( (Int32) middle[ 2 ] - 40 ) <= 2 && 255 == middle[ 3 ] );
        }

        // the mesh: the impostor is its last, manual level; the quad mesh has the box of the impostor sphere as bounds and the material of the script
        Ogre::MeshPtr tree = Ogre::MeshManager::getSingleton().load( "pack/Props/Tree/TreeMesh.mesh", Group );
        ASSERT_TRUE( tree && 2 == tree->getNumLodLevels() );
        if ( tree && 2 == tree->getNumLodLevels() )
        {
            ASSERT_TRUE( tree->hasManualLodLevel() && tree->_isManualLodLevel( 1 ) );
            ASSERT_TRUE( tree->getLodLevel( 1 ).manualName == "pack/Props/Tree/TreeMesh_impostor.mesh" );
            ASSERT_TRUE( tree->getLodLevel( 1 ).userValue < 0.7853982f );
            Ogre::MeshPtr quad = Ogre::MeshManager::getSingleton().load( "pack/Props/Tree/TreeMesh_impostor.mesh", Group );
            ASSERT_TRUE( quad && 1 == quad->getNumSubMeshes() );
            if ( quad && 1 == quad->getNumSubMeshes() )
            {
                const Float32 radius = definition.GetRadius();
                ASSERT_TRUE( Near( -radius, quad->getBounds().getMinimum().x, 0.01f ) && Near( radius, quad->getBounds().getMaximum().z, 0.01f ) );
                const CORE::CString materialName = quad->getSubMesh( 0 )->getMaterialName();
                const CORE::CString script = ReadVfsText( FilePath( "impostorcook", "TreeMesh_impostor.material" ) );
                ASSERT_TRUE( !materialName.IsNULLOrEmpty() && script.HasSubstr( "material \"" + materialName + "\"" ) >= 0 );
                ASSERT_TRUE( script.HasSubstr( "gucef_impostor definition \"pack/Props/Tree/TreeMesh_impostor.gupimpostor.json\"" ) >= 0 && script.HasSubstr( "lighting_stage metal_roughness" ) >= 0 );
            }
        }
        Ogre::MeshPtr pebble = Ogre::MeshManager::getSingleton().load( "pack/Props/Tree/PebbleMesh.mesh", Group );
        ASSERT_TRUE( pebble && 1 == pebble->getNumLodLevels() );
        tree.reset();
        pebble.reset();
        DropOgreGroup( Group );

        // without the setting, and with a threshold above the radius, nothing is made
        CConversionReport plain;
        ASSERT_TRUE( CookTree( "impostorcookoff", "auto", GUCEF_NULL, scene, plain ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostorcookoff", "TreeMesh_impostor.mesh" ) ) );
        CORE::CDataNode high( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( high, true, 50.0f );
        CConversionReport above;
        ASSERT_TRUE( CookTree( "impostorcookhigh", "auto", &high, scene, above ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostorcookhigh", "TreeMesh_impostor.mesh" ) ) );
        CORE::CDataNode none( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( none, true, 1.0f );
        CConversionReport noLod;
        ASSERT_TRUE( CookTree( "impostorcooknone", "none", &none, scene, noLod ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostorcooknone", "TreeMesh_impostor.mesh" ) ) );
        ASSERT_TRUE( ReportHas( noLod, REPORTITEM_SKIPPED, "no impostors are made" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook: behind generated levels the impostor is the last level, and the generated ones stay generated" )
    try
    {
        CAssetScene scene;
        BuildScene( scene, 3.0f, 40, 60, CORE::CString::Empty, GUCEF_NULL );
        CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( rules, true, 1.0f );
        CConversionReport report;
        ASSERT_TRUE( CookTree( "impostorgen", "auto", &rules, scene, report ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "impostorgen" ) ) );
        Ogre::MeshPtr tree = Ogre::MeshManager::getSingleton().load( "pack/Props/Tree/TreeMesh.mesh", Group );
        ASSERT_TRUE( tree && tree->getNumLodLevels() >= 3 );
        if ( tree && tree->getNumLodLevels() >= 3 )
        {
            const Ogre::ushort last = (Ogre::ushort) ( tree->getNumLodLevels() - 1 );
            for ( Ogre::ushort l=1; l<last; ++l )
                ASSERT_FALSE( tree->_isManualLodLevel( l ) );
            ASSERT_TRUE( tree->_isManualLodLevel( last ) );
            ASSERT_TRUE( tree->getLodLevel( last ).userValue < tree->getLodLevel( (Ogre::ushort) ( last - 1 ) ).userValue );
        }
        tree.reset();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cook: an alpha blended surface gives a blended impostor with no alpha cutoff; emission and mixed lit and unlit surfaces are refused by name" )
    try
    {
        CAssetScene scene;
        CAssetMaterial blended;
        blended.alphaMode = ALPHAMODE_BLEND;
        blended.baseColorFactor[ 3 ] = 0.5f;
        BuildScene( scene, 3.0f, 12, 16, CORE::CString::Empty, &blended );
        CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
        MakeLodRules( rules, true, 1.0f );
        CConversionReport report;
        ASSERT_TRUE( CookTree( "impostorblend", "auto", &rules, scene, report ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "alpha blended" ) );
        const CORE::CString script = ReadVfsText( FilePath( "impostorblend", "TreeMesh_impostor.material" ) );
        ASSERT_TRUE( script.HasSubstr( "scene_blend alpha_blend" ) >= 0 && script.HasSubstr( "depth_write off" ) >= 0 );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "impostorblend" ) ) );
        CORE::CDataNode document;
        CORE::CString problem;
        SFX::CImpostorDefinition definition;
        ASSERT_TRUE( PLUGINGLUE::OGRE::CMaterialGraphLibrary::LoadDocument( "pack/Props/Tree/TreeMesh_impostor.gupimpostor.json", Group, document, problem ) && definition.Deserialize( document, problem ) );
        ASSERT_TRUE( Near( 0.0f, definition.GetAlphaCutoff(), 1e-6f ) );
        DropOgreGroup( Group );

        CAssetScene glowing;
        CAssetMaterial glow;
        glow.emissiveFactor[ 0 ] = 1.0f;
        BuildScene( glowing, 3.0f, 12, 16, CORE::CString::Empty, &glow );
        CConversionReport refused;
        ASSERT_TRUE( CookTree( "impostoremission", "auto", &rules, glowing, refused ) );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_SKIPPED, "no impostor: sub mesh 0 has emission" ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostoremission", "TreeMesh_impostor.mesh" ) ) );

        CAssetScene mixed;
        CAssetMaterial unlit;
        unlit.unlit = true;
        BuildScene( mixed, 3.0f, 12, 16, CORE::CString::Empty, &unlit );
        mixed.meshes[ 0 ].subMeshes.push_back( mixed.meshes[ 0 ].subMeshes[ 0 ] );
        mixed.meshes[ 0 ].subMeshes[ 1 ].materialIndex = 1;
        CConversionReport mixedReport;
        ASSERT_TRUE( CookTree( "impostormixed", "auto", &rules, mixed, mixedReport ) );
        ASSERT_TRUE( ReportHas( mixedReport, REPORTITEM_SKIPPED, "mixes lit and unlit surfaces" ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostormixed", "TreeMesh_impostor.mesh" ) ) );

        // all surfaces unlit: an unlit impostor without a normal atlas
        CAssetScene flat;
        BuildScene( flat, 3.0f, 12, 16, CORE::CString::Empty, &unlit );
        flat.materials[ 1 ].unlit = true;
        CConversionReport flatReport;
        ASSERT_TRUE( CookTree( "impostorunlit", "auto", &rules, flat, flatReport ) );
        ASSERT_TRUE( VfsFileExists( FilePath( "impostorunlit", "TreeMesh_impostor.mesh" ) ) );
        ASSERT_FALSE( VfsFileExists( FilePath( "impostorunlit", "TreeMesh_impostor_normal.dds" ) ) );
        const CORE::CString unlitScript = ReadVfsText( FilePath( "impostorunlit", "TreeMesh_impostor.material" ) );
        ASSERT_TRUE( unlitScript.HasSubstr( "lighting off" ) >= 0 && unlitScript.HasSubstr( "lighting_stage" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformCookLodFadeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.LodFade" );

    GUCEF_TESTFW_TESTCASE( "A LOD group with a fade mode (Unity cross fade) is refused by name in the report for every LOD policy; a group without one is not" )
    try
    {
        const char* const policies[ 4 ] = { "auto", "source", "generate", "none" };
        for ( UInt32 p=0; p<4; ++p )
        {
            CAssetScene scene;
            BuildLodScene( scene );
            scene.lodGroups[ 0 ].extras.SetAttribute( "fadeMode", "crossFade" );
            scene.lodGroups[ 0 ].extras.SetAttribute( "animateCrossFading", true );
            CORE::CDataNode* widths = scene.lodGroups[ 0 ].extras.AddChild( "fadeTransitionWidths", GUCEF_DATATYPE_ARRAY );
            widths->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( 0.5f ) );
            const CORE::CString folder = CORE::CString( "lodfade" ) + policies[ p ];
            MakeWorkFolder( folder );
            CCookSettings settings;
            settings.lodPolicy = policies[ p ];
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, folder, "Props/Crate.fbx", asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( CookIntermediate( folder, settings, report ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "the crossFade fade between the levels of the group, animated over time, with transition widths is not cooked" ) );
        }

        CAssetScene plain;
        BuildLodScene( plain );
        MakeWorkFolder( "lodfadeplain" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( plain, "lodfadeplain", "Props/Crate.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "lodfadeplain", settings, report ) );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_SKIPPED, "fade between the levels" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/
