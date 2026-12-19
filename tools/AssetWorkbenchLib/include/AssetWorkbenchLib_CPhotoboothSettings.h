/*
 *  AssetWorkbenchLib: what a photo of the photobooth is made of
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#include "gucefIMAGE_CMipChainSettings.h"
#define GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#endif /* GUCEF_IMAGE_CMIPCHAINSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#include "AssetWorkbenchLib_CPhotoboothMotion.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSheetSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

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

/**
 *  The settings of a photo of the photobooth: size, supersampling, projection, camera and model transform, background, light rig,
 *  overlays, the output files and the limits of the application configuration. Defaults: 2048 x 2048, supersample 2,
 *  perspective, a transparent background, a PNG with sidecar and no mip levels, render tiles of at most 2048 pixels, sides of at
 *  most 16384 pixels.
 *
 *  They round trip through a CDataNode as the section "Photobooth", the form the preferences, the settings files and the sidecar
 *  of a photo have. The limits of the application configuration are not part of it. The camera, the model transform and the
 *  light rig say what the shot looked like: CPhotoboothCapture photographs the stage as it is, whoever takes the
 *  photo brings the stage into that state.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothSettings : public CORE::CIConfigurable
{
    public:

    static const UInt32 DefaultSide = 2048;
    static const UInt32 DefaultSupersample = 2;
    static const UInt32 DefaultMaxRenderTile = 2048;
    static const UInt32 DefaultMaxOutputSide = 16384;

    static const CORE::CString ConfigSectionName;   /**< "Photobooth" */

    enum EBackgroundMode
    {
        BACKGROUNDMODE_COLOUR = 0 ,
        BACKGROUNDMODE_IMAGE
    };

    enum ECameraFrame
    {
        CAMERAFRAME_AUTO = 0 ,  /**< the content is framed as the Frame command does */
        CAMERAFRAME_KEEP        /**< the stored camera is used */
    };

    UInt32 width;
    UInt32 height;
    UInt32 supersample;                             /**< 1, 2 or 4 */
    CWorkbenchViewLayout::EProjection projection;

    ECameraFrame cameraFrame;
    Float32 cameraTarget[ 3 ];
    Float32 cameraYaw;                              /**< degrees */
    Float32 cameraPitch;                            /**< degrees, negative looks down on the model (from above) */
    Float32 cameraDistance;
    Float32 cameraFieldOfView;                      /**< vertical, degrees */

    Float32 modelRotation[ 3 ];                     /**< degrees about x, y and z */
    Float32 modelOffset[ 3 ];                       /**< in radii of the bounds of the content */
    Float32 modelScale;

    EBackgroundMode backgroundMode;
    Float32 backgroundColour[ 4 ];                  /**< sRGB values 0 to 1; alpha is not used, 'transparent' decides. With a picture: what it leaves uncovered */
    bool transparent;                               /**< with a colour background: the photo has alpha, otherwise it is over the colour */
    CORE::CString backgroundImage;                  /**< a path of the VFS or of the disk, with BACKGROUNDMODE_IMAGE */
    CPhotoBackgroundCompositor::EImageFit imageFit;

    CORE::CString lightRigName;
    bool hasInlineLightRig;                         /**< "lightRig" is a rig itself instead of the name of one: 'inlineLightRig' */
    CStageLightRig inlineLightRig;

    bool includeOverlays;                           /**< the line objects of the stage (skeleton, normals) are in the photo */

    CORE::CString cookTarget;                       /**< the cook target whose backend renders the photo ("ogre", "ogrenext"); empty: the target of the window that takes it */
    CORE::CString outputFolder;                     /**< a folder of the disk; empty: the default folder (CPhotoOutputWriter) */
    bool png;                                       /**< the picture as "<base>.png" */
    bool separateMask;                              /**< a mask of the coverage is wanted: the photo is matted also over an opaque colour */
    bool dilateColour;                              /**< transparent pixels get the colour of the nearest covered pixel */
    bool keepGlow;                                  /**< light without coverage (additive) becomes alpha instead of being dropped */

    bool mipsEnabled;                               /**< mip levels are made, for the formats below */
    bool mipPngPerLevel;                            /**< a PNG per level and "<base>.mips.json" */
    bool mipGupImg;
    bool mipDds;
    bool mipKtx2;
    IMAGE::CMipChainSettings mipChain;              /**< default: Kaiser, sRGB, clamp, alpha weighted, levels down to 1 pixel */

    bool ddsLegacyHeader;                           /**< a DDS header without the DX10 extension */
    bool sidecar;                                   /**< "<base>.json" records the shot */

    /**
     *  With a motion the photo is an animation: every frame of every direction is rendered in one go with one camera that sees
     *  all of them, and 'sheet' says which files are made instead of the picture and the mip levels of a still. Settings without a
     *  "motion" are those of a still, also when they are loaded over settings that have one
     */
    CPhotoboothMotion motion;
    CPhotoboothSheetSettings sheet;                 /**< the files of an animated photo */

    UInt32 maxRenderTile;                           /**< the render tile size the probe starts with (application configuration) */
    UInt32 maxOutputSide;                           /**< the largest width or height (application configuration) */

    CPhotoboothSettings( void );

    virtual ~CPhotoboothSettings();

    /** Whether the photo can be taken with these settings: false with the reason (nothing is clamped silently) */
    bool IsValid( CORE::CString& reason ) const;

    /** Whether the settings alone give the picture alpha: a transparent colour background. A background picture decides by what it holds */
    bool HasAlpha( void ) const;

    /** Whether the photo needs the two renders of the difference matte; one render over the colour suffices otherwise */
    bool NeedsMatte( void ) const;

    /** Writes the settings as the section ConfigSectionName in 'tree' */
    virtual bool SaveConfig( CORE::CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /** LoadConfig() that says why it refused */
    bool Load( const CORE::CDataNode& tree, CORE::CString& reason );

    /**
     *  Reads the section ConfigSectionName of 'tree', or 'tree' itself when it is that section; what it lacks stays as it is.
     *  False, with the settings unchanged, without the section and when the result is not valid
     */
    virtual bool LoadConfig( const CORE::CDataNode& tree ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */
