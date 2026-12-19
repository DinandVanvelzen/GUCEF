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

#ifndef GUCEF_GUI_CMENUINTERACTION_H
#define GUCEF_GUI_CMENUINTERACTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CMENUMODEL_H
#include "gucefGUI_CMenuModel.h"
#define GUCEF_GUI_CMENUMODEL_H
#endif /* GUCEF_GUI_CMENUMODEL_H ? */

#ifndef GUCEF_GUI_CMENUHOLDTRACKER_H
#include "gucefGUI_CMenuHoldTracker.h"
#define GUCEF_GUI_CMENUHOLDTRACKER_H
#endif /* GUCEF_GUI_CMENUHOLDTRACKER_H ? */

#ifndef GUCEF_GUI_CMENUEVENTDATA_H
#include "gucefGUI_CMenuEventData.h"
#define GUCEF_GUI_CMENUEVENTDATA_H
#endif /* GUCEF_GUI_CMENUEVENTDATA_H ? */

#ifndef GUCEF_GUI_CIMENUINTERACTIONHOST_H
#include "gucefGUI_CIMenuInteractionHost.h"
#define GUCEF_GUI_CIMENUINTERACTIONHOST_H
#endif /* GUCEF_GUI_CIMENUINTERACTIONHOST_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWidget;
class CWidgetTypeInfo;

