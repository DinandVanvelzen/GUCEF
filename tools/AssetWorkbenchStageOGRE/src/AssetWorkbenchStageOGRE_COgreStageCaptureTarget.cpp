/*
 *  AssetWorkbenchStageOGRE: the off-screen surface of a stage that photos are rendered through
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

#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageCaptureTarget.h"

#ifndef ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#define ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 COgreStageCaptureTarget::DefaultMaxRenderTile;
const UInt32 COgreStageCaptureTarget::MinRenderTile;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Ogre::PixelFormat CaptureFormat = Ogre::PF_FLOAT16_RGBA;

// what the probe found for the session (the renderer thread is the only user): per configured size, the size that worked
typedef GUCEF::map< UInt32, UInt32 > TProbeMap;
TProbeMap g_probed;
UInt32 g_probeCounter = 0;

bool
TryMakeTexture( UInt32 size )
{
    Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
    const CORE::CString name = "AssetWorkbench/CaptureProbe/" + CORE::UInt32ToString( ++g_probeCounter );
    Ogre::TexturePtr texture;
    try
    {
        texture = textures.createManual( name.STL_String(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, size, size, 0, CaptureFormat, Ogre::TU_RENDERTARGET );
        const bool made = texture && GUCEF_NULL != texture->getBuffer()->getRenderTarget() && texture->getWidth() == size && texture->getHeight() == size;
        if ( texture )
            textures.remove( texture );
        return made;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: A render texture of " << size << " pixels cannot be made: " << e.getDescription() );
        if ( texture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
        {
            try { textures.remove( texture ); } catch ( const Ogre::Exception& ) {}
        }
        return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageCaptureTarget::COgreStageCaptureTarget( COgreWorkbenchStage& stage )
    : m_stage( stage )
    , m_camera( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_texture()
    , m_renderTarget( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_listener( GUCEF_NULL )
    , m_lastListener( GUCEF_NULL )
    , m_textureWidth( 0 )
    , m_textureHeight( 0 )
    , m_tileWidth( 0 )
    , m_tileHeight( 0 )
    , m_visibilityMask( CStageVisibilityMask::GetCaptureMask( false ) )
    , m_textureCounter( 0 )
    , m_halfFloats()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageCaptureTarget::~COgreStageCaptureTarget()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Release();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::ProbeMaxTileSize( UInt32 configuredMax )
{GUCEF_TRACE;

    if ( 0 == configuredMax )
        return 0;
    TProbeMap::const_iterator known = g_probed.find( configuredMax );
    if ( known != g_probed.end() )
        return known->second;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() || GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
        return 0;

    // a configured size below the floor is taken as it is: it does not halve
    UInt32 size = configuredMax;
    while ( 0 != size && !TryMakeTexture( size ) )
        size = size / 2 >= MinRenderTile ? size / 2 : 0;
    g_probed[ configuredMax ] = size;
    if ( 0 == size )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageCaptureTarget: The render system makes no half float render texture of " << configuredMax << " pixels or a half of it down to " << (UInt32) MinRenderTile << ": photos cannot be taken" );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The render tile size of photos is " << size << " pixels (configured " << configuredMax << ")" );
    }
    return size;
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::ResetProbe( void )
{GUCEF_TRACE;

    g_probed.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::MakeCamera( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_camera )
        return true;
    Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
    if ( GUCEF_NULL == sceneManager )
        return false;
    m_camera = sceneManager->createCamera( "CaptureCamera" );
    m_cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
    m_cameraNode->attachObject( m_camera );
    // the aspect ratio is not that of the viewport: every tile sets the extents of its frustum
    m_camera->setAutoAspectRatio( false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::Ensure( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return Ensure( width, height, m_lastListener );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::Ensure( UInt32 width, UInt32 height, Ogre::RenderTargetListener* listener )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL != listener )
        m_lastListener = listener;
    width = width < 1 ? 1 : width;
    height = height < 1 ? 1 : height;
    if ( IsValid() && width <= m_textureWidth && height <= m_textureHeight )
        return true;

    try
    {
        if ( !MakeCamera() )
            return false;
        ReleaseTexture();

        // a new name for every texture: the old one may still be known to the render system for a frame
        const CORE::CString textureName = "AssetWorkbench/Capture/" + m_stage.GetName() + "/" + CORE::UInt32ToString( ++m_textureCounter );
        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName.STL_String(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                      width, height, 0, CaptureFormat, Ogre::TU_RENDERTARGET );
        if ( !m_texture )
            return false;
        if ( m_texture->getFormat() != CaptureFormat )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageCaptureTarget: The render system gives the capture texture another format than half float RGBA: the matte of additive light is not exact" );
        m_renderTarget = m_texture->getBuffer()->getRenderTarget();
        if ( GUCEF_NULL == m_renderTarget )
        {
            ReleaseTexture();
            return false;
        }
        m_renderTarget->setAutoUpdated( false );
        // a depth buffer of its own, as the texture of the stage has
        static Ogre::uint16 depthPools = 5000;
        m_renderTarget->setDepthBufferPool( ++depthPools );
        m_textureWidth = width;
        m_textureHeight = height;

        m_viewport = m_renderTarget->addViewport( m_camera );
        m_bloom.Release();
        m_viewport->setClearEveryFrame( true );
        m_viewport->setOverlaysEnabled( false );
        m_viewport->setVisibilityMask( m_visibilityMask );
        Ogre::Viewport* stageViewport = m_stage.GetRenderTexture() ? m_stage.GetRenderTexture()->getBuffer()->getRenderTarget()->getViewport( 0 ) : GUCEF_NULL;
        if ( GUCEF_NULL != stageViewport )
            m_viewport->setMaterialScheme( stageViewport->getMaterialScheme() );
        m_bloom.SetEnabled( m_stage.GetBloom().IsEnabled() );
        m_bloom.SetExposureEv( m_stage.GetBloom().GetExposureEv() );
        m_bloom.SetSettings( m_stage.GetBloom().GetSettings() );
        m_bloom.Attach( m_viewport );
        m_listener = listener;
        if ( GUCEF_NULL != m_listener )
            m_renderTarget->addListener( m_listener );
        SetTileRect( width, height );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The capture texture of " << width << "x" << height << " of " << m_stage.GetName() << " cannot be made: " << e.getFullDescription() );
        ReleaseTexture();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::ReleaseTexture( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_renderTarget )
    {
        if ( GUCEF_NULL != m_listener )
            m_renderTarget->removeListener( m_listener );
        m_renderTarget->removeAllViewports();
        m_bloom.Release();
    }
    if ( m_texture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
        Ogre::TextureManager::getSingleton().remove( m_texture );
    m_texture.reset();
    m_renderTarget = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    m_listener = GUCEF_NULL;
    m_textureWidth = 0;
    m_textureHeight = 0;
    m_tileWidth = 0;
    m_tileHeight = 0;
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::Release( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    try
    {
        ReleaseTexture();
        Ogre::SceneManager* sceneManager = m_stage.GetSceneManager();
        if ( GUCEF_NULL != sceneManager && GUCEF_NULL != m_camera )
        {
            m_cameraNode->detachObject( m_camera );
            sceneManager->destroyCamera( m_camera );
            sceneManager->destroySceneNode( m_cameraNode );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be released: " << e.getFullDescription() );
    }
    m_camera = GUCEF_NULL;
    m_cameraNode = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::IsValid( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_viewport && GUCEF_NULL != m_camera;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::GetTextureWidth( void ) const
{GUCEF_TRACE;

    return m_textureWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::GetTextureHeight( void ) const
{GUCEF_TRACE;

    return m_textureHeight;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
COgreStageCaptureTarget::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreStageCaptureTarget::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreStageCaptureTarget::GetCameraNode( void ) const
{GUCEF_TRACE;

    return m_cameraNode;
}

/*-------------------------------------------------------------------------*/

