/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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
#include <stdlib.h>
#include <string.h>

#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreBone.h"
#include "OgreCamera.h"
#include "OgreCodec.h"
#include "OgreCompositorManager.h"
#include "OgreEntity.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreMaterialManager.h"
#include "OgreMesh.h"
#include "OgreResourceGroupManager.h"
#include "OgreMeshManager.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreRenderTexture.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSkeletonInstance.h"
#include "OgreSkeletonManager.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTextureManager.h"
#include "OgreViewport.h"

#include "gucef_test_framework.h"

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#include "AssetConverterLib_CMaterialGraphExporter.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#include "pluginglueOGRE_CDecalBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#include "pluginglueOGRE_CSceneLoaderHooks.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#include "gucefIMAGE_CBcBlockDecoder.h"
#define GUCEF_IMAGE_CBCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#include "assetcookerOGRECOMMON_CReflectionCubeCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#include "AssetConverterLib_CFoliageLevelsPostProcessor.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#include "AssetConverterLib_CFoliageLevelSettings.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestCookerScenes.h"
#include "TestFoliageTrees.h"
#include "TestCookerSupport.h"
#include "TestCookedRendering.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 ViewSize = 256;
const UInt32 GridSide = 25;
const char* const RenderPluginGroup = "cookedrenderingtests";
const char* const RenderWorkArchive = "assetcookerOGRE_TestApp/renderwork";
const char* const RenderGroup = "CookedRendering";
const char* const CompressorPluginGroup = "cookedrenderingcompressors";

typedef GUCEF::vector< UInt8 > TPixelVector;

/** A skinned asset of the tests: a grid of 3 x 3 units over a skeleton with a bone per patch of it */
class CSkinCase
{
    public:

    CORE::CString folder;
    UInt32 bones;
    UInt32 influences;
    bool withMorph;
    bool isMasked;           /**< the material has a cut out texture and shows its back */
    Float32 graphOffset;     /**< a material graph moves the vertices up by this distance; 0: no graph */
    CCookProfile profile;

    CSkinCase( const CORE::CString& folderName, UInt32 boneCount, UInt32 influenceCount )
        : folder( folderName ), bones( boneCount ), influences( influenceCount ), withMorph( false ), isMasked( false ), graphOffset( 0.0f ), profile()
    {GUCEF_TRACE;
    }
};

/** What a drawing showed */
class CPicture
{
    public:

    bool isHardwareSkinned;
    UInt32 subMeshCount;
    TPixelVector pixels;
    TPixelVector shadow;

    CPicture( void ) : isHardwareSkinned( false ), subMeshCount( 0 ), pixels(), shadow() {GUCEF_TRACE; }
};

/** How a cooked mesh is shown */
class CShow
{
    public:

    CORE::CString mesh;
    CORE::CString material;      /**< for every sub mesh; empty: the cooked materials */
    bool isPosed;                /**< the bones are turned, the first pose has its full weight */
    bool castShadow;
    UInt32 samples;              /**< of a pixel, 0 without multisampling */
    Float32 distance;            /**< of the camera */
    Float32 height;              /**< of the mesh above its place */

    CShow( const CORE::CString& meshName, const CORE::CString& materialName = CORE::CString() )
        : mesh( meshName ), material( materialName ), isPosed( true ), castShadow( false ), samples( 0 ), distance( 6.0f ), height( 0.0f )
    {GUCEF_TRACE;
    }
};

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const CORE::CString gpu( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) );
    if ( gpu == "0" )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( !CORE::GetEnv( "DISPLAY" ).IsNULLOrEmpty() || !CORE::GetEnv( "WAYLAND_DISPLAY" ).IsNULLOrEmpty() )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** A grid of 3 x 3 units in the plane z = 0 that faces +z, with one UV set */
void
MakeGrid( CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    for ( UInt32 y=0; y<GridSide; ++y )
    {
        for ( UInt32 x=0; x<GridSide; ++x )
        {
            const Float32 u = (Float32) x / ( GridSide - 1 ), v = (Float32) y / ( GridSide - 1 );
            const Float32 position[ 3 ] = { 3.0f * u - 1.5f, 3.0f * v - 1.5f, 0.0f };
            const Float32 normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
            subMesh.positions.insert( subMesh.positions.end(), position, position + 3 );
            subMesh.normals.insert( subMesh.normals.end(), normal, normal + 3 );
            subMesh.uvSets[ 0 ].push_back( u );
            subMesh.uvSets[ 0 ].push_back( 1.0f - v );
        }
    }
    for ( UInt32 y=0; y+1<GridSide; ++y )
    {
        for ( UInt32 x=0; x+1<GridSide; ++x )
        {
            const UInt32 a = y * GridSide + x;
            const UInt32 quad[ 6 ] = { a, a + 1, a + GridSide + 1, a, a + GridSide + 1, a + GridSide };
            subMesh.indices.insert( subMesh.indices.end(), quad, quad + 6 );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
AddMesh( CAssetScene& scene, const CORE::CString& name, const CAssetSubMesh& subMesh, Int32 skin )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = name;
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const UInt32 node = scene.AddNode( name + "Node" );
    scene.nodes[ node ].mesh = (Int32) scene.meshes.size() - 1;
    scene.nodes[ node ].skin = skin;
}

/*-------------------------------------------------------------------------*/

bool
CookScene( CAssetScene& scene, const CORE::CString& folder, const CCookProfile& profile, CConversionReport& report )
{GUCEF_TRACE;

    if ( !scene.materialGraphs.empty() && !CMaterialGraphExporter::Export( scene, "work/" + folder + "/inter", "Props/Show.fbx", report ) )
        return false;
    CCookSettings settings;
    settings.profile = profile;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Show.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( folder, settings, report ) && !report.HasFailures();
}

/*-------------------------------------------------------------------------*/

/** The normal of the pose "Lean": 70 degrees from the normal of the grid */
void
GetLeaningNormal( Float32 normal[ 3 ] )
{GUCEF_TRACE;

    normal[ 0 ] = sinf( 1.22173f );
    normal[ 1 ] = 0.0f;
    normal[ 2 ] = cosf( 1.22173f );
}

/*-------------------------------------------------------------------------*/

/** The meshes without a skin: vertex colours, a morph target that only turns the normals and a mesh that has its result */
bool
CookStaticShow( void )
{GUCEF_TRACE;

    MakeWorkFolder( "renderstatic" );
    CAssetScene scene;
    CAssetMaterial material;
    material.name = "Plain";
    material.metallicFactor = 0.0f;
    material.roughnessFactor = 1.0f;
    material.baseColorFactor[ 0 ] = material.baseColorFactor[ 1 ] = 0.8f;
    material.baseColorFactor[ 2 ] = 0.0f;
    scene.materials.push_back( material );
    CAssetSubMesh grid;
    grid.materialIndex = 0;
    MakeGrid( grid );

    CAssetSubMesh tinted( grid );
    for ( UInt32 v=0; v<tinted.GetVertexCount(); ++v )
    {
        // red on the left, green on the right
        const bool isLeft = tinted.positions[ v * 3 ] < 0.0f;
        const Float32 colour[ 4 ] = { isLeft ? 1.0f : 0.0f, isLeft ? 0.0f : 1.0f, 1.0f, 1.0f };
        tinted.colours.insert( tinted.colours.end(), colour, colour + 4 );
    }
    AddMesh( scene, "Data", tinted, -1 );
    tinted.coloursAreBaseColour = true;
    AddMesh( scene, "Tinted", tinted, -1 );

    Float32 normal[ 3 ];
    GetLeaningNormal( normal );
    CAssetSubMesh morph( grid ), reference( grid );
    CAssetMorphTarget target;
    target.name = "Lean";
    for ( UInt32 v=0; v<grid.GetVertexCount(); ++v )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            target.positionDeltas.push_back( 0.0f );
            target.normalDeltas.push_back( normal[ c ] - grid.normals[ v * 3 + c ] );
            reference.normals[ v * 3 + c ] = normal[ c ];
        }
    }
    morph.morphTargets.push_back( target );
    AddMesh( scene, "Morph", morph, -1 );
    AddMesh( scene, "MorphReference", reference, -1 );

    // three targets on the same vertices, all at full weight: their changes add up
    const Float32 changes[ 3 ][ 3 ] = { { 0.25f, 0.0f, 0.0f }, { 0.2f, 0.1f, 0.0f }, { 0.15f, -0.1f, 0.0f } };
    CAssetSubMesh overlap( grid ), sum( grid );
    for ( UInt32 t=0; t<3; ++t )
    {
        CAssetMorphTarget part;
        part.name = "Part" + CORE::UInt32ToString( t );
        for ( UInt32 v=0; v<grid.GetVertexCount(); ++v )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                part.positionDeltas.push_back( 0.0f );
                part.normalDeltas.push_back( changes[ t ][ c ] );
                sum.normals[ v * 3 + c ] += changes[ t ][ c ];
            }
        }
        overlap.morphTargets.push_back( part );
    }
    const Float32 length = sqrtf( 0.6f * 0.6f + 1.0f );
    for ( size_t i=0; i<sum.normals.size(); ++i )
        sum.normals[ i ] /= length;
    AddMesh( scene, "Overlap", overlap, -1 );
    AddMesh( scene, "OverlapReference", sum, -1 );
    CConversionReport report;
    return CookScene( scene, "renderstatic", CCookProfile(), report );
}

/*-------------------------------------------------------------------------*/

bool
CookSkinCase( const CSkinCase& skinCase, CConversionReport& report )
{GUCEF_TRACE;

    MakeWorkFolder( skinCase.folder );
    CAssetScene scene;
    CAssetMaterial material;
    material.name = "Skin";
    material.metallicFactor = 0.0f;
    material.roughnessFactor = 0.8f;
    if ( skinCase.isMasked )
    {
        CORE::CreateDirs( WorkDiskPath( skinCase.folder + "/src" ) );
        IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 16, 16, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* texels = static_cast< UInt8* >( picture->GetDataPtr() );
        for ( UInt32 i=0; i<16*16; ++i )
        {
            texels[ i * 4 ] = texels[ i * 4 + 1 ] = texels[ i * 4 + 2 ] = 255;
            texels[ i * 4 + 3 ] = 0 == ( ( i / 4 ) % 4 + ( i / 64 ) ) % 2 ? 255 : 0;
        }
        if ( !CTextureBaker::SavePng( "work/" + skinCase.folder + "/src/cut.png", *picture ) )
            return false;
        CAssetTexture texture;
        texture.name = "cut";
        texture.sources.push_back( "work/" + skinCase.folder + "/src/cut.png" );
        texture.bakedPath = texture.sources[ 0 ];
        scene.textures.push_back( texture );
        material.baseColorTexture.textureIndex = 0;
        material.alphaMode = ALPHAMODE_MASK;
        material.alphaCutoff = 0.5f;
        material.doubleSided = true;
    }
    scene.materials.push_back( material );
    if ( 0.0f != skinCase.graphOffset )
    {
        CAssetMaterialGraph graph;
        graph.name = "Raise";
        graph.source = "unreal";
        const Float32 offset[ 3 ] = { 0.0f, skinCase.graphOffset, 0.0f };
        graph.AddParameter( "offset", "float3", offset, 3 );
        graph.outputs[ "worldPositionOffset" ] = graph.AddParameterNode( "offset" );
        scene.SetMaterialGraph( 0, graph );
    }

    UInt32 columns = 1;
    while ( columns * columns < skinCase.bones )
        ++columns;
    const UInt32 rows = ( skinCase.bones + columns - 1 ) / columns;
    const UInt32 root = scene.AddNode( "Root" );
    CAssetSkin skin;
    skin.name = "Rig";
    skin.skeletonRoot = (Int32) root;
    for ( UInt32 b=0; b<skinCase.bones; ++b )
    {
        const Float32 position[ 2 ] = { 3.0f * ( b % columns ) / columns - 1.5f, 3.0f * ( b / columns ) / columns - 1.5f };
        const UInt32 joint = scene.AddNode( "J" + CORE::UInt32ToString( b ), (Int32) root );
        scene.nodes[ joint ].transform.position = MATH::TFloat32Transform3D::TPositionVector( position[ 0 ], position[ 1 ], 0.0f );
        skin.joints.push_back( joint );
        MATH::TFloat32Matrix4D inverse;
        inverse.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -position[ 0 ], -position[ 1 ], 0.0f ) );
        skin.inverseBindMatrices.push_back( inverse );
    }
    scene.skins.push_back( skin );

    CAssetSubMesh grid;
    grid.materialIndex = 0;
    grid.influencesPerVertex = skinCase.influences;
    MakeGrid( grid );
    for ( UInt32 v=0; v<grid.GetVertexCount(); ++v )
    {
        const UInt32 x = v % GridSide, y = v / GridSide;
        const UInt32 patch = std::min( ( y * rows / GridSide ) * columns + x * columns / GridSide, skinCase.bones - 1 );
        for ( UInt32 k=0; k<skinCase.influences; ++k )
        {
            grid.joints.push_back( ( patch + k ) % skinCase.bones );
            grid.weights.push_back( 1.0f / ( 1.0f + k + 0.3f * ( v % 3 ) ) );
        }
    }
    if ( skinCase.withMorph )
    {
        CAssetMorphTarget target;
        target.name = "Bump";
        for ( UInt32 v=0; v<grid.GetVertexCount(); ++v )
        {
            const Float32 inside = std::max( 0.0f, 1.0f - ( grid.positions[ v * 3 ] * grid.positions[ v * 3 ] + grid.positions[ v * 3 + 1 ] * grid.positions[ v * 3 + 1 ] ) );
            const Float32 delta[ 3 ] = { 0.0f, 0.0f, 0.6f * inside };
            target.positionDeltas.insert( target.positionDeltas.end(), delta, delta + 3 );
        }
        grid.morphTargets.push_back( target );
    }
    AddMesh( scene, "SkinMesh", grid, 0 );
    if ( 0.0f != skinCase.graphOffset )
    {
        // the material without the graph, for the skinning by the CPU
        material.name = "Plain";
        CAssetSubMesh plain;
        MakeGrid( plain );
        plain.materialIndex = (Int32) scene.materials.size();
        scene.materials.push_back( material );
        AddMesh( scene, "PlainMesh", plain, -1 );
    }
    return CookScene( scene, skinCase.folder, skinCase.profile, report );
}

