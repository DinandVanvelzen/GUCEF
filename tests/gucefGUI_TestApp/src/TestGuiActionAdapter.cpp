/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CGUIACTIONADAPTER_H
#include "gucefGUI_CGuiActionAdapter.h"
#define GUCEF_GUI_CGUIACTIONADAPTER_H
#endif /* GUCEF_GUI_CGUIACTIONADAPTER_H ? */

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CLISTMENU_H
#include "gucefGUI_CListMenu.h"
#define GUCEF_GUI_CLISTMENU_H
#endif /* GUCEF_GUI_CLISTMENU_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CVIRTUALINPUTDRIVER_H
#include "gucefINPUT_CVirtualInputDriver.h"
#define GUCEF_INPUT_CVIRTUALINPUTDRIVER_H
#endif /* GUCEF_INPUT_CVIRTUALINPUTDRIVER_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestAllocationCounter.h"
#include "gucefGUI_TestMenuSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace MenuTest;

typedef GUI::CMenuItem TItem;
typedef CORE::CString TString;

INPUT::CInputControlPath
Path( const char* text )
{
    return INPUT::CInputControlPath( text );
}

/** Counts the events of one notifier and keeps the last modality */
class CModalityLog : public CORE::CObserver
{
    public:

    UInt32 count;
    Int32 last;

    explicit CModalityLog( CORE::CNotifier* tracker )
        : CORE::CObserver(), count( 0 ), last( -1 )
    {
        SubscribeTo( tracker, GUI::CInputModalityTracker::ModalityChangedEvent );
    }

    virtual ~CModalityLog() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id != GUI::CInputModalityTracker::ModalityChangedEvent )
            return;
        ++count;
        if ( GUCEF_NULL != eventData )
            last = static_cast< CORE::TCloneableInt32* >( eventData )->GetData();
    }
};

/** Counts events of a notifier */
class CCount : public CORE::CObserver
{
    public:

    UInt32 count;
    CORE::CEvent m_event;

    CCount( CORE::CNotifier* notifier, const CORE::CEvent& id )
        : CORE::CObserver(), count( 0 ), m_event( id )
    {
        SubscribeTo( notifier, id );
    }

    virtual ~CCount() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id == m_event )
            ++count;
    }
};

