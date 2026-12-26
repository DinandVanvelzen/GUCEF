/*
 *  assetcookerOGRENEXT_TestApp: tests of whole scenes that are cooked, loaded and drawn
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

#include "OgreCamera.h"
#include "OgreControllerManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsUnlit.h"
#include "OgreImage2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneFormatImporter.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Animation/OgreSkeletonManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorShadowNode.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#include "AssetConverterLib_CMaterialGraphExporter.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */

#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_COgreNextBakedLighting.h"
#include "pluginglueOGRENEXT_COgreNextDecals.h"
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextWholeScene.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneBinder TBinder;

const char* const WholeCookerGroup = "assetcookerOGRENEXT_TestApp_WholeCooker";
const char* const WholeEngineGroup = "assetcookerOGRENEXT_TestApp_WholeEngine";
const char* const WholeImportGroup = "SceneFormatImporter";
const char* const WholeShadowNode = "WholeSceneShadowNode";
const UInt32 WholeInstanceCount = 3;     // of BuildWholeScene()
const UInt32 WholeViewSize = 128;

/** Imports scene files with the component of OgreNext */
class CWholeSceneImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    CWholeSceneImporter( void )
        : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
    {GUCEF_TRACE;
    }

    virtual ~CWholeSceneImporter()
    {GUCEF_TRACE;
    }

    virtual bool ImportScene( const CORE::CString& sceneName, const CORE::CString& group, Ogre::SceneManager& sceneManager,
                              Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const Ogre::String text = Ogre::ResourceGroupManager::getSingleton().openResource( sceneName.STL_String(), group.STL_String() )->getAsString();
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), &sceneManager, Ogre::BLANKSTRING );
        importer.setRootNodes( &dynamicRoot, &staticRoot );
        importer.setParentlessRootNodes( &dynamicRoot, &staticRoot );
        importer.importScene( sceneName.STL_String(), text.c_str(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights | Ogre::SceneFlags::Decals ) );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** What the managers of the engine have */
class CEngineCounts
{
    public:

    CEngineCounts( void )
        : meshes( 0 )
        , v1Meshes( 0 )
        , materials( 0 )
        , datablocks( 0 )
        , textureBytes( 0 )
        , decals( 0 )
        , sceneManagers( 0 )
    {GUCEF_TRACE;

        Ogre::Root& root = Ogre::Root::getSingleton();
        meshes = Count( Ogre::MeshManager::getSingleton().getResourceIterator() );
        v1Meshes = Count( Ogre::v1::MeshManager::getSingleton().getResourceIterator() );
        materials = Count( Ogre::MaterialManager::getSingleton().getResourceIterator() );
        datablocks = (UInt32) ( root.getHlmsManager()->getHlms( Ogre::HLMS_PBS )->getDatablockMap().size() + root.getHlmsManager()->getHlms( Ogre::HLMS_UNLIT )->getDatablockMap().size() );
        size_t cpu = 0, gpu = 0, used = 0, available = 0;
        root.getRenderSystem()->getTextureGpuManager()->getMemoryStats( cpu, gpu, used, available );
        textureBytes = (UInt64) gpu;
        decals = PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs::Get( root.getHlmsManager() )->GetDecals().GetCount();
        for ( Ogre::SceneManagerEnumerator::SceneManagerIterator i=root.getSceneManagerIterator(); i.hasMoreElements(); i.moveNext() )
            ++sceneManagers;
    }

    bool IsSameAs( const CEngineCounts& other ) const
    {GUCEF_TRACE;

        return meshes == other.meshes && v1Meshes == other.v1Meshes && materials == other.materials && datablocks == other.datablocks && textureBytes == other.textureBytes &&
               decals == other.decals && sceneManagers == other.sceneManagers;
    }

    CORE::CString ToString( void ) const
    {GUCEF_TRACE;

        return CORE::ToString( meshes ) + " meshes, " + CORE::ToString( v1Meshes ) + " v1 meshes, " + CORE::ToString( materials ) + " low level materials, " + CORE::ToString( datablocks ) + " datablocks, " +
               CORE::ToString( textureBytes ) + " bytes of textures, " + CORE::ToString( decals ) + " decals, " + CORE::ToString( sceneManagers ) + " scene managers";
    }

    UInt32 meshes, v1Meshes, materials, datablocks;
    UInt64 textureBytes;
    UInt32 decals, sceneManagers;

