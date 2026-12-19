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

#ifndef GUCEF_GUI_CRADIALLAYOUT_H
#include "gucefGUI_CRadialLayout.h"
#define GUCEF_GUI_CRADIALLAYOUT_H
#endif /* GUCEF_GUI_CRADIALLAYOUT_H ? */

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
typedef GUI::CMenuMetrics::CSizes TSizes;

const Float32 Pi = 3.14159265358979f;

/** Items on the first 'count' compass directions clockwise from north (count 8), or without directions (even placement) */
void
MakeModel( GUI::CMenuModel& model, UInt32 count, bool withDirections )
{
    static const char* const ids[ 8 ] = { "info", "ok", "settings", "plus", "search", "minus", "copy", "share" };
    model.Clear();
    for ( UInt32 i=0; i<count && i<8; ++i )
        model.AddItem( TItem( ids[ i ], ids[ i ], ids[ i ], withDirections ? (TItem::ECompassDirection) ( TItem::COMPASS_N + i ) : TItem::COMPASS_AUTO ) );
}

void
LayOut( TLayout& layout, const GUI::CMenuModel& model, GUI::TMenuSizeClass sizeClass, GUI::TRadialMenuStyle style,
        GUI::TRadialMenuPlacement placement, Float32 x, Float32 y, const GUI::CRect& safeArea, bool portrait, bool hasSubject = true )
{
    TSizes sizes;
    GUI::CMenuMetrics::GetClassDefaults( sizeClass, sizes );
    layout.SetGeometry( sizes, style, placement );
    layout.SetItems( model, TItem::COMPASS_S, false );
    layout.Place( TLayout::TPoint( x, y ), safeArea, portrait, hasSubject );
}

Float32
CentreX( const GUI::CRect& rect )
{
    return (Float32) rect.left + 0.5f * (Float32) rect.width;
}

Float32
CentreY( const GUI::CRect& rect )
{
    return (Float32) rect.top + 0.5f * (Float32) rect.height;
}

bool
Inside( const GUI::CRect& inner, const GUI::CRect& outer )
{
    return inner.left >= outer.left && inner.top >= outer.top && inner.Right() <= outer.Right() && inner.Bottom() <= outer.Bottom();
}