/** A null driver context with a radial menu and a list menu, an evaluator with the standard bindings and an adapter */
class CAdapterRig
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CRadialMenu* radial;
    GUI::CListMenu* list;
    INPUT::CInputActionEvaluator evaluator;
    GUI::CGuiActionAdapter adapter;
    UInt64 timeUs;
    UInt64 serial;

    CAdapterRig( void )
        : contextPtr( CreateNullContext() )
        , context( GUCEF_NULL )
        , radial( GUCEF_NULL )
        , list( GUCEF_NULL )
        , evaluator()
        , adapter( evaluator, &INPUT::CInputGlobal::Instance()->GetInputController() )
        , timeUs( 1000000 )
        , serial( 0 )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->RegisterFont( "Test", MakeTestFont( 7, 12 ) );
        GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        screen->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( screen, false );
        radial = GUI::CWidget::As< GUI::CRadialMenu >( context->CreateWidget( GUI::CRadialMenu::GetRegisteredTypeName(), "Radial", GUCEF_NULL ) );
        list = GUI::CWidget::As< GUI::CListMenu >( context->CreateWidget( GUI::CListMenu::GetRegisteredTypeName(), "List", GUCEF_NULL ) );
        if ( GUCEF_NULL != radial )
            radial->SetProperty( "Font", "Test" );
        if ( GUCEF_NULL != list )
            list->SetProperty( "Font", "Test" );

        INPUT::CInputBindingSet set;
        GUI::CGuiActionAdapter::BuildStandardBindings( set );
        evaluator.AddBindingSet( set, false );
        adapter.SetRadialMenu( radial );
        adapter.SetListMenu( list );
        adapter.Attach();
    }

    bool IsValid( void ) const { return GUCEF_NULL != radial && GUCEF_NULL != list; }

    /** N info, E ok, S delete (consequential), W copy: the indices are the order of adding */
    void SetRadialModel( void )
    {
        GUI::CMenuModel model;
        model.AddItem( TItem( "info", "Info", "info", TItem::COMPASS_N ) );
        model.AddItem( TItem( "ok", "OK", "ok", TItem::COMPASS_E ) );
        model.AddItem( TItem( "delete", "Delete", "delete", TItem::COMPASS_S ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
        model.AddItem( TItem( "copy", "Copy", "copy", TItem::COMPASS_W ) );
        radial->SetModel( model );
    }

    void SetListModel( UInt32 count )
    {
        GUI::CMenuModel model;
        for ( UInt32 i=0; i<count; ++i )
            model.AddItem( TItem( CORE::UInt32ToString( i ), "Row " + CORE::UInt32ToString( i ), "", TItem::COMPASS_AUTO ) );
        list->SetModel( model );
    }

    void OpenRadial( GUI::TMenuOpenTrigger trigger )
    {
        radial->ShowAtPoint( 320, 240, trigger );
        Pulse( 600 );
    }

    /** One input pulse: the evaluator updates, the adapter follows */
    void Pulse( UInt32 milliseconds = 16 )
    {
        evaluator.Update( (Float64) milliseconds / 1000.0 );
        timeUs += (UInt64) milliseconds * 1000;
        ++serial;
        adapter.Update( milliseconds, timeUs, serial );
    }

    void Pulses( UInt32 count, UInt32 milliseconds = 16 )
    {
        for ( UInt32 i=0; i<count; ++i )
            Pulse( milliseconds );
    }

    void Press( const char* control, bool down = true )
    {
        evaluator.SetControlValue( Path( control ), INPUT::CInputValue( down ? 1.0f : 0.0f ) );
    }

    void Press( const INPUT::CInputControlPath& control, bool down = true )
    {
        evaluator.SetControlValue( control, INPUT::CInputValue( down ? 1.0f : 0.0f ) );
    }

    void Stick( const char* control, Float32 x, Float32 y )
    {
        evaluator.SetControlValue( Path( control ), INPUT::CInputValue( x, y ) );
    }

    void Stick( const INPUT::CInputControlPath& control, Float32 x, Float32 y )
    {
        evaluator.SetControlValue( control, INPUT::CInputValue( x, y ) );
    }

    void Tap( const INPUT::CInputControlPath& control )
    {
        Press( control, true );
        Pulse();
        Press( control, false );
        Pulse();
    }

    /** A key or button goes down for a pulse and comes up */
    void Tap( const char* control )
    {
        Press( control, true );
        Pulse();
        Press( control, false );
        Pulse();
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiActionAdapterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.ActionAdapter" );

    GUCEF_TESTFW_TESTCASE( "Standard bindings: the ui actions and context are valid, free of conflicts, and accept has no hold trigger" )
    try
    {
        INPUT::CInputBindingSet set;
        GUI::CGuiActionAdapter::BuildStandardBindings( set );
        CORE::CString problem;
        ASSERT_TRUE( set.Validate( problem ) );
        ASSERT_TRUE( (UInt32) GUI::GUIACTION_COUNT == set.GetActions().size() );
        const INPUT::CInputMappingContext* context = set.FindContext( GUI::CGuiActionAdapter::ContextName );
        ASSERT_TRUE( GUCEF_NULL != context && 1000 == context->priority );

        bool allValid = true;
        for ( size_t m=0; GUCEF_NULL != context && m<context->mappings.size(); ++m )
            allValid = allValid && context->mappings[ m ].control.IsValid();
        ASSERT_TRUE( allValid );

        // accept: no trigger on the action, none on its mappings, so the menu decides what a press needs
        const INPUT::CInputActionDefinition* accept = set.FindAction( "ui.accept" );
        ASSERT_TRUE( GUCEF_NULL != accept && accept->triggers.empty() );
        UInt32 acceptMappings = 0;
        for ( size_t m=0; GUCEF_NULL != context && m<context->mappings.size(); ++m )
        {
            if ( context->mappings[ m ].actionName == "ui.accept" )
            {
                ++acceptMappings;
                ASSERT_TRUE( context->mappings[ m ].triggers.empty() );
            }
        }
        ASSERT_TRUE( 2 == acceptMappings );
        ASSERT_TRUE( INPUT::INPUTVALUETYPE_AXIS2D == set.FindAction( "ui.select2d" )->valueType );
        ASSERT_TRUE( set.FindAction( "ui.modifier" )->isHidden && !set.FindAction( "ui.modifier" )->isRemappable );

        INPUT::CInputPlayerProfile profile;
        profile.SetDefaults( set );
        INPUT::CInputPlayerProfile::TBindingConflictVector conflicts;
        // the only overlaps are the directions of the select stick and the stick itself, which the adapter arbitrates
        profile.FindAllConflicts( conflicts );
        ASSERT_TRUE( 4 == conflicts.size() );
        bool onlyStickOverlaps = true;
        for ( size_t c=0; c<conflicts.size(); ++c )
        {
            const INPUT::CInputBindingConflict& conflict = conflicts[ c ];
            const INPUT::CInputControlPath& component = conflict.GetControl().IsComponent() ? conflict.GetControl() : conflict.GetOtherControl();
            const INPUT::CInputControlPath& stick = conflict.GetControl().IsComponent() ? conflict.GetOtherControl() : conflict.GetControl();
            onlyStickOverlaps = onlyStickOverlaps && component.IsComponent() && component.GetBasePath() == stick;
        }
        ASSERT_TRUE( onlyStickOverlaps );
        ASSERT_TRUE( "ui.accept" == GUI::CGuiActionAdapter::GetActionName( GUI::GUIACTION_ACCEPT ) );
        ASSERT_TRUE( "ui.slot.nw" == GUI::CGuiActionAdapter::GetActionName( GUI::GUIACTION_SLOT_NW ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keyboard: arrows, Tab and Shift+Tab, slot keys, Enter and Escape drive the radial menu through the evaluator, and the context follows the menu" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.radial );
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );

            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );
            ASSERT_TRUE( rig.adapter.IsUiContextOn() && rig.evaluator.HasContext( "ui" ) );

            rig.Tap( "keyboard/rightArrow" );
            ASSERT_TRUE( 1 == rig.radial->GetFocusedIndex() );
            rig.Tap( "keyboard/downArrow" );
            ASSERT_TRUE( 2 == rig.radial->GetFocusedIndex() );
            rig.Tap( "keyboard/leftArrow" );
            ASSERT_TRUE( 3 == rig.radial->GetFocusedIndex() );

            // Shift+Tab cycles back, and only back: Tab alone would cycle forward in the same pulse
            rig.Press( "keyboard/leftShift" );
            rig.Press( "keyboard/tab" );
            rig.Pulse();
            ASSERT_TRUE( 2 == rig.radial->GetFocusedIndex() );
            rig.Press( "keyboard/tab", false );
            rig.Press( "keyboard/leftShift", false );
            rig.Pulse();
            rig.Tap( "keyboard/tab" );
            ASSERT_TRUE( 3 == rig.radial->GetFocusedIndex() );

            // Enter runs the focused item
            log.Clear();
            rig.Tap( "keyboard/enter" );
            ASSERT_TRUE( log.Has( Activated( "copy", GUI::MENUACTIVATION_KEY ) ) );
            ASSERT_FALSE( rig.radial->IsOpen() );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() || rig.evaluator.HasContext( "ui" ) );

            // a slot key runs the item of its direction, the numpad too
            log.Clear();
            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );
            rig.Tap( "keyboard/w" );
            ASSERT_TRUE( log.Has( Activated( "info", GUI::MENUACTIVATION_SLOT ) ) );
            log.Clear();
            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );
            rig.Tap( "keyboard/numpad6" );
            ASSERT_TRUE( log.Has( Activated( "ok", GUI::MENUACTIVATION_SLOT ) ) );

            // Escape closes
            log.Clear();
            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );
            rig.Tap( "keyboard/escape" );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) && !rig.radial->IsOpen() );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );

            // a closed menu takes no input
            log.Clear();
            rig.Tap( "keyboard/rightArrow" );
            ASSERT_TRUE( 0 == log.Count( "focus" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List menu: a held arrow moves once, then repeats after the delay at the interval, and a release stops it" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.list );
            rig.SetListModel( 40 );
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            ASSERT_TRUE( rig.list->ShowAtPoint( 100, 100, GUI::MENUOPENTRIGGER_KEY ) );
            rig.Pulse( 600 );
            log.Clear();

            rig.Press( "keyboard/downArrow" );
            rig.Pulses( 20 );                       // 320 ms: before the repeat delay
            ASSERT_TRUE( 1 == log.Count( "focus" ) );
            rig.Pulses( 30 );                       // 800 ms: past the delay, the interval is 90 ms
            const UInt32 afterHold = log.Count( "focus" );
            ASSERT_TRUE( afterHold >= 4 );
            rig.Press( "keyboard/downArrow", false );
            rig.Pulses( 20 );
            const UInt32 afterRelease = log.Count( "focus" );
            rig.Pulses( 40 );
            ASSERT_TRUE( afterRelease == log.Count( "focus" ) );

            // a pad direction: the D-pad is the same action
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_GAMEPAD );
            rig.Stick( "gamepad/dpad", 0.0f, -1.0f );
            rig.Pulse();
            ASSERT_TRUE( afterRelease + 1 == log.Count( "focus" ) );
            rig.Stick( "gamepad/dpad", 0.0f, 0.0f );
            rig.Pulse();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gamepad: the stick selects by its sample and its direction presses do not move the focus again; the D-pad moves by press" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_GAMEPAD );
            rig.OpenRadial( GUI::MENUOPENTRIGGER_GAMEPAD );

            rig.Stick( "gamepad/leftStick", 0.0f, 1.0f );
            rig.Pulses( 4 );
            ASSERT_TRUE( 0 == rig.radial->GetFocusedIndex() );
            // a swing from north to east passes through the diagonal at the speed of a hand
            rig.Stick( "gamepad/leftStick", 0.7f, 0.7f );
            rig.Pulses( 2, 100 );
            rig.Stick( "gamepad/leftStick", 1.0f, 0.0f );
            rig.Pulses( 4, 100 );
            ASSERT_TRUE( 1 == rig.radial->GetFocusedIndex() );
            ASSERT_TRUE( rig.adapter.GetSelectSample().GetRawMagnitude() > 0.9f );

            // up and right both pass the half throw, the sample says north: the focus is north, not east
            rig.Stick( "gamepad/leftStick", 0.0f, 0.0f );
            rig.Pulses( 4 );
            rig.Stick( "gamepad/leftStick", 0.55f, 0.8f );
            rig.Pulses( 4 );
            ASSERT_TRUE( 0 == rig.radial->GetFocusedIndex() );

            // the D-pad with the stick at rest
            rig.Stick( "gamepad/leftStick", 0.0f, 0.0f );
            rig.Pulses( 4 );
            rig.Stick( "gamepad/dpad", 1.0f, 0.0f );
            rig.Pulse();
            ASSERT_TRUE( 1 == rig.radial->GetFocusedIndex() );
            rig.Stick( "gamepad/dpad", 0.0f, 0.0f );
            rig.Pulse();

            // the bumpers cycle
            rig.Tap( "gamepad/rightShoulder" );
            ASSERT_TRUE( 2 == rig.radial->GetFocusedIndex() );
            rig.Tap( "gamepad/leftShoulder" );
            ASSERT_TRUE( 1 == rig.radial->GetFocusedIndex() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Accept: the pad holds a consequential item, a release cancels the hold, and the context going off ends a running hold" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.radial );
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_GAMEPAD );
            rig.OpenRadial( GUI::MENUOPENTRIGGER_GAMEPAD );
            ASSERT_TRUE( rig.radial->SetFocusedItem( "delete" ) );
            rig.Pulses( 4 );

            // held long enough: the hold completes and runs the item
            log.Clear();
            rig.Press( "gamepad/buttonSouth" );
            rig.Pulse();
            ASSERT_TRUE( log.Has( "hold.start:delete" ) );
            rig.Pulses( 50 );
            ASSERT_TRUE( log.Has( "hold.complete:delete" ) && log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );
            rig.Press( "gamepad/buttonSouth", false );
            rig.Pulses( 2 );
            ASSERT_FALSE( rig.radial->IsOpen() );

            // released early: the hold is canceled and the menu stays
            log.Clear();
            rig.OpenRadial( GUI::MENUOPENTRIGGER_GAMEPAD );
            rig.radial->SetFocusedItem( "delete" );
            rig.Press( "gamepad/buttonSouth" );
            rig.Pulses( 10 );
            rig.Press( "gamepad/buttonSouth", false );
            rig.Pulses( 2 );
            ASSERT_TRUE( log.Has( "hold.cancel" ) && rig.radial->IsOpen() && !log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );

            // the context goes off while the button is down: the hold is canceled by a release, none is left running
            log.Clear();
            rig.Press( "gamepad/buttonSouth" );
            rig.Pulses( 5 );
            ASSERT_TRUE( log.Has( "hold.start:delete" ) && !log.Has( "hold.cancel" ) );
            rig.adapter.SuspendUi();
            ASSERT_TRUE( log.Has( "hold.cancel" ) );
            rig.Pulses( 60 );
            ASSERT_TRUE( rig.radial->IsOpen() && !log.Has( "hold.complete:delete" ) );
            rig.Press( "gamepad/buttonSouth", false );
            rig.adapter.ResumeUi();
            rig.Pulses( 4 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contexts: suspends count, the enabled switch and SetUiActive switch the ui context, and a disabled adapter passes nothing" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.radial );
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );
            rig.adapter.SetUiActive( true );
            ASSERT_TRUE( rig.adapter.IsUiContextOn() );
            rig.adapter.SetUiActive( false );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );

            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );
            ASSERT_TRUE( rig.adapter.IsUiContextOn() );
            rig.adapter.SuspendUi();
            rig.adapter.SuspendUi();
            ASSERT_TRUE( 2 == rig.adapter.GetSuspendCount() && !rig.adapter.IsUiContextOn() && !rig.evaluator.HasContext( "ui" ) );
            log.Clear();
            rig.Tap( "keyboard/rightArrow" );
            ASSERT_TRUE( 0 == log.Count( "focus" ) );
            rig.adapter.ResumeUi();
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );
            rig.adapter.ResumeUi();
            ASSERT_TRUE( rig.adapter.IsUiContextOn() && 0 == rig.adapter.GetSuspendCount() );
            rig.Tap( "keyboard/rightArrow" );
            ASSERT_TRUE( 1 == log.Count( "focus" ) );

            // the off switch: the context goes and nothing reaches the menu
            rig.adapter.SetEnabled( false );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );
            log.Clear();
            rig.Tap( "keyboard/downArrow" );
            ASSERT_TRUE( 0 == log.Count( "focus" ) && rig.radial->IsOpen() );
            rig.adapter.SetEnabled( true );
            ASSERT_TRUE( rig.adapter.IsUiContextOn() );
            rig.Tap( "keyboard/downArrow" );
            ASSERT_TRUE( 1 == log.Count( "focus" ) );

            // a context that does not follow menus stays as SetUiActive left it
            rig.adapter.SetFollowsMenus( false );
            ASSERT_FALSE( rig.adapter.IsUiContextOn() );
            rig.adapter.SetFollowsMenus( true );
            ASSERT_TRUE( rig.adapter.IsUiContextOn() );

            // the menus and context requests: the context menu key asks the host to open a menu
            CCount requests( &rig.adapter, GUI::CGuiActionAdapter::ContextMenuRequestedEvent );
            CCount globalRequests( &rig.adapter, GUI::CGuiActionAdapter::GlobalMenuRequestedEvent );
            rig.Tap( "keyboard/contextMenu" );
            rig.Tap( "gamepad/start" );
            ASSERT_TRUE( 1 == requests.count );
            ASSERT_TRUE( 1 == globalRequests.count );

            // detached: no input, no context
            rig.adapter.Detach();
            ASSERT_FALSE( rig.adapter.IsAttached() || rig.adapter.IsUiContextOn() );
            log.Clear();
            rig.Tap( "keyboard/downArrow" );
            ASSERT_TRUE( 0 == log.Count( "focus" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text entry: the keyboard actions rest while a text field has the focus, the pad keeps working, and nested fields balance" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.radial );
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            rig.OpenRadial( GUI::MENUOPENTRIGGER_KEY );

            rig.adapter.SetTextEntryActive( true );
            rig.adapter.SetTextEntryActive( true );
            ASSERT_TRUE( rig.adapter.IsTextEntryActive() && rig.evaluator.IsTextEntryActive() );
            log.Clear();
            rig.Tap( "keyboard/rightArrow" );
            rig.Tap( "keyboard/w" );
            ASSERT_TRUE( 0 == log.Count( "focus" ) && 0 == log.Count( "activated" ) && rig.radial->IsOpen() );
            rig.Stick( "gamepad/dpad", 1.0f, 0.0f );
            rig.Pulse();
            rig.Stick( "gamepad/dpad", 0.0f, 0.0f );
            rig.Pulse();
            ASSERT_TRUE( 1 == log.Count( "focus" ) );

            rig.adapter.SetTextEntryActive( false );
            ASSERT_TRUE( rig.adapter.IsTextEntryActive() && rig.evaluator.IsTextEntryActive() );
            rig.adapter.SetTextEntryActive( false );
            ASSERT_FALSE( rig.adapter.IsTextEntryActive() || rig.evaluator.IsTextEntryActive() );
            rig.adapter.SetTextEntryActive( false );
            ASSERT_FALSE( rig.evaluator.IsTextEntryActive() );
            log.Clear();
            rig.Tap( "keyboard/downArrow" );
            ASSERT_TRUE( 1 == log.Count( "focus" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pointer and modality: a tap with a pointer id runs an item, touch and pen set the modality, small mouse moves do not, sticks need to pass the dead zone, pointer input of a controller leaves the modality" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CMenuEventLog log( rig.radial );
            CModalityLog modalityLog( &rig.adapter.GetModalityTracker() );
            GUI::CInputModalityTracker& modality = rig.adapter.GetModalityTracker();
            rig.SetRadialModel();
            ASSERT_TRUE( GUI::INPUTMODALITY_MOUSE == modality.GetModality() && GUI::MENUSIZECLASS_POINTER == modality.GetDefaultMenuSizeClass() );

            rig.OpenRadial( GUI::MENUOPENTRIGGER_RELEASED );
            const GUI::CRect rect = rig.radial->GetLayout().GetItemRect( 1 );
            const Int32 x = rect.left + rect.width / 2;
            const Int32 y = rect.top + rect.height / 2;
            ASSERT_TRUE( rig.adapter.HandlePointer( GUI::MENUPOINTER_DOWN, GUI::MENUINPUTDEVICE_TOUCH, 7, x, y, GUI::MOUSEBUTTON_LEFT ) );
            ASSERT_TRUE( rig.adapter.HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_TOUCH, 7, x, y, GUI::MOUSEBUTTON_LEFT ) );
            ASSERT_TRUE( log.Has( Activated( "ok", GUI::MENUACTIVATION_TAP ) ) );
            ASSERT_TRUE( GUI::INPUTMODALITY_TOUCH == modality.GetModality() && GUI::INPUTPROMPTFAMILY_TOUCH == modality.GetPromptFamily() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == modality.GetDefaultMenuSizeClass() && GUI::MENUINPUTDEVICE_TOUCH == modality.GetMenuInputDevice() );
            ASSERT_TRUE( 1 == modalityLog.count && GUI::INPUTMODALITY_TOUCH == modalityLog.last );

            // a mouse that only trembles does not take the modality, a move of more than 3 mm does
            rig.OpenRadial( GUI::MENUOPENTRIGGER_RELEASED );
            rig.adapter.HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, x, y, GUI::MOUSEBUTTON_NONE );
            rig.adapter.HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, x + 3, y, GUI::MOUSEBUTTON_NONE );
            ASSERT_TRUE( GUI::INPUTMODALITY_TOUCH == modality.GetModality() );
            rig.adapter.HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, x + 43, y, GUI::MOUSEBUTTON_NONE );
            ASSERT_TRUE( GUI::INPUTMODALITY_MOUSE == modality.GetModality() && GUI::INPUTPROMPTFAMILY_KEYBOARD == modality.GetPromptFamily() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_POINTER == modality.GetDefaultMenuSizeClass() );
            rig.radial->Close();

            modality.NoteInput( GUI::INPUTMODALITY_PEN );
            ASSERT_TRUE( GUI::MENUINPUTDEVICE_PEN == modality.GetMenuInputDevice() );
            modality.NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            ASSERT_TRUE( GUI::MENUINPUTDEVICE_KEYBOARD == modality.GetMenuInputDevice() && GUI::INPUTPROMPTFAMILY_KEYBOARD == modality.GetPromptFamily() );

            // a stick has to pass its dead zone and the margin
            ASSERT_FALSE( modality.NoteStick( 0.3f, 0.15f ) );
            ASSERT_TRUE( modality.NoteStick( 0.4f, 0.15f ) );
            ASSERT_TRUE( GUI::INPUTMODALITY_GAMEPAD == modality.GetModality() && GUI::MENUSIZECLASS_GAMEPAD == modality.GetDefaultMenuSizeClass() );

            // pointer input of a controller leaves the modality at gamepad; the setting turns that off
            ASSERT_FALSE( modality.NotePointerInput( true ) );
            ASSERT_TRUE( GUI::INPUTMODALITY_GAMEPAD == modality.GetModality() );
            modality.SetSteamPointerCountsAsGamepad( false );
            ASSERT_TRUE( modality.NotePointerInput( true ) && GUI::INPUTMODALITY_MOUSE == modality.GetModality() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Devices: a virtual keyboard and pad through the controller and the bridge move the menu, set the modality, and the focus plays haptics on the pad of the player" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            INPUT::CInputController& controller = INPUT::CInputGlobal::Instance()->GetInputController();
            INPUT::CVirtualInputDriver driver;
            driver.UseManualClock( true );
            driver.GetManualClock().SetTimeInMicroseconds( (UInt64) 5000 * 1000000 );

            INPUT::CGamepadDescriptor descriptor;
            descriptor.SetDisplayName( "Adapter test pad" );
            descriptor.SetVendorId( 0x4321 );
            descriptor.SetProductId( 77 );
            descriptor.SetFamily( INPUT::GAMEPADFAMILY_PLAYSTATION_STYLE );
            descriptor.SetCapabilities( INPUT::GAMEPADCAPABILITY_ANALOG_TRIGGERS | INPUT::GAMEPADCAPABILITY_RUMBLE );
            const Int32 pad = driver.CreateGamepad( descriptor );
            const Int32 keyboard = driver.CreateKeyboard();
            ASSERT_TRUE( pad >= 0 && keyboard >= 0 );

            INPUT::CInputControllerBridge bridge( rig.evaluator, controller );
            bridge.Attach();
            rig.adapter.SetBridge( &bridge );
            rig.adapter.SetPlayerIndex( controller.GetGamepad( pad )->GetPlayerIndex() );
            CModalityLog modalityLog( &rig.adapter.GetModalityTracker() );
            rig.SetRadialModel();
            rig.OpenRadial( GUI::MENUOPENTRIGGER_GAMEPAD );

            const UInt32 rumbleBefore = driver.GetRumbleRequestCount();
            ASSERT_TRUE( driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_DPAD_RIGHT, true ) );
            rig.Pulse();
            ASSERT_TRUE( 1 == rig.radial->GetFocusedIndex() );
            ASSERT_TRUE( GUI::INPUTMODALITY_GAMEPAD == rig.adapter.GetModalityTracker().GetModality() );
            ASSERT_TRUE( INPUT::GAMEPADFAMILY_PLAYSTATION_STYLE == rig.adapter.GetModalityTracker().GetGamepadFamily() );
            ASSERT_TRUE( driver.GetRumbleRequestCount() > rumbleBefore );
            driver.GetManualClock().AdvanceMilliseconds( 500 );
            ASSERT_TRUE( driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_DPAD_RIGHT, false ) );
            rig.Pulse();

            // a key: the keyboard family, and the arrows move the focus; the pad's haptics are not asked for
            const UInt32 rumbleAfterPad = driver.GetRumbleRequestCount();
            ASSERT_TRUE( driver.SendKey( INPUT::CInputController::AnyInputContextId, keyboard, INPUT::KEYCODE_DOWN, true ) );
            rig.Pulse();
            ASSERT_TRUE( driver.SendKey( INPUT::CInputController::AnyInputContextId, keyboard, INPUT::KEYCODE_DOWN, false ) );
            rig.Pulse();
            ASSERT_TRUE( 2 == rig.radial->GetFocusedIndex() );
            ASSERT_TRUE( GUI::INPUTMODALITY_KEYBOARD == rig.adapter.GetModalityTracker().GetModality() && GUI::INPUTPROMPTFAMILY_KEYBOARD == rig.adapter.GetModalityTracker().GetPromptFamily() );
            ASSERT_TRUE( driver.GetRumbleRequestCount() == rumbleAfterPad );
            ASSERT_TRUE( modalityLog.count >= 2 );

            // the preference for haptics off: the pad stays quiet
            INPUT::CInputPlayerSettings settings;
            settings.SetHapticsEnabled( false );
            rig.adapter.ApplyPlayerSettings( settings );
            driver.GetManualClock().AdvanceMilliseconds( 500 );
            const UInt32 rumbleOff = driver.GetRumbleRequestCount();
            ASSERT_TRUE( driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_DPAD_LEFT, true ) );
            rig.Pulse();
            ASSERT_TRUE( driver.SendGamepadButton( pad, INPUT::GAMEPADBUTTON_DPAD_LEFT, false ) );
            rig.Pulse();
            ASSERT_TRUE( rumbleOff == driver.GetRumbleRequestCount() );

            // a touch device on the device itself: the pattern is played on the actuator
            INPUT::CVirtualInputDriver* hapticDriver = GUCEF_NEW INPUT::CVirtualInputDriver();
            INPUT::TInputDriverPtr hapticDriverPtr( hapticDriver );
            controller.RegisterDriver( hapticDriverPtr );
            hapticDriver->SetHasDeviceHaptics( true );
            settings.SetHapticsEnabled( true );
            rig.adapter.ApplyPlayerSettings( settings );
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_TOUCH );
            rig.radial->Close();
            rig.radial->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            rig.radial->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED );
            rig.Pulse( 600 );
            driver.GetManualClock().AdvanceMilliseconds( 500 );
            rig.radial->HandleNavigation( GUI::NAVIGATION_NEXT, GUI::MENUINPUTDEVICE_TOUCH );
            const bool deviceHapticsPlayed = !hapticDriver->GetPlayedDeviceHaptics().empty();
            controller.UnregisterDriver( hapticDriver->GetName() );
            ASSERT_TRUE( deviceHapticsPlayed );

            rig.adapter.SetBridge( GUCEF_NULL );
            bridge.Detach();
            ASSERT_TRUE( driver.DestroyKeyboard( keyboard ) );
            ASSERT_TRUE( driver.DestroyGamepad( pad ) );
            driver.GetManualClock().AdvanceMicroseconds( (UInt64) ( controller.GetGamepadReconnectGraceSeconds() + 1 ) * 1000000 );
            controller.UpdateDevices();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Preferences: the player settings reach the menus as properties, raise the changed event once, and the repeat of directions follows them" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() )
        {
            CCount changed( &rig.adapter, GUI::CGuiActionAdapter::InputPreferencesChangedEvent );
            INPUT::CInputPlayerSettings settings;
            settings.SetHoldSeconds( 1.0f );
            settings.SetPressTwiceInsteadOfHold( true );
            settings.SetHapticsEnabled( false );
            rig.adapter.ApplyPlayerSettings( settings );
            ASSERT_TRUE( 1 == changed.count );
            ASSERT_TRUE( 1.0f == rig.adapter.GetInputPreferences().GetHoldSeconds() && rig.adapter.GetInputPreferences().GetPressTwiceInsteadOfHold() );
            ASSERT_TRUE( !rig.adapter.GetInputPreferences().GetHapticsEnabled() );
            ASSERT_TRUE( "PressTwice" == rig.radial->GetProperty( "ConsequentialConfirm" ) && "PressTwice" == rig.list->GetProperty( "ConsequentialConfirm" ) );
            ASSERT_TRUE( "Off" == rig.radial->GetProperty( "Haptics" ) );
            ASSERT_TRUE( 1.0f == rig.radial->GetFloatProperty( "HoldSeconds" ) );
            rig.adapter.ApplyPlayerSettings( settings );
            ASSERT_TRUE( 1 == changed.count );

            // the repeat of held directions: a long delay keeps the second move away
            CMenuEventLog log( rig.list );
            rig.SetListModel( 40 );
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_KEYBOARD );
            settings.SetDirectionRepeat( 1500, 50 );
            rig.adapter.ApplyPlayerSettings( settings );
            rig.list->ShowAtPoint( 100, 100, GUI::MENUOPENTRIGGER_KEY );
            rig.Pulse( 600 );
            log.Clear();
            rig.Press( "keyboard/downArrow" );
            rig.Pulses( 60 );
            ASSERT_TRUE( 1 == log.Count( "focus" ) );
            rig.Pulses( 60 );
            ASSERT_TRUE( log.Count( "focus" ) > 5 );
            rig.Press( "keyboard/downArrow", false );
            rig.Pulse();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Allocations: pulses of a warm adapter with sticks, directions, keys and bumpers allocate nothing in the adapter and the evaluator, and the focus changes of the menu are counted" )
    try
    {
        CAdapterRig rig;
        ASSERT_TRUE( rig.IsValid() );
        if ( rig.IsValid() && GuiAllocationCounter::IsAvailable() )
        {
            rig.SetRadialModel();
            rig.adapter.GetModalityTracker().NoteInput( GUI::INPUTMODALITY_GAMEPAD );

            // the ui actions on with no menu open: every input path of the adapter runs, no widget is changed
            rig.adapter.SetUiActive( true );
            for ( UInt32 round=0; round<3; ++round )
            {
                rig.Stick( "gamepad/leftStick", 0.0f, 1.0f );
                rig.Pulses( 3 );
                rig.Stick( "gamepad/leftStick", 0.0f, 0.0f );
                rig.Pulses( 3 );
                rig.Stick( "gamepad/rightStick", 0.5f, 0.5f );
                rig.Pulses( 2 );
                rig.Stick( "gamepad/rightStick", 0.0f, 0.0f );
                rig.Tap( "keyboard/rightArrow" );
                rig.Tap( "keyboard/w" );
                rig.Stick( "gamepad/dpad", 0.0f, -1.0f );
                rig.Pulses( 30 );
                rig.Stick( "gamepad/dpad", 0.0f, 0.0f );
                rig.Pulses( 2 );
                rig.Tap( "gamepad/rightShoulder" );
                rig.Tap( "gamepad/buttonSouth" );
            }
            // the paths are made before the count: making a path allocates
            const INPUT::CInputControlPath leftStick = Path( "gamepad/leftStick" );
            const INPUT::CInputControlPath rightStick = Path( "gamepad/rightStick" );
            const INPUT::CInputControlPath dpad = Path( "gamepad/dpad" );
            const INPUT::CInputControlPath bumper = Path( "gamepad/rightShoulder" );
            const INPUT::CInputControlPath arrow = Path( "keyboard/rightArrow" );
            UInt32 segment[ 5 ] = { 0, 0, 0, 0, 0 };
            for ( UInt32 i=0; i<40; ++i )
            {
                // the first 20 rounds warm the paths of the varying throws, the next 20 are the measure
                const bool measured = i >= 20;
                GuiAllocationCounter::StartCounting();
                rig.Stick( leftStick, (Float32) ( i % 3 ) * 0.5f, 0.8f );
                rig.Pulses( 2 );
                rig.Stick( leftStick, 0.0f, 0.0f );
                { const UInt32 count = GuiAllocationCounter::StopCounting(); if ( measured ) segment[ 0 ] += count; }
                GuiAllocationCounter::StartCounting();
                rig.Press( bumper, 0 == ( i % 2 ) );
                rig.Pulse();
                { const UInt32 count = GuiAllocationCounter::StopCounting(); if ( measured ) segment[ 1 ] += count; }
                GuiAllocationCounter::StartCounting();
                rig.Stick( dpad, 0 == ( i % 2 ) ? 1.0f : 0.0f, 0.0f );
                rig.Pulses( 3 );
                { const UInt32 count = GuiAllocationCounter::StopCounting(); if ( measured ) segment[ 2 ] += count; }
                GuiAllocationCounter::StartCounting();
                rig.Stick( rightStick, 0.7f, 0.1f );
                rig.Pulse();
                { const UInt32 count = GuiAllocationCounter::StopCounting(); if ( measured ) segment[ 3 ] += count; }
                GuiAllocationCounter::StartCounting();
                rig.Tap( arrow );
                { const UInt32 count = GuiAllocationCounter::StopCounting(); if ( measured ) segment[ 4 ] += count; }
            }
            const UInt32 adapterAllocations = segment[ 0 ] + segment[ 1 ] + segment[ 2 ] + segment[ 3 ] + segment[ 4 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Action adapter test: segments left stick " << segment[ 0 ] << " bumper " << segment[ 1 ] << " D-pad " << segment[ 2 ] << " right stick " << segment[ 3 ] << " arrow " << segment[ 4 ] );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Action adapter test: allocations of 20 rounds of 10 input pulses with sticks, the D-pad, keys and a bumper, no menu open " << adapterAllocations );
            ASSERT_TRUE( 0 == adapterAllocations );

            // the same input into the evaluator alone with an observer that counts: the share of the evaluator and its events
            {
                INPUT::CInputActionEvaluator bare;
                INPUT::CInputBindingSet set;
                GUI::CGuiActionAdapter::BuildStandardBindings( set );
                bare.AddBindingSet( set, true );
                CCount events( &bare, INPUT::CInputActionEvaluator::ActionStartedEvent );
                const INPUT::CInputControlPath arrow = Path( "keyboard/rightArrow" );
                for ( UInt32 i=0; i<6; ++i )
                {
                    bare.SetControlValue( arrow, INPUT::CInputValue( 1.0f ) );
                    bare.Update( 0.016 );
                    bare.SetControlValue( arrow, INPUT::CInputValue( 0.0f ) );
                    bare.Update( 0.016 );
                }
                GuiAllocationCounter::StartCounting();
                for ( UInt32 i=0; i<20; ++i )
                {
                    bare.SetControlValue( arrow, INPUT::CInputValue( 1.0f ) );
                    bare.Update( 0.016 );
                    bare.SetControlValue( arrow, INPUT::CInputValue( 0.0f ) );
                    bare.Update( 0.016 );
                }
                const UInt32 bareAllocations = GuiAllocationCounter::StopCounting();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Action adapter test: allocations of 20 key presses in the evaluator alone, " << events.count << " started events counted " << bareAllocations );
            }

            // a radial menu open and a held stick that keeps its direction: the pulses carry the sample to the menu
            rig.adapter.SetUiActive( false );
            rig.OpenRadial( GUI::MENUOPENTRIGGER_GAMEPAD );
            rig.Stick( "gamepad/leftStick", 0.0f, 1.0f );
            rig.Pulses( 10 );
            GuiAllocationCounter::StartCounting();
            rig.Pulses( 60 );
            const UInt32 heldAllocations = GuiAllocationCounter::StopCounting();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Action adapter test: allocations of 60 pulses with a radial menu open and a held stick " << heldAllocations );
            ASSERT_TRUE( 0 == heldAllocations );

            // the focus changes cost what the menu costs
            rig.Stick( "gamepad/leftStick", 0.0f, 0.0f );
            rig.Pulses( 4 );
            rig.Stick( "gamepad/dpad", 1.0f, 0.0f );
            rig.Pulse();
            rig.Stick( "gamepad/dpad", 0.0f, 0.0f );
            rig.Pulse();
            GuiAllocationCounter::StartCounting();
            for ( UInt32 i=0; i<8; ++i )
            {
                rig.Tap( bumper );
            }
            const UInt32 focusAllocations = GuiAllocationCounter::StopCounting();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Action adapter test: allocations of 8 focus changes by the bumper through the evaluator and the adapter " << focusAllocations );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
