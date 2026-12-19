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

#ifndef GUCEF_GUI_CMENUMODEL_H
#include "gucefGUI_CMenuModel.h"
#define GUCEF_GUI_CMENUMODEL_H
#endif /* GUCEF_GUI_CMENUMODEL_H ? */

#ifndef GUCEF_GUI_CMENUMETRICS_H
#include "gucefGUI_CMenuMetrics.h"
#define GUCEF_GUI_CMENUMETRICS_H
#endif /* GUCEF_GUI_CMENUMETRICS_H ? */

#ifndef GUCEF_GUI_CMENUHOLDTRACKER_H
#include "gucefGUI_CMenuHoldTracker.h"
#define GUCEF_GUI_CMENUHOLDTRACKER_H
#endif /* GUCEF_GUI_CMENUHOLDTRACKER_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestAllocationCounter.h"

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

typedef GUI::CMenuItem TItem;
typedef GUI::CMenuMetrics::CSizes TSizes;

bool
Near( Float32 a, Float32 b, Float32 tolerance = 0.01f )
{
    return fabs( a - b ) <= tolerance;
}

/** A ring of eight items on the compass directions, the first one primary */
void
MakeCompassModel( GUI::CMenuModel& model )
{
    static const char* const ids[ 8 ] = { "info", "ok", "settings", "plus", "search", "minus", "copy", "share" };
    model.Clear();
    model.SetSubject( "Test article" );
    for ( UInt32 i=0; i<8; ++i )
    {
        TItem& item = model.AddItem( TItem( ids[ i ], ids[ i ], ids[ i ], (TItem::ECompassDirection) ( TItem::COMPASS_N + i ) ) );
        if ( 0 == i )
            item.SetRole( TItem::ROLE_PRIMARY );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiMenuModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.MenuModel" );

    GUCEF_TESTFW_TESTCASE( "Menu model: validation finds two items on one direction, more than eight items with directions and two primary items" )
    try
    {
        GUI::CMenuModel model;
        CORE::CString problem;
        MakeCompassModel( model );
        ASSERT_TRUE( model.Validate( problem ) && problem.IsNULLOrEmpty() );

        // two on north
        GUI::CMenuModel twice;
        twice.AddItem( TItem( "a", "A", CORE::CString::Empty, TItem::COMPASS_N ) );
        twice.AddItem( TItem( "b", "B", CORE::CString::Empty, TItem::COMPASS_N ) );
        ASSERT_FALSE( twice.Validate( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "same direction" ) >= 0 );

        // nine in a compass ring: the ninth has no direction of its own
        MakeCompassModel( model );
        model.AddItem( TItem( "extra", "Extra" ) );
        ASSERT_FALSE( model.Validate( problem ) );

        // nine without directions is an even ring and valid
        GUI::CMenuModel even;
        for ( UInt32 i=0; i<9; ++i )
            even.AddItem( TItem( CORE::ToString( i ), CORE::ToString( i ) ) );
        ASSERT_TRUE( even.Validate( problem ) );

        // two primaries
        GUI::CMenuModel primaries;
        primaries.AddItem( TItem( "a", "A" ) ).SetRole( TItem::ROLE_PRIMARY );
        primaries.AddItem( TItem( "b", "B" ) ).SetRole( TItem::ROLE_PRIMARY );
        ASSERT_FALSE( primaries.Validate( problem ) );
        ASSERT_TRUE( problem.HasSubstr( "primary" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu model: a primary item cannot ask for a confirmation and an item that asks for one cannot become primary" )
    try
    {
        TItem primary( "ok", "OK" );
        ASSERT_TRUE( primary.SetRole( TItem::ROLE_PRIMARY ) );
        ASSERT_FALSE( primary.SetConfirmMode( TItem::CONFIRM_HOLD ) );
        ASSERT_FALSE( primary.SetConfirmMode( TItem::CONFIRM_PRESS_TWICE ) );
        ASSERT_TRUE( TItem::CONFIRM_BY_ROLE == primary.GetConfirmMode() );
        ASSERT_FALSE( primary.IsConsequential() );

        TItem held( "delete", "Delete" );
        ASSERT_TRUE( held.SetConfirmMode( TItem::CONFIRM_HOLD ) );
        ASSERT_FALSE( held.SetRole( TItem::ROLE_PRIMARY ) );
        ASSERT_TRUE( TItem::ROLE_NORMAL == held.GetRole() );
        ASSERT_TRUE( held.IsConsequential() );

        TItem consequential( "delete", "Delete" );
        ASSERT_TRUE( consequential.SetRole( TItem::ROLE_CONSEQUENTIAL ) );
        ASSERT_TRUE( consequential.IsConsequential() );
        ASSERT_TRUE( consequential.SetConfirmMode( TItem::CONFIRM_PRESS_TWICE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu model: the opening focus is the named item, else the primary, else the first enabled item clockwise from north, never a consequential or disabled one" )
    try
    {
        GUI::CMenuModel model;
        MakeCompassModel( model );
        ASSERT_TRUE( 0 == model.GetOpeningFocusIndex() );
        model.SetOpeningFocusId( "plus" );
        ASSERT_TRUE( 3 == model.GetOpeningFocusIndex() );

        // a consequential item named as the opening focus is passed over for the primary
        model.FindItem( "plus" )->SetRole( TItem::ROLE_CONSEQUENTIAL );
        ASSERT_TRUE( 0 == model.GetOpeningFocusIndex() );

        // without a primary: clockwise from north, skipping disabled and consequential items
        GUI::CMenuModel ring;
        ring.AddItem( TItem( "w", "W", CORE::CString::Empty, TItem::COMPASS_W ) );
        ring.AddItem( TItem( "n", "N", CORE::CString::Empty, TItem::COMPASS_N ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
        ring.AddItem( TItem( "e", "E", CORE::CString::Empty, TItem::COMPASS_E ) ).SetEnabled( false, "Not now" );
        ring.AddItem( TItem( "s", "S", CORE::CString::Empty, TItem::COMPASS_S ) );
        ASSERT_TRUE( 3 == ring.GetOpeningFocusIndex() );

        // nothing that can have the focus
        GUI::CMenuModel none;
        none.AddItem( TItem( "x", "X" ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
        ASSERT_TRUE( -1 == none.GetOpeningFocusIndex() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu model: the list order is the primary, then the compass key rows (NW N NE, W E, SW S SE), then the items without a direction in model order" )
    try
    {
        GUI::CMenuModel model;
        model.AddItem( TItem( "free1", "Free 1" ) );
        model.AddItem( TItem( "s", "S", CORE::CString::Empty, TItem::COMPASS_S ) );
        model.AddItem( TItem( "ne", "NE", CORE::CString::Empty, TItem::COMPASS_NE ) );
        model.AddItem( TItem( "w", "W", CORE::CString::Empty, TItem::COMPASS_W ) ).SetRole( TItem::ROLE_PRIMARY );
        model.AddItem( TItem( "nw", "NW", CORE::CString::Empty, TItem::COMPASS_NW ) );
        model.AddItem( TItem( "free2", "Free 2" ) );
        GUI::CMenuModel::TIndexVector order;
        model.GetListOrder( order );
        static const char* const expected[ 6 ] = { "w", "nw", "ne", "s", "free1", "free2" };
        ASSERT_TRUE( 6 == order.size() );
        for ( UInt32 i=0; i<6 && i<order.size(); ++i )
            ASSERT_TRUE( model.GetItem( order[ i ] ).GetId() == expected[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu model: context menu items convert with their text, shortcut, enabled state and separators; every change raises the revision" )
    try
    {
        GUI::TContextMenuItemVector items;
        items.push_back( GUI::CContextMenuItem( "open", "Open", "Ctrl+O" ) );
        GUI::CContextMenuItem separator;
        separator.separator = true;
        items.push_back( separator );
        items.push_back( GUI::CContextMenuItem( "delete", "Delete", CORE::CString::Empty, false ) );
        GUI::CMenuModel model;
        const UInt32 revision = model.GetRevision();
        model.FromContextMenuItems( items );
        ASSERT_TRUE( 2 == model.GetItemCount() );
        ASSERT_TRUE( "Open" == model.GetItem( 0 ).GetLabel() && "Ctrl+O" == model.GetItem( 0 ).GetShortcutText() );
        ASSERT_FALSE( model.GetItem( 0 ).HasSeparatorBefore() );
        ASSERT_TRUE( model.GetItem( 1 ).HasSeparatorBefore() && !model.GetItem( 1 ).IsEnabled() );
        ASSERT_TRUE( model.GetRevision() > revision );

        UInt32 before = model.GetRevision();
        ASSERT_TRUE( model.RemoveItem( 0 ) );
        ASSERT_TRUE( 1 == model.GetItemCount() && "delete" == model.GetItem( 0 ).GetId() );
        ASSERT_TRUE( model.GetRevision() > before );
        ASSERT_FALSE( model.RemoveItem( 5 ) );
        before = model.GetRevision();
        model.SetSubject( "Subject" );
        model.SetOpeningFocusId( "delete" );
        ASSERT_TRUE( model.GetRevision() >= before + 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu model: copying a model into one of the same size allocates nothing" )
    try
    {
        if ( !GuiAllocationCounter::IsAvailable() )
            GUCEF_TESTFW_SKIP( "the allocation counter is not available in this build" );
        GuiAllocationCounter::StartCounting();
        GuiAllocationCounter::AllocateProbe();
        ASSERT_TRUE( 1 <= GuiAllocationCounter::StopCounting() );

        GUI::CMenuModel source;
        GUI::CMenuModel target;
        MakeCompassModel( source );
        MakeCompassModel( target );
        target = source;
        GuiAllocationCounter::StartCounting();
        target = source;
        const UInt32 allocations = GuiAllocationCounter::StopCounting();
        ASSERT_TRUE( 0 == allocations );
        ASSERT_TRUE( 8 == target.GetItemCount() && "ok" == target.GetItem( 1 ).GetId() );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu item: the compass directions have names and angles, clockwise from north" )
    try
    {
        ASSERT_TRUE( TItem::COMPASS_SE == TItem::ParseDirection( "SE" ) );
        ASSERT_TRUE( TItem::COMPASS_NW == TItem::ParseDirection( TItem::GetDirectionName( TItem::COMPASS_NW ) ) );
        ASSERT_TRUE( TItem::COMPASS_AUTO == TItem::ParseDirection( "sideways" ) );
        ASSERT_TRUE( Near( 0.0f, TItem::GetDirectionAngle( TItem::COMPASS_N ) ) );
        ASSERT_TRUE( Near( 1.5707963f, TItem::GetDirectionAngle( TItem::COMPASS_E ) ) );
        ASSERT_TRUE( Near( 3.1415926f, TItem::GetDirectionAngle( TItem::COMPASS_S ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu metrics: the size class follows the device and the orientation; an explicit class is kept; a handheld screen gets the gamepad class for a mouse" )
    try
    {
        GUI::CMenuMetrics metrics;
        const GUI::CRect landscape( 0, 0, 1280, 720 );
        const GUI::CRect portrait( 0, 0, 720, 1280 );
        ASSERT_TRUE( GUI::MENUSIZECLASS_POINTER == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_MOUSE, landscape ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_POINTER == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_KEYBOARD, landscape ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_GAMEPAD == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_GAMEPAD, landscape ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_TOUCH, landscape ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCHPORTRAIT == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_TOUCH, portrait ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCH == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_TOUCH, GUI::MENUINPUTDEVICE_MOUSE, portrait ) );
        metrics.SetScreenDiagonal( 7.0f );
        ASSERT_TRUE( metrics.IsHandheldScreen() );
        ASSERT_TRUE( GUI::MENUSIZECLASS_GAMEPAD == metrics.ChooseSizeClass( GUI::MENUSIZECLASS_AUTO, GUI::MENUINPUTDEVICE_MOUSE, landscape ) );
        ASSERT_TRUE( GUI::MENUSIZECLASS_TOUCHPORTRAIT == GUI::CMenuMetrics::ParseSizeClass( "touchportrait" ) );
        ASSERT_TRUE( CORE::CString( "Gamepad" ) == GUI::CMenuMetrics::GetSizeClassName( GUI::MENUSIZECLASS_GAMEPAD ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu metrics: touch item bodies are 9 to 12 mm at a phone density and at a large touch monitor density; text minimums per class; the subject at least the label size" )
    try
    {
        TSizes sizes;
        GUI::CMenuMetrics::GetClassDefaults( GUI::MENUSIZECLASS_TOUCH, sizes );

        // a phone: about 0.16 mm per logical pixel (160 logical pixels per inch)
        GUI::CMenuMetrics phone;
        phone.SetPhysicalMetrics( 25.4f / 160.0f, true );
        const GUI::TRadialMenuStyle styles[ 3 ] = { GUI::RADIALSTYLE_TILE, GUI::RADIALSTYLE_ROUND, GUI::RADIALSTYLE_WEDGE };
        for ( UInt32 s=0; s<3; ++s )
        {
            phone.Apply( GUI::MENUSIZECLASS_TOUCH, styles[ s ], sizes );
            ASSERT_TRUE( phone.GetItemBodyMillimetres() >= 9.0f - 0.01f && phone.GetItemBodyMillimetres() <= 12.0f + 0.01f );
            ASSERT_TRUE( phone.GetSizes().Get( TSizes::SIZE_LABEL ) * phone.GetMillimetresPerLogicalPixel() >= 1.9f - 0.01f );
        }

        // a 24 inch touch monitor at 1920 x 1080: 0.277 mm per logical pixel, a default body of 80 is 22 mm and is made smaller
        GUI::CMenuMetrics monitor;
        monitor.SetPhysicalMetrics( 0.277f, true );
        monitor.Apply( GUI::MENUSIZECLASS_TOUCH, GUI::RADIALSTYLE_TILE, sizes );
        ASSERT_TRUE( Near( 12.0f, monitor.GetItemBodyMillimetres(), 0.05f ) );
        // the ring keeps its shape: the radius shrinks with the body
        ASSERT_TRUE( Near( sizes.Get( TSizes::SIZE_RINGRADIUS ) / sizes.Get( TSizes::SIZE_ITEM ),
                           monitor.GetSizes().Get( TSizes::SIZE_RINGRADIUS ) / monitor.GetSizes().Get( TSizes::SIZE_ITEM ) ) );
        // the close mark is at least 7 mm on touch
        ASSERT_TRUE( monitor.GetCloseMarkSize() * 0.277f >= 7.0f - 0.01f );

        // without a measured density the class defaults stay
        GUI::CMenuMetrics unknown;
        unknown.Apply( GUI::MENUSIZECLASS_TOUCH, GUI::RADIALSTYLE_TILE, sizes );
        ASSERT_TRUE( Near( 80.0f, unknown.GetSizes().Get( TSizes::SIZE_ITEM ) ) );
        ASSERT_FALSE( unknown.IsMeasured() );

        // gamepad: 1.6 mm text at least, and 9 pixels per 800 window pixels
        GUI::CMenuMetrics gamepad;
        TSizes gamepadSizes;
        GUI::CMenuMetrics::GetClassDefaults( GUI::MENUSIZECLASS_GAMEPAD, gamepadSizes );
        gamepadSizes.Set( TSizes::SIZE_LABEL, 3.0f );
        gamepad.SetPhysicalMetrics( 0.4f, true );
        gamepad.Apply( GUI::MENUSIZECLASS_GAMEPAD, GUI::RADIALSTYLE_TILE, gamepadSizes );
        ASSERT_TRUE( Near( 4.0f, gamepad.GetSizes().Get( TSizes::SIZE_LABEL ) ) );
        gamepad.SetWindowHeight( 1600.0f, 1.0f );
        gamepad.Apply( GUI::MENUSIZECLASS_GAMEPAD, GUI::RADIALSTYLE_TILE, gamepadSizes );
        ASSERT_TRUE( Near( 18.0f, gamepad.GetSizes().Get( TSizes::SIZE_LABEL ) ) );

        // the hub subject is never smaller than the labels
        TSizes small;
        small.Set( TSizes::SIZE_HUBSUBJECT, 8.0f );
        small.Set( TSizes::SIZE_LABEL, 16.0f );
        GUI::CMenuMetrics pointer;
        pointer.Apply( GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, small );
        ASSERT_TRUE( pointer.GetSizes().Get( TSizes::SIZE_HUBSUBJECT ) >= pointer.GetSizes().Get( TSizes::SIZE_LABEL ) );

        // the scale multiplies everything and is kept within 0.8 to 1.5
        pointer.SetScale( 3.0f );
        ASSERT_TRUE( Near( 1.5f, pointer.GetScale() ) );
        pointer.Apply( GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, TSizes() );
        ASSERT_TRUE( Near( 72.0f, pointer.GetSizes().Get( TSizes::SIZE_ITEM ) ) );
        ASSERT_TRUE( CORE::CString( "RingRadius" ) == TSizes::GetPropertyName( TSizes::SIZE_RINGRADIUS ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu hold: a hold completes after the hold time, a release before cancels, press twice confirms within the window and expires after it; nothing allocates" )
    try
    {
        GUI::CMenuHoldTracker tracker;
        ASSERT_TRUE( Near( GUI::CMenuHoldTracker::DefaultHoldSeconds, tracker.GetHoldSeconds() ) );
        tracker.SetHoldSeconds( 5.0f );
        ASSERT_TRUE( Near( GUI::CMenuHoldTracker::MaximumHoldSeconds, tracker.GetHoldSeconds() ) );
        tracker.SetHoldSeconds( 0.1f );
        ASSERT_TRUE( Near( GUI::CMenuHoldTracker::MinimumHoldSeconds, tracker.GetHoldSeconds() ) );
        tracker.SetHoldSeconds( 0.6f );

        const bool counting = GuiAllocationCounter::IsAvailable();
        if ( counting )
            GuiAllocationCounter::StartCounting();

        // a hold that lasts
        bool holdOk = GUI::CMenuHoldTracker::RESULT_STARTED == tracker.Press( 3, 7, false, 1000 );
        holdOk = holdOk && tracker.IsHolding() && 3 == tracker.GetItem();
        holdOk = holdOk && GUI::CMenuHoldTracker::RESULT_NONE == tracker.Update( 1300 );
        holdOk = holdOk && tracker.GetProgress( 1300 ) > 0.45f && tracker.GetProgress( 1300 ) < 0.55f;
        holdOk = holdOk && GUI::CMenuHoldTracker::RESULT_COMPLETED == tracker.Update( 1600 );
        holdOk = holdOk && !tracker.IsHolding();

        // released early, a release of another control is not this hold
        bool cancelOk = GUI::CMenuHoldTracker::RESULT_STARTED == tracker.Press( 2, 7, false, 2000 );
        cancelOk = cancelOk && GUI::CMenuHoldTracker::RESULT_NONE == tracker.Release( 8, 2100 );
        cancelOk = cancelOk && GUI::CMenuHoldTracker::RESULT_CANCELED == tracker.Release( 7, 2300 );
        cancelOk = cancelOk && GUI::CMenuHoldTracker::STATE_IDLE == tracker.GetState() && -1 == tracker.GetItem();

        // a hold ended from outside
        cancelOk = cancelOk && GUI::CMenuHoldTracker::RESULT_STARTED == tracker.Press( 2, 7, false, 3000 );
        cancelOk = cancelOk && GUI::CMenuHoldTracker::RESULT_CANCELED == tracker.Cancel();
        cancelOk = cancelOk && GUI::CMenuHoldTracker::RESULT_NONE == tracker.Cancel();

        // press twice in time, on the same item with the same control
        bool twiceOk = GUI::CMenuHoldTracker::RESULT_ARMED == tracker.Press( 4, 1, true, 4000 );
        twiceOk = twiceOk && GUI::CMenuHoldTracker::STATE_AWAITING_SECOND_PRESS == tracker.GetState();
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_NONE == tracker.Release( 1, 4050 );
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_CONFIRMED == tracker.Press( 4, 1, true, 5000 );

        // too late
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_ARMED == tracker.Press( 4, 1, true, 6000 );
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_NONE == tracker.Update( 7400 );
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_EXPIRED == tracker.Update( 7501 );
        // another item re-arms instead of confirming
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_ARMED == tracker.Press( 4, 1, true, 8000 );
        twiceOk = twiceOk && GUI::CMenuHoldTracker::RESULT_ARMED == tracker.Press( 5, 1, true, 8100 );
        twiceOk = twiceOk && 5 == tracker.GetItem();

        const UInt32 allocations = counting ? GuiAllocationCounter::StopCounting() : 0;
        ASSERT_TRUE( holdOk );
        ASSERT_TRUE( cancelOk );
        ASSERT_TRUE( twiceOk );
        ASSERT_TRUE( 0 == allocations );

        // the progress in steps
        tracker.Press( 1, 1, false, 0 );
        ASSERT_TRUE( 0 == tracker.GetProgressStep( 0 ) );
        ASSERT_TRUE( GUI::CMenuHoldTracker::ProgressSteps == tracker.GetProgressStep( 600 ) );
        ASSERT_TRUE( GUI::CMenuHoldTracker::ProgressSteps / 2 == tracker.GetProgressStep( 300 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
