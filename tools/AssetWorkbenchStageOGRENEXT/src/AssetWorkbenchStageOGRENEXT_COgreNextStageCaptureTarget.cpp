/*
 *  AssetWorkbenchStageOGRENEXT: the render target of the photos of a stage of the cook target ogrenext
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreCamera.h>
#include <OgreColourValue.h>
#include <OgreImage2.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>
#include <OgrePixelFormatGpuUtils.h>
#include <OgreRenderPassDescriptor.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorNodeDef.h>
#include <Compositor/OgreCompositorWorkspace.h>
#include <Compositor/OgreCompositorWorkspaceDef.h>
#include <Compositor/Pass/OgreCompositorPass.h>
#include <Compositor/Pass/PassClear/OgreCompositorPassClearDef.h>
#include <Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#define ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackdrop.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageCaptureTarget.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 COgreNextStageCaptureTarget::DefaultMaxRenderTile;
const UInt32 COgreNextStageCaptureTarget::MinRenderTile;
const Float32 COgreNextStageCaptureTarget::FrozenLodBias = 1000.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Ogre::PixelFormatGpu CaptureFormat = Ogre::PFG_RGBA16_FLOAT;

/** The identifiers of the passes of the workspace; the listener tells the clear pass from the scene pass by them */
const UInt32 ClearPassIdentifier = 1;
const UInt32 ScenePassIdentifier = 2;

/** What the probe found for the session (the render thread is the only user): per configured size, the size that worked */
typedef GUCEF::map< UInt32, UInt32 > TProbeMap;
TProbeMap g_probed;

/** Makes the names of the textures and workspaces of the targets of a process different over the lives of the stages */
UInt32
NextCaptureSerial( void )
{GUCEF_TRACE;

    static UInt32 serial = 0;
    return ++serial;
}