Ogre::Viewport*
COgreStageCaptureTarget::GetViewport( void ) const
{GUCEF_TRACE;

    return m_viewport;
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::CopyMainCamera( CWorkbenchViewLayout::EProjection projection )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::Camera* main = m_stage.GetCamera();
    if ( GUCEF_NULL == main || GUCEF_NULL == m_camera )
        return;
    Ogre::SceneNode* mainNode = main->getParentSceneNode();
    if ( GUCEF_NULL != mainNode )
    {
        m_cameraNode->setPosition( mainNode->_getDerivedPosition() );
        m_cameraNode->setOrientation( mainNode->_getDerivedOrientation() );
    }
    m_camera->resetFrustumExtents();
    m_camera->setFOVy( main->getFOVy() );
    m_camera->setNearClipDistance( main->getNearClipDistance() );
    m_camera->setFarClipDistance( main->getFarClipDistance() );
    m_camera->setAspectRatio( main->getAspectRatio() );
    m_camera->setPolygonMode( main->getPolygonMode() );
    if ( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == projection )
    {
        m_camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        m_camera->setOrthoWindowHeight( m_stage.GetMainOrthoHeight() );
    }
    else
        m_camera->setProjectionType( Ogre::PT_PERSPECTIVE );
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::GetCameraState( CStageCameraState& camera ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_camera || GUCEF_NULL == m_cameraNode )
        return;
    const Ogre::Vector3& position = m_cameraNode->_getDerivedPosition();
    const Ogre::Quaternion& orientation = m_cameraNode->_getDerivedOrientation();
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
COgreStageCaptureTarget::SetVisibilityMask( UInt32 mask )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_visibilityMask = mask;
    if ( GUCEF_NULL != m_viewport )
        m_viewport->setVisibilityMask( mask );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::GetVisibilityMask( void ) const
{GUCEF_TRACE;

    return m_visibilityMask;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::SetTileRect( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_viewport || width < 1 || height < 1 || width > m_textureWidth || height > m_textureHeight )
        return false;
    if ( width == m_tileWidth && height == m_tileHeight )
        return true;
    // a little over the pixel so that the viewport does not round to the pixel before
    const Float32 fw = (Float32) m_textureWidth;
    const Float32 fh = (Float32) m_textureHeight;
    const Float32 relativeWidth = width == m_textureWidth ? 1.0f : ( (Float32) width + 0.01f ) / fw;
    const Float32 relativeHeight = height == m_textureHeight ? 1.0f : ( (Float32) height + 0.01f ) / fh;
    m_viewport->setDimensions( 0.0f, 0.0f, relativeWidth, relativeHeight );
    m_tileWidth = (UInt32) m_viewport->getActualWidth();
    m_tileHeight = (UInt32) m_viewport->getActualHeight();
    if ( m_tileWidth != width || m_tileHeight != height )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The viewport of " << width << "x" << height << " became " << m_tileWidth << "x" << m_tileHeight );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::GetTileWidth( void ) const
{GUCEF_TRACE;

    return m_tileWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageCaptureTarget::GetTileHeight( void ) const
{GUCEF_TRACE;

    return m_tileHeight;
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL != m_camera )
        m_camera->setFrustumExtents( left, right, top, bottom );
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::SetPictureExtents( Float32 /* left */, Float32 /* right */, Float32 /* top */, Float32 /* bottom */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::ResetFrustumExtents( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL != m_camera )
        m_camera->resetFrustumExtents();
}

/*-------------------------------------------------------------------------*/

void
COgreStageCaptureTarget::SetClearColour( Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL != m_viewport )
        m_viewport->setBackgroundColour( Ogre::ColourValue( red, green, blue, 1.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::Render( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsValid() )
        return false;
    try
    {
        m_renderTarget->update();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be drawn: " << e.getFullDescription() );
        return false;
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be drawn: " << e.what() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureTarget::Read( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsValid() || 0 == m_tileWidth || 0 == m_tileHeight )
        return false;
    try
    {
        const UInt32 width = m_tileWidth;
        const UInt32 height = m_tileHeight;
        const UInt32 halfBytes = width * height * (UInt32) Ogre::PixelUtil::getNumElemBytes( CaptureFormat );
        if ( m_halfFloats.GetBufferSize() < halfBytes )
            m_halfFloats.SetBufferSize( halfBytes, false );
        pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, static_cast< TBuildinDataType >( GUCEF_DATATYPE_FLOAT32 ) ) );
        Ogre::PixelBox halfBox( width, height, 1, CaptureFormat, m_halfFloats.GetBufferPtr() );
        Ogre::PixelBox floatBox( width, height, 1, Ogre::PF_FLOAT32_RGBA, pixels->GetDataPtr() );
        m_renderTarget->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), halfBox );
        Ogre::PixelUtil::bulkPixelConversion( halfBox, floatBox );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageCaptureTarget: The capture target of " << m_stage.GetName() << " cannot be read back: " << e.getFullDescription() );
        pixels.Unlink();
        return false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
