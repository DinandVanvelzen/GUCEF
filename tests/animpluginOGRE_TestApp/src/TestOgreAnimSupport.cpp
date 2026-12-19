/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#include <stdlib.h>
#include <math.h>

#include "OgreDefaultHardwareBufferManager.h"
#include "OgreRTShaderSystem.h"

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#include "TestOgreAnimSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

const char* const TestBoneNames[ TestBoneCount ] = { "Hip", "Spine", "Head", "Tail1", "Tail2" };
const Int32 TestBoneParents[ TestBoneCount ] = { -1, 0, 1, 0, 3 };
const Float32 TestBoneLocals[ TestBoneCount ][ 3 ] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, -0.3f }, { 0.0f, 0.0f, -0.4f } };

const char* const CreatureGroup = "animpluginOGRE_TestApp_Creature";
const char* const CreatureSkeletonName = "Creatures/Tailed/Rig.skeleton";
const char* const CreatureMeshName = "Creatures/Tailed/TailMesh.mesh";
const char* const CreatureClipName = "Sway";

static const char* const CookPluginGroup = "animpluginOGRE_TestApp";
static const char* const OgrePluginGroup = "animpluginOGRE_TestApp_Ogre";
static const char* const WorkMountPoint = "work";
static const char* const WorkArchiveName = "animpluginOGRE_TestApp/work";
static const char* const CreatureCase = "creature";
static const Float32 Pi = 3.14159265358979f;

static CORE::CString g_workRoot;
static bool g_workMounted = false;
static Ogre::DefaultHardwareBufferManager* g_bufferManager = GUCEF_NULL;
static Ogre::DefaultTextureManager* g_textureManager = GUCEF_NULL;
static bool g_shaderGenerator = false;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
LoadCookPlugin( const char* moduleName )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", CookPluginGroup, true ) || pluginControl.AddPluginFromDir( path, CookPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

/** The entry of an Ogre plugin in the bootstrap configuration, as the .ini of an application makes it */
static void
AddOgrePluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{
    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", false );
}

/*-------------------------------------------------------------------------*/

static bool
MountWork( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( g_workMounted )
        return true;
    g_workRoot = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( g_workRoot, "animpluginOGRE_TestApp_Work" );
    if ( CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
    CORE::CreateDirs( g_workRoot );
    g_workMounted = vfs.MountArchive( WorkArchiveName, g_workRoot, VFS::CVFS::FileSystemArchiveTypeName, WorkMountPoint, true, false, g_workRoot );
    return g_workMounted;
}

/*-------------------------------------------------------------------------*/

static void
Append( GUCEF::vector< Float32 >& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c );
}

/*-------------------------------------------------------------------------*/

static void
Append( GUCEF::vector< Float32 >& values, Float32 a, Float32 b, Float32 c, Float32 d )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c ); values.push_back( d );
}

/*-------------------------------------------------------------------------*/

static MATH::TFloat32Quaternion
AboutX( Float32 degrees )
{
    const Float32 half = 0.5f * degrees * Pi / 180.0f;
    return MATH::TFloat32Quaternion::FromXYZW( sinf( half ), 0.0f, 0.0f, cosf( half ) );
}

/*-------------------------------------------------------------------------*/