/*-------------------------------------------------------------------------*/

void
AddRenderPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", false );
}

/*-------------------------------------------------------------------------*/

/** Ogre with the OpenGL 3+ or the OpenGL ES render system, a hidden window and the shader generator, and the work folder of the cooks mounted again */
bool
SetUpRendering( void )
{GUCEF_TRACE;

    // by its global: GUCEFPlugin_Load is a C function that every plugin has, the one of the linked cooker can be the one that is found
    if ( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::Instance() )
        return false;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    // the runtime reads the documents beside the cooked files (impostors, material graphs) with their codec
    const char* const plugins[ 3 ] = { "dstorepluginJSONPARSER", "codecspluginZLIB", "imgpluginFreeImage" };
    for ( UInt32 i=0; i<3; ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !pluginControl.AddPluginFromDir( path + "_d", RenderPluginGroup, true ) && !pluginControl.AddPluginFromDir( path, RenderPluginGroup, true ) )
            return false;
    }
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", RenderPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    // GUCEF_TEST_OGRE_GLES2=1 draws with OpenGL ES, for which the plugin has to be with the others
    const bool isGles2 = "1" == CORE::GetEnv( "GUCEF_TEST_OGRE_GLES2" );
    AddRenderPluginEntry( *group, isGles2 ? "OgreRenderSystem_GLES2" : "OgreRenderSystem_GL3Plus" );
    AddRenderPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddRenderPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    AddRenderPluginEntry( *group, "OgrePlugin_DotScene" );
    AddRenderPluginEntry( *group, "OgrePlugin_ParticleFX" );
    AddRenderPluginEntry( *group, "OgrePlugin_GucefParticleFX" );
    if ( !pluginControl.LoadConfig( config ) )
        return false;

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( isGles2 ? "OpenGL ES 2.x Rendering Subsystem" : "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "assetcookerOGRE_TestApp", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;
    const CORE::CString root = WorkDiskPath( CORE::CString::Empty );
    return VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( RenderWorkArchive, root, VFS::CVFS::FileSystemArchiveTypeName, "work", false, false, root );
}

/*-------------------------------------------------------------------------*/

void
TearDownRendering( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() )
        DropOgreGroup( RenderGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( RenderWorkArchive );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RenderPluginGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

/** One cooked mesh seen from the front */
void
DrawCooked( const CShow& show, CPicture& picture )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.1f, 0.1f, 0.1f, 1 ) );
    if ( show.castShadow )
    {
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_MODULATIVE );
        sceneManager->setShadowTextureSettings( ViewSize, 1, Ogre::PF_BYTE_RGBA );
        sceneManager->setShadowFarDistance( 12.0f );
        // the grid has no back faces for the shadow texture
        sceneManager->setShadowCasterRenderBackFaces( false );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 20.0f );
    }
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, show.distance ) )->attachObject( camera );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 1.0f, 1.0f, 1.0f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    light->setPowerScale( 2.5f );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.5f, -0.2f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    Ogre::Entity* entity = sceneManager->createEntity( "entity", show.mesh.C_String(), RenderGroup );
    picture.subMeshCount = (UInt32) entity->getNumSubEntities();
    if ( !show.material.IsNULLOrEmpty() )
        entity->setMaterialName( show.material.C_String(), RenderGroup );
    entity->setCastShadows( show.castShadow );
    if ( show.isPosed && entity->hasSkeleton() )
    {
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        for ( unsigned short b=0; b<skeleton->getNumBones(); ++b )
        {
            Ogre::Bone* bone = skeleton->getBone( b );
            bone->setManuallyControlled( true );
            bone->rotate( Ogre::Quaternion( Ogre::Radian( 0.35f * sinf( 0.9f * b + 0.3f ) ), Ogre::Vector3( 0.3f, 0.4f, 1.0f ).normalisedCopy() ) );
            bone->translate( Ogre::Vector3( 0.06f * sinf( 1.3f * b ), 0.06f * cosf( 0.7f * b ), 0.1f * sinf( 0.4f * b ) ) );
        }
    }
    if ( show.isPosed && 0 < entity->getMesh()->getPoseCount() )
    {
        Ogre::AnimationState* state = entity->getAnimationState( "FullPose" );
        state->setEnabled( true );
        state->setLoop( false );
        state->setTimePosition( 0.0f );
    }
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0.2f, -0.15f + show.height, 0.1f ) )->attachObject( entity );

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "CookedRenderingView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET, GUCEF_NULL, false, show.samples );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0.3f, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        target->update();
    }
    picture.pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &picture.pixels[ 0 ] ) );
    if ( show.castShadow )
    {
        picture.shadow.assign( (size_t) ViewSize * ViewSize * 4, 0 );
        sceneManager->getShadowTexture( 0 )->getBuffer()->blitToMemory( Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &picture.shadow[ 0 ] ) );
    }
    Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MSN_SHADERGEN );
    picture.isHardwareSkinned = entity->isHardwareAnimationEnabled();
    Ogre::MaterialManager::getSingleton().setActiveScheme( Ogre::MaterialManager::DEFAULT_SCHEME_NAME );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

const UInt32 FieldSide = 4;

/** A field of 4 x 4 tiles below two nested nodes, every tile with its own place, turn and size: without instance batches ("fieldentities") and with ("fieldbatches") */
bool
CookFieldShow( void )
{GUCEF_TRACE;

    for ( UInt32 pass=0; pass<2; ++pass )
    {
        const CORE::CString folder( 0 == pass ? "fieldentities" : "fieldbatches" );
        MakeWorkFolder( folder );
        CAssetScene scene;
        CAssetMaterial material;
        material.name = "Tile";
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 1.0f;
        material.baseColorFactor[ 1 ] = 0.4f;
        scene.materials.push_back( material );
        CAssetSubMesh grid;
        grid.materialIndex = 0;
        MakeGrid( grid );
        CAssetMesh tile;
        tile.name = "Tile";
        tile.subMeshes.push_back( grid );
        scene.meshes.push_back( tile );
        const UInt32 root = scene.AddNode( "Field" );
        const UInt32 rows = scene.AddNode( "Rows", (Int32) root );
        scene.rootNodes.push_back( root );
        scene.nodes[ root ].transform.position = MATH::TFloat32Vector3D( 0.3f, 0.0f, 0.0f );
        scene.nodes[ rows ].transform.scale = MATH::TFloat32Vector3D( 0.5f, 0.5f, 0.5f );
        for ( UInt32 i=0; i<FieldSide * FieldSide; ++i )
        {
            const UInt32 node = scene.AddNode( "Tile" + CORE::UInt32ToString( i ), (Int32) rows );
            scene.nodes[ node ].mesh = 0;
            const Float32 size = 0.2f + 0.01f * i, turn = 0.15f * i;
            scene.nodes[ node ].transform.position = MATH::TFloat32Vector3D( ( i % FieldSide ) * 1.4f - 2.6f, ( i / FieldSide ) * 1.4f - 2.1f, 0.1f * ( i % 3 ) );
            scene.nodes[ node ].transform.scale = MATH::TFloat32Vector3D( size, size, size );
            scene.nodes[ node ].transform.rotation.z = sinf( 0.5f * turn );
            scene.nodes[ node ].transform.rotation.w = cosf( 0.5f * turn );
        }
        CCookSettings settings;
        settings.settings.SetAttribute( "staticInstanceMinimum", 0 == pass ? 0 : 8 );
        CCookSettings::SAsset asset;
        CConversionReport report;
        if ( !MakeIntermediate( scene, folder, "Props/Field.fbx", asset ) )
            return false;
        settings.assets.push_back( asset );
        if ( !CookIntermediate( folder, settings, report ) || report.HasFailures() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Draws a cooked field, with a light and the camera in front of it; 'isInstanced': whether its batches may be drawn as instances */
bool
DrawField( const CORE::CString& folder, bool isInstanced, TPixelVector& pixels, UInt32& instances, UInt32& objects, UInt32& entities )
{GUCEF_TRACE;

    if ( !UseOgreGroup( RenderGroup, GetProfileDir( folder ) ) )
        return false;
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    sceneManager->setAmbientLight( Ogre::ColourValue( 0.1f, 0.1f, 0.1f, 1 ) );
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.5f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, 4 ) )->attachObject( camera );
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setSpecularColour( Ogre::ColourValue::Black );
    light->setPowerScale( 2.5f );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.5f, -0.2f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::String previous = groups.getWorldResourceGroupName();
    groups.setWorldResourceGroupName( RenderGroup );
    Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
    Ogre::DataStreamPtr stream = groups.openResource( "pack/Props/Field/Field.scene", RenderGroup );
    Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( root ) );
    groups.setWorldResourceGroupName( previous );
    root->_update( true, false );
    CORE::CString problem;
    {
        PLUGINGLUE::OGRE::CInstanceBatchBuilder builder;
        builder.SetInstancingWanted( isInstanced );
        builder.BuildFromSceneNodes( *sceneManager, *root, RenderGroup, problem );
        instances = builder.GetInstanceCount();
        objects = builder.GetObjectCount();
        entities = (UInt32) sceneManager->getMovableObjects( "Entity" ).size();

        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "CookedField", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
        target->setAutoUpdated( false );
        Ogre::Viewport* viewport = target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0.3f, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            target->update();
        }
        pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
        target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
        target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( texture );
        builder.Clear();
        if ( 0 != builder.GetPlacedEntityCount() )
            problem = "entities are left";
    }
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    if ( !problem.IsNULLOrEmpty() )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << folder << ": " << problem );
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const char* const TreeNames[ 2 ] = { "treeball", "treecone" };
const UInt32 TreeView = 1080;               /**< the height of the picture, on which the distances of the levels rest */
const Float32 TreeStep = 0.004f;            /**< the part by which the distance grows from one picture to the next */

/** A tree of cards in a ball and one in a cone, cooked with its cluster cards and impostor */
bool
CookTreeShow( void )
{GUCEF_TRACE;

    // the mipmaps of the encoders keep the cover of leaves
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[ 2 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC" };
    for ( UInt32 i=0; i<2; ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !CTextureEncoder::IsAvailable( 0 == i ? "BC1" : "BC7" ) && !pluginControl.AddPluginFromDir( path + "_d", CompressorPluginGroup, true ) && !pluginControl.AddPluginFromDir( path, CompressorPluginGroup, true ) )
            return false;
    }
    for ( UInt32 kind=0; kind<2; ++kind )
    {
        const CORE::CString folder( TreeNames[ kind ] );
        MakeWorkFolder( folder );
        const CORE::CString leaves = "work/" + folder + "/src/leaves.png";
        CORE::CreateDirs( WorkDiskPath( folder + "/src" ) );
        if ( !SaveTestLeaves( leaves ) )
            return false;
        CAssetScene scene;
        MakeTestTree( scene, leaves, 0 == kind ? 900 : 600, 1 == kind );
        CConversionReport report;
        if ( 1 != CFoliageLevelsPostProcessor::AddLevels( scene, CFoliageLevelSettings(), "work/" + folder + "/inter", "tree", report ) )
            return false;
        CCookSettings settings;
        settings.lodPolicy = "source";
        CCookSettings::SAsset asset;
        if ( !MakeIntermediate( scene, folder, "Props/Tree.fbx", asset ) )
            return false;
        settings.assets.push_back( asset );
        if ( !CookIntermediate( folder, settings, report ) || report.HasFailures() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< Float32 > TDifferenceVector;

/** A cooked tree that a camera looks down at, from a distance that grows */
class CTreeStage
{
    public:

    PLUGINGLUE::OGRE::CInstanceBatchBuilder builder;
    Ogre::SceneManager* sceneManager;
    Ogre::SceneNode* root;
    Ogre::Camera* camera;
    Ogre::Camera* levelCamera;
    Ogre::RenderTarget* target;

    CTreeStage( void );

    ~CTreeStage();

    bool Load( const CORE::CString& folder );

    static void Place( Ogre::Camera& camera, Float32 distance );

    void Draw( TPixelVector& pixels );

    /** The mean difference from every picture to the next one from 25 to 200 metres. 'level': the level that is shown at all distances, -1: the one of the distance */
    void Zoom( Int32 level, const CORE::CString& pictures, TDifferenceVector& differences );

    /** The object that draws the tree */
    PLUGINGLUE::OGRE::CInstancedCellRenderable* GetTree( void );

    private:

    CTreeStage( const CTreeStage& src );              /**< not implemented */
    CTreeStage& operator=( const CTreeStage& src );   /**< not implemented */

    Ogre::TexturePtr m_texture;
};

/*-------------------------------------------------------------------------*/

CTreeStage::CTreeStage( void )
    : builder()
    , sceneManager( Ogre::Root::getSingleton().createSceneManager() )
    , root( GUCEF_NULL )
    , camera( GUCEF_NULL )
    , levelCamera( GUCEF_NULL )
    , target( GUCEF_NULL )
    , m_texture()
{GUCEF_TRACE;

    sceneManager->setAmbientLight( Ogre::ColourValue( 0.4f, 0.45f, 0.5f, 1 ) );
    root = sceneManager->getRootSceneNode()->createChildSceneNode();
    for ( UInt32 c=0; c<2; ++c )
    {
        Ogre::Camera* made = sceneManager->createCamera( 0 == c ? "camera" : "levelCamera" );
        made->setNearClipDistance( 1.0f );
        made->setFarClipDistance( 3000.0f );
        made->setAspectRatio( 1.0f );
        made->setFOVy( Ogre::Degree( 40.0f ) );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( made );
        ( 0 == c ? camera : levelCamera ) = made;
    }
    Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setSpecularColour( Ogre::ColourValue::Black );
    light->setPowerScale( 2.5f );
    Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.5f, -0.75f, -0.42f ).normalisedCopy(), Ogre::Node::TS_WORLD );
    m_texture = Ogre::TextureManager::getSingleton().createManual( "CookedTree", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, TreeView, TreeView, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET, GUCEF_NULL, false, 4 );
    target = m_texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0.35f, 0.4f, 0.25f, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
}

/*-------------------------------------------------------------------------*/

CTreeStage::~CTreeStage()
{GUCEF_TRACE;

    builder.Clear();
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( m_texture );
    m_texture.reset();
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
}

/*-------------------------------------------------------------------------*/

bool
CTreeStage::Load( const CORE::CString& folder )
{GUCEF_TRACE;

    if ( !UseOgreGroup( RenderGroup, GetProfileDir( folder ) ) )
        return false;
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::String previous = groups.getWorldResourceGroupName();
    groups.setWorldResourceGroupName( RenderGroup );
    Ogre::DataStreamPtr stream = groups.openResource( "pack/Props/Tree/Tree.scene", RenderGroup );
    Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( root ) );
    groups.setWorldResourceGroupName( previous );
    root->_update( true, false );
    CORE::CString problem;
    builder.BuildFromSceneNodes( *sceneManager, *root, RenderGroup, problem );
    if ( !problem.IsNULLOrEmpty() )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << folder << ": " << problem );
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CTreeStage::Place( Ogre::Camera& camera, Float32 distance )
{GUCEF_TRACE;

    const Ogre::Vector3 centre( 0.0f, 3.5f, 0.0f );
    const Ogre::Vector3 away( sinf( 0.4f ) * 0.5736f, 0.8192f, cosf( 0.4f ) * 0.5736f );
    camera.getParentSceneNode()->setPosition( centre + away * distance );
    camera.getParentSceneNode()->lookAt( centre, Ogre::Node::TS_WORLD );
    camera.getParentSceneNode()->_update( true, false );
}

