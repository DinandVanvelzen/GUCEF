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

#ifndef GUCEF_GUI_CLISTMENU_H
#include "gucefGUI_CListMenu.h"
#define GUCEF_GUI_CLISTMENU_H
#endif /* GUCEF_GUI_CLISTMENU_H ? */

#include "gucefGUI_TestCommon.h"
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
typedef GUI::CListMenu TList;
typedef CORE::CString TString;

/** A null driver context with a screen and a list menu as a root widget */
class CListScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    TList* menu;

    CListScene( void )
        : contextPtr( CreateNullContext() )
        , context( GUCEF_NULL )
        , menu( GUCEF_NULL )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->RegisterFont( "Test", MakeTestFont( 7, 12 ) );
        GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        screen->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( screen, false );
        menu = GUI::CWidget::As< TList >( context->CreateWidget( TList::GetRegisteredTypeName(), "List", GUCEF_NULL ) );
        if ( GUCEF_NULL != menu )
            menu->SetProperty( "Font", "Test" );
    }

    bool IsValid( void ) const { return GUCEF_NULL != menu; }

    /** The row of an item, -1 when it has none */
    Int32 RowOf( Int32 item ) const
    {
        for ( UInt32 r=0; r<menu->GetRowCount(); ++r )
            if ( item == menu->GetRowItem( r ) )
                return (Int32) r;
        return -1;
    }

    void RowCentre( Int32 item, Int32& x, Int32& y ) const
    {
        const Int32 row = RowOf( item );
        const GUI::CRect rect = row >= 0 ? menu->GetRowRect( (UInt32) row ) : GUI::CRect();
        x = rect.left + rect.width / 2;
        y = rect.top + rect.height / 2;
    }

    void Click( Int32 x, Int32 y ) const
    {
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
    }

    void Key( INPUT::KeyCode key ) const
    {
        context->InjectKey( key, true, 0 );
        context->InjectKey( key, false, 0 );
    }

    void Touch( GUI::TMenuPointerPhase phase, UInt32 finger, Int32 x, Int32 y ) const
    {
        menu->HandlePointer( phase, GUI::MENUINPUTDEVICE_TOUCH, finger, x, y, GUI::MOUSEBUTTON_LEFT );
    }
};

