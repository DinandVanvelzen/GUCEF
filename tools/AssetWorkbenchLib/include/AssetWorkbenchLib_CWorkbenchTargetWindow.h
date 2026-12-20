/*
 *  AssetWorkbenchLib: a window that shows an asset on the stage of one cook target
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H
#include "AssetWorkbenchLib_CViewPresetTracker.h"
#define ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H
#endif /* ASSETWORKBENCHLIB_CVIEWPRESETTRACKER_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace GUI { class CWidget; } }

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIWorkbenchStageBackend;
class CSceneView;
class CWorkbenchStageOwner;
class CWorkbenchStageView;
class CWorkbenchWindowInput;
class CTargetWindowFrameListener;

/**
 *  A window of its own that shows one asset on the stage of one cook target: a window context of the window backend of the target, a
 *  GUI context of its GUI driver, a stage of its backend, one CWorkbenchStageView and a tool bar (the target, how the surfaces are
 *  drawn, the view preset, the camera link).
 *
 *  What the window keeps for itself, apart from the objects of the line it is made on: the asset that is shown (a VFS path, resolved for
 *  the cook target of the window each time it is loaded: the cooked output of that target when it is there and current), the camera of
 *  its COrbitController, the view preset and with it the layout, the display mode, the size of the window and the link of the camera.
 *  SwitchTarget() destroys the stage, the GUI context and the window context and makes them again on the other line, then puts that state
 *  back; the window is a new one, as the window backends cannot take a platform window that exists. When the other line cannot make the
 *  window the window of the line it came from is made again.
 *
 *  The camera link: while it is on, the camera of this window takes the camera of another controller (the one of the main window)
 *  at every frame in which that one changed.
 *
 *  Everything is called on the thread of the renderer. The window is closed by Close(), by the destructor and when its own close button
 *  is used (IsCloseRequested(): the owner decides, the set of target windows closes the window).
 *
 *  The tool bar and the close button only ask: a switch of the target or a close that came from a toggle or from the window itself is
 *  taken up by the owner with ApplyPendingSwitch() or Close() outside of the event that asked for it, as the window cannot destroy the
 *  form that raised the event.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchTargetWindow : public CORE::CObservingNotifier
{
    public:

    /** The ids of the toggles of the tool bar of the window */
    static const CORE::CString ToggleTarget;
    static const CORE::CString ToggleLinkCamera;

    /** 'name' is the title of the window; the registry and the mounter outlive the window */
    CWorkbenchTargetWindow( CWorkbenchStageBackendRegistry& registry, CAssetMounter& mounter, const CORE::CString& name );

    virtual ~CWorkbenchTargetWindow() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The video settings the window is made with (the size is of the window itself). 'offscreen': the window is made with the
     *  offscreen parameters of its backend (CIWorkbenchStageBackend::GetOffscreenWindowParameters()) and has no input of the platform.
     *  Without this the defaults of CVideoSettings
     */
    void SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen );

    /** Whether the window gets the input of the platform window; the pointer moves the camera. Off for a window that is on no screen */
    void SetInputEnabled( bool enabled );

    /** Makes the window on the line of the cook target; false with the reason in 'problem' when the backend, its window backend or its GUI driver cannot make it */
    bool Open( const CORE::CString& cookTarget, UInt32 width, UInt32 height, CORE::CString& problem );

    /** Makes the window again on the line of another cook target (see the class); the same target remakes the window on its own line */
    bool SwitchTarget( const CORE::CString& cookTarget, CORE::CString& problem );

    /** The target the tool bar asked for and that is not applied yet; empty for none */
    const CORE::CString& GetPendingTarget( void ) const;

    /** Makes the switch the tool bar asked for; true when there was none or it was made, false with the reason in 'problem' */
    bool ApplyPendingSwitch( CORE::CString& problem );

    /** Whether the user used the close button of the window */
    bool IsCloseRequested( void ) const;

    /** The cooked output of a model is shown when the flag is true (the preference of the workbench); NULL: always */
    void SetPreferCookedFlag( const bool* preferCooked );

    /** Destroys the stage, the GUI context and the window; what the window keeps for itself stays, a later Open() shows it again */
    void Close( void );

    bool IsOpen( void ) const;

    /** The cook target of the window, also after Close() */
    const CORE::CString& GetCookTarget( void ) const;

    /** The backend of the line the window is made on; NULL when it is not open */
    CIWorkbenchStageBackend* GetBackend( void ) const;

    const CORE::CString& GetName( void ) const;

    /** Shows the model of the VFS path, resolved for the cook target of the window; the path is kept also when it cannot be shown (a later switch tries again) */
    bool ShowAsset( const CORE::CString& vfsPath, CORE::CString& problem );

    /** The asset the window shows or was asked to show; empty for none */
    const CORE::CString& GetShownPath( void ) const;

    /** Whether the asset is loaded on the stage of the window now, as a model or as the cooked scene of it */
    bool IsAssetLoaded( void ) const;

    /** The camera of this window; it is kept across a switch */
    COrbitController& GetController( void );

    /**
     *  The controller whose camera this window follows while the link is on, NULL for none. The controller is not owned and has to
     *  outlive the window or be taken away first
     */
    void SetCameraSource( COrbitController* source );

    void SetLinkCamera( bool linked );

    bool IsLinkCamera( void ) const;

    /** Puts the camera of this window at the camera of the source now (the link, once) */
    bool FollowCameraSource( void );

    /** The view preset (and with it the layout) and the display mode; kept across a switch */
    void SetViewPreset( CViewPresetTracker::EPreset preset );

    CViewPresetTracker::EPreset GetViewPreset( void ) const;

    bool SetDisplayMode( CModelView::EDisplayMode mode );

    CModelView::EDisplayMode GetDisplayMode( void ) const;

    /** The size of the window as it was made, or the last size it was seen at */
    UInt32 GetWidth( void ) const;

    UInt32 GetHeight( void ) const;

    /** The window and the GUI context of the line; NULL pointers when the window is not open */
    GUI::TWindowContextPtr GetWindow( void ) const;

    GUI::CGUIContext* GetGuiContext( void ) const;

    CWorkbenchStageView* GetStageView( void ) const;

    CIWorkbenchStage* GetStage( void ) const;

    /** How often the window was made on a line, a switch included */
    UInt32 GetBuildCount( void ) const;

    /** How many frames of the line the window took its turn in */
    UInt32 GetFrameCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** For the frame listener of the window: the start of every frame of the line */
    void OnStageFrameStarted( UInt32 deltaInMs );

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchTargetWindow > TEventCallback;

    bool BuildLine( const CORE::CString& cookTarget, UInt32 width, UInt32 height, CORE::CString& problem );
    void DestroyLine( void );
    bool LoadAsset( CORE::CString& problem );
    /** The model or the scene follows the camera of the window */
    void UpdateAsset( void );
    void ShowToggles( void );
    void ShowViewPresetLabel( void );
    void ApplyViewLayout( void );
    void RestoreCamera( const COrbitController::SCameraState& camera );
    void OnToggleChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchTargetWindow( void );
    CWorkbenchTargetWindow( const CWorkbenchTargetWindow& src );
    CWorkbenchTargetWindow& operator=( const CWorkbenchTargetWindow& src );

    private:

    CWorkbenchStageBackendRegistry& m_registry;
    CAssetMounter& m_mounter;
    CORE::CString m_name;
    GUI::CVideoSettings m_windowSettings;
    bool m_offscreen;
    bool m_inputEnabled;

    // what the window keeps for itself
    CORE::CString m_cookTarget;
    CORE::CString m_shownPath;
    COrbitController m_controller;
    const bool* m_preferCooked;
    CORE::CString m_pendingTarget;
    CORE::CString::StringVector m_targetChoices;
    bool m_closeRequested;
    CViewPresetTracker m_viewPreset;
    CModelView::EDisplayMode m_displayMode;
    UInt32 m_width;
    UInt32 m_height;
    bool m_linkCamera;
    COrbitController* m_cameraSource;
    COrbitController::SCameraState m_followedCamera;
    bool m_hasFollowedCamera;

    // the objects of the line
    CIWorkbenchStageBackend* m_backend;
    GUI::TWindowContextPtr m_window;
    GUI::TGuiContextPtr m_gui;
    CWorkbenchStageOwner* m_stageOwner;
    CWorkbenchStageView* m_stageView;
    CModelView* m_model;
    CSceneView* m_scene;            /**< the cooked scene of a model of several meshes; loaded instead of m_model */
    CWorkbenchWindowInput* m_input;
    CTargetWindowFrameListener* m_frameListener;
    GUI::CWidget* m_root;
    bool m_updatingToggles;
    UInt32 m_buildCount;
    UInt32 m_frameCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H ? */