/*-------------------------------------------------------------------------*/

void
CTreeStage::Draw( TPixelVector& pixels )
{GUCEF_TRACE;

    Ogre::Root::getSingleton()._fireFrameStarted();
    target->update();
    pixels.resize( (size_t) TreeView * TreeView * 4 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, TreeView, TreeView ), Ogre::PixelBox( TreeView, TreeView, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
}

/*-------------------------------------------------------------------------*/

void
SaveTreePicture( const CORE::CString& name, const TPixelVector& pixels, UInt32 side )
{GUCEF_TRACE;

    CORE::CString path = CORE::GetEnv( "GUCEF_TEST_PICTURES" );
    if ( path.IsNULLOrEmpty() )
        return;
    CORE::AppendToPath( path, name + ".ppm" );
    CORE::CFileAccess file( path, "wb" );
    const CORE::CString header = "P6 " + CORE::ToString( side ) + " " + CORE::ToString( side ) + " 255\n";
    file.Write( header.C_String(), header.ByteSize() - 1, 1 );
    TPixelVector rows;
    const UInt32 first = ( TreeView - side ) / 2;
    for ( UInt32 y=0; y<side; ++y )
        for ( UInt32 x=0; x<side; ++x )
            for ( UInt32 c=0; c<3; ++c )
                rows.push_back( pixels[ ( (size_t) ( y + first ) * TreeView + x + first ) * 4 + c ] );
    file.Write( &rows[ 0 ], (UInt32) rows.size(), 1 );
}

/*-------------------------------------------------------------------------*/

void
CTreeStage::Zoom( Int32 level, const CORE::CString& pictures, TDifferenceVector& differences )
{GUCEF_TRACE;

    static const Float32 distanceOfLevel[ 3 ] = { 10.0f, 70.0f, 1000.0f };
    TPixelVector drawn[ 2 ];
    differences.clear();
    camera->setLodCamera( level < 0 ? GUCEF_NULL : levelCamera );
    if ( level >= 0 )
        Place( *levelCamera, distanceOfLevel[ level ] );
    UInt32 frame = 0;
    for ( Float32 distance=25.0f; distance<200.0f; distance*=1.0f+TreeStep, ++frame )
    {
        Place( *camera, distance );
        Draw( drawn[ frame & 1 ] );
        if ( 0 == frame % 8 )
            SaveTreePicture( pictures + "_" + CORE::ToString( 1000 + frame ) + "_" + CORE::ToString( (UInt32) ( distance + 0.5f ) ) + "m", drawn[ frame & 1 ], 320 );
        if ( 0 == frame )
            continue;
        Float64 sum = 0.0;
        for ( size_t i=0; i<drawn[ 0 ].size(); ++i )
            sum += abs( (int) drawn[ 0 ][ i ] - (int) drawn[ 1 ][ i ] );
        // as a part of the square around the tree
        const Float64 side = 4.0 / ( distance * tanf( 0.349066f ) ) * TreeView;
        differences.push_back( (Float32) ( sum / 3.0 / ( side * side ) ) );
    }
    camera->setLodCamera( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CInstancedCellRenderable*
CTreeStage::GetTree( void )
{GUCEF_TRACE;

    const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
    return 0 == builder.GetBuiltBatchCount() ? GUCEF_NULL : builder.GetBuiltObject( 0, 0, instances );
}

/*-------------------------------------------------------------------------*/

/** The largest factor by which a picture changes more than the pictures around it do with the more restless of the levels that the run shows there */
Float32
GetTreeExcess( const TDifferenceVector& run, const TDifferenceVector levels[ 3 ], Int32 only, Float32& worst )
{GUCEF_TRACE;

    static const size_t around = 10;
    Float32 excess = 0.0f, distance = 25.0f;
    for ( size_t i=0; i<run.size(); ++i, distance*=1.0f+TreeStep )
    {
        const size_t first = i > around ? i - around : 0, last = std::min( run.size(), i + around + 1 );
        Float32 most = 0.0f;
        for ( Int32 l=0; l<3; ++l )
        {
            // the ways of the levels: they meet between 40 and 52 metres and between 90 and 114
            const bool isShown = only >= 0 ? only == l : ( 0 == l ? distance < 52.0f : ( 1 == l ? distance > 40.0f && distance < 114.0f : distance > 90.0f ) );
            Float32 sum = 0.0f;
            for ( size_t k=first; k<last && isShown; ++k )
                sum += levels[ l ][ k ];
            most = std::max( most, sum / (Float32) ( last - first ) );
        }
        if ( run[ i ] > excess * most )
        {
            excess = run[ i ] / most;
            worst = distance;
        }
    }
    return excess;
}

/*-------------------------------------------------------------------------*/

void
TestTree( const CORE::CString& name )
{GUCEF_TRACE;

    CTreeStage stage;
    ASSERT_TRUE( stage.Load( name ) );
    PLUGINGLUE::OGRE::CInstancedCellRenderable* tree = stage.GetTree();
    ASSERT_TRUE( GUCEF_NULL != tree && 0 == stage.builder.GetPlacedEntityCount() );
    if ( GUCEF_NULL == tree )
        return;
    // the cards, the cluster cards and the impostor; the cluster cards cast the shadows
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "cooked tree " << name << ": " << tree->GetLodCount() << " levels, shadow level " << tree->GetShadowLevel() );
    ASSERT_TRUE( 3 == tree->GetLodCount() && 1 == tree->GetShadowLevel() && tree->GetSway() > 0.0f );

    TPixelVector pixels;
    CTreeStage::Place( *stage.camera, 25.0f );
    stage.Draw( pixels );
    TDifferenceVector levels[ 3 ], fade, hard;
    stage.Zoom( -1, name + "_ogre_zoom", fade );
    for ( Int32 l=0; l<3; ++l )
        stage.Zoom( l, name + "_ogre_level" + CORE::ToString( l ), levels[ l ] );
    tree->SetLodDitherBand( 0.0f );
    stage.Zoom( -1, name + "_ogre_hard", hard );
    tree->SetLodDitherBand( PLUGINGLUE::OGRE::CInstancedCellRenderable::DefaultLevelMeshDitherBand );
    Float32 worst[ 2 ] = { 0.0f, 0.0f }, own = 0.0f, place = 0.0f;
    const Float32 faded = GetTreeExcess( fade, levels, -1, worst[ 0 ] );
    const Float32 switched = GetTreeExcess( hard, levels, -1, worst[ 1 ] );
    for ( Int32 l=0; l<3; ++l )
        own = std::max( own, GetTreeExcess( levels[ l ], levels, l, place ) );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "cooked tree " << name << ": a picture changes at most " << faded << " times as much as with one level (at " << worst[ 0 ] << " m), with levels that change at once "
               << switched << " times (at " << worst[ 1 ] << " m); with one level " << own );
    ASSERT_TRUE( faded < 1.3f * own );
    ASSERT_TRUE( switched > 3.0f * faded );
}

/*-------------------------------------------------------------------------*/

/** The shadow of the tree is the same whatever level the camera asks for, and four hundred trees are a few draw calls */
void
TestTreeShadowAndForest( const CORE::CString& name )
{GUCEF_TRACE;

    CTreeStage stage;
    stage.sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_MODULATIVE );
    stage.sceneManager->setShadowTextureSettings( 512, 1, Ogre::PF_BYTE_RGBA );
    stage.sceneManager->setShadowFarDistance( 60.0f );
    stage.sceneManager->setShadowDirectionalLightExtrusionDistance( 60.0f );
    ASSERT_TRUE( stage.Load( name ) );
    TPixelVector pixels, shadows[ 3 ];
    static const Float32 distances[ 3 ] = { 10.0f, 46.0f, 1000.0f };
    CTreeStage::Place( *stage.camera, 25.0f );
    stage.camera->setLodCamera( stage.levelCamera );
    UInt32 different = 0, covered = 0;
    for ( UInt32 d=0; d<3; ++d )
    {
        CTreeStage::Place( *stage.levelCamera, distances[ d ] );
        stage.Draw( pixels );
        stage.Draw( pixels );
        shadows[ d ].resize( 512 * 512 * 4 );
        stage.sceneManager->getShadowTexture( 0 )->getBuffer()->blitToMemory( Ogre::PixelBox( 512, 512, 1, Ogre::PF_BYTE_RGBA, &shadows[ d ][ 0 ] ) );
        for ( size_t i=0; i<shadows[ d ].size(); i+=4 )
        {
            covered += 0 == d && shadows[ 0 ][ i ] != shadows[ 0 ][ 0 ] ? 1 : 0;
            different += shadows[ d ][ i ] != shadows[ 0 ][ i ] ? 1 : 0;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "cooked tree " << name << ": the shadow covers " << covered << " texels, " << different << " differ with the level" );
    ASSERT_TRUE( covered > 100 && 0 == different );
    stage.camera->setLodCamera( GUCEF_NULL );
    stage.sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_NONE );

    // a wood of 20 by 20 trees, 9 metres apart
    Ogre::SceneNode* parent = GUCEF_NULL;
    const SFX::CInstanceBatchFile::SBatch* one = GUCEF_NULL;
    ASSERT_TRUE( stage.builder.GetBuiltBatch( 0, parent, one ) );
    SFX::CInstanceBatchFile::SBatch wood;
    wood.name = "wood";
    wood.mesh = one->mesh;
    for ( UInt32 i=0; i<400; ++i )
    {
        const Float32 position[ 3 ] = { ( i % 20 ) * 9.0f - 85.0f, 0.0f, ( i / 20 ) * 9.0f - 85.0f };
        const Float32 rotation[ 4 ] = { 0.0f, sinf( i * 0.7f ), 0.0f, cosf( i * 0.7f ) };
        const Float32 size = 0.9f + 0.02f * ( i % 11 );
        const Float32 scale[ 3 ] = { size, size, size };
        wood.AddInstance( position, rotation, scale );
    }
    SFX::CInstanceBatchFile::ComputeOriginAndBounds( wood );
    stage.builder.ReleaseBatch( 0 );
    CORE::CString problem;
    ASSERT_TRUE( stage.builder.Build( *stage.sceneManager, *stage.root, wood, RenderGroup, problem, true ) );
    CTreeStage::Place( *stage.camera, 110.0f );
    stage.Draw( pixels );
    stage.Draw( pixels );
    SaveTreePicture( name + "_ogre_wood", pixels, TreeView );
    const Ogre::RenderTarget::FrameStats& stats = stage.target->getStatistics();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "cooked tree " << name << ": 400 trees are " << stats.batchCount << " draw calls and " << stats.triangleCount << " triangles in " << stage.builder.GetObjectCount() << " cells" );
    ASSERT_TRUE( 0 == stage.builder.GetPlacedEntityCount() && stats.batchCount > 0 && stats.batchCount < 100 );
}

/*-------------------------------------------------------------------------*/

bool g_areTreesCooked = false;
bool g_isWholeCooked = false;

bool
CookWholeShow( void )
{GUCEF_TRACE;

    MakeWorkFolder( "whole" );
    const CORE::CString source = "work/whole/src/";
    if ( !WriteTestPng( source + "skin.png", 16, 16, 200, 150, 100, 255 ) || !WriteTestPng( source + "normal.png", 16, 16, 128, 128, 255, 255 ) ||
         !WriteTestPng( source + "sign.png", 16, 16, 20, 200, 40, 255 ) || !WriteTestPng( source + "light.png", 16, 16, 255, 255, 255, 255 ) )
        return false;
    CAssetScene scene;
    BuildWholeScene( scene, "work/whole/src" );
    CConversionReport report;
    return CookScene( scene, "whole", CCookProfile(), report );
}

/*-------------------------------------------------------------------------*/

template< typename Iterator >
UInt32
CountOf( Iterator i )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( ; i.hasMoreElements(); i.moveNext() )
        ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** What the managers of Ogre have */
CORE::CString
GetEngineCounts( void )
{GUCEF_TRACE;

    return CORE::ToString( CountOf( Ogre::MeshManager::getSingleton().getResourceIterator() ) ) + " meshes, " +
           CORE::ToString( CountOf( Ogre::SkeletonManager::getSingleton().getResourceIterator() ) ) + " skeletons, " +
           CORE::ToString( CountOf( Ogre::MaterialManager::getSingleton().getResourceIterator() ) ) + " materials, " +
           CORE::ToString( CountOf( Ogre::TextureManager::getSingleton().getResourceIterator() ) ) + " textures, " +
           CORE::ToString( CountOf( Ogre::CompositorManager::getSingleton().getResourceIterator() ) ) + " compositors, " +
           CORE::ToString( CountOf( Ogre::ParticleSystemManager::getSingleton().getTemplateIterator() ) ) + " particle templates, " +
           CORE::ToString( (UInt32) Ogre::Root::getSingleton().getSceneManagers().size() ) + " scene managers";
}

