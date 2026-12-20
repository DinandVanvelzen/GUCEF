/*
 *  AssetWorkbenchStageOGRENEXT: the stage of the cook target "ogrenext"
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
#include <string.h>

#include <OgreRoot.h>
#include <OgreControllerManager.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreCamera.h>
#include <OgreVector3.h>
#include <OgreQuaternion.h>
#include <OgreHlms.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsDatablock.h>
#include <OgreResourceGroupManager.h>
#include <OgreColourValue.h>
#include <OgreImage2.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>
#include <OgrePixelFormatGpuUtils.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorNodeDef.h>
#include <OgreParticleSystem.h>
#include <OgreParticleSystemManager.h>
#include <Compositor/OgreCompositorWorkspace.h>
#include <Compositor/OgreCompositorWorkspaceDef.h>
#include <Compositor/Pass/PassClear/OgreCompositorPassClearDef.h>
#include <Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#define ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGELINEBUILDER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageScene.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMaterialPreview.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageLineSet.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageDebugOverlay.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageViewSlot.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageLightRig.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageShadows.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackdrop.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageViewListener.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageCaptureTarget.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 DegreesToRadians = 0.017453292519943295f;

/** The pixels between two views of a layout, and between a view and the edge of the surface where the layout leaves room */
const UInt32 ViewGapPixels = 2;

/** The colour of the surface between the views and around the frame of a photo */
const Float32 ViewGapColour[ 3 ] = { 0.07f, 0.075f, 0.09f };

/** The scene pass of the view of the index has this identifier plus one; the pass listener reads it */
const UInt32 NoViewPassIdentifier = 0;

/** The freezes of all stages of the process and the time factor that the first one found: the time factor belongs to the line, not to a stage */
UInt32 g_timeFreezes = 0;
Ogre::Real g_frozenTimeFactor = 1.0f;

/* what the bloom of a new stage starts with */
bool g_defaultBloomEnabled = false;
Float32 g_defaultBloomExposureEv = 0.0f;