/** The creature of TestOgreAnimSupport.h as a scene of the converter */
static void
BuildCreatureScene( CAssetScene& scene )
{
    const UInt32 root = scene.AddNode( "Root" );
    UInt32 nodes[ TestBoneCount ];
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        nodes[ b ] = scene.AddNode( TestBoneNames[ b ], TestBoneParents[ b ] < 0 ? (Int32) root : (Int32) nodes[ TestBoneParents[ b ] ] );
        scene.nodes[ nodes[ b ] ].transform.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] );
    }
    const UInt32 body = scene.AddNode( "Body", (Int32) root );

    CAssetSkin skin;
    skin.name = "Rig";
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        // the model space rest position: the sum of the locals up the chain (no rotations)
        Float32 rest[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( Int32 c=(Int32) b; c>=0; c=TestBoneParents[ c ] )
            for ( UInt32 k=0; k<3; ++k )
                rest[ k ] += TestBoneLocals[ c ][ k ];
        MATH::TFloat32Matrix4D inverseBind;
        inverseBind.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -rest[ 0 ], -rest[ 1 ], -rest[ 2 ] ) );
        skin.joints.push_back( nodes[ b ] );
        skin.inverseBindMatrices.push_back( inverseBind );
    }
    skin.skeletonRoot = (Int32) nodes[ 0 ];
    scene.skins.push_back( skin );

    // a quad along the tail at y = 1 from z = -0.3 to -0.7, every vertex fully on Tail1
    CAssetMesh mesh;
    mesh.name = "TailMesh";
    CAssetSubMesh subMesh;
    subMesh.materialIndex = -1;
    subMesh.influencesPerVertex = 4;
    const Float32 corners[ 4 ][ 2 ] = { { -0.1f, -0.3f }, { 0.1f, -0.3f }, { 0.1f, -0.7f }, { -0.1f, -0.7f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        Append( subMesh.positions, corners[ v ][ 0 ], 1.0f, corners[ v ][ 1 ] );
        Append( subMesh.normals, 0.0f, 1.0f, 0.0f );
        subMesh.uvSets[ 0 ].push_back( 0.5f + corners[ v ][ 0 ] );
        subMesh.uvSets[ 0 ].push_back( -corners[ v ][ 1 ] );
        for ( UInt32 i=0; i<4; ++i )
        {
            subMesh.joints.push_back( 0 == i ? 3 : 0 );
            subMesh.weights.push_back( 0 == i ? 1.0f : 0.0f );
        }
    }
    const UInt32 indices[ 6 ] = { 0, 2, 1, 0, 3, 2 };
    for ( UInt32 i=0; i<6; ++i )
        subMesh.indices.push_back( indices[ i ] );
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    scene.nodes[ body ].mesh = 0;
    scene.nodes[ body ].skin = 0;

    CAssetAnimation sway;
    sway.name = CreatureClipName;
    sway.loop = true;
    CAssetAnimationChannel translation;
    translation.targetNode = nodes[ 0 ];
    translation.path = ANIMATIONPATH_TRANSLATION;
    translation.times.push_back( 0.0f ); translation.times.push_back( 1.0f ); translation.times.push_back( 2.0f );
    Append( translation.values, 0.0f, 1.0f, 0.0f ); Append( translation.values, 0.0f, 1.2f, 0.3f ); Append( translation.values, 0.0f, 1.0f, 0.6f );
    sway.channels.push_back( translation );
    CAssetAnimationChannel rotation;
    rotation.targetNode = nodes[ 3 ];
    rotation.path = ANIMATIONPATH_ROTATION;
    rotation.times.push_back( 0.0f ); rotation.times.push_back( 1.0f ); rotation.times.push_back( 2.0f );
    const MATH::TFloat32Quaternion up = AboutX( 40.0f );
    Append( rotation.values, 0.0f, 0.0f, 0.0f, 1.0f ); Append( rotation.values, up.x, up.y, up.z, up.w ); Append( rotation.values, 0.0f, 0.0f, 0.0f, 1.0f );
    sway.channels.push_back( rotation );
    CAssetAnimationChannel scale;
    scale.targetNode = nodes[ 2 ];
    scale.path = ANIMATIONPATH_SCALE;
    scale.times.push_back( 0.0f ); scale.times.push_back( 2.0f );
    Append( scale.values, 1.0f, 1.0f, 1.0f ); Append( scale.values, 2.0f, 2.0f, 2.0f );
    sway.channels.push_back( scale );
    scene.animations.push_back( sway );
}

/*-------------------------------------------------------------------------*/

/** Writes the scene as the glTF intermediate of 'assetPath' with its sidecar, as the conversion pipeline does */
static bool
MakeIntermediate( const CAssetScene& source, const CORE::CString& caseFolder, const CORE::CString& assetPath, CCookSettings::SAsset& asset )
{
    TAssetExporterPtr exporter;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) )
        return false;
    CAssetScene scene( source );
    scene.name = CVfsPaths::StemOf( assetPath );
    const CORE::CString intermediate = "work/" + caseFolder + "/inter";
    const CORE::CString exportDir = CVfsPaths::Join( intermediate, CVfsPaths::FolderOf( assetPath ) );
    CConversionReport report;
    CConversionReportEntry& entry = report.SelectAsset( assetPath );
    if ( !exporter->Export( scene, exportDir, report ) )
        return false;

    CORE::CreateDirs( CORE::CombinePath( g_workRoot, caseFolder + "/src" ) );
    CAssetPackManifest manifest;
    manifest.id = "pack";
    manifest.source = "/work/" + caseFolder + "/src";
    manifest.intermediate = "/" + intermediate;
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    CORE::CDataNode sidecar;
    CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, intermediate, sidecar );
    asset.assetPath = assetPath;
    asset.sidecarFile = CConversionSidecar::GetPath( intermediate, assetPath );
    if ( !CCanonicalJson::Store( asset.sidecarFile, sidecar ) )
        return false;
    asset.files.clear();
    asset.files.push_back( CVfsPaths::Join( exportDir, scene.name + ".gltf" ) );
    asset.files.push_back( CVfsPaths::Join( exportDir, scene.name + ".bin" ) );
    asset.files.push_back( asset.sidecarFile );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