/** Makes a resident half float render texture of size x size and gives it back; false when the render system does not make it */
bool
TryMakeTexture( UInt32 size )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::TextureGpuManager* textureManager = root->getRenderSystem()->getTextureGpuManager();
    const CORE::CString name = "AssetWorkbench/CaptureProbe/" + CORE::ToString( NextCaptureSerial() ) + "/" + CORE::ToString( size );
    Ogre::TextureGpu* texture = GUCEF_NULL;
    bool made = false;
    try
    {
        texture = textureManager->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
        if ( GUCEF_NULL != texture )
        {
            texture->setResolution( size, size );
            texture->setPixelFormat( CaptureFormat );
            texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
            textureManager->waitForStreamingCompletion();
            made = Ogre::GpuResidency::Resident == texture->getResidencyStatus() && texture->getWidth() == size && texture->getHeight() == size;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: A render texture of " << size << " pixels cannot be made: " << e.getDescription() );
        made = false;
    }
    if ( GUCEF_NULL != texture )
    {
        try
        {
            textureManager->destroyTexture( texture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The probe texture of " << size << " pixels cannot be destroyed: " << e.getDescription() );
        }
    }
    return made;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageCaptureTarget::COgreNextStageCaptureTarget( COgreNextWorkbenchStage& stage, COgreNextStageBackend& backend )
    : CIStageCaptureTarget()
    , Ogre::CompositorWorkspaceListener()
    , m_stage( stage )
    , m_backend( backend )
    , m_camera( GUCEF_NULL )
    , m_pictureCamera( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_hasPictureExtents( false )
    , m_texture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_workspaceName()
    , m_appliedShadowNode()
    , m_textureWidth( 0 )
    , m_textureHeight( 0 )
    , m_tileWidth( 0 )
    , m_tileHeight( 0 )
    , m_visibilityMask( CStageVisibilityMask::GetCaptureMask( false ) )
    , m_appliedMask( 0 )
    , m_appliedTileWidth( 0 )
    , m_appliedTileHeight( 0 )
    , m_textureCounter( 0 )
    , m_workspaceStale( true )
    , m_appliedBloom( false )
    , m_bloom()
{GUCEF_TRACE;

    m_clearColour[ 0 ] = 0.0f;
    m_clearColour[ 1 ] = 0.0f;
    m_clearColour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextStageCaptureTarget::~COgreNextStageCaptureTarget()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::ProbeMaxTileSize( UInt32 configuredMax )
{GUCEF_TRACE;

    if ( 0 == configuredMax )
        return 0;
    TProbeMap::const_iterator known = g_probed.find( configuredMax );
    if ( known != g_probed.end() )
        return known->second;
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getTextureGpuManager() )
        return configuredMax;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    // a configured size below the floor is taken as it is: it does not halve
    UInt32 size = configuredMax;
    while ( 0 != size && !TryMakeTexture( size ) )
        size = size / 2 >= MinRenderTile ? size / 2 : 0;
    g_probed[ configuredMax ] = size;
    if ( 0 == size )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageCaptureTarget: The render system makes no half float render texture of " << configuredMax
            << " pixels or a half of it down to " << (UInt32) MinRenderTile << ": photos cannot be taken" );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The render tile size of photos is " << size << " pixels (configured " << configuredMax << ")" );
    }
    return size;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::ResetProbe( void )
{GUCEF_TRACE;

    g_probed.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::MakeCamera( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_camera )
        return true;
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    if ( GUCEF_NULL == sceneManager )
        return false;
    m_camera = sceneManager->createCamera( "CaptureCamera" );
    // the aspect ratio is not that of the tile: every tile sets the extents of its frustum
    m_camera->setAutoAspectRatio( false );
    // OgreNext attaches a new camera to the root node: the camera moves on a node of its own
    m_camera->detachFromParent();
    m_cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    m_cameraNode->attachObject( m_camera );
    m_camera->setNearClipDistance( 0.1f );
    m_camera->setFarClipDistance( 1000.0f );
    m_pictureCamera = sceneManager->createCamera( "CapturePictureCamera" );
    m_pictureCamera->setAutoAspectRatio( false );
    m_pictureCamera->detachFromParent();
    m_cameraNode->attachObject( m_pictureCamera );
    m_pictureCamera->setNearClipDistance( 0.1f );
    m_pictureCamera->setFarClipDistance( 1000.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::Ensure( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    width = width < 1 ? 1 : width;
    height = height < 1 ? 1 : height;
    if ( IsValid() && width <= m_textureWidth && height <= m_textureHeight )
        return true;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getTextureGpuManager() )
        return false;
    try
    {
        if ( !MakeCamera() )
            return false;
        Ogre::TextureGpuManager* textureManager = root->getRenderSystem()->getTextureGpuManager();
        const Ogre::RenderSystemCapabilities* capabilities = root->getRenderSystem()->getCapabilities();
        if ( GUCEF_NULL != capabilities && ( width > capabilities->getMaximumResolution2D() || height > capabilities->getMaximumResolution2D() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture texture of " << width << "x" << height << " of " << m_stage.GetName()
                << " cannot be made: the render system draws up to " << capabilities->getMaximumResolution2D() << " pixels in one direction" );
            return false;
        }

        ReleaseTexture();

        // a new name for every texture: the old one may still be known to the render system for a frame
        const CORE::CString textureName = "AssetWorkbench/Capture/" + m_stage.GetName() + "/" + CORE::ToString( NextCaptureSerial() ) + "/" + CORE::ToString( ++m_textureCounter );
        m_texture = textureManager->createTexture( textureName.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
        if ( GUCEF_NULL == m_texture )
            return false;
        m_texture->setResolution( width, height );
        m_texture->setPixelFormat( CaptureFormat );
        m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        textureManager->waitForStreamingCompletion();
        if ( Ogre::GpuResidency::Resident != m_texture->getResidencyStatus() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture texture of " << width << "x" << height << " of " << m_stage.GetName() << " is not resident on the GPU" );
            ReleaseTexture();
            return false;
        }
        m_textureWidth = width;
        m_textureHeight = height;
        m_tileWidth = width;
        m_tileHeight = height;
        m_workspaceStale = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture texture of " << width << "x" << height << " of " << m_stage.GetName() << " cannot be made: " << e.getFullDescription() );
        ReleaseTexture();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::ReleaseTexture( void )
{GUCEF_TRACE;

    ReleaseWorkspace();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != m_texture && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() && GUCEF_NULL != root->getRenderSystem()->getTextureGpuManager() )
    {
        try
        {
            root->getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture texture of " << m_stage.GetName() << " cannot be destroyed: " << e.getFullDescription() );
        }
    }
    m_texture = GUCEF_NULL;
    m_textureWidth = 0;
    m_textureHeight = 0;
    m_tileWidth = 0;
    m_tileHeight = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::MakeWorkspace( void )
{GUCEF_TRACE;

    ReleaseWorkspace();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    if ( GUCEF_NULL == root || GUCEF_NULL == sceneManager || GUCEF_NULL == m_texture || GUCEF_NULL == m_camera )
        return false;

    try
    {
        Ogre::CompositorManager2* manager = root->getCompositorManager2();
        m_workspaceName = "AssetWorkbench/CaptureWorkspace/" + m_stage.GetName() + "/" + CORE::ToString( NextCaptureSerial() );

        Ogre::CompositorNodeDef* nodeDef = manager->addNodeDefinition( ( m_workspaceName + "/Node" ).STL_String() );
        nodeDef->addTextureSourceName( "CaptureTarget", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
        // a photo has the bloom that the stage has
        m_bloom.SetExposureEv( m_stage.GetBloom().GetExposureEv() );
        m_bloom.SetIntensity( m_stage.GetBloom().GetIntensity() );
        m_bloom.SetThreshold( m_stage.GetBloom().GetThreshold() );
        m_bloom.SetScatter( m_stage.GetBloom().GetScatter() );
        m_appliedBloom = m_stage.IsBloomEnabled();
        const bool withBloom = m_stage.PrepareBloom( m_bloom, m_workspaceName );
        nodeDef->setNumTargetPass( 1 + ( withBloom ? PLUGINGLUE::OGRENEXT::COgreNextBloom::GetTargetPassCount() : 0 ) );
        if ( withBloom )
            m_bloom.AddTextures( *nodeDef );
        Ogre::CompositorTargetDef* targetDef = nodeDef->addTargetPass( withBloom ? PLUGINGLUE::OGRENEXT::COgreNextBloom::SceneTextureName : "CaptureTarget" );
        targetDef->setNumPasses( 2 );

        // the colour of the clear pass is set every time the workspace draws (passPreExecute())
        Ogre::CompositorPassClearDef* clearPass = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
        clearPass->mIdentifier = ClearPassIdentifier;
        clearPass->setAllClearColours( COgreNextWorkbenchDatablocks::FromDisplay( m_clearColour[ 0 ], m_clearColour[ 1 ], m_clearColour[ 2 ] ) );
        clearPass->setBuffersToClear( Ogre::RenderPassDescriptor::Colour0 | Ogre::RenderPassDescriptor::Depth );

        // the viewport rounds down to the pixel: a little over the pixel so that the rectangle does not lose the last one
        const Float32 width = (Float32) m_textureWidth;
        const Float32 height = (Float32) m_textureHeight;
        const Float32 relativeWidth = m_tileWidth == m_textureWidth ? 1.0f : ( (Float32) m_tileWidth + 0.01f ) / width;
        const Float32 relativeHeight = m_tileHeight == m_textureHeight ? 1.0f : ( (Float32) m_tileHeight + 0.01f ) / height;
        Ogre::CompositorPassSceneDef* scenePass = static_cast< Ogre::CompositorPassSceneDef* >( targetDef->addPass( Ogre::PASS_SCENE ) );
        scenePass->mIdentifier = ScenePassIdentifier;
        scenePass->setAllLoadActions( Ogre::LoadAction::Load );
        scenePass->mLoadActionDepth = Ogre::LoadAction::Load;
        scenePass->mStoreActionDepth = Ogre::StoreAction::DontCare;
        scenePass->mStoreActionStencil = Ogre::StoreAction::DontCare;
        scenePass->mVpRect[ 0 ].mVpLeft = 0.0f;
        scenePass->mVpRect[ 0 ].mVpTop = 0.0f;
        scenePass->mVpRect[ 0 ].mVpWidth = relativeWidth;
        scenePass->mVpRect[ 0 ].mVpHeight = relativeHeight;
        scenePass->mVpRect[ 0 ].mVpScissorLeft = 0.0f;
        scenePass->mVpRect[ 0 ].mVpScissorTop = 0.0f;
        scenePass->mVpRect[ 0 ].mVpScissorWidth = relativeWidth;
        scenePass->mVpRect[ 0 ].mVpScissorHeight = relativeHeight;
        scenePass->mCameraName = Ogre::IdString( "CaptureCamera" );
        // the shadow maps are fitted to the culling camera: the one of the whole picture, the same for all its tiles
        scenePass->mCullCameraName = Ogre::IdString( "CapturePictureCamera" );
        scenePass->mLodCameraName = Ogre::IdString( "CaptureCamera" );
        m_appliedMask = m_visibilityMask & ~(UInt32) COgreNextStageBackdrop::ViewFillVisibilityFlag;
        scenePass->setVisibilityMask( m_appliedMask );
        m_appliedShadowNode = m_stage.GetShadowNodeName();
        if ( !m_appliedShadowNode.IsNULLOrEmpty() )
            scenePass->mShadowNode = Ogre::IdString( m_appliedShadowNode.STL_String() );
        if ( withBloom )
            m_bloom.AddPasses( *nodeDef, "CaptureTarget" );

        Ogre::CompositorWorkspaceDef* workspaceDef = manager->addWorkspaceDefinition( m_workspaceName.STL_String() );
        workspaceDef->connectExternal( 0, nodeDef->getName(), 0 );

        m_workspace = manager->addWorkspace( sceneManager, m_texture, m_camera, m_workspaceName.STL_String(), false );
        m_workspaceStale = GUCEF_NULL == m_workspace;
        if ( GUCEF_NULL != m_workspace )
        {
            m_workspace->addListener( this );
            m_appliedTileWidth = m_tileWidth;
            m_appliedTileHeight = m_tileHeight;
        }
        return GUCEF_NULL != m_workspace;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The workspace of the capture target of " << m_stage.GetName() << " cannot be made: " << e.getFullDescription() );
    }
    ReleaseWorkspace();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::ReleaseWorkspace( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != root && !m_workspaceName.IsNULLOrEmpty() )
    {
        try
        {
            Ogre::CompositorManager2* manager = root->getCompositorManager2();
            if ( GUCEF_NULL != m_workspace )
            {
                m_workspace->removeListener( this );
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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The workspace of the capture target of " << m_stage.GetName() << " cannot be removed: " << e.getFullDescription() );
        }
    }
    m_workspace = GUCEF_NULL;
    m_bloom.Release();
    m_workspaceName.Clear();
    m_appliedShadowNode.Clear();
    m_workspaceStale = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_texture && GUCEF_NULL == m_camera && GUCEF_NULL == m_workspace )
        return;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    ReleaseTexture();
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    if ( GUCEF_NULL != sceneManager && GUCEF_NULL != m_camera )
    {
        try
        {
            m_cameraNode->detachObject( m_camera );
            sceneManager->destroyCamera( m_camera );
            m_cameraNode->detachObject( m_pictureCamera );
            sceneManager->destroyCamera( m_pictureCamera );
            sceneManager->destroySceneNode( m_cameraNode );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The camera of the capture target of " << m_stage.GetName() << " cannot be released: " << e.getFullDescription() );
        }
    }
    m_camera = GUCEF_NULL;
    m_pictureCamera = GUCEF_NULL;
    m_hasPictureExtents = false;
    m_cameraNode = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::IsValid( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_texture && GUCEF_NULL != m_camera;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::GetTextureWidth( void ) const
{GUCEF_TRACE;

    return m_textureWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::GetTextureHeight( void ) const
{GUCEF_TRACE;

    return m_textureHeight;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::GetTileWidth( void ) const
{GUCEF_TRACE;

    return m_tileWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::GetTileHeight( void ) const
{GUCEF_TRACE;

    return m_tileHeight;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreNextStageCaptureTarget::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextStageCaptureTarget::GetCameraNode( void ) const
{GUCEF_TRACE;

    return m_cameraNode;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextStageCaptureTarget::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorWorkspace*
COgreNextStageCaptureTarget::GetWorkspace( void ) const
{GUCEF_TRACE;

    return m_workspace;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::CopyMainCamera( CWorkbenchViewLayout::EProjection projection )
{GUCEF_TRACE;

    Ogre::Camera* main = m_stage.GetCamera();
    if ( GUCEF_NULL == main || GUCEF_NULL == m_camera )
        return;
    Ogre::SceneNode* mainNode = main->getParentSceneNode();
    if ( GUCEF_NULL != mainNode )
    {
        // the camera nodes hang on the root node of the scene manager: their values are those in the world
        m_cameraNode->setPosition( mainNode->getPosition() );
        m_cameraNode->setOrientation( mainNode->getOrientation() );
    }
    ResetFrustumExtents();
    Ogre::Camera* const cameras[ 2 ] = { m_camera, m_pictureCamera };
    for ( UInt32 c=0; c<2; ++c )
    {
        cameras[ c ]->setFOVy( main->getFOVy() );
        cameras[ c ]->setNearClipDistance( main->getNearClipDistance() );
        cameras[ c ]->setFarClipDistance( main->getFarClipDistance() );
        cameras[ c ]->setAspectRatio( main->getAspectRatio() );
        if ( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == projection )
        {
            cameras[ c ]->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
            cameras[ c ]->setOrthoWindowHeight( m_stage.GetMainOrthoHeight() );
        }
        else
        {
            cameras[ c ]->setProjectionType( Ogre::PT_PERSPECTIVE );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::GetCameraState( CStageCameraState& camera ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_camera || GUCEF_NULL == m_cameraNode )
        return;
    const Ogre::Vector3& position = m_cameraNode->getPosition();
    const Ogre::Quaternion& orientation = m_cameraNode->getOrientation();
    camera.SetPosition( MATH::CTVector3D< Float32 >( position.x, position.y, position.z ) );
    camera.SetOrientation( MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w ) );
    camera.SetProjection( Ogre::PT_ORTHOGRAPHIC == m_camera->getProjectionType() ? CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC : CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
    camera.SetFieldOfViewDegrees( m_camera->getFOVy().valueDegrees() );
    camera.SetOrthoHeight( m_camera->getOrthoWindowHeight() );
    camera.SetNearClip( m_camera->getNearClipDistance() );
    camera.SetFarClip( m_camera->getFarClipDistance() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::SetVisibilityMask( UInt32 mask )
{GUCEF_TRACE;

    m_visibilityMask = mask;
    if ( ( mask & ~(UInt32) COgreNextStageBackdrop::ViewFillVisibilityFlag ) != m_appliedMask )
        m_workspaceStale = true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageCaptureTarget::GetVisibilityMask( void ) const
{GUCEF_TRACE;

    return m_visibilityMask;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::SetTileRect( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_texture || width < 1 || height < 1 || width > m_textureWidth || height > m_textureHeight )
        return false;
    m_tileWidth = width;
    m_tileHeight = height;
    if ( width != m_appliedTileWidth || height != m_appliedTileHeight )
        m_workspaceStale = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_camera )
        return;
    m_camera->setFrustumExtents( left, right, top, bottom );
    if ( !m_hasPictureExtents )
        m_pictureCamera->setFrustumExtents( left, right, top, bottom );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::SetPictureExtents( Float32 left, Float32 right, Float32 top, Float32 bottom )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_pictureCamera )
        return;
    m_pictureCamera->setFrustumExtents( left, right, top, bottom );
    m_hasPictureExtents = true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::ResetFrustumExtents( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_camera )
        return;
    m_camera->resetFrustumExtents();
    m_pictureCamera->resetFrustumExtents();
    m_hasPictureExtents = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::SetClearColour( Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    m_clearColour[ 0 ] = red;
    m_clearColour[ 1 ] = green;
    m_clearColour[ 2 ] = blue;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::Render( void )
{GUCEF_TRACE;

    if ( !IsValid() )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        if ( m_workspaceStale || GUCEF_NULL == m_workspace || m_appliedShadowNode != m_stage.GetShadowNodeName() || m_appliedBloom != m_stage.IsBloomEnabled() )
        {
            if ( !MakeWorkspace() )
                return false;
        }
        m_camera->setLodBias( m_stage.IsCaptureFrozen() ? FrozenLodBias : 1.0f );
        if ( !m_backend.QueueWorkspaceForFrame( *m_workspace ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture target of " << m_stage.GetName() << " is not drawn: no frame of the backend of the cook target "
                << COgreNextStageBackend::CookTarget << " is under way" );
            return false;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be drawn: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::workspacePreUpdate( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    m_stage.OnWorkspaceDrawing();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::workspacePosUpdate( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    m_stage.OnWorkspaceDrawn();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageCaptureTarget::passPreExecute( Ogre::CompositorPass* pass )
{GUCEF_TRACE;

    if ( GUCEF_NULL == pass )
        return;
    const UInt32 identifier = (UInt32) pass->getDefinition()->mIdentifier;
    if ( Ogre::PASS_CLEAR == pass->getType() && ClearPassIdentifier == identifier )
    {
        pass->getRenderPassDesc()->setClearColour( COgreNextWorkbenchDatablocks::FromDisplay( m_clearColour[ 0 ], m_clearColour[ 1 ], m_clearColour[ 2 ] ) );
    }
    else if ( Ogre::PASS_SCENE == pass->getType() && ScenePassIdentifier == identifier && GUCEF_NULL != m_cameraNode )
    {
        m_stage.TurnCameraLights( m_cameraNode->getOrientation() );
        const Ogre::Vector3 position = m_cameraNode->_getDerivedPosition();
        const Float32 cameraPosition[ 3 ] = { position.x, position.y, position.z };
        m_stage.FitShadowsToCamera( cameraPosition );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageCaptureTarget::Read( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    if ( !IsValid() || 0 == m_tileWidth || 0 == m_tileHeight )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        const UInt32 width = m_tileWidth;
        const UInt32 height = m_tileHeight;
        if ( m_texture->getWidth() < width || m_texture->getHeight() < height )
        {
            pixels.Unlink();
            return false;
        }
        pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );

        // the tile is the top left corner of the texture: only that part comes back from the GPU
        const Ogre::TextureBox source( width, height, 1, 1, 0, 0, 0 );
        Ogre::TextureBox destination( width, height, 1, 1, 16, width * 16, (size_t) width * height * 16 );
        destination.data = pixels->GetDataPtr();
        Ogre::Image2::copyContentsToMemory( m_texture, source, destination, Ogre::PFG_RGBA32_FLOAT );

        // the texture holds linear light: the picture has the values of the display, as the surface of the stage
        Float32* values = static_cast< Float32* >( pixels->GetDataPtr() );
        const size_t valueCount = (size_t) width * height * 4;
        for ( size_t v=0; v<valueCount; v+=4 )
        {
            values[ v ] = MATH::LinearToSrgb( values[ v ] );
            values[ v + 1 ] = MATH::LinearToSrgb( values[ v + 1 ] );
            values[ v + 2 ] = MATH::LinearToSrgb( values[ v + 2 ] );
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be read back: " << e.getFullDescription() );
    }
    pixels.Unlink();
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
