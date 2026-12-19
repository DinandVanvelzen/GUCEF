/*
 *  AssetWorkbenchStageOGRE: a scene, a camera and a render texture that an asset is shown in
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreSceneManager.h>
#include <OgreCamera.h>
#include <OgreSceneNode.h>
#include <OgreLight.h>
#include <OgreManualObject.h>
#include <OgreTexture.h>
#include <OgreRenderTexture.h>
#include <OgreViewport.h>
#include <OgreRectangle2D.h>
#include <OgreMaterial.h>
#include <OgreShadowCameraSetup.h>

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#include "AssetWorkbenchStageOGRE_COgreStageCaptureTarget.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H
#include "AssetWorkbenchStageOGRE_COgreStageLodBias.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGELODBIAS_H ? */

#ifndef ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#include "AssetWorkbenchLib_SStageLineVertex.h"
#define ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#endif /* ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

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

class CStageViewportListener;
class COgreBoundsShadowCameraSetup;
class COgreStageLineSet;
class COgreStageDebugOverlay;
class COgreStageMaterialPreview;
class COgreStageModel;
class COgreStageScene;
class COgreStageScene;

/**
 *  A scene of its own with a camera, lights, a grid and axes, that draws into a render texture: the surface of the model,
 *  material and scene views, and the render path of the capture and of the thumbnails. The asset hangs on GetContentNode().
 *
 *  The texture is drawn when Render() says so, which has to be inside a frame of the window (a frame listener, or between the
 *  steps of CAssetCapture): the render systems that need a frame around every pass (Vulkan) and the shader generator that
 *  adds the scene manager at the start of a frame rely on it. The picture reads back with ReadPixels() after that.
 *
 *  The lights are those of a CStageLightRig (SetLightRig()). Lights in camera space turn with the camera of the view that is
 *  drawn and sit around the point the controller looks at, so a model is lit the same from every side; lights in world space
 *  stay around the centre of the content. The presets name the built-in rigs: the key light of a studio, a three point set,
 *  ambient light only (flat) and a dim single light. A single ambient colour stands in for an environment: image based
 *  lighting is not made.
 *
 *  The surface is one view (a perspective camera that the orbit controller moves) or, with SetViewLayout(), several views of
 *  the same scene (CWorkbenchViewLayout): every view is a viewport of the one render texture with a camera of its own, so the
 *  views share the objects, the selection and the lights and cost one texture and one pass per view, drawn only when something
 *  changed. The orthographic views look at the point of the controller from a fixed side with an extent that follows the bounds
 *  of the controller; the lights turn with the camera of the view that is being drawn. Every view has its own grid, axes and
 *  bounding box display.
 *
 *  Behind the content the single view shows what is behind a photo: a background picture, placed as the photo places it
 *  (SetBackgroundImage()), and squares of two greys wherever the photo would be transparent (SetBackgroundColour() with an alpha
 *  below 1, or a picture with alpha). A photo does not render either of them: the picture is composited at the resolution of the
 *  photo (CPhotoBackgroundCompositor). Several views show neither.
 *
 *  For photos the stage has a capture target (GetCaptureTarget()): a half float render texture with a camera of its own in the
 *  same scene, drawn with the capture mask (GetCaptureMask()), so that a picture leaves out the grid, the axes, the bounds and
 *  the overlays while the interactive view keeps them, and the view the user looks at is not touched.
 *
 *  The class implements CIWorkbenchStage on Ogre 1.x, so that a caller that needs no Ogre type holds the interface. CreateModel() and
 *  CreateScene() and
 *  CreateMaterialPreview() make the model, the scene and the material preview of the line.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreWorkbenchStage : public ASSETWORKBENCH::CIWorkbenchStage
{
    public:

    enum ELightPreset
    {
        LIGHTPRESET_STUDIO = 0  ,
        LIGHTPRESET_THREE_POINT ,
        LIGHTPRESET_FLAT        ,
        LIGHTPRESET_DIM         ,
        LIGHTPRESET_COUNT
    };

    /** The visibility flags of what a view or a photo can leave out; everything else has all flags (EStageVisibilityKind) */
    enum EVisibility
    {
        VISIBILITY_GRID             = ASSETWORKBENCH::STAGEVISIBILITY_GRID ,
        VISIBILITY_AXES             = ASSETWORKBENCH::STAGEVISIBILITY_AXES ,
        VISIBILITY_BOUNDS           = ASSETWORKBENCH::STAGEVISIBILITY_BOUNDS ,
        VISIBILITY_OVERLAY          = ASSETWORKBENCH::STAGEVISIBILITY_OVERLAY ,         /**< the line objects of GetLineObject() other than "Bounds": normals, skeleton lines */
        VISIBILITY_BACKGROUNDIMAGE  = ASSETWORKBENCH::STAGEVISIBILITY_BACKGROUNDIMAGE   /**< the background picture of the preview */
    };

    /** The visibility mask of a photo: everything but the grid, the axes, the bounds, the background image and (unless asked) the overlays */
    static UInt32 GetCaptureMask( bool includeOverlays );

    explicit COgreWorkbenchStage( const CORE::CString& name );

    virtual ~COgreWorkbenchStage() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the scene manager, the camera and the texture of this size; needs the Root of Ogre with a render system */
    virtual bool Initialize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsInitialized( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the texture of another size; the picture is gone until Render() draws it again */
    virtual bool Resize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    Ogre::SceneManager* GetSceneManager( void ) const;
    Ogre::Camera* GetCamera( void ) const;
    Ogre::SceneNode* GetContentNode( void ) const;

    /**
     *  Turns, moves and scales the content as a whole, above what the views do to the content node: the content is scaled and
     *  then turned (degrees about x, then y, then z) about 'pivot', and moved by 'offset' (both in the units of the asset). For
     *  the photobooth; ResetContentTransform() takes it away
     */
    virtual void SetContentTransform( const Float32 rotationDegrees[ 3 ], const Float32 offset[ 3 ], Float32 scale, const Float32 pivot[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetContentTransform( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The node of SetContentTransform(), the parent of the content node; NULL before Initialize() */
    Ogre::SceneNode* GetContentTransformNode( void ) const;

    /** The placement of the content node in the world, with what SetContentTransform() does to it; the identity before Initialize() */
    virtual void GetContentToWorld( MATH::CTTransform3D< Float32 >& transform ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the entities below the content node in the world; the empty box without one */
    virtual void GetContentBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& worldBounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The bounds, the number of meshes and the sum of their statistics of the entities below the content node, added to what the
     *  info holds (the kind of the asset and the size of a picture are not known to the stage)
     */
    virtual void CollectContentInfo( ASSETWORKBENCH::CStageContentInfo& info ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The same for the entities below any scene node: what CAssetCapture lists for a scene it loaded below the content node */
    static void CollectEntityInfo( Ogre::SceneNode* root, ASSETWORKBENCH::CStageContentInfo& info );
    Ogre::TexturePtr GetRenderTexture( void ) const;
    virtual const CORE::CString& GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  The view
     */

    /** Moves the camera to where the controller says, with its field of view, aspect ratio and clip distances */
    virtual void ApplyController( const ASSETWORKBENCH::COrbitController& controller ) GUCEF_VIRTUAL_OVERRIDE;

    /** The background colour with alpha 1 */
    void SetBackgroundColour( Float32 red, Float32 green, Float32 blue );

    /**
     *  The background colour of the photo; alpha below 1 means that the photo is transparent there. The views always clear with the
     *  colour at alpha 1: a photo does not read the clear alpha (it is matted, see CDifferenceMatte)
     */
    virtual void SetBackgroundColour( Float32 red, Float32 green, Float32 blue, Float32 alpha ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetBackgroundColour( Float32& red, Float32& green, Float32& blue, Float32& alpha ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The size of the squares of the transparency backdrop in pixels of the view */
    static const UInt32 CheckerSquarePixels = 12;

    /** The longest side of the texture of the background picture of the preview; a larger picture is scaled down for it */
    static const UInt32 MaxPreviewSide = 4096;

    /**
     *  The background picture of the preview, fitted to the photo as CPhotoBackgroundCompositor::ComputePlacement() fits it; NULL
     *  takes it away. The picture is copied. False (no picture is shown then) when it cannot be made into a texture
     */
    virtual bool SetBackgroundImage( const IMAGE::TPixelMapPtr& image, ASSETWORKBENCH::CPhotoBackgroundCompositor::EImageFit fit ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasBackgroundImage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The size of the photo in pixels, which the preview places the background picture in (the fit mode centre depends on it).
     *  0 x 0 (the start) takes the pixels of the view
     */
    virtual void SetBackgroundOutputSize( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The corners of the rectangle of the background picture in the view, in normalised device coordinates (-1 the left and the
     *  bottom edge, 1 the right and the top edge; a cropped picture reaches past them); false without a picture
     */
    virtual bool GetBackgroundImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the squares of the transparency backdrop are shown */
    virtual bool IsTransparencyBackdropVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The projection of the main camera (the first view). Orthographic uses a window of 'orthoHeight' units; 0 or less makes it
     *  follow the controller: 2 * distance * tan( field of view / 2 ), so the framing at the point looked at stays and the wheel
     *  keeps zooming. Takes effect at once and at every ApplyController()
     */
    virtual void SetMainProjection( ASSETWORKBENCH::CWorkbenchViewLayout::EProjection projection, Float32 orthoHeight = 0.0f ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CWorkbenchViewLayout::EProjection GetMainProjection( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The height of the orthographic window of the main camera: the one set, or the one that follows the controller */
    virtual Float32 GetMainOrthoHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The aspect ratio (width over height) of the photo frame: the single view is the largest rectangle of that aspect in the
     *  texture, centred, and the backdrop fills the rest. 0 (the start) makes the view fill the texture. Only for the single view layout
     */
    virtual void SetViewFrameAspect( Float32 aspect ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetViewFrameAspect( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Lights the stage with this rig; lights past CStageLightRig::MaxLights are left out */
    virtual void SetLightRig( const ASSETWORKBENCH::CStageLightRig& rig ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const ASSETWORKBENCH::CStageLightRig& GetLightRig( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The number of Ogre lights of the rig that is shown; 0 before Initialize() */
    virtual UInt32 GetLightCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The Ogre light of the light of this index of the rig; NULL for an index that is not there */
    Ogre::Light* GetLight( UInt32 index ) const;

    /*
     *  Shadows
     */

    /**
     *  Whether the stage draws shadows: the rig has shadows on and at least one light that is enabled and casts shadows (point
     *  lights do not), and the shader generator runs. The shadows are texture shadows that the shader generator integrates in
     *  the lighting of the materials (Ogre's integrated shadow mapping of the RTSS), one shadow texture of the size of the rig per
     *  light that casts. The shadow cameras are fitted to the content (COgreBoundsShadowCameraSetup), not to the view, so every view and
     *  every tile of a photo sees the same shadows. Without shadows the stage draws exactly as it does without this feature
     */
    virtual bool AreShadowsActive( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The number of lights that cast shadows now; 0 when AreShadowsActive() is false */
    virtual UInt32 GetShadowCasterCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The material scheme the views of a stage with this many shadow casting lights draw with */
    static CORE::CString GetShadowSchemeName( UInt32 shadowCasterCount );

    /**
     *  The pixel format of the shadow textures of all stages (PF_DEPTH16 by default: depth compare in the sampler, the standard
     *  path of the shader generator). For measurements: a stage takes a new format at its next SetLightRig()
     */
    static void SetShadowTextureFormat( Ogre::PixelFormat format );
    static Ogre::PixelFormat GetShadowTextureFormat( void );

    /** The name of the material the stages draw the casters into the shadow textures with: Ogre's caster with the depth bias below */
    static const CORE::CString ShadowCasterMaterialName;

    /**
     *  The depth bias of the shadow casters of all stages (Pass::setDepthBias(): constant and slope scaled, negative is away from
     *  the light), against acne on the lit side of surfaces whose back faces cast too (two sided materials). The default is
     *  constant -1, slope -4: Ogre's caster has -1, -1, which leaves acne on two sided surfaces. For measurements; takes effect at once
     */
    static void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias );
    static void GetShadowCasterDepthBias( Float32& constantBias, Float32& slopeScaleBias );

    /** The shadow camera setup of the stage, with the sphere of the content it was last fitted to; NULL before shadows were used */
    const COgreBoundsShadowCameraSetup* GetShadowCameraSetup( void ) const;

    /** Lights the stage with the built-in rig of the preset */
    void SetLightPreset( ELightPreset preset );

    /**
     *  The power the lights of the rig are drawn with: pi while the lit materials of the shown entities all use the
     *  physically based metal_roughness lighting stage, which spreads the diffuse light over pi, 1 otherwise. So a light
     *  of intensity 1 gives a surface that faces it the same brightness in either kind of shading. Brought up to date
     *  before every viewport is drawn
     */
    virtual Float32 GetLightPowerScale( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the shader generator draws the material with the physically based metal_roughness lighting stage */
    static bool IsPhysicallyBased( const Ogre::MaterialPtr& material );

    /** The preset whose name the rig that is shown has, LIGHTPRESET_COUNT for a rig of another name */
    ELightPreset GetLightPreset( void ) const;

    static const char* GetLightPresetName( ELightPreset preset );

    virtual void SetGridVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsGridVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAxesVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAxesVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The size of one grid cell and of the axes, in the units of the asset; the grid is made again */
    virtual void SetGridUnit( Float32 unit ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Float32 GetGridUnit( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The bloom of the views: enabled by --bloom on; the views get it when they are (re)built */
    COgreStageBloom& GetBloom( void );

    /** Switches the bloom of all views and rebuilds the views */
    virtual void SetBloomEnabled( bool enabled ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsBloomEnabled( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Draws the polygons as lines (the polygon mode of the camera) */
    virtual void SetWireframe( bool wireframe ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsWireframe( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  The views
     */

    /** Divides the surface into the views of the layout; the first cell has to be a perspective view. False (the layout stays) otherwise */
    virtual bool SetViewLayout( const ASSETWORKBENCH::CWorkbenchViewLayout& layout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const ASSETWORKBENCH::CWorkbenchViewLayout& GetViewLayout( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetViewCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** What the view draws of the grid, the axes and the bounds, on top of the display of the whole stage */
    virtual bool SetViewDisplay( UInt32 viewIndex, bool showGrid, bool showAxes, bool showBounds ) GUCEF_VIRTUAL_OVERRIDE;

    /** The pixels of the texture that the view draws in; false for a view that is not there */
    virtual bool GetViewRect( UInt32 viewIndex, UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The ray of the controller through a point of a surface that shows this stage (in the pixels of the surface, from its top
     *  left corner): the point is taken to the view of the perspective camera it is in, and the ray goes through the middle of
     *  that pixel. False for a point outside of such a view, or a surface without pixels. The view of a view index found is set
     *  when the pointer is not NULL
     */
    virtual bool GetPickRay( const ASSETWORKBENCH::COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                             GEOMETRY::CTRay3D< Float32 >& ray ) const GUCEF_VIRTUAL_OVERRIDE;

    /** As above, and the index of the view the point is in is set when the pointer is not NULL */
    bool GetPickRay( const ASSETWORKBENCH::COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                     GEOMETRY::CTRay3D< Float32 >& ray, UInt32* viewIndex ) const;

    /** The camera of a view; NULL for a view that is not there */
    Ogre::Camera* GetViewCamera( UInt32 viewIndex ) const;

    /** The pose, projection, field of view and clip distances of the camera of a view; false for a view that is not there */
    virtual bool GetViewCamera( UInt32 viewIndex, ASSETWORKBENCH::CStageCameraState& camera ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Pixels of the texture between two views */
    enum
    {
        VIEW_GAP = 2
    };

    /*
     *  Drawing
     */

    /** Draws the scene into the texture; call it inside a frame of the window */
    virtual bool Render( void ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Photos
     */

    /**
     *  The capture target with a texture of at least this size, made on first use and kept while the size is not exceeded; NULL
     *  when it cannot be made (larger than the tile size the render system takes, see COgreStageCaptureTarget::ProbeMaxTileSize())
     */
    virtual COgreStageCaptureTarget* GetCaptureTarget( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    /** The capture target when it is there; NULL otherwise */
    virtual COgreStageCaptureTarget* GetExistingCaptureTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Draws the capture target; call it inside a frame of the window */
    virtual bool RenderCaptureTarget( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The picture of the viewport of the capture target as RGBA Float32, the first row at the top */
    virtual bool ReadCaptureTarget( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a BeginCaptureFreeze() is open (a CStageCaptureScope has one): the scene is frozen, animation time is not advanced */
    virtual bool IsCaptureFrozen( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Whether something changed since the texture was drawn last (or an animation runs): the application draws when it does */
    virtual bool IsDirty( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void MarkDirty( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The picture of the texture as RGBA with 8 bits per channel, the first row at the top; false when the read back fails */
    virtual bool ReadPixels( IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    /** A line object that this stage owns, for the overlays of the views, attached to the content node: made once per name */
    Ogre::ManualObject* GetLineObject( const CORE::CString& name );

    /** Takes the line objects away again, with what they draw */
    void ClearLineObjects( void );

    /** The vertices of the line objects: a position and a colour each */
    typedef ASSETWORKBENCH::SStageLineVertex SLineVertex;
    typedef ASSETWORKBENCH::TStageLineVertexVector TLineVertexVector;

    /** Rewrites a line object with segments (pairs of points) of a colour each */
    static void FillLineObject( Ogre::ManualObject& object, const TLineVertexVector& vertices );

    /** Adds the twelve edges of a box to a list of lines */
    static void AddBoxLines( TLineVertexVector& lines, const Ogre::AxisAlignedBox& box, Float32 red, Float32 green, Float32 blue );

    /*
     *  CIWorkbenchStage: objects in the content node
     */

    /**
     *  A COgreStageModel that shows its model in the content node. Made also before Initialize(); the entity is made when a model is
     *  loaded. Owned by the stage, given back with DestroyObject(); the stage releases what is left of them when it is destroyed
     */
    virtual ASSETWORKBENCH::CIStageModel* CreateModel( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A COgreStageScene that shows a scene file in the content node. Made also before Initialize(); the nodes are made when a
     *  scene is loaded. Owned by the stage, given back with DestroyObject(); the stage releases what is left of them when it is destroyed
     */
    virtual ASSETWORKBENCH::CIStageScene* CreateScene( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A COgreStageMaterialPreview that shows its material on a shape in the content node. Made also before Initialize(); the
     *  shape is made when a material is shown. Owned by the stage, given back with DestroyObject(); the stage releases what is left
     *  of them when it is destroyed
     */
    virtual ASSETWORKBENCH::CIStageMaterialPreview* CreateMaterialPreview( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Releases a model, a scene or a material preview of this stage; the call is logged and changes nothing for another object or for one of another stage */
    virtual void DestroyObject( ASSETWORKBENCH::CIStageObject* object ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The line set of a name, on the line object of that name (GetLineObject()): made once per name, owned by the stage, valid
     *  until the stage is destroyed. NULL before Initialize(). After a Shutdown() and an Initialize() the same set is on the new line object
     */
    virtual ASSETWORKBENCH::CIStageLineSet* GetLineSet( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    /** Empties every line set, as ClearLineObjects() does; the sets stay */
    virtual void ClearLineSets( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A debug overlay (COgreDebugDrawRenderer) below the content node, or below the root node when 'inContentSpace' is false; the
     *  name is for the log. NULL before Initialize(). Owned by the stage, given back with DestroyDebugOverlay(). Shutdown() releases what
     *  it draws in the scene and leaves an overlay that draws nothing
     */
    virtual ASSETWORKBENCH::CIStageDebugOverlay* CreateDebugOverlay( const CORE::CString& name, bool inContentSpace ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyDebugOverlay( ASSETWORKBENCH::CIStageDebugOverlay* overlay ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIWorkbenchStage: photos
     */

    /**
     *  Time factor of the controllers of Ogre 0, speed factor of the particle systems below the content node 0, the most detailed
     *  mesh level for its entities (the bias they had is the one that COgreStageLodBias::SetMeshLodBias() gave them), and
     *  IsCaptureFrozen() answers true. Calls nest: only the first changes the scene and only the last one gives it back as it was.
     *  What is attached below the content node while the scene is frozen is not touched
     */
    virtual void BeginCaptureFreeze( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void EndCaptureFreeze( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CStageViewportListener;

    struct SViewSlot
    {
        Ogre::Camera* camera;
        Ogre::SceneNode* node;
        Ogre::Viewport* viewport;
        UInt32 left, top, width, height;

        SViewSlot( void ) : camera( GUCEF_NULL ), node( GUCEF_NULL ), viewport( GUCEF_NULL ), left( 0 ), top( 0 ), width( 0 ), height( 0 ) {}
    };

    typedef GUCEF::vector< SViewSlot > TViewSlotVector;

    struct SLightSlot
    {
        Ogre::Light* light;
        Ogre::SceneNode* node;
    };

    typedef GUCEF::vector< SLightSlot > TLightSlotVector;

    /** A particle system that BeginCaptureFreeze() changed, with its speed factor from before */
    class CFrozenParticle
    {
        public:

        CFrozenParticle( Ogre::ParticleSystem* system, Float32 speedFactor ) : m_system( system ), m_speedFactor( speedFactor ) {}

        Ogre::ParticleSystem* GetSystem( void ) const { return m_system; }
        Float32 GetSpeedFactor( void ) const { return m_speedFactor; }

        private:

        Ogre::ParticleSystem* m_system;
        Float32 m_speedFactor;
    };

    /** An entity that BeginCaptureFreeze() changed, with its mesh level of detail bias from before */
    class CFrozenEntity
    {
        public:

        CFrozenEntity( Ogre::Entity* entity, const COgreStageLodBias::SMeshLodBias& bias ) : m_entity( entity ), m_bias( bias ) {}

        Ogre::Entity* GetEntity( void ) const { return m_entity; }
        const COgreStageLodBias::SMeshLodBias& GetBias( void ) const { return m_bias; }

        private:

        Ogre::Entity* m_entity;
        COgreStageLodBias::SMeshLodBias m_bias;
    };

    typedef GUCEF::vector< CFrozenParticle > TFrozenParticleVector;
    typedef GUCEF::vector< CFrozenEntity > TFrozenEntityVector;
    typedef GUCEF::map< CORE::CString, COgreStageLineSet* > TLineSetMap;
    typedef GUCEF::vector< COgreStageDebugOverlay* > TDebugOverlayVector;
    typedef GUCEF::vector< COgreStageMaterialPreview* > TMaterialPreviewVector;
    typedef GUCEF::vector< COgreStageModel* > TModelVector;
    typedef GUCEF::vector< COgreStageScene* > TSceneVector;

    COgreWorkbenchStage( const COgreWorkbenchStage& src );
    COgreWorkbenchStage& operator=( const COgreWorkbenchStage& src );

    bool MakeRenderTexture( UInt32 width, UInt32 height );
    void ReleaseRenderTexture( void );
    static void ReleaseRenderTexture( Ogre::TexturePtr& texture, Ogre::RenderTarget* renderTarget );
    void RebuildGrid( void );
    void RebuildViewports( void );
    bool EnsureViewCameras( UInt32 count );
    UInt32 GetViewMask( const ASSETWORKBENCH::CWorkbenchViewLayout::SCell& cell ) const;
    void PositionOrthographic( UInt32 viewIndex, const ASSETWORKBENCH::COrbitController& controller );
    void OnViewportUpdate( Ogre::Viewport* viewport );
    void ApplyLightRig( void );
    void ApplyShadows( void );
    void ApplyShadowScheme( void );
    void UpdateShadowBounds( void );
    static bool EnsureShadowScheme( UInt32 shadowCasterCount );
    static Ogre::MaterialPtr EnsureShadowCasterMaterial( void );
    void PlaceLight( UInt32 index );
    void UpdateLightPowerScale( void );
    void ApplyMainProjection( void );
    void ReleaseCaptureTarget( void );
    Ogre::Rectangle2D* MakeBackdropRectangle( Ogre::uint8 renderQueue );
    void UpdateBackdrop( void );
    void ReleaseBackgroundTexture( void );
    void ReleaseBackdrop( void );
    void CollectFrozen( Ogre::SceneNode* node );
    static void MergeEntityBounds( Ogre::SceneNode* root, Ogre::AxisAlignedBox& bounds );

    /** Brings the derived transforms of the nodes up to date with what was set on them since the last render */
    void UpdateNodeTransforms( void ) const;
    void ReleaseLineSets( void );
    void ReleaseDebugOverlays( bool shutdownOnly );
    void ReleaseMaterialPreviews( void );
    void ReleaseModels( void );
    void ReleaseScenes( void );

    private:

    CORE::CString m_name;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    Ogre::SceneNode* m_transformNode;       /**< between the root and the content node: SetContentTransform() */
    Ogre::SceneNode* m_contentNode;
    Ogre::SceneNode* m_cameraLightRig;      /**< the lights in camera space: at the point looked at, turned with the camera that draws */
    Ogre::SceneNode* m_worldLightRig;       /**< the lights in world space: at the centre of the content */
    TViewSlotVector m_slots;
    ASSETWORKBENCH::CWorkbenchViewLayout m_layout;
    Ogre::Viewport* m_backdrop;
    CStageViewportListener* m_listener;
    COgreStageBloom m_bloom;
    Ogre::ColourValue m_background;
    ASSETWORKBENCH::CStageLightRig m_rig;
    TLightSlotVector m_lightSlots;
    Ogre::Vector3 m_lightTarget;
    Ogre::Vector3 m_lightCentre;
    Float32 m_lightRadius;
    UInt32 m_shadowCasters;                 /**< 0: no shadows are drawn */
    CORE::CString m_shadowScheme;           /**< the material scheme of the views while there are shadows */
    Ogre::ShadowCameraSetupPtr m_shadowCameraSetup;
    COgreBoundsShadowCameraSetup* m_boundsShadowCamera;     /**< the object of m_shadowCameraSetup */
    UInt32 m_shadowTextureSize;             /**< as given to the scene manager */
    UInt32 m_shadowTextureCount;
    Ogre::PixelFormat m_shadowTextureFormat;
    Ogre::ManualObject* m_grid;
    Ogre::ManualObject* m_axes;
    GUCEF::map< CORE::CString, Ogre::ManualObject* > m_lineObjects;
    TLineSetMap m_lineSets;
    TDebugOverlayVector m_debugOverlays;
    TMaterialPreviewVector m_materialPreviews;
    TModelVector m_models;
    TSceneVector m_scenes;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_renderTarget;
    Ogre::Viewport* m_viewport;
    UInt32 m_width;
    UInt32 m_height;
    Float32 m_gridUnit;
    bool m_gridVisible;
    bool m_axesVisible;
    bool m_wireframe;
    bool m_dirty;
    UInt32 m_textureCounter;
    ASSETWORKBENCH::CWorkbenchViewLayout::EProjection m_mainProjection;
    Float32 m_mainOrthoHeight;              /**< as set; 0 or less follows the controller */
    Float32 m_controllerOrthoHeight;        /**< 2 * distance * tan( field of view / 2 ) of the last controller */
    Float32 m_frameAspect;
    COgreStageCaptureTarget* m_captureTarget;
    UInt32 m_captureScopes;                 /**< the open BeginCaptureFreeze() calls */
    Float32 m_frozenTimeFactor;             /**< the time factor of the controllers of Ogre before the first BeginCaptureFreeze() */
    TFrozenParticleVector m_frozenParticles;
    TFrozenEntityVector m_frozenEntities;
    Ogre::SceneNode* m_backdropNode;
    Ogre::Rectangle2D* m_checkerRectangle;
    Ogre::Rectangle2D* m_imageRectangle;
    Ogre::TexturePtr m_backgroundTexture;
    Ogre::MaterialPtr m_backgroundMaterial;
    UInt32 m_backgroundImageWidth;          /**< of the picture as given, which the placement is computed with */
    UInt32 m_backgroundImageHeight;
    bool m_backgroundImageHasAlpha;
    ASSETWORKBENCH::CPhotoBackgroundCompositor::EImageFit m_backgroundFit;
    UInt32 m_backgroundOutputWidth;
    UInt32 m_backgroundOutputHeight;
    Float32 m_backgroundCorners[ 4 ];       /**< left, top, right, bottom */
    UInt32 m_backgroundCounter;
    Float32 m_lightPowerScale;
    UInt32 m_shadingSignature;              /**< of the materials the light power was last chosen for */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */
