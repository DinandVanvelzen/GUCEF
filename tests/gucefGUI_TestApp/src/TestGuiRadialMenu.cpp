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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CMENUEVENTDATA_H
#include "gucefGUI_CMenuEventData.h"
#define GUCEF_GUI_CMENUEVENTDATA_H
#endif /* GUCEF_GUI_CMENUEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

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
typedef GUI::CRadialMenu TMenu;
typedef CORE::CString TString;

const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;

/** A null driver context with a screen and a radial menu as a root widget */
class CRadialScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    TMenu* menu;

    CRadialScene( void )
        : contextPtr( CreateNullContext() )
        , context( GUCEF_NULL )
        , screen( GUCEF_NULL )
        , menu( GUCEF_NULL )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->RegisterFont( "Test", MakeTestFont( 7, 12 ) );
        screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        screen->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( screen, false );
        menu = GUI::CWidget::As< TMenu >( context->CreateWidget( TMenu::GetRegisteredTypeName(), "Menu", GUCEF_NULL ) );
        if ( GUCEF_NULL != menu )
            menu->SetProperty( "Font", "Test" );
    }

    bool IsValid( void ) const { return GUCEF_NULL != menu; }

    /** A context position at an angle (degrees from north, clockwise) and a distance from the hub */
    void At( Float32 degrees, Float32 distance, Int32& x, Int32& y ) const
    {
        const GUI::CRadialLayout::TPoint hub = menu->GetLayout().GetHubCentre();
        x = (Int32) floor( hub.x + (Float32) sin( degrees * DegreesToRadians ) * distance + 0.5f );
        y = (Int32) floor( hub.y - (Float32) cos( degrees * DegreesToRadians ) * distance + 0.5f );
    }

    void CentreOf( const GUI::CRect& rect, Int32& x, Int32& y ) const
    {
        x = rect.left + rect.width / 2;
        y = rect.top + rect.height / 2;
    }

    void ItemCentre( UInt32 index, Int32& x, Int32& y ) const { CentreOf( menu->GetLayout().GetItemRect( index ), x, y ); }

    void Click( Int32 x, Int32 y, GUI::TMouseButton button = GUI::MOUSEBUTTON_LEFT ) const
    {
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( button, true );
        context->InjectMouseButton( button, false );
    }

    void Key( INPUT::KeyCode key, UInt32 modifiers = 0 ) const
    {
        context->InjectKey( key, true, modifiers );
        context->InjectKey( key, false, modifiers );
    }

    void Touch( GUI::TMenuPointerPhase phase, UInt32 finger, Int32 x, Int32 y ) const
    {
        menu->HandlePointer( phase, GUI::MENUINPUTDEVICE_TOUCH, finger, x, y, GUI::MOUSEBUTTON_LEFT );
    }

    void Tap( UInt32 finger, Int32 x, Int32 y ) const
    {
        Touch( GUI::MENUPOINTER_DOWN, finger, x, y );
        Touch( GUI::MENUPOINTER_UP, finger, x, y );
    }
};

/**
 *  N info (primary), NE ok, E settings, SE search (disabled), S delete (consequential), W copy, NW share; SW is empty
 */
