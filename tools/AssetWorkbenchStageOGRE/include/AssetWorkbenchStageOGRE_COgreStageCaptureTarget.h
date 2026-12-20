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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H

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

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H
#include "AssetWorkbenchStageOGRE_COgreStageBloom.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreWorkbenchStage;

/**
 *  The surface a photo of a stage is rendered through: a half float RGBA render texture (PF_FLOAT16_RGBA, so a render over
 *  white does not saturate and the difference matte is exact for every blend kind) with a camera of its own in the scene
 *  manager of the stage, and one viewport with the capture mask of the stage. The stage owns it (COgreWorkbenchStage::GetCaptureTarget()).
 *
 *  The texture has the size of a render tile, not of the picture; the viewport covers the top left part of it that the tile
 *  needs (SetTileRect()), so the texture is not made again per tile. The camera copies the pose and the lens of the main camera
 *  of the stage once per photo (CopyMainCamera()); the controller may move afterwards without effect on the photo. Every tile
 *  sets the off-centre frustum of its part of the picture (SetFrustumExtents()).
 *
 *  Draw it inside a frame of the window, as the stage itself (COgreWorkbenchStage::RenderCaptureTarget()).
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageCaptureTarget : public ASSETWORKBENCH::CIStageCaptureTarget
{
    public:

    static const UInt32 DefaultMaxRenderTile = 2048;    /**< the render tile size the probe starts with by default */
    static const UInt32 MinRenderTile = 256;            /**< the probe does not go below this */

    explicit COgreStageCaptureTarget( COgreWorkbenchStage& stage );

    virtual ~COgreStageCaptureTarget() GUCEF_VIRTUAL_OVERRIDE;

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

    /** As above with the listener that the last call with one gave; none before one */
    virtual bool Ensure( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture, the viewport, the camera and its node go */
    virtual void Release( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsValid( void ) const GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetTextureWidth( void ) const;
    UInt32 GetTextureHeight( void ) const;

    Ogre::TexturePtr GetTexture( void ) const;
    Ogre::Camera* GetCamera( void ) const;
    Ogre::SceneNode* GetCameraNode( void ) const;
    Ogre::Viewport* GetViewport( void ) const;

    /**
     *  Copies the pose, the field of view, the clip distances and the polygon mode of the main camera of the stage, with this
     *  projection; orthographic uses the window height of the main camera (COgreWorkbenchStage::GetMainOrthoHeight())
     */
    virtual void CopyMainCamera( ASSETWORKBENCH::CWorkbenchViewLayout::EProjection projection ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetCameraState( ASSETWORKBENCH::CStageCameraState& camera ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The visibility mask of the viewport; CStageVisibilityMask::GetCaptureMask() after Ensure() */
    virtual void SetVisibilityMask( UInt32 mask ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetVisibilityMask( void ) const;

    /** The viewport covers this many pixels at the top left of the texture; false when that is larger than the texture */
    virtual bool SetTileRect( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetTileWidth( void ) const;
    UInt32 GetTileHeight( void ) const;

    /** The off-centre frustum at the near plane, in eye space (Ogre::Frustum::setFrustumExtents()) */
    virtual void SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) GUCEF_VIRTUAL_OVERRIDE;

    /** Nothing to do: the shadow maps are fitted to the bounds of the content (COgreBoundsShadowCameraSetup), not to the view */
    virtual void SetPictureExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetFrustumExtents( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The clear colour of the viewport, alpha 1 */
    virtual void SetClearColour( Float32 red, Float32 green, Float32 blue ) GUCEF_VIRTUAL_OVERRIDE;

    /** Draws the viewport into the texture; call it inside a frame of the window */
    virtual bool Render( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The pixels of the tile rectangle as RGBA Float32 values, the first row at the top */
    virtual bool Read( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageCaptureTarget( const COgreStageCaptureTarget& src );
    COgreStageCaptureTarget& operator=( const COgreStageCaptureTarget& src );

    bool MakeCamera( void );
    void ReleaseTexture( void );

    private:

    COgreWorkbenchStage& m_stage;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_renderTarget;
    Ogre::Viewport* m_viewport;
    COgreStageBloom m_bloom;                   /**< the bloom of the stage, for the viewport of the capture */
    Ogre::RenderTargetListener* m_listener;
    Ogre::RenderTargetListener* m_lastListener;     /**< the listener of the last Ensure() that had one, kept over Release() */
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

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H ? */