/** info (primary, N), ok NE, settings E, search SE (disabled with a reason), delete S (consequential), copy W, share NW (sub-menu) */
void
MakeModel( GUI::CMenuModel& model, const GUI::CMenuModel* subMenu )
{
    model.Clear();
    model.SetSubject( "Test article" );
    model.AddItem( TItem( "info", "Info", "info", TItem::COMPASS_N ) ).SetRole( TItem::ROLE_PRIMARY );
    model.AddItem( TItem( "ok", "OK", "ok", TItem::COMPASS_NE ) );
    model.AddItem( TItem( "settings", "Settings", "settings", TItem::COMPASS_E ) );
    model.AddItem( TItem( "search", "Search", "search", TItem::COMPASS_SE ) ).SetEnabled( false, "Nothing to search" );
    model.AddItem( TItem( "delete", "Delete", "delete", TItem::COMPASS_S ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
    model.AddItem( TItem( "copy", "Copy", "copy", TItem::COMPASS_W ) ).SetSeparatorBefore( true );
    model.AddItem( TItem( "share", "Share", "share", TItem::COMPASS_NW ) ).SetSubMenu( subMenu );
}

void
MakeSubMenu( GUI::CMenuModel& model )
{
    model.Clear();
    model.AddItem( TItem( "plus", "Plus", "plus" ) );
    model.AddItem( TItem( "minus", "Minus", "minus" ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiListMenuTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.ListMenu" );

    GUCEF_TESTFW_TESTCASE( "List menu: rows in list order with a title, a taller row with the reason of a disabled item and a gap before a separator" )
    try
    {
        CListScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUCEF::set< TString > capabilities;
            TList::GetCapabilities( capabilities );
            ASSERT_TRUE( capabilities.end() != capabilities.find( "ListMenu" ) );
            GUI::CMenuModel subMenu, model;
            MakeSubMenu( subMenu );
            MakeModel( model, &subMenu );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( 8 == scene.menu->GetRowCount() );
            ASSERT_TRUE( TList::ROW_TITLE == scene.menu->GetRowItem( 0 ) );
            // the primary, then NW N NE, W E, SW S SE
            const Int32 order[ 7 ] = { 0, 6, 1, 5, 2, 4, 3 };
            for ( UInt32 i=0; i<7; ++i )
                ASSERT_TRUE( order[ i ] == scene.menu->GetRowItem( i + 1 ) );
            const GUI::CRect normal = scene.menu->GetRowRect( (UInt32) scene.RowOf( 1 ) );
            const GUI::CRect disabled = scene.menu->GetRowRect( (UInt32) scene.RowOf( 3 ) );
            ASSERT_TRUE( disabled.height > normal.height );
            // copy has a separator before it: a gap above its row
            const Int32 copyRow = scene.RowOf( 5 );
            ASSERT_TRUE( scene.menu->GetRowRect( (UInt32) copyRow ).top >= scene.menu->GetRowRect( (UInt32) copyRow - 1 ).Bottom() + TList::SeparatorGap );
            // the title is not a row to run
            const GUI::CRect title = scene.menu->GetRowRect( 0 );
            ASSERT_TRUE( TList::HIT_PANEL == scene.menu->HitTest( title.left + 4, title.top + 4 ) );
            ASSERT_TRUE( TList::HIT_OUTSIDE == scene.menu->HitTest( 5, 5 ) );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List menu: at a point it opens down and right and flips at the edges; anchored below a rectangle, above it when there is no room; a sheet along the bottom in portrait" )
    try
    {
        CListScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUI::CMenuModel subMenu, model;
            MakeSubMenu( subMenu );
            MakeModel( model, &subMenu );
            scene.menu->SetModel( model );

            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( TList::LISTPLACEMENT_AT_POINT == scene.menu->GetPlacement() );
            GUI::CRect panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 100 == panel.left && 80 == panel.top );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 630, 470, GUI::MENUOPENTRIGGER_RELEASED ) );
            panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 630 == panel.Right() && 470 == panel.Bottom() );

            ASSERT_TRUE( scene.menu->ShowForRect( GUI::CRect( 200, 60, 220, 24 ), GUI::MENUOPENTRIGGER_KEY ) );
            panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 200 == panel.left && 84 == panel.top && panel.width >= 220 );
            ASSERT_TRUE( scene.menu->ShowForRect( GUI::CRect( 200, 420, 120, 24 ), GUI::MENUOPENTRIGGER_KEY ) );
            panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 420 == panel.Bottom() );
            scene.menu->Close();

            // portrait with a bottom inset: the sheet sits on the inset, as wide as the screen
            scene.context->SetLogicalResolution( 480, 800 );
            scene.menu->SetSafeAreaInsets( 0, 24, 0, 30 );
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            ASSERT_TRUE( scene.menu->ShowAsSheet( GUI::MENUOPENTRIGGER_RELEASED ) );
            panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 0 == panel.left && 480 == panel.width && 770 == panel.Bottom() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCHPORTRAIT == scene.menu->GetSizeClass() );
            // touch rows are at least 9 mm high on a measured phone
            scene.menu->Close();
            scene.menu->SetPhysicalMetrics( 25.4f / 160.0f, true, 6.1f );
            ASSERT_TRUE( scene.menu->ShowAsSheet( GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( (Float32) scene.menu->GetRowRect( (UInt32) scene.RowOf( 1 ) ).height * 25.4f / 160.0f >= 9.0f - 0.2f );
            // a swipe down from the handle closes
            CMenuEventLog log( scene.menu );
            panel = scene.menu->GetPanelRect();
            scene.Touch( GUI::MENUPOINTER_DOWN, 1, panel.left + 40, panel.top + 4 );
            scene.Touch( GUI::MENUPOINTER_MOVE, 1, panel.left + 40, panel.top + 30 );
            scene.Touch( GUI::MENUPOINTER_UP, 1, panel.left + 40, panel.top + 60 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) );

            // a wide landscape screen: the sheet is at most 560 wide, centred
            scene.context->SetLogicalResolution( 1280, 720 );
            scene.menu->SetSafeAreaInsets( 0, 0, 0, 0 );
            ASSERT_TRUE( scene.menu->ShowAsSheet( GUI::MENUOPENTRIGGER_RELEASED ) );
            panel = scene.menu->GetPanelRect();
            ASSERT_TRUE( 560 == panel.width && 360 == panel.left && 720 == panel.Bottom() );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List menu: keys move through the rows and wrap, run with Enter, slot keys run their item; a sub-menu is entered with right and left with left or its back row" )
    try
    {
        CListScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel subMenu, model;
            MakeSubMenu( subMenu );
            MakeModel( model, &subMenu );
            scene.menu->SetModel( model );

            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            ASSERT_TRUE( scene.menu->AreKeyHintsShown() && "D" == scene.menu->GetRowKeyText( 2 ) );
            scene.Key( INPUT::KEYCODE_DOWN );
            ASSERT_TRUE( 6 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_UP );
            scene.Key( INPUT::KEYCODE_UP );
            ASSERT_TRUE( 3 == scene.menu->GetFocusedIndex() );
            // the disabled item has the focus and its reason as hint
            TString hint;
            bool warning = false;
            scene.menu->GetFocusHint( hint, warning );
            ASSERT_TRUE( "Nothing to search" == hint && warning );
            scene.Key( INPUT::KEYCODE_RETURN );
            ASSERT_TRUE( scene.menu->IsOpen() && log.Has( "refused:search:Nothing to search" ) );
            scene.Key( INPUT::KEYCODE_D );
            ASSERT_TRUE( log.Has( Activated( "settings", GUI::MENUACTIVATION_SLOT ) ) );
            ASSERT_TRUE( log.Find( Closed( GUI::MENUCLOSE_RUN ) ) < log.Find( Activated( "settings", GUI::MENUACTIVATION_SLOT ) ) );

            // the sub-menu: right enters, the back row is on top, left goes back
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_KEY ) );
            scene.Key( INPUT::KEYCODE_DOWN );
            scene.Key( INPUT::KEYCODE_RIGHT );
            ASSERT_TRUE( 2 == scene.menu->GetModel().GetItemCount() );
            ASSERT_TRUE( TList::ROW_BACK == scene.menu->GetRowItem( 0 ) && 3 == scene.menu->GetRowCount() );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_LEFT );
            ASSERT_TRUE( 7 == scene.menu->GetModel().GetItemCount() && scene.menu->IsOpen() );
            // a click on the share row enters, a click on the back row goes back, Escape at the top closes
            Int32 x = 0, y = 0;
            scene.RowCentre( 6, x, y );
            scene.Click( x, y );
            ASSERT_TRUE( 2 == scene.menu->GetModel().GetItemCount() );
            scene.RowCentre( TList::ROW_BACK, x, y );
            scene.Click( x, y );
            ASSERT_TRUE( 7 == scene.menu->GetModel().GetItemCount() );
            scene.Key( INPUT::KEYCODE_ESCAPE );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List menu: a consequential row runs on a click on a desktop, a slot key only focuses it, a finger holds it, a gamepad holds or presses twice" )
    try
    {
        CListScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel subMenu, model;
            MakeSubMenu( subMenu );
            MakeModel( model, &subMenu );
            scene.menu->SetModel( model );
            Int32 x = 0, y = 0;

            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.RowCentre( 4, x, y );
            scene.Click( x, y );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_CLICK ) ) );

            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_KEY ) );
            scene.Key( INPUT::KEYCODE_X );
            ASSERT_TRUE( scene.menu->IsOpen() && 4 == scene.menu->GetFocusedIndex() && 0 == log.Count( "activated" ) );
            scene.menu->Close();

            // a finger: a tap focuses and cancels the hold, a hold runs
            log.Clear();
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 40, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.RowCentre( 4, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 2, x, y );
            scene.Touch( GUI::MENUPOINTER_UP, 2, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && log.Has( "hold.cancel" ) );
            scene.Touch( GUI::MENUPOINTER_DOWN, 2, x, y );
            scene.menu->AdvanceTime( 300 );
            ASSERT_TRUE( scene.menu->IsHolding() && scene.menu->GetHoldProgress() > 0.4f );
            scene.menu->AdvanceTime( 320 );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );
            scene.Touch( GUI::MENUPOINTER_UP, 2, x, y );

            // a gamepad: hold, or press twice as the user prefers
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->SetFocusedItem( "delete" );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->AdvanceTime( 650 );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            log.Clear();
            scene.menu->SetProperty( "ConsequentialConfirm", "PressTwice" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->HandleNavigation( GUI::NAVIGATION_UP, GUI::MENUINPUTDEVICE_GAMEPAD );
            scene.menu->HandleNavigation( GUI::NAVIGATION_UP, GUI::MENUINPUTDEVICE_GAMEPAD );
            ASSERT_TRUE( 4 == scene.menu->GetFocusedIndex() );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            TString hint;
            bool warning = false;
            scene.menu->GetFocusHint( hint, warning );
            ASSERT_TRUE( scene.menu->IsOpen() && "Press again" == hint );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_PRESSTWICE ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "List menu: outside, a secondary click and a second finger outside close; a finger slid off a row runs nothing" )
    try
    {
        CListScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel subMenu, model;
            MakeSubMenu( subMenu );
            MakeModel( model, &subMenu );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.Click( 600, 400 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_OUTSIDE ) ) );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            Int32 x = 0, y = 0;
            scene.RowCentre( 1, x, y );
            scene.context->InjectMouseMove( x, y );
            ASSERT_TRUE( 1 == scene.menu->GetFocusedIndex() );
            scene.context->InjectMouseButton( GUI::MOUSEBUTTON_RIGHT, true );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_SECONDARYCLICK ) ) );
            scene.context->InjectMouseButton( GUI::MOUSEBUTTON_RIGHT, false );

            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 100, 80, GUI::MENUOPENTRIGGER_RELEASED ) );
            Int32 x2 = 0, y2 = 0;
            scene.RowCentre( 2, x2, y2 );
            scene.Touch( GUI::MENUPOINTER_DOWN, 1, x, y );
            scene.Touch( GUI::MENUPOINTER_MOVE, 1, x2, y2 );
            scene.Touch( GUI::MENUPOINTER_UP, 1, x2, y2 );
            ASSERT_TRUE( scene.menu->IsOpen() && 0 == log.Count( "activated" ) );
            scene.Touch( GUI::MENUPOINTER_DOWN, 1, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 2, 620, 460 );
            ASSERT_FALSE( scene.menu->IsOpen() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
