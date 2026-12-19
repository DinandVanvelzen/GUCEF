/*
 *  AssetWorkbenchLib: what a cook target renders with: the stages, the windows and the frames of one Ogre line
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

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEUSE_H
#include "AssetWorkbenchLib_EStageUse.h"
#define ASSETWORKBENCHLIB_ESTAGEUSE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEUSE_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H
#include "AssetWorkbenchLib_EStageShadowTextureFormat.h"
#define ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H
#endif /* ASSETWORKBENCHLIB_ESTAGESHADOWTEXTUREFORMAT_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#include "AssetWorkbenchLib_CStageCapabilities.h"
#define ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#define ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H
#endif /* ASSETWORKBENCHLIB_CISTAGEFRAMECALLBACK_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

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
namespace GUI {
class CDrawSurface;
class CRect;
}

namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetLoadControl;
class CIStageCaptureEffects;

/**
 *  What a cook target renders with. One backend per cook target (GetCookTarget(): "ogre", "ogrenext"); the backends of all loaded
 *  targets are in the CWorkbenchStageBackendRegistry of CWorkbenchGlobal. Every object a backend makes (stages, models, capture
 *  targets, prepared models) belongs to that backend and is given back to it only. The calls are on the render thread unless
 *  stated.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIWorkbenchStageBackend
{
    public:

    virtual ~CIWorkbenchStageBackend();

    /** The CIAssetCooker target whose output the backend shows; also the name in cache keys */
    virtual CORE::CString GetCookTarget( void ) const = 0;

    /** The name for menus, notes and report lines: "Ogre", "Ogre-Next" */
    virtual CORE::CString GetDisplayName( void ) const = 0;

    /** Whether the backend can be used for windows or for captures; 'problem' says what is missing when not */
    virtual bool CheckUsable( EStageUse use, CORE::CString& problem ) const = 0;

    /**
     *  Whether the data files the line draws with (shader libraries, scripts) are there, asked before an asset is loaded for a
     *  picture; 'problem' says which are missing when not. True, the default, for a line that needs none
     */
    virtual bool CheckDataFiles( CORE::CString& problem ) const;

    /** The window backend of gucefGUI that makes the windows of the line: "Ogre", "OgreNext" */
    virtual CORE::CString GetWindowBackendName( void ) const = 0;

    /** The GUI driver of the line: "ImGuiOgre", "ImGuiOgreNext" */
    virtual CORE::CString GetGuiDriverName( void ) const = 0;

    /** The parameters of an offscreen window of the line, for captures without a display */
    virtual void GetOffscreenWindowParameters( CORE::CValueList& params ) const = 0;

    /** For the report line "Renderer: ..." */
    virtual CORE::CString GetActiveRendererName( void ) const = 0;

    virtual const CStageCapabilities& GetCapabilities( void ) const = 0;

    /** The extensions of the model files the line reads directly, which CIStageModel::Load() takes */
    virtual void GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const = 0;

    /** "scene" or "json" */
    virtual void GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const = 0;

    /** "material" or "material.json" */
    virtual void GetMaterialExtensions( CORE::CString::StringSet& extensions ) const = 0;

    virtual CIWorkbenchStage* CreateStage( const CORE::CString& name ) = 0;

    virtual void DestroyStage( CIWorkbenchStage* stage ) = 0;

    virtual CIStageResourceLocations& GetResourceLocations( void ) = 0;

    /** On any thread */
    virtual CIStageImageDecoder& GetImageDecoder( void ) = 0;

    /** A model prepared on a pool thread (CAssetLoader::Prepare), loaded on the render thread with CIStageModel::Load(); on any thread */
    virtual CIStagePreparedModel* PrepareModel( const CORE::CString& group, const CORE::CString& name, const CAssetLoadControl* control ) = 0;

    virtual void DiscardPrepared( CIStagePreparedModel* prepared ) = 0;

    /**
     *  Binds a stage of this line to a surface of a GUI context of the GUI driver of this line. A stage or a surface of the other
     *  line is refused with an error
     */
    virtual bool BindStageToSurface( GUI::CDrawSurface& surface, CIWorkbenchStage& stage, const GUI::CRect& area ) = 0;

    virtual bool UnbindSurface( GUI::CDrawSurface& surface ) = 0;

    /**
     *  Draws one frame: of a window of this line, or, without a window, of this line's Root (a hidden offscreen window made on
     *  first use). The callback is told at the start of the frame
     */
    virtual bool DrawFrame( GUI::TWindowContextPtr window, CIStageFrameCallback& callback ) = 0;

    /**
     *  Draws one frame of a window of this line and gives the picture of the whole window (the GUI included) as 8 bit RGBA. False
     *  when the frame was not drawn, the window is not one of this line or the backend cannot read a window back (the default)
     */
    virtual bool CaptureWindowFrame( GUI::TWindowContextPtr window, IMAGE::TPixelMapPtr& pixels );

    /** Told at every frame of this line's Root */
    virtual void AddFrameCallback( CIStageFrameCallback* callback ) = 0;

    virtual void RemoveFrameCallback( CIStageFrameCallback* callback ) = 0;

    /** The largest render tile the render system takes that is at most 'wanted' */
    virtual UInt32 ProbeMaxRenderTile( UInt32 wanted ) = 0;

    virtual void SetShadowTextureFormat( EStageShadowTextureFormat format ) = 0;

    /** The depth bias of the shadow casters of all stages (constant and slope scaled, negative is away from the light) */
    virtual void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias ) = 0;

    /** Effects and particles kept whole in the backend; NULL without the capability */
    virtual CIStageEffectsFeature* GetEffectsFeature( void ) = 0;

    /**
     *  The effects that a capture on a stage of this backend runs (CIStageCaptureEffects), given back with DestroyCaptureEffects().
     *  NULL, the default, when the backend has none
     */
    virtual CIStageCaptureEffects* CreateCaptureEffects( CIWorkbenchStage& stage );

    virtual void DestroyCaptureEffects( CIStageCaptureEffects* effects );

    /** The bloom of the stages made from now on (--bloom, --exposure in stops); a backend without bloom ignores it, the default */
    virtual void SetBloomDefaults( bool enabled, Float32 exposureEv );

    /**
     *  The facts of a skeleton file of a resource group (the number of bones and clips, the bones with their parents, the clips with
     *  their lengths) for the inspector: the root node 'data' is named and given its children. False with the reason in 'problem' when
     *  the skeleton cannot be read, and, the default, when the backend reads no skeleton files of its own
     */
    virtual bool DescribeSkeleton( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& title, CORE::CDataNode& data, CORE::CString& problem );

    protected:

    CIWorkbenchStageBackend( void );

    /** Whether the data files of a module can be mounted, see VFS::CVFS::MountModuleData(); 'problem' says where they are looked for */
    static bool CheckModuleData( const CORE::CString& moduleName, CORE::CString& problem );

    private:

    CIWorkbenchStageBackend( const CIWorkbenchStageBackend& src );
    CIWorkbenchStageBackend& operator=( const CIWorkbenchStageBackend& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */
