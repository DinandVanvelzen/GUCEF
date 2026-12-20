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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGECAPTURETARGET_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGECAPTURETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Compositor/OgreCompositorWorkspaceListener.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#include "pluginglueOGRENEXT_COgreNextBloom.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Camera;
    class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextWorkbenchStage;
class COgreNextStageBackend;

/**
 *  The half float render texture with a camera and a compositor workspace of its own that the photos of a stage are drawn in. The
 *  workspace clears the whole texture and draws the scene of the stage into the rectangle of the tile at the top left corner of it.
 *  The clear colour is set on the clear pass every time the workspace draws, so a photo that needs two colours per tile does not make
 *  the workspace again; the visibility mask and the rectangle of the tile are part of the workspace, which is made again before the
 *  next draw when one of them changed. The lights that follow the camera are turned to the camera of the target before its scene
 *  pass draws. The workspace is handed to the frame that the backend runs, so Render() works inside DrawFrame() only. While the
 *  stage is frozen for a capture the camera asks for the most detailed level of every model. A photo has the bloom of the stage.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageCaptureTarget : public ASSETWORKBENCH::CIStageCaptureTarget, public Ogre::CompositorWorkspaceListener
{
    public:

    static const UInt32 DefaultMaxRenderTile = 2048;    /**< the render tile size the probe starts with by default */
    static const UInt32 MinRenderTile = 256;            /**< the probe does not go below this */

    /** The level of detail factor of the camera of a frozen stage: the most detailed level of every item */
    static const Float32 FrozenLodBias;

    COgreNextStageCaptureTarget( COgreNextWorkbenchStage& stage, COgreNextStageBackend& backend );

    virtual ~COgreNextStageCaptureTarget() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The largest render tile size up to 'configuredMax' that the render system makes a half float render texture of: the size is
     *  halved down to MinRenderTile (a configured size below that is taken as it is). The answer is remembered per configured size.
     *  The configured size when the render system has no texture manager; 0 when no size works.
     */
    static UInt32 ProbeMaxTileSize( UInt32 configuredMax = DefaultMaxRenderTile );

    /** Forgets what the probe found */
    static void ResetProbe( void );

    virtual bool Ensure( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the texture, the workspace and the camera out of the scene manager of the stage, which has to be there still */
    virtual void Release( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsValid( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void CopyMainCamera( ASSETWORKBENCH::CWorkbenchViewLayout::EProjection projection ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetCameraState( ASSETWORKBENCH::CStageCameraState& camera ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisibilityMask( UInt32 mask ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetTileRect( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetPictureExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetFrustumExtents( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetClearColour( Float32 red, Float32 green, Float32 blue ) GUCEF_VIRTUAL_OVERRIDE;

    /** Hands the workspace to the frame of the backend that is under way; false with the reason in the log when there is none */
    virtual bool Render( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The tile as RGBA Float32, the first row at the top */
    virtual bool Read( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    /** The visibility mask that was set; the flag of the fill of a view is never part of what the scene pass lets through */
    UInt32 GetVisibilityMask( void ) const;

    UInt32 GetTextureWidth( void ) const;

    UInt32 GetTextureHeight( void ) const;

    /** The size of the tile that is drawn and read */
    UInt32 GetTileWidth( void ) const;

    UInt32 GetTileHeight( void ) const;

    Ogre::Camera* GetCamera( void ) const;

    Ogre::SceneNode* GetCameraNode( void ) const;

    Ogre::TextureGpu* GetTexture( void ) const;

    /** NULL until the first Render() and while a change has it made again */
    Ogre::CompositorWorkspace* GetWorkspace( void ) const;

    /** Called around the draw of the workspace: a stage in wireframe draws its content as lines between the two */
    virtual void workspacePreUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void workspacePosUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    /** Called when a pass of the workspace is about to draw: sets the clear colour, and turns the lights to the camera before the scene pass */
    virtual void passPreExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the workspace out of the compositor manager; the next Render() makes it again. The stage calls it before the shadow node that the workspace names changes */
    void ReleaseWorkspace( void );

    private:

    COgreNextStageCaptureTarget( const COgreNextStageCaptureTarget& src );
    COgreNextStageCaptureTarget& operator=( const COgreNextStageCaptureTarget& src );

    bool MakeCamera( void );

    void ReleaseTexture( void );

    bool MakeWorkspace( void );

    private:

    COgreNextWorkbenchStage& m_stage;
    COgreNextStageBackend& m_backend;
    Ogre::Camera* m_camera;
    Ogre::Camera* m_pictureCamera;      /**< the view of the whole picture that the tile of m_camera is a part of: the shadow maps are fitted to it */
    Ogre::SceneNode* m_cameraNode;
    bool m_hasPictureExtents;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    CORE::CString m_workspaceName;
    CORE::CString m_appliedShadowNode;  /**< the shadow node that the scene pass of the workspace there is names; empty without one */
    UInt32 m_textureWidth;
    UInt32 m_textureHeight;
    UInt32 m_tileWidth;
    UInt32 m_tileHeight;
    UInt32 m_visibilityMask;
    UInt32 m_appliedMask;
    UInt32 m_appliedTileWidth;
    UInt32 m_appliedTileHeight;
    Float32 m_clearColour[ 3 ];
    UInt32 m_textureCounter;
    bool m_workspaceStale;
    bool m_appliedBloom;            /**< the stage had its bloom on when the workspace there is was made */
    PLUGINGLUE::OGRENEXT::COgreNextBloom m_bloom;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGECAPTURETARGET_H ? */
