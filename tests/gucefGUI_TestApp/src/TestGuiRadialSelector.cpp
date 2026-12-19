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

#ifndef GUCEF_GUI_CRADIALSELECTOR_H
#include "gucefGUI_CRadialSelector.h"
#define GUCEF_GUI_CRADIALSELECTOR_H
#endif /* GUCEF_GUI_CRADIALSELECTOR_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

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
typedef GUI::CRadialLayout TLayout;
typedef GUI::CRadialSelector TSelector;
typedef INPUT::CInputAxisSample TSample;

const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
const Int32 Hub = -1;
const Int32 Neutral = -2;
const Int32 Outside = -3;

/** A vector of a length at an angle in degrees, 0 north, clockwise, y down */
void
Vector( Float32 degrees, Float32 length, Float32& x, Float32& y )
{
    x = (Float32) sin( degrees * DegreesToRadians ) * length;
    y = -(Float32) cos( degrees * DegreesToRadians ) * length;
}

Int32
Pointer( const TSelector& selector, Float32 degrees, Float32 length, Int32 focus = -1 )
{
    Float32 x = 0.0f, y = 0.0f;
    Vector( degrees, length, x, y );
    return selector.SelectPointer( x, y, focus );
}

Int32
Stick( TSelector& selector, Float32 degrees, Float32 magnitude, bool releasing = false )
{
    Float32 x = 0.0f, y = 0.0f;
    Vector( degrees, magnitude, x, y );
    return selector.SelectStick( TSample( x, y, releasing ) );
}

/** Items named by their compass direction (a name that is no direction: an item without one) */
void
MakeModel( GUI::CMenuModel& model, const char* const* directions, UInt32 count )
{
    model.Clear();
    for ( UInt32 i=0; i<count; ++i )
        model.AddItem( TItem( directions[ i ], directions[ i ], CORE::CString::Empty, TItem::ParseDirection( directions[ i ] ) ) );
}