/*-------------------------------------------------------------------------*/

/** Loads the scene with everything, draws it with its look, lets its clocks run and takes it down again */
void
DrawWholeShow( TPixelVector& pixels )
{GUCEF_TRACE;

    ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( "whole" ) ) );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    camera->setNearClipDistance( 0.1f );
    camera->setFarClipDistance( 1000.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 2.0f * atanf( 0.5f ) ) );
    sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 0, 6 ) )->attachObject( camera );
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "CookedWhole", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::String previous = groups.getWorldResourceGroupName();
    groups.setWorldResourceGroupName( RenderGroup );
    Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
    const CORE::CString sceneName( "pack/Props/Show/Show.scene" );
    {
        PLUGINGLUE::OGRE::CSceneLoaderHooks hooks;
        PLUGINGLUE::OGRE::CDecalBuilder decals;
        hooks.SetViewport( viewport );
        ASSERT_TRUE( hooks.PrepareExpansion( *sceneManager, RenderGroup, sceneName ) );
        Ogre::DataStreamPtr stream = groups.openResource( sceneName.STL_String(), RenderGroup );
        Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( root ) );
        groups.setWorldResourceGroupName( previous );
        root->_update( true, false );
        hooks.ApplyScene( *sceneManager, *root, RenderGroup, sceneName );
        for ( size_t p=0; p<hooks.GetProblems().size(); ++p )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, the whole scene: " << hooks.GetProblems()[ p ] );
        ASSERT_TRUE( hooks.GetProblems().empty() );
        ASSERT_TRUE( GUCEF_NULL != hooks.GetLook() && hooks.GetLook()->IsCreated() && GUCEF_NULL != hooks.GetBakedLighting() && 1 == hooks.GetBakedBindingCount() && 1 == hooks.GetSequenceCount() );
        CORE::CString problem;
        ASSERT_TRUE( decals.BuildFromSceneNodes( sceneManager, root, RenderGroup, GUCEF_NULL, problem ) && 0 < decals.GetDecalObjectCount() );
        ASSERT_TRUE( 1 == sceneManager->getMovableObjects( "ParticleSystem" ).size() );
        for ( UInt32 frame=0; frame<3; ++frame )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            hooks.Update( *camera, 0.0f );
            target->update();
        }
        pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
        target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
        for ( UInt32 frame=0; frame<4; ++frame )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            hooks.Update( *camera, 0.25f );
            target->update();
        }
        decals.Clear();
        hooks.Clear();
    }
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    DropOgreGroup( RenderGroup );
}

/*-------------------------------------------------------------------------*/

/** The colour of a place of the plane z = -2.5, with the camera at ( 0, 0, 6 ) */
const UInt8*
GetPlace( const TPixelVector& pixels, Float32 x, Float32 y )
{GUCEF_TRACE;

    const Float32 half = 8.5f * 0.5f;
    const UInt32 column = (UInt32) ( ( 0.5f + 0.5f * x / half ) * (Float32) ViewSize );
    const UInt32 row = (UInt32) ( ( 0.5f - 0.5f * y / half ) * (Float32) ViewSize );
    return &pixels[ ( (size_t) row * ViewSize + column ) * 4 ];
}

/*-------------------------------------------------------------------------*/

