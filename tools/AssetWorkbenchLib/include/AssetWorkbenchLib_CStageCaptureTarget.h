/*
 *  AssetWorkbenchLib: the off-screen surface of a stage that photos are rendered through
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

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H
#define ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreCamera.h>
#include <OgreSceneNode.h>
#include <OgreTexture.h>
#include <OgreRenderTexture.h>
#include <OgreRenderTargetListener.h>
#include <OgreViewport.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchStage;

/**
 *  The surface a photo of a stage is rendered through: a half float RGBA render texture (PF_FLOAT16_RGBA, so a render over
 *  white does not saturate and the difference matte is exact for every blend kind) with a camera of its own in the scene
 *  manager of the stage, and one viewport with the capture mask of the stage. The stage owns it (CWorkbenchStage::GetCaptureTarget()).
 *
 *  The texture has the size of a render tile, not of the picture; the viewport covers the top left part of it that the tile
 *  needs (SetTileRect()), so the texture is not made again per tile. The camera copies the pose and the lens of the main camera
 *  of the stage once per photo (CopyMainCamera()); the controller may move afterwards without effect on the photo. Every tile
 *  sets the off-centre frustum of its part of the picture (SetFrustumExtents()).
 *
 *  Draw it inside a frame of the window, as the stage itself (CWorkbenchStage::RenderCaptureTarget()).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageCaptureTarget
{
    public:

    static const UInt32 DefaultMaxRenderTile = 2048;    /**< the render tile size the probe starts with by default */
    static const UInt32 MinRenderTile = 256;            /**< the probe does not go below this */

    explicit CStageCaptureTarget( CWorkbenchStage& stage );

    ~CStageCaptureTarget();

    /**
     *  The largest square render texture of the capture format the render system makes, from 'configuredMax' halving on an
     *  Ogre exception down to MinRenderTile (a configured size below that is tried as it is): Ogre does not tell the largest
     *  texture size. The result is kept for the session per configured size and logged once; 0 when none can be made (or there
     *  is no render system)
     */
    static UInt32 ProbeMaxTileSize( UInt32 configuredMax = DefaultMaxRenderTile );

    /** Forgets what the probe found, so the next call probes again */
    static void ResetProbe( void );

    /**
     *  A texture of at least this size: the one there is when it is large enough, a new one otherwise. 'listener' is told about
     *  the viewport updates (the stage turns its camera-space lights with it). False with a logged reason when it cannot be made
     */
    bool Ensure( UInt32 width, UInt32 height, Ogre::RenderTargetListener* listener );

    /** The texture, the viewport, the camera and its node go */
    void Release( void );

    bool IsValid( void ) const;

    UInt32 GetTextureWidth( void ) const;
    UInt32 GetTextureHeight( void ) const;

    Ogre::TexturePtr GetTexture( void ) const;
    Ogre::Camera* GetCamera( void ) const;
    Ogre::SceneNode* GetCameraNode( void ) const;
    Ogre::Viewport* GetViewport( void ) const;

    /**
     *  Copies the pose, the field of view, the clip distances and the polygon mode of the main camera of the stage, with this
     *  projection; orthographic uses the window height of the main camera (CWorkbenchStage::GetMainOrthoHeight())
     */
    void CopyMainCamera( CWorkbenchViewLayout::EProjection projection );

    /** The visibility mask of the viewport; CWorkbenchStage::GetCaptureMask() after Ensure() */
    void SetVisibilityMask( UInt32 mask );

    UInt32 GetVisibilityMask( void ) const;

    /** The viewport covers this many pixels at the top left of the texture; false when that is larger than the texture */
    bool SetTileRect( UInt32 width, UInt32 height );

    UInt32 GetTileWidth( void ) const;
    UInt32 GetTileHeight( void ) const;

    /** The off-centre frustum at the near plane, in eye space (Ogre::Frustum::setFrustumExtents()) */
    void SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom );

    void ResetFrustumExtents( void );

    /** The clear colour of the viewport, alpha 1 */
    void SetClearColour( Float32 red, Float32 green, Float32 blue );

    /** Draws the viewport into the texture; call it inside a frame of the window */
    bool Render( void );

    /** The pixels of the tile rectangle as RGBA Float32 values, the first row at the top */
    bool Read( IMAGE::TPixelMapPtr& pixels );

    private:

    CStageCaptureTarget( const CStageCaptureTarget& src );
    CStageCaptureTarget& operator=( const CStageCaptureTarget& src );

    bool MakeCamera( void );
    void ReleaseTexture( void );

    private:

    CWorkbenchStage& m_stage;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_renderTarget;
    Ogre::Viewport* m_viewport;
    Ogre::RenderTargetListener* m_listener;
    UInt32 m_textureWidth;
    UInt32 m_textureHeight;
    UInt32 m_tileWidth;
    UInt32 m_tileHeight;
    UInt32 m_visibilityMask;
    UInt32 m_textureCounter;
    CORE::CDynamicBuffer m_halfFloats;      /**< the read back before the conversion to Float32, kept between tiles */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURETARGET_H ? */
