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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#include "gucefGUI_CMenuInteraction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CMenuInteraction::FocusSoundIntervalMs = 50;
const UInt32 CMenuInteraction::AnnouncementRestMs = 150;
const UInt32 CMenuInteraction::MaximumDepth = 8;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CPropertyDescriptor PD;

/** The sound properties, in the order of TMenuSoundCue */
const char* const SoundProperties[] = { "OpenSound", "CloseSound", "FocusSound", "RunSound", "RefuseSound", "HoldSound", "HoldCompleteSound", "HoldCancelSound", "BackSound" };

/*-------------------------------------------------------------------------*/

PD
EnumProperty( const char* name, const char* defaultValue, const char* values, const char* category, const char* description )
{GUCEF_TRACE;

    PD descriptor( name, PD::VALUETYPE_ENUM, defaultValue, PD::FLAG_DEFAULT, category, description );
    CString::StringVector parts = CString( values ).ParseElements( ',', false );
    for ( UInt32 i=0; i<(UInt32)parts.size(); ++i )
        descriptor.enumValues.push_back( parts[ i ] );
    return descriptor;
}

/*-------------------------------------------------------------------------*/

TMenuTriState
ParseTriState( const CString& value )
{GUCEF_TRACE;

    if ( value.Equals( "On", false ) )
        return MENUTRISTATE_ON;
    if ( value.Equals( "Off", false ) )
        return MENUTRISTATE_OFF;
    return MENUTRISTATE_AUTO;
}

/*-------------------------------------------------------------------------*/

bool
IsDirectPath( TMenuActivationPath path )
{GUCEF_TRACE;

    return MENUACTIVATION_SLOT == path || MENUACTIVATION_FLICK == path || MENUACTIVATION_HOLDRELEASE == path;
}

/*-------------------------------------------------------------------------*/

TMenuFocusSource
FocusSourceOfPath( TMenuActivationPath path )
{GUCEF_TRACE;

    switch ( path )
    {
        case MENUACTIVATION_SLOT: return MENUFOCUSSOURCE_SLOT;
        case MENUACTIVATION_FLICK: return MENUFOCUSSOURCE_FLICK;
        case MENUACTIVATION_CLICK:
        case MENUACTIVATION_TAP: return MENUFOCUSSOURCE_POINTER;
        case MENUACTIVATION_HOLDRELEASE: return MENUFOCUSSOURCE_STICK;
        default: return MENUFOCUSSOURCE_KEY;
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuInteraction::CMenuInteraction( void )
    : m_widget( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_rootModel()
    , m_depth( 0 )
    , m_hold()
    , m_eventData()
    , m_nowMs( 0 )
    , m_openMs( 0 )
    , m_lastFocusSoundMs( 0 )
    , m_focusSoundMade( false )
    , m_announceDueMs( 0 )
    , m_refusedMs( 0 )
    , m_focus( -1 )
    , m_pressed( -1 )
    , m_refused( -1 )
    , m_announceItem( -1 )
    , m_focusVariation( 0 )
    , m_focusSource( MENUFOCUSSOURCE_NONE )
    , m_lastDevice( MENUINPUTDEVICE_NONE )
    , m_holdDevice( MENUINPUTDEVICE_NONE )
    , m_trigger( MENUOPENTRIGGER_RELEASED )
    , m_directPaths( MENUDIRECTPATH_FOCUSONLY )
    , m_pointerConfirm( MENUPOINTERCONFIRM_CLICK )
    , m_haptics( MENUTRISTATE_AUTO )
    , m_focusSoundSources( MENUFOCUSSOUND_KEYSANDGAMEPAD )
    , m_pressTwice( false )
    , m_announcements( true )
    , m_open( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaximumDepth; ++i )
        m_levels[ i ] = GUCEF_NULL;
    m_levels[ 0 ] = &m_rootModel;
}

/*-------------------------------------------------------------------------*/

CMenuInteraction::~CMenuInteraction()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::RegisterSharedProperties( CWidgetTypeInfo& info )
{GUCEF_TRACE;

    const UInt32 flags = PD::FLAG_DEFAULT;
    info.AddProperty( EnumProperty( "SizeClass", "Auto", "Auto,Pointer,Gamepad,Touch,TouchPortrait", "Menu", "The sizes; Auto chooses at the open from the device and the window" ) );
    info.AddProperty( PD( "MenuScale", PD::VALUETYPE_FLOAT, "1", flags, "Menu", "Multiplies every size, 0.8 to 1.5" ) );
    info.AddProperty( EnumProperty( "OutsideClick", "Close", "Close,CloseAndPass", "Input", "A press outside closes; CloseAndPass also gives the press to what is under it" ) );
    info.AddProperty( EnumProperty( "ConsequentialDirectPaths", "FocusOnly", "FocusOnly,Run", "Input", "What a slot key, a flick and a hold-release do with a consequential item" ) );
    info.AddProperty( EnumProperty( "ConsequentialPointerConfirm", "Click", "Click,Hold,PressTwice", "Input", "How a mouse click confirms a consequential item" ) );
    info.AddProperty( EnumProperty( "ConsequentialConfirm", "Hold", "Hold,PressTwice", "Input", "How gamepad and touch confirm a consequential item; the preference of the user" ) );
    info.AddProperty( PD( "HoldSeconds", PD::VALUETYPE_FLOAT, "0.6", flags, "Input", "How long a hold confirms, 0.3 to 1.5 seconds; the preference of the user" ) );
    info.AddProperty( EnumProperty( "KeyHints", "Auto", "Auto,Always,Never", "Input", "Key badges on the items and key hints in the hub; Auto: while the keyboard or the mouse was the last input" ) );
    info.AddProperty( EnumProperty( "ReducedMotion", "Auto", "Auto,On,Off", "Look", "Fades only, no slide or shake" ) );
    info.AddProperty( EnumProperty( "Haptics", "Auto", "Auto,On,Off", "Input", "HapticRequestedEvent; Auto: for gamepad and touch input" ) );
    info.AddProperty( PD( "Announcements", PD::VALUETYPE_BOOL, "true", flags, "Accessibility", "Raise AnnouncementEvent with the texts for speech" ) );
    for ( UInt32 i=0; i<(UInt32)MENUSOUND_COUNT; ++i )
        info.AddProperty( PD( SoundProperties[ i ], PD::VALUETYPE_STRING, "", flags, "Sound", "The sound id raised with the cue in SoundCueEvent" ) );
    info.AddProperty( EnumProperty( "FocusSoundSources", "KeysAndGamepad", "KeysAndGamepad,All,None", "Sound", "Which inputs make the focus cue" ) );
    info.AddProperty( PD( "LabelColour", PD::VALUETYPE_COLOUR, "235,235,240,255", flags, "Look", "The text of labels and of the hub" ) );
    info.AddProperty( PD( "HintColour", PD::VALUETYPE_COLOUR, "170,176,186,255", flags, "Look", "The hint line of the hub" ) );
    info.AddProperty( PD( "WarningColour", PD::VALUETYPE_COLOUR, "240,150,50,255", flags, "Look", "Reasons and the hints of consequential items" ) );
    info.AddProperty( PD( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", flags, "Input", "Whether the widget can get the keyboard focus" ) );

    // the texts, localisable
    info.AddProperty( PD( "HoldText", PD::VALUETYPE_STRING, "Hold", flags, "Text", "The hint of an item confirmed by a hold" ) );
    info.AddProperty( PD( "HoldToConfirmText", PD::VALUETYPE_STRING, "Hold to confirm", flags, "Text", "The prompt and the announcement of an item confirmed by a hold" ) );
    info.AddProperty( PD( "PressTwiceText", PD::VALUETYPE_STRING, "Press twice", flags, "Text", "The hint of an item confirmed by two presses" ) );
    info.AddProperty( PD( "PressAgainText", PD::VALUETYPE_STRING, "Press again", flags, "Text", "The hint after the first of two presses" ) );
    info.AddProperty( PD( "ConfirmKeysText", PD::VALUETYPE_STRING, "Enter or click", flags, "Text", "The hint of a consequential item that a slot key only focused" ) );
    info.AddProperty( PD( "PrimaryText", PD::VALUETYPE_STRING, "Primary", flags, "Text", "Before the label of the primary item in the hub" ) );
    info.AddProperty( PD( "DoubleClickText", PD::VALUETYPE_STRING, "double-click", flags, "Text", "The double activation in the hint of the primary item" ) );
    info.AddProperty( PD( "ActionsText", PD::VALUETYPE_STRING, "actions", flags, "Text", "After the number of items in the open announcement" ) );
    info.AddProperty( PD( "DisabledText", PD::VALUETYPE_STRING, "disabled", flags, "Text", "The announcement of a disabled item" ) );
    info.AddProperty( PD( "CloseText", PD::VALUETYPE_STRING, "Close", flags, "Text", "The close item and the cancel prompt" ) );
    info.AddProperty( PD( "BackText", PD::VALUETYPE_STRING, "Back", flags, "Text", "The cancel prompt in a sub-menu" ) );
    info.AddProperty( PD( "SelectText", PD::VALUETYPE_STRING, "Select", flags, "Text", "The accept prompt" ) );
    info.AddProperty( PD( "CycleText", PD::VALUETYPE_STRING, "Cycle", flags, "Text", "The prompt of next and previous" ) );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::ReadSharedSettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget )
        return;
    const CWidget& widget = *m_widget;
    SetDirectPathPolicy( widget.GetPropertyRef( "ConsequentialDirectPaths" ).Equals( "Run", false ) ? MENUDIRECTPATH_RUN : MENUDIRECTPATH_FOCUSONLY );
    const CString& pointerConfirm = widget.GetPropertyRef( "ConsequentialPointerConfirm" );
    SetPointerConfirm( pointerConfirm.Equals( "Hold", false ) ? MENUPOINTERCONFIRM_HOLD :
                       ( pointerConfirm.Equals( "PressTwice", false ) ? MENUPOINTERCONFIRM_PRESSTWICE : MENUPOINTERCONFIRM_CLICK ) );
    SetPressTwice( widget.GetPropertyRef( "ConsequentialConfirm" ).Equals( "PressTwice", false ) );
    SetHoldSeconds( widget.GetFloatProperty( "HoldSeconds" ) );
    SetAnnouncements( widget.GetBoolProperty( "Announcements" ) );
    SetHaptics( ParseTriState( widget.GetPropertyRef( "Haptics" ) ) );
    const CString& soundSources = widget.GetPropertyRef( "FocusSoundSources" );
    SetFocusSoundSources( soundSources.Equals( "All", false ) ? MENUFOCUSSOUND_ALL :
                          ( soundSources.Equals( "None", false ) ? MENUFOCUSSOUND_NONE : MENUFOCUSSOUND_KEYSANDGAMEPAD ) );
    for ( UInt32 i=0; i<(UInt32)MENUSOUND_COUNT; ++i )
        SetSoundId( (TMenuSoundCue) i, widget.GetPropertyRef( SoundProperties[ i ] ) );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetWidget( CWidget* widget, CIMenuInteractionHost* host )
{GUCEF_TRACE;

    m_widget = widget;
    m_host = host;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetModel( const CMenuModel& model )
{GUCEF_TRACE;

    m_rootModel = model;
    m_depth = 0;
    m_focus = -1;
    m_pressed = -1;
    m_refused = -1;
    m_hold.Cancel();
}

/*-------------------------------------------------------------------------*/

CMenuModel&
CMenuInteraction::GetRootModel( void )
{GUCEF_TRACE;

    return m_rootModel;
}

/*-------------------------------------------------------------------------*/

const CMenuModel&
CMenuInteraction::GetModel( void ) const
{GUCEF_TRACE;

    return *m_levels[ m_depth ];
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuInteraction::GetDepth( void ) const
{GUCEF_TRACE;

    return m_depth;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetDirectPathPolicy( TMenuDirectPathPolicy policy )
{GUCEF_TRACE;

    m_directPaths = policy;
}

/*-------------------------------------------------------------------------*/

TMenuDirectPathPolicy
CMenuInteraction::GetDirectPathPolicy( void ) const
{GUCEF_TRACE;

    return m_directPaths;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetPointerConfirm( TMenuPointerConfirm confirm )
{GUCEF_TRACE;

    m_pointerConfirm = confirm;
}

/*-------------------------------------------------------------------------*/

TMenuPointerConfirm
CMenuInteraction::GetPointerConfirm( void ) const
{GUCEF_TRACE;

    return m_pointerConfirm;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetPressTwice( bool pressTwice )
{GUCEF_TRACE;

    m_pressTwice = pressTwice;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::IsPressTwice( void ) const
{GUCEF_TRACE;

    return m_pressTwice;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetHoldSeconds( Float32 seconds )
{GUCEF_TRACE;

    m_hold.SetHoldSeconds( seconds );
}

/*-------------------------------------------------------------------------*/

Float32
CMenuInteraction::GetHoldSeconds( void ) const
{GUCEF_TRACE;

    return m_hold.GetHoldSeconds();
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetAnnouncements( bool announcements )
{GUCEF_TRACE;

    m_announcements = announcements;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::GetAnnouncements( void ) const
{GUCEF_TRACE;

    return m_announcements;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetHaptics( TMenuTriState haptics )
{GUCEF_TRACE;

    m_haptics = haptics;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetFocusSoundSources( TMenuFocusSoundSources sources )
{GUCEF_TRACE;

    m_focusSoundSources = sources;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetSoundId( TMenuSoundCue cue, const CString& soundId )
{GUCEF_TRACE;

    if ( (UInt32) cue < (UInt32) MENUSOUND_COUNT && m_soundIds[ cue ] != soundId )
        m_soundIds[ cue ] = soundId;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Open( TMenuOpenTrigger trigger, TMenuInputDevice device, UInt64 nowMs )
{GUCEF_TRACE;

    m_open = true;
    m_trigger = trigger;
    m_lastDevice = device;
    m_nowMs = nowMs;
    m_openMs = nowMs;
    m_depth = 0;
    m_focus = -1;
    m_focusSource = MENUFOCUSSOURCE_NONE;
    m_pressed = -1;
    m_refused = -1;
    m_announceItem = -1;
    m_focusVariation = 0;
    m_lastFocusSoundMs = 0;
    m_focusSoundMade = false;
    m_hold.Cancel();
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::IsOpen( void ) const
{GUCEF_TRACE;

    return m_open;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::RaiseOpened( TMenuSizeClass sizeClass, TRadialMenuStyle style, bool moved )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget )
        return;

    m_eventData.Reset();
    m_eventData.SetSizeClass( sizeClass );
    m_eventData.SetStyle( style );
    m_eventData.SetOpenTrigger( m_trigger );
    m_eventData.SetMoved( moved );
    m_eventData.SetInputDevice( m_lastDevice );
    m_widget->DispatchEvent( CRadialMenu::MenuOpenedEvent, m_eventData );
    if ( !m_open )
        return;
    RaiseSound( MENUSOUND_OPEN );
    if ( !m_open )
        return;

    // "subject, 6 actions"
    const CMenuModel& model = GetModel();
    CString text = model.GetSubject();
    if ( !text.IsNULLOrEmpty() )
        text += ", ";
    text += CORE::UInt32ToString( model.GetItemCount() );
    text += ' ';
    text += GetText( "ActionsText" );
    Announce( text, MENUANNOUNCE_OPEN, true );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Close( TMenuCloseReason reason )
{GUCEF_TRACE;

    if ( !m_open )
    {
        // an open that finds no room is reported as a close without an open and without a sound
        if ( MENUCLOSE_NOROOM == reason && GUCEF_NULL != m_widget )
        {
            m_eventData.Reset();
            m_eventData.SetCloseReason( reason );
            m_eventData.SetInputDevice( m_lastDevice );
            m_widget->DispatchEvent( CRadialMenu::MenuClosedEvent, m_eventData );
        }
        return;
    }
    m_open = false;
    const bool holding = m_hold.IsHolding();
    m_hold.Cancel();
    m_pressed = -1;
    m_announceItem = -1;
    if ( GUCEF_NULL != m_host )
        m_host->OnMenuInteractionClose( reason );
    if ( holding )
        RaiseSound( MENUSOUND_HOLDCANCEL );
    if ( GUCEF_NULL == m_widget )
        return;

    // the cue first: raising it fills the shared event data
    CWidget* widget = m_widget;
    if ( MENUCLOSE_RUN != reason )
        RaiseSound( MENUSOUND_CLOSE );
    m_eventData.Reset();
    m_eventData.SetCloseReason( reason );
    m_eventData.SetInputDevice( m_lastDevice );
    widget->DispatchEvent( CRadialMenu::MenuClosedEvent, m_eventData );
}

/*-------------------------------------------------------------------------*/

TMenuOpenTrigger
CMenuInteraction::GetOpenTrigger( void ) const
{GUCEF_TRACE;

    return m_trigger;
}

/*-------------------------------------------------------------------------*/

UInt64
CMenuInteraction::GetOpenTimeMs( void ) const
{GUCEF_TRACE;

    return m_openMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CMenuInteraction::GetNowMs( void ) const
{GUCEF_TRACE;

    return m_nowMs;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::NoteInput( TMenuInputDevice device )
{GUCEF_TRACE;

    if ( MENUINPUTDEVICE_NONE == device || device == m_lastDevice )
        return;
    m_lastDevice = device;
    Changed();
}

/*-------------------------------------------------------------------------*/

TMenuInputDevice
CMenuInteraction::GetLastInputDevice( void ) const
{GUCEF_TRACE;

    return m_lastDevice;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::SetFocus( Int32 index, TMenuFocusSource source, TMenuInputDevice device )
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    if ( index >= (Int32) model.GetItemCount() || index < -1 )
        index = -1;
    NoteInput( device );
    if ( index == m_focus )
        return false;

    // a hold or a first press belongs to the item it started on
    if ( m_hold.GetState() != CMenuHoldTracker::STATE_IDLE && m_hold.GetItem() != index )
    {
        const bool holding = m_hold.IsHolding();
        const Int32 holdItem = m_hold.GetItem();
        m_hold.Cancel();
        if ( holding )
        {
            RaiseHoldEvent( CRadialMenu::HoldCanceledEvent, holdItem );
            if ( !m_open )
                return true;
            RaiseSound( MENUSOUND_HOLDCANCEL );
        }
    }

    m_focus = index;
    m_focusSource = source;
    if ( m_refused != index )
        m_refused = -1;
    Changed();

    if ( GUCEF_NULL == m_widget || !m_open )
        return true;
    FillItem( index );
    m_eventData.SetFocusSource( source );
    m_eventData.SetInputDevice( device );
    m_widget->DispatchEvent( CRadialMenu::FocusChangedEvent, m_eventData );
    if ( !m_open || index < 0 )
        return true;

    // the focus cue, at most one per 50 ms, from the sources the menu says; three variations in turn
    const bool fromPointer = MENUFOCUSSOURCE_POINTER == source;
    const bool soundSource = MENUFOCUSSOUND_ALL == m_focusSoundSources ||
                             ( MENUFOCUSSOUND_KEYSANDGAMEPAD == m_focusSoundSources && !fromPointer && MENUFOCUSSOURCE_OPEN != source );
    if ( soundSource && ( !m_focusSoundMade || m_nowMs - m_lastFocusSoundMs >= (UInt64) FocusSoundIntervalMs ) )
    {
        m_lastFocusSoundMs = m_nowMs;
        m_focusSoundMade = true;
        const UInt32 variation = m_focusVariation;
        m_focusVariation = ( m_focusVariation + 1 ) % 3;
        RaiseSound( MENUSOUND_FOCUS, variation );
        if ( !m_open )
            return true;
    }
    if ( MENUFOCUSSOURCE_OPEN != source )
        RaiseHaptic( MENUHAPTIC_TICK, device );

    // announced when it rests
    m_announceItem = index;
    m_announceDueMs = m_nowMs + AnnouncementRestMs;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMenuInteraction::GetFocus( void ) const
{GUCEF_TRACE;

    return m_focus;
}

/*-------------------------------------------------------------------------*/

TMenuFocusSource
CMenuInteraction::GetFocusSource( void ) const
{GUCEF_TRACE;

    return m_focusSource;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::SetPressed( Int32 index )
{GUCEF_TRACE;

    if ( index == m_pressed )
        return;
    m_pressed = index;
    Changed();
}

/*-------------------------------------------------------------------------*/

Int32
CMenuInteraction::GetPressed( void ) const
{GUCEF_TRACE;

    return m_pressed;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::NeedsConfirm( Int32 index, TMenuInputDevice device ) const
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    if ( index < 0 || index >= (Int32) model.GetItemCount() )
        return false;
    const CMenuItem& item = model.GetItem( (UInt32) index );
    if ( !item.IsConsequential() || !item.IsEnabled() )
        return false;
    switch ( item.GetConfirmMode() )
    {
        case CMenuItem::CONFIRM_HOLD:
        case CMenuItem::CONFIRM_PRESS_TWICE:
        {
            // the item asks for its confirm on every device but the keyboard
            return MENUINPUTDEVICE_KEYBOARD != device;
        }
        default:
        {
            break;
        }
    }
    switch ( device )
    {
        case MENUINPUTDEVICE_GAMEPAD:
        case MENUINPUTDEVICE_TOUCH: return true;
        case MENUINPUTDEVICE_MOUSE:
        case MENUINPUTDEVICE_PEN: return MENUPOINTERCONFIRM_CLICK != m_pointerConfirm;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::PressConfirm( Int32 index, TMenuInputDevice device, UInt32 control )
{GUCEF_TRACE;

    if ( !NeedsConfirm( index, device ) )
        return false;

    const CMenuItem& item = GetModel().GetItem( (UInt32) index );
    bool pressTwice = m_pressTwice;
    if ( MENUINPUTDEVICE_MOUSE == device || MENUINPUTDEVICE_PEN == device )
        pressTwice = MENUPOINTERCONFIRM_PRESSTWICE == m_pointerConfirm;
    if ( CMenuItem::CONFIRM_PRESS_TWICE == item.GetConfirmMode() )
        pressTwice = true;
    else
    if ( CMenuItem::CONFIRM_HOLD == item.GetConfirmMode() )
        pressTwice = false;

    NoteInput( device );
    SetFocus( index, MENUINPUTDEVICE_GAMEPAD == device ? MENUFOCUSSOURCE_DPAD : MENUFOCUSSOURCE_POINTER, device );
    if ( !m_open )
        return true;
    m_holdDevice = device;
    HandleHoldResult( m_hold.Press( index, control, pressTwice, m_nowMs ), device );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::ReleaseConfirm( UInt32 control )
{GUCEF_TRACE;

    if ( !m_hold.IsHolding() || m_hold.GetControl() != control )
        return false;
    HandleHoldResult( m_hold.Release( control, m_nowMs ), m_holdDevice );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::CancelConfirm( void )
{GUCEF_TRACE;

    const bool holding = m_hold.IsHolding();
    const Int32 item = m_hold.GetItem();
    m_hold.Cancel();
    if ( holding )
    {
        RaiseHoldEvent( CRadialMenu::HoldCanceledEvent, item );
        if ( m_open )
            RaiseSound( MENUSOUND_HOLDCANCEL );
    }
    Changed();
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::IsHolding( void ) const
{GUCEF_TRACE;

    return m_hold.IsHolding();
}

/*-------------------------------------------------------------------------*/

Int32
CMenuInteraction::GetHoldItem( void ) const
{GUCEF_TRACE;

    return m_hold.GetItem();
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::IsAwaitingSecondPress( void ) const
{GUCEF_TRACE;

    return CMenuHoldTracker::STATE_AWAITING_SECOND_PRESS == m_hold.GetState();
}

/*-------------------------------------------------------------------------*/

Float32
CMenuInteraction::GetHoldProgress( void ) const
{GUCEF_TRACE;

    return m_hold.GetProgress( m_nowMs );
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuInteraction::GetHoldProgressStep( void ) const
{GUCEF_TRACE;

    return m_hold.GetProgressStep( m_nowMs );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::HandleHoldResult( CMenuHoldTracker::EResult result, TMenuInputDevice device )
{GUCEF_TRACE;

    switch ( result )
    {
        case CMenuHoldTracker::RESULT_STARTED:
        {
            RaiseHoldEvent( CRadialMenu::HoldStartedEvent, m_hold.GetItem() );
            if ( !m_open )
                return;
            RaiseSound( MENUSOUND_HOLD );
            if ( !m_open )
                return;
            Announce( GetText( "HoldText" ), MENUANNOUNCE_HOLD, true );
            Changed();
            return;
        }
        case CMenuHoldTracker::RESULT_COMPLETED:
        {
            const Int32 item = m_hold.GetItem();
            m_hold.Cancel();
            RaiseHoldEvent( CRadialMenu::HoldCompletedEvent, item );
            if ( !m_open )
                return;
            RaiseSound( MENUSOUND_HOLDCOMPLETE );
            if ( !m_open )
                return;
            RaiseHaptic( MENUHAPTIC_PULSE, device );
            if ( !m_open )
                return;
            Run( item, MENUACTIVATION_HOLD, device );
            return;
        }
        case CMenuHoldTracker::RESULT_CANCELED:
        {
            RaiseHoldEvent( CRadialMenu::HoldCanceledEvent, m_focus );
            if ( !m_open )
                return;
            RaiseSound( MENUSOUND_HOLDCANCEL );
            Changed();
            return;
        }
        case CMenuHoldTracker::RESULT_ARMED:
        {
            Announce( GetText( "PressAgainText" ), MENUANNOUNCE_HOLD, true );
            Changed();
            return;
        }
        case CMenuHoldTracker::RESULT_CONFIRMED:
        {
            Run( m_focus, MENUACTIVATION_PRESSTWICE, device );
            return;
        }
        case CMenuHoldTracker::RESULT_EXPIRED:
        {
            Changed();
            return;
        }
        default:
        {
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::RaiseHoldEvent( const CORE::CEvent& eventId, Int32 index )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget )
        return;
    FillItem( index );
    m_eventData.SetHoldSeconds( m_hold.GetHoldSeconds() );
    m_eventData.SetInputDevice( m_holdDevice );
    m_widget->DispatchEvent( eventId, m_eventData );
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::RequestRun( Int32 index, TMenuActivationPath path, TMenuInputDevice device )
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    if ( !m_open || index < 0 || index >= (Int32) model.GetItemCount() )
        return false;
    NoteInput( device );

    const CMenuItem& item = model.GetItem( (UInt32) index );
    if ( CMenuItem::ROLE_CLOSE == item.GetRole() )
    {
        Close( MENUCLOSE_CANCELKEY );
        return false;
    }
    if ( !item.IsEnabled() )
    {
        Refuse( index, device );
        return false;
    }
    if ( item.HasSubMenu() )
    {
        EnterSubMenu( index, device );
        return false;
    }
    if ( item.IsConsequential() )
    {
        if ( IsDirectPath( path ) && MENUDIRECTPATH_FOCUSONLY == m_directPaths )
        {
            SetFocus( index, FocusSourceOfPath( path ), device );
            return false;
        }
        if ( MENUACTIVATION_HOLD != path && MENUACTIVATION_PRESSTWICE != path && NeedsConfirm( index, device ) )
        {
            // the confirm comes from a hold or a second press of the control
            SetFocus( index, FocusSourceOfPath( path ), device );
            Changed();
            return false;
        }
    }
    Run( index, path, device );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Run( Int32 index, TMenuActivationPath path, TMenuInputDevice device )
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    if ( !m_open || index < 0 || index >= (Int32) model.GetItemCount() )
        return;

    m_pressed = index;
    RaiseSound( MENUSOUND_RUN );
    if ( !m_open )
        return;

    // the data of the activation is taken before the close: the model may change from the close events
    CMenuEventData activation;
    const CMenuItem& item = model.GetItem( (UInt32) index );
    activation.index = index;
    activation.item = item.GetId();
    activation.SetLabel( item.GetLabel() );
    activation.SetUserTag( item.GetUserTag() );
    activation.SetActivationPath( path );
    activation.SetInputDevice( device );

    CWidget* widget = m_widget;
    Close( MENUCLOSE_RUN );
    if ( GUCEF_NULL != widget )
        widget->DispatchEvent( CWidget::ItemActivatedEvent, activation );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Refuse( Int32 index, TMenuInputDevice device )
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    if ( index < 0 || index >= (Int32) model.GetItemCount() )
        return;

    SetFocus( index, MENUINPUTDEVICE_GAMEPAD == device ? MENUFOCUSSOURCE_DPAD : MENUFOCUSSOURCE_POINTER, device );
    if ( !m_open )
        return;
    m_refused = index;
    m_refusedMs = m_nowMs;
    m_announceItem = -1;
    Changed();

    const CMenuItem& item = model.GetItem( (UInt32) index );
    FillItem( index );
    m_eventData.SetReason( item.GetDisabledReason() );
    m_eventData.SetInputDevice( device );
    if ( GUCEF_NULL != m_widget )
        m_widget->DispatchEvent( CRadialMenu::ItemRefusedEvent, m_eventData );
    if ( !m_open )
        return;
    RaiseSound( MENUSOUND_REFUSE );
    if ( !m_open )
        return;
    RaiseHaptic( MENUHAPTIC_REFUSE, device );
    if ( !m_open )
        return;
    const CString& reason = GetModel().GetItem( (UInt32) index ).GetDisabledReason();
    if ( !reason.IsNULLOrEmpty() )
        Announce( reason, MENUANNOUNCE_REFUSAL, true );
}

/*-------------------------------------------------------------------------*/

Int32
CMenuInteraction::GetRefusedItem( void ) const
{GUCEF_TRACE;

    return m_refused;
}

/*-------------------------------------------------------------------------*/

UInt64
CMenuInteraction::GetRefusedTimeMs( void ) const
{GUCEF_TRACE;

    return m_refusedMs;
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::EnterSubMenu( Int32 index, TMenuInputDevice device )
{GUCEF_TRACE;

    const CMenuModel& model = GetModel();
    const CMenuItem& item = model.GetItem( (UInt32) index );
    if ( GUCEF_NULL == item.GetSubMenu() && item.IsSubMenuDeferred() && GUCEF_NULL != m_widget )
    {
        // the application fills the sub-menu now, with SetSubMenu()
        FillItem( index );
        m_eventData.SetInputDevice( device );
        m_widget->DispatchEvent( CRadialMenu::SubMenuRequestedEvent, m_eventData );
        if ( !m_open )
            return false;
    }
    const CMenuModel* subMenu = GetModel().GetItem( (UInt32) index ).GetSubMenu();
    if ( GUCEF_NULL == subMenu || 0 == subMenu->GetItemCount() )
        return false;
    if ( m_depth + 1 >= MaximumDepth )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CMenuInteraction: a sub-menu deeper than " << MaximumDepth << " levels is not opened" );
        return false;
    }

    m_hold.Cancel();
    ++m_depth;
    m_levels[ m_depth ] = subMenu;
    m_focus = -1;
    m_pressed = -1;
    m_refused = -1;
    m_announceItem = -1;
    if ( GUCEF_NULL != m_host )
        m_host->OnMenuInteractionLevelChanged( device );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Back( TMenuInputDevice device )
{GUCEF_TRACE;

    NoteInput( device );
    if ( 0 == m_depth )
    {
        Close( MENUCLOSE_CANCELKEY );
        return;
    }

    m_hold.Cancel();
    m_levels[ m_depth ] = GUCEF_NULL;
    --m_depth;
    m_focus = -1;
    m_pressed = -1;
    m_refused = -1;
    m_announceItem = -1;
    RaiseSound( MENUSOUND_BACK );
    if ( m_open && GUCEF_NULL != m_host )
        m_host->OnMenuInteractionLevelChanged( device );
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::SetSubMenu( const CString& itemId, const CMenuModel* subMenu )
{GUCEF_TRACE;

    const Int32 index = m_rootModel.FindItemIndex( itemId );
    if ( index < 0 )
        return false;
    CMenuItem item = m_rootModel.GetItem( (UInt32) index );
    item.SetSubMenu( subMenu );
    return m_rootModel.SetItem( (UInt32) index, item );
}

/*-------------------------------------------------------------------------*/

bool
CMenuInteraction::Update( UInt64 nowMs )
{GUCEF_TRACE;

    const UInt32 stepBefore = m_hold.IsHolding() ? m_hold.GetProgressStep( m_nowMs ) : 0;
    m_nowMs = nowMs;
    if ( !m_open )
        return false;

    bool changed = false;
    const CMenuHoldTracker::EResult result = m_hold.Update( nowMs );
    if ( CMenuHoldTracker::RESULT_NONE != result )
    {
        HandleHoldResult( result, m_holdDevice );
        if ( !m_open )
            return false;
        changed = true;
    }
    else
    if ( m_hold.IsHolding() && m_hold.GetProgressStep( nowMs ) != stepBefore )
    {
        changed = true;
    }

    if ( m_announceItem >= 0 && nowMs >= m_announceDueMs )
        AnnounceFocus();
    return changed;
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::AnnounceFocus( void )
{GUCEF_TRACE;

    const Int32 index = m_announceItem;
    m_announceItem = -1;
    if ( index != m_focus || index < 0 || index >= (Int32) GetModel().GetItemCount() || !m_announcements )
        return;

    // "label", "label, disabled, reason" or "label, hold to confirm"
    const CMenuItem& item = GetModel().GetItem( (UInt32) index );
    CString text = item.GetLabel();
    if ( !item.IsEnabled() )
    {
        text += ", ";
        text += GetText( "DisabledText" );
        if ( !item.GetDisabledReason().IsNULLOrEmpty() )
        {
            text += ", ";
            text += item.GetDisabledReason();
        }
    }
    else
    if ( NeedsConfirm( index, m_lastDevice ) )
    {
        text += ", ";
        text += GetText( m_pressTwice ? "PressTwiceText" : "HoldToConfirmText" );
    }
    Announce( text, MENUANNOUNCE_FOCUS, true );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::GetHint( CString& hint, bool& warning, const CString& keyBadge, bool keyHints, const CString& acceptGlyph ) const
{GUCEF_TRACE;

    warning = false;
    hint.Clear();
    const CMenuModel& model = GetModel();
    if ( m_focus < 0 || m_focus >= (Int32) model.GetItemCount() )
        return;

    const CMenuItem& item = model.GetItem( (UInt32) m_focus );
    if ( !item.IsEnabled() )
    {
        hint = item.GetDisabledReason();
        warning = true;
        return;
    }
    if ( IsAwaitingSecondPress() )
    {
        hint = GetText( "PressAgainText" );
        warning = true;
        return;
    }
    if ( item.IsConsequential() )
    {
        if ( NeedsConfirm( m_focus, m_lastDevice ) )
        {
            const bool pressTwice = ( MENUINPUTDEVICE_MOUSE == m_lastDevice || MENUINPUTDEVICE_PEN == m_lastDevice ) ?
                                        MENUPOINTERCONFIRM_PRESSTWICE == m_pointerConfirm : m_pressTwice;
            if ( pressTwice || CMenuItem::CONFIRM_PRESS_TWICE == item.GetConfirmMode() )
            {
                hint = GetText( "PressTwiceText" );
            }
            else
            {
                hint = GetText( "HoldText" );
                if ( !acceptGlyph.IsNULLOrEmpty() )
                {
                    hint += " (";
                    hint += acceptGlyph;
                    hint += ')';
                }
            }
            warning = true;
            return;
        }
        if ( MENUDIRECTPATH_FOCUSONLY == m_directPaths )
        {
            hint = GetText( "ConfirmKeysText" );
            warning = true;
            return;
        }
    }
    if ( keyHints )
        hint = keyBadge;
}

/*-------------------------------------------------------------------------*/

CString
CMenuInteraction::GetText( const char* propertyName ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget )
        return CString::Empty;
    return m_widget->GetProperty( CString( propertyName ) );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::GetPromptActions( GUCEF::vector< CString >& actionIds, GUCEF::vector< CString >& labels ) const
{GUCEF_TRACE;

    actionIds.clear();
    labels.clear();

    CString accept = GetText( "SelectText" );
    if ( NeedsConfirm( m_focus, m_lastDevice ) )
    {
        const CMenuItem& item = GetModel().GetItem( (UInt32) m_focus );
        if ( m_pressTwice || CMenuItem::CONFIRM_PRESS_TWICE == item.GetConfirmMode() )
        {
            accept = GetText( "PressTwiceText" );
        }
        else
        {
            accept = GetText( "HoldToConfirmText" );
            accept += " (";
            accept += CORE::FloatToString( m_hold.GetHoldSeconds() );
            accept += " s)";
        }
    }
    actionIds.push_back( "ui.accept" );
    labels.push_back( accept );
    actionIds.push_back( "ui.cancel" );
    labels.push_back( GetText( 0 == m_depth ? "CloseText" : "BackText" ) );
    actionIds.push_back( "ui.next" );
    labels.push_back( GetText( "CycleText" ) );
    actionIds.push_back( "ui.previous" );
    labels.push_back( GetText( "CycleText" ) );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::RaiseSound( TMenuSoundCue cue, UInt32 variation )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget || (UInt32) cue >= (UInt32) MENUSOUND_COUNT )
        return;
    m_eventData.Reset();
    m_eventData.SetSoundCue( cue );
    m_eventData.SetSoundId( m_soundIds[ cue ] );
    m_eventData.SetVariation( variation );
    m_eventData.SetInputDevice( m_lastDevice );
    m_widget->DispatchEvent( CRadialMenu::SoundCueEvent, m_eventData );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::RaiseHaptic( TMenuHapticKind kind, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget || MENUTRISTATE_OFF == m_haptics )
        return;
    // the devices that can play one: a gamepad and a phone or tablet under a finger
    if ( MENUTRISTATE_AUTO == m_haptics && MENUINPUTDEVICE_GAMEPAD != device && MENUINPUTDEVICE_TOUCH != device )
        return;
    m_eventData.Reset();
    m_eventData.SetHapticKind( kind );
    m_eventData.SetInputDevice( device );
    m_widget->DispatchEvent( CRadialMenu::HapticRequestedEvent, m_eventData );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Announce( const CString& text, TMenuAnnouncementKind kind, bool interrupt )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_widget || !m_announcements || text.IsNULLOrEmpty() )
        return;
    m_eventData.Reset();
    m_eventData.SetAnnouncement( text, kind, interrupt );
    m_eventData.SetInputDevice( m_lastDevice );
    m_widget->DispatchEvent( CRadialMenu::AnnouncementEvent, m_eventData );
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::FillItem( Int32 index )
{GUCEF_TRACE;

    m_eventData.Reset();
    m_eventData.index = index;
    const CMenuModel& model = GetModel();
    if ( index >= 0 && index < (Int32) model.GetItemCount() )
    {
        const CMenuItem& item = model.GetItem( (UInt32) index );
        m_eventData.item = item.GetId();
        m_eventData.SetLabel( item.GetLabel() );
        m_eventData.SetUserTag( item.GetUserTag() );
    }
}

/*-------------------------------------------------------------------------*/

void
CMenuInteraction::Changed( void )
{GUCEF_TRACE;

    if ( m_open && GUCEF_NULL != m_host )
        m_host->OnMenuInteractionChanged();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
