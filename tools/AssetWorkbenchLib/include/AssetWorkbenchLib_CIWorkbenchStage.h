/*
 *  AssetWorkbenchLib: a scene, a camera and a render surface that an asset is shown in, as a backend implements it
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

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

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

#ifndef ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#include "AssetWorkbenchLib_CStageCameraState.h"
#define ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H
#include "AssetWorkbenchLib_CStageContentInfo.h"
#define ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H
#endif /* ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESCENE_H
#include "AssetWorkbenchLib_CIStageScene.h"
#define ASSETWORKBENCHLIB_CISTAGESCENE_H
#endif /* ASSETWORKBENCHLIB_CISTAGESCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#include "AssetWorkbenchLib_CIStageLineSet.h"
#define ASSETWORKBENCHLIB_CISTAGELINESET_H
#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#define ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H ? */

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

/**
 *  A scene of its own with a camera, lights, a grid and axes that draws into a render surface: the surface of the model, material
 *  and scene views and the render path of the captures and thumbnails. The asset hangs in the content node. Made by
 *  CIWorkbenchStageBackend::CreateStage() and given back with DestroyStage(). The calls are on the render thread.
 *
 *  Render() draws the surface and has to be called inside a frame (CIStageFrameCallback); ReadPixels() reads the picture back after
 *  that. The surface is one view or, with SetViewLayout(), several views of the same scene (CWorkbenchViewLayout). For photos the
 *  stage has a capture target that is drawn with its own camera and visibility mask.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIWorkbenchStage
{
    public:

    virtual ~CIWorkbenchStage();

    /*
     *  Surface
     */

    /** Makes the scene, the camera and the surface of this size; needs the Root of the line with a render system */
    virtual bool Initialize( UInt32 width, UInt32 height ) = 0;

    virtual void Shutdown( void ) = 0;

    virtual bool IsInitialized( void ) const = 0;

    /** Makes the surface of another size; the picture is gone until Render() draws it again */
    virtual bool Resize( UInt32 width, UInt32 height ) = 0;

    virtual UInt32 GetWidth( void ) const = 0;

    virtual UInt32 GetHeight( void ) const = 0;

    virtual const CORE::CString& GetName( void ) const = 0;

    /** Inside a frame (CIStageFrameCallback) */
    virtual bool Render( void ) = 0;

    /** Whether something changed since the surface was drawn last (or an animation runs): the application draws when it does */
    virtual bool IsDirty( void ) const = 0;

    virtual void MarkDirty( void ) = 0;

    /** The picture of the surface as RGBA with 8 bits per channel, the first row at the top; false when the read back fails */
    virtual bool ReadPixels( IMAGE::TPixelMapPtr& pixels ) = 0;

    /*
     *  Content node
     */

    /**
     *  Turns, moves and scales the content as a whole: the content is scaled and then turned (degrees about x, then y, then z)
     *  about 'pivot', and moved by 'offset' (both in the units of the asset). ResetContentTransform() takes it away
     */
    virtual void SetContentTransform( const Float32 rotationDegrees[ 3 ], const Float32 offset[ 3 ], Float32 scale, const Float32 pivot[ 3 ] ) = 0;

    virtual void ResetContentTransform( void ) = 0;

    virtual void GetContentToWorld( MATH::CTTransform3D< Float32 >& transform ) const = 0;

    virtual void GetContentBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& worldBounds ) const = 0;

    /** What a contact sheet lists about the content */
    virtual void CollectContentInfo( CStageContentInfo& info ) const = 0;

    /*
     *  Cameras and views
     */

    /** Moves the camera to where the controller says, with its field of view, aspect ratio and clip distances */
    virtual void ApplyController( const COrbitController& controller ) = 0;

    /** The projection of the main camera (the first view); an orthographic one of height 'orthoHeight', or one that follows the controller for 0 or less */
    virtual void SetMainProjection( CWorkbenchViewLayout::EProjection projection, Float32 orthoHeight ) = 0;

    virtual CWorkbenchViewLayout::EProjection GetMainProjection( void ) const = 0;

    /** The height of the orthographic window of the main camera: the one set, or the one that follows the controller */
    virtual Float32 GetMainOrthoHeight( void ) const = 0;

    /** The aspect ratio (width over height) of the photo frame; 0 makes the view fill the surface. Only for the single view layout */
    virtual void SetViewFrameAspect( Float32 aspect ) = 0;

    virtual Float32 GetViewFrameAspect( void ) const = 0;

    /** Divides the surface into the views of the layout; the first cell has to be a perspective view. False (the layout stays) otherwise */
    virtual bool SetViewLayout( const CWorkbenchViewLayout& layout ) = 0;

    virtual const CWorkbenchViewLayout& GetViewLayout( void ) const = 0;

    virtual UInt32 GetViewCount( void ) const = 0;

    virtual bool SetViewDisplay( UInt32 viewIndex, bool showGrid, bool showAxes, bool showBounds ) = 0;

    /** The pixels of the surface that the view draws in; false for a view that is not there */
    virtual bool GetViewRect( UInt32 viewIndex, UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const = 0;

    /** The pose, projection, field of view and clip distances of the camera of a view; false for a view that is not there */
    virtual bool GetViewCamera( UInt32 viewIndex, CStageCameraState& camera ) const = 0;

    /**
     *  The ray of the controller through a point of a surface that shows this stage (in the pixels of the surface, from its top
     *  left corner); false for a point outside of a perspective view, or a surface without pixels
     */
    virtual bool GetPickRay( const COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                             GEOMETRY::CTRay3D< Float32 >& ray ) const = 0;

    /*
     *  Background
     */

    virtual void SetBackgroundColour( Float32 red, Float32 green, Float32 blue, Float32 alpha ) = 0;

    virtual void GetBackgroundColour( Float32& red, Float32& green, Float32& blue, Float32& alpha ) const = 0;

    /** The background picture of the preview, fitted as the photo fits it; NULL takes it away. False (no picture is shown) when it cannot be made into a texture */
    virtual bool SetBackgroundImage( const IMAGE::TPixelMapPtr& image, CPhotoBackgroundCompositor::EImageFit fit ) = 0;

    virtual bool HasBackgroundImage( void ) const = 0;

    /** The size of the photo in pixels, which the preview places the background picture in; 0 x 0 takes the pixels of the view */
    virtual void SetBackgroundOutputSize( UInt32 width, UInt32 height ) = 0;

    /** The corners of the rectangle of the background picture in the view in normalised device coordinates; false without a picture */
    virtual bool GetBackgroundImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const = 0;

    /** Whether the squares of the transparency backdrop are shown */
    virtual bool IsTransparencyBackdropVisible( void ) const = 0;

    /*
     *  Lights and helpers
     */

    /** Lights the stage with this rig; lights past CStageLightRig::MaxLights are left out */
    virtual void SetLightRig( const CStageLightRig& rig ) = 0;

    virtual const CStageLightRig& GetLightRig( void ) const = 0;

    /** The number of lights of the rig that is shown; 0 before Initialize() */
    virtual UInt32 GetLightCount( void ) const = 0;

    /** The power the lights of the rig are drawn with: pi for lit materials that use the physically based lighting, 1 otherwise */
    virtual Float32 GetLightPowerScale( void ) const = 0;

    virtual bool AreShadowsActive( void ) const = 0;

    /** The number of lights that cast shadows now; 0 when AreShadowsActive() is false */
    virtual UInt32 GetShadowCasterCount( void ) const = 0;

    virtual void SetGridVisible( bool visible ) = 0;

    virtual bool IsGridVisible( void ) const = 0;

    virtual void SetAxesVisible( bool visible ) = 0;

    virtual bool IsAxesVisible( void ) const = 0;

    /** The size of one grid cell and of the axes, in the units of the asset; the grid is made again */
    virtual void SetGridUnit( Float32 unit ) = 0;

    virtual Float32 GetGridUnit( void ) const = 0;

    virtual void SetWireframe( bool wireframe ) = 0;

    virtual bool IsWireframe( void ) const = 0;

    /*
     *  Objects in the content node
     */

    virtual CIStageModel* CreateModel( void ) = 0;

    virtual CIStageScene* CreateScene( void ) = 0;

    virtual CIStageMaterialPreview* CreateMaterialPreview( void ) = 0;

    virtual void DestroyObject( CIStageObject* object ) = 0;

    /** A line set that this stage owns, attached to the content node: made once per name */
    virtual CIStageLineSet* GetLineSet( const CORE::CString& name ) = 0;

    /** Takes the line sets away again, with what they draw */
    virtual void ClearLineSets( void ) = 0;

    virtual CIStageDebugOverlay* CreateDebugOverlay( const CORE::CString& name, bool inContentSpace ) = 0;

    virtual void DestroyDebugOverlay( CIStageDebugOverlay* overlay ) = 0;

    /*
     *  Bloom
     */

    /** True when the views of the stage show the bloom (HDR values above the threshold glow); false, the default, for a stage without it */
    virtual bool IsBloomEnabled( void ) const;

    /** Switches the bloom of the views, rebuilding them; a stage without bloom ignores it */
    virtual void SetBloomEnabled( bool enabled );

    /*
     *  Photos
     */

    /** The capture target with a surface of at least this size, made on first use; NULL when it cannot be made */
    virtual CIStageCaptureTarget* GetCaptureTarget( UInt32 width, UInt32 height ) = 0;

    virtual CIStageCaptureTarget* GetExistingCaptureTarget( void ) const = 0;

    /** Inside a frame */
    virtual bool RenderCaptureTarget( void ) = 0;

    /** The picture of the capture target as RGBA Float32, the first row at the top */
    virtual bool ReadCaptureTarget( IMAGE::TPixelMapPtr& pixels ) = 0;

    virtual bool IsCaptureFrozen( void ) const = 0;

    /** Time factor 0, particle speed 0, highest level of detail; CStageCaptureScope calls it */
    virtual void BeginCaptureFreeze( void ) = 0;

    virtual void EndCaptureFreeze( void ) = 0;

    protected:

    CIWorkbenchStage( void );

    private:

    CIWorkbenchStage( const CIWorkbenchStage& src );
    CIWorkbenchStage& operator=( const CIWorkbenchStage& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */
