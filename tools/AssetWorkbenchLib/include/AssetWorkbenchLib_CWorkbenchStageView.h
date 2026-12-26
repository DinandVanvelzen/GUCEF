/*
 *  AssetWorkbenchLib: the shared 3D view of the workbench: the viewport form on the render texture of the stage, re-parentable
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H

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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CVIEWPORTFORM_H
#include "gucefGUI_CViewportForm.h"
#define GUCEF_GUI_CVIEWPORTFORM_H
#endif /* GUCEF_GUI_CVIEWPORTFORM_H ? */

#ifndef GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H
#include "gucefGUI_CViewportControllerChain.h"
#define GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H
#endif /* GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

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

class CIWorkbenchStage;

/**
 *  The shared 3D view of the workbench: one viewport form (GUI::CViewportForm) on the render
 *  texture of the one stage, with the controller chain of the view (the tools, then the camera). The modes share it: the view is
 *  re-parented into the host of the mode that shows it (MoveTo()) and parked hidden when no mode shows it (Park()); the stage is
 *  not rebuilt and the model is not reloaded by a switch. The render texture follows the size of the host (SurfaceResizedEvent of
 *  the form): BindStage() resizes it and binds it to the draw surface, and keeps the time that took (GetLastBindTimeInUs()).
 *
 *  Toggle sets per provider: the shell assembles the full tool bar of the view (SetToggles()); a provider (a mode) registers which
 *  of those toggles it shows (SetToggleSet()) and the view shows the set of the provider that is active (SetActiveToggleSet()). An
 *  empty set id is the full tool bar. A set may limit the choices of the Skeleton toggle to its first ones (Off, On, X-ray), which
 *  keeps the indices of the choices the same for every set.
 *
 *  The camera per mode: a mode that is left keeps the camera it had for the asset it
 *  showed (KeepCamera()); a mode that is entered asks for it back for the asset that is shown (RestoreCamera()), and decides
 *  itself what it does when there is none (frame the asset, or keep the camera of the mode before it).
 *
 *  The widgets of the view: the root of the form, named by the form, below the host it was moved to.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStageView : public CORE::CObservingNotifier
{
    public:

    /** The ids of the toggles of the tool bar of the 3D view */
    static const CORE::CString ToggleDisplay;
    static const CORE::CString ToggleLighting;
    static const CORE::CString ToggleView;
    static const CORE::CString ToggleGrid;
    static const CORE::CString ToggleAxes;
    static const CORE::CString ToggleBounds;
    static const CORE::CString ToggleBloom;
    static const CORE::CString ToggleBones;
    static const CORE::CString ToggleCloth;
    static const CORE::CString ToggleHair;
    static const CORE::CString ToggleRigLogic;
    static const CORE::CString ToggleUv;
    static const CORE::CString ToggleShape;
    static const CORE::CString ToggleUpAxis;
    static const CORE::CString TogglePlacement;
    static const CORE::CString TogglePresentation;
    static const CORE::CString TogglePhotobooth;

    /** The choices of the Skeleton toggle */
    enum ESkeletonChoice
    {
        SKELETONCHOICE_OFF = 0  ,
        SKELETONCHOICE_ON       ,
        SKELETONCHOICE_XRAY     ,
        SKELETONCHOICE_JOINTS   ,   /**< a click selects a joint */
        SKELETONCHOICE_POSE     ,   /**< joint edit: test poses */
        SKELETONCHOICE_BIND     ,   /**< joint edit: rig edits of the rest pose */
        SKELETONCHOICE_PAINT    ,   /**< weight painting */

        SKELETONCHOICE_COUNT
    };

    /** Which toggles of the full tool bar a provider shows, in the order of the full tool bar */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SToggleSet
    {
        public:

        CORE::CString::StringVector toggleIds;      /**< the ids it shows; empty: all of them */
        Int32 skeletonChoiceCount;                  /**< the Skeleton toggle keeps its first choices only; 0 or less: all of them */

        SToggleSet( void );
    };
    typedef class SToggleSet TToggleSet;

    CWorkbenchStageView( CIWorkbenchStage& stage, COrbitController& controller );

    virtual ~CWorkbenchStageView() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Makes the viewport form in the host (its home): false when it cannot. 'backend' is the one of the window of the context:
     *  it binds the stage to the surface of the form and has to outlive the view
     */
    bool Build( GUI::CGUIContext& context, GUI::CWidget& host, CIWorkbenchStageBackend& backend );

    /** Lets go of the surface and the form; the widgets stay with the context */
    void Shutdown( void );

    bool IsBuilt( void ) const;

    GUI::CViewportForm* GetViewport( void ) const;

    /** The controller of the view: the tools, then the camera (the shell fills it) */
    GUI::CViewportControllerChain& GetControllerChain( void );

    /*
     *  Re-parenting
     */

    /**
     *  Moves the view below another host (it fills it) and shows it; the render texture follows its size from the next frame on.
     *  False before Build() or for a host of another context. Moving to the host it is in only shows it
     */
    bool MoveTo( GUI::CWidget& host );

    /** Moves the view back below the host it was built in */
    bool MoveHome( void );

    /** Hides the view: no mode shows it; the stage is not drawn (IsDrawing()) */
    void Park( void );

    bool IsParked( void ) const;

    /** The host the view is in now, NULL before Build() */
    GUI::CWidget* GetHost( void ) const;

    /** The host the view was built in */
    GUI::CWidget* GetHomeHost( void ) const;

    /** The time the last MoveTo() or MoveHome() took, in microseconds (the re-parenting itself; the texture is resized by BindStage()) */
    UInt64 GetLastMoveTimeInUs( void ) const;

    /*
     *  The render texture of the stage on the surface of the view
     */

    /** Sizes the render texture to the surface and binds it; nothing while the surface has no size */
    void BindStage( void );

    /** Whether the render texture is bound to the surface of the view (needs the GUI driver ImGuiOgre) */
    bool IsStageBound( void ) const;

    /** Whether the stage is drawn: bound and not parked */
    bool IsDrawing( void ) const;

    /** The time the last BindStage() took (the resize of the render texture and the binding), in microseconds */
    UInt64 GetLastBindTimeInUs( void ) const;

    /** The number of times the render texture was bound */
    UInt32 GetBindCount( void ) const;

    /*
     *  Toggle sets per provider
     */

    /** The full tool bar, as the shell assembles it for what is shown; the view shows the active set of it */
    void SetToggles( const GUI::CViewportForm::TToggleVector& toggles );

    const GUI::CViewportForm::TToggleVector& GetAllToggles( void ) const;

    /** Registers (or replaces) the set of a provider; the empty id is not allowed (it is the full tool bar) */
    bool SetToggleSet( const CORE::CString& providerId, const TToggleSet& toggleSet );

    bool RemoveToggleSet( const CORE::CString& providerId );

    bool HasToggleSet( const CORE::CString& providerId ) const;

    /** Shows the set of the provider (empty: the full tool bar); false for a provider without a set */
    bool SetActiveToggleSet( const CORE::CString& providerId );

    const CORE::CString& GetActiveToggleSet( void ) const;

    /*
     *  The camera per mode
     */

    /** Keeps the camera as it is now as that of the provider (a mode) for the asset */
    void KeepCamera( const CORE::CString& providerId, const CORE::CString& assetPath );

    /** Puts the camera the provider kept for the asset back; false when it kept none for that asset */
    bool RestoreCamera( const CORE::CString& providerId, const CORE::CString& assetPath );

    /** Whether the provider kept a camera for the asset */
    bool HasKeptCamera( const CORE::CString& providerId, const CORE::CString& assetPath ) const;

    /** Frames what the stage holds (the bounds the presenter gave the camera) */
    void FrameCamera( void );

    /** The toggles of 'toggles' that the set shows */
    static void FilterToggles( const GUI::CViewportForm::TToggleVector& toggles, const TToggleSet& toggleSet, GUI::CViewportForm::TToggleVector& shown );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchStageView > TEventCallback;
    typedef GUCEF::map< CORE::CString, TToggleSet > TToggleSetMap;

    struct SKeptCamera
    {
        CORE::CString assetPath;
        COrbitController::SCameraState state;
    };
    typedef GUCEF::map< CORE::CString, SKeptCamera > TKeptCameraMap;

    void ShowToggles( void );
    void OnSurfaceResized( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchStageView( void );
    CWorkbenchStageView( const CWorkbenchStageView& src );
    CWorkbenchStageView& operator=( const CWorkbenchStageView& src );

    private:

    CIWorkbenchStage& m_stage;
    COrbitController& m_controller;
    GUI::CGUIContext* m_context;
    CIWorkbenchStageBackend* m_backend;
    GUI::CViewportForm* m_viewport;
    GUI::CViewportControllerChain m_chain;
    GUI::CWidget* m_homeHost;
    GUI::CWidget* m_host;
    bool m_parked;
    bool m_stageBound;
    UInt64 m_lastMoveTimeInUs;
    UInt64 m_lastBindTimeInUs;
    UInt32 m_bindCount;
    GUI::CViewportForm::TToggleVector m_allToggles;
    TToggleSetMap m_toggleSets;
    CORE::CString m_activeToggleSet;
    TKeptCameraMap m_cameras;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */
