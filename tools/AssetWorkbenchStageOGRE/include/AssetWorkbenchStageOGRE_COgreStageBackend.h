/*
 *  AssetWorkbenchStageOGRE: the stage backend of the Ogre 1.x line, cook target "ogre"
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H
#include "AssetWorkbenchStageOGRE_COgreStageImageDecoder.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectsFeature.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H ? */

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

class COgreFrameCallbackAdapter;

/**
 *  What the cook target "ogre" renders with: the Root of Ogre 1.x, the window backend "Ogre" (guidriverOgre) and the GUI driver
 *  "ImGuiOgre" (guidriverImGuiOgre). The library makes one and registers it in the CWorkbenchStageBackendRegistry of
 *  CWorkbenchGlobal. It touches Ogre only when a call needs it, so it can be made before the Root exists.
 *
 *  Frames: DrawFrame() draws one frame of an Ogre window (or of the Root alone without a window) with the callback told at the
 *  start of that frame; the callbacks of AddFrameCallback() are told at the start of every frame of the Root.
 *
 *  Models are prepared on a pool thread as COgreStagePreparedModel. The effects feature is a COgreStageEffectsFeature
 *  that binds to a stage with Initialize().
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageBackend : public ASSETWORKBENCH::CIWorkbenchStageBackend
{
    public:

    static const CORE::CString CookTarget;          /**< "ogre" */
    static const CORE::CString WindowBackendName;   /**< "Ogre": the window backend of guidriverOgre */
    static const CORE::CString GuiDriverName;       /**< "ImGuiOgre": the GUI driver of guidriverImGuiOgre */

    COgreStageBackend( void );

    virtual ~COgreStageBackend() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetCookTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDisplayName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Windows: the window backend and the GUI driver of the line are registered in gucefGUI, and the Root of Ogre has a render
     *  system to choose from. Captures: the Root has a render system in use, or windows are usable. Nothing is made or loaded to
     *  find out
     */
    virtual bool CheckUsable( ASSETWORKBENCH::EStageUse use, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The media of Ogre and of its shader generator, and the shaders of pluginglueOGRE; asked once there is a window */
    virtual bool CheckDataFiles( CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetWindowBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetGuiDriverName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The platform backend parameter of guidriverOgre for Ogre's own headless surface */
    virtual void GetOffscreenWindowParameters( CORE::CValueList& params ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the render system in use; empty without one */
    virtual CORE::CString GetActiveRendererName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const ASSETWORKBENCH::CStageCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "mesh" and the extensions of the model codecs that Ogre has (the Assimp codec adds the source formats) */
    virtual void GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMaterialExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreWorkbenchStage */
    virtual ASSETWORKBENCH::CIWorkbenchStage* CreateStage( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyStage( ASSETWORKBENCH::CIWorkbenchStage* stage ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreStageResourceLocations */
    virtual ASSETWORKBENCH::CIStageResourceLocations& GetResourceLocations( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreStageImageDecoder */
    virtual ASSETWORKBENCH::CIStageImageDecoder& GetImageDecoder( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreStagePreparedModel; see COgreStagePreparedModel::Prepare() for NULL */
    virtual ASSETWORKBENCH::CIStagePreparedModel* PrepareModel( const CORE::CString& group, const CORE::CString& name, const ASSETWORKBENCH::CAssetLoadControl* control ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DiscardPrepared( ASSETWORKBENCH::CIStagePreparedModel* prepared ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Shows the render texture of a COgreWorkbenchStage in a surface of a context of ImGuiOgre. False, with an error in the log for a
     *  stage that is not a COgreWorkbenchStage, when the surface is not one of ImGuiOgre or the stage has no render texture
     */
    virtual bool BindStageToSurface( GUI::CDrawSurface& surface, ASSETWORKBENCH::CIWorkbenchStage& stage, const GUI::CRect& area ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UnbindSurface( GUI::CDrawSurface& surface ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  One frame of an Ogre window, or of the Root alone for a NULL window, with the callback added to the Root for that frame:
     *  render targets that are drawn at the start of the frame are drawn where the render systems and the shader generator expect
     *  it. False when there is no Root, the window is not an Ogre window, or Ogre could not draw the frame
     */
    virtual bool DrawFrame( GUI::TWindowContextPtr window, ASSETWORKBENCH::CIStageFrameCallback& callback ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CaptureWindowFrame( GUI::TWindowContextPtr window, IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE;

    /** The callback stays registered until RemoveFrameCallback(); a callback that is added again is told once per frame */
    virtual void AddFrameCallback( ASSETWORKBENCH::CIStageFrameCallback* callback ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RemoveFrameCallback( ASSETWORKBENCH::CIStageFrameCallback* callback ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 ProbeMaxRenderTile( UInt32 wanted ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetShadowTextureFormat( ASSETWORKBENCH::EStageShadowTextureFormat format ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageEffectsFeature* GetEffectsFeature( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageCaptureEffects* CreateCaptureEffects( ASSETWORKBENCH::CIWorkbenchStage& stage ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyCaptureEffects( ASSETWORKBENCH::CIStageCaptureEffects* effects ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetBloomDefaults( bool enabled, Float32 exposureEv ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool DescribeSkeleton( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& title, CORE::CDataNode& data, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageBackend( const COgreStageBackend& src );
    COgreStageBackend& operator=( const COgreStageBackend& src );

    typedef GUCEF::map< ASSETWORKBENCH::CIStageFrameCallback*, COgreFrameCallbackAdapter* > TAdapterMap;

    private:

    ASSETWORKBENCH::CStageCapabilities m_capabilities;
    COgreStageResourceLocations m_resourceLocations;
    COgreStageImageDecoder m_imageDecoder;
    COgreStageEffectsFeature m_effectsFeature;
    TAdapterMap m_adapters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBACKEND_H ? */
