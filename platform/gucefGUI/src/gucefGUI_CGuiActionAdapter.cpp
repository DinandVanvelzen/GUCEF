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

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#include "gucefINPUT_CInputControllerBridge.h"
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#include "gucefINPUT_CInputActionEventData.h"
#define GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVENTDATA_H ? */

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CLISTMENU_H
#include "gucefGUI_CListMenu.h"
#define GUCEF_GUI_CLISTMENU_H
#endif /* GUCEF_GUI_CLISTMENU_H ? */

#ifndef GUCEF_GUI_CMENUEVENTDATA_H
#include "gucefGUI_CMenuEventData.h"
#define GUCEF_GUI_CMENUEVENTDATA_H
#endif /* GUCEF_GUI_CMENUEVENTDATA_H ? */

#include "gucefGUI_CGuiActionAdapter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ActionNames[ GUIACTION_COUNT ] =
{
    "ui.up", "ui.down", "ui.left", "ui.right", "ui.next", "ui.previous", "ui.accept", "ui.cancel",
    "ui.contextMenu", "ui.globalMenu",
    "ui.slot.n", "ui.slot.ne", "ui.slot.e", "ui.slot.se", "ui.slot.s", "ui.slot.sw", "ui.slot.w", "ui.slot.nw",
    "ui.select2d", "ui.scroll2d", "ui.modifier"
};

const char* const ActionTitles[ GUIACTION_COUNT ] =
{
    "Up", "Down", "Left", "Right", "Next", "Previous", "Accept", "Cancel",
    "Open the context menu", "Open the main menu",
    "Select the item at the top", "Select the item at the top right", "Select the item on the right", "Select the item at the bottom right",
    "Select the item at the bottom", "Select the item at the bottom left", "Select the item on the left", "Select the item at the top left",
    "Select with a stick", "Scroll with a stick", "Modifier"
};

/** A mapping that a person can rebind under the name of its action */
INPUT::CInputMapping
MakeMapping( TGuiAction action, const char* control )
{GUCEF_TRACE;

    INPUT::CInputMapping mapping( ActionNames[ action ], INPUT::CInputControlPath( control ) );
    mapping.mappableName = ActionNames[ action ];
    mapping.displayName = ActionTitles[ action ];
    return mapping;
}

/** The chord of the modifier key: the mapping needs it, or is blocked by it */
void
AddShiftChord( INPUT::CInputMapping& mapping, bool blocker )
{GUCEF_TRACE;

    INPUT::CInputTriggerDefinition chord( INPUT::INPUTTRIGGER_CHORD_ACTION );
    chord.chordAction = ActionNames[ GUIACTION_MODIFIER ];
    if ( blocker )
        chord.kind = INPUT::INPUTTRIGGERKIND_BLOCKER;
    mapping.triggers.push_back( chord );
}

/** A direction of a stick used as a button is actuated at half the throw */
void
AddStickDirectionTrigger( INPUT::CInputMapping& mapping )
{GUCEF_TRACE;

    INPUT::CInputTriggerDefinition down( INPUT::INPUTTRIGGER_DOWN );
    down.actuationThreshold = 0.5f;
    down.releaseThreshold = 0.35f;
    mapping.triggers.push_back( down );
}