/**
 *  The behaviour the menu widgets (CRadialMenu, CListMenu) share, whatever they look like: the model and its levels of
 *  sub-menus, the focus, the protection of consequential items (a compass slot, a flick and a hold-release only focus them;
 *  gamepad and touch confirm them with a hold or two presses through CMenuHoldTracker; a mouse click and a keyboard accept
 *  run them), refusals of disabled items, and the events, sound cues, haptic requests and announcements, which it raises
 *  on the widget it serves with the events of CRadialMenu. The widget turns its input into calls of this class and draws
 *  what it says.
 *
 *  The order of a run: the RUN sound cue, the widget closes, MenuClosedEvent, then ItemActivatedEvent, so an application
 *  that opens another menu from the activation finds this one closed. Nothing of this class is touched after an event
 *  that may end the widget.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuInteraction
{
    public:

    static const UInt32 FocusSoundIntervalMs;       /**< focus sound cues at most once per 50 ms */
    static const UInt32 AnnouncementRestMs;         /**< a focus is announced after it rested 150 ms */
    static const UInt32 MaximumDepth;               /**< levels of sub-menus kept */

    CMenuInteraction( void );
    ~CMenuInteraction();

    /**
     *  Adds the properties both menu widgets have: the size class and scale, the outside click, the confirm of consequential
     *  items, the hold time, key hints, reduced motion, haptics, announcements, the sound ids, the text colours, the texts
     */
    static void RegisterSharedProperties( CWidgetTypeInfo& info );

    /** Takes the settings of the properties RegisterSharedProperties() adds from the widget */
    void ReadSharedSettings( void );

    /** The widget the events are raised on and the host that closes and draws it */
    void SetWidget( CWidget* widget, CIMenuInteractionHost* host );

    /** Takes a copy of the model; the sub-menus it points to are the application's and must live while the menu is open */
    void SetModel( const CMenuModel& model );

    /** The copy of the model of the top level */
    CMenuModel& GetRootModel( void );

    /** The model of the level shown now: the top level or a sub-menu */
    const CMenuModel& GetModel( void ) const;

    /** 0 for the top level */
    UInt32 GetDepth( void ) const;

    /*
     *  Settings
     */

    void SetDirectPathPolicy( TMenuDirectPathPolicy policy );
    TMenuDirectPathPolicy GetDirectPathPolicy( void ) const;

    void SetPointerConfirm( TMenuPointerConfirm confirm );
    TMenuPointerConfirm GetPointerConfirm( void ) const;

    /** Gamepad and touch confirm a consequential item with two presses instead of a hold */
    void SetPressTwice( bool pressTwice );
    bool IsPressTwice( void ) const;

    void SetHoldSeconds( Float32 seconds );
    Float32 GetHoldSeconds( void ) const;

    void SetAnnouncements( bool announcements );
    bool GetAnnouncements( void ) const;

    void SetHaptics( TMenuTriState haptics );

    void SetFocusSoundSources( TMenuFocusSoundSources sources );

    /** The id raised with a sound cue (the OpenSound, FocusSound ... properties) */
    void SetSoundId( TMenuSoundCue cue, const CString& soundId );

    /*
     *  Open and close
     */

    /** The menu was opened (or opened again): resets the state, the focus and the levels */
    void Open( TMenuOpenTrigger trigger, TMenuInputDevice device, UInt64 nowMs );

    bool IsOpen( void ) const;

    /** Raises MenuOpenedEvent, the OPEN sound cue and the open announcement; after the widget laid itself out */
    void RaiseOpened( TMenuSizeClass sizeClass, TRadialMenuStyle style, bool moved );

    /** Closes: the host takes the menu off the screen, a running hold is canceled, then MenuClosedEvent and the CLOSE cue; NOROOM while closed raises only MenuClosedEvent */
    void Close( TMenuCloseReason reason );

    TMenuOpenTrigger GetOpenTrigger( void ) const;
    UInt64 GetOpenTimeMs( void ) const;
    UInt64 GetNowMs( void ) const;

    /** The device of the last input; key hints and the confirm forms follow it */
    void NoteInput( TMenuInputDevice device );
    TMenuInputDevice GetLastInputDevice( void ) const;

    /*
     *  Focus and press
     */

    /** -1 clears the focus; raises FocusChangedEvent, the focus cue (rate limited), the tick haptic and a pending announcement */
    bool SetFocus( Int32 index, TMenuFocusSource source, TMenuInputDevice device );
    Int32 GetFocus( void ) const;
    TMenuFocusSource GetFocusSource( void ) const;

    /** The item shown pressed, -1 for none */
    void SetPressed( Int32 index );
    Int32 GetPressed( void ) const;

    /*
     *  Running items
     */

    /** Whether the item is consequential and the device confirms it with a hold or two presses (gamepad, touch; a mouse when the application asks) */
    bool NeedsConfirm( Int32 index, TMenuInputDevice device ) const;

    /** A press on an item that NeedsConfirm(): starts the hold or counts the press; true when the press belongs to the confirm */
    bool PressConfirm( Int32 index, TMenuInputDevice device, UInt32 control );

    /** The release of the control of a hold: a hold that is not complete is canceled; true when it was the hold's control */
    bool ReleaseConfirm( UInt32 control );

    /** Cancels a running hold (the press slid off the item) */
    void CancelConfirm( void );

    bool IsHolding( void ) const;
    Int32 GetHoldItem( void ) const;
    bool IsAwaitingSecondPress( void ) const;
    Float32 GetHoldProgress( void ) const;
    UInt32 GetHoldProgressStep( void ) const;

    /**
     *  The input form decided the item runs: a disabled item is refused, an item with a sub-menu opens it, a consequential
     *  item reached by a direct path (slot, flick, hold-release) is only focused unless the policy says run, and one that
     *  needs a confirm on the device is focused and waits for it. Returns true when the item ran (the menu is closed then).
     */
    bool RequestRun( Int32 index, TMenuActivationPath path, TMenuInputDevice device );

    /** Refuses a disabled item: focus, ItemRefusedEvent, the REFUSE cue and haptic, the reason announced */
    void Refuse( Int32 index, TMenuInputDevice device );

    /** The item refused last and when, -1 for none (cleared when the focus moves) */
    Int32 GetRefusedItem( void ) const;
    UInt64 GetRefusedTimeMs( void ) const;

    /** Back one level of sub-menu (the BACK cue), or close for the cancel key at the top level */
    void Back( TMenuInputDevice device );

    /** For a deferred sub-menu: sets the sub-menu of an item of the top level */
    bool SetSubMenu( const CString& itemId, const CMenuModel* subMenu );

    /** The time of a frame: completes holds, expires press twice, raises a rested announcement. True when the drawing changed */
    bool Update( UInt64 nowMs );

    /*
     *  Texts
     */

    /**
     *  The hint for the focused item: its reason (warning), "Press again", the confirm of a consequential item ("Hold (A)",
     *  "Press twice", "Enter or click"), else the key badge when key hints are shown. 'acceptGlyph' is the glyph of the accept
     *  binding, empty when unknown
     */
    void GetHint( CString& hint, bool& warning, const CString& keyBadge, bool keyHints, const CString& acceptGlyph ) const;

    /** A text of the menu: the property of the widget with that name (HoldText, PressTwiceText, ...), localisable */
    CString GetText( const char* propertyName ) const;

    /** The actions and labels for a prompt bar: accept, cancel, cycle */
    void GetPromptActions( GUCEF::vector< CString >& actionIds, GUCEF::vector< CString >& labels ) const;

    void RaiseSound( TMenuSoundCue cue, UInt32 variation = 0 );
    void RaiseHaptic( TMenuHapticKind kind, TMenuInputDevice device );
    void Announce( const CString& text, TMenuAnnouncementKind kind, bool interrupt );

    private:

    CMenuInteraction( const CMenuInteraction& src );
    CMenuInteraction& operator=( const CMenuInteraction& src );

    void Run( Int32 index, TMenuActivationPath path, TMenuInputDevice device );
    bool EnterSubMenu( Int32 index, TMenuInputDevice device );
    void HandleHoldResult( CMenuHoldTracker::EResult result, TMenuInputDevice device );
    void RaiseHoldEvent( const CORE::CEvent& eventId, Int32 index );
    void FillItem( Int32 index );
    void AnnounceFocus( void );
    void Changed( void );

    CWidget* m_widget;
    CIMenuInteractionHost* m_host;
    CMenuModel m_rootModel;
    const CMenuModel* m_levels[ 8 ];
    UInt32 m_depth;
    CMenuHoldTracker m_hold;
    CMenuEventData m_eventData;
    CString m_soundIds[ MENUSOUND_COUNT ];
    UInt64 m_nowMs;
    UInt64 m_openMs;
    UInt64 m_lastFocusSoundMs;
    bool m_focusSoundMade;              /**< a focus cue was made since the open: m_lastFocusSoundMs holds its time */
    UInt64 m_announceDueMs;
    UInt64 m_refusedMs;
    Int32 m_focus;
    Int32 m_pressed;
    Int32 m_refused;
    Int32 m_announceItem;
    UInt32 m_focusVariation;
    TMenuFocusSource m_focusSource;
    TMenuInputDevice m_lastDevice;
    TMenuInputDevice m_holdDevice;
    TMenuOpenTrigger m_trigger;
    TMenuDirectPathPolicy m_directPaths;
    TMenuPointerConfirm m_pointerConfirm;
    TMenuTriState m_haptics;
    TMenuFocusSoundSources m_focusSoundSources;
    bool m_pressTwice;
    bool m_announcements;
    bool m_open;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUINTERACTION_H ? */