/** Loads a cooked mesh and gives it the animation "FullPose", which holds every pose of the mesh at its full weight */
bool
LoadCookedMesh( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( name.C_String(), RenderGroup );
    if ( !mesh )
        return false;
    if ( 0 < mesh->getPoseCount() && !mesh->hasAnimation( "FullPose" ) )
    {
        Ogre::Animation* animation = mesh->createAnimation( "FullPose", 1.0f );
        for ( size_t p=0; p<mesh->getPoseCount(); ++p )
        {
            const unsigned short target = mesh->getPose( p )->getTarget();
            Ogre::VertexAnimationTrack* track = animation->hasVertexTrack( target ) ? animation->getVertexTrack( target ) : animation->createVertexTrack( target, Ogre::VAT_POSE );
            Ogre::VertexPoseKeyFrame* key = 0 < track->getNumKeyFrames() ? track->getVertexPoseKeyFrame( 0 ) : track->createVertexPoseKeyFrame( 0.0f );
            key->addPoseReference( (unsigned short) p, 1.0f );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether two pictures show the same thing: something is in view and at most 0.5 percent of it differs (edges of triangles) */
bool
IsSamePicture( const CORE::CString& what, const TPixelVector& a, const TPixelVector& b )
{GUCEF_TRACE;

    UInt32 different = 0, covered = 0;
    for ( size_t i=0; i+3<a.size() && a.size() == b.size(); i+=4 )
    {
        bool isDifferent = false, isCovered = false;
        for ( size_t c=0; c<3; ++c )
        {
            isDifferent = isDifferent || abs( (int) a[ i + c ] - (int) b[ i + c ] ) > 6;
            isCovered = isCovered || abs( (int) b[ i + c ] - (int) b[ c ] ) > 6;
        }
        different += isDifferent ? 1 : 0;
        covered += isCovered ? 1 : 0;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << what << ": " << covered << " pixels covered, " << different << " differ" );
    return 400 < covered && different * 200 <= covered;
}

/*-------------------------------------------------------------------------*/

/** Whether a shadow has the holes of the cut out texture, which covers half of the mesh, and lies within the shadow without holes */
bool
IsCutOutOf( const TPixelVector& cutOut, const TPixelVector& whole )
{GUCEF_TRACE;

    UInt32 covered = 0, outside = 0, coveredWhole = 0;
    for ( size_t i=0; i+3<cutOut.size() && cutOut.size() == whole.size(); i+=4 )
    {
        const bool isCovered = abs( (int) cutOut[ i ] - (int) whole[ 0 ] ) > 6;
        const bool isWhole = abs( (int) whole[ i ] - (int) whole[ 0 ] ) > 6;
        covered += isCovered ? 1 : 0;
        coveredWhole += isWhole ? 1 : 0;
        outside += isCovered && !isWhole ? 1 : 0;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, the shadow with holes: " << covered << " of " << coveredWhole << " texels, " << outside << " outside" );
    return 0 == outside && covered * 10 > coveredWhole * 3 && covered * 10 < coveredWhole * 7;
}

/*-------------------------------------------------------------------------*/

/** The cooked materials of a skinned mesh move its skinning to the GPU, with the picture (and the shadow) that the CPU makes with the plain material */
void
TestSkinCase( const CSkinCase& skinCase, UInt32 expectedSubMeshes )
{GUCEF_TRACE;

    const CORE::CString meshName = "pack/Props/Show/SkinMesh.mesh";
    ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( skinCase.folder, skinCase.profile.name ) ) );
    ASSERT_TRUE( LoadCookedMesh( meshName ) );
    CPicture software, hardware, unposed;
    CShow plain( meshName, 0.0f != skinCase.graphOffset ? "props_show_plain" : "props_show_skin" );
    plain.castShadow = true;
    // the programs move the vertices as the graph says, the CPU has the whole mesh moved
    plain.height = skinCase.graphOffset;
    DrawCooked( plain, software );
    plain.isPosed = false;
    DrawCooked( plain, unposed );
    CShow cooked( meshName );
    cooked.castShadow = true;
    DrawCooked( cooked, hardware );
    ASSERT_FALSE( software.isHardwareSkinned );
    ASSERT_TRUE( hardware.isHardwareSkinned );
    ASSERT_TRUE( 0 == expectedSubMeshes ? 1 < hardware.subMeshCount : expectedSubMeshes == hardware.subMeshCount );
    ASSERT_TRUE( IsSamePicture( skinCase.folder + ", GPU against CPU", hardware.pixels, software.pixels ) );
    ASSERT_FALSE( IsSamePicture( skinCase.folder + ", the pose against the binding pose", software.pixels, unposed.pixels ) );
    ASSERT_TRUE( IsSamePicture( skinCase.folder + ", the shadow, GPU against CPU", hardware.shadow, software.shadow ) );
    ASSERT_FALSE( IsSamePicture( skinCase.folder + ", the shadow of the pose against that of the binding pose", software.shadow, unposed.shadow ) );
}

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CSkinCase > TSkinCaseVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

/** The skinned assets with the number of sub meshes that the bone limit of their profile makes of the one sub mesh of the source (0: more than one) */
void
GetSkinCases( TSkinCaseVector& cases, TUInt32Vector& subMeshes )
{GUCEF_TRACE;

    cases.push_back( CSkinCase( "renderskin", 24, 4 ) );
    subMeshes.push_back( 1 );

    // one bone more than the desktop profile gives a sub mesh, the most bones of a sub mesh, and more than those
    cases.push_back( CSkinCase( "renderskin71", 71, 4 ) );
    subMeshes.push_back( 0 );
    CSkinCase most( "renderskin256", 256, 1 );
    most.profile.maxBonesPerSubMesh = CCookProfile::MaxBonesPerSubMesh;
    cases.push_back( most );
    subMeshes.push_back( 1 );
    CSkinCase more( "renderskin257", 257, 2 );
    more.profile.maxBonesPerSubMesh = CCookProfile::MaxBonesPerSubMesh;
    cases.push_back( more );
    subMeshes.push_back( 0 );

    CSkinCase morph( "renderskinmorph", 24, 3 );
    morph.withMorph = true;
    cases.push_back( morph );
    subMeshes.push_back( 1 );

    // a cut out material that shows both sides has a shadow caster of its own
    CSkinCase masked( "renderskinmasked", 24, 4 );
    masked.isMasked = true;
    cases.push_back( masked );
    subMeshes.push_back( 1 );

    // a material graph that moves the vertices: the shadow caster has the graph and the skinning
    CSkinCase graph( "renderskingraph", 24, 4 );
    graph.graphOffset = 0.4f;
    cases.push_back( graph );
    subMeshes.push_back( 1 );

    // more influences than the profile keeps
    CSkinCase reduced( "renderskinreduced", 24, 8 );
    reduced.profile.maxInfluences = 4;
    cases.push_back( reduced );
    subMeshes.push_back( 1 );
}

/** A cook profile with the formats that Ogre has to load for its textures; PF_UNKNOWN for a picture */
class CTextureCase
{
    public:

    CORE::CString profile;
    CORE::CString extension;
    Ogre::Capabilities capability;
    Ogre::PixelFormat colour;
    Ogre::PixelFormat alpha;
    Ogre::PixelFormat normal;
    Ogre::PixelFormat mask;

    CTextureCase( const char* profileName, const char* fileExtension, Ogre::Capabilities needed, Ogre::PixelFormat colourFormat, Ogre::PixelFormat alphaFormat, Ogre::PixelFormat normalFormat, Ogre::PixelFormat maskFormat )
        : profile( profileName ), extension( fileExtension ), capability( needed ), colour( colourFormat ), alpha( alphaFormat ), normal( normalFormat ), mask( maskFormat )
    {GUCEF_TRACE;
    }
};

typedef GUCEF::vector< CTextureCase > TTextureCaseVector;

const char* const TextureFolder = "rendertextures";
const char* const PictureProfile = "pictures";

const char* const TextureMeshes[ 5 ] = { "Ramp", "Bumps", "Rough", "Cut", "Glass" };

/** The presets; the metal-roughness stage reads three channels, so its texture has the format of colour */
void
GetTextureCases( TTextureCaseVector& cases )
{GUCEF_TRACE;

    cases.push_back( CTextureCase( "desktop", ".dds", Ogre::RSC_TEXTURE_COMPRESSION_BC6H_BC7, Ogre::PF_BC7_UNORM, Ogre::PF_BC7_UNORM, Ogre::PF_BC5_UNORM, Ogre::PF_BC7_UNORM ) );
    cases.push_back( CTextureCase( "desktop-legacy", ".dds", Ogre::RSC_TEXTURE_COMPRESSION_DXT, Ogre::PF_DXT1, Ogre::PF_DXT5, Ogre::PF_BC5_UNORM, Ogre::PF_DXT1 ) );
    cases.push_back( CTextureCase( "web", ".dds", Ogre::RSC_TEXTURE_COMPRESSION_DXT, Ogre::PF_DXT1, Ogre::PF_DXT5, Ogre::PF_DXT5, Ogre::PF_DXT1 ) );
    cases.push_back( CTextureCase( "mobile-es3", ".ktx", Ogre::RSC_TEXTURE_COMPRESSION_ETC2, Ogre::PF_ETC2_RGB8, Ogre::PF_ETC2_RGBA8, Ogre::PF_ETC2_RGB8, Ogre::PF_ETC2_RGB8 ) );
    cases.push_back( CTextureCase( "mobile", ".ktx", Ogre::RSC_TEXTURE_COMPRESSION_ASTC, Ogre::PF_ASTC_RGBA_6X6_LDR, Ogre::PF_ASTC_RGBA_5X5_LDR, Ogre::PF_ASTC_RGBA_4X4_LDR, Ogre::PF_ASTC_RGBA_6X6_LDR ) );
}

/*-------------------------------------------------------------------------*/

/** The name of the cube texture: a DDS file has all faces, the faces of a KTX cube are files of their own */
CORE::CString
GetCubeName( const CTextureCase& textureCase )
{GUCEF_TRACE;

    return CORE::CString( ".dds" ) == textureCase.extension ? CORE::CString( "pack/Cube.cube.dds" ) : "pack/Cube" + textureCase.extension;
}

/*-------------------------------------------------------------------------*/

/** One of the test pictures, 256 x 256: 0 a ramp of tinted greys, 1 a normal map of round bumps, 2 roughness and metalness, 3 a cut out, 4 a fading opacity */
bool
WriteTexturePicture( UInt32 kind, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const UInt32 side = 256;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<side; ++y )
    {
        for ( UInt32 x=0; x<side; ++x, texel += 4 )
        {
            texel[ 3 ] = 255;
            if ( 1 == kind )
            {
                const Float32 slope[ 2 ] = { 0.6f * sinf( x * 6.2832f / 64.0f ), 0.6f * sinf( y * 6.2832f / 64.0f ) };
                const Float32 z = sqrtf( 1.0f - slope[ 0 ] * slope[ 0 ] - slope[ 1 ] * slope[ 1 ] );
                texel[ 0 ] = (UInt8) ( 127.5f + 127.5f * slope[ 0 ] + 0.5f );
                texel[ 1 ] = (UInt8) ( 127.5f + 127.5f * slope[ 1 ] + 0.5f );
                texel[ 2 ] = (UInt8) ( 127.5f + 127.5f * z + 0.5f );
            }
            else
            if ( 2 == kind )
            {
                texel[ 0 ] = 255;
                texel[ 1 ] = (UInt8) ( 64 + x / 2 );
                texel[ 2 ] = (UInt8) ( y / 2 );
            }
            else
            {
                texel[ 0 ] = (UInt8) x;
                texel[ 1 ] = (UInt8) ( ( x * 7 ) / 8 );
                texel[ 2 ] = (UInt8) ( ( x + y ) / 2 );
                if ( 3 == kind )
                    texel[ 3 ] = ( ( x / 32 ) + ( y / 32 ) ) % 2 ? 255 : 0;
                if ( 4 == kind )
                    texel[ 3 ] = (UInt8) ( 32 + ( y * 3 ) / 4 );
            }
        }
    }
    return CTextureBaker::SavePng( vfsPath, *picture );
}

/*-------------------------------------------------------------------------*/

/** The light of the faces of the test cube, in the order of the profile of a cube: +X, -X, +Y, -Y, +Z, -Z */
const Float32 LightFaces[ 6 ][ 3 ] = { { 32.0f, 8.0f, 2.0f }, { 0.25f, 0.5f, 1.0f }, { 1.0f, 64.0f, 4.0f }, { 0.125f, 0.125f, 0.125f }, { 6.0f, 3.0f, 1.5f }, { 2.0f, 8.0f, 256.0f } };

/** Six Radiance pictures of 16 x 16 texels in the 'src' folder, one of each light */
bool
WriteLightFaces( const CORE::CString& folder, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    const CORE::CString header( "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y 16 +X 16\n" );
    for ( UInt32 f=0; f<6; ++f )
    {
        int exponent = 0;
        frexp( std::max( LightFaces[ f ][ 0 ], std::max( LightFaces[ f ][ 1 ], LightFaces[ f ][ 2 ] ) ), &exponent );
        GUCEF::vector< UInt8 > file( header.C_String(), header.C_String() + header.ByteSize() - 1 );
        for ( UInt32 t=0; t<16*16; ++t )
        {
            for ( UInt32 c=0; c<3; ++c )
                file.push_back( (UInt8) ldexp( LightFaces[ f ][ c ], 8 - exponent ) );
            file.push_back( (UInt8) ( exponent + 128 ) );
        }
        CORE::CDynamicBuffer bytes;
        bytes.CopyFrom( (UInt32) file.size(), &file[ 0 ] );
        files.push_back( folder + "/src/light" + CORE::ToString( f ) + ".hdr" );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( files.back(), bytes, 0, true ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the first texel or block of a level has the light, to within 1.6% */
bool
HasLight( const UInt8* data, bool isBlock, const Float32 light[ 3 ] )
{GUCEF_TRACE;

    Float32 texels[ 64 ];
    if ( isBlock )
        IMAGE::CBcBlockDecoder::DecodeBc6h( data, false, texels );
    else
    {
        UInt32 packed = 0;
        memcpy( &packed, data, sizeof( packed ) );
        MATH::UnpackR11G11B10Float< Float32 >( packed, texels );
    }
    for ( UInt32 c=0; c<3; ++c )
        if ( fabsf( texels[ c ] - light[ c ] ) > 0.016f * light[ c ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The cube of light and a reflection cube of an even light of 5, in the folder of a preset */
bool
CookLightCubes( const CORE::CString& folder, const CCookProfile& profile, CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString packFolder = "work/" + folder + "/out/" + profile.name + "/pack";
    CTextureCooker cooker( packFolder, "pack", "work/" + folder + "/inter", "work/" + folder + "/src", profile, "ogre" );
    CAssetTexture cube;
    cube.name = "Light";
    cube.shape = TEXTURESHAPE_CUBE;
    cube.usage = TEXTUREUSAGE_HDR;
    CORE::CString name;
    if ( !WriteLightFaces( "work/" + folder, cube.faceFiles ) || !cooker.Cook( cube, name, report ) || "pack/Light.cube.dds" != name )
        return false;

    IMAGE::CCubemapPrefilter::TLevelVector levels( 3 );
    for ( UInt32 l=0; l<3; ++l )
    {
        levels[ l ].size = 8 >> l;
        for ( UInt32 f=0; f<6; ++f )
            levels[ l ].faces[ f ].assign( (size_t) levels[ l ].size * levels[ l ].size * 4, 5.0f );
        for ( UInt32 f=0; f<6; ++f )
            for ( size_t t=3; t<levels[ l ].faces[ f ].size(); t+=4 )
                levels[ l ].faces[ f ][ t ] = 1.0f;
    }
    CORE::CDynamicBuffer bytes;
    UInt32 limited = 0;
    CORE::CString problem;
    return ASSETCOOKER::OGRECOMMON::CReflectionCubeCook::WriteDds( levels, profile, bytes, limited, problem ) && 0 == limited &&
           VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( packFolder + "/Reflection.dds", bytes, 0, true );
}

/*-------------------------------------------------------------------------*/

/** A grid per kind of texture, cooked with the pictures as they are and with every preset */
bool
CookTextureShow( void )
{GUCEF_TRACE;

    const CORE::CString folder( TextureFolder );
    MakeWorkFolder( folder );
    CORE::CreateDirs( WorkDiskPath( folder + "/src" ) );
    CAssetScene scene;
    CAssetSubMesh grid;
    MakeGrid( grid );
    for ( UInt32 i=0; i<5; ++i )
    {
        const CORE::CString name( TextureMeshes[ i ] );
        CAssetTexture texture;
        texture.name = name;
        texture.usage = 1 == i ? TEXTUREUSAGE_NORMAL : ( 2 == i ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_COLOUR );
        texture.sources.push_back( "work/" + folder + "/src/" + name + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        if ( !WriteTexturePicture( i, texture.bakedPath ) )
            return false;
        scene.textures.push_back( texture );
        CAssetMaterial material;
        material.name = name;
        material.metallicFactor = 2 == i ? 1.0f : 0.0f;
        material.roughnessFactor = 1.0f;
        CAssetTextureReference& reference = 1 == i ? material.normalTexture : ( 2 == i ? material.metallicRoughnessTexture : material.baseColorTexture );
        reference.textureIndex = (Int32) i;
        if ( 3 == i )
        {
            material.alphaMode = ALPHAMODE_MASK;
            material.alphaCutoff = 0.5f;
        }
        if ( 4 == i )
            material.alphaMode = ALPHAMODE_BLEND;
        scene.materials.push_back( material );
        grid.materialIndex = (Int32) i;
        AddMesh( scene, name + "Mesh", grid, -1 );
    }

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[ 4 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "imgcompresspluginETCPAK", "imgcompresspluginASTCENC" };
    bool isCooked = true;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( 0 == i && CTextureEncoder::IsAvailable( "BC1" ) )
            continue;       // loaded by the terrain tests
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        isCooked = ( pluginControl.AddPluginFromDir( path + "_d", CompressorPluginGroup, true ) || pluginControl.AddPluginFromDir( path, CompressorPluginGroup, true ) ) && isCooked;
    }

    TTextureCaseVector cases;
    GetTextureCases( cases );
    CCookSettings settings;
    // an impostor of every mesh, with four frames of 256 texels per side
    settings.lodPolicy = "auto";
    CORE::CDataNode* impostor = settings.lodSettings.AddChild( "impostor", GUCEF_DATATYPE_OBJECT );
    impostor->SetAttribute( "enabled", true );
    impostor->SetAttribute( "minRadius", 1.0f );
    impostor->SetAttribute( "framesPerSide", (UInt32) 2 );
    impostor->SetAttribute( "atlasSize", (UInt32) 512 );
    CCookSettings::SAsset asset;
    isCooked = isCooked && MakeIntermediate( scene, folder, "Props/Show.fbx", asset );
    settings.assets.push_back( asset );
    for ( size_t c=0; c<=cases.size() && isCooked; ++c )
    {
        settings.profile = CCookProfile( c < cases.size() ? cases[ c ].profile : CORE::CString( "desktop" ) );
        // the levels of detail are the same for all, the size of the textures as well: only their formats differ
        settings.profile.lodBias = 0.0f;
        settings.profile.minLod = 0;
        if ( c == cases.size() )
        {
            settings.profile.name = PictureProfile;
            settings.profile.alphaTextureFormat.Clear();
            for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
                settings.profile.textureFormats[ u ] = "png";
        }
        CConversionReport report;
        isCooked = CookIntermediate( folder, settings, report ) && !report.HasFailures();
        if ( c == cases.size() )
            continue;
        CTextureCooker cubeCooker( "work/" + folder + "/out/" + settings.profile.name + "/pack", "pack", "work/" + folder + "/inter", "work/" + folder + "/src", settings.profile, "ogre" );
        CAssetTexture cube;
        cube.name = "Cube";
        cube.shape = TEXTURESHAPE_CUBE;
        cube.usage = TEXTUREUSAGE_COLOUR;
        cube.faceFiles.assign( 6, "work/" + folder + "/src/Ramp.png" );
        CORE::CString cubeName;
        isCooked = CookLightCubes( folder, settings.profile, report ) && isCooked;
        isCooked = cubeCooker.Cook( cube, cubeName, report, CTextureCooker::READER_ALL_CHANNELS ) && GetCubeName( cases[ c ] ) == cubeName && isCooked;
    }
    pluginControl.UnloadPluginGroup( CompressorPluginGroup );
    return isCooked;
}

/*-------------------------------------------------------------------------*/

/** The texture of the cooked material of a mesh: that of a texture unit, or the one of the metal-roughness stage */
Ogre::TexturePtr
GetCookedTexture( const CORE::CString& meshName, bool& isGamma )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( meshName.C_String(), RenderGroup );
    if ( !mesh || 0 == mesh->getNumSubMeshes() )
        return Ogre::TexturePtr();
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( mesh->getSubMesh( 0 )->getMaterialName(), RenderGroup );
    if ( !material )
        return Ogre::TexturePtr();
    // the texture of the metal-roughness stage is only in the technique that the shader generator made
    for ( int pick=0; pick<2; ++pick )
    {
        for ( unsigned short i=0; i<material->getNumTechniques(); ++i )
        {
            Ogre::Technique* technique = material->getTechnique( i );
            if ( ( 0 == pick ) != ( technique->getSchemeName() == Ogre::MSN_SHADERGEN ) || 0 == technique->getNumPasses() || 0 == technique->getPass( 0 )->getNumTextureUnitStates() )
                continue;
            Ogre::TextureUnitState* unit = technique->getPass( 0 )->getTextureUnitState( 0 );
            isGamma = unit->isHardwareGammaEnabled();
            return unit->_getTexturePtr();
        }
    }
    return Ogre::TexturePtr();
}

/*-------------------------------------------------------------------------*/

/** Ogre loads a cube of light from its one file, and the texture on the GPU has the light of each face in every level */
void
TestLightCube( const CORE::CString& name, bool isBlock, UInt32 levels, const Float32 lights[ 6 ][ 3 ] )
{GUCEF_TRACE;

    Ogre::TexturePtr cube = Ogre::TextureManager::getSingleton().create( name.C_String(), RenderGroup );
    cube->setTextureType( Ogre::TEX_TYPE_CUBE_MAP );
    cube->load();
    const Ogre::PixelFormat format = isBlock ? Ogre::PF_BC6H_UF16 : Ogre::PF_R11G11B10_FLOAT;
    ASSERT_TRUE( cube->isLoaded() && format == cube->getFormat() && 6 == cube->getNumFaces() && levels == cube->getNumMipmaps() + 1 );
    // OpenGL ES has no function that reads a texture: Ogre draws it into 8 bits per channel there, which do not hold this light
    const bool isReadable = Ogre::Root::getSingleton().getRenderSystem()->getName().find( "OpenGL ES" ) == Ogre::String::npos;
    for ( UInt32 level=0; level<levels && isReadable && format == cube->getFormat(); ++level )
    {
        const UInt32 size = cube->getWidth() >> level;
        GUCEF::vector< UInt8 > data( Ogre::PixelUtil::getMemorySize( size, size, 1, format ) );
        for ( UInt32 f=0; f<6; ++f )
        {
            cube->getBuffer( f, level )->blitToMemory( Ogre::PixelBox( size, size, 1, format, &data[ 0 ] ) );
            ASSERT_TRUE( HasLight( &data[ 0 ], isBlock, lights[ f ] ) );
        }
    }
    Ogre::TextureManager::getSingleton().remove( cube );
}

/*-------------------------------------------------------------------------*/

/** Whether two pictures are alike but for the losses of a block compression: the mean difference of a channel where something is in view, and the share of strong ones */
bool
IsClosePicture( const CORE::CString& what, const TPixelVector& a, const TPixelVector& b )
{GUCEF_TRACE;

    UInt32 covered = 0, strong = 0;
    Float64 sum = 0.0;
    for ( size_t i=0; i+3<a.size() && a.size() == b.size(); i+=4 )
    {
        bool isCovered = false, isStrong = false;
        UInt32 difference = 0;
        for ( size_t c=0; c<3; ++c )
        {
            const int channel = abs( (int) a[ i + c ] - (int) b[ i + c ] );
            difference += (UInt32) channel;
            isStrong = isStrong || channel > 24;
            isCovered = isCovered || abs( (int) b[ i + c ] - (int) b[ c ] ) > 6;
        }
        if ( !isCovered )
            continue;
        ++covered;
        strong += isStrong ? 1 : 0;
        sum += difference / 3.0;
    }
    const Float64 mean = 0 < covered ? sum / covered : 255.0;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << what << ": " << covered << " pixels covered, mean difference " << mean << ", " << strong << " differ strongly" );
    return 5000 < covered && mean < 3.0 && strong * 50 <= covered;
}

/*-------------------------------------------------------------------------*/

/** The mean colour of what is not background, and how many pixels that is */
UInt32
GetMeanColour( const TPixelVector& pixels, Float32 mean[ 3 ] )
{GUCEF_TRACE;

    UInt32 covered = 0;
    mean[ 0 ] = mean[ 1 ] = mean[ 2 ] = 0.0f;
    for ( size_t i=0; i+3<pixels.size(); i+=4 )
    {
        if ( abs( (int) pixels[ i ] - (int) pixels[ 0 ] ) <= 6 && abs( (int) pixels[ i + 1 ] - (int) pixels[ 1 ] ) <= 6 && abs( (int) pixels[ i + 2 ] - (int) pixels[ 2 ] ) <= 6 )
            continue;
        ++covered;
        for ( UInt32 c=0; c<3; ++c )
            mean[ c ] += pixels[ i + c ];
    }
    for ( UInt32 c=0; c<3 && 0 < covered; ++c )
        mean[ c ] /= (Float32) covered;
    return covered;
}

/*-------------------------------------------------------------------------*/

/** The textures of a preset are loaded in their formats with their mipmaps and draw what the pictures draw */
void
TestTextureCase( const CTextureCase& textureCase, const GUCEF::vector< CPicture >& references )
{GUCEF_TRACE;

    ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TextureFolder, textureCase.profile ) ) );
    const Ogre::PixelFormat formats[ 5 ] = { textureCase.colour, textureCase.normal, textureCase.mask, textureCase.alpha, textureCase.alpha };
    for ( UInt32 i=0; i<5; ++i )
    {
        const CORE::CString what = textureCase.profile + " " + TextureMeshes[ i ];
        const CORE::CString meshName = CORE::CString( "pack/Props/Show/" ) + TextureMeshes[ i ] + "Mesh.mesh";
        ASSERT_TRUE( LoadCookedMesh( meshName ) );
        CPicture picture;
        DrawCooked( CShow( meshName ), picture );
        bool isGamma = false;
        Ogre::TexturePtr texture = GetCookedTexture( meshName, isGamma );
        ASSERT_TRUE( texture && texture->isLoaded() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << what << ": " << texture->getName() << " is " << Ogre::PixelUtil::getFormatName( texture->getFormat() ) << " with " << texture->getNumMipmaps() << " mipmaps" );
        ASSERT_TRUE( Ogre::StringUtil::endsWith( texture->getName(), textureCase.extension.C_String() ) );
        ASSERT_TRUE( formats[ i ] == texture->getFormat() );
        ASSERT_TRUE( 256 == texture->getWidth() && 256 == texture->getHeight() && 8 == texture->getNumMipmaps() );
        ASSERT_TRUE( ( 1 != i && 2 != i ) == isGamma && isGamma == texture->isHardwareGammaEnabled() );
        ASSERT_TRUE( IsClosePicture( what, picture.pixels, references[ i ].pixels ) );
    }

    // the impostor: both atlases with alpha, the levels end where a frame has 16 texels
    const CORE::CString impostorStem = CORE::CString( "pack/Props/Show/" ) + TextureMeshes[ 0 ] + "Mesh_impostor";
    ASSERT_TRUE( LoadCookedMesh( impostorStem + ".mesh" ) );
    CPicture nearPicture;
    DrawCooked( CShow( impostorStem + ".mesh" ), nearPicture );
    ASSERT_TRUE( IsClosePicture( textureCase.profile + " impostor", nearPicture.pixels, references[ 5 ].pixels ) );
    for ( UInt32 a=0; a<2; ++a )
    {
        Ogre::TexturePtr atlas = Ogre::TextureManager::getSingleton().getByName( ( impostorStem + ( 0 == a ? "_albedo" : "_normal" ) + textureCase.extension ).C_String(), RenderGroup );
        ASSERT_TRUE( atlas && atlas->isLoaded() && 512 == atlas->getWidth() && 4 == atlas->getNumMipmaps() );
        ASSERT_TRUE( Ogre::PixelUtil::isCompressed( atlas->getFormat() ) && ( 0 != a || Ogre::PixelUtil::hasAlpha( atlas->getFormat() ) ) );
    }

    // the one file or the six files of a cube texture
    Ogre::TexturePtr cube = Ogre::TextureManager::getSingleton().create( GetCubeName( textureCase ).C_String(), RenderGroup );
    cube->setTextureType( Ogre::TEX_TYPE_CUBE_MAP );
    cube->setHardwareGammaEnabled( true );
    cube->load();
    ASSERT_TRUE( cube->isLoaded() && Ogre::TEX_TYPE_CUBE_MAP == cube->getTextureType() && 6 == cube->getNumFaces() );
    ASSERT_TRUE( textureCase.colour == cube->getFormat() && 256 == cube->getWidth() && 8 == cube->getNumMipmaps() );
    Ogre::TextureManager::getSingleton().remove( cube );

    // light: blocks on a desktop and packed floats on a phone
    if ( "desktop" == textureCase.profile || "mobile" == textureCase.profile )
    {
        Float32 even[ 6 ][ 3 ];
        for ( UInt32 i=0; i<18; ++i )
            even[ i / 3 ][ i % 3 ] = 5.0f;
        TestLightCube( "pack/Light.cube.dds", "desktop" == textureCase.profile, 5, LightFaces );
        TestLightCube( "pack/Reflection.dds", "desktop" == textureCase.profile, 3, even );
    }
}

/*-------------------------------------------------------------------------*/

const char* const TermFolder = "renderterms";
const UInt32 TermCount = 12;
const UInt32 WhiteSpecularTerm = 10;
const UInt32 UnlitTerm = 6;
const char* const Terms[ TermCount ] = { "Turned", "RoughMoved", "NormalMoved", "NormalFlat", "OcclusionOff", "RoughSecondSet", "UnlitPicture", "VertexTint", "UnlitVertexTint", "HotPicture", "WhiteSpecular", "Coated" };

/** The mesh with the transform of a texture reference in its coordinates: scaled, turned and moved, in this order */
void
MoveCoordinates( CAssetSubMesh& subMesh, const CAssetTextureReference& reference )
{GUCEF_TRACE;

    const Float32 c = cosf( reference.rotation ), s = sinf( reference.rotation );
    for ( size_t i=0; i+1<subMesh.uvSets[ 0 ].size(); i+=2 )
    {
        const Float32 u = subMesh.uvSets[ 0 ][ i ] * reference.tiling[ 0 ], v = subMesh.uvSets[ 0 ][ i + 1 ] * reference.tiling[ 1 ];
        subMesh.uvSets[ 0 ][ i ] = c * u - s * v + reference.offset[ 0 ];
        subMesh.uvSets[ 0 ][ i + 1 ] = s * u + c * v + reference.offset[ 1 ];
    }
}

/*-------------------------------------------------------------------------*/

/** Pairs of meshes: one with a term in its material, one ("...Reference") that has the result of the term in its coordinates, its factors or its picture */
bool
CookTermShow( void )
{GUCEF_TRACE;

    const CORE::CString folder( TermFolder );
    MakeWorkFolder( folder );
    CORE::CreateDirs( WorkDiskPath( folder + "/src" ) );
    CAssetScene scene;
    const char* const pictures[ 5 ] = { "Ramp", "Bumps", "Rough", "White", "Dark" };
    for ( UInt32 i=0; i<5; ++i )
    {
        CAssetTexture texture;
        texture.name = pictures[ i ];
        texture.usage = 1 == i ? TEXTUREUSAGE_NORMAL : ( 2 == i ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_COLOUR );
        texture.sources.push_back( "work/" + folder + "/src/" + texture.name + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        if ( 4 == i ? !WriteTestPng( texture.bakedPath, 16, 16, 89, 64, 30, 255 ) :
             ( 3 == i ? !WriteTestPng( texture.bakedPath, 16, 16, 255, 255, 255, 255 ) : !WriteTexturePicture( i, texture.bakedPath ) ) )
            return false;
        scene.textures.push_back( texture );
    }

    CAssetTextureReference moved( 0 );
    moved.hasTransform = true;
    moved.tiling[ 0 ] = 2.0f; moved.tiling[ 1 ] = 1.5f;
    moved.offset[ 0 ] = 0.2f; moved.offset[ 1 ] = 0.35f;
    CAssetTextureReference turned( moved );
    turned.rotation = 0.6f;

    CAssetSubMesh grid;
    MakeGrid( grid );
    for ( UInt32 t=0; t<TermCount; ++t )
    {
        CAssetMaterial term, reference;
        term.metallicFactor = 0.0f;
        term.roughnessFactor = 1.0f;
        CAssetSubMesh termMesh( grid ), referenceMesh( grid );
        switch ( t )
        {
            case 0 :
            {
                reference = term;
                term.baseColorTexture = turned;
                reference.baseColorTexture.textureIndex = 0;
                MoveCoordinates( referenceMesh, turned );
                break;
            }
            case 1 :
            {
                term.metallicFactor = 1.0f;
                reference = term;
                term.metallicRoughnessTexture = turned;
                term.metallicRoughnessTexture.textureIndex = reference.metallicRoughnessTexture.textureIndex = 2;
                MoveCoordinates( referenceMesh, turned );
                break;
            }
            case 2 :
            {
                // without a turn: that would turn the tangents of the reference as well
                reference = term;
                term.normalTexture = moved;
                term.normalTexture.textureIndex = reference.normalTexture.textureIndex = 1;
                MoveCoordinates( referenceMesh, moved );
                break;
            }
            case 3 :
            {
                reference = term;
                term.normalTexture.textureIndex = 1;
                term.normalTexture.scale = 0.0f;
                break;
            }
            case 4 :
            {
                reference = term;
                term.occlusionTexture.textureIndex = 0;
                term.occlusionTexture.scale = 0.0f;
                break;
            }
            case 5 :
            {
                term.metallicFactor = 1.0f;
                reference = term;
                term.metallicRoughnessTexture = CAssetTextureReference( 2, 1 );
                reference.metallicRoughnessTexture.textureIndex = 2;
                MoveCoordinates( referenceMesh, turned );
                termMesh.uvSets[ 1 ] = referenceMesh.uvSets[ 0 ];
                break;
            }
            case 7 :
            case 8 :
            {
                // the colour of all vertices is a factor of the base colour, linear as the factor is
                term.unlit = 8 == t;
                reference = term;
                const Float32 colour[ 4 ] = { 0.6f, 0.2f, 1.0f, 1.0f };
                for ( UInt32 v=0; v<termMesh.GetVertexCount(); ++v )
                    termMesh.colours.insert( termMesh.colours.end(), colour, colour + 4 );
                termMesh.coloursAreBaseColour = true;
                for ( UInt32 c=0; c<3; ++c )
                    reference.baseColorFactor[ c ] = colour[ c ];
                break;
            }
            case 9 :
            {
                // light above 1: a dark picture times a large factor is the light that has the product as its colour
                term.baseColorFactor[ 0 ] = term.baseColorFactor[ 1 ] = term.baseColorFactor[ 2 ] = 0.05f;
                term.emissiveStrength = 4.0f;
                reference = term;
                term.emissiveTexture.textureIndex = 4;
                const UInt8 texel[ 3 ] = { 89, 64, 30 };
                for ( UInt32 c=0; c<3; ++c )
                {
                    term.emissiveFactor[ c ] = 0.5f + 0.25f * c;
                    reference.emissiveFactor[ c ] = term.emissiveFactor[ c ] * MATH::SrgbToLinear< Float32 >( texel[ c ] / 255.0f );
                }
                break;
            }
            case 10 :
            case 11 :
            {
                // a white picture of an extension that takes the material through a graph of its values: of the reflectance, whose default is what the plain material has, and of a clear coat
                term.baseColorTexture.textureIndex = 0;
                term.normalTexture.textureIndex = 1;
                reference = term;
                if ( 10 == t )
                    term.extensions.AddChild( "KHR_materials_specular", GUCEF_DATATYPE_OBJECT )->AddChild( "specularTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", (Int32) 3 );
                else
                {
                    for ( UInt32 side=0; side<2; ++side )
                    {
                        CORE::CDataNode* coat = ( 0 == side ? term : reference ).extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
                        coat->SetAttribute( "clearcoatFactor", 1.0f );
                        coat->SetAttribute( "clearcoatRoughnessFactor", 0.4f );
                        if ( 0 == side )
                            coat->AddChild( "clearcoatTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", (Int32) 3 );
                    }
                }
                break;
            }
            default :
            {
                // a white picture is no picture
                term.unlit = true;
                term.baseColorFactor[ 0 ] = 0.8f; term.baseColorFactor[ 1 ] = 0.4f; term.baseColorFactor[ 2 ] = 0.1f;
                reference = term;
                term.baseColorTexture.textureIndex = 3;
                break;
            }
        }
        for ( UInt32 side=0; side<2; ++side )
        {
            CAssetMaterial& material = 0 == side ? term : reference;
            CAssetSubMesh& subMesh = 0 == side ? termMesh : referenceMesh;
            material.name = CORE::CString( Terms[ t ] ) + ( 0 == side ? "" : "Reference" );
            subMesh.materialIndex = (Int32) scene.materials.size();
            scene.materials.push_back( material );
            AddMesh( scene, material.name + "Mesh", subMesh, -1 );
        }
    }
    CCookProfile profile( "desktop" );
    profile.lodBias = 0.0f;
    profile.minLod = 0;
    for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
        profile.textureFormats[ u ] = "png";
    CConversionReport report;
    return CookScene( scene, folder, profile, report );
}

/*-------------------------------------------------------------------------*/

const char* const MaskFolder = "rendermasks";

/** A grid without holes ("Whole"), with the holes of a texture ("Cut"), with vertices on its left that have no opacity ("Vertex"), and the particles of a system with a grey texture */
bool
CookMaskShow( void )
{GUCEF_TRACE;

    const CORE::CString folder( MaskFolder );
    MakeWorkFolder( folder );
    CORE::CreateDirs( WorkDiskPath( folder + "/src" ) );
    CAssetScene scene;
    const char* const pictures[ 2 ] = { "Cut", "Grey" };
    for ( UInt32 i=0; i<2; ++i )
    {
        CAssetTexture texture;
        texture.name = pictures[ i ];
        texture.sources.push_back( "work/" + folder + "/src/" + texture.name + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        if ( 0 == i ? !WriteTexturePicture( 3, texture.bakedPath ) : !WriteTestPng( texture.bakedPath, 16, 16, 128, 128, 128, 255 ) )
            return false;
        scene.textures.push_back( texture );
    }
    const char* const names[ 4 ] = { "Whole", "Cut", "Vertex", "Grey" };
    for ( UInt32 i=0; i<4; ++i )
    {
        CAssetMaterial material;
        material.name = names[ i ];
        material.metallicFactor = 0.0f;
        CAssetSubMesh grid;
        MakeGrid( grid );
        grid.materialIndex = (Int32) i;
        if ( 1 == i || 2 == i )
            material.alphaMode = ALPHAMODE_MASK;
        if ( 1 == i )
            material.baseColorTexture.textureIndex = 0;
        if ( 3 == i )
            material.baseColorTexture.textureIndex = 1;
        for ( UInt32 v=0; v<grid.GetVertexCount() && 2 <= i; ++v )
        {
            const Float32 opacity[ 4 ] = { 1.0f, 1.0f, 1.0f, grid.positions[ v * 3 ] < 0.0f ? 0.0f : 1.0f };
            const Float32 particle[ 4 ] = { 0.5f, 0.25f, 1.0f, 1.0f };
            grid.colours.insert( grid.colours.end(), 2 == i ? opacity : particle, ( 2 == i ? opacity : particle ) + 4 );
        }
        // the grid of the particle material has the colours that a billboard has: data for the material of its own
        grid.coloursAreBaseColour = 2 == i;
        scene.materials.push_back( material );
        AddMesh( scene, material.name, grid, -1 );
    }
    CAssetParticleSystem system;
    system.name = "Dust";
    system.renderer.material = 3;
    system.renderer.blendMode = PARTICLEBLEND_ALPHA;
    const Float32 colour[ 4 ] = { 0.5f, 0.25f, 1.0f, 1.0f };
    system.startColour = CAssetParticleGradient::Colour( colour );
    system.renderer.blendMode = PARTICLEBLEND_ADDITIVE;
    scene.particleSystems.push_back( system );
    scene.nodes[ scene.AddNode( "DustNode" ) ].particleSystem = 0;
    CCookProfile profile( "desktop" );
    profile.lodBias = 0.0f;
    profile.minLod = 0;
    for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
        profile.textureFormats[ u ] = "png";
    CConversionReport report;
    return CookScene( scene, folder, profile, report );
}

/*-------------------------------------------------------------------------*/

const char* const TierFolder = "rendertiers";

/** Cooks a rough material with a picture, alone ("Plain") and with all other textures ("Rich"), with the material tiers full and basic */
bool
CookTierShow( void )
{GUCEF_TRACE;

    const CORE::CString folder( TierFolder );
    MakeWorkFolder( folder );
    CORE::CreateDirs( WorkDiskPath( folder + "/src" ) );
    CAssetScene scene;
    const char* const pictures[ 3 ] = { "Ramp", "Bumps", "Rough" };
    for ( UInt32 i=0; i<3; ++i )
    {
        CAssetTexture texture;
        texture.name = pictures[ i ];
        texture.usage = 1 == i ? TEXTUREUSAGE_NORMAL : ( 2 == i ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_COLOUR );
        texture.sources.push_back( "work/" + folder + "/src/" + texture.name + ".png" );
        texture.bakedPath = texture.sources[ 0 ];
        if ( !WriteTexturePicture( i, texture.bakedPath ) )
            return false;
        scene.textures.push_back( texture );
    }
    CAssetSubMesh grid;
    MakeGrid( grid );
    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetMaterial material;
        material.name = 0 == m ? "Plain" : "Rich";
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 1.0f;
        material.baseColorFactor[ 0 ] = 0.7f;
        material.baseColorTexture.textureIndex = 0;
        if ( 1 == m )
        {
            material.normalTexture.textureIndex = 1;
            material.metallicRoughnessTexture.textureIndex = 2;
            material.occlusionTexture.textureIndex = 2;
            material.emissiveTexture.textureIndex = 0;
            material.emissiveFactor[ 0 ] = material.emissiveFactor[ 1 ] = material.emissiveFactor[ 2 ] = 1.0f;
        }
        grid.materialIndex = (Int32) scene.materials.size();
        scene.materials.push_back( material );
        AddMesh( scene, material.name + "Mesh", grid, -1 );
    }
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Show.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    for ( UInt32 t=0; t<2; ++t )
    {
        settings.profile = CCookProfile( "desktop" );
        settings.profile.name = 0 == t ? "full" : "basic";
        settings.profile.materialTier = 0 == t ? MATERIALTIER_FULL : MATERIALTIER_BASIC;
        for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
            settings.profile.textureFormats[ u ] = "png";
        CConversionReport report;
        if ( !CookIntermediate( folder, settings, report ) || report.HasFailures() ||
             ( 1 == t ) != ReportHas( report, REPORTITEM_APPROXIMATION, "the material tier basic has the base colour only" ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The pixels that are neither the background nor as strong as the mesh: edges that some of the samples cover */
UInt32
CountPartlyCovered( const TPixelVector& pixels, const TPixelVector& whole )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i+3<pixels.size() && pixels.size() == whole.size(); i+=4 )
    {
        // red is none in the background
        const int red = pixels[ i ], full = whole[ i ];
        count += full > 60 && red > full / 8 && red < full - full / 8 ? 1 : 0;
    }
    return count;
}

bool g_areTermsCooked = false;
bool g_areTiersCooked = false;
bool g_areMasksCooked = false;
bool g_isFieldCooked = false;
bool g_areTexturesCooked = false;
bool g_isStaticCooked = false;
GUCEF::vector< bool > g_areSkinCasesCooked;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookedRenderingCookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.CookedRendering" );

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: the meshes with vertex colours and morph normals are cooked" )
    try
    {
        g_isStaticCooked = CookStaticShow();
        ASSERT_TRUE( g_isStaticCooked );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: textures of every kind are cooked with every preset" )
    try
    {
        g_areTexturesCooked = CookTextureShow();
        ASSERT_TRUE( g_areTexturesCooked );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: a field of equal objects is cooked with and without instance batches" )
    try
    {
        g_isFieldCooked = CookFieldShow();
        ASSERT_TRUE( g_isFieldCooked );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: trees are cooked with cluster cards and an impostor" )
    try
    {
        g_areTreesCooked = CookTreeShow();
        ASSERT_TRUE( g_areTreesCooked );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: a scene with everything is cooked" )
    try
    {
        g_isWholeCooked = CookWholeShow();
        ASSERT_TRUE( g_isWholeCooked );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: materials with transforms, factors and strengths are cooked" )
    try
    {
        g_areTermsCooked = CookTermShow();
        ASSERT_TRUE( g_areTermsCooked );
        g_areTiersCooked = CookTierShow();
        ASSERT_TRUE( g_areTiersCooked );
        g_areMasksCooked = CookMaskShow();
        ASSERT_TRUE( g_areMasksCooked );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    TSkinCaseVector cases;
    TUInt32Vector subMeshes;
    GetSkinCases( cases, subMeshes );
    for ( size_t c=0; c<cases.size(); ++c )
    {
        g_areSkinCasesCooked.push_back( false );
        const CORE::CString title = "Cooked rendering: the skinned mesh " + cases[ c ].folder + " is cooked";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            CConversionReport report;
            g_areSkinCasesCooked[ c ] = CookSkinCase( cases[ c ], report );
            ASSERT_TRUE( g_areSkinCasesCooked[ c ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }
}

/*-------------------------------------------------------------------------*/

void
PerformCookedRenderingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.CookedRendering" );

    const CORE::CString noRender = GetNoRenderReason();
    if ( !noRender.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: the drawing tests need a render system" )
            GUCEF_TESTFW_SKIP( noRender.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    bool isReady = false;
    GUCEF_TESTFW_TESTCASE( "Cooked rendering: Ogre starts with the OpenGL 3+ render system" )
    try
    {
        isReady = SetUpRendering();
        ASSERT_TRUE( isReady );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( isReady && g_isStaticCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: the vertex colours multiply the base colour of the material when they belong to it, colours that are data do not" )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( "renderstatic" ) ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/Tinted.mesh" ) );
            CPicture picture;
            DrawCooked( CShow( "pack/Props/Show/Tinted.mesh" ), picture );
            const UInt8* left = &picture.pixels[ ( ViewSize / 2 * ViewSize + ViewSize / 4 + 10 ) * 4 ];
            const UInt8* right = &picture.pixels[ ( ViewSize / 2 * ViewSize + 3 * ViewSize / 4 ) * 4 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: red vertices are drawn as " << (UInt32) left[ 0 ] << " " << (UInt32) left[ 1 ] << " " << (UInt32) left[ 2 ]
                << ", green ones as " << (UInt32) right[ 0 ] << " " << (UInt32) right[ 1 ] << " " << (UInt32) right[ 2 ] << ", the base colour is yellow" );
            ASSERT_TRUE( 60 < left[ 0 ] && left[ 1 ] < left[ 0 ] / 4 && left[ 2 ] < left[ 0 ] / 4 );
            ASSERT_TRUE( 60 < right[ 1 ] && right[ 0 ] < right[ 1 ] / 4 && right[ 2 ] < right[ 1 ] / 4 );

            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/Data.mesh" ) && LoadCookedMesh( "pack/Props/Show/MorphReference.mesh" ) );
            CPicture data;
            DrawCooked( CShow( "pack/Props/Show/Data.mesh" ), data );
            left = &data.pixels[ ( ViewSize / 2 * ViewSize + ViewSize / 4 + 10 ) * 4 ];
            right = &data.pixels[ ( ViewSize / 2 * ViewSize + 3 * ViewSize / 4 ) * 4 ];
            ASSERT_TRUE( 60 < left[ 0 ] && abs( (int) left[ 0 ] - (int) left[ 1 ] ) < 4 && abs( (int) left[ 0 ] - (int) right[ 0 ] ) < 4 && abs( (int) left[ 1 ] - (int) right[ 1 ] ) < 4 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Cooked rendering: a morph target at full weight is lit with the normal of the source, the normal of the mesh plus the difference" )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( "renderstatic" ) ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/Morph.mesh" ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/MorphReference.mesh" ) );
            CPicture morphed, reference, rest;
            DrawCooked( CShow( "pack/Props/Show/Morph.mesh" ), morphed );
            DrawCooked( CShow( "pack/Props/Show/MorphReference.mesh" ), reference );
            CShow still( "pack/Props/Show/Morph.mesh" );
            still.isPosed = false;
            DrawCooked( still, rest );
            const size_t middle = ( ViewSize / 2 * ViewSize + ViewSize / 2 ) * 4;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: the red of the leaning normal is " << (UInt32) reference.pixels[ middle ] << ", of the morph target "
                << (UInt32) morphed.pixels[ middle ] << ", at rest " << (UInt32) rest.pixels[ middle ] );
            ASSERT_FALSE( IsSamePicture( "the leaning normal against the rest", reference.pixels, rest.pixels ) );
            ASSERT_TRUE( IsSamePicture( "the morph target against the leaning normal", morphed.pixels, reference.pixels ) );

            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/Overlap.mesh" ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/OverlapReference.mesh" ) );
            CPicture overlap, sum;
            DrawCooked( CShow( "pack/Props/Show/Overlap.mesh" ), overlap );
            DrawCooked( CShow( "pack/Props/Show/OverlapReference.mesh" ), sum );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: the red of the sum of three normal changes is " << (UInt32) sum.pixels[ middle ] << ", of three morph targets " << (UInt32) overlap.pixels[ middle ] );
            ASSERT_FALSE( IsSamePicture( "the sum of three normal changes against the rest", sum.pixels, rest.pixels ) );
            ASSERT_TRUE( IsSamePicture( "three morph targets against the sum of their normal changes", overlap.pixels, sum.pixels ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    CPicture bare;
    for ( UInt32 t=0; t<TermCount && isReady && g_areTermsCooked; ++t )
    {
        const CORE::CString title = CORE::CString( "Cooked rendering: a material draws the term " ) + Terms[ t ] + " as its reference";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TermFolder ) ) );
            const CORE::CString meshName = CORE::CString( "pack/Props/Show/" ) + Terms[ t ];
            ASSERT_TRUE( LoadCookedMesh( meshName + "Mesh.mesh" ) && LoadCookedMesh( meshName + "ReferenceMesh.mesh" ) );
            CPicture term, reference;
            DrawCooked( CShow( meshName + "Mesh.mesh" ), term );
            DrawCooked( CShow( meshName + "ReferenceMesh.mesh" ), reference );
            const size_t middle = ( ViewSize / 2 * ViewSize + ViewSize / 2 ) * 4;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, " << Terms[ t ] << ": the middle is " << (UInt32) term.pixels[ middle ] << " " << (UInt32) term.pixels[ middle + 1 ] << " " << (UInt32) term.pixels[ middle + 2 ]
                << ", of the reference " << (UInt32) reference.pixels[ middle ] << " " << (UInt32) reference.pixels[ middle + 1 ] << " " << (UInt32) reference.pixels[ middle + 2 ] );
            ASSERT_TRUE( IsClosePicture( Terms[ t ], term.pixels, reference.pixels ) );
            if ( WhiteSpecularTerm == t )
                bare = reference;
            // the coat is seen on what is under it
            if ( WhiteSpecularTerm + 1 == t )
                ASSERT_FALSE( IsClosePicture( "the coat against none", term.pixels, bare.pixels ) );
            // the factor of a material without a picture shows
            if ( UnlitTerm == t )
            {
                const Float64 expected[ 3 ] = { 0.8, 0.4, 0.1 };
                for ( UInt32 c=0; c<3; ++c )
                    ASSERT_TRUE( fabs( pow( expected[ c ], 1.0 / 2.2 ) * 255.0 - reference.pixels[ middle + c ] ) < 3.0 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isReady && g_areTiersCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: the material tier basic lights the base colour per vertex, as bright as the tier full, and reads no other texture" )
        try
        {
            CPicture full, basic, rich;
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TierFolder, "full" ) ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/PlainMesh.mesh" ) );
            DrawCooked( CShow( "pack/Props/Show/PlainMesh.mesh" ), full );
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TierFolder, "basic" ) ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/PlainMesh.mesh" ) && LoadCookedMesh( "pack/Props/Show/RichMesh.mesh" ) );
            DrawCooked( CShow( "pack/Props/Show/PlainMesh.mesh" ), basic );
            DrawCooked( CShow( "pack/Props/Show/RichMesh.mesh" ), rich );
            ASSERT_TRUE( IsSamePicture( "the textures of the tier basic", rich.pixels, basic.pixels ) );
            Float32 fullColour[ 3 ], basicColour[ 3 ];
            const UInt32 fullPixels = GetMeanColour( full.pixels, fullColour ), basicPixels = GetMeanColour( basic.pixels, basicColour );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: the tier full has " << fullPixels << " pixels of " << fullColour[ 0 ] << " " << fullColour[ 1 ] << " " << fullColour[ 2 ]
                << ", the tier basic " << basicPixels << " of " << basicColour[ 0 ] << " " << basicColour[ 1 ] << " " << basicColour[ 2 ] );
            ASSERT_TRUE( 5000 < fullPixels && basicPixels * 10 > fullPixels * 9 && basicPixels * 10 < fullPixels * 11 );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( fabs( fullColour[ c ] - basicColour[ c ] ) < 12.0 );
            const CORE::CString folder = GetProfileDir( TierFolder, "basic" ) + "/pack/";
            const CORE::CString script = ReadVfsText( folder + "Props/Show/Show.material" );
            ASSERT_TRUE( 0 <= script.HasSubstr( "lighting_stage ffp" ) && 0 > script.HasSubstr( "metal_roughness" ) && 0 > script.HasSubstr( "NormalMap" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isReady && g_areMasksCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: a masked mesh without a skin casts a shadow with the holes of its texture and of the opacity of its vertices" )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( MaskFolder, "desktop" ) ) );
            const char* const names[ 3 ] = { "Whole", "Cut", "Vertex" };
            CPicture pictures[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
            {
                const CORE::CString meshName = CORE::CString( "pack/Props/Show/" ) + names[ i ] + ".mesh";
                ASSERT_TRUE( LoadCookedMesh( meshName ) );
                CShow show( meshName );
                show.castShadow = true;
                DrawCooked( show, pictures[ i ] );
            }
            ASSERT_TRUE( IsCutOutOf( pictures[ 1 ].shadow, pictures[ 0 ].shadow ) );
            ASSERT_TRUE( IsCutOutOf( pictures[ 2 ].shadow, pictures[ 0 ].shadow ) );
            // the left of the mesh is not drawn either
            const size_t row = (size_t) ViewSize / 2 * ViewSize;
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( pictures[ 2 ].pixels[ ( row + ViewSize / 4 + 10 ) * 4 + c ] == pictures[ 2 ].pixels[ c ] );
            ASSERT_TRUE( 40 < pictures[ 2 ].pixels[ ( row + 3 * ViewSize / 4 ) * 4 ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Cooked rendering: a particle material shows the authored colour times its texture on a target without sRGB writes" )
        try
        {
            const CORE::CString script = ReadVfsText( GetProfileDir( MaskFolder, "desktop" ) + "/pack/Props/Show/Show.material" );
            const Int32 pass = script.HasSubstr( "diffuse vertexcolour" );
            ASSERT_TRUE( 0 < pass );
            CORE::CString name = script.SubstrFromRange( 0, (UInt32) pass );
            Int32 next = name.HasSubstr( "material \"" );
            while ( 0 <= next )
            {
                name = name.SubstrFromRange( (UInt32) next + 10, name.Length() );
                next = name.HasSubstr( "material \"" );
            }
            name = name.SubstrFromRange( 0, (UInt32) name.HasSubstr( "\"" ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/Grey.mesh" ) );
            CPicture picture;
            DrawCooked( CShow( "pack/Props/Show/Grey.mesh", name ), picture );
            const UInt8* middle = &picture.pixels[ ( ViewSize / 2 * ViewSize + ViewSize / 2 ) * 4 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: the particle material " << name << " draws " << (UInt32) middle[ 0 ] << " " << (UInt32) middle[ 1 ] << " " << (UInt32) middle[ 2 ] );
            // a grey of 128 times (0.5, 0.25, 1), added to the blue of 0.3 of the background
            ASSERT_TRUE( abs( (int) middle[ 0 ] - 64 ) < 4 && abs( (int) middle[ 1 ] - 32 ) < 4 && abs( (int) middle[ 2 ] - 205 ) < 5 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isReady && g_areTexturesCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: a cut out has soft edges on a target with samples and the edges of the alpha test on one without" )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TextureFolder, PictureProfile ) ) );
            ASSERT_TRUE( LoadCookedMesh( "pack/Props/Show/CutMesh.mesh" ) && LoadCookedMesh( "pack/Props/Show/RampMesh.mesh" ) );
            CPicture whole, hard, soft;
            CShow show( "pack/Props/Show/CutMesh.mesh" );
            DrawCooked( CShow( "pack/Props/Show/RampMesh.mesh" ), whole );
            DrawCooked( show, hard );
            show.samples = 4;
            DrawCooked( show, soft );
            const UInt32 hardEdges = CountPartlyCovered( hard.pixels, whole.pixels ), softEdges = CountPartlyCovered( soft.pixels, whole.pixels );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << softEdges << " pixels of the edges are partly covered with samples, " << hardEdges << " without" );
            ASSERT_TRUE( 300 < softEdges && hardEdges * 10 < softEdges );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF::vector< CPicture > references( 6 );
        bool areReferencesDrawn = false;
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: the textures that are pictures are drawn" )
        try
        {
            ASSERT_TRUE( UseOgreGroup( RenderGroup, GetProfileDir( TextureFolder, PictureProfile ) ) );
            for ( UInt32 i=0; i<5; ++i )
            {
                const CORE::CString meshName = CORE::CString( "pack/Props/Show/" ) + TextureMeshes[ i ] + "Mesh.mesh";
                ASSERT_TRUE( LoadCookedMesh( meshName ) );
                DrawCooked( CShow( meshName ), references[ i ] );
                bool isGamma = false;
                Ogre::TexturePtr texture = GetCookedTexture( meshName, isGamma );
                ASSERT_TRUE( texture && !Ogre::PixelUtil::isCompressed( texture->getFormat() ) );
            }
            const CORE::CString impostorName = CORE::CString( "pack/Props/Show/" ) + TextureMeshes[ 0 ] + "Mesh_impostor.mesh";
            ASSERT_TRUE( LoadCookedMesh( impostorName ) );
            DrawCooked( CShow( impostorName ), references[ 5 ] );
            // from afar, where a pixel spans several texels, the impostor of the cut out is as large and as bright as the mesh
            CShow farMesh( "pack/Props/Show/CutMesh.mesh" ), farImpostor( "pack/Props/Show/CutMesh_impostor.mesh" );
            farMesh.distance = farImpostor.distance = 24.0f;
            CPicture farMeshPicture, farImpostorPicture;
            ASSERT_TRUE( LoadCookedMesh( farImpostor.mesh ) );
            DrawCooked( farMesh, farMeshPicture );
            DrawCooked( farImpostor, farImpostorPicture );
            Float32 meshColour[ 3 ], impostorColour[ 3 ];
            const UInt32 meshPixels = GetMeanColour( farMeshPicture.pixels, meshColour ), impostorPixels = GetMeanColour( farImpostorPicture.pixels, impostorColour );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: from afar the mesh has " << meshPixels << " pixels of " << meshColour[ 0 ] << " " << meshColour[ 1 ] << " " << meshColour[ 2 ]
                << ", its impostor " << impostorPixels << " of " << impostorColour[ 0 ] << " " << impostorColour[ 1 ] << " " << impostorColour[ 2 ] );
            ASSERT_TRUE( 300 < meshPixels && impostorPixels * 10 > meshPixels * 8 && impostorPixels * 10 < meshPixels * 12 );
            // the bumps show: a normal map that is read as flat would be found
            ASSERT_FALSE( IsClosePicture( "the bumps against the roughness", references[ 1 ].pixels, references[ 2 ].pixels ) );
            areReferencesDrawn = true;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        TTextureCaseVector textureCases;
        GetTextureCases( textureCases );
        for ( size_t c=0; c<textureCases.size() && areReferencesDrawn; ++c )
        {
            const CORE::CString title = "Cooked rendering: the compressed textures of the preset " + textureCases[ c ].profile + " are loaded with their mipmaps and draw what the pictures draw";
            GUCEF_TESTFW_TESTCASE( title.C_String() )
            const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
            const bool isSupported = capabilities->hasCapability( textureCases[ c ].capability ) &&
                                     ( Ogre::PF_BC5_UNORM != textureCases[ c ].normal || capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC4_BC5 ) );
            try
            {
                if ( isSupported )
                    TestTextureCase( textureCases[ c ], references );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            if ( !isSupported )
                GUCEF_TESTFW_SKIP( "the render system has not the formats of the preset" );
            GUCEF_TESTFW_TESTCASE_END
        }
    }

    TSkinCaseVector cases;
    TUInt32Vector subMeshes;
    GetSkinCases( cases, subMeshes );
    for ( size_t c=0; c<cases.size() && isReady; ++c )
    {
        if ( c >= g_areSkinCasesCooked.size() || !g_areSkinCasesCooked[ c ] )
            continue;
        const CORE::CString title = "Cooked rendering: the programs skin " + cases[ c ].folder + ", with the picture and the shadow of the CPU";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            TestSkinCase( cases[ c ], subMeshes[ c ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isReady && g_isFieldCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: equal objects that stand still are drawn as one instance batch, or as entities, with the picture of the entities of the scene" )
        try
        {
            TPixelVector separate, batched, placed;
            UInt32 instances = 0, objects = 0, entities = 0;
            ASSERT_TRUE( DrawField( "fieldentities", true, separate, instances, objects, entities ) );
            ASSERT_TRUE( 0 == instances && FieldSide * FieldSide == entities );
            ASSERT_TRUE( DrawField( "fieldbatches", true, batched, instances, objects, entities ) );
            ASSERT_TRUE( FieldSide * FieldSide == instances && 0 < objects && objects <= 4 && 0 == entities );
            ASSERT_TRUE( IsSamePicture( "a field of instances", batched, separate ) );
            ASSERT_TRUE( DrawField( "fieldbatches", false, placed, instances, objects, entities ) );
            ASSERT_TRUE( FieldSide * FieldSide == instances && 0 == objects && FieldSide * FieldSide == entities );
            ASSERT_TRUE( IsSamePicture( "a field of placed entities", placed, separate ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    for ( UInt32 kind=0; kind<2 && isReady && g_areTreesCooked; ++kind )
    {
        const CORE::CString title = "Cooked rendering: a camera that goes from 25 to 200 metres sees no change of the levels of the tree " + CORE::CString( TreeNames[ kind ] ) + ", its shadow has one level, and a wood of it is a few draw calls";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            TestTree( TreeNames[ kind ] );
            TestTreeShadowAndForest( TreeNames[ kind ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isReady && g_isWholeCooked )
    {
        GUCEF_TESTFW_TESTCASE( "Cooked rendering: a scene with everything is drawn together, looks the same after each load, and leaves nothing behind after the first" )
        try
        {
            TPixelVector first;
            DrawWholeShow( first );
            const Float32 places[ 5 ][ 2 ] = { { -2.0f, 1.2f }, { 1.6f, 1.2f }, { 2.0f, 1.2f }, { 0.0f, 2.6f }, { -2.0f, -1.5f } };
            const UInt8* seen[ 5 ];
            for ( UInt32 p=0; p<5; ++p )
            {
                seen[ p ] = GetPlace( first, places[ p ][ 0 ], places[ p ][ 1 ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, the whole scene: the colour of the place " << p << " is " << (UInt32) seen[ p ][ 0 ] << " " << (UInt32) seen[ p ][ 1 ] << " " << (UInt32) seen[ p ][ 2 ] );
            }
            // the graph is blue, the unlit one red, green is added to it, light falls on the lightmapped square and the decal is green
            ASSERT_TRUE( seen[ 0 ][ 2 ] > seen[ 0 ][ 0 ] + 30 && seen[ 0 ][ 2 ] > seen[ 0 ][ 1 ] + 30 );
            ASSERT_TRUE( seen[ 1 ][ 0 ] > seen[ 1 ][ 1 ] + 60 && seen[ 1 ][ 0 ] > seen[ 1 ][ 2 ] + 60 );
            ASSERT_TRUE( seen[ 2 ][ 1 ] > seen[ 1 ][ 1 ] + 40 && seen[ 2 ][ 0 ] + 15 > seen[ 1 ][ 0 ] );
            ASSERT_TRUE( seen[ 3 ][ 0 ] > 60 && seen[ 3 ][ 1 ] > 60 );
            ASSERT_TRUE( seen[ 4 ][ 1 ] > seen[ 4 ][ 0 ] + 30 && seen[ 4 ][ 1 ] > seen[ 4 ][ 2 ] + 30 );
            const CORE::CString counts = GetEngineCounts();
            for ( UInt32 pass=0; pass<3; ++pass )
            {
                TPixelVector again;
                DrawWholeShow( again );
                ASSERT_TRUE( IsSamePicture( "the whole scene, loaded again", again, first ) );
                const CORE::CString now = GetEngineCounts();
                if ( now != counts )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering, the whole scene: after the first load " << counts << "; after the load " << pass + 2 << ": " << now );
                    ERRORHERE;
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "Cooked rendering: Ogre goes down in order" )
    try
    {
        TearDownRendering();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked rendering: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