    private:

    template< typename Iterator >
    static UInt32 Count( Iterator i )
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( ; i.hasMoreElements(); i.moveNext() )
            ++count;
        return count;
    }
};

/*-------------------------------------------------------------------------*/

bool
StartWholeSceneEngine( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", CORE::CString( WholeEngineGroup ) );
    group->SetAttribute( "LoadImmediately", true );
    const char* const plugins[ 4 ] = { "OgreNextRenderSystem_GL3Plus", "OgreNextPlugin_GucefVFS", "OgreNextPlugin_ParticleFX", "OgreNextCodec_GucefIMAGE" };
    for ( UInt32 p=0; p<4; ++p )
    {
        const CORE::CString name( plugins[ p ] );
        CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
        entry->SetAttribute( "Description", name );
        entry->SetAttribute( "Path", CORE::CString( "$MODULEDIR$" ) );
        entry->SetAttribute( "Filename", name );
        entry->SetAttribute( "AltFilename", name + "_d" );
        entry->SetAttribute( "Type", CORE::CString( "OgreNextPlugin" ) );
        entry->SetAttribute( "LoadFailAllowed", false );
    }
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
    offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
    offscreen.name = "Interface";
    offscreen.value = "Headless EGL / PBuffer";
    setup.AddRenderSystemOption( offscreen );
    return setup.InitialiseRoot( "OpenGL" ) && GUCEF_NULL != Ogre::Root::getSingletonPtr() &&
           GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "WholeScene", 64, 64, false ) && setup.RegisterHlms() && LoadCookTestPlugin( "OgreNextPlugin_GucefParticleFX", WholeEngineGroup );
}

/*-------------------------------------------------------------------------*/

/** The linear colour of a place of the plane z = -2.5 in the picture, with the camera at ( 0, 0, 6 ) */
Ogre::ColourValue
ColourAt( const Ogre::Image2& image, Float32 x, Float32 y )
{GUCEF_TRACE;

    const Float32 half = 8.5f * 0.5f;
    const UInt32 column = (UInt32) ( ( 0.5f + 0.5f * x / half ) * (Float32) WholeViewSize );
    const UInt32 row = (UInt32) ( ( 0.5f - 0.5f * y / half ) * (Float32) WholeViewSize );
    return image.getColourAt( column, row, 0 );
}

/*-------------------------------------------------------------------------*/

/** Draws a frame that is 'seconds' after the last one, for the binder and for what runs on the frame time of OgreNext: particle systems, the time of material
 *  graphs. That frame time is the wall clock by default: when the first frames are slow, because shaders are compiled, particles fly in front of the
 *  places that are compared */
void
DrawFrameAfter( TBinder& binder, const Ogre::Camera* camera, Float32 seconds )
{GUCEF_TRACE;

    Ogre::ControllerManager::getSingleton().setFrameDelay( seconds );
    binder.Update( camera, seconds );
    Ogre::Root::getSingleton().renderOneFrame();
}

/*-------------------------------------------------------------------------*/