void
Configure( TSelector& selector, TLayout& layout, const GUI::CMenuModel& model, GUI::TRadialMenuStyle style, GUI::TRadialMenuPlacement placement )
{
    GUI::CMenuMetrics::CSizes sizes;
    layout.SetGeometry( sizes, style, placement );
    layout.SetItems( model, TItem::COMPASS_S, false );
    for ( UInt32 i=0; i<model.GetItemCount(); ++i )
        layout.SetLabelSizes( i, 20.0f, 16.0f );
    layout.Place( TLayout::TPoint( 800.0f, 600.0f ), GUI::CRect( 0, 0, 1600, 1200 ), false, true );
    selector.Configure( layout, GUI::RADIALSTYLE_WEDGE == style ? 0.0f : 22.5f, 8.0f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiRadialSelectorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.RadialSelector" );

    // the pointer ring of the pointer class: hub radius 70, ring radius 98, outer limit about 150; 110 is on the ring
    const Float32 onRing = 110.0f;

    GUCEF_TESTFW_TESTCASE( "Radial selector: a full ring of eight maps every direction to its item; the hub and beyond the outer limit are hub and outside" )
    try
    {
        static const char* const all[ 8 ] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
        GUI::CMenuModel model;
        MakeModel( model, all, 8 );
        for ( UInt32 style=0; style<3; ++style )
        {
            TLayout layout;
            TSelector selector;
            Configure( selector, layout, model, (GUI::TRadialMenuStyle) style, GUI::RADIALPLACEMENT_COMPASS8 );
            for ( UInt32 i=0; i<8; ++i )
            {
                ASSERT_TRUE( (Int32) i == Pointer( selector, 45.0f * i, onRing ) );
                ASSERT_TRUE( (Int32) i == Pointer( selector, 45.0f * i + 20.0f, onRing ) );
                ASSERT_TRUE( (Int32) i == Pointer( selector, 45.0f * i - 20.0f, onRing ) );
            }
            ASSERT_TRUE( Hub == Pointer( selector, 10.0f, 30.0f ) );
            ASSERT_TRUE( Hub == selector.SelectPointer( 0.0f, 0.0f, 3 ) );
            ASSERT_TRUE( Outside == Pointer( selector, 160.0f, 260.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: with N, NW, W and E an item owns at most 90 degrees; the lower half from 135 to 225 degrees is neutral" )
    try
    {
        static const char* const four[ 4 ] = { "N", "NW", "W", "E" };
        GUI::CMenuModel model;
        MakeModel( model, four, 4 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        // N takes 22.5 degrees of the empty NE, E takes the rest of NE and 22.5 of the empty SE
        ASSERT_TRUE( 0 == Pointer( selector, 40.0f, onRing ) );
        ASSERT_TRUE( 3 == Pointer( selector, 50.0f, onRing ) );
        ASSERT_TRUE( 3 == Pointer( selector, 130.0f, onRing ) );
        // the neutral zone: SE beyond the takeover, S, SW before W's takeover
        ASSERT_TRUE( Neutral == Pointer( selector, 140.0f, onRing ) );
        ASSERT_TRUE( Neutral == Pointer( selector, 180.0f, onRing ) );
        ASSERT_TRUE( Neutral == Pointer( selector, 220.0f, onRing ) );
        ASSERT_TRUE( 2 == Pointer( selector, 230.0f, onRing ) );
        ASSERT_TRUE( 1 == Pointer( selector, 315.0f, onRing ) );
        // a neutral press beyond the outer limit is outside
        ASSERT_TRUE( Outside == Pointer( selector, 180.0f, 400.0f ) );

        // wedges take nothing over: the empty sectors are neutral
        Configure( selector, layout, model, GUI::RADIALSTYLE_WEDGE, GUI::RADIALPLACEMENT_COMPASS8 );
        ASSERT_TRUE( 0 == Pointer( selector, 20.0f, onRing ) );
        ASSERT_TRUE( Neutral == Pointer( selector, 30.0f, onRing ) );
        ASSERT_TRUE( Neutral == Pointer( selector, 60.0f, onRing ) );
        ASSERT_TRUE( 3 == Pointer( selector, 70.0f, onRing ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: four and two items placed evenly own their whole sectors" )
    try
    {
        static const char* const none[ 4 ] = { "a", "b", "c", "d" };
        GUI::CMenuModel model;
        MakeModel( model, none, 4 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_ROUND, GUI::RADIALPLACEMENT_EVEN );
        const Float32 angles[ 8 ] = { 0.0f, 40.0f, 50.0f, 130.0f, 140.0f, 220.0f, 230.0f, 310.0f };
        const Int32 expected[ 8 ] = { 0, 0, 1, 1, 2, 2, 3, 3 };
        for ( UInt32 i=0; i<8; ++i )
            ASSERT_TRUE( expected[ i ] == Pointer( selector, angles[ i ], onRing ) );

        MakeModel( model, none, 2 );
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_EVEN );
        ASSERT_TRUE( 0 == Pointer( selector, 80.0f, onRing ) && 0 == Pointer( selector, 280.0f, onRing ) );
        ASSERT_TRUE( 1 == Pointer( selector, 100.0f, onRing ) && 1 == Pointer( selector, 260.0f, onRing ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: at a border the focused item stays up to 8 degrees past it (5 keeps, 10 switches) and the nearer direction wins without a focus" )
    try
    {
        static const char* const pair[ 2 ] = { "N", "E" };
        GUI::CMenuModel model;
        MakeModel( model, pair, 2 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        // the border between the takeovers of N and E is at 45 degrees
        ASSERT_TRUE( 0 == Pointer( selector, 44.0f, onRing ) );
        ASSERT_TRUE( 1 == Pointer( selector, 46.0f, onRing ) );
        ASSERT_TRUE( 0 == Pointer( selector, 50.0f, onRing, 0 ) );
        ASSERT_TRUE( 1 == Pointer( selector, 55.0f, onRing, 0 ) );
        ASSERT_TRUE( 1 == Pointer( selector, 40.0f, onRing, 1 ) );
        ASSERT_TRUE( 0 == Pointer( selector, 35.0f, onRing, 1 ) );
        // a focus does not reach into the neutral zone
        ASSERT_TRUE( Neutral == Pointer( selector, 150.0f, onRing, 1 ) );

        // a full ring: the border of N and NE at 22.5 degrees
        static const char* const all[ 8 ] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
        MakeModel( model, all, 8 );
        Configure( selector, layout, model, GUI::RADIALSTYLE_WEDGE, GUI::RADIALPLACEMENT_COMPASS8 );
        ASSERT_TRUE( 0 == Pointer( selector, 27.5f, onRing, 0 ) );
        ASSERT_TRUE( 1 == Pointer( selector, 32.5f, onRing, 0 ) );
        ASSERT_TRUE( 7 == Pointer( selector, 343.0f, onRing, 7 ) );
        ASSERT_TRUE( 0 == Pointer( selector, 349.0f, onRing, 7 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: a label rectangle is its item, also beyond the outer limit and in a neutral direction" )
    try
    {
        static const char* const pair[ 2 ] = { "N", "S" };
        GUI::CMenuModel model;
        MakeModel( model, pair, 2 );
        GUI::CMenuMetrics::CSizes sizes;
        TLayout layout;
        layout.SetGeometry( sizes, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        layout.SetItems( model, TItem::COMPASS_S, false );
        layout.SetLabelSizes( 0, 40.0f, 40.0f );
        layout.SetLabelSizes( 1, 300.0f, 20.0f );
        layout.Place( TLayout::TPoint( 800.0f, 600.0f ), GUI::CRect( 0, 0, 1600, 1200 ), false, true );
        TSelector selector;
        selector.Configure( layout, 22.5f, 8.0f );
        ASSERT_TRUE( layout.GetOuterLimit() < 160.0f );
        // the N label above the item, up to 168 above the hub
        ASSERT_TRUE( 0 == selector.SelectPointer( 0.0f, -160.0f, -1 ) );
        ASSERT_TRUE( Outside == selector.SelectPointer( 0.0f, -190.0f, -1 ) );
        // the wide S label, 128 to 148 below the hub, in the neutral direction at 133 degrees and beyond the outer limit
        ASSERT_TRUE( Neutral == Pointer( selector, 133.0f, onRing ) );
        ASSERT_TRUE( 1 == selector.SelectPointer( 140.0f, 132.0f, -1 ) );
        ASSERT_TRUE( 1 == selector.SelectPointer( -140.0f, 150.0f, 0 ) );
        ASSERT_TRUE( Outside == selector.SelectPointer( 140.0f, 170.0f, -1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: the stick takes the focus at 0.5, keeps it down to 0.35 and keeps it at rest; every direction has an item" )
    try
    {
        static const char* const pair[ 2 ] = { "N", "E" };
        GUI::CMenuModel model;
        MakeModel( model, pair, 2 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        selector.ResetStick( -1 );
        ASSERT_TRUE( selector.IsStickAtRest() );
        ASSERT_TRUE( -1 == Stick( selector, 0.0f, 0.45f ) );
        ASSERT_TRUE( 0 == Stick( selector, 0.0f, 0.55f ) );
        ASSERT_FALSE( selector.IsStickAtRest() );
        ASSERT_TRUE( 0 == Stick( selector, 0.0f, 0.4f ) );
        ASSERT_TRUE( 0 == Stick( selector, 0.0f, 0.2f ) );
        ASSERT_TRUE( selector.IsStickAtRest() );
        ASSERT_TRUE( 0 == Stick( selector, 0.0f, 0.0f ) );
        // from rest with a rising magnitude: at once; south belongs to the nearest item, E
        ASSERT_TRUE( 0 == Stick( selector, 180.0f, 0.3f ) );
        ASSERT_TRUE( 1 == Stick( selector, 170.0f, 0.8f ) );
        ASSERT_TRUE( 1 == selector.SelectNearest( 0.0f, 1.0f ) );
        ASSERT_TRUE( 0 == selector.SelectNearest( -1.0f, -0.1f ) );
        ASSERT_TRUE( -1 == selector.SelectNearest( 0.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: release traces of a stick that springs back through the centre with overshoots of 0.3 to 0.6 keep the focus" )
    try
    {
        static const char* const all[ 8 ] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
        GUI::CMenuModel model;
        MakeModel( model, all, 8 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );

        // traces recorded at 8 ms pulses: magnitude along the held direction, negative is the opposite side; R flags Releasing
        const Float32 overshoots[ 4 ] = { 0.3f, 0.4f, 0.5f, 0.6f };
        const Float32 directions[ 3 ] = { 90.0f, 0.0f, 225.0f };
        for ( UInt32 d=0; d<3; ++d )
        {
            const Int32 held = (Int32) ( directions[ d ] / 45.0f );
            for ( UInt32 o=0; o<4; ++o )
            {
                selector.ResetStick( -1 );
                ASSERT_TRUE( held == Stick( selector, directions[ d ], 0.7f ) );
                ASSERT_TRUE( held == Stick( selector, directions[ d ], 1.0f ) );
                // released: the raw magnitude falls fast
                ASSERT_TRUE( held == Stick( selector, directions[ d ], 0.6f, true ) );
                ASSERT_TRUE( held == Stick( selector, directions[ d ], 0.1f, true ) );
                ASSERT_TRUE( held == Stick( selector, directions[ d ] + 180.0f, overshoots[ o ], true ) );
                // the bounce back is no longer flagged, it is still the overshoot
                ASSERT_TRUE( held == Stick( selector, directions[ d ] + 180.0f, overshoots[ o ] ) );
                ASSERT_TRUE( held == Stick( selector, directions[ d ] + 180.0f, 0.15f ) );
                ASSERT_TRUE( held == Stick( selector, directions[ d ], 0.05f ) );
                ASSERT_TRUE( selector.IsStickAtRest() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial selector: a moving stick needs two pulses on a new item, and keeps the focus 8 degrees past a border; no allocation" )
    try
    {
        static const char* const all[ 8 ] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
        GUI::CMenuModel model;
        MakeModel( model, all, 8 );
        TLayout layout;
        TSelector selector;
        Configure( selector, layout, model, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        const bool counting = GuiAllocationCounter::IsAvailable();
        if ( counting )
            GuiAllocationCounter::StartCounting();
        selector.ResetStick( -1 );
        bool ok = 2 == Stick( selector, 90.0f, 0.9f );
        // a sweep to the south: one pulse on SE is not enough, two are
        ok = ok && 2 == Stick( selector, 135.0f, 0.9f );
        ok = ok && 3 == Stick( selector, 135.0f, 0.9f );
        // hysteresis: the border of SE and S at 157.5; 4.5 past keeps, 10.5 past moves after the dwell
        ok = ok && 3 == Stick( selector, 162.0f, 0.9f );
        ok = ok && 3 == Stick( selector, 162.0f, 0.9f );
        ok = ok && 3 == Stick( selector, 168.0f, 0.9f );
        ok = ok && 4 == Stick( selector, 168.0f, 0.9f );
        // a one pulse flicker to another item is ignored
        ok = ok && 4 == Stick( selector, 270.0f, 0.9f );
        ok = ok && 4 == Stick( selector, 180.0f, 0.9f );
        // pointer selection in between does not change the stick
        Float32 x = 0.0f, y = 0.0f;
        Vector( 280.0f, onRing, x, y );
        ok = ok && 6 == selector.SelectPointer( x, y, 4 );
        selector.SetStickDwellPulses( 3 );
        ok = ok && 4 == Stick( selector, 0.0f, 0.9f );
        ok = ok && 4 == Stick( selector, 0.0f, 0.9f );
        ok = ok && 0 == Stick( selector, 0.0f, 0.9f );
        const UInt32 allocations = counting ? GuiAllocationCounter::StopCounting() : 0;
        ASSERT_TRUE( ok );
        ASSERT_TRUE( 0 == allocations );

        // custom thresholds
        selector.SetStickThresholds( 0.7f, 0.2f );
        selector.ResetStick( 0 );
        ASSERT_TRUE( 0 == Stick( selector, 90.0f, 0.6f ) );
        ASSERT_TRUE( 2 == Stick( selector, 90.0f, 0.75f ) );
        ASSERT_TRUE( 2 == Stick( selector, 90.0f, 0.25f ) );
        ASSERT_FALSE( selector.IsStickAtRest() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