bool
Near( Float32 a, Float32 b, Float32 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiRadialLayoutTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.RadialLayout" );

    const GUI::CRect screen( 0, 0, 640, 480 );
    const GUI::TRadialMenuStyle styles[ 3 ] = { GUI::RADIALSTYLE_TILE, GUI::RADIALSTYLE_ROUND, GUI::RADIALSTYLE_WEDGE };
    const GUI::TMenuSizeClass classes[ 3 ] = { GUI::MENUSIZECLASS_POINTER, GUI::MENUSIZECLASS_GAMEPAD, GUI::MENUSIZECLASS_TOUCH };

    GUCEF_TESTFW_TESTCASE( "Radial layout: eight items sit on their compass directions around the subject point in every style and size class" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        GUI::CRect bigScreen( 0, 0, 1600, 1200 );
        for ( UInt32 s=0; s<3; ++s )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                TLayout layout;
                LayOut( layout, model, classes[ c ], styles[ s ], GUI::RADIALPLACEMENT_COMPASS8, 800.0f, 600.0f, bigScreen, false );
                TSizes sizes;
                GUI::CMenuMetrics::GetClassDefaults( classes[ c ], sizes );
                ASSERT_TRUE( 8 == layout.GetSectorCount() && 8 == layout.GetItemCount() );
                ASSERT_FALSE( layout.IsMoved() );
                ASSERT_FALSE( layout.HasTether() );
                ASSERT_FALSE( layout.IsNoRoom() );
                ASSERT_TRUE( Near( 1.0f, layout.GetFitScale(), 0.001f ) );
                ASSERT_TRUE( Near( 800.0f, layout.GetHubCentre().x, 0.01f ) && Near( 600.0f, layout.GetHubCentre().y, 0.01f ) );
                ASSERT_TRUE( Near( 0.5f * sizes.Get( TSizes::SIZE_HUBDIAMETER ), layout.GetHubRadius(), 0.01f ) );
                const Float32 radius = GUI::RADIALSTYLE_WEDGE == styles[ s ]
                                     ? 0.5f * ( sizes.Get( TSizes::SIZE_WEDGEINNER ) + sizes.Get( TSizes::SIZE_WEDGEOUTER ) )
                                     : sizes.Get( TSizes::SIZE_RINGRADIUS );
                for ( UInt32 i=0; i<8; ++i )
                {
                    ASSERT_TRUE( layout.IsItemPlaced( i ) && (Int32) i == layout.GetItemSector( i ) && (Int32) i == layout.GetSectorItem( i ) );
                    const TLayout::TPoint dir = TLayout::DirectionOf( layout.GetItemAngle( i ) );
                    const GUI::CRect item = layout.GetItemRect( i );
                    ASSERT_TRUE( Near( 800.0f + radius * dir.x, CentreX( item ), 1.0f ) );
                    ASSERT_TRUE( Near( 600.0f + radius * dir.y, CentreY( item ), 1.0f ) );
                    ASSERT_TRUE( Near( (Float32) i * Pi / 4.0f, layout.GetItemAngle( i ), 0.0001f ) );
                    // every item and label is inside the bounds
                    ASSERT_TRUE( Inside( item, layout.GetBounds() ) && Inside( layout.GetLabelRect( i ), layout.GetBounds() ) );
                }
                if ( GUI::RADIALSTYLE_ROUND == styles[ s ] )
                    ASSERT_TRUE( Near( sizes.Get( TSizes::SIZE_ITEM ) * 1.1f, (Float32) layout.GetItemRect( 0 ).width, 1.0f ) );
                if ( GUI::RADIALSTYLE_TILE == styles[ s ] )
                    ASSERT_TRUE( Near( sizes.Get( TSizes::SIZE_ITEM ), (Float32) layout.GetItemRect( 0 ).width, 1.0f ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: four and two items without directions share the ring evenly from north clockwise" )
    try
    {
        GUI::CMenuModel model;
        for ( UInt32 n=2; n<=4; n+=2 )
        {
            MakeModel( model, n, false );
            for ( UInt32 s=0; s<3; ++s )
            {
                TLayout layout;
                LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, styles[ s ], GUI::RADIALPLACEMENT_EVEN, 320.0f, 240.0f, screen, false );
                ASSERT_TRUE( n == layout.GetSectorCount() );
                ASSERT_TRUE( Near( Pi / (Float32) n, layout.GetSectorHalfWidth(), 0.0001f ) );
                for ( UInt32 i=0; i<n; ++i )
                    ASSERT_TRUE( Near( 2.0f * Pi * (Float32) i / (Float32) n, layout.GetItemAngle( i ), 0.0001f ) );
            }
        }

        // compass placement with items without directions: the next free direction clockwise from north
        GUI::CMenuModel mixed;
        mixed.AddItem( TItem( "a", "A", CORE::CString::Empty, TItem::COMPASS_N ) );
        mixed.AddItem( TItem( "b", "B" ) );
        mixed.AddItem( TItem( "c", "C", CORE::CString::Empty, TItem::COMPASS_NE ) );
        mixed.AddItem( TItem( "d", "D" ) );
        TLayout layout;
        LayOut( layout, mixed, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        ASSERT_TRUE( 0 == layout.GetItemSector( 0 ) && 2 == layout.GetItemSector( 1 ) && 1 == layout.GetItemSector( 2 ) && 3 == layout.GetItemSector( 3 ) );
        ASSERT_TRUE( -1 == layout.GetSectorItem( 7 ) );

        // the close item: at its direction, or the next free one clockwise
        mixed.AddItem( TItem( "close", "Close" ) ).SetRole( TItem::ROLE_CLOSE );
        TSizes sizes;
        layout.SetGeometry( sizes, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8 );
        layout.SetItems( mixed, TItem::COMPASS_N, true );
        ASSERT_TRUE( 4 == layout.GetItemSector( 4 ) );
        layout.SetItems( mixed, TItem::COMPASS_S, false );
        ASSERT_FALSE( layout.IsItemPlaced( 4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: landscape labels sit above north, below south, right of the east half and left of the west half; portrait labels above the top three and below the rest" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        TLayout layout;
        LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        for ( UInt32 i=0; i<8; ++i )
        {
            const GUI::CRect item = layout.GetItemRect( i );
            const GUI::CRect label = layout.GetLabelRect( i );
            switch ( i )
            {
                case 0: ASSERT_TRUE( label.Bottom() <= item.top && 0 == layout.GetLabelAlignment( i ) ); break;
                case 4: ASSERT_TRUE( label.top >= item.Bottom() && 0 == layout.GetLabelAlignment( i ) ); break;
                case 1: case 2: case 3: ASSERT_TRUE( label.left >= item.Right() && -1 == layout.GetLabelAlignment( i ) ); break;
                default: ASSERT_TRUE( label.Right() <= item.left && 1 == layout.GetLabelAlignment( i ) ); break;
            }
        }

        const GUI::CRect tall( 0, 0, 480, 900 );
        LayOut( layout, model, GUI::MENUSIZECLASS_TOUCHPORTRAIT, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 240.0f, 450.0f, tall, true );
        for ( UInt32 i=0; i<8; ++i )
        {
            const GUI::CRect item = layout.GetItemRect( i );
            const GUI::CRect label = layout.GetLabelRect( i );
            ASSERT_TRUE( 0 == layout.GetLabelAlignment( i ) );
            ASSERT_TRUE( Near( CentreX( item ), CentreX( label ), 1.0f ) );
            if ( 0 == i || 1 == i || 7 == i )
                ASSERT_TRUE( label.Bottom() <= item.top );
            else
                ASSERT_TRUE( label.top >= item.Bottom() );
        }

        // wedge labels outside the outer radius
        LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_WEDGE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        const TLayout::TPoint hub = layout.GetHubCentre();
        for ( UInt32 i=0; i<8; ++i )
        {
            const GUI::CRect label = layout.GetLabelRect( i );
            const Float32 dx = CentreX( label ) - hub.x;
            const Float32 dy = CentreY( label ) - hub.y;
            ASSERT_TRUE( sqrt( dx * dx + dy * dy ) > layout.GetWedgeOuter() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: wide two-line labels of neighbouring directions are moved apart, outward, in every style and size class" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        const GUI::CRect wide( 0, 0, 1600, 900 );
        const GUI::TRadialMenuStyle styles[ 3 ] = { GUI::RADIALSTYLE_TILE, GUI::RADIALSTYLE_ROUND, GUI::RADIALSTYLE_WEDGE };
        const GUI::TMenuSizeClass classes[ 3 ] = { GUI::MENUSIZECLASS_POINTER, GUI::MENUSIZECLASS_GAMEPAD, GUI::MENUSIZECLASS_TOUCHPORTRAIT };
        for ( UInt32 st=0; st<3; ++st )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                TLayout layout;
                TSizes sizes;
                GUI::CMenuMetrics::GetClassDefaults( classes[ c ], sizes );
                layout.SetGeometry( sizes, styles[ st ], GUI::RADIALPLACEMENT_COMPASS8 );
                layout.SetItems( model, TItem::COMPASS_S, false );
                for ( UInt32 i=0; i<8; ++i )
                    layout.SetLabelSizes( i, 240.0f, 44.0f );
                layout.Place( TLayout::TPoint( 800.0f, 450.0f ), wide, GUI::MENUSIZECLASS_TOUCHPORTRAIT == classes[ c ], true );
                ASSERT_FALSE( layout.IsNoRoom() );
                const TLayout::TPoint hub = layout.GetHubCentre();
                for ( UInt32 i=0; i<8; ++i )
                {
                    const GUI::CRect a = layout.GetLabelRect( i );
                    ASSERT_TRUE( Inside( a, wide ) );
                    for ( UInt32 j=i+1; j<8; ++j )
                    {
                        const GUI::CRect b = layout.GetLabelRect( j );
                        const GUI::CRect grownA( a.left - 4, a.top - 2, a.width + 8, a.height + 4 );
                        const GUI::CRect grownB( b.left - 4, b.top - 2, b.width + 8, b.height + 4 );
                        ASSERT_FALSE( grownA.Intersects( grownB ) );
                    }
                    if ( GUI::RADIALSTYLE_WEDGE != styles[ st ] )
                    {
                        for ( UInt32 j=0; j<8; ++j )
                            ASSERT_FALSE( layout.GetItemRect( j ).Intersects( a ) );
                    }
                }
                // north stays above the hub and south below it
                ASSERT_TRUE( (Float32) layout.GetLabelRect( 0 ).Bottom() < hub.y && (Float32) layout.GetLabelRect( 4 ).top > hub.y );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: a ring at an edge or a corner moves into the safe area with its shape and directions kept, with a tether to its subject" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        TLayout centred;
        LayOut( centred, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        // insets of 20 left, 30 top, 40 right, 10 bottom
        const GUI::CRect safe( 20, 30, 640 - 20 - 40, 480 - 30 - 10 );
        const GUI::CRect inner( safe.left + 8, safe.top + 8, safe.width - 16, safe.height - 16 );
        const Float32 points[ 8 ][ 2 ] = { { 0, 0 }, { 640, 0 }, { 0, 480 }, { 640, 480 }, { 320, 0 }, { 320, 480 }, { 0, 240 }, { 640, 240 } };
        for ( UInt32 p=0; p<8; ++p )
        {
            for ( UInt32 s=0; s<3; ++s )
            {
                TLayout layout;
                LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, styles[ s ], GUI::RADIALPLACEMENT_COMPASS8, points[ p ][ 0 ], points[ p ][ 1 ], safe, false );
                ASSERT_TRUE( Inside( layout.GetBounds(), inner ) );
                ASSERT_TRUE( layout.IsMoved() && layout.HasTether() );
                ASSERT_FALSE( layout.IsNoRoom() );
                ASSERT_TRUE( Near( points[ p ][ 0 ], layout.GetSubjectPoint().x, 0.01f ) );
                // the tether starts on the hub rim towards the subject
                const TLayout::TPoint hub = layout.GetHubCentre();
                const TLayout::TPoint start = layout.GetTetherStart();
                const Float32 rim = sqrt( ( start.x - hub.x ) * ( start.x - hub.x ) + ( start.y - hub.y ) * ( start.y - hub.y ) );
                ASSERT_TRUE( Near( layout.GetHubRadius(), rim, 1.0f ) );
                if ( GUI::RADIALSTYLE_TILE == styles[ s ] )
                {
                    // shape and directions: every item is where it is in the centred ring, relative to the hub
                    for ( UInt32 i=0; i<8; ++i )
                    {
                        ASSERT_TRUE( Near( CentreX( centred.GetItemRect( i ) ) - centred.GetHubCentre().x, CentreX( layout.GetItemRect( i ) ) - hub.x, 1.0f ) );
                        ASSERT_TRUE( Near( CentreY( centred.GetItemRect( i ) ) - centred.GetHubCentre().y, CentreY( layout.GetItemRect( i ) ) - hub.y, 1.0f ) );
                        ASSERT_TRUE( centred.GetItemAngle( i ) == layout.GetItemAngle( i ) );
                    }
                }
            }
        }

        // no subject point: moved, but no tether
        TLayout loose;
        LayOut( loose, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 0.0f, 0.0f, safe, false, false );
        ASSERT_TRUE( loose.IsMoved() );
        ASSERT_FALSE( loose.HasTether() || loose.HasSubject() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: a small window scales the ring down to 0.6 at most; a window too small for that has no room" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        TLayout layout;
        LayOut( layout, model, GUI::MENUSIZECLASS_TOUCH, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 240.0f, 170.0f, GUI::CRect( 0, 0, 480, 340 ), false );
        ASSERT_TRUE( layout.GetFitScale() < 1.0f && layout.GetFitScale() >= TLayout::MinFitScale );
        ASSERT_FALSE( layout.IsNoRoom() );
        ASSERT_TRUE( Inside( layout.GetBounds(), GUI::CRect( 8, 8, 464, 324 ) ) );

        LayOut( layout, model, GUI::MENUSIZECLASS_TOUCH, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 50.0f, 50.0f, GUI::CRect( 0, 0, 120, 100 ), false );
        ASSERT_TRUE( layout.IsNoRoom() );
        ASSERT_TRUE( Near( TLayout::MinFitScale, layout.GetFitScale(), 0.001f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: the wedge outlines are closed paths, one per sector, that meet without overlap; other styles have none" )
    try
    {
        GUI::CMenuModel model;
        MakeModel( model, 5, true );
        TLayout layout;
        LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_WEDGE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        const GUI::CRect box = layout.GetWedgeRect();
        ASSERT_TRUE( Near( 2.0f * layout.GetWedgeOuter(), (Float32) box.width, 1.0f ) );
        for ( UInt32 s=0; s<8; ++s )
        {
            const CORE::CString& outline = layout.GetSectorOutline( s );
            ASSERT_TRUE( !outline.IsNULLOrEmpty() && (UInt32) 'M' == outline[ 0 ] && outline.HasChar( 'Z' ) >= 0 );
            ASSERT_TRUE( !layout.GetSectorWell( s ).IsNULLOrEmpty() && !layout.GetSectorEdge( s ).IsNULLOrEmpty() );
            // neighbouring sectors meet at the half widths: the sum of all sectors is the full circle
            const UInt32 next = ( s + 1 ) % 8;
            Float32 step = layout.GetSectorAngle( next ) - layout.GetSectorAngle( s );
            if ( step < 0.0f )
                step += 2.0f * Pi;
            ASSERT_TRUE( Near( 2.0f * layout.GetSectorHalfWidth(), step, 0.0001f ) );
        }
        CORE::CString path;
        layout.GetWedgeOutline( 0, path );
        ASSERT_TRUE( path == layout.GetSectorOutline( 0 ) );
        layout.GetWedgeOutline( 6, path );
        ASSERT_TRUE( path.IsNULLOrEmpty() );

        LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        ASSERT_TRUE( layout.GetSectorOutline( 0 ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Radial layout: laying out tile and round rings again allocates nothing" )
    try
    {
        if ( !GuiAllocationCounter::IsAvailable() )
            GUCEF_TESTFW_SKIP( "the allocation counter is not available in this build" );
        GUI::CMenuModel model;
        MakeModel( model, 8, true );
        TSizes sizes;
        TLayout layout;
        LayOut( layout, model, GUI::MENUSIZECLASS_POINTER, GUI::RADIALSTYLE_TILE, GUI::RADIALPLACEMENT_COMPASS8, 320.0f, 240.0f, screen, false );
        GuiAllocationCounter::StartCounting();
        for ( UInt32 round=0; round<4; ++round )
        {
            layout.SetGeometry( sizes, 0 == round % 2 ? GUI::RADIALSTYLE_TILE : GUI::RADIALSTYLE_ROUND, GUI::RADIALPLACEMENT_COMPASS8 );
            layout.SetItems( model, TItem::COMPASS_S, false );
            layout.SetLabelSizes( 2, 60.0f, 18.0f );
            layout.Place( TLayout::TPoint( (Float32) ( 10 + round * 150 ), 240.0f ), screen, 0 != round % 2, true );
        }
        const UInt32 allocations = GuiAllocationCounter::StopCounting();
        ASSERT_TRUE( 0 == allocations );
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
}

/*-------------------------------------------------------------------------*/
