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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#include "pluginglueOGRENEXT_COgreNextBloom.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

namespace Ogre
{
    class Camera;
    class CompositorWorkspace;
    struct HlmsMacroblock;
    class HlmsDatablock;
    class Light;
    class SceneManager;
    class SceneNode;
    class TextureGpu;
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

class COgreNextStageBackend;
class COgreNextStageModel;
class COgreNextStageScene;
class COgreNextStageMaterialPreview;
class COgreNextStageLineSet;
class COgreNextStageDebugOverlay;
class COgreNextStageViewSlot;
class COgreNextStageLightRig;
class COgreNextStageShadows;
class COgreNextStageBackdrop;
class COgreNextStageViewListener;
class COgreNextStageCaptureTarget;

/**
 *  The stage of the cook target "ogrenext": a scene manager with a camera and a content node, a render target of its own (a
 *  TextureGpu of 8 bits per channel whose sRGB format encodes the linear light that the shaders write) and a compositor workspace that clears the target and draws the scene
 *  into the view rectangle. One view fills the surface, or the rectangle of the photo frame when SetViewFrameAspect() asks for one.
 *
 *  Render() has to run inside a frame that the backend started (COgreNextStageBackend::DrawFrame()): it hands the workspace of
 *  the stage to that frame. ReadPixels() reads the target back as RGBA with the first row at the top, for every render system.
 *
 *  The models of the stage (COgreNextStageModel) are items in the content node. The bounds and the statistics of the content are
 *  those of the loaded models; the bounds of a loaded scene (COgreNextStageScene) count as well. A material preview
 *  (COgreNextStageMaterialPreview) shows its shape as a model of the stage.
 *
 *  The line sets (COgreNextStageLineSet) and the debug overlays (COgreNextStageDebugOverlay) hang in the content node; the grid and
 *  the axes are line sets of the stage in the root node. The visibility flags of every one of them are the bits of its visibility
 *  kind, and the scene pass leaves out the kinds that the view hides (SetViewDisplay()).
 *
 *  The surface is divided in the views of the layout (SetViewLayout()): every view has a camera of its own (a perspective view
 *  follows the controller, an orthographic one looks at the point the controller looks at from one of three directions) and a
 *  scene pass of the workspace that draws into the rectangle of the view. Where the views do not take all of the surface (several
 *  views, the frame of a photo) the surface has the colour of the gap and every view is filled with the background colour first.
 *  The backdrop of the stage (COgreNextStageBackdrop) draws the background picture and the squares that show where a photo is
 *  transparent behind the content of a single view.
 *
 *  The lights of the rig (COgreNextStageLightRig) are one set of lights. OgreNext collects the lights of a frame before its
 *  workspaces draw, so the lights that follow the camera are turned to the camera of a view when the scene pass of that view is
 *  about to draw (COgreNextStageViewListener).
 *
 *  The capture target (GetCaptureTarget()) is a half float render texture with a camera and a workspace of its own that the photos of the
 *  stage are drawn in; it is made on first use. While the stage is frozen for a capture the time factor of the controllers of OgreNext is
 *  0 and the camera of the capture target asks for the most detailed level of detail and the particle systems of the stage stand still.
 *
 *  With the bloom on (SetBloomEnabled(), off at first unless the defaults of the process say so) the views are drawn into a float texture
 *  and COgreNextBloom puts them with their bloom and the exposure on the surface: once for the whole surface, so the light of a view
 *  reaches a little over the gap to the next one. The capture target draws its photos with the same settings.
 *
 *  The lights that the rig lets cast shadows cast them when the backend has the capability shadows: a shadow node (COgreNextStageShadows)
 *  with one shadow map per such light is named by the scene pass of every view and of the capture target. Shadow far distance of the lights is set to the
 *  reach of the content from the camera of the view that draws, so the focused shadow camera covers the content and no more.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextWorkbenchStage : public ASSETWORKBENCH::CIWorkbenchStage
{
    public:

    COgreNextWorkbenchStage( COgreNextStageBackend& backend, const CORE::CString& name );

    virtual ~COgreNextWorkbenchStage() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The visibility flags that the scene pass of a view lets through: the kinds that SetViewDisplay() hides are left out, and the
     *  background picture is left out of every view of a layout of several views
     */
    UInt32 GetViewVisibilityMask( UInt32 viewIndex ) const;

    /** The camera of a view, NULL for a view that is not there */
    Ogre::Camera* GetViewCamera( UInt32 viewIndex ) const;

    /** The light of the rig of the index, NULL for an index that is not there */
    Ogre::Light* GetLight( UInt32 index ) const;

    /** Called by the pass listener when the scene pass of a view is about to draw: turns the lights that follow the camera to it */
    void OnViewPassStarting( UInt32 viewIndex );