TNavigation
NavigationOf( UInt32 action )
{GUCEF_TRACE;

    switch ( action )
    {
        case GUIACTION_UP:      return NAVIGATION_UP;
        case GUIACTION_DOWN:    return NAVIGATION_DOWN;
        case GUIACTION_LEFT:    return NAVIGATION_LEFT;
        case GUIACTION_RIGHT:   return NAVIGATION_RIGHT;
        case GUIACTION_NEXT:    return NAVIGATION_NEXT;
        default:                return NAVIGATION_PREVIOUS;
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CGuiActionAdapter::ContextMenuRequestedEvent = "GUCEF::GUI::CGuiActionAdapter::ContextMenuRequestedEvent";
const CORE::CEvent CGuiActionAdapter::GlobalMenuRequestedEvent = "GUCEF::GUI::CGuiActionAdapter::GlobalMenuRequestedEvent";
const CORE::CEvent CGuiActionAdapter::InputPreferencesChangedEvent = "GUCEF::GUI::CGuiActionAdapter::InputPreferencesChangedEvent";

const CString CGuiActionAdapter::ContextName = "ui";
const Int32 CGuiActionAdapter::ContextPriority = 1000;
const UInt32 CGuiActionAdapter::AcceptControlId = 1;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CGuiActionAdapter::RegisterEvents( void )
{GUCEF_TRACE;

    ContextMenuRequestedEvent.Initialize();
    GlobalMenuRequestedEvent.Initialize();
    InputPreferencesChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CGuiActionAdapter::CGuiActionAdapter( INPUT::CInputActionEvaluator& evaluator, INPUT::CInputController* controller )
    : CORE::CObservingNotifier()
    , m_evaluator( &evaluator )
    , m_controller( controller )
    , m_bridge( GUCEF_NULL )
    , m_radialMenu( GUCEF_NULL )
    , m_listMenu( GUCEF_NULL )
    , m_modality()
    , m_preferences()
    , m_uiContext( ContextName, ContextPriority )
    , m_selectControl( "gamepad/leftStick" )
    , m_scrollControl( "gamepad/rightStick" )
    , m_selectBuilder()
    , m_scrollBuilder()
    , m_selectSample()
    , m_scrollSample()
    , m_actionIndex()
    , m_repeatDelay( 0.4 )
    , m_repeatInterval( 0.09 )
    , m_pixelsPerMillimeter( 3.78f )
    , m_playerIndex( 0 )
    , m_lastPointerX( 0 )
    , m_lastPointerY( 0 )
    , m_suspendCount( 0 )
    , m_textEntryCount( 0 )
    , m_enabled( true )
    , m_attached( false )
    , m_uiWanted( false )
    , m_followsMenus( true )
    , m_uiContextOn( false )
    , m_acceptDown( false )
    , m_advancesMenuTime( true )
{GUCEF_TRACE;

    RegisterEvents();
    for ( UInt32 a=0; a<(UInt32)GUIACTION_COUNT; ++a )
    {
        m_repeatNext[ a ] = 0.0;
        m_actionIndex[ CString( ActionNames[ a ] ) ] = a;
    }
    m_hapticNames[ MENUHAPTIC_TICK ] = "tick";
    m_hapticNames[ MENUHAPTIC_PULSE ] = "pulse";
    m_hapticNames[ MENUHAPTIC_REFUSE ] = "refuse";
    BuildStandardContext( m_uiContext );
}

/*-------------------------------------------------------------------------*/

CGuiActionAdapter::~CGuiActionAdapter()
{GUCEF_TRACE;

    Detach();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiActionAdapter::GetActionName( TGuiAction action )
{GUCEF_TRACE;

    static CString names[ GUIACTION_COUNT ];
    if ( names[ 0 ].IsNULLOrEmpty() )
        for ( UInt32 a=0; a<(UInt32)GUIACTION_COUNT; ++a )
            names[ a ] = ActionNames[ a ];
    return names[ action < GUIACTION_COUNT ? action : GUIACTION_UP ];
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::BuildStandardActions( INPUT::CInputBindingSet::TActionVector& actions )
{GUCEF_TRACE;

    actions.clear();
    for ( UInt32 a=0; a<(UInt32)GUIACTION_COUNT; ++a )
    {
        const bool isAxis = GUIACTION_SELECT2D == a || GUIACTION_SCROLL2D == a;
        INPUT::CInputActionDefinition action( ActionNames[ a ], isAxis ? INPUT::INPUTVALUETYPE_AXIS2D : INPUT::INPUTVALUETYPE_BOOL );
        action.description = ActionTitles[ a ];
        if ( isAxis )
            action.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_STICK_RESPONSE ) );
        if ( GUIACTION_MODIFIER == a )
        {
            action.isRemappable = false;
            action.isHidden = true;
            action.consumeInput = false;
        }
        actions.push_back( action );
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::BuildStandardContext( INPUT::CInputMappingContext& context )
{GUCEF_TRACE;

    context = INPUT::CInputMappingContext( ContextName, ContextPriority );

    // directions: the arrows; the D-pad and the stick on the pad
    static const char* const arrowKeys[ 4 ] = { "keyboard/upArrow", "keyboard/downArrow", "keyboard/leftArrow", "keyboard/rightArrow" };
    static const char* const dpadPaths[ 4 ] = { "gamepad/dpad/up", "gamepad/dpad/down", "gamepad/dpad/left", "gamepad/dpad/right" };
    static const char* const stickPaths[ 4 ] = { "gamepad/leftStick/up", "gamepad/leftStick/down", "gamepad/leftStick/left", "gamepad/leftStick/right" };
    for ( UInt32 d=0; d<4; ++d )
    {
        context.AddMapping( MakeMapping( (TGuiAction) d, arrowKeys[ d ] ) );
        context.AddMapping( MakeMapping( (TGuiAction) d, dpadPaths[ d ] ) );
        INPUT::CInputMapping stick = MakeMapping( (TGuiAction) d, stickPaths[ d ] );
        AddStickDirectionTrigger( stick );
        context.AddMapping( stick );
    }

    // next and previous share the Tab key, the previous one with Shift
    INPUT::CInputMapping tabNext = MakeMapping( GUIACTION_NEXT, "keyboard/tab" );
    AddShiftChord( tabNext, true );
    context.AddMapping( tabNext );
    context.AddMapping( MakeMapping( GUIACTION_NEXT, "gamepad/rightShoulder" ) );
    INPUT::CInputMapping tabPrevious = MakeMapping( GUIACTION_PREVIOUS, "keyboard/tab" );
    AddShiftChord( tabPrevious, false );
    context.AddMapping( tabPrevious );
    context.AddMapping( MakeMapping( GUIACTION_PREVIOUS, "gamepad/leftShoulder" ) );

    // accept and cancel have no hold trigger: the menu decides what an item needs
    context.AddMapping( MakeMapping( GUIACTION_ACCEPT, "keyboard/enter" ) );
    context.AddMapping( MakeMapping( GUIACTION_ACCEPT, "gamepad/buttonSouth" ) );
    context.AddMapping( MakeMapping( GUIACTION_CANCEL, "keyboard/escape" ) );
    context.AddMapping( MakeMapping( GUIACTION_CANCEL, "gamepad/buttonEast" ) );

    // the slots lie on the keys by their position, and on the numpad
    static const char* const slotKeys[ 8 ] = { "keyboard/w", "keyboard/e", "keyboard/d", "keyboard/c", "keyboard/x", "keyboard/z", "keyboard/a", "keyboard/q" };
    static const char* const slotPadKeys[ 8 ] = { "keyboard/numpad8", "keyboard/numpad9", "keyboard/numpad6", "keyboard/numpad3",
                                                  "keyboard/numpad2", "keyboard/numpad1", "keyboard/numpad4", "keyboard/numpad7" };
    for ( UInt32 s=0; s<8; ++s )
    {
        context.AddMapping( MakeMapping( (TGuiAction) ( GUIACTION_SLOT_N + s ), slotKeys[ s ] ) );
        context.AddMapping( MakeMapping( (TGuiAction) ( GUIACTION_SLOT_N + s ), slotPadKeys[ s ] ) );
    }

    context.AddMapping( MakeMapping( GUIACTION_CONTEXTMENU, "keyboard/contextMenu" ) );
    INPUT::CInputMapping shiftF10 = MakeMapping( GUIACTION_CONTEXTMENU, "keyboard/f10" );
    AddShiftChord( shiftF10, false );
    context.AddMapping( shiftF10 );
    context.AddMapping( MakeMapping( GUIACTION_CONTEXTMENU, "gamepad/buttonNorth" ) );
    context.AddMapping( MakeMapping( GUIACTION_GLOBALMENU, "gamepad/start" ) );

    // the sticks: the processed value of the action has the stick response of the action
    context.AddMapping( MakeMapping( GUIACTION_SELECT2D, "gamepad/leftStick" ) );
    context.AddMapping( MakeMapping( GUIACTION_SCROLL2D, "gamepad/rightStick" ) );

    // the modifier of the chords; no mappable name: it is not rebound
    INPUT::CInputMapping leftShift( ActionNames[ GUIACTION_MODIFIER ], INPUT::CInputControlPath( "keyboard/leftShift" ) );
    INPUT::CInputMapping rightShift( ActionNames[ GUIACTION_MODIFIER ], INPUT::CInputControlPath( "keyboard/rightShift" ) );
    context.AddMapping( leftShift );
    context.AddMapping( rightShift );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::BuildStandardBindings( INPUT::CInputBindingSet& set )
{GUCEF_TRACE;

    INPUT::CInputBindingSet::TActionVector actions;
    BuildStandardActions( actions );
    for ( size_t a=0; a<actions.size(); ++a )
        set.AddAction( actions[ a ] );
    INPUT::CInputMappingContext context;
    BuildStandardContext( context );
    set.AddContext( context );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::Attach( void )
{GUCEF_TRACE;

    if ( m_attached )
        return;
    m_attached = true;

    TEventCallback callback( this, &CGuiActionAdapter::OnActionEvent );
    SubscribeTo( m_evaluator, INPUT::CInputActionEvaluator::ActionStartedEvent, callback );
    SubscribeTo( m_evaluator, INPUT::CInputActionEvaluator::ActionTriggeredEvent, callback );
    SubscribeTo( m_evaluator, INPUT::CInputActionEvaluator::ActionCompletedEvent, callback );
    SubscribeTo( m_evaluator, INPUT::CInputActionEvaluator::ActionCanceledEvent, callback );
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::Detach( void )
{GUCEF_TRACE;

    if ( !m_attached )
        return;
    if ( m_acceptDown )
        Accept( false, m_modality.GetMenuInputDevice() );
    m_attached = false;
    UpdateUiContext();
    UnsubscribeFrom( m_evaluator );
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsAttached( void ) const
{GUCEF_TRACE;

    return m_attached;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetEnabled( bool enabled )
{GUCEF_TRACE;

    m_enabled = enabled;
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_enabled;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SubscribeToMenu( CORE::CNotifier* menu )
{GUCEF_TRACE;

    TEventCallback opened( this, &CGuiActionAdapter::OnMenuOpened );
    SubscribeTo( menu, CRadialMenu::MenuOpenedEvent, opened );
    TEventCallback closed( this, &CGuiActionAdapter::OnMenuClosed );
    SubscribeTo( menu, CRadialMenu::MenuClosedEvent, closed );
    TEventCallback haptic( this, &CGuiActionAdapter::OnHapticRequested );
    SubscribeTo( menu, CRadialMenu::HapticRequestedEvent, haptic );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetRadialMenu( CRadialMenu* menu )
{GUCEF_TRACE;

    if ( menu == m_radialMenu )
        return;
    if ( GUCEF_NULL != m_radialMenu )
        UnsubscribeFrom( m_radialMenu );
    m_radialMenu = menu;
    if ( GUCEF_NULL != menu )
    {
        SubscribeToMenu( menu );
        ApplyPreferencesToMenu( menu );
    }
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetListMenu( CListMenu* menu )
{GUCEF_TRACE;

    if ( menu == m_listMenu )
        return;
    if ( GUCEF_NULL != m_listMenu )
        UnsubscribeFrom( m_listMenu );
    m_listMenu = menu;
    if ( GUCEF_NULL != menu )
    {
        SubscribeToMenu( menu );
        ApplyPreferencesToMenu( menu );
    }
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

CRadialMenu*
CGuiActionAdapter::GetRadialMenu( void ) const
{GUCEF_TRACE;

    return m_radialMenu;
}

/*-------------------------------------------------------------------------*/

CListMenu*
CGuiActionAdapter::GetListMenu( void ) const
{GUCEF_TRACE;

    return m_listMenu;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetBridge( INPUT::CInputControllerBridge* bridge )
{GUCEF_TRACE;

    m_bridge = bridge;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetPlayerIndex( Int32 playerIndex )
{GUCEF_TRACE;

    m_playerIndex = playerIndex;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiActionAdapter::GetPlayerIndex( void ) const
{GUCEF_TRACE;

    return m_playerIndex;
}

/*-------------------------------------------------------------------------*/

CInputModalityTracker&
CGuiActionAdapter::GetModalityTracker( void )
{GUCEF_TRACE;

    return m_modality;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetUiContext( const INPUT::CInputMappingContext& context )
{GUCEF_TRACE;

    m_uiContext = context;
    m_uiContext.name = ContextName;
    if ( m_uiContextOn )
        m_evaluator->AddContext( m_uiContext, ContextPriority );
}

/*-------------------------------------------------------------------------*/

const INPUT::CInputMappingContext&
CGuiActionAdapter::GetUiContext( void ) const
{GUCEF_TRACE;

    return m_uiContext;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetStickControls( const INPUT::CInputControlPath& selectControl, const INPUT::CInputControlPath& scrollControl )
{GUCEF_TRACE;

    m_selectControl = selectControl;
    m_scrollControl = scrollControl;
    m_selectBuilder.Reset();
    m_scrollBuilder.Reset();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetUiActive( bool active )
{GUCEF_TRACE;

    m_uiWanted = active;
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetFollowsMenus( bool followsMenus )
{GUCEF_TRACE;

    m_followsMenus = followsMenus;
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SuspendUi( void )
{GUCEF_TRACE;

    ++m_suspendCount;
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::ResumeUi( void )
{GUCEF_TRACE;

    if ( 0 == m_suspendCount )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GuiActionAdapter: ResumeUi() without a SuspendUi()" );
        return;
    }
    --m_suspendCount;
    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiActionAdapter::GetSuspendCount( void ) const
{GUCEF_TRACE;

    return m_suspendCount;
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsUiContextOn( void ) const
{GUCEF_TRACE;

    return m_uiContextOn;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetTextEntryActive( bool active )
{GUCEF_TRACE;

    if ( active )
        ++m_textEntryCount;
    else
    if ( m_textEntryCount > 0 )
        --m_textEntryCount;
    m_evaluator->SetTextEntryActive( m_textEntryCount > 0 );
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsTextEntryActive( void ) const
{GUCEF_TRACE;

    return m_textEntryCount > 0;
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsSelectStickActive( void ) const
{GUCEF_TRACE;

    const INPUT::CInputValue raw = m_evaluator->GetControlValue( m_selectControl );
    const Float32 noise = m_selectBuilder.GetNoiseFloor();
    return raw.GetX() * raw.GetX() + raw.GetY() * raw.GetY() > noise * noise;
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::IsMenuOpen( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() ) || ( GUCEF_NULL != m_listMenu && m_listMenu->IsOpen() );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::UpdateUiContext( void )
{GUCEF_TRACE;

    const bool wanted = m_enabled && m_attached && 0 == m_suspendCount && ( m_uiWanted || ( m_followsMenus && IsMenuOpen() ) );
    if ( wanted == m_uiContextOn )
        return;
    m_uiContextOn = wanted;
    if ( wanted )
    {
        m_evaluator->AddContext( m_uiContext, ContextPriority );
        return;
    }

    // a running accept ends before the context goes, so no hold stays running without a release
    if ( m_acceptDown )
        Accept( false, m_modality.GetMenuInputDevice() );
    m_evaluator->RemoveContext( ContextName );
    for ( UInt32 a=0; a<(UInt32)GUIACTION_COUNT; ++a )
        m_repeatNext[ a ] = 0.0;
    m_selectBuilder.Reset();
    m_scrollBuilder.Reset();
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::Navigate( TNavigation navigation, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() )
        return m_radialMenu->HandleNavigation( navigation, device );
    if ( GUCEF_NULL != m_listMenu && m_listMenu->IsOpen() )
        return m_listMenu->HandleNavigation( navigation, device );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::Slot( CMenuItem::ECompassDirection direction, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() )
        return m_radialMenu->HandleSlotAction( direction, device );
    if ( GUCEF_NULL != m_listMenu && m_listMenu->IsOpen() )
        return m_listMenu->HandleSlotAction( direction, device );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::Accept( bool down, TMenuInputDevice device )
{GUCEF_TRACE;

    m_acceptDown = down;
    if ( GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() )
        return m_radialMenu->HandleAccept( down, device, AcceptControlId );
    if ( GUCEF_NULL != m_listMenu && m_listMenu->IsOpen() )
        return m_listMenu->HandleAccept( down, device, AcceptControlId );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::OnActionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_enabled || GUCEF_NULL == eventData )
        return;
    const INPUT::CInputActionEventData* data = static_cast< const INPUT::CInputActionEventData* >( eventData );
    TActionIndexMap::const_iterator found = m_actionIndex.find( data->GetActionName() );
    if ( found == m_actionIndex.end() )
        return;
    const UInt32 action = found->second;

    if ( GUCEF_NULL != m_bridge )
        m_modality.PollBridge( *m_bridge );
    const TMenuInputDevice device = m_modality.GetMenuInputDevice();

    const bool started = INPUT::CInputActionEvaluator::ActionStartedEvent == eventId;
    const bool triggered = INPUT::CInputActionEvaluator::ActionTriggeredEvent == eventId;
    const bool ended = !started && !triggered;

    switch ( action )
    {
        case GUIACTION_UP:
        case GUIACTION_DOWN:
        case GUIACTION_LEFT:
        case GUIACTION_RIGHT:
        case GUIACTION_NEXT:
        case GUIACTION_PREVIOUS:
        {
            bool navigate = false;
            if ( started )
            {
                m_repeatNext[ action ] = m_repeatDelay;
                navigate = true;
            }
            else
            if ( triggered )
            {
                if ( data->GetTriggeredSeconds() >= m_repeatNext[ action ] )
                {
                    m_repeatNext[ action ] = data->GetTriggeredSeconds() + m_repeatInterval;
                    navigate = true;
                }
            }
            else
                m_repeatNext[ action ] = 0.0;

            // a stick that is followed by the radial menu moves the focus by its sample: its direction presses do not
            const bool isDirection = action <= GUIACTION_RIGHT;
            if ( navigate && isDirection && MENUINPUTDEVICE_GAMEPAD == device && GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() && IsSelectStickActive() )
                navigate = false;
            if ( navigate )
                Navigate( NavigationOf( action ), device );
            break;
        }
        case GUIACTION_ACCEPT:
        {
            if ( started )
                Accept( true, device );
            else
            if ( ended && m_acceptDown )
                Accept( false, device );
            break;
        }
        case GUIACTION_CANCEL:
        {
            if ( started )
                Navigate( NAVIGATION_CANCEL, device );
            break;
        }
        case GUIACTION_CONTEXTMENU:
        case GUIACTION_GLOBALMENU:
        {
            if ( started )
            {
                CORE::TCloneableInt32 deviceData( (Int32) device );
                NotifyObservers( GUIACTION_CONTEXTMENU == action ? ContextMenuRequestedEvent : GlobalMenuRequestedEvent, &deviceData );
            }
            break;
        }
        default:
        {
            if ( started && action >= GUIACTION_SLOT_N && action <= GUIACTION_SLOT_NW )
                Slot( (CMenuItem::ECompassDirection) ( CMenuItem::COMPASS_N + ( action - GUIACTION_SLOT_N ) ), device );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::OnMenuOpened( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::OnMenuClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateUiContext();
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::OnHapticRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_enabled || GUCEF_NULL == m_controller || GUCEF_NULL == eventData || !m_preferences.GetHapticsEnabled() )
        return;
    const CMenuEventData* data = static_cast< const CMenuEventData* >( eventData );
    const TMenuHapticKind kind = data->GetHapticKind();
    if ( kind < 0 || kind > MENUHAPTIC_REFUSE )
        return;
    const TMenuInputDevice device = data->GetInputDevice();
    if ( MENUINPUTDEVICE_TOUCH == device )
        m_controller->PlayDeviceHaptic( m_hapticNames[ kind ] );
    else
    if ( MENUINPUTDEVICE_GAMEPAD == device )
        m_controller->PlayHaptic( m_playerIndex, m_hapticNames[ kind ] );
}

/*-------------------------------------------------------------------------*/

bool
CGuiActionAdapter::HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button )
{GUCEF_TRACE;

    if ( !m_enabled )
        return false;

    if ( MENUPOINTER_DOWN == phase )
    {
        if ( MENUINPUTDEVICE_TOUCH == device )
            m_modality.NoteInput( INPUTMODALITY_TOUCH );
        else
        if ( MENUINPUTDEVICE_PEN == device )
            m_modality.NoteInput( INPUTMODALITY_PEN );
        else
            m_modality.NotePointerInput( false );
    }
    else
    if ( MENUPOINTER_MOVE == phase && ( MENUINPUTDEVICE_MOUSE == device || MENUINPUTDEVICE_PEN == device ) )
    {
        const Float32 dx = (Float32) ( x - m_lastPointerX );
        const Float32 dy = (Float32) ( y - m_lastPointerY );
        const Float32 pixels = sqrtf( dx * dx + dy * dy );
        m_modality.NoteMouseMove( pixels / m_pixelsPerMillimeter, MENUINPUTDEVICE_PEN == device ? INPUTMODALITY_PEN : INPUTMODALITY_MOUSE );
    }
    m_lastPointerX = x;
    m_lastPointerY = y;

    if ( GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() )
        return m_radialMenu->HandlePointer( phase, device, pointerId, x, y, button );
    if ( GUCEF_NULL != m_listMenu && m_listMenu->IsOpen() )
        return m_listMenu->HandlePointer( phase, device, pointerId, x, y, button );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetPixelsPerMillimeter( Float32 pixelsPerMillimeter )
{GUCEF_TRACE;

    if ( pixelsPerMillimeter > 0.0f )
        m_pixelsPerMillimeter = pixelsPerMillimeter;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::Update( UInt32 deltaInMilliseconds, UInt64 timeInMicroseconds, UInt64 frameSerial )
{GUCEF_TRACE;

    if ( !m_enabled )
        return;
    if ( GUCEF_NULL != m_bridge )
        m_modality.PollBridge( *m_bridge );

    if ( m_uiContextOn )
    {
        const bool deliver = m_selectBuilder.Build( *m_evaluator, GetActionName( GUIACTION_SELECT2D ), m_selectControl, timeInMicroseconds, frameSerial, m_selectSample );
        const bool stickActive = m_selectSample.GetRawMagnitude() > m_selectBuilder.GetNoiseFloor();
        if ( stickActive )
            m_modality.NoteStick( m_selectSample.GetRawMagnitude(), m_selectSample.GetInnerDeadZone() );
        if ( deliver && GUCEF_NULL != m_radialMenu && m_radialMenu->IsOpen() )
            m_radialMenu->HandleStickSample( m_selectSample );
        m_scrollBuilder.Build( *m_evaluator, GetActionName( GUIACTION_SCROLL2D ), m_scrollControl, timeInMicroseconds, frameSerial, m_scrollSample );
    }

    if ( m_advancesMenuTime )
    {
        if ( GUCEF_NULL != m_radialMenu )
            m_radialMenu->AdvanceTime( deltaInMilliseconds );
        if ( GUCEF_NULL != m_listMenu )
            m_listMenu->AdvanceTime( deltaInMilliseconds );
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetAdvancesMenuTime( bool advances )
{GUCEF_TRACE;

    m_advancesMenuTime = advances;
}

/*-------------------------------------------------------------------------*/

const INPUT::CInputAxisSample&
CGuiActionAdapter::GetScrollSample( void ) const
{GUCEF_TRACE;

    return m_scrollSample;
}

/*-------------------------------------------------------------------------*/

const INPUT::CInputAxisSample&
CGuiActionAdapter::GetSelectSample( void ) const
{GUCEF_TRACE;

    return m_selectSample;
}

/*-------------------------------------------------------------------------*/

const CGuiInputPreferences&
CGuiActionAdapter::GetInputPreferences( void ) const
{GUCEF_TRACE;

    return m_preferences;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetInputPreferences( const CGuiInputPreferences& preferences )
{GUCEF_TRACE;

    if ( preferences == m_preferences )
        return;
    m_preferences = preferences;
    ApplyPreferencesToMenus();
    NotifyObservers( InputPreferencesChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::ApplyPlayerSettings( const INPUT::CInputPlayerSettings& settings )
{GUCEF_TRACE;

    SetDirectionRepeat( settings.GetDirectionRepeatDelayInMilliseconds(), settings.GetDirectionRepeatIntervalInMilliseconds() );
    CGuiInputPreferences preferences = m_preferences;
    preferences.FromPlayerSettings( settings );
    SetInputPreferences( preferences );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::SetDirectionRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds )
{GUCEF_TRACE;

    m_repeatDelay = (Float64) delayInMilliseconds / 1000.0;
    m_repeatInterval = (Float64) ( intervalInMilliseconds > 0 ? intervalInMilliseconds : 1 ) / 1000.0;
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::ApplyPreferencesToMenu( CWidget* widget )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget )
        return;
    widget->SetProperty( "HoldSeconds", CORE::ToString( m_preferences.GetHoldSeconds() ) );
    widget->SetProperty( "ConsequentialConfirm", m_preferences.GetPressTwiceInsteadOfHold() ? "PressTwice" : "Hold" );
    widget->SetProperty( "Haptics", m_preferences.GetHapticsEnabled() ? "Auto" : "Off" );
    widget->SetProperty( "ReducedMotion", m_preferences.GetReducedMotion() ? "On" : "Auto" );
}

/*-------------------------------------------------------------------------*/

void
CGuiActionAdapter::ApplyPreferencesToMenus( void )
{GUCEF_TRACE;

    ApplyPreferencesToMenu( m_radialMenu );
    ApplyPreferencesToMenu( m_listMenu );
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiActionAdapter::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CGuiActionAdapter";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
