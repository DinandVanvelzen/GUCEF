/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CGUIACTIONADAPTER_H
#define GUCEF_GUI_CGUIACTIONADAPTER_H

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

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H
#include "gucefINPUT_CInputAxisSampleBuilder.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

#ifndef GUCEF_GUI_CINPUTMODALITYTRACKER_H
#include "gucefGUI_CInputModalityTracker.h"
#define GUCEF_GUI_CINPUTMODALITYTRACKER_H
#endif /* GUCEF_GUI_CINPUTMODALITYTRACKER_H ? */

#ifndef GUCEF_GUI_CGUIINPUTPREFERENCES_H
#include "gucefGUI_CGuiInputPreferences.h"
#define GUCEF_GUI_CGUIINPUTPREFERENCES_H
#endif /* GUCEF_GUI_CGUIINPUTPREFERENCES_H ? */

#ifndef GUCEF_GUI_CMENUITEM_H
#include "gucefGUI_CMenuItem.h"
#define GUCEF_GUI_CMENUITEM_H
#endif /* GUCEF_GUI_CMENUITEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT { class CInputController; class CInputControllerBridge; }
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The actions of the user interface context, in the order of CGuiActionAdapter::GetActionName() */
enum EGuiAction
{
    GUIACTION_UP = 0        ,
    GUIACTION_DOWN          ,
    GUIACTION_LEFT          ,
    GUIACTION_RIGHT         ,
    GUIACTION_NEXT          ,
    GUIACTION_PREVIOUS      ,
    GUIACTION_ACCEPT        ,
    GUIACTION_CANCEL        ,
    GUIACTION_CONTEXTMENU   ,
    GUIACTION_GLOBALMENU    ,
    GUIACTION_SLOT_N        ,
    GUIACTION_SLOT_NE       ,
    GUIACTION_SLOT_E        ,
    GUIACTION_SLOT_SE       ,
    GUIACTION_SLOT_S        ,
    GUIACTION_SLOT_SW       ,
    GUIACTION_SLOT_W        ,
    GUIACTION_SLOT_NW       ,
    GUIACTION_SELECT2D      ,
    GUIACTION_SCROLL2D      ,
    GUIACTION_MODIFIER      ,   /**< the shift key, the chord of the previous action; hidden from the input page */

    GUIACTION_COUNT
};
typedef enum EGuiAction TGuiAction;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWidget;
class CRadialMenu;
class CListMenu;

/**
 *  Connects the action evaluator of a player to the menus: the host of the entry points of CRadialMenu and CListMenu.
 *  The actions of the context "ui" (BuildStandardBindings()) become calls:
 *    ui.up, ui.down, ui.left, ui.right, ui.next, ui.previous: HandleNavigation(), at the start and then repeated while
 *        held, after the repeat delay and at the repeat interval of the settings of the player;
 *    ui.accept: HandleAccept( true ) at the start and HandleAccept( false ) at the end or cancel of the action. The
 *        action has no hold trigger: the menu decides per item whether a hold or two presses are needed;
 *    ui.cancel: HandleNavigation( NAVIGATION_CANCEL );
 *    ui.slot.n .. ui.slot.nw: HandleSlotAction();
 *    ui.select2d: HandleStickSample() once per input pulse (Update()) while the stick is not at rest, and once at rest;
 *    ui.contextMenu, ui.globalMenu: ContextMenuRequestedEvent and GlobalMenuRequestedEvent for the host to open a menu;
 *    ui.scroll2d: the sample of the pulse is kept (GetScrollSample()) for scrolling widgets.
 *  The menu that is open (the radial menu first) gets the input. The device of an input is the one of the modality
 *  tracker, which follows the bridge (SetBridge()) and the pointer calls of the adapter.
 *
 *  The context "ui" is on the evaluator while a menu of the adapter is open (the adapter follows MenuOpenedEvent and
 *  MenuClosedEvent), or while SetUiActive( true ) says so. SuspendUi() and ResumeUi() count: the context is on only
 *  while nothing suspends it. A context that goes off ends a running accept first, so no hold is left running.
 *
 *  Haptics: the HapticRequestedEvent of a menu plays the named effect ("tick", "pulse", "refuse") on the pad of the
 *  player (or on the device actuator for touch) through the input controller, when the preferences allow it.
 *
 *  SetTextEntryActive() tells the evaluator that a text field has the focus: the keyboard mappings see zero, so typing
 *  does not run actions; the pad keeps working.
 *
 *  No memory is allocated per input pulse once the actions and menus are known. Not thread safe: one thread.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiActionAdapter : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent ContextMenuRequestedEvent;    /**< ui.contextMenu started; CORE::TCloneableInt32: the TMenuInputDevice */
    static const CORE::CEvent GlobalMenuRequestedEvent;     /**< ui.globalMenu started; CORE::TCloneableInt32: the TMenuInputDevice */
    static const CORE::CEvent InputPreferencesChangedEvent; /**< the preferences of the adapter changed */

    static const CString ContextName;                       /**< "ui" */
    static const Int32 ContextPriority;                     /**< 1000: above the contexts of views */
    static const UInt32 AcceptControlId;                    /**< the control id given to HandleAccept() */

    static void RegisterEvents( void );

    /** Neither is owned, both have to outlive the adapter; the controller may be NULL (no haptics) */
    CGuiActionAdapter( INPUT::CInputActionEvaluator& evaluator, INPUT::CInputController* controller = GUCEF_NULL );

    virtual ~CGuiActionAdapter();

    /** The name of the action, "ui.up" ... */
    static const CString& GetActionName( TGuiAction action );

    /**
     *  Adds the actions of the user interface and the context "ui" to the set: arrows, Tab and Shift+Tab, Enter, Escape,
     *  the slot keys (W E D C X Z A Q by key position and the numpad), the menu key and Shift+F10 on the keyboard; the
     *  D-pad, the left stick, the shoulders, the south and east face buttons, north and start on the pad. The mappings
     *  have mappable names (the action names) for the input page.
     */
    static void BuildStandardBindings( INPUT::CInputBindingSet& set );

    /** The context "ui" of the standard bindings */
    static void BuildStandardContext( INPUT::CInputMappingContext& context );

    /** The actions of BuildStandardBindings() */
    static void BuildStandardActions( INPUT::CInputBindingSet::TActionVector& actions );

    /** Follows the evaluator and the menus; the actions have to be on the evaluator */
    void Attach( void );

    void Detach( void );

    bool IsAttached( void ) const;

    /** Off: no action reaches a menu and the context is not switched on; on by default */
    void SetEnabled( bool enabled );

    bool IsEnabled( void ) const;

    /** The menus that get the input and whose events are followed; not owned, NULL for none */
    void SetRadialMenu( CRadialMenu* menu );

    void SetListMenu( CListMenu* menu );

    CRadialMenu* GetRadialMenu( void ) const;

    CListMenu* GetListMenu( void ) const;

    /** The bridge whose last deliberate input decides the modality, not owned */
    void SetBridge( INPUT::CInputControllerBridge* bridge );

    /** The player whose pad plays haptics, 0 */
    void SetPlayerIndex( Int32 playerIndex );

    Int32 GetPlayerIndex( void ) const;

    CInputModalityTracker& GetModalityTracker( void );

    /** The context of the user interface that is put on the evaluator; the standard context until another is set */
    void SetUiContext( const INPUT::CInputMappingContext& context );

    const INPUT::CInputMappingContext& GetUiContext( void ) const;

    /** The controls whose values make the samples of ui.select2d and ui.scroll2d: the left and right sticks */
    void SetStickControls( const INPUT::CInputControlPath& selectControl, const INPUT::CInputControlPath& scrollControl );

    /** Whether the context is on regardless of open menus */
    void SetUiActive( bool active );

    /** Whether the context goes on and off with the menus of the adapter, true */
    void SetFollowsMenus( bool followsMenus );

    void SuspendUi( void );

    void ResumeUi( void );

    UInt32 GetSuspendCount( void ) const;

    /** Whether the context is on the evaluator now */
    bool IsUiContextOn( void ) const;

    /** A text field has the focus: see the class description; counts, so nested fields balance */
    void SetTextEntryActive( bool active );

    bool IsTextEntryActive( void ) const;

    /**
     *  A pointer or touch input of the context for the menu that is open: tells the modality and calls HandlePointer()
     *  @return whether the menu used the input
     */
    bool HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button );

    /** The pixels in a millimeter of the window, 3.78; the moves of a mouse are measured in it for the modality */
    void SetPixelsPerMillimeter( Float32 pixelsPerMillimeter );

    /**
     *  The end of an input pulse (call it after the evaluator updated): follows the bridge, delivers the stick sample
     *  to the radial menu and advances the time of the menus
     */
    void Update( UInt32 deltaInMilliseconds, UInt64 timeInMicroseconds, UInt64 frameSerial );

    /** Whether Update() calls AdvanceTime() of the menus, true; off for a host that does it itself */
    void SetAdvancesMenuTime( bool advances );

    /** The sample of ui.scroll2d of the last pulse */
    const INPUT::CInputAxisSample& GetScrollSample( void ) const;

    /** The sample of ui.select2d of the last pulse that was delivered */
    const INPUT::CInputAxisSample& GetSelectSample( void ) const;

    /** The preferences the widgets read; the menus get their hold, press twice and haptics values from them */
    const CGuiInputPreferences& GetInputPreferences( void ) const;

    void SetInputPreferences( const CGuiInputPreferences& preferences );

    /** Fills the preferences from the settings of the player (repeat of directions included) and applies them to the menus */
    void ApplyPlayerSettings( const INPUT::CInputPlayerSettings& settings );

    /** The delay and interval of the repeat of directions held, 400 and 90 ms */
    void SetDirectionRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CGuiActionAdapter > TEventCallback;
    typedef GUCEF::map< CString, UInt32 > TActionIndexMap;

    private:

    CGuiActionAdapter( const CGuiActionAdapter& src );
    CGuiActionAdapter& operator=( const CGuiActionAdapter& src );

    void OnActionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMenuOpened( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMenuClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnHapticRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void SubscribeToMenu( CORE::CNotifier* menu );
    bool IsMenuOpen( void ) const;
    bool IsSelectStickActive( void ) const;
    bool Navigate( TNavigation navigation, TMenuInputDevice device );
    bool Slot( CMenuItem::ECompassDirection direction, TMenuInputDevice device );
    bool Accept( bool down, TMenuInputDevice device );
    void UpdateUiContext( void );
    void ApplyPreferencesToMenus( void );
    void ApplyPreferencesToMenu( CWidget* widget );

    private:

    INPUT::CInputActionEvaluator* m_evaluator;
    INPUT::CInputController* m_controller;
    INPUT::CInputControllerBridge* m_bridge;
    CRadialMenu* m_radialMenu;
    CListMenu* m_listMenu;
    CInputModalityTracker m_modality;
    CGuiInputPreferences m_preferences;
    INPUT::CInputMappingContext m_uiContext;
    INPUT::CInputControlPath m_selectControl;
    INPUT::CInputControlPath m_scrollControl;
    INPUT::CInputAxisSampleBuilder m_selectBuilder;
    INPUT::CInputAxisSampleBuilder m_scrollBuilder;
    INPUT::CInputAxisSample m_selectSample;
    INPUT::CInputAxisSample m_scrollSample;
    TActionIndexMap m_actionIndex;
    Float64 m_repeatNext[ GUIACTION_COUNT ];    /**< the triggered seconds at which a held direction repeats next */
    CString m_hapticNames[ 3 ];
    Float64 m_repeatDelay;
    Float64 m_repeatInterval;
    Float32 m_pixelsPerMillimeter;
    Int32 m_playerIndex;
    Int32 m_lastPointerX;
    Int32 m_lastPointerY;
    UInt32 m_suspendCount;
    UInt32 m_textEntryCount;
    bool m_enabled;
    bool m_attached;
    bool m_uiWanted;
    bool m_followsMenus;
    bool m_uiContextOn;
    bool m_acceptDown;
    bool m_advancesMenuTime;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUIACTIONADAPTER_H ? */