    /** Turns the lights that follow the camera to a camera of this orientation; the capture target calls it before its scene pass draws */
    void TurnCameraLights( const Ogre::Quaternion& orientation );

    /**
     *  Called when a workspace of the stage is about to draw: in wireframe the datablocks of the content have a macroblock that draws
     *  lines until OnWorkspaceDrawn(). The datablocks are shared by the stages of the process, so they have it for that long only.
     */
    void OnWorkspaceDrawing( void );

    /** Called when a workspace of the stage has drawn */
    void OnWorkspaceDrawn( void );

    /** The line set of the grid, NULL before Initialize() */
    COgreNextStageLineSet* GetGridLineSet( void ) const;

    /** The line set of the axes, NULL before Initialize() */
    COgreNextStageLineSet* GetAxesLineSet( void ) const;

    /** The resource locations of the backend that made the stage */
    ASSETWORKBENCH::CIStageResourceLocations& GetResourceLocations( void ) const;

    /** The scene manager of the stage, NULL before Initialize() */
    Ogre::SceneManager* GetSceneManager( void ) const;

    Ogre::Camera* GetCamera( void ) const;

    /** The node that the content of the stage hangs in */
    Ogre::SceneNode* GetContentNode( void ) const;

    /** The render target of the stage, NULL before Initialize() */
    Ogre::TextureGpu* GetRenderTexture( void ) const;

    /** The workspace that draws the stage into its target, NULL before the first Render() and while a change has it made again */
    Ogre::CompositorWorkspace* GetWorkspace( void ) const;

    virtual bool Initialize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsInitialized( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Render( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDirty( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void MarkDirty( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadPixels( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetContentTransform( const Float32 rotationDegrees[ 3 ], const Float32 offset[ 3 ], Float32 scale, const Float32 pivot[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetContentTransform( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetContentToWorld( MATH::CTTransform3D< Float32 >& transform ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The box around the loaded models in the world; an empty box without one */
    virtual void GetContentBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& worldBounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The bounds of the loaded models, the number of different meshes and the sum of their statistics */
    virtual void CollectContentInfo( ASSETWORKBENCH::CStageContentInfo& info ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ApplyController( const ASSETWORKBENCH::COrbitController& controller ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetMainProjection( ASSETWORKBENCH::CWorkbenchViewLayout::EProjection projection, Float32 orthoHeight ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CWorkbenchViewLayout::EProjection GetMainProjection( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetMainOrthoHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetViewFrameAspect( Float32 aspect ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetViewFrameAspect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Takes a layout whose first view is a perspective one (the others are perspective or orthographic); false for another
     *  layout, and before Initialize()
     */
    virtual bool SetViewLayout( const ASSETWORKBENCH::CWorkbenchViewLayout& layout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const ASSETWORKBENCH::CWorkbenchViewLayout& GetViewLayout( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetViewCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetViewDisplay( UInt32 viewIndex, bool showGrid, bool showAxes, bool showBounds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetViewRect( UInt32 viewIndex, UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetViewCamera( UInt32 viewIndex, ASSETWORKBENCH::CStageCameraState& camera ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPickRay( const ASSETWORKBENCH::COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                             GEOMETRY::CTRay3D< Float32 >& ray ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetBackgroundColour( Float32 red, Float32 green, Float32 blue, Float32 alpha ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetBackgroundColour( Float32& red, Float32& green, Float32& blue, Float32& alpha ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The picture is fitted to the background output size, or to the view without one; false with a log line when it cannot be shown */
    virtual bool SetBackgroundImage( const IMAGE::TPixelMapPtr& image, ASSETWORKBENCH::CPhotoBackgroundCompositor::EImageFit fit ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasBackgroundImage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetBackgroundOutputSize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetBackgroundImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsTransparencyBackdropVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** One light of the scene for every light of the rig, up to CStageLightRig::MaxLights */
    virtual void SetLightRig( const ASSETWORKBENCH::CStageLightRig& rig ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const ASSETWORKBENCH::CStageLightRig& GetLightRig( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetLightCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetLightPowerScale( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the stage draws shadows: the backend has the capability shadows and a shadow node is made for the lights of the rig that cast */
    virtual bool AreShadowsActive( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The number of lights that cast a shadow now; 0 when AreShadowsActive() is false */
    virtual UInt32 GetShadowCasterCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the shadow node definition that the scene passes of the stage name; empty without shadows */
    const CORE::CString& GetShadowNodeName( void ) const;

    /**
     *  Sets the shadow far distance of the lights for a view whose camera is at 'cameraPosition': from the camera to the far side of the
     *  bounds of the content. Called before the pass of the view draws, which is before OgreNext fits the shadow cameras
     */
    void FitShadowsToCamera( const Float32 cameraPosition[ 3 ] );

    virtual void SetGridVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsGridVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetAxesVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAxesVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetGridUnit( Float32 unit ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetGridUnit( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Draws everything below the content node, and the static part of the scenes, as lines in the views and in the captures */
    virtual void SetWireframe( bool wireframe ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsWireframe( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageModel; it shows nothing until it loads a mesh. Given back with DestroyObject() */
    virtual ASSETWORKBENCH::CIStageModel* CreateModel( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageScene; it shows nothing until it loads a scene file. Given back with DestroyObject() */
    virtual ASSETWORKBENCH::CIStageScene* CreateScene( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageMaterialPreview. Given back with DestroyObject() */
    virtual ASSETWORKBENCH::CIStageMaterialPreview* CreateMaterialPreview( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyObject( ASSETWORKBENCH::CIStageObject* object ) GUCEF_VIRTUAL_OVERRIDE;

    /** The set of the name, made when it is not there; NULL before Initialize() or when HlmsUnlit cannot make the datablock of the lines */
    virtual ASSETWORKBENCH::CIStageLineSet* GetLineSet( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ClearLineSets( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageDebugOverlay; NULL before Initialize() or when it cannot be made. Given back with DestroyDebugOverlay() */
    virtual ASSETWORKBENCH::CIStageDebugOverlay* CreateDebugOverlay( const CORE::CString& name, bool inContentSpace ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyDebugOverlay( ASSETWORKBENCH::CIStageDebugOverlay* overlay ) GUCEF_VIRTUAL_OVERRIDE;

    /** The capture target with a texture of at least this size, made on first use; NULL with the reason in the log when it cannot be made */
    virtual ASSETWORKBENCH::CIStageCaptureTarget* GetCaptureTarget( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageCaptureTarget* GetExistingCaptureTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RenderCaptureTarget( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadCaptureTarget( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    /** What the bloom of the stages made from now on starts with */
    static void SetDefaultBloomEnabled( bool enabled );
    static void SetDefaultBloomExposureEv( Float32 exposureEv );

    /** The settings of the bloom; a change shows when the workspace is made again (SetBloomEnabled(), a resize) */
    PLUGINGLUE::OGRENEXT::COgreNextBloom& GetBloom( void );

    virtual void SetBloomEnabled( bool enabled ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBloomEnabled( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the materials of a bloom of this stage for a workspace; false when the bloom is off or, with one line in the log, cannot be had */
    bool PrepareBloom( PLUGINGLUE::OGRENEXT::COgreNextBloom& bloom, const CORE::CString& prefix );

    virtual bool IsCaptureFrozen( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Time factor 0 for the controllers of OgreNext (the first freeze of the process saves the factor); the capture camera takes the level of detail */
    virtual void BeginCaptureFreeze( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void EndCaptureFreeze( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< COgreNextStageViewSlot* > TViewSlotVector;
    typedef GUCEF::vector< UInt32 > TMaskVector;
    typedef GUCEF::vector< COgreNextStageModel* > TModelVector;
    typedef GUCEF::vector< COgreNextStageScene* > TSceneVector;
    typedef GUCEF::vector< COgreNextStageMaterialPreview* > TMaterialPreviewVector;
    typedef GUCEF::map< CORE::CString, COgreNextStageLineSet* > TLineSetMap;
    typedef GUCEF::vector< COgreNextStageDebugOverlay* > TDebugOverlayVector;
    typedef GUCEF::map< Ogre::ParticleSystem*, Float32 > TFrozenParticleMap;
    typedef GUCEF::map< Ogre::HlmsDatablock*, const Ogre::HlmsMacroblock* > TMacroblockMap;

    COgreNextWorkbenchStage( const COgreNextWorkbenchStage& src );
    COgreNextWorkbenchStage& operator=( const COgreNextWorkbenchStage& src );

    /** Makes the render target of m_width x m_height; false with the reason in the log */
    bool MakeRenderTexture( void );

    void ReleaseRenderTexture( void );

    /** Makes the workspace for the target, the clear colour and the views; the one there is goes first */
    bool MakeWorkspace( void );

    void ReleaseWorkspace( void );

    /** Gives the capture target back, with its texture, workspace and camera; the scene manager has to be there still */
    void ReleaseCaptureTarget( void );

    /** Makes or removes the cameras of the views so that there is one for every view of the layout */
    bool EnsureViewSlots( UInt32 count );

    /** The rectangles of the views: the cells of the layout with a gap between them, or the rectangle of the photo frame in the middle of the surface for a single view */
    void UpdateViewRects( void );

    /** Sets what the cameras hold that does not come from the controller: the aspect of every view and the projection of the main one */
    void ApplyCameraSettings( void );

    /** Puts the camera of an orthographic view at its side of the point the controller looks at */
    void RememberController( const ASSETWORKBENCH::COrbitController& controller );
    void PositionOrthographic( UInt32 viewIndex, const ASSETWORKBENCH::COrbitController& controller );

    /** Gives the backdrop the size of the main view and the alpha of the background, and the views their fill */
    void UpdateBackdrop( void );

    /** Makes the datablock of the lines and the sets of the grid and the axes; false with the reason in the log */
    bool MakeLineSets( void );

    /** Takes the line sets, the debug overlays and the datablock of the lines out of the scene */
    void ReleaseLineSets( void );

    /** Writes the lines of the grid and of the axes for the grid unit */
    void RebuildGrid( void );

    /** Makes the shadow node for the lights of the rig, or takes it away; the workspaces that name the node are released first when it changes */
    void ApplyShadows( void );

    /** Has the workspace made again when the visibility mask of one of the views changed */
    void UpdateViewMask( void );

    /** Whether the target keeps a colour between the views and around the frame of a photo: several views, or one view with a frame */
    bool HasViewGaps( void ) const;

    /** Shows or hides the line sets that the letter fade judges, for the camera of the next picture */
    void ApplyLetterFades( void );

    /** Stops the particle systems of the stage and remembers their speed; ReleaseParticles() gives it back to those that are there still */
    void FreezeParticles( void );

    void ReleaseParticles( void );

    /** Gives the datablocks of the objects at and below a node a macroblock that draws lines, and remembers the ones they had */
    void DrawAsLines( Ogre::SceneNode& node );

    /** Puts the static part of the scenes where the content node is */
    void PlaceStaticScenes( void );

    private:

    COgreNextStageBackend& m_backend;
    CORE::CString m_name;
    UInt32 m_width;
    UInt32 m_height;
    bool m_initialized;
    bool m_dirty;
    bool m_workspaceStale;          /**< the workspace is to be made again before it draws: the colour or the rectangle changed */

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    Ogre::SceneNode* m_transformNode;
    Ogre::SceneNode* m_contentNode;
    Ogre::TextureGpu* m_renderTexture;
    Ogre::CompositorWorkspace* m_workspace;
    CORE::CString m_renderTextureName;
    CORE::CString m_workspaceName;
    UInt32 m_generation;            /**< makes the names of the render target and of the workspace definitions unique over the lives of the stage */

    Float32 m_backgroundColour[ 4 ];
    ASSETWORKBENCH::CWorkbenchViewLayout m_layout;
    ASSETWORKBENCH::CWorkbenchViewLayout::EProjection m_mainProjection;
    Float32 m_mainOrthoHeight;
    Float32 m_controllerOrthoHeight;
    Float32 m_frameAspect;
    TViewSlotVector m_slots;        /**< one for every view of the layout; the first one has the camera of GetCamera() */
    ASSETWORKBENCH::CStageLightRig m_lightRig;      /**< the rig that the lights of the scene show; kept over a restart of the stage */
    COgreNextStageLightRig* m_lights;
    COgreNextStageShadows* m_shadows;
    COgreNextStageBackdrop* m_backdrop;
    COgreNextStageViewListener* m_viewListener;
    ASSETWORKBENCH::COrbitController* m_lastController;
    bool m_hasController;
    bool m_gridVisible;
    bool m_axesVisible;
    Float32 m_gridUnit;
    bool m_wireframe;
    TMacroblockMap m_shadedMacroblocks;     /**< while a workspace draws in wireframe: what the datablocks have outside of it */
    UInt32 m_captureFreezes;
    COgreNextStageCaptureTarget* m_captureTarget;   /**< made by GetCaptureTarget() */
    CORE::CString m_lineDatablockName;
    TLineSetMap m_lineSets;         /**< the sets made by GetLineSet(), by name */
    TDebugOverlayVector m_debugOverlays;
    COgreNextStageLineSet* m_gridSet;
    COgreNextStageLineSet* m_axesSet;
    TMaskVector m_appliedViewMasks; /**< the visibility masks of the scene passes of the workspace there is */
    TModelVector m_models;          /**< the models made by CreateModel() and not given back yet */
    TSceneVector m_scenes;          /**< the scenes made by CreateScene() and not given back yet */
    TMaterialPreviewVector m_materialPreviews;  /**< the previews made by CreateMaterialPreview() and not given back yet */
    bool m_bloomEnabled;
    bool m_bloomWarned;             /**< the log has said that the bloom cannot be had */
    PLUGINGLUE::OGRENEXT::COgreNextBloom m_bloom;   /**< its materials belong to the workspace there is */
    TFrozenParticleMap m_frozenParticles;           /**< the speed of the particle systems before the freeze */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTWORKBENCHSTAGE_H ? */
