/*
 *  AssetWorkbenchStageOGRENEXT: the stage backend of the OgreNext line, cook target "ogrenext"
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageImageDecoder.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextFrameCallbackAdapter.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTFRAMECALLBACKADAPTER_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class CompositorWorkspace;
}

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {
    class COgreNextWindowContext;
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the cook target "ogrenext" renders with: the Root of OgreNext, the window backend "OgreNext" (guidriverOgreNext) and the GUI
 *  driver "ImGuiOgreNext" (guidriverImGuiOgreNext). The plugin entry makes one and registers it in the CWorkbenchStageBackendRegistry
 *  of CWorkbenchGlobal. It touches OgreNext only when a call needs it, so it can be made before the Root exists.
 *
 *  The backend makes stages (COgreNextWorkbenchStage) with one or several views, orthographic views and a picture behind the content,
 *  and draws frames for them, and prepares models for them: the file of a v2 mesh or of a v1 mesh is read into memory on a thread of
 *  a pool. Its capabilities are multiView, orthographic, backgroundImage, poseEditing, skinWeightDisplay, sceneFiles, materialPreview and shadows (the last three are switched off by the environment variables SceneFilesSwitch, MaterialPreviewSwitch and ShadowsSwitch); it binds no surface, and every call that needs one
 *  fails. A mode, a display mode or a tool that needs another capability is therefore not offered for this target
 *  (CWorkbenchCapabilityGate).
 *
 *  A frame of DrawFrame() is one frame of a window of the line (COgreNextWindowContext::RenderFrame()), or of the Root without one.
 *  The stages that draw in it hand their workspace to the frame (QueueWorkspaceForFrame()): a window updates it once in that frame,
 *  the Root updates it while it is enabled.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageBackend : public ASSETWORKBENCH::CIWorkbenchStageBackend
{
    public:

    static const CORE::CString CookTarget;          /**< "ogrenext" */
    static const CORE::CString WindowBackendName;   /**< "OgreNext": the window backend of guidriverOgreNext */
    static const CORE::CString GuiDriverName;       /**< "ImGuiOgreNext": the GUI driver of guidriverImGuiOgreNext */
    static const char* const SceneFilesSwitch;      /**< the environment variable that turns the capability sceneFiles off when it is "0", "false", "no" or "off" */
    static const char* const MaterialPreviewSwitch; /**< the same for the capability materialPreview */
    static const char* const ShadowsSwitch;         /**< the same for the capability shadows */

    COgreNextStageBackend( void );

    virtual ~COgreNextStageBackend() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetCookTarget( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDisplayName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Windows: the window backend and the GUI driver of the line are registered in gucefGUI, and the Root of OgreNext has a render
     *  system to choose from. Captures: the Root has a render system in use, or windows are usable. Nothing is made or loaded to
     *  find out
     */
    virtual bool CheckUsable( ASSETWORKBENCH::EStageUse use, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The shader libraries of OgreNext and its HLMS implementations */
    virtual bool CheckDataFiles( CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetWindowBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetGuiDriverName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The platform backend "Offscreen" of the window backend: a window without a platform window */
    virtual void GetOffscreenWindowParameters( CORE::CValueList& params ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the render system in use; empty without one */
    virtual CORE::CString GetActiveRendererName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The flags multiView, orthographic, backgroundImage, poseEditing and skinWeightDisplay are set */
    virtual const ASSETWORKBENCH::CStageCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMaterialExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextWorkbenchStage; it is initialised by its owner with a size */
    virtual ASSETWORKBENCH::CIWorkbenchStage* CreateStage( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyStage( ASSETWORKBENCH::CIWorkbenchStage* stage ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageResourceLocations */
    virtual ASSETWORKBENCH::CIStageResourceLocations& GetResourceLocations( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreNextStageImageDecoder */
    virtual ASSETWORKBENCH::CIStageImageDecoder& GetImageDecoder( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A COgreNextStagePreparedModel: the mesh file of the group read into memory (a v2 mesh, or a v1 mesh that the model imports when it
     *  loads). The object is not valid, and says why, when the file is not there or no mesh. NULL when the control cancelled first.
     *  Any thread
     */
    virtual ASSETWORKBENCH::CIStagePreparedModel* PrepareModel( const CORE::CString& group, const CORE::CString& name, const ASSETWORKBENCH::CAssetLoadControl* control ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DiscardPrepared( ASSETWORKBENCH::CIStagePreparedModel* prepared ) GUCEF_VIRTUAL_OVERRIDE;

    /** False: there is no stage to bind */
    virtual bool BindStageToSurface( GUI::CDrawSurface& surface, ASSETWORKBENCH::CIWorkbenchStage& stage, const GUI::CRect& area ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UnbindSurface( GUI::CDrawSurface& surface ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Draws one frame and tells 'callback' that it starts. A window of another backend is refused. The frame is that of the
     *  window, or of the Root when 'window' is NULL. False when no frame was drawn
     */
    virtual bool DrawFrame( GUI::TWindowContextPtr window, ASSETWORKBENCH::CIStageFrameCallback& callback ) GUCEF_VIRTUAL_OVERRIDE;

    /** The callback is told of every frame of the Root, also of the frames that this backend did not start */
    virtual void AddFrameCallback( ASSETWORKBENCH::CIStageFrameCallback* callback ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RemoveFrameCallback( ASSETWORKBENCH::CIStageFrameCallback* callback ) GUCEF_VIRTUAL_OVERRIDE;

    /** 'wanted', or the largest size of a 2D texture of the render system when that is smaller */
    virtual UInt32 ProbeMaxRenderTile( UInt32 wanted ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetShadowTextureFormat( ASSETWORKBENCH::EStageShadowTextureFormat format ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias ) GUCEF_VIRTUAL_OVERRIDE;

    /** NULL: the line has no effects feature */
    virtual ASSETWORKBENCH::CIStageEffectsFeature* GetEffectsFeature( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Hands the workspace of a stage to the frame that DrawFrame() draws now. False when no such frame is under way: the frame of a
     *  window that this backend did not start does not update a workspace of a stage
     */
    bool QueueWorkspaceForFrame( Ogre::CompositorWorkspace& workspace );

    /** Takes the workspace out of the frame and of the window it was handed to, before its owner removes it */
    void ForgetWorkspace( Ogre::CompositorWorkspace& workspace );

    private:

    typedef GUCEF::set< ASSETWORKBENCH::CIWorkbenchStage* > TStageSet;
    typedef GUCEF::map< ASSETWORKBENCH::CIStageFrameCallback*, COgreNextFrameCallbackAdapter* > TAdapterMap;
    typedef GUCEF::vector< Ogre::CompositorWorkspace* > TWorkspaceVector;

    COgreNextStageBackend( const COgreNextStageBackend& src );
    COgreNextStageBackend& operator=( const COgreNextStageBackend& src );

    /** Takes the stages out of the frame that was drawn: the window forgets them, or they are disabled again */
    void EndFrame( void );

    private:

    TStageSet m_stages;
    TAdapterMap m_adapters;
    TWorkspaceVector m_queuedWorkspaces;
    GUIDRIVEROGRENEXT::COgreNextWindowContext* m_frameWindow;   /**< the window of the frame that is drawn, NULL for a frame of the Root */
    bool m_inFrame;
    ASSETWORKBENCH::CStageCapabilities m_capabilities;
    COgreNextStageResourceLocations m_resourceLocations;
    COgreNextStageImageDecoder m_imageDecoder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H ? */