SetUpCookingOgre( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    IMAGE::CImageGlobal::Instance();
    CAssetConverterGlobal::Instance();

    // Ogre without a render system, made before the cooker loads so the cooker uses it as it is
    if ( GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::Instance() || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    if ( GUCEF_NULL != Ogre::Root::getSingleton().getRenderSystem() )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddOgrePluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddOgrePluginEntry( *group, "OgrePlugin_DotScene" );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    // the meshes the cooker writes and the test reads need buffers: the ones in system memory Ogre has without a render system
    g_bufferManager = OGRE_NEW Ogre::DefaultHardwareBufferManager();
    g_textureManager = OGRE_NEW Ogre::DefaultTextureManager();
    Ogre::MaterialManager::getSingleton().initialise();
    g_shaderGenerator = Ogre::RTShader::ShaderGenerator::initialize();

    // JSON for the files of the converter, zlib for PNG, FreeImage for pictures, the glTF plugin and the cooker
    bool loaded = LoadCookPlugin( "dstorepluginJSONPARSER" );
    loaded = LoadCookPlugin( "codecspluginZLIB" ) && loaded;
    loaded = LoadCookPlugin( "imgpluginFreeImage" ) && loaded;
    loaded = LoadCookPlugin( "assetpluginGLTF" ) && loaded;
    loaded = LoadCookPlugin( "assetcookerOGRE" ) && loaded;
    if ( !loaded || !g_shaderGenerator )
        return false;
    return MountWork();
}

/*-------------------------------------------------------------------------*/

void
TearDownCookingOgre( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CookPluginGroup );
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        Ogre::ResourceGroupManager::getSingleton().shutdownAll();
    if ( g_shaderGenerator )
        Ogre::RTShader::ShaderGenerator::destroy();
    g_shaderGenerator = false;
    OGRE_DELETE g_textureManager;
    g_textureManager = GUCEF_NULL;
    OGRE_DELETE g_bufferManager;
    g_bufferManager = GUCEF_NULL;
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
SetUpRenderingOgre( void )
{GUCEF_TRACE;

    // what the load of pluginglueOGRE does; its entry points are not called by name here, the glue linked as well exports the same C names
    if ( !MountWork() || GUCEF_NULL == PLUGINGLUE::OGRE::COgreGlobal::Instance() )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddOgrePluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddOgrePluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddOgrePluginEntry( *group, "OgreCodec_GucefIMAGE" );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    // FreeImage behind the image codec of Ogre, for the pictures the tests write
    LoadCookPlugin( "dstorepluginJSONPARSER" );
    LoadCookPlugin( "imgpluginFreeImage" );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "animpluginOGRE_TestApp", 64, 64, false, &params ) )
        return false;
    return setup.StartShaderGenerator();
}

/*-------------------------------------------------------------------------*/

void
TearDownRenderingOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != PLUGINGLUE::OGRE::COgreGlobal::Instance() )
        PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CookPluginGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

void
TearDownWork( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( WorkArchiveName );
    g_workMounted = false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetCreatureFolder( void )
{GUCEF_TRACE;

    return "work/" + CORE::CString( CreatureCase ) + "/out/desktop";
}

/*-------------------------------------------------------------------------*/

bool
CookTestCreature( void )
{GUCEF_TRACE;

    const CORE::CString folder = CORE::CombinePath( g_workRoot, CreatureCase );
    if ( CORE::DirExists( folder ) )
        CORE::DeleteDir( folder, true );
    CORE::CreateDirs( folder );

    CAssetScene scene;
    BuildCreatureScene( scene );
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, CreatureCase, "Creatures/Tailed.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );

    TAssetCookerPtr cooker;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetCooker( "ogre", cooker ) || cooker.IsNULL() )
        return false;
    settings.target = "ogre";
    settings.packId = "pack";
    settings.sourceRoot = "work/" + CORE::CString( CreatureCase ) + "/src";
    CConversionReport report;
    const bool cooked = cooker->Cook( "work/" + CORE::CString( CreatureCase ) + "/inter", GetCreatureFolder(), settings, report );
    if ( !cooked || report.HasFailures() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "animpluginOGRE_TestApp: the test creature does not cook" );
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return vfs.FileExists( GetCreatureFolder() + "/" + CreatureSkeletonName ) && vfs.FileExists( GetCreatureFolder() + "/" + CreatureMeshName );
}

/*-------------------------------------------------------------------------*/

bool
UseOgreGroup( const Ogre::String& group, const CORE::CString& vfsFolder, bool initialise )
{GUCEF_TRACE;

    try
    {
        DropOgreGroup( group );
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        groups.createResourceGroup( group, false );
        groups.addResourceLocation( ( "/" + vfsFolder ).STL_String(), "GucefVFS", group, true );
        if ( initialise )
            groups.initialiseResourceGroup( group );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "The resource group " << group << " cannot be made: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
DropOgreGroup( const Ogre::String& group )
{GUCEF_TRACE;

    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( groups.resourceGroupExists( group ) )
            groups.destroyResourceGroup( group );
    }
    catch ( const Ogre::Exception& )
    {
    }
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
SampleSourceClip( UInt32 bone, Float32 time )
{GUCEF_TRACE;

    MATH::TFloat32Transform3D local;
    if ( bone >= TestBoneCount )
        return local;
    local.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ bone ][ 0 ], TestBoneLocals[ bone ][ 1 ], TestBoneLocals[ bone ][ 2 ] );
    const Float32 t = time < 0.0f ? 0.0f : ( time > 2.0f ? 2.0f : time );
    if ( 0 == bone )
    {
        // ( 0, 1, 0 ) -> ( 0, 1.2, 0.3 ) -> ( 0, 1, 0.6 ) at 0, 1, 2 s
        const Float32 y = t <= 1.0f ? 1.0f + 0.2f * t : 1.2f - 0.2f * ( t - 1.0f );
        local.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, y, 0.3f * t );
    }
    else
    if ( 3 == bone )
    {
        // 0 -> 40 -> 0 degrees about +X: slerp about one axis is linear in the angle
        local.rotation = AboutX( t <= 1.0f ? 40.0f * t : 40.0f * ( 2.0f - t ) );
    }
    else
    if ( 2 == bone )
    {
        const Float32 s = 1.0f + 0.5f * t;
        local.scale = MATH::TFloat32Vector3D( s, s, s );
    }
    return local;
}

/*-------------------------------------------------------------------------*/

bool
NearVector( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b, Float32 tolerance )
{GUCEF_TRACE;

    return fabsf( a.x - b.x ) <= tolerance && fabsf( a.y - b.y ) <= tolerance && fabsf( a.z - b.z ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

bool
NearRotation( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 tolerance )
{GUCEF_TRACE;

    const Float32 sign = ( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) < 0.0f ? -1.0f : 1.0f;
    return fabsf( a.x - sign * b.x ) <= tolerance && fabsf( a.y - sign * b.y ) <= tolerance &&
           fabsf( a.z - sign * b.z ) <= tolerance && fabsf( a.w - sign * b.w ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

bool
NearTransform( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b, Float32 tolerance )
{GUCEF_TRACE;

    const MATH::TFloat32Vector3D pa( (Float32) a.position.x, (Float32) a.position.y, (Float32) a.position.z );
    const MATH::TFloat32Vector3D pb( (Float32) b.position.x, (Float32) b.position.y, (Float32) b.position.z );
    return NearVector( pa, pb, tolerance ) && NearRotation( a.rotation, b.rotation, tolerance ) && NearVector( a.scale, b.scale, tolerance );
}

/*-------------------------------------------------------------------------*/

bool
SaveRgbaPng( const CORE::CString& filename, UInt32 width, UInt32 height, const UInt8* rgba, CORE::CString& path )
{GUCEF_TRACE;

    path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, filename );
    GUCEF::vector< UInt8 > rgb( (size_t) width * height * 3 );
    for ( size_t i=0; i<(size_t) width * height; ++i )
        for ( UInt32 k=0; k<3; ++k )
            rgb[ i * 3 + k ] = rgba[ i * 4 + k ];
    Ogre::Image image;
    image.loadDynamicImage( &rgb[ 0 ], width, height, 1, Ogre::PF_BYTE_RGB );
    Ogre::DataStreamPtr encoded = image.encode( "png" );
    if ( !encoded )
        return false;
    GUCEF::vector< UInt8 > bytes( encoded->size() );
    if ( bytes.empty() || bytes.size() != encoded->read( &bytes[ 0 ], bytes.size() ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( &bytes[ 0 ], (UInt32) bytes.size(), 1 );
}

/*-------------------------------------------------------------------------*/