/** The number that tells the render targets and workspace definitions of the stages of a process apart */
UInt32
NextStageSerial( void )
{GUCEF_TRACE;

    static UInt32 serial = 0;
    return ++serial;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextWorkbenchStage::COgreNextWorkbenchStage( COgreNextStageBackend& backend, const CORE::CString& name )
    : CIWorkbenchStage()
    , m_backend( backend )
    , m_name( name )
    , m_width( 0 )
    , m_height( 0 )
    , m_initialized( false )
    , m_dirty( true )
    , m_workspaceStale( true )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_transformNode( GUCEF_NULL )
    , m_contentNode( GUCEF_NULL )
    , m_renderTexture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_renderTextureName()
    , m_workspaceName()
    , m_generation( 0 )
    , m_layout( CWorkbenchViewLayout::MakeSingle() )
    , m_mainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE )
    , m_mainOrthoHeight( 0.0f )
    , m_controllerOrthoHeight( 1.0f )
    , m_frameAspect( 0.0f )
    , m_slots()
    , m_lightRig()
    , m_lights( GUCEF_NULL )
    , m_shadows( GUCEF_NULL )
    , m_backdrop( GUCEF_NULL )
    , m_viewListener( GUCEF_NULL )
    , m_lastController( GUCEF_NULL )
    , m_hasController( false )
    , m_gridVisible( true )
    , m_axesVisible( true )
    , m_gridUnit( 0.2f )
    , m_wireframe( false )
    , m_shadedMacroblocks()
    , m_captureFreezes( 0 )
    , m_captureTarget( GUCEF_NULL )
    , m_lineDatablockName()
    , m_lineSets()
    , m_debugOverlays()
    , m_gridSet( GUCEF_NULL )
    , m_axesSet( GUCEF_NULL )
    , m_appliedViewMasks()
    , m_models()
    , m_scenes()
    , m_materialPreviews()
    , m_bloomEnabled( g_defaultBloomEnabled )
    , m_bloomWarned( false )
    , m_bloom()
    , m_frozenParticles()
{GUCEF_TRACE;

    // the first of the seeded rigs lights a stage that no rig was set on
    CStageLightRig::MakeSeeded( 0, m_lightRig );
    m_bloom.SetExposureEv( g_defaultBloomExposureEv );
    m_backgroundColour[ 0 ] = 0.17f;
    m_backgroundColour[ 1 ] = 0.18f;
    m_backgroundColour[ 2 ] = 0.21f;
    m_backgroundColour[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextWorkbenchStage::~COgreNextWorkbenchStage()
{GUCEF_TRACE;

    // a freeze that nobody ended does not hold the time of the other stages
    while ( m_captureFreezes > 0 )
        EndCaptureFreeze();
    // the previews hold models and the scenes hold nodes: they go first, and what was not given back leaves the scene manager while it is there
    for ( size_t i=0; i<m_materialPreviews.size(); ++i )
        GUCEF_DELETE m_materialPreviews[ i ];
    m_materialPreviews.clear();
    for ( size_t i=0; i<m_scenes.size(); ++i )
        GUCEF_DELETE m_scenes[ i ];
    m_scenes.clear();
    for ( size_t i=0; i<m_models.size(); ++i )
        GUCEF_DELETE m_models[ i ];
    m_models.clear();
    Shutdown();
    GUCEF_DELETE m_lastController;
    m_lastController = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
COgreNextWorkbenchStage::GetResourceLocations( void ) const
{GUCEF_TRACE;

    return m_backend.GetResourceLocations();
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
COgreNextWorkbenchStage::GetSceneManager( void ) const
{GUCEF_TRACE;

    return m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreNextWorkbenchStage::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextWorkbenchStage::GetContentNode( void ) const
{GUCEF_TRACE;

    return m_contentNode;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextWorkbenchStage::GetRenderTexture( void ) const
{GUCEF_TRACE;

    return m_renderTexture;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorWorkspace*
COgreNextWorkbenchStage::GetWorkspace( void ) const
{GUCEF_TRACE;

    return m_workspace;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::Initialize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( m_initialized )
        return true;
    if ( 0 == width || 0 == height )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " cannot be made with the size " << width << " x " << height );
        return false;
    }

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getTextureGpuManager() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " cannot be made: OgreNext has no Root with a render system" );
        return false;
    }

    try
    {
        m_width = width;
        m_height = height;
        m_generation = NextStageSerial();
        const CORE::CString sceneManagerName = "AssetWorkbench/Stage/" + m_name + "/" + CORE::ToString( m_generation );
        const UInt32 workerThreads = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().GetSceneManagerWorkerThreads();
        m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, workerThreads, sceneManagerName.STL_String() );
        COgreNextStageViewSlot* mainSlot = GUCEF_NEW COgreNextStageViewSlot();
        m_slots.push_back( mainSlot );
        if ( !mainSlot->Initialize( *m_sceneManager, "Camera" ) )
        {
            Shutdown();
            return false;
        }
        m_camera = mainSlot->GetCamera();
        m_cameraNode = mainSlot->GetNode();
        m_transformNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_contentNode = m_transformNode->createChildSceneNode();

        if ( !MakeLineSets() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " draws no grid, axes and line sets" );

        m_lights = GUCEF_NEW COgreNextStageLightRig();
        if ( !m_lights->Initialize( *m_sceneManager ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " has no lights" );
        }
        else
        {
            m_lights->SetRig( m_lightRig );
        }
        m_shadows = GUCEF_NEW COgreNextStageShadows();
        ApplyShadows();
        m_backdrop = GUCEF_NEW COgreNextStageBackdrop();
        if ( !m_backdrop->Initialize( *m_sceneManager, m_name + "/" + CORE::ToString( m_generation ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " draws no background" );
        }
        m_viewListener = GUCEF_NEW COgreNextStageViewListener( *this );

        if ( !MakeRenderTexture() )
        {
            Shutdown();
            return false;
        }
        m_initialized = true;
        // the camera of OgreNext starts with its near plane at 100 units; a stage starts with a near plane that shows content of unit size
        m_camera->setNearClipDistance( 0.1f );
        m_camera->setFarClipDistance( 1000.0f );
        mainSlot->GetCameraState().SetNearClip( 0.1f );
        mainSlot->GetCameraState().SetFarClip( 1000.0f );
        EnsureViewSlots( m_layout.GetCellCount() );
        UpdateViewRects();
        ApplyCameraSettings();
        UpdateBackdrop();
        m_workspaceStale = true;
        m_dirty = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " cannot be made: " << e.getFullDescription() );
    }
    Shutdown();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager && GUCEF_NULL == m_renderTexture && GUCEF_NULL == m_workspace )
    {
        m_initialized = false;
        return;
    }

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // the nodes of the scenes and the items of the models go with the scene manager: they leave it first
    for ( size_t i=0; i<m_scenes.size(); ++i )
        m_scenes[ i ]->OnStageShutdown();
    for ( size_t i=0; i<m_models.size(); ++i )
        m_models[ i ]->OnStageShutdown();
    ReleaseLineSets();
    ReleaseCaptureTarget();
    ReleaseWorkspace();
    if ( GUCEF_NULL != m_shadows )
        m_shadows->Release();
    GUCEF_DELETE m_shadows;
    m_shadows = GUCEF_NULL;
    GUCEF_DELETE m_viewListener;
    m_viewListener = GUCEF_NULL;
    if ( GUCEF_NULL != m_backdrop )
        m_backdrop->Release();
    GUCEF_DELETE m_backdrop;
    m_backdrop = GUCEF_NULL;
    if ( GUCEF_NULL != m_lights )
        m_lights->Release();
    GUCEF_DELETE m_lights;
    m_lights = GUCEF_NULL;
    for ( size_t i=0; i<m_slots.size(); ++i )
    {
        m_slots[ i ]->Release();
        GUCEF_DELETE m_slots[ i ];
    }
    m_slots.clear();
    ReleaseRenderTexture();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root && GUCEF_NULL != m_sceneManager )
    {
        try
        {
            root->destroySceneManager( m_sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The scene manager of the stage " << m_name << " cannot be destroyed: " << e.getFullDescription() );
        }
    }
    m_sceneManager = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_cameraNode = GUCEF_NULL;
    m_transformNode = GUCEF_NULL;
    m_contentNode = GUCEF_NULL;
    m_initialized = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_initialized;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::MakeRenderTexture( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;
    Ogre::TextureGpuManager* textureManager = root->getRenderSystem()->getTextureGpuManager();
    if ( GUCEF_NULL == textureManager )
        return false;

    const Ogre::RenderSystemCapabilities* capabilities = root->getRenderSystem()->getCapabilities();
    if ( GUCEF_NULL != capabilities && ( m_width > capabilities->getMaximumResolution2D() || m_height > capabilities->getMaximumResolution2D() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " cannot have a surface of " << m_width << " x " << m_height
            << ": the render system draws up to " << capabilities->getMaximumResolution2D() << " pixels in one direction" );
        return false;
    }

    m_renderTextureName = "AssetWorkbench/StageTarget/" + m_name + "/" + CORE::ToString( m_generation ) + "/" + CORE::ToString( m_width ) + "x" + CORE::ToString( m_height );
    m_renderTexture = textureManager->createTexture( m_renderTextureName.STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                                     Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    if ( GUCEF_NULL == m_renderTexture )
        return false;
    m_renderTexture->setResolution( m_width, m_height );
    m_renderTexture->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    m_renderTexture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    textureManager->waitForStreamingCompletion();
    if ( Ogre::GpuResidency::Resident != m_renderTexture->getResidencyStatus() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The surface of the stage " << m_name << " is not resident on the GPU" );
        ReleaseRenderTexture();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ReleaseRenderTexture( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != m_renderTexture && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() && GUCEF_NULL != root->getRenderSystem()->getTextureGpuManager() )
    {
        try
        {
            root->getRenderSystem()->getTextureGpuManager()->destroyTexture( m_renderTexture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The surface of the stage " << m_name << " cannot be destroyed: " << e.getFullDescription() );
        }
    }
    m_renderTexture = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::MakeWorkspace( void )
{GUCEF_TRACE;

    ReleaseWorkspace();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == m_sceneManager || GUCEF_NULL == m_renderTexture )
        return false;

    try
    {
        Ogre::CompositorManager2* manager = root->getCompositorManager2();
        m_workspaceName = "AssetWorkbench/StageWorkspace/" + CORE::ToString( m_generation ) + "/" + CORE::ToString( m_width ) + "x" + CORE::ToString( m_height )
                        + "/" + CORE::ToString( NextStageSerial() );

        // the surface is cleared to one colour; every view is a scene pass into the rectangle of the view over it. Where the views do not
        // take all of the surface the clear colour is the colour of the gap and the views are filled with the background first
        const UInt32 viewCount = (UInt32) m_slots.size();
        Ogre::CompositorNodeDef* nodeDef = manager->addNodeDefinition( ( m_workspaceName + "/Node" ).STL_String() );
        nodeDef->addTextureSourceName( "StageTarget", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
        const bool withBloom = PrepareBloom( m_bloom, m_workspaceName );
        nodeDef->setNumTargetPass( 1 + ( withBloom ? PLUGINGLUE::OGRENEXT::COgreNextBloom::GetTargetPassCount() : 0 ) );
        if ( withBloom )
            m_bloom.AddTextures( *nodeDef );
        Ogre::CompositorTargetDef* targetDef = nodeDef->addTargetPass( withBloom ? PLUGINGLUE::OGRENEXT::COgreNextBloom::SceneTextureName : "StageTarget" );
        targetDef->setNumPasses( 1 + viewCount );

        const bool gaps = HasViewGaps();
        Ogre::CompositorPassClearDef* clearPass = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
        clearPass->mIdentifier = NoViewPassIdentifier;
        if ( gaps )
            clearPass->setAllClearColours( COgreNextWorkbenchDatablocks::FromDisplay( ViewGapColour[ 0 ], ViewGapColour[ 1 ], ViewGapColour[ 2 ] ) );
        else
            clearPass->setAllClearColours( COgreNextWorkbenchDatablocks::FromDisplay( m_backgroundColour[ 0 ], m_backgroundColour[ 1 ], m_backgroundColour[ 2 ] ) );
        clearPass->setBuffersToClear( Ogre::RenderPassDescriptor::Colour0 | Ogre::RenderPassDescriptor::Depth );

        const Float32 width = (Float32) m_width;
        const Float32 height = (Float32) m_height;
        m_appliedViewMasks.clear();
        for ( UInt32 i=0; i<viewCount; ++i )
        {
            const COgreNextStageViewSlot& slot = *m_slots[ i ];
            Ogre::CompositorPassSceneDef* scenePass = static_cast< Ogre::CompositorPassSceneDef* >( targetDef->addPass( Ogre::PASS_SCENE ) );
            scenePass->mIdentifier = i + 1;
            scenePass->setAllLoadActions( Ogre::LoadAction::Load );
            scenePass->mLoadActionDepth = Ogre::LoadAction::Load;
            // the next view draws into the same surface and loads what this one leaves in the depth buffer
            scenePass->mStoreActionDepth = i + 1 < viewCount ? Ogre::StoreAction::Store : Ogre::StoreAction::DontCare;
            scenePass->mStoreActionStencil = Ogre::StoreAction::DontCare;
            scenePass->mVpRect[ 0 ].mVpLeft = (Float32) slot.GetLeft() / width;
            scenePass->mVpRect[ 0 ].mVpTop = (Float32) slot.GetTop() / height;
            scenePass->mVpRect[ 0 ].mVpWidth = (Float32) slot.GetWidth() / width;
            scenePass->mVpRect[ 0 ].mVpHeight = (Float32) slot.GetHeight() / height;
            scenePass->mVpRect[ 0 ].mVpScissorLeft = scenePass->mVpRect[ 0 ].mVpLeft;
            scenePass->mVpRect[ 0 ].mVpScissorTop = scenePass->mVpRect[ 0 ].mVpTop;
            scenePass->mVpRect[ 0 ].mVpScissorWidth = scenePass->mVpRect[ 0 ].mVpWidth;
            scenePass->mVpRect[ 0 ].mVpScissorHeight = scenePass->mVpRect[ 0 ].mVpHeight;
            scenePass->mCameraName = Ogre::IdString( slot.GetCameraName().STL_String() );
            const UInt32 mask = GetViewVisibilityMask( i );
            m_appliedViewMasks.push_back( mask );
            scenePass->setVisibilityMask( mask );
            if ( GUCEF_NULL != m_shadows && !m_shadows->GetNodeName().IsNULLOrEmpty() )
                scenePass->mShadowNode = Ogre::IdString( m_shadows->GetNodeName().STL_String() );
        }
        if ( withBloom )
            m_bloom.AddPasses( *nodeDef, "StageTarget" );

        Ogre::CompositorWorkspaceDef* workspaceDef = manager->addWorkspaceDefinition( m_workspaceName.STL_String() );
        workspaceDef->connectExternal( 0, nodeDef->getName(), 0 );

        m_workspace = manager->addWorkspace( m_sceneManager, m_renderTexture, m_camera, m_workspaceName.STL_String(), false );
        m_workspaceStale = GUCEF_NULL == m_workspace;
        if ( GUCEF_NULL != m_workspace && GUCEF_NULL != m_viewListener )
            m_workspace->addListener( m_viewListener );
        return GUCEF_NULL != m_workspace;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The workspace of the stage " << m_name << " cannot be made: " << e.getFullDescription() );
    }
    ReleaseWorkspace();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ReleaseWorkspace( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root && !m_workspaceName.IsNULLOrEmpty() )
    {
        try
        {
            Ogre::CompositorManager2* manager = root->getCompositorManager2();
            if ( GUCEF_NULL != m_workspace )
            {
                if ( GUCEF_NULL != m_viewListener )
                    m_workspace->removeListener( m_viewListener );
                m_backend.ForgetWorkspace( *m_workspace );
                manager->removeWorkspace( m_workspace );
            }
            if ( manager->hasWorkspaceDefinition( m_workspaceName.STL_String() ) )
                manager->removeWorkspaceDefinition( m_workspaceName.STL_String() );
            if ( manager->hasNodeDefinition( ( m_workspaceName + "/Node" ).STL_String() ) )
                manager->removeNodeDefinition( ( m_workspaceName + "/Node" ).STL_String() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The workspace of the stage " << m_name << " cannot be removed: " << e.getFullDescription() );
        }
    }
    m_workspace = GUCEF_NULL;
    m_bloom.Release();
    m_workspaceName.Clear();
    m_workspaceStale = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::PrepareBloom( PLUGINGLUE::OGRENEXT::COgreNextBloom& bloom, const CORE::CString& prefix )
{GUCEF_TRACE;

    if ( !m_bloomEnabled )
        return false;
    CORE::CString problem;
    if ( bloom.Prepare( prefix + "/Bloom", problem ) )
        return true;
    if ( !m_bloomWarned )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " draws without bloom: " << problem );
    m_bloomWarned = true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetDefaultBloomEnabled( bool enabled )
{GUCEF_TRACE;

    g_defaultBloomEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetDefaultBloomExposureEv( Float32 exposureEv )
{GUCEF_TRACE;

    g_defaultBloomExposureEv = exposureEv;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::COgreNextBloom&
COgreNextWorkbenchStage::GetBloom( void )
{GUCEF_TRACE;

    return m_bloom;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsBloomEnabled( void ) const
{GUCEF_TRACE;

    return m_bloomEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetBloomEnabled( bool enabled )
{GUCEF_TRACE;

    if ( m_bloomEnabled == enabled )
        return;
    m_bloomEnabled = enabled;
    m_bloomWarned = false;
    m_workspaceStale = true;
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::UpdateViewRects( void )
{GUCEF_TRACE;

    const UInt32 cells = m_layout.GetCellCount();
    if ( m_slots.size() < cells || 0 == m_width || 0 == m_height )
        return;
    const bool several = cells > 1;
    // the photo frame: the single view is the largest rectangle of the aspect of the photo, in the middle
    const bool framed = !several && m_frameAspect > 0.0f;

    for ( UInt32 i=0; i<cells; ++i )
    {
        const CWorkbenchViewLayout::SCell& cell = m_layout.GetCell( i );

        // the pixels of the view: the edges between two views are given back half the gap each
        const Float32 right = cell.left + cell.width;
        const Float32 bottom = cell.top + cell.height;
        UInt32 left = (UInt32) ( cell.left * (Float32) m_width + 0.5f );
        UInt32 top = (UInt32) ( cell.top * (Float32) m_height + 0.5f );
        UInt32 rightPixel = (UInt32) ( right * (Float32) m_width + 0.5f );
        UInt32 bottomPixel = (UInt32) ( bottom * (Float32) m_height + 0.5f );
        if ( several )
        {
            if ( cell.left > 0.001f ) left += ViewGapPixels / 2;
            if ( cell.top > 0.001f ) top += ViewGapPixels / 2;
            if ( right < 0.999f ) rightPixel -= ViewGapPixels / 2;
            if ( bottom < 0.999f ) bottomPixel -= ViewGapPixels / 2;
        }
        if ( framed )
        {
            // the largest rectangle of the aspect of the photo, in the middle of the surface
            const Float32 surfaceAspect = (Float32) m_width / (Float32) m_height;
            UInt32 frameWidth = m_width;
            UInt32 frameHeight = m_height;
            if ( m_frameAspect > surfaceAspect )
                frameHeight = (UInt32) ( (Float32) m_width / m_frameAspect + 0.5f );
            else
                frameWidth = (UInt32) ( (Float32) m_height * m_frameAspect + 0.5f );
            frameWidth = frameWidth < 1 ? 1 : frameWidth;
            frameHeight = frameHeight < 1 ? 1 : frameHeight;
            left = ( m_width - frameWidth ) / 2;
            top = ( m_height - frameHeight ) / 2;
            rightPixel = left + frameWidth;
            bottomPixel = top + frameHeight;
        }
        if ( rightPixel > m_width ) rightPixel = m_width;
        if ( bottomPixel > m_height ) bottomPixel = m_height;
        if ( rightPixel <= left ) rightPixel = left + 1;
        if ( bottomPixel <= top ) bottomPixel = top + 1;
        m_slots[ i ]->SetRect( left, top, rightPixel - left, bottomPixel - top );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ApplyCameraSettings( void )
{GUCEF_TRACE;

    if ( m_slots.empty() || GUCEF_NULL == m_camera )
        return;
    for ( size_t i=0; i<m_slots.size(); ++i )
        m_slots[ i ]->GetCamera()->setAspectRatio( m_slots[ i ]->GetAspect() );

    COgreNextStageViewSlot& main = *m_slots[ 0 ];
    if ( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == m_mainProjection )
    {
        m_camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        m_camera->setOrthoWindowHeight( GetMainOrthoHeight() );
    }
    else
    {
        m_camera->setProjectionType( Ogre::PT_PERSPECTIVE );
    }
    main.GetCameraState().SetProjection( m_mainProjection );
    main.GetCameraState().SetOrthoHeight( GetMainOrthoHeight() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::Resize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;
    if ( 0 == width || 0 == height )
        return false;
    if ( width == m_width && height == m_height )
        return true;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // the surface is made again: the workspace that draws into the old one goes first
    ReleaseWorkspace();
    ReleaseRenderTexture();
    const UInt32 oldWidth = m_width;
    const UInt32 oldHeight = m_height;
    m_width = width;
    m_height = height;
    try
    {
        if ( !MakeRenderTexture() )
        {
            m_width = oldWidth;
            m_height = oldHeight;
            if ( !MakeRenderTexture() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " has no surface after the change of its size" );
                Shutdown();
            }
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " cannot take another size: " << e.getFullDescription() );
        Shutdown();
        return false;
    }
    UpdateViewRects();
    ApplyCameraSettings();
    UpdateBackdrop();
    m_workspaceStale = true;
    m_dirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextWorkbenchStage::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::Render( void )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    ApplyLetterFades();
    if ( m_workspaceStale || GUCEF_NULL == m_workspace )
    {
        if ( !MakeWorkspace() )
            return false;
    }
    if ( !m_backend.QueueWorkspaceForFrame( *m_workspace ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " is not drawn: no frame of the backend of the cook target "
            << COgreNextStageBackend::CookTarget << " is under way" );
        return false;
    }
    m_dirty = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsDirty( void ) const
{GUCEF_TRACE;

    return m_dirty;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::MarkDirty( void )
{GUCEF_TRACE;

    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::ReadPixels( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_renderTexture )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        Ogre::Image2 image;
        image.convertFromTexture( m_renderTexture, 0, 0 );
        const UInt32 width = image.getWidth();
        const UInt32 height = image.getHeight();
        if ( 0 == width || 0 == height )
        {
            pixels.Unlink();
            return false;
        }
        pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );

        // the bytes R, G, B, A in memory, as the pixel map has them
        Ogre::TextureBox source = image.getData( 0 );
        Ogre::TextureBox destination( width, height, 1, 1, 4, width * 4, (size_t) width * height * 4 );
        destination.data = pixels->GetDataPtr();
        // the values of the display, as the surface stores them: the conversion does not decode them
        Ogre::PixelFormatGpuUtils::bulkPixelConversion( source, Ogre::PixelFormatGpuUtils::getEquivalentLinear( image.getPixelFormat() ), destination, Ogre::PFG_RGBA8_UNORM, false );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The picture of " << m_name << " cannot be read back: " << e.getFullDescription() );
    }
    pixels.Unlink();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetContentTransform( const Float32 rotationDegrees[ 3 ], const Float32 offset[ 3 ], Float32 scale, const Float32 pivot[ 3 ] )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_transformNode || !( scale > 0.0f ) )
        return;
    const Ogre::Quaternion orientation = Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 2 ] ), Ogre::Vector3::UNIT_Z ) *
                                         Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 1 ] ), Ogre::Vector3::UNIT_Y ) *
                                         Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 0 ] ), Ogre::Vector3::UNIT_X );
    const Ogre::Vector3 about( pivot[ 0 ], pivot[ 1 ], pivot[ 2 ] );
    m_transformNode->setOrientation( orientation );
    m_transformNode->setScale( scale, scale, scale );
    m_transformNode->setPosition( about + Ogre::Vector3( offset[ 0 ], offset[ 1 ], offset[ 2 ] ) - orientation * ( about * scale ) );
    PlaceStaticScenes();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ResetContentTransform( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_transformNode )
        return;
    m_transformNode->setOrientation( Ogre::Quaternion::IDENTITY );
    m_transformNode->setScale( Ogre::Vector3::UNIT_SCALE );
    m_transformNode->setPosition( Ogre::Vector3::ZERO );
    PlaceStaticScenes();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::PlaceStaticScenes( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_scenes.size(); ++i )
        m_scenes[ i ]->PlaceStaticPart();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::GetContentToWorld( MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    transform = MATH::CTTransform3D< Float32 >();
    if ( GUCEF_NULL == m_transformNode )
        return;

    // the transform node hangs on the root node, which does not move: its own values are the ones in the world, also before the
    // scene graph is derived in a frame
    const Ogre::Vector3 position = m_transformNode->getPosition();
    const Ogre::Quaternion orientation = m_transformNode->getOrientation();
    const Ogre::Vector3 scale = m_transformNode->getScale();
    transform.position = MATH::CTVector3D< Float32 >( position.x, position.y, position.z );
    transform.rotation = MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w );
    transform.scale = MATH::CTVector3D< Float32 >( scale.x, scale.y, scale.z );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::GetContentBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& worldBounds ) const
{GUCEF_TRACE;

    worldBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    bool any = false;
    for ( size_t i=0; i<m_models.size(); ++i )
    {
        GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
        if ( !m_models[ i ]->GetWorldBounds( box ) )
            continue;
        if ( !any )
        {
            worldBounds = box;
            any = true;
            continue;
        }
        if ( box.min.x < worldBounds.min.x ) worldBounds.min.x = box.min.x;
        if ( box.min.y < worldBounds.min.y ) worldBounds.min.y = box.min.y;
        if ( box.min.z < worldBounds.min.z ) worldBounds.min.z = box.min.z;
        if ( box.max.x > worldBounds.max.x ) worldBounds.max.x = box.max.x;
        if ( box.max.y > worldBounds.max.y ) worldBounds.max.y = box.max.y;
        if ( box.max.z > worldBounds.max.z ) worldBounds.max.z = box.max.z;
    }
    for ( size_t i=0; i<m_scenes.size(); ++i )
    {
        GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
        if ( !m_scenes[ i ]->GetWorldBounds( box ) )
            continue;
        worldBounds = any ? worldBounds.Merged( box ) : box;
        any = true;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::CollectContentInfo( CStageContentInfo& info ) const
{GUCEF_TRACE;

    SMeshStatistics sum = info.GetStatistics();
    UInt32 meshCount = info.GetMeshCount();
    GUCEF::set< const void* > counted;
    for ( size_t i=0; i<m_models.size(); ++i )
    {
        const COgreNextStageModel* model = m_models[ i ];
        if ( !model->IsLoaded() || !counted.insert( model->GetMesh().get() ).second )
            continue;
        SMeshStatistics one;
        model->GetStatistics( one );
        const bool first = 0 == meshCount;
        ++meshCount;
        sum.subMeshCount += one.subMeshCount;
        sum.vertexCount += one.vertexCount;
        sum.triangleCount += one.triangleCount;
        sum.boneCount += one.boneCount;
        sum.animationCount += one.animationCount;
        sum.materialCount += one.materialCount;
        sum.textureCount += one.textureCount;
        sum.textureMemory += one.textureMemory;
        if ( one.lodLevelCount > sum.lodLevelCount )
            sum.lodLevelCount = one.lodLevelCount;
        if ( one.uvSetCount > sum.uvSetCount )
            sum.uvSetCount = one.uvSetCount;
        sum.hasNormals = first ? one.hasNormals : sum.hasNormals && one.hasNormals;
        sum.hasTangents = first ? one.hasTangents : sum.hasTangents && one.hasTangents;
        sum.hasVertexColours = sum.hasVertexColours || one.hasVertexColours;
        sum.hasSkeleton = sum.hasSkeleton || one.hasSkeleton;
        if ( one.boundingRadius > sum.boundingRadius )
            sum.boundingRadius = one.boundingRadius;
    }
    info.SetStatistics( sum );
    info.SetMeshCount( meshCount );
    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
    GetContentBounds( bounds );
    if ( !bounds.IsEmpty() )
    {
        info.SetHasBounds( true );
        info.SetBounds( bounds );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ApplyController( const COrbitController& controller )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    RememberController( controller );

    const COrbitController::SVector3 eye = controller.GetEye();
    COrbitController::SVector3 forward, right, up;
    controller.GetBasis( forward, right, up );
    const COrbitController::SVector3& target = controller.GetTarget();

    // the camera looks along its negative z axis, with the x axis to the right and the y axis up
    const Ogre::Quaternion orientation( Ogre::Vector3( right.x, right.y, right.z ), Ogre::Vector3( up.x, up.y, up.z ), Ogre::Vector3( -forward.x, -forward.y, -forward.z ) );
    m_controllerOrthoHeight = 2.0f * controller.GetDistance() * tanf( 0.5f * controller.GetFieldOfView() * DegreesToRadians );

    // the main view and the other perspective views follow the controller, the orthographic views look at the same point from their side
    for ( size_t i=0; i<m_slots.size(); ++i )
    {
        COgreNextStageViewSlot& slot = *m_slots[ i ];
        if ( 0 == i || CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == m_layout.GetCell( (UInt32) i ).projection )
        {
            slot.GetNode()->setPosition( eye.x, eye.y, eye.z );
            slot.GetNode()->setOrientation( orientation );
            slot.GetCamera()->setFOVy( Ogre::Degree( controller.GetFieldOfView() ) );
            slot.GetCamera()->setNearClipDistance( controller.GetNearClipDistance() );
            slot.GetCamera()->setFarClipDistance( controller.GetFarClipDistance() );
            if ( i > 0 )
                slot.GetCamera()->setProjectionType( Ogre::PT_PERSPECTIVE );

            CStageCameraState& state = slot.GetCameraState();
            state.SetPosition( MATH::CTVector3D< Float32 >( eye.x, eye.y, eye.z ) );
            state.SetOrientation( MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w ) );
            state.SetFieldOfViewDegrees( controller.GetFieldOfView() );
            state.SetNearClip( controller.GetNearClipDistance() );
            state.SetFarClip( controller.GetFarClipDistance() );
            if ( i > 0 )
            {
                state.SetProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
                state.SetOrthoHeight( m_controllerOrthoHeight );
            }
        }
        else
        {
            PositionOrthographic( (UInt32) i, controller );
        }
    }
    ApplyCameraSettings();

    if ( GUCEF_NULL != m_lights )
    {
        const COrbitController::SVector3& centre = controller.GetBoundsCenter();
        const Float32 lightTarget[ 3 ] = { target.x, target.y, target.z };
        const Float32 lightCentre[ 3 ] = { centre.x, centre.y, centre.z };
        m_lights->SetFocus( lightTarget, lightCentre, controller.GetBoundsRadius() );
        // the lights follow the camera of the main view until a pass of another view draws
        m_lights->TurnCameraRig( orientation.x, orientation.y, orientation.z, orientation.w );
    }
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::RememberController( const COrbitController& controller )
{GUCEF_TRACE;

    // the remembered one is applied again after a change of the layout: the bounds would frame it anew while it is read
    if ( &controller == m_lastController )
        return;
    if ( GUCEF_NULL == m_lastController )
        m_lastController = GUCEF_NEW COrbitController();
    COrbitController& copy = *m_lastController;
    // the bounds frame the view and reset the far clip plane: they go first
    copy.SetFieldOfView( controller.GetFieldOfView() );
    copy.SetAspectRatio( controller.GetAspectRatio() );
    if ( controller.HasBoundsBox() )
        copy.SetBoundsBox( controller.GetBoundsMinimum(), controller.GetBoundsMaximum(), controller.GetFillFraction(), controller.IsBoxCentredOnCovered() );
    else
        copy.SetBounds( controller.GetBoundsCenter(), controller.GetBoundsRadius() );
    copy.SetMinimumFarClip( controller.GetMinimumFarClip() );
    copy.SetAngles( controller.GetYaw(), controller.GetPitch() );
    copy.SetDistance( controller.GetDistance() );
    copy.SetTarget( controller.GetTarget() );
    m_hasController = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::PositionOrthographic( UInt32 viewIndex, const COrbitController& controller )
{GUCEF_TRACE;

    COgreNextStageViewSlot& slot = *m_slots[ viewIndex ];
    // a box is looked at from its middle: the target of the perspective camera is moved to centre what the box covers in that view
    const COrbitController::SVector3& target = controller.IsBoxCentredOnCovered() ? controller.GetBoundsCenter() : controller.GetTarget();
    const Float32 radius = controller.GetBoundsRadius();

    // the axes the camera looks along, to its right and up; a picture from the front looks down -z with +x to the right, from the
    // side down -x with -z to the right, from the top down -y with +x to the right and -z up
    Ogre::Vector3 forward( 0.0f, 0.0f, -1.0f ), right( 1.0f, 0.0f, 0.0f ), up( 0.0f, 1.0f, 0.0f );
    switch ( m_layout.GetCell( viewIndex ).direction )
    {
        case CWorkbenchViewLayout::DIRECTION_SIDE:  { forward = Ogre::Vector3( -1.0f, 0.0f, 0.0f ); right = Ogre::Vector3( 0.0f, 0.0f, -1.0f ); break; }
        case CWorkbenchViewLayout::DIRECTION_TOP:   { forward = Ogre::Vector3( 0.0f, -1.0f, 0.0f ); up = Ogre::Vector3( 0.0f, 0.0f, -1.0f ); break; }
        default:                                    { break; }
    }
    const Ogre::Vector3 center( target.x, target.y, target.z );
    const Ogre::Vector3 eye = center - forward * ( 4.0f * radius );
    const Ogre::Quaternion orientation( right, up, -forward );
    slot.GetNode()->setPosition( eye );
    slot.GetNode()->setOrientation( orientation );

    // the extent holds the whole sphere of the bounds, whatever the shape of the view is, and does not follow the zoom of the perspective view
    const Float32 aspect = slot.GetAspect();
    Float32 extent = 2.0f * radius * 1.12f;
    if ( aspect < 1.0f )
        extent /= aspect;
    if ( controller.HasBoundsBox() )
    {
        // a box: the sides that this view shows decide, and the box fills the part of the view that the controller asks for
        const COrbitController::SVector3& low = controller.GetBoundsMinimum();
        const COrbitController::SVector3& high = controller.GetBoundsMaximum();
        const Float32 size[ 3 ] = { high.x - low.x, high.y - low.y, high.z - low.z };
        const Float32 width = fabsf( right.x ) * size[ 0 ] + fabsf( right.y ) * size[ 1 ] + fabsf( right.z ) * size[ 2 ];
        const Float32 height = fabsf( up.x ) * size[ 0 ] + fabsf( up.y ) * size[ 1 ] + fabsf( up.z ) * size[ 2 ];
        const Float32 fill = controller.GetFillFraction();
        const Float32 fromHeight = height / fill;
        const Float32 fromWidth = width / ( fill * aspect );
        extent = fromHeight > fromWidth ? fromHeight : fromWidth;
        if ( extent < 1e-5f )
            extent = 1e-5f;
    }
    Ogre::Camera* camera = slot.GetCamera();
    camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
    camera->setOrthoWindowHeight( extent );
    camera->setAspectRatio( aspect );
    camera->setNearClipDistance( 0.5f * radius );
    camera->setFarClipDistance( 8.0f * radius );

    CStageCameraState& state = slot.GetCameraState();
    state.SetPosition( MATH::CTVector3D< Float32 >( eye.x, eye.y, eye.z ) );
    state.SetOrientation( MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w ) );
    state.SetProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC );
    state.SetFieldOfViewDegrees( controller.GetFieldOfView() );
    state.SetOrthoHeight( extent );
    state.SetNearClip( 0.5f * radius );
    state.SetFarClip( 8.0f * radius );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetMainProjection( CWorkbenchViewLayout::EProjection projection, Float32 orthoHeight )
{GUCEF_TRACE;

    m_mainProjection = projection;
    m_mainOrthoHeight = orthoHeight;
    ApplyCameraSettings();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchViewLayout::EProjection
COgreNextWorkbenchStage::GetMainProjection( void ) const
{GUCEF_TRACE;

    return m_mainProjection;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextWorkbenchStage::GetMainOrthoHeight( void ) const
{GUCEF_TRACE;

    const Float32 height = m_mainOrthoHeight > 0.0f ? m_mainOrthoHeight : m_controllerOrthoHeight;
    return height > 1e-6f ? height : 1e-6f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetViewFrameAspect( Float32 aspect )
{GUCEF_TRACE;

    if ( aspect < 0.0f )
        aspect = 0.0f;
    if ( aspect == m_frameAspect )
        return;
    m_frameAspect = aspect;
    UpdateViewRects();
    ApplyCameraSettings();
    UpdateBackdrop();
    m_workspaceStale = true;
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextWorkbenchStage::GetViewFrameAspect( void ) const
{GUCEF_TRACE;

    return m_frameAspect;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::SetViewLayout( const CWorkbenchViewLayout& layout )
{GUCEF_TRACE;

    if ( !m_initialized || 0 == layout.GetCellCount() || CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != layout.GetCell( 0 ).projection )
        return false;
    if ( layout == m_layout )
        return true;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // the workspace draws with the cameras of the views: it goes before they change
    ReleaseWorkspace();
    if ( !EnsureViewSlots( layout.GetCellCount() ) )
        return false;
    m_layout = layout;
    UpdateViewRects();
    ApplyCameraSettings();
    if ( m_hasController )
        ApplyController( *m_lastController );
    UpdateBackdrop();
    m_workspaceStale = true;
    m_dirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchViewLayout&
COgreNextWorkbenchStage::GetViewLayout( void ) const
{GUCEF_TRACE;

    return m_layout;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetViewCount( void ) const
{GUCEF_TRACE;

    return m_layout.GetCellCount();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::SetViewDisplay( UInt32 viewIndex, bool showGrid, bool showAxes, bool showBounds )
{GUCEF_TRACE;

    if ( !m_layout.SetCellDisplay( viewIndex, showGrid, showAxes, showBounds ) )
        return false;
    UpdateViewMask();
    m_dirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::GetViewRect( UInt32 viewIndex, UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    if ( !m_initialized || viewIndex >= m_layout.GetCellCount() || viewIndex >= (UInt32) m_slots.size() )
        return false;
    left = m_slots[ viewIndex ]->GetLeft();
    top = m_slots[ viewIndex ]->GetTop();
    width = m_slots[ viewIndex ]->GetWidth();
    height = m_slots[ viewIndex ]->GetHeight();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::GetViewCamera( UInt32 viewIndex, CStageCameraState& camera ) const
{GUCEF_TRACE;

    if ( !m_initialized || viewIndex >= m_layout.GetCellCount() || viewIndex >= (UInt32) m_slots.size() )
        return false;
    camera = m_slots[ viewIndex ]->GetCameraState();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::GetPickRay( const COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                                     GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    if ( 0 == surfaceWidth || 0 == surfaceHeight || 0 == GetWidth() || 0 == GetHeight() )
        return false;

    // the middle of the pixel, in the pixels of the picture of the stage
    const Float32 x = ( (Float32) surfaceX + 0.5f ) * (Float32) GetWidth() / (Float32) surfaceWidth;
    const Float32 y = ( (Float32) surfaceY + 0.5f ) * (Float32) GetHeight() / (Float32) surfaceHeight;
    for ( UInt32 i=0; i<GetViewCount(); ++i )
    {
        UInt32 left = 0, top = 0, width = 0, height = 0;
        if ( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != GetViewLayout().GetCell( i ).projection || !GetViewRect( i, left, top, width, height ) )
            continue;
        if ( x < (Float32) left || x >= (Float32) ( left + width ) || y < (Float32) top || y >= (Float32) ( top + height ) )
            continue;
        return controller.GetPickRay( x - (Float32) left, y - (Float32) top, width, height, ray );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetBackgroundColour( Float32 red, Float32 green, Float32 blue, Float32 alpha )
{GUCEF_TRACE;

    if ( red == m_backgroundColour[ 0 ] && green == m_backgroundColour[ 1 ] && blue == m_backgroundColour[ 2 ] && alpha == m_backgroundColour[ 3 ] )
        return;
    m_backgroundColour[ 0 ] = red;
    m_backgroundColour[ 1 ] = green;
    m_backgroundColour[ 2 ] = blue;
    m_backgroundColour[ 3 ] = alpha < 0.0f ? 0.0f : ( alpha > 1.0f ? 1.0f : alpha );
    UpdateBackdrop();
    m_workspaceStale = true;
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::GetBackgroundColour( Float32& red, Float32& green, Float32& blue, Float32& alpha ) const
{GUCEF_TRACE;

    red = m_backgroundColour[ 0 ];
    green = m_backgroundColour[ 1 ];
    blue = m_backgroundColour[ 2 ];
    alpha = m_backgroundColour[ 3 ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::SetBackgroundImage( const IMAGE::TPixelMapPtr& image, CPhotoBackgroundCompositor::EImageFit fit )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_backdrop )
        return false;
    const bool shown = m_backdrop->SetImage( image, fit );
    UpdateBackdrop();
    m_dirty = true;
    return shown;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::HasBackgroundImage( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_backdrop && m_backdrop->HasImage();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetBackgroundOutputSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_backdrop )
        m_backdrop->SetOutputSize( width, height );
    UpdateBackdrop();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::GetBackgroundImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_backdrop && m_backdrop->GetImageCorners( left, top, right, bottom );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsTransparencyBackdropVisible( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_backdrop && m_backdrop->IsCheckerVisible();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetLightRig( const CStageLightRig& rig )
{GUCEF_TRACE;

    m_lightRig = rig;
    if ( m_lightRig.lights.size() > (size_t) CStageLightRig::MaxLights )
        m_lightRig.lights.erase( m_lightRig.lights.begin() + CStageLightRig::MaxLights, m_lightRig.lights.end() );
    if ( GUCEF_NULL != m_lights )
        m_lights->SetRig( m_lightRig );
    ApplyShadows();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

const CStageLightRig&
COgreNextWorkbenchStage::GetLightRig( void ) const
{GUCEF_TRACE;

    return m_lightRig;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetLightCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_lights ? m_lights->GetLightCount() : 0;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextWorkbenchStage::GetLightPowerScale( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_lights ? m_lights->GetPowerScale() : 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::AreShadowsActive( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_shadows && !m_shadows->GetNodeName().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetShadowCasterCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_shadows ? m_shadows->GetShadowMapCount() : 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextWorkbenchStage::GetShadowNodeName( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_shadows ? m_shadows->GetNodeName() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ApplyShadows( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shadows || GUCEF_NULL == m_lights )
        return;
    const bool allowed = m_backend.GetCapabilities().Has( CStageCapabilities::CAPABILITY_SHADOWS );
    m_lights->SetShadowsAllowed( allowed );
    if ( !m_shadows->NeedsUpdate( m_lightRig, allowed ) )
        return;

    // the workspaces that name the shadow node go before the definition does
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    if ( GUCEF_NULL != m_captureTarget )
        m_captureTarget->ReleaseWorkspace();
    ReleaseWorkspace();
    m_shadows->Update( m_lightRig, allowed );
    m_workspaceStale = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::FitShadowsToCamera( const Float32 cameraPosition[ 3 ] )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_lights || !AreShadowsActive() )
        return;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
    GetContentBounds( bounds );
    if ( bounds.IsEmpty() )
        return;
    const Float32 centre[ 3 ] = { 0.5f * ( bounds.min.x + bounds.max.x ), 0.5f * ( bounds.min.y + bounds.max.y ), 0.5f * ( bounds.min.z + bounds.max.z ) };
    const Float32 dx = bounds.max.x - bounds.min.x;
    const Float32 dy = bounds.max.y - bounds.min.y;
    const Float32 dz = bounds.max.z - bounds.min.z;
    const Float32 radius = 0.5f * sqrtf( dx * dx + dy * dy + dz * dz );
    m_lights->SetShadowFarDistance( COgreNextStageShadows::FarDistanceFor( cameraPosition, centre, radius ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetGridVisible( bool visible )
{GUCEF_TRACE;

    m_gridVisible = visible;
    if ( GUCEF_NULL != m_gridSet )
        m_gridSet->SetVisible( visible );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsGridVisible( void ) const
{GUCEF_TRACE;

    return m_gridVisible;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetAxesVisible( bool visible )
{GUCEF_TRACE;

    m_axesVisible = visible;
    if ( GUCEF_NULL != m_axesSet )
        m_axesSet->SetVisible( visible );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsAxesVisible( void ) const
{GUCEF_TRACE;

    return m_axesVisible;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetGridUnit( Float32 unit )
{GUCEF_TRACE;

    if ( unit > 0.0f && unit != m_gridUnit )
    {
        m_gridUnit = unit;
        RebuildGrid();
    }
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextWorkbenchStage::GetGridUnit( void ) const
{GUCEF_TRACE;

    return m_gridUnit;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::SetWireframe( bool wireframe )
{GUCEF_TRACE;

    m_wireframe = wireframe;
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsWireframe( void ) const
{GUCEF_TRACE;

    return m_wireframe;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::DrawAsLines( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t o=0; o<node.numAttachedObjects(); ++o )
    {
        const Ogre::RenderableArray& renderables = node.getAttachedObject( o )->mRenderables;
        for ( size_t r=0; r<renderables.size(); ++r )
        {
            Ogre::HlmsDatablock* datablock = renderables[ r ]->getDatablock();
            if ( GUCEF_NULL == datablock || m_shadedMacroblocks.end() != m_shadedMacroblocks.find( datablock ) )
                continue;
            const Ogre::HlmsMacroblock* shaded = datablock->getMacroblock();
            if ( GUCEF_NULL == shaded || Ogre::PM_SOLID != shaded->mPolygonMode )
                continue;
            Ogre::HlmsMacroblock lines( *shaded );
            lines.mPolygonMode = Ogre::PM_WIREFRAME;
            // the reference keeps the macroblock alive while the datablock has the other one
            datablock->getCreator()->getHlmsManager()->addReference( shaded );
            m_shadedMacroblocks[ datablock ] = shaded;
            datablock->setMacroblock( lines );
        }
    }
    for ( size_t c=0; c<node.numChildren(); ++c )
        DrawAsLines( *static_cast< Ogre::SceneNode* >( node.getChild( c ) ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::OnWorkspaceDrawing( void )
{GUCEF_TRACE;

    if ( !m_wireframe || GUCEF_NULL == m_contentNode )
        return;
    DrawAsLines( *m_contentNode );
    for ( size_t i=0; i<m_scenes.size(); ++i )
        if ( GUCEF_NULL != m_scenes[ i ]->GetStaticRoot() )
            DrawAsLines( *m_scenes[ i ]->GetStaticRoot() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::OnWorkspaceDrawn( void )
{GUCEF_TRACE;

    for ( TMacroblockMap::iterator i=m_shadedMacroblocks.begin(); i!=m_shadedMacroblocks.end(); ++i )
    {
        Ogre::HlmsDatablock* datablock = (*i).first;
        datablock->setMacroblock( (*i).second );
        datablock->getCreator()->getHlmsManager()->destroyMacroblock( (*i).second );
    }
    m_shadedMacroblocks.clear();
}

/*-------------------------------------------------------------------------*/

CIStageModel*
COgreNextWorkbenchStage::CreateModel( void )
{GUCEF_TRACE;

    COgreNextStageModel* model = GUCEF_NEW COgreNextStageModel( *this );
    m_models.push_back( model );
    return model;
}

/*-------------------------------------------------------------------------*/

CIStageScene*
COgreNextWorkbenchStage::CreateScene( void )
{GUCEF_TRACE;

    COgreNextStageScene* scene = GUCEF_NEW COgreNextStageScene( *this );
    m_scenes.push_back( scene );
    return scene;
}

/*-------------------------------------------------------------------------*/

CIStageMaterialPreview*
COgreNextWorkbenchStage::CreateMaterialPreview( void )
{GUCEF_TRACE;

    COgreNextStageMaterialPreview* preview = GUCEF_NEW COgreNextStageMaterialPreview( *this );
    m_materialPreviews.push_back( preview );
    return preview;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::DestroyObject( CIStageObject* object )
{GUCEF_TRACE;

    for ( TMaterialPreviewVector::iterator i = m_materialPreviews.begin(); i != m_materialPreviews.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_materialPreviews.erase( i );
            MarkDirty();
            return;
        }
    }
    for ( TSceneVector::iterator i = m_scenes.begin(); i != m_scenes.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_scenes.erase( i );
            MarkDirty();
            return;
        }
    }
    for ( TModelVector::iterator i = m_models.begin(); i != m_models.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_models.erase( i );
            MarkDirty();
            return;
        }
    }
    if ( GUCEF_NULL != object )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " is given an object back that it did not make" );
}

/*-------------------------------------------------------------------------*/

CIStageLineSet*
COgreNextWorkbenchStage::GetLineSet( const CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_initialized || m_lineDatablockName.IsNULLOrEmpty() )
        return GUCEF_NULL;
    TLineSetMap::iterator i = m_lineSets.find( name );
    if ( i != m_lineSets.end() )
        return i->second;

    // the bounds are a display of the views; every other set is an overlay that a photo leaves out
    COgreNextStageLineSet* set = GUCEF_NEW COgreNextStageLineSet( *this, m_sceneManager, m_contentNode, name, m_lineDatablockName,
                                                                  name == "Bounds" ? STAGEVISIBILITY_BOUNDS : STAGEVISIBILITY_OVERLAY );
    if ( !set->IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The line set " << name << " of the stage " << m_name << " cannot be made" );
        GUCEF_DELETE set;
        return GUCEF_NULL;
    }
    m_lineSets[ name ] = set;
    return set;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ClearLineSets( void )
{GUCEF_TRACE;

    for ( TLineSetMap::iterator i = m_lineSets.begin(); i != m_lineSets.end(); ++i )
        i->second->Clear();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

CIStageDebugOverlay*
COgreNextWorkbenchStage::CreateDebugOverlay( const CORE::CString& name, bool inContentSpace )
{GUCEF_TRACE;

    if ( !m_initialized )
        return GUCEF_NULL;
    COgreNextStageDebugOverlay* overlay = GUCEF_NEW COgreNextStageDebugOverlay( *this );
    if ( !overlay->Initialize( m_sceneManager, inContentSpace ? m_contentNode : GUCEF_NULL ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The debug overlay " << name << " of the stage " << m_name << " cannot be made" );
        GUCEF_DELETE overlay;
        return GUCEF_NULL;
    }
    m_debugOverlays.push_back( overlay );
    return overlay;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::DestroyDebugOverlay( CIStageDebugOverlay* overlay )
{GUCEF_TRACE;

    for ( TDebugOverlayVector::iterator i = m_debugOverlays.begin(); i != m_debugOverlays.end(); ++i )
    {
        if ( static_cast< CIStageDebugOverlay* >( *i ) == overlay )
        {
            GUCEF_DELETE *i;
            m_debugOverlays.erase( i );
            MarkDirty();
            return;
        }
    }
    if ( GUCEF_NULL != overlay )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " is given a debug overlay back that it did not make" );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextWorkbenchStage::GetViewVisibilityMask( UInt32 viewIndex ) const
{GUCEF_TRACE;

    UInt32 mask = 0xFFFFFFFFu;
    if ( viewIndex < m_layout.GetCellCount() )
    {
        const CWorkbenchViewLayout::SCell& cell = m_layout.GetCell( viewIndex );
        if ( !cell.showGrid )
            mask &= ~(UInt32) STAGEVISIBILITY_GRID;
        if ( !cell.showAxes )
            mask &= ~(UInt32) STAGEVISIBILITY_AXES;
        if ( !cell.showBounds )
            mask &= ~(UInt32) STAGEVISIBILITY_BOUNDS;
    }
    // the picture behind a photo belongs to the single view: several views are no preview of one picture
    if ( m_layout.GetCellCount() > 1 )
        mask &= ~(UInt32) STAGEVISIBILITY_BACKGROUNDIMAGE;
    // the fill of the views is there where the views leave room around them only
    if ( !HasViewGaps() )
        mask &= ~(UInt32) COgreNextStageBackdrop::ViewFillVisibilityFlag;
    return mask;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::UpdateViewMask( void )
{GUCEF_TRACE;

    if ( m_appliedViewMasks.size() != m_slots.size() )
    {
        m_workspaceStale = true;
        return;
    }
    for ( UInt32 i=0; i<(UInt32) m_slots.size(); ++i )
    {
        if ( GetViewVisibilityMask( i ) != m_appliedViewMasks[ i ] )
        {
            m_workspaceStale = true;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::HasViewGaps( void ) const
{GUCEF_TRACE;

    return m_layout.GetCellCount() > 1 || m_frameAspect > 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::EnsureViewSlots( UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager || m_slots.empty() )
        return false;
    while ( (UInt32) m_slots.size() < count )
    {
        COgreNextStageViewSlot* slot = GUCEF_NEW COgreNextStageViewSlot();
        if ( !slot->Initialize( *m_sceneManager, "View" + CORE::ToString( (UInt32) m_slots.size() ) ) )
        {
            GUCEF_DELETE slot;
            return false;
        }
        slot->GetCamera()->setNearClipDistance( 0.1f );
        slot->GetCamera()->setFarClipDistance( 1000.0f );
        m_slots.push_back( slot );
    }
    while ( (UInt32) m_slots.size() > count && m_slots.size() > 1 )
    {
        m_slots.back()->Release();
        GUCEF_DELETE m_slots.back();
        m_slots.pop_back();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::UpdateBackdrop( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_backdrop || m_slots.empty() )
        return;
    m_backdrop->SetViewFill( HasViewGaps(), m_backgroundColour[ 0 ], m_backgroundColour[ 1 ], m_backgroundColour[ 2 ] );
    m_backdrop->Update( m_slots[ 0 ]->GetWidth(), m_slots[ 0 ]->GetHeight(), m_backgroundColour[ 3 ] );
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreNextWorkbenchStage::GetViewCamera( UInt32 viewIndex ) const
{GUCEF_TRACE;

    return viewIndex < m_layout.GetCellCount() && viewIndex < (UInt32) m_slots.size() ? m_slots[ viewIndex ]->GetCamera() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
COgreNextWorkbenchStage::GetLight( UInt32 index ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_lights ? m_lights->GetLight( index ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::OnViewPassStarting( UInt32 viewIndex )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_lights || viewIndex >= (UInt32) m_slots.size() )
        return;
    const Ogre::Quaternion orientation = m_slots[ viewIndex ]->GetNode()->getOrientation();
    TurnCameraLights( orientation );
    const Ogre::Vector3 position = m_slots[ viewIndex ]->GetNode()->_getDerivedPosition();
    const Float32 cameraPosition[ 3 ] = { position.x, position.y, position.z };
    FitShadowsToCamera( cameraPosition );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::TurnCameraLights( const Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    // the scene manager culled the lights for where they were when the workspace began: one that moves has to be listed again
    if ( GUCEF_NULL != m_lights && m_lights->TurnCameraRig( orientation.x, orientation.y, orientation.z, orientation.w ) && m_lights->HasLocalCameraLight() )
        m_sceneManager->updateSceneGraph();
}

/*-------------------------------------------------------------------------*/

COgreNextStageLineSet*
COgreNextWorkbenchStage::GetGridLineSet( void ) const
{GUCEF_TRACE;

    return m_gridSet;
}

/*-------------------------------------------------------------------------*/

COgreNextStageLineSet*
COgreNextWorkbenchStage::GetAxesLineSet( void ) const
{GUCEF_TRACE;

    return m_axesSet;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::MakeLineSets( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::Hlms* unlit = GUCEF_NULL != root ? root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) : GUCEF_NULL;
    if ( GUCEF_NULL == unlit )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: HlmsUnlit is not registered: the stage " << m_name << " has no line sets" );
        return false;
    }

    try
    {
        // the vertices carry the colour: the datablock draws them as they are
        m_lineDatablockName = "AssetWorkbench/LineSet/" + CORE::ToString( m_generation );
        Ogre::HlmsMacroblock macroblock;
        macroblock.mCullMode = Ogre::CULL_NONE;
        Ogre::HlmsDatablock* datablock = unlit->createDatablock( m_lineDatablockName.STL_String(), m_lineDatablockName.STL_String(), macroblock, Ogre::HlmsBlendblock(),
                                                                 Ogre::HlmsParamVec(), true, Ogre::BLANKSTRING, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        if ( GUCEF_NULL == datablock )
        {
            m_lineDatablockName.Clear();
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The datablock of the lines of the stage " << m_name << " cannot be made: " << e.getFullDescription() );
        m_lineDatablockName.Clear();
        return false;
    }

    // the grid and the axes lie in the world, not in the content that the transform of the stage moves
    m_gridSet = GUCEF_NEW COgreNextStageLineSet( *this, m_sceneManager, GUCEF_NULL, "Grid", m_lineDatablockName, STAGEVISIBILITY_GRID );
    m_axesSet = GUCEF_NEW COgreNextStageLineSet( *this, m_sceneManager, GUCEF_NULL, "Axes", m_lineDatablockName, STAGEVISIBILITY_AXES );
    if ( !m_gridSet->IsValid() || !m_axesSet->IsValid() )
    {
        ReleaseLineSets();
        return false;
    }
    m_gridSet->SetVisible( m_gridVisible );
    m_axesSet->SetVisible( m_axesVisible );
    RebuildGrid();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::RebuildGrid( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_gridSet || GUCEF_NULL == m_axesSet )
        return;

    TStageLineVertexVector gridLines;
    CStageLineBuilder::AddGridLines( gridLines, m_gridUnit, (UInt32) CStageLineBuilder::DefaultGridHalfCells );
    m_gridSet->SetLines( gridLines );

    TStageLineVertexVector axisLines;
    CStageLineBuilder::AddAxesLines( axisLines, m_gridUnit, (UInt32) CStageLineBuilder::DefaultGridHalfCells );
    m_axesSet->SetLines( axisLines );
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ReleaseLineSets( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_debugOverlays.size(); ++i )
        GUCEF_DELETE m_debugOverlays[ i ];
    m_debugOverlays.clear();

    for ( TLineSetMap::iterator i = m_lineSets.begin(); i != m_lineSets.end(); ++i )
        GUCEF_DELETE i->second;
    m_lineSets.clear();
    GUCEF_DELETE m_gridSet;
    GUCEF_DELETE m_axesSet;
    m_gridSet = GUCEF_NULL;
    m_axesSet = GUCEF_NULL;

    if ( !m_lineDatablockName.IsNULLOrEmpty() )
    {
        COgreNextWorkbenchDatablocks::Destroy( m_lineDatablockName );
        m_lineDatablockName.Clear();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ApplyLetterFades( void )
{GUCEF_TRACE;

    if ( m_slots.empty() )
        return;
    const CStageCameraState& cameraState = m_slots[ 0 ]->GetCameraState();
    const MATH::CTVector3D< Float32 >& position = cameraState.GetPosition();
    const Float32 cameraPosition[ 3 ] = { position.x, position.y, position.z };
    const bool orthographic = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == m_mainProjection;
    for ( TLineSetMap::iterator i = m_lineSets.begin(); i != m_lineSets.end(); ++i )
        i->second->ApplyLetterFade( cameraPosition, orthographic, cameraState.GetFieldOfViewDegrees(), GetMainOrthoHeight(), m_slots[ 0 ]->GetHeight() );
}

/*-------------------------------------------------------------------------*/

CIStageCaptureTarget*
COgreNextWorkbenchStage::GetCaptureTarget( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( !m_initialized )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The stage " << m_name << " has no capture target of " << width << " x " << height << ": it is not initialised" );
        return GUCEF_NULL;
    }
    if ( GUCEF_NULL == m_captureTarget )
        m_captureTarget = GUCEF_NEW COgreNextStageCaptureTarget( *this, m_backend );
    if ( !m_captureTarget->Ensure( width, height ) )
        return GUCEF_NULL;
    return m_captureTarget;
}

/*-------------------------------------------------------------------------*/

CIStageCaptureTarget*
COgreNextWorkbenchStage::GetExistingCaptureTarget( void ) const
{GUCEF_TRACE;

    return m_captureTarget;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ReleaseCaptureTarget( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_captureTarget )
    {
        m_captureTarget->Release();
        GUCEF_DELETE m_captureTarget;
        m_captureTarget = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::RenderCaptureTarget( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_captureTarget && m_captureTarget->Render();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::ReadCaptureTarget( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_captureTarget )
    {
        pixels.Unlink();
        return false;
    }
    return m_captureTarget->Read( pixels );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextWorkbenchStage::IsCaptureFrozen( void ) const
{GUCEF_TRACE;

    return m_captureFreezes > 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::FreezeParticles( void )
{GUCEF_TRACE;

    m_frozenParticles.clear();
    if ( GUCEF_NULL == m_sceneManager )
        return;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ParticleSystemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( i.getNext() );
        m_frozenParticles[ system ] = system->getSpeedFactor();
        system->setSpeedFactor( 0.0f );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::ReleaseParticles( void )
{GUCEF_TRACE;

    // a system that went while the stage was frozen is only looked up, not touched
    if ( GUCEF_NULL != m_sceneManager && !m_frozenParticles.empty() )
    {
        Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ParticleSystemFactory::FACTORY_TYPE_NAME );
        while ( i.hasMoreElements() )
        {
            Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( i.getNext() );
            TFrozenParticleMap::const_iterator frozen = m_frozenParticles.find( system );
            if ( frozen != m_frozenParticles.end() )
                system->setSpeedFactor( (*frozen).second );
        }
    }
    m_frozenParticles.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::BeginCaptureFreeze( void )
{GUCEF_TRACE;

    ++m_captureFreezes;
    if ( m_captureFreezes > 1 )
        return;
    FreezeParticles();
    MarkDirty();
    // the first freeze of the process saves the time factor and stops the controllers
    ++g_timeFreezes;
    if ( g_timeFreezes > 1 )
        return;
    try
    {
        if ( GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
        {
            g_frozenTimeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
            Ogre::ControllerManager::getSingleton().setTimeFactor( 0.0f );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The time of " << m_name << " cannot be frozen: " << e.getFullDescription() );
    }
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextWorkbenchStage::EndCaptureFreeze( void )
{GUCEF_TRACE;

    if ( 0 == m_captureFreezes )
        return;
    --m_captureFreezes;
    if ( m_captureFreezes > 0 )
        return;
    ReleaseParticles();
    MarkDirty();
    if ( 0 == g_timeFreezes )
        return;
    --g_timeFreezes;
    if ( g_timeFreezes > 0 )
        return;
    try
    {
        if ( GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
            Ogre::ControllerManager::getSingleton().setTimeFactor( g_frozenTimeFactor );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextWorkbenchStage: The time of " << m_name << " cannot be restored: " << e.getFullDescription() );
    }
    MarkDirty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