/** The particles that are in the air */
UInt32
CountParticles( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    UInt32 count = 0;
    Ogre::SceneManager::MovableObjectIterator i = sceneManager.getMovableObjectIterator( Ogre::ParticleSystemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
        count += (UInt32) static_cast< Ogre::ParticleSystem* >( i.getNext() )->getNumParticles();
    return count;
}

/*-------------------------------------------------------------------------*/

/** Loads the scene, draws it, and takes it down again. The first picture is kept, the others are compared with it */
void
DrawWholeScene( const CORE::CString& sceneName, bool isFirst, GUCEF::vector< Ogre::ColourValue >& pictures )
{GUCEF_TRACE;

    Ogre::Root& ogreRoot = Ogre::Root::getSingleton();
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/whole/out", "GucefVFS", WholeImportGroup, true );
    groups.initialiseResourceGroup( WholeImportGroup, false );
    Ogre::SceneManager* sceneManager = ogreRoot.createSceneManager( Ogre::ST_GENERIC, 1 );
    sceneManager->setForwardClustered( true, 16, 8, 24, 32, 8, 0, 0.5f, 60.0f );
    sceneManager->setShadowFarDistance( 40.0f );
    sceneManager->setShadowDirectionalLightExtrusionDistance( 40.0f );
    Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
    Ogre::SceneNode* staticRoot = sceneManager->getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
    Ogre::Camera* camera = sceneManager->createCamera( "WholeCamera" );
    camera->setPosition( 0.0f, 0.0f, 6.0f );
    camera->lookAt( 0.0f, 0.0f, 0.0f );
    camera->setFOVy( Ogre::Radian( 2.0f * atanf( 0.5f ) ) );
    camera->setAspectRatio( 1.0f );
    camera->setNearClipDistance( 0.1f );
    camera->setFarClipDistance( 1000.0f );
    Ogre::TextureGpuManager* textures = ogreRoot.getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* view = textures->createTexture( "WholeSceneView", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    view->setResolution( WholeViewSize, WholeViewSize );
    view->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    view->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    {
        TBinder binder;
        CWholeSceneImporter importer;
        binder.SetTarget( view, camera, WholeShadowNode );
        ASSERT_TRUE( binder.Load( sceneName, WholeImportGroup, WholeImportGroup ) );
        ASSERT_TRUE( binder.GetExtras().ImportMeshes() );
        CORE::CString problem;
        ASSERT_TRUE( importer.ImportScene( sceneName, WholeImportGroup, *sceneManager, *root, *staticRoot, problem ) );
        binder.Apply( *sceneManager, *root, staticRoot, &importer );
        for ( size_t p=0; p<binder.GetProblems().size(); ++p )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Whole scene: " << binder.GetProblems()[ p ] );
        ASSERT_TRUE( binder.GetProblems().empty() );
        ASSERT_TRUE( binder.GetLook().IsCreated() && GUCEF_NULL != binder.GetBakedLighting() && 1 == binder.GetSequenceCount() && WholeInstanceCount == binder.GetExtras().GetPrefabInstanceCount() );
        ASSERT_TRUE( 1 == PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs::Get( ogreRoot.getHlmsManager() )->GetDecals().GetCount() );
        for ( UInt32 frame=0; frame<4; ++frame )
        {
            DrawFrameAfter( binder, camera, 0.0f );
            textures->waitForStreamingCompletion();
        }
        ASSERT_TRUE( 1 == binder.GetExtras().GetParticleSystemCount() && 0 == CountParticles( *sceneManager ) );
        Ogre::Image2 image;
        image.convertFromTexture( view, 0, 0 );
        const Float32 places[ 8 ][ 2 ] = { { -2.0f, 1.2f }, { 1.6f, 1.2f }, { 2.0f, 1.2f }, { 0.0f, 2.6f }, { -2.0f, -1.5f }, { 3.0f, 3.0f }, { 0.0f, 0.3f }, { -3.2f, 0.0f } };
        for ( UInt32 p=0; p<8; ++p )
        {
            const Ogre::ColourValue colour = ColourAt( image, places[ p ][ 0 ], places[ p ][ 1 ] );
            if ( isFirst )
            {
                pictures.push_back( colour );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Whole scene: the colour of the place " << p << " is " << colour.r << " " << colour.g << " " << colour.b );
            }
            else
                ASSERT_TRUE( IsNearValue( colour.r, pictures[ p ].r, 0.02f ) && IsNearValue( colour.g, pictures[ p ].g, 0.02f ) && IsNearValue( colour.b, pictures[ p ].b, 0.02f ) );
        }
        if ( isFirst )
        {
            // the graph is blue, the unlit one red, green is added to it, the decal is green, and light falls on the wall and on the lightmapped square
            ASSERT_TRUE( pictures[ 0 ].b > pictures[ 0 ].r + 0.1f && pictures[ 0 ].b > pictures[ 0 ].g + 0.1f );
            ASSERT_TRUE( pictures[ 1 ].r > pictures[ 1 ].g + 0.3f && pictures[ 1 ].r > pictures[ 1 ].b + 0.3f );
            ASSERT_TRUE( pictures[ 2 ].g > pictures[ 1 ].g + 0.2f && IsNearValue( pictures[ 2 ].r, pictures[ 1 ].r, 0.05f ) );
            ASSERT_TRUE( pictures[ 4 ].g > pictures[ 4 ].r + 0.1f && pictures[ 4 ].g > pictures[ 4 ].b + 0.1f );
            ASSERT_TRUE( pictures[ 3 ].r > 0.2f && pictures[ 5 ].r > 0.1f && pictures[ 7 ].r > 0.1f );
        }
        // the clocks run: clips, particles, the sequence and the clouds
        for ( UInt32 frame=0; frame<8; ++frame )
            DrawFrameAfter( binder, camera, 0.25f );
        ASSERT_TRUE( CountParticles( *sceneManager ) > 0 );
        binder.Clear();
    }
    sceneManager->clearScene( true );
    ogreRoot.destroySceneManager( sceneManager );
    textures->destroyTexture( view );
    TBinder::DestroyResourceGroup( WholeImportGroup );
    // the warm up of the next load moves its particles by the time of the last frame
    Ogre::ControllerManager::getSingleton().setFrameDelay( 0.0f );
    ogreRoot.renderOneFrame();
    ogreRoot.renderOneFrame();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextWholeSceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.WholeScene" );

    CORE::CString sceneName;
    GUCEF_TESTFW_TESTCASE( "Whole scene: a scene with everything is cooked without an error" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", WholeCookerGroup ) );
        CAssetScene scene;
        const CORE::CString source = "work/whole/src/";
        ASSERT_TRUE( WriteTestPicture( source + "skin.png", 200, 150, 100, 255 ) && WriteTestPicture( source + "normal.png", 128, 128, 255, 255 ) &&
                     WriteTestPicture( source + "sign.png", 20, 200, 40, 255 ) && WriteTestPicture( source + "light.png", 255, 255, 255, 255 ) );
        BuildWholeScene( scene, "work/whole/src" );
        CConversionReport exportReport;
        exportReport.SelectAsset( "models/whole.fbx" );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, "work/whole/inter", "models/whole.fbx", exportReport ) );
        CCookSettings settings;
        settings.settings.SetAttribute( "instanceBatchOutput", CORE::CString( "expanded" ) );
        ASSERT_TRUE( WriteCookTestAsset( scene, "whole", "models/whole.fbx", settings ) );
        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "whole", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        sceneName = FindCookedFile( report, "work/whole/out", "whole.scene.json" );
        ASSERT_TRUE( !sceneName.IsNULLOrEmpty() );
        for ( size_t e=0; e<report.GetEntries().size(); ++e )
            for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Whole scene: cooked with the note " << report.GetEntries()[ e ].items[ i ].source << ": " << report.GetEntries()[ e ].items[ i ].message );
        UnloadCookTestPlugins( WholeCookerGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    if ( sceneName.IsNULLOrEmpty() )
        return;

    GUCEF_TESTFW_TESTCASE( "Whole scene: all of it is drawn together on OpenGL, looks the same after each load, and nothing of it is left behind by the loads after the first" )
    if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
        GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
    bool isReady = false;
    try
    {
        isReady = StartWholeSceneEngine();
        if ( isReady )
        {
            Ogre::Root& root = Ogre::Root::getSingleton();
            Ogre::ShadowNodeHelper::ShadowParamVec params;
            Ogre::ShadowNodeHelper::ShadowParam param;
            param.technique = Ogre::SHADOWMAP_FOCUSED;
            param.numPssmSplits = 0;
            param.atlasId = 0;
            param.resolution[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 512, 512 );
            param.atlasStart[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 0, 0 );
            param.supportedLightTypes = 0;
            param.addLightType( Ogre::Light::LT_DIRECTIONAL );
            params.push_back( param );
            Ogre::ShadowNodeHelper::createShadowNodeWithSettings( root.getCompositorManager2(), root.getRenderSystem()->getCapabilities(), WholeShadowNode, params, false );
            GUCEF::vector< Ogre::ColourValue > pictures;
            const CEngineCounts before;
            DrawWholeScene( sceneName, true, pictures );
            const CEngineCounts first;
            ASSERT_TRUE( first.datablocks == before.datablocks && first.v1Meshes == before.v1Meshes && first.meshes == before.meshes );
            for ( UInt32 pass=0; pass<4; ++pass )
            {
                DrawWholeScene( sceneName, false, pictures );
                const CEngineCounts counts;
                if ( !counts.IsSameAs( first ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Whole scene: after the first load " << first.ToString() << "; after the load " << pass + 2 << ": " << counts.ToString() );
                    ERRORHERE;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Whole scene: left are " << first.ToString() );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Whole scene: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    StopTestOgreNext( WholeEngineGroup );
    if ( !isReady )
        GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