void
MakeModel( GUI::CMenuModel& model )
{
    model.Clear();
    model.SetSubject( "Test article" );
    model.AddItem( TItem( "info", "Info", "info", TItem::COMPASS_N ) ).SetRole( TItem::ROLE_PRIMARY );
    model.AddItem( TItem( "ok", "OK", "ok", TItem::COMPASS_NE ) );
    model.AddItem( TItem( "settings", "Settings", "settings", TItem::COMPASS_E ) );
    model.AddItem( TItem( "search", "Search", "search", TItem::COMPASS_SE ) ).SetEnabled( false, "Nothing to search" );
    model.AddItem( TItem( "delete", "Delete", "delete", TItem::COMPASS_S ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
    model.AddItem( TItem( "copy", "Copy", "copy", TItem::COMPASS_W ) );
    model.AddItem( TItem( "share", "Share", "share", TItem::COMPASS_NW ) );
}

/** N, NW, W and E: the lower half is neutral */
void
MakeSparseModel( GUI::CMenuModel& model )
{
    model.Clear();
    model.AddItem( TItem( "n", "Up", "arrow", TItem::COMPASS_N ) );
    model.AddItem( TItem( "nw", "Back", "back", TItem::COMPASS_NW ) );
    model.AddItem( TItem( "w", "Minus", "minus", TItem::COMPASS_W ) );
    model.AddItem( TItem( "e", "Plus", "plus", TItem::COMPASS_E ) );
}


/** Eight items with labels longer than a label is wide, and one that does not fit even on two wider lines */
void
MakeLongLabelModel( GUI::CMenuModel& model )
{
    model.Clear();
    model.SetSubject( "Association of the Long Names (Alpha, Test Article)" );
    model.SetSubjectDetail( "turn 12" );
    model.AddItem( TItem( "n", "Maintenance Schedules", "info", TItem::COMPASS_N ) );
    model.AddItem( TItem( "ne", "Survey Mission", "ok", TItem::COMPASS_NE ) );
    model.AddItem( TItem( "e", "Select Destination", "settings", TItem::COMPASS_E ) );
    model.AddItem( TItem( "se", "Unload All Cargo Items", "search", TItem::COMPASS_SE ) ).SetEnabled( false, "The carrier holds no cargo items that could be unloaded onto the platform below" );
    model.AddItem( TItem( "s", "Upgrade Structure", "delete", TItem::COMPASS_S ) );
    model.AddItem( TItem( "sw", "Change Component", "copy", TItem::COMPASS_SW ) );
    model.AddItem( TItem( "w", "Carrier Information", "share", TItem::COMPASS_W ) );
    model.AddItem( TItem( "nw", "Antidisestablishmentarianism Supercalifragilisticexpialidocious Pneumonoultramicroscopic", "more", TItem::COMPASS_NW ) );
}

/** The rectangle grown by the plate the menu draws around a label */
GUI::CRect
LabelPlate( const GUI::CRect& rect )
{
    return GUI::CRect( rect.left - 4, rect.top - 2, rect.width + 8, rect.height + 4 );
}

/** The point of the rectangle nearest to a point */
Float32
DistanceToRect( const GUI::CRect& rect, Float32 x, Float32 y )
{
    const Float32 nx = x < (Float32) rect.left ? (Float32) rect.left : ( x > (Float32) rect.Right() ? (Float32) rect.Right() : x );
    const Float32 ny = y < (Float32) rect.top ? (Float32) rect.top : ( y > (Float32) rect.Bottom() ? (Float32) rect.Bottom() : y );
    return (Float32) sqrt( ( nx - x ) * ( nx - x ) + ( ny - y ) * ( ny - y ) );
}

/**
 *  Checks the labels and the hub texts of an open menu: every label whole on one or two lines within its rectangle unless it was shortened,
 *  inside the context, apart from the other labels and off the ring; the hub lines inside the circle of the hub texts. Returns the number of
 *  shortened labels, or -1 for a failed check
 */
Int32
CheckMenuTexts( GUI::CGUIContext& context, TMenu& menu )
{
    const GUI::CRadialLayout& layout = menu.GetLayout();
    const GUI::CMenuModel& model = menu.GetModel();
    const Int32 width = (Int32) context.GetLogicalWidth();
    const Int32 height = (Int32) context.GetLogicalHeight();
    const GUI::CRadialLayout::TPoint hub = layout.GetHubCentre();
    Int32 shortened = 0;
    for ( UInt32 i=0; i<model.GetItemCount(); ++i )
    {
        if ( !layout.IsItemPlaced( i ) )
            continue;
        TString font, first, second;
        const bool cut = menu.GetLabelFit( i, font, first, second );
        const GUI::CRect rect = layout.GetLabelRect( i );
        if ( cut )
            ++shortened;
        else
        if ( ( second.IsNULLOrEmpty() ? first : first + " " + second ) != model.GetItem( i ).GetLabel() )
            return -1;
        Int32 w1 = 0, w2 = 0, h = 0;
        context.MeasureText( font, first, 0, w1, h );
        context.MeasureText( font, second, 0, w2, h );
        if ( w1 > rect.width + 1 || w2 > rect.width + 1 )
            return -1;
        const GUI::CRect plate = LabelPlate( rect );
        if ( plate.left < 0 || plate.top < 0 || plate.Right() > width || plate.Bottom() > height )
            return -1;
        for ( UInt32 j=0; j<model.GetItemCount(); ++j )
        {
            if ( j == i || !layout.IsItemPlaced( j ) )
                continue;
            if ( LabelPlate( layout.GetLabelRect( j ) ).Intersects( plate ) )
                return -1;
            if ( GUI::RADIALSTYLE_WEDGE != layout.GetStyle() && layout.GetItemRect( j ).Intersects( rect ) )
                return -1;
        }
        if ( GUI::RADIALSTYLE_WEDGE == layout.GetStyle() && DistanceToRect( rect, hub.x, hub.y ) < layout.GetWedgeOuter() )
            return -1;
        if ( GUI::RADIALSTYLE_WEDGE != layout.GetStyle() && DistanceToRect( rect, hub.x, hub.y ) < layout.GetHubRadius() )
            return -1;
    }

    // the hub lines as they are drawn: centred on the hub, each within the circle at its height (the leading of a line may reach out)
    const Float32 radius = layout.GetHubRadius() * TMenu::HubTextRadius + 1.0f;
    Int32 total = 0;
    for ( UInt32 l=0; l<menu.GetHubLineCount(); ++l )
        total += context.GetLineHeight( menu.GetHubLineFont( l ) );
    Float32 top = -0.5f * (Float32) total;
    for ( UInt32 l=0; l<menu.GetHubLineCount(); ++l )
    {
        const Int32 lineHeight = context.GetLineHeight( menu.GetHubLineFont( l ) );
        Int32 w = 0, h = 0;
        context.MeasureText( menu.GetHubLineFont( l ), menu.GetHubLine( l ), 0, w, h );
        const Float32 inset = 0.2f * (Float32) lineHeight;
        const Float32 a = (Float32) fabs( top + inset );
        const Float32 b = (Float32) fabs( top + (Float32) lineHeight - inset );
        const Float32 d = a > b ? a : b;
        const Float32 halfWidth = 0.5f * (Float32) w;
        if ( d * d + halfWidth * halfWidth > radius * radius )
            return -1;
        top += (Float32) lineHeight;
    }
    return shortened;
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiRadialMenuTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.RadialMenu" );

    GUCEF_TESTFW_TESTCASE( "Radial menu: the widget type is registered with its properties and the drivers that draw draw surfaces report RadialMenu and ListMenu" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            ASSERT_TRUE( scene.menu->IsRegisteredAs( "DrawSurface" ) );
            ASSERT_TRUE( "Tile" == scene.menu->GetProperty( "RadialStyle" ) );
            ASSERT_TRUE( "Auto" == scene.menu->GetProperty( "SizeClass" ) );
            ASSERT_TRUE( "FocusOnly" == scene.menu->GetProperty( "ConsequentialDirectPaths" ) );
            ASSERT_TRUE( "0.6" == scene.menu->GetProperty( "HoldSeconds" ) );
            ASSERT_TRUE( scene.context->GetDriver()->HasCapability( "RadialMenu" ) );
            ASSERT_TRUE( scene.context->GetDriver()->HasCapability( "ListMenu" ) );
            GUCEF::set< TString > capabilities;
            TMenu::GetCapabilities( capabilities );
            ASSERT_TRUE( 1 == capabilities.size() && capabilities.end() != capabilities.find( "RadialMenu" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a click in a sector and on a label runs its item, closed before activated; a click in a neutral zone does nothing; the hub, outside and a secondary click close" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeSparseModel( model );
            scene.menu->SetModel( model );
            Int32 x = 0, y = 0;

            // in the sector of E at 120 degrees (taken over from the empty SE), not on its body
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( scene.menu->IsOpen() && scene.menu == scene.context->GetPopup() );
            ASSERT_TRUE( log.Has( "opened" ) );
            scene.menu->AdvanceTime( 500 );
            scene.At( 120.0f, 110.0f, x, y );
            scene.Click( x, y );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Activated( "e", GUI::MENUACTIVATION_CLICK ) ) );
            ASSERT_TRUE( log.Find( Closed( GUI::MENUCLOSE_RUN ) ) >= 0 && log.Find( Closed( GUI::MENUCLOSE_RUN ) ) < log.Find( Activated( "e", GUI::MENUACTIVATION_CLICK ) ) );
            ASSERT_TRUE( GUCEF_NULL == scene.context->GetPopup() );

            // on the label text of N
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.CentreOf( scene.menu->GetLayout().GetLabelRect( 0 ), x, y );
            ASSERT_TRUE( 0 == scene.menu->HitTest( x, y ) );
            scene.Click( x, y );
            ASSERT_TRUE( log.Has( Activated( "n", GUI::MENUACTIVATION_CLICK ) ) );

            // neutral: straight below the hub
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.At( 180.0f, 110.0f, x, y );
            ASSERT_TRUE( -2 == scene.menu->HitTest( x, y ) );
            scene.Click( x, y );
            ASSERT_TRUE( scene.menu->IsOpen() );
            ASSERT_TRUE( 0 == log.Count( "activated" ) && 0 == log.Count( "closed" ) );

            // the hub closes
            scene.Click( 320, 240 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_HUB ) ) );

            // outside closes
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.Click( 5, 5 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_OUTSIDE ) ) );

            // a secondary click closes for a mouse
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.At( 90.0f, 110.0f, x, y );
            scene.Click( x, y, GUI::MOUSEBUTTON_RIGHT );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_SECONDARYCLICK ) ) );

            // not for a finger: a long press that a platform reports as a secondary button does nothing
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.At( 90.0f, 140.0f, x, y );
            scene.menu->HandlePointer( GUI::MENUPOINTER_DOWN, GUI::MENUINPUTDEVICE_TOUCH, 3, x, y, GUI::MOUSEBUTTON_RIGHT );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_TOUCH, 3, x, y, GUI::MOUSEBUTTON_RIGHT );
            ASSERT_TRUE( scene.menu->IsOpen() );
            scene.menu->Close();
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_HOST ) ) );

            // HubClick Nothing: the hub keeps the ring open
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_MOUSE );
            scene.menu->SetProperty( "HubClick", "Nothing" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.Click( 320, 240 );
            ASSERT_TRUE( scene.menu->IsOpen() );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a mouse-opened ring shows no focus until the pointer is on an item and none again in the hub; a keyboard-opened ring has the opening focus" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( -1 == scene.menu->GetFocusedIndex() );
            scene.context->InjectMouseMove( 322, 238 );
            ASSERT_TRUE( -1 == scene.menu->GetFocusedIndex() );
            TString hint;
            bool warning = true;
            scene.menu->GetHubHint( hint, warning );
            // the primary with its key and the double click for mouse users
            ASSERT_TRUE( 0 == hint.HasSubstr( "Primary: Info", 0, true, false ) && hint.HasSubstr( "double-click" ) > 0 && !warning );
            Int32 x = 0, y = 0;
            scene.ItemCentre( 2, x, y );
            scene.context->InjectMouseMove( x, y );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() );
            scene.context->InjectMouseMove( 321, 241 );
            ASSERT_TRUE( -1 == scene.menu->GetFocusedIndex() );
            scene.menu->Close();

            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            model.SetOpeningFocusId( "copy" );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowForRect( GUI::CRect( 300, 220, 40, 40 ), GUI::MENUOPENTRIGGER_GAMEPAD ) );
            ASSERT_TRUE( 5 == scene.menu->GetFocusedIndex() );
            ASSERT_FALSE( scene.menu->GetLayout().HasTether() );
            scene.menu->Close();
            // a focused widget at the edge: the ring moves and the tether points to it
            ASSERT_TRUE( scene.menu->ShowForRect( GUI::CRect( 600, 440, 30, 30 ), GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( scene.menu->GetLayout().IsMoved() && scene.menu->GetLayout().HasTether() );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: slot keys run their item, a slot key on a consequential item only focuses it and Enter runs it; arrows are directional, Tab cycles, Escape closes" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );

            // D is the key of E
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( "D" == scene.menu->GetKeyBadge( 2 ) );
            scene.Key( INPUT::KEYCODE_D );
            ASSERT_TRUE( log.Has( Activated( "settings", GUI::MENUACTIVATION_SLOT ) ) );

            // the numpad: 2 is south, a consequential item: focus only, the hint says how to confirm
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            scene.Key( INPUT::KEYCODE_NUMPAD2 );
            ASSERT_TRUE( scene.menu->IsOpen() && 4 == scene.menu->GetFocusedIndex() );
            ASSERT_TRUE( 0 == log.Count( "activated" ) );
            TString hint;
            bool warning = false;
            scene.menu->GetHubHint( hint, warning );
            ASSERT_TRUE( "Enter or click" == hint && warning );
            scene.Key( INPUT::KEYCODE_RETURN );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_KEY ) ) );

            // arrows: up is N, right is E, down is S; Tab clockwise to the next item, Shift+Tab back
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            scene.Key( INPUT::KEYCODE_RIGHT );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_DOWN );
            ASSERT_TRUE( 4 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_LEFT );
            ASSERT_TRUE( 5 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_UP );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_TAB );
            ASSERT_TRUE( 1 == scene.menu->GetFocusedIndex() );
            scene.menu->HandleNavigation( GUI::NAVIGATION_PREVIOUS, GUI::MENUINPUTDEVICE_KEYBOARD );
            scene.menu->HandleNavigation( GUI::NAVIGATION_PREVIOUS, GUI::MENUINPUTDEVICE_KEYBOARD );
            // back to N, then NW
            ASSERT_TRUE( 6 == scene.menu->GetFocusedIndex() );
            scene.Key( INPUT::KEYCODE_ESCAPE );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) );

            // a remapped slot key: the badge follows the binding
            scene.menu->GetSlotKeys().Unbind( "ui.slot.e" );
            scene.menu->GetSlotKeys().Bind( "ui.slot.e", INPUT::KEYCODE_L, 0 );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( "L" == scene.menu->GetKeyBadge( 2 ) );
            log.Clear();
            scene.Key( INPUT::KEYCODE_L );
            ASSERT_TRUE( log.Has( Activated( "settings", GUI::MENUACTIVATION_SLOT ) ) );

            // ConsequentialDirectPaths Run: the slot key runs a consequential item
            scene.menu->SetProperty( "ConsequentialDirectPaths", "Run" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            log.Clear();
            scene.Key( INPUT::KEYCODE_X );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_SLOT ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a menu opened on the press runs the item in the direction of the release beyond the hub radius, also on a moved ring; never a consequential item; a pause opens a sub-menu" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            GUI::CMenuModel subMenu;
            subMenu.AddItem( TItem( "plus", "Plus", "plus", TItem::COMPASS_N ) );
            subMenu.AddItem( TItem( "minus", "Minus", "minus", TItem::COMPASS_S ) );
            model.FindItem( "share" )->SetSubMenu( &subMenu );
            scene.menu->SetModel( model );

            // a release within the hub radius of the press point keeps the ring open as a clicked ring
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_PRESSED ) );
            scene.menu->HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, 330, 240, GUI::MOUSEBUTTON_NONE );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 330, 240, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( scene.menu->IsOpen() && 0 == log.Count( "activated" ) );
            scene.menu->Close();

            // a flick to the right: the drag focuses, the release runs
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_PRESSED ) );
            scene.menu->HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, 420, 245, GUI::MOUSEBUTTON_NONE );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 420, 245, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( log.Has( Activated( "settings", GUI::MENUACTIVATION_FLICK ) ) );

            // a moved ring (opened at the right edge): the flick is measured from the press point
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 635, 240, GUI::MENUOPENTRIGGER_PRESSED ) );
            ASSERT_TRUE( scene.menu->GetLayout().IsMoved() );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 535, 240, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( log.Has( Activated( "copy", GUI::MENUACTIVATION_FLICK ) ) );

            // a flick to a consequential item focuses it
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 200, GUI::MENUOPENTRIGGER_PRESSED ) );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 320, 300, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( scene.menu->IsOpen() && 4 == scene.menu->GetFocusedIndex() && 0 == log.Count( "activated" ) );
            scene.menu->Close();

            // a pause on an item with a sub-menu opens it, the drag goes on from there
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_PRESSED ) );
            scene.menu->HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, 240, 160, GUI::MOUSEBUTTON_NONE );
            ASSERT_TRUE( 6 == scene.menu->GetFocusedIndex() );
            scene.menu->AdvanceTime( 100 );
            ASSERT_TRUE( 7 == scene.menu->GetModel().GetItemCount() );
            scene.menu->AdvanceTime( 250 );
            ASSERT_TRUE( 2 == scene.menu->GetModel().GetItemCount() );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 240, 260, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( log.Has( Activated( "minus", GUI::MENUACTIVATION_FLICK ) ) );

            // opened on the release: no flick
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.menu->HandlePointer( GUI::MENUPOINTER_DOWN, GUI::MENUINPUTDEVICE_MOUSE, 0, 320, 240, GUI::MOUSEBUTTON_LEFT );
            scene.menu->HandlePointer( GUI::MENUPOINTER_MOVE, GUI::MENUINPUTDEVICE_MOUSE, 0, 440, 240, GUI::MOUSEBUTTON_NONE );
            scene.menu->HandlePointer( GUI::MENUPOINTER_UP, GUI::MENUINPUTDEVICE_MOUSE, 0, 440, 240, GUI::MOUSEBUTTON_LEFT );
            ASSERT_TRUE( scene.menu->IsOpen() && 0 == log.Count( "activated" ) );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a second press at the opening point runs the primary item, also on a moved ring, within 400 ms" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 5, 470, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( scene.menu->GetLayout().IsMoved() );
            scene.menu->AdvanceTime( 200 );
            scene.Click( 7, 468 );
            ASSERT_TRUE( log.Has( Activated( "info", GUI::MENUACTIVATION_DOUBLEACTIVATION ) ) );

            // too late: the press is an ordinary press there
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 450 );
            scene.Click( 320, 240 );
            ASSERT_TRUE( 0 == log.Count( "activated" ) && log.Has( Closed( GUI::MENUCLOSE_HUB ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: gamepad stick samples, D-pad and bumpers move the focus; accept runs; a consequential item runs after a hold, a short press cancels, press twice works; hold-release mode" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            scene.menu->SetAcceptGlyph( "A" );

            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            ASSERT_TRUE( GUI::MENUSIZECLASS_GAMEPAD == scene.menu->GetSizeClass() );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            ASSERT_FALSE( scene.menu->AreKeyHintsShown() );
            // the stick to the east, a release that springs back keeps it
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.9f, 0.0f ) );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.2f, 0.0f, true ) );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( -0.5f, 0.0f, true ) );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( -0.5f, 0.0f ) );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.0f, 0.0f ) );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() );
            // D-pad down, bumper next
            scene.menu->HandleNavigation( GUI::NAVIGATION_DOWN, GUI::MENUINPUTDEVICE_GAMEPAD );
            ASSERT_TRUE( 4 == scene.menu->GetFocusedIndex() );
            scene.menu->HandleNavigation( GUI::NAVIGATION_NEXT, GUI::MENUINPUTDEVICE_GAMEPAD );
            ASSERT_TRUE( 5 == scene.menu->GetFocusedIndex() );
            // the prompt bar: select, close, cycle
            GUCEF::vector< TString > actions, labels;
            scene.menu->GetPromptActions( actions, labels );
            ASSERT_TRUE( actions.size() >= 2 && "ui.accept" == actions[ 0 ] && "Select" == labels[ 0 ] );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            ASSERT_TRUE( log.Has( Activated( "copy", GUI::MENUACTIVATION_ACCEPT ) ) );

            // hold: the hint, then a short press cancels and a full hold runs
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->HandleNavigation( GUI::NAVIGATION_DOWN, GUI::MENUINPUTDEVICE_GAMEPAD );
            TString hint;
            bool warning = false;
            scene.menu->GetHubHint( hint, warning );
            ASSERT_TRUE( "Hold (A)" == hint && warning );
            scene.menu->GetPromptActions( actions, labels );
            ASSERT_TRUE( 0 == labels[ 0 ].HasSubstr( "Hold to confirm (0.6", 0, true, false ) );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            ASSERT_TRUE( log.Has( "hold.start:delete" ) );
            scene.menu->AdvanceTime( 300 );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            ASSERT_TRUE( scene.menu->IsOpen() && log.Has( "hold.cancel" ) && 0 == log.Count( "activated" ) );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->AdvanceTime( 300 );
            ASSERT_TRUE( scene.menu->IsOpen() );
            scene.menu->AdvanceTime( 320 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( "hold.complete:delete" ) && log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );
            ASSERT_TRUE( log.Has( "haptic:" + CORE::Int32ToString( GUI::MENUHAPTIC_PULSE ) ) );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );

            // press twice, the preference of the user
            log.Clear();
            scene.menu->SetProperty( "ConsequentialConfirm", "PressTwice" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->HandleNavigation( GUI::NAVIGATION_DOWN, GUI::MENUINPUTDEVICE_GAMEPAD );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->GetHubHint( hint, warning );
            ASSERT_TRUE( scene.menu->IsOpen() && "Press again" == hint );
            scene.menu->AdvanceTime( 200 );
            scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_PRESSTWICE ) ) );
            scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            scene.menu->SetProperty( "ConsequentialConfirm", "Hold" );

            // hold-release: the release of the opening button runs the focused item, a consequential one is only focused
            log.Clear();
            scene.menu->SetProperty( "GamepadSelect", "HoldRelease" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.6f, -0.6f ) );
            ASSERT_TRUE( 1 == scene.menu->GetFocusedIndex() );
            scene.menu->EndOpeningPress();
            ASSERT_TRUE( log.Has( Activated( "ok", GUI::MENUACTIVATION_HOLDRELEASE ) ) );
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.0f, 0.9f ) );
            scene.menu->EndOpeningPress();
            ASSERT_TRUE( scene.menu->IsOpen() && 4 == scene.menu->GetFocusedIndex() && 0 == log.Count( "activated" ) );
            scene.menu->Close();
            // a release with the stick at rest cancels
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            scene.menu->EndOpeningPress();
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: touch by finger id: a tap runs on release, sliding off cancels, a second finger is ignored, a finger outside closes, hold and tap twice confirm" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            scene.menu->SetProperty( "CloseItem", "TouchOnly" );
            Int32 x = 0, y = 0, x2 = 0, y2 = 0;

            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == scene.menu->GetSizeClass() );
            // the close item takes the empty SW
            ASSERT_TRUE( 8 == scene.menu->GetModel().GetItemCount() && "close" == scene.menu->GetModel().GetItem( 7 ).GetId() );
            scene.menu->AdvanceTime( 500 );
            scene.ItemCentre( 2, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 4, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && 2 == scene.menu->GetFocusedIndex() );
            scene.Touch( GUI::MENUPOINTER_UP, 4, x, y );
            ASSERT_TRUE( log.Has( Activated( "settings", GUI::MENUACTIVATION_TAP ) ) );

            // slide off: no run
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            ASSERT_TRUE( 7 == scene.menu->GetModel().GetItemCount() - 1 );
            scene.ItemCentre( 2, x, y );
            scene.ItemCentre( 0, x2, y2 );
            scene.Touch( GUI::MENUPOINTER_DOWN, 4, x, y );
            scene.Touch( GUI::MENUPOINTER_MOVE, 4, x2, y2 );
            scene.Touch( GUI::MENUPOINTER_UP, 4, x2, y2 );
            ASSERT_TRUE( scene.menu->IsOpen() && 0 == log.Count( "activated" ) );

            // a second finger on another item is ignored while the first is down
            scene.Touch( GUI::MENUPOINTER_DOWN, 4, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 9, x2, y2 );
            scene.Touch( GUI::MENUPOINTER_UP, 9, x2, y2 );
            ASSERT_TRUE( 2 == scene.menu->GetFocusedIndex() && 0 == log.Count( "activated" ) );
            // a second finger outside closes
            scene.Touch( GUI::MENUPOINTER_DOWN, 9, 2, 2 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_OUTSIDE ) ) );

            // the close item closes
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.ItemCentre( 7, x, y );
            scene.Tap( 1, x, y );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( 0 == log.Count( "activated" ) && log.Has( Closed( GUI::MENUCLOSE_CANCELKEY ) ) );

            // hold a consequential item: the arc runs, completes and runs the item; a tap only focuses it
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.ItemCentre( 4, x, y );
            scene.Tap( 2, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && 4 == scene.menu->GetFocusedIndex() && log.Has( "hold.cancel" ) );
            scene.Touch( GUI::MENUPOINTER_DOWN, 2, x, y );
            scene.menu->AdvanceTime( 300 );
            TString hint;
            bool warning = false;
            scene.menu->GetHubHint( hint, warning );
            ASSERT_TRUE( "Hold" == hint && warning );
            scene.menu->AdvanceTime( 320 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_HOLD ) ) );
            scene.Touch( GUI::MENUPOINTER_UP, 2, x, y );

            // tap twice
            log.Clear();
            scene.menu->SetProperty( "ConsequentialConfirm", "PressTwice" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.Tap( 2, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() );
            scene.menu->AdvanceTime( 300 );
            scene.Tap( 2, x, y );
            ASSERT_TRUE( log.Has( Activated( "delete", GUI::MENUACTIVATION_PRESSTWICE ) ) );

            // a contact the platform cancels ends the press
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            scene.ItemCentre( 2, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 3, x, y );
            scene.Touch( GUI::MENUPOINTER_CANCEL, 3, x, y );
            scene.Touch( GUI::MENUPOINTER_UP, 3, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && 0 == log.Count( "activated" ) );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a disabled item is focusable and refused with its reason in the event, the hub and the announcement" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            Int32 x = 0, y = 0;
            scene.ItemCentre( 3, x, y );
            scene.Click( x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && 3 == scene.menu->GetFocusedIndex() );
            ASSERT_TRUE( log.Has( "refused:search:Nothing to search" ) );
            ASSERT_TRUE( log.Has( Sound( GUI::MENUSOUND_REFUSE ) ) );
            ASSERT_TRUE( log.Has( "announce:Nothing to search" ) );
            TString hint;
            bool warning = false;
            scene.menu->GetHubHint( hint, warning );
            ASSERT_TRUE( "Nothing to search" == hint && warning );
            // the refusal shakes the item for a moment, then the drawing settles
            scene.menu->AdvanceTime( 200 );
            const UInt32 revision = scene.menu->GetRevision();
            scene.menu->AdvanceTime( 16 );
            ASSERT_TRUE( revision == scene.menu->GetRevision() );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a reason that is longer than the hub is drawn on two lines of the hub, whole words, and cut only when it does not fit on two" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            const TString reason = "Not enough stores to build";
            GUI::CMenuModel model;
            MakeModel( model );
            model.AddItem( TItem( "build", "Build", "ok", TItem::COMPASS_SW ) ).SetEnabled( false, reason );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            scene.menu->AdvanceTime( 500 );
            Int32 x = 0, y = 0;
            scene.ItemCentre( 7, x, y );
            scene.Click( x, y );
            ASSERT_TRUE( 7 == scene.menu->GetFocusedIndex() );
            scene.menu->AdvanceTime( 300 );

            // the pieces of the reason that were drawn, in order
            TString drawn;
            UInt32 pieces = 0;
            bool elided = false;
            const GUI::CDrawSurface::TCommandVector& commands = scene.menu->GetCommands();
            for ( UInt32 c=0; c<(UInt32) commands.size(); ++c )
            {
                if ( GUI::CDrawSurface::COMMAND_TEXT != commands[ c ].type )
                    continue;
                if ( commands[ c ].text.HasSubstr( "..." ) >= 0 )
                    elided = true;
                if ( reason.HasSubstr( commands[ c ].text ) >= 0 && commands[ c ].text.Length() > 6 )
                {
                    ++pieces;
                    if ( !drawn.IsNULLOrEmpty() )
                        drawn += ' ';
                    drawn += commands[ c ].text;
                }
            }
            ASSERT_FALSE( elided );
            ASSERT_TRUE( 2 == pieces );
            ASSERT_TRUE( reason == drawn );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: long labels go on two lines, then smaller sizes, then wider, and are shortened only when nothing fits, with the whole label in the hub; no text is cut by the ring, another label, the hub or the context, in every style and at several sizes" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        const bool fontFile = LoadFreeTypeFontPlugin() && GUI::CGuiGlobal::Instance()->MountData();
        if ( scene.IsValid() )
        {
            // a font file has smaller sizes; the bitmap font of the scene has one size
            const char* const fontSets[ 2 ][ 3 ] = { { "Body|s=15", "Body|s=15", "Body|s=22" }, { "Test", "Test", "Test" } };
            const bool hasBody = fontFile && scene.context->RegisterFontFile( "Body", GUI::CGuiGlobal::DefaultUiFontPath );
            ASSERT_TRUE( !fontFile || hasBody );
            const char* const styles[ 3 ] = { "Tile", "Round", "Wedge" };
            const UInt32 sizes[ 3 ][ 2 ] = { { 640, 480 }, { 1280, 720 }, { 1137, 480 } };
            GUI::CMenuModel model;
            MakeLongLabelModel( model );
            scene.menu->SetProperty( "LabelMaxWidth", "100" );
            for ( UInt32 f=( hasBody ? 0 : 1 ); f<2; ++f )
            {
                scene.menu->SetProperty( "LabelFont", fontSets[ f ][ 0 ] );
                scene.menu->SetProperty( "HubFont", fontSets[ f ][ 1 ] );
                scene.menu->SetProperty( "HubLabelFont", fontSets[ f ][ 2 ] );
                for ( UInt32 st=0; st<3; ++st )
                {
                    scene.menu->SetProperty( "RadialStyle", styles[ st ] );
                    for ( UInt32 sz=0; sz<3; ++sz )
                    {
                        scene.context->SetLogicalResolution( sizes[ sz ][ 0 ], sizes[ sz ][ 1 ] );
                        const Int32 w = (Int32) sizes[ sz ][ 0 ];
                        const Int32 h = (Int32) sizes[ sz ][ 1 ];
                        const Int32 points[ 5 ][ 2 ] = { { w / 2, h / 2 }, { 4, 4 }, { w - 4, h - 4 }, { 4, h / 2 }, { w - 4, 6 } };
                        for ( UInt32 p=0; p<5; ++p )
                        {
                            scene.menu->SetModel( model );
                            ASSERT_TRUE( scene.menu->ShowAtPoint( points[ p ][ 0 ], points[ p ][ 1 ], GUI::MENUOPENTRIGGER_RELEASED ) );
                            scene.menu->AdvanceTime( 600 );
                            const Int32 shortened = CheckMenuTexts( *scene.context, *scene.menu );
                            if ( shortened < 0 )
                                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Radial menu test: text check failed for fonts " << f << ", style " << styles[ st ] << ", " << w << "x" << h << ", point " << p );
                            ASSERT_TRUE( shortened >= 0 && shortened <= 1 );

                            // only the label of words longer than any room is shortened; two lines hold the others
                            TString font, first, second;
                            ASSERT_FALSE( scene.menu->GetLabelFit( 0, font, first, second ) );
                            ASSERT_TRUE( "Maintenance" == first && "Schedules" == second );
                            ASSERT_TRUE( scene.menu->GetLabelFit( 7, font, first, second ) );

                            // the hub shows the whole long label and the whole reason of a disabled item, smaller where needed
                            ASSERT_TRUE( scene.menu->SetFocusedItem( "nw" ) );
                            scene.menu->AdvanceTime( 300 );
                            TString hubText;
                            for ( UInt32 l=0; l<scene.menu->GetHubLineCount(); ++l )
                                hubText += ( 0 == l ? "" : " " ) + scene.menu->GetHubLine( l );
                            ASSERT_TRUE( CheckMenuTexts( *scene.context, *scene.menu ) >= 0 );
                            ASSERT_TRUE( scene.menu->GetHubLineCount() > 0 && scene.menu->GetHubLineCount() <= 8 );
                            ASSERT_TRUE( hubText.HasSubstr( "Antidisestablishmentarianism" ) >= 0 || hubText.HasSubstr( "..." ) >= 0 );
                            ASSERT_TRUE( scene.menu->SetFocusedItem( "se" ) );
                            scene.menu->AdvanceTime( 300 );
                            ASSERT_TRUE( CheckMenuTexts( *scene.context, *scene.menu ) >= 0 );
                            scene.menu->Close();
                        }
                    }
                }
            }

            // the font file: the reason of the disabled item and the subject fit the hub of the pointer class without "..."
            if ( hasBody )
            {
                scene.context->SetLogicalResolution( 640, 480 );
                scene.menu->SetProperty( "LabelFont", "Body|s=15" );
                scene.menu->SetProperty( "HubFont", "Body|s=15" );
                scene.menu->SetProperty( "HubLabelFont", "Body|s=22" );
                scene.menu->SetProperty( "RadialStyle", "Wedge" );
                GUI::CMenuModel plain;
                MakeLongLabelModel( plain );
                plain.SetSubject( "Group 1 (Alpha, Quinn)" );
                scene.menu->SetModel( plain );
                ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
                scene.menu->AdvanceTime( 600 );
                TString hubText;
                for ( UInt32 l=0; l<scene.menu->GetHubLineCount(); ++l )
                    hubText += ( 0 == l ? "" : " " ) + scene.menu->GetHubLine( l );
                ASSERT_TRUE( 0 == hubText.HasSubstr( "Group 1 (Alpha, Quinn) turn 12" ) );
                scene.menu->Close();
            }
            scene.context->SetLogicalResolution( 640, 480 );
            scene.menu->SetProperty( "LabelMaxWidth", "0" );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: key badges only after keyboard or mouse input; the size class is chosen at the open and kept; touch bodies of 9 to 12 mm; a rotation lays out again and keeps the focus" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_TRUE( scene.menu->AreKeyHintsShown() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_POINTER == scene.menu->GetSizeClass() );
            scene.menu->HandleStickSample( INPUT::CInputAxisSample( 0.9f, 0.0f ) );
            ASSERT_FALSE( scene.menu->AreKeyHintsShown() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_POINTER == scene.menu->GetSizeClass() );
            scene.Key( INPUT::KEYCODE_RIGHT );
            ASSERT_TRUE( scene.menu->AreKeyHintsShown() );
            scene.menu->Close();
            scene.menu->SetProperty( "KeyHints", "Never" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            ASSERT_FALSE( scene.menu->AreKeyHintsShown() );
            scene.menu->Close();
            scene.menu->SetProperty( "KeyHints", "Auto" );

            // a phone: 160 logical pixels per inch
            scene.menu->SetPhysicalMetrics( 25.4f / 160.0f, true, 6.1f );
            scene.menu->SetOpeningInputDevice( GUI::MENUINPUTDEVICE_TOUCH );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == scene.menu->GetSizeClass() );
            ASSERT_TRUE( scene.menu->GetMetrics().GetItemBodyMillimetres() >= 9.0f - 0.01f && scene.menu->GetMetrics().GetItemBodyMillimetres() <= 12.0f + 0.01f );
            ASSERT_TRUE( scene.menu->GetMetrics().GetSizes().Get( GUI::CMenuMetrics::CSizes::SIZE_HUBSUBJECT ) >= scene.menu->GetMetrics().GetSizes().Get( GUI::CMenuMetrics::CSizes::SIZE_LABEL ) );
            scene.menu->Close();

            // a 24 inch touch monitor: 0.277 mm per logical pixel
            scene.menu->SetPhysicalMetrics( 0.277f, true, 24.0f );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( scene.menu->GetMetrics().GetItemBodyMillimetres() >= 9.0f - 0.01f && scene.menu->GetMetrics().GetItemBodyMillimetres() <= 12.0f + 0.01f );
            scene.menu->Close();

            // a rotation to portrait while open, with insets for a notch
            scene.menu->SetPhysicalMetrics( 0.0f, false, 0.0f );
            scene.menu->SetSafeAreaInsets( 0, 30, 0, 20 );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            Int32 x = 0, y = 0;
            scene.ItemCentre( 2, x, y );
            scene.Touch( GUI::MENUPOINTER_DOWN, 1, x, y );
            scene.Touch( GUI::MENUPOINTER_CANCEL, 1, x, y );
            ASSERT_TRUE( scene.menu->IsOpen() && 2 == scene.menu->GetFocusedIndex() );
            scene.context->SetLogicalResolution( 480, 640 );
            scene.menu->Relayout();
            ASSERT_TRUE( scene.menu->IsOpen() && 2 == scene.menu->GetFocusedIndex() );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == scene.menu->GetSizeClass() );
            const GUI::CRect bounds = scene.menu->GetLayout().GetBounds();
            ASSERT_TRUE( bounds.left >= 0 && bounds.Right() <= 480 && bounds.top >= 30 && bounds.Bottom() <= 620 );
            scene.menu->Close();
            // a new open in portrait chooses the portrait class with its label rule
            ASSERT_TRUE( scene.menu->ShowAtPoint( 240, 320, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCHPORTRAIT == scene.menu->GetSizeClass() );
            const GUI::CRect east = scene.menu->GetLayout().GetItemRect( 2 );
            ASSERT_TRUE( scene.menu->GetLayout().GetLabelRect( 2 ).top >= east.Bottom() );
            scene.menu->Close();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: events in order, sound cues with three variations at most one per 50 ms, haptics for gamepad and touch, announcements after 150 ms of rest" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            scene.menu->SetProperty( "OpenSound", "test.open" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            // opened, then its sound, then the announcement of the subject; the opening focus makes no sound
            ASSERT_TRUE( 0 == log.Find( "opened" ) || ( log.Find( "opened" ) >= 0 && log.Find( "opened" ) < log.Find( Sound( GUI::MENUSOUND_OPEN ) ) ) );
            ASSERT_TRUE( log.Find( Sound( GUI::MENUSOUND_OPEN ) ) < log.Find( "announce:Test article, 7 actions" ) );
            ASSERT_TRUE( 0 == log.Count( Sound( GUI::MENUSOUND_FOCUS ) ) );

            // three focus moves at once: one sound; then 50 ms apart: the variations go round
            log.Clear();
            scene.Key( INPUT::KEYCODE_TAB );
            scene.Key( INPUT::KEYCODE_TAB );
            scene.Key( INPUT::KEYCODE_TAB );
            ASSERT_TRUE( 3 == log.Count( "focus:" ) && 1 == log.Count( "sound:" ) );
            scene.menu->AdvanceTime( 50 );
            scene.Key( INPUT::KEYCODE_TAB );
            scene.menu->AdvanceTime( 50 );
            scene.Key( INPUT::KEYCODE_TAB );
            ASSERT_TRUE( log.Has( Sound( GUI::MENUSOUND_FOCUS, 0 ) ) && log.Has( Sound( GUI::MENUSOUND_FOCUS, 1 ) ) && log.Has( Sound( GUI::MENUSOUND_FOCUS, 2 ) ) );
            // keys make no haptics
            ASSERT_TRUE( 0 == log.Count( "haptic:" ) );

            // announced only when the focus rests 150 ms
            log.Clear();
            scene.menu->SetFocusedItem( "info" );
            scene.menu->AdvanceTime( 100 );
            scene.menu->SetFocusedItem( "ok" );
            scene.menu->AdvanceTime( 100 );
            ASSERT_TRUE( 0 == log.Count( "announce:" ) );
            scene.menu->AdvanceTime( 60 );
            ASSERT_TRUE( 1 == log.Count( "announce:" ) && log.Has( "announce:OK" ) );
            // a consequential and a disabled item say so
            scene.menu->SetFocusedItem( "delete" );
            scene.menu->AdvanceTime( 200 );
            // after keyboard input a consequential item needs no confirm: its label only
            ASSERT_TRUE( log.Has( "announce:Delete" ) );
            scene.menu->SetFocusedItem( "search" );
            scene.menu->AdvanceTime( 200 );
            ASSERT_TRUE( log.Has( "announce:Search, disabled, Nothing to search" ) );

            // a gamepad focus ticks
            log.Clear();
            scene.menu->HandleNavigation( GUI::NAVIGATION_UP, GUI::MENUINPUTDEVICE_GAMEPAD );
            ASSERT_TRUE( log.Has( "haptic:" + CORE::Int32ToString( GUI::MENUHAPTIC_TICK ) ) );
            // Haptics Off: none
            scene.menu->Close();
            scene.menu->SetProperty( "Haptics", "Off" );
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
            log.Clear();
            scene.menu->HandleNavigation( GUI::NAVIGATION_DOWN, GUI::MENUINPUTDEVICE_GAMEPAD );
            ASSERT_TRUE( 0 == log.Count( "haptic:" ) );

            // a run: its sound, closed, then activated; no close sound
            log.Clear();
            scene.menu->SetFocusedItem( "ok" );
            scene.menu->HandleNavigation( GUI::NAVIGATION_ACCEPT, GUI::MENUINPUTDEVICE_GAMEPAD );
            const Int32 run = log.Find( Sound( GUI::MENUSOUND_RUN ) );
            const Int32 closed = log.Find( Closed( GUI::MENUCLOSE_RUN ) );
            const Int32 activated = log.Find( Activated( "ok", GUI::MENUACTIVATION_ACCEPT ) );
            ASSERT_TRUE( run >= 0 && run < closed && closed < activated );
            ASSERT_TRUE( 0 == log.Count( Sound( GUI::MENUSOUND_CLOSE ) ) );

            // Announcements off: none
            scene.menu->SetProperty( "Announcements", "false" );
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            scene.menu->AdvanceTime( 300 );
            ASSERT_TRUE( 0 == log.Count( "announce:" ) );
            scene.menu->Close();
            ASSERT_TRUE( log.Has( Sound( GUI::MENUSOUND_CLOSE ) ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: hit testing during the opening animation uses the final layout; reduced motion draws the items in place from the first frame" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUI::CMenuModel model;
            MakeModel( model );
            scene.menu->SetModel( model );
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                scene.menu->SetProperty( "ReducedMotion", 0 == pass ? "Off" : "On" );
                ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
                scene.menu->AdvanceTime( 10 );
                // the item of E in its final place: hit test
                Int32 x = 0, y = 0;
                scene.ItemCentre( 2, x, y );
                ASSERT_TRUE( 2 == scene.menu->HitTest( x, y ) );
                // a fill or a vector drawing of the item at its final rectangle
                const GUI::CRect final = scene.menu->GetLayout().GetItemRect( 2 );
                bool inPlace = false;
                const GUI::CDrawSurface::TCommandVector& commands = scene.menu->GetCommands();
                for ( UInt32 c=0; c<(UInt32) commands.size(); ++c )
                    if ( commands[ c ].rect.left == final.left && commands[ c ].rect.top == final.top && commands[ c ].rect.width == final.width )
                        inPlace = true;
                ASSERT_TRUE( ( 1 == pass ) == inPlace );
                scene.menu->AdvanceTime( 500 );
                inPlace = false;
                for ( UInt32 c=0; c<(UInt32) scene.menu->GetCommands().size(); ++c )
                    if ( scene.menu->GetCommands()[ c ].rect.left == final.left && scene.menu->GetCommands()[ c ].rect.top == final.top )
                        inPlace = true;
                ASSERT_TRUE( inPlace );
                scene.menu->Close();
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: a sub-menu is entered and left with back; a deferred sub-menu is asked for first; a ring with no room does not open" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            CMenuEventLog log( scene.menu );
            GUI::CMenuModel model;
            MakeModel( model );
            model.FindItem( "share" )->SetSubMenuDeferred( true );
            scene.menu->SetModel( model );
            GUI::CMenuModel subMenu;
            subMenu.AddItem( TItem( "plus", "Plus", "plus", TItem::COMPASS_N ) );
            subMenu.AddItem( TItem( "minus", "Minus", "minus", TItem::COMPASS_S ) );

            // the application answers the request inside the event: here the test sets it ahead and checks the request
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            scene.Key( INPUT::KEYCODE_Q );
            ASSERT_TRUE( log.Has( "submenu:share" ) && 7 == scene.menu->GetModel().GetItemCount() );
            ASSERT_TRUE( scene.menu->SetSubMenu( "share", &subMenu ) );
            scene.Key( INPUT::KEYCODE_Q );
            ASSERT_TRUE( 2 == scene.menu->GetModel().GetItemCount() );
            ASSERT_TRUE( 0 == scene.menu->GetFocusedIndex() );
            GUCEF::vector< TString > actions, labels;
            scene.menu->GetPromptActions( actions, labels );
            ASSERT_TRUE( actions.size() >= 2 && "ui.cancel" == actions[ 1 ] && "Back" == labels[ 1 ] );
            scene.Key( INPUT::KEYCODE_ESCAPE );
            ASSERT_TRUE( scene.menu->IsOpen() && 7 == scene.menu->GetModel().GetItemCount() );
            ASSERT_TRUE( log.Has( Sound( GUI::MENUSOUND_BACK ) ) );
            scene.Key( INPUT::KEYCODE_ESCAPE );
            ASSERT_FALSE( scene.menu->IsOpen() );

            // no room
            log.Clear();
            scene.context->SetLogicalResolution( 120, 90 );
            ASSERT_FALSE( scene.menu->ShowAtPoint( 60, 45, GUI::MENUOPENTRIGGER_RELEASED ) );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_NOROOM ) ) && !log.Has( "opened" ) );
            scene.context->SetLogicalResolution( 640, 480 );

            // another popup replaces the menu
            log.Clear();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
            GUI::CWidget* other = scene.context->CreateWidget( "Panel", "Other", GUCEF_NULL );
            scene.context->ShowPopup( other, 10, 10 );
            scene.context->RenderFrame( 16 );
            ASSERT_FALSE( scene.menu->IsOpen() );
            ASSERT_TRUE( log.Has( Closed( GUI::MENUCLOSE_REPLACED ) ) );
            scene.context->ClosePopup();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial menu: allocations of a warm open, a focus sweep, a hold and a close are counted; hit tests and stick selection allocate nothing; the first open of eight items is timed" )
    try
    {
        CRadialScene scene;
        ASSERT_TRUE( scene.IsValid() );
        if ( scene.IsValid() )
        {
            GUI::CMenuModel model;
            MakeModel( model );
            model.AddItem( TItem( "more", "More", "more", TItem::COMPASS_SW ) );
            // the default skins, so the warm-up tessellates real drawings
            if ( LoadLayoutCodecs() && GUI::CGuiGlobal::Instance()->MountData() )
            {
                CORE::CDataNode theme( "Theme" );
                GUI::AddDefaultMenuSkins( theme, "gucefGUI/skins/menus" );
                ASSERT_TRUE( scene.context->SetTheme( theme ) );
            }

            // the warm-up at SetModel and the first open
            const UInt64 resolution = MT::PrecisionTimerResolution();
            UInt64 start = MT::PrecisionTickCount();
            scene.menu->SetModel( model );
            const UInt64 warmUpUs = ( MT::PrecisionTickCount() - start ) * 1000000 / resolution;
            start = MT::PrecisionTickCount();
            ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_KEY ) );
            const UInt64 openUs = ( MT::PrecisionTickCount() - start ) * 1000000 / resolution;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Radial menu test: the warm-up of eight items took " << warmUpUs << " us, the first open " << openUs << " us" );
            // a generous bound for a debug build on the software reference renderer
            ASSERT_TRUE( openUs < 250000 );
            scene.menu->AdvanceTime( 600 );
            scene.menu->Close();

            if ( GuiAllocationCounter::IsAvailable() )
            {
                // warm: one open and close before counting
                ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD ) );
                scene.menu->AdvanceTime( 600 );
                for ( UInt32 i=0; i<8; ++i )
                {
                    scene.menu->HandleNavigation( GUI::NAVIGATION_NEXT, GUI::MENUINPUTDEVICE_GAMEPAD );
                    scene.menu->AdvanceTime( 60 );
                }
                scene.menu->Close();

                GuiAllocationCounter::StartCounting();
                scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_GAMEPAD );
                scene.menu->AdvanceTime( 600 );
                const UInt32 openAllocations = GuiAllocationCounter::StopCounting();

                GuiAllocationCounter::StartCounting();
                for ( UInt32 i=0; i<8; ++i )
                {
                    scene.menu->HandleNavigation( GUI::NAVIGATION_NEXT, GUI::MENUINPUTDEVICE_GAMEPAD );
                    scene.menu->AdvanceTime( 60 );
                }
                const UInt32 sweepAllocations = GuiAllocationCounter::StopCounting();

                scene.menu->SetFocusedItem( "delete" );
                scene.menu->AdvanceTime( 200 );
                GuiAllocationCounter::StartCounting();
                scene.menu->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
                scene.menu->AdvanceTime( 200 );
                scene.menu->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
                const UInt32 holdAllocations = GuiAllocationCounter::StopCounting();

                GuiAllocationCounter::StartCounting();
                scene.menu->Close();
                const UInt32 closeAllocations = GuiAllocationCounter::StopCounting();

                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Radial menu test: allocations of a warm open " << openAllocations << ", a sweep of eight focus changes " << sweepAllocations
                           << ", a hold " << holdAllocations << ", a close " << closeAllocations );

                // the selection itself allocates nothing
                ASSERT_TRUE( scene.menu->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED ) );
                scene.menu->AdvanceTime( 600 );
                GuiAllocationCounter::StartCounting();
                Int32 hits = 0;
                for ( Int32 a=0; a<360; a+=5 )
                {
                    Int32 x = 0, y = 0;
                    scene.At( (Float32) a, 110.0f, x, y );
                    hits += scene.menu->HitTest( x, y ) >= 0 ? 1 : 0;
                    hits += scene.menu->SelectByVector( (Float32) x - 320.0f, (Float32) y - 240.0f ) >= 0 ? 1 : 0;
                }
                const UInt32 selectionAllocations = GuiAllocationCounter::StopCounting();
                ASSERT_TRUE( 0 == selectionAllocations );
                ASSERT_TRUE( hits > 100 );
                scene.menu->Close();
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
