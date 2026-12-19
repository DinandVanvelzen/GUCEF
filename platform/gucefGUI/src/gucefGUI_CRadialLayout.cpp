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

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUI_CRadialLayout.h"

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

const Float32 CRadialLayout::SafeAreaMargin = 8.0f;
const Float32 CRadialLayout::OuterLimitMargin = 24.0f;
const Float32 CRadialLayout::WedgeGap = 2.0f;
const Float32 CRadialLayout::LabelGap = 6.0f;
const Float32 CRadialLayout::LabelSpacing = 10.0f;
const Float32 CRadialLayout::MinFitScale = 0.6f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = 3.14159265358979f;
const Float32 TwoPi = 6.28318530717959f;
const Float32 RoundItemFactor = 1.1f;
const Float32 WedgeIconFactor = 0.55f;
const Float32 WellInset = 3.0f;
const Float32 EdgeBand = 4.0f;

/** The path data of a sector is built in a buffer on the stack: 4 arcs and 2 points of 2 numbers each fit well in it */
const UInt32 PathBufferSize = 512;

Int32
Round( Float32 value )
{
    return (Int32) floor( value + 0.5f );
}

/** Appends a number with one decimal: no formatting functions, no allocation */
void
AppendNumber( char* buffer, UInt32& position, Float32 value )
{
    if ( position + 16 >= PathBufferSize )
        return;
    Int32 tenths = Round( value * 10.0f );
    if ( tenths < 0 )
    {
        buffer[ position++ ] = '-';
        tenths = -tenths;
    }
    char digits[ 12 ];
    UInt32 count = 0;
    Int32 whole = tenths / 10;
    do
    {
        digits[ count++ ] = (char) ( '0' + whole % 10 );
        whole /= 10;
    }
    while ( whole > 0 && count < 11 );
    while ( count > 0 )
        buffer[ position++ ] = digits[ --count ];
    buffer[ position++ ] = '.';
    buffer[ position++ ] = (char) ( '0' + tenths % 10 );
}

void
AppendText( char* buffer, UInt32& position, const char* text )
{
    while ( '\0' != *text && position + 1 < PathBufferSize )
        buffer[ position++ ] = *text++;
}

void
AppendPoint( char* buffer, UInt32& position, Float32 cx, Float32 cy, Float32 radius, Float32 angle )
{
    AppendNumber( buffer, position, cx + radius * MATH::Sin( MATH::CTRadian< Float32 >( angle ) ) );
    AppendText( buffer, position, " " );
    AppendNumber( buffer, position, cy - radius * MATH::Cos( MATH::CTRadian< Float32 >( angle ) ) );
}

void
AppendArc( char* buffer, UInt32& position, Float32 cx, Float32 cy, Float32 radius, Float32 toAngle, bool clockwise )
{
    AppendText( buffer, position, " A" );
    AppendNumber( buffer, position, radius );
    AppendText( buffer, position, " " );
    AppendNumber( buffer, position, radius );
    AppendText( buffer, position, clockwise ? " 0 0 1 " : " 0 0 0 " );
    AppendPoint( buffer, position, cx, cy, radius, toAngle );
}

/** The path of an annular sector around (cx, cy) from angle 'from' to 'to', with 'gap' units cut from each side at every radius */
void
MakeSectorPath( Float32 cx, Float32 cy, Float32 inner, Float32 outer, Float32 from, Float32 to, Float32 gap, CString& path )
{
    if ( inner < 1.0f )
        inner = 1.0f;
    if ( outer <= inner )
    {
        path.Clear();
        return;
    }
    const Float32 outerGap = gap / outer;
    const Float32 innerGap = gap / inner;
    const Float32 o0 = from + outerGap, o1 = to - outerGap;
    const Float32 i0 = from + innerGap, i1 = to - innerGap;
    if ( o1 <= o0 || i1 <= i0 )
    {
        path.Clear();
        return;
    }
    char buffer[ PathBufferSize ];
    UInt32 position = 0;
    // every arc is drawn in two halves, so no half is ever larger than half a turn
    AppendText( buffer, position, "M" );
    AppendPoint( buffer, position, cx, cy, outer, o0 );
    AppendArc( buffer, position, cx, cy, outer, 0.5f * ( o0 + o1 ), true );
    AppendArc( buffer, position, cx, cy, outer, o1, true );
    AppendText( buffer, position, " L" );
    AppendPoint( buffer, position, cx, cy, inner, i1 );
    AppendArc( buffer, position, cx, cy, inner, 0.5f * ( i0 + i1 ), false );
    AppendArc( buffer, position, cx, cy, inner, i0, false );
    AppendText( buffer, position, " Z" );
    buffer[ position ] = '\0';
    path.Set( buffer, position + 1 );
}

void
Grow( CRect& bounds, const CRect& rect, bool& empty )
{
    if ( rect.IsEmpty() )
        return;
    if ( empty )
    {
        bounds = rect;
        empty = false;
        return;
    }
    const Int32 left = bounds.left < rect.left ? bounds.left : rect.left;
    const Int32 top = bounds.top < rect.top ? bounds.top : rect.top;
    const Int32 right = bounds.Right() > rect.Right() ? bounds.Right() : rect.Right();
    const Int32 bottom = bounds.Bottom() > rect.Bottom() ? bounds.Bottom() : rect.Bottom();
    bounds = CRect( left, top, right - left, bottom - top );
}

CRect
SquareAround( Float32 x, Float32 y, Float32 side )
{
    const Int32 s = Round( side );
    return CRect( Round( x - 0.5f * side ), Round( y - 0.5f * side ), s, s );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRadialLayout::CRadialLayout( void )
    : m_sizes()
    , m_style( RADIALSTYLE_TILE )
    , m_placement( RADIALPLACEMENT_COMPASS8 )
    , m_itemCount( 0 )
    , m_sectorCount( 8 )
    , m_bounds()
    , m_hub()
    , m_subject()
    , m_scale( 1.0f )
    , m_ringRadius( 0.0f )
    , m_itemSide( 0.0f )
    , m_hubRadius( 0.0f )
    , m_wedgeInner( 0.0f )
    , m_wedgeOuter( 0.0f )
    , m_outerLimit( 0.0f )
    , m_portraitLabels( false )
    , m_hasSubject( false )
    , m_moved( false )
    , m_noRoom( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MAX_ITEMS; ++i )
    {
        m_sectorItem[ i ] = -1;
        m_itemSector[ i ] = -1;
        m_labelWidth[ i ] = 0.0f;
        m_labelHeight[ i ] = 0.0f;
        m_labelAlign[ i ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::SetGeometry( const CMenuMetrics::CSizes& sizes, TRadialMenuStyle style, TRadialMenuPlacement placement )
{GUCEF_TRACE;

    m_sizes = sizes;
    m_style = style;
    m_placement = placement;
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::SetItems( const CMenuModel& model, UInt32 closeItemDirection, bool withCloseItem )
{GUCEF_TRACE;

    m_itemCount = model.GetItemCount() < (UInt32) MAX_ITEMS ? model.GetItemCount() : (UInt32) MAX_ITEMS;
    if ( model.GetItemCount() > (UInt32) MAX_ITEMS )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RadialLayout: a ring shows " << (UInt32) MAX_ITEMS << " items at most, the model has " << model.GetItemCount() );

    const Float32 estimatedHeight = m_sizes.Get( CMenuMetrics::CSizes::SIZE_LABEL ) * 1.3f;
    for ( UInt32 i=0; i<MAX_ITEMS; ++i )
    {
        m_sectorItem[ i ] = -1;
        m_itemSector[ i ] = -1;
        m_labelWidth[ i ] = 0.0f;
        m_labelHeight[ i ] = 0.0f;
    }
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        // an estimate until the measured text is set
        const Float32 estimatedWidth = (Float32) model.GetItem( i ).GetLabel().Length() * m_sizes.Get( CMenuMetrics::CSizes::SIZE_LABEL ) * 0.55f;
        const Float32 maxWidth = m_sizes.Get( CMenuMetrics::CSizes::SIZE_LABELMAXWIDTH );
        m_labelWidth[ i ] = estimatedWidth < maxWidth ? estimatedWidth : maxWidth;
        m_labelHeight[ i ] = estimatedHeight;
    }

    if ( RADIALPLACEMENT_EVEN == m_placement )
    {
        // the items in model order clockwise from north, the close item last
        UInt32 count = 0;
        Int32 closeIndex = -1;
        for ( UInt32 i=0; i<m_itemCount; ++i )
        {
            if ( CMenuItem::ROLE_CLOSE == model.GetItem( i ).GetRole() )
            {
                if ( withCloseItem && closeIndex < 0 )
                    closeIndex = (Int32) i;
                continue;
            }
            m_sectorItem[ count ] = (Int32) i;
            m_itemSector[ i ] = (Int32) count;
            ++count;
        }
        if ( closeIndex >= 0 && count < (UInt32) MAX_ITEMS )
        {
            m_sectorItem[ count ] = closeIndex;
            m_itemSector[ closeIndex ] = (Int32) count;
            ++count;
        }
        m_sectorCount = count > 0 ? count : 1;
        return;
    }

    m_sectorCount = 8;
    // the items with a direction of their own first, then the items without a direction, then the close item in what is left
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        const CMenuItem& item = model.GetItem( i );
        if ( CMenuItem::ROLE_CLOSE == item.GetRole() || CMenuItem::COMPASS_AUTO == item.GetDirection() )
            continue;
        const UInt32 sector = (UInt32) item.GetDirection() - 1;
        if ( m_sectorItem[ sector ] >= 0 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RadialLayout: the items " << model.GetItem( (UInt32) m_sectorItem[ sector ] ).GetId() << " and " << item.GetId() << " have the same direction, the second is placed in a free one" );
            continue;
        }
        m_sectorItem[ sector ] = (Int32) i;
        m_itemSector[ i ] = (Int32) sector;
    }
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( UInt32 i=0; i<m_itemCount; ++i )
        {
            if ( m_itemSector[ i ] >= 0 )
                continue;
            const CMenuItem& item = model.GetItem( i );
            const bool isClose = CMenuItem::ROLE_CLOSE == item.GetRole();
            if ( isClose != ( 1 == pass ) )
                continue;
            if ( isClose && !withCloseItem )
                continue;
            UInt32 start = 0;
            if ( isClose && closeItemDirection >= (UInt32) CMenuItem::COMPASS_N && closeItemDirection <= (UInt32) CMenuItem::COMPASS_NW )
                start = closeItemDirection - 1;
            for ( UInt32 step=0; step<8; ++step )
            {
                const UInt32 sector = ( start + step ) % 8;
                if ( m_sectorItem[ sector ] < 0 )
                {
                    m_sectorItem[ sector ] = (Int32) i;
                    m_itemSector[ i ] = (Int32) sector;
                    break;
                }
            }
            if ( m_itemSector[ i ] < 0 )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RadialLayout: no free direction for the item " << item.GetId() );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::SetLabelSizes( UInt32 index, Float32 width, Float32 height )
{GUCEF_TRACE;

    if ( index >= (UInt32) MAX_ITEMS )
        return;
    m_labelWidth[ index ] = width;
    m_labelHeight[ index ] = height;
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::PlaceLabel( UInt32 index )
{GUCEF_TRACE;

    const Float32 w = m_labelWidth[ index ];
    const Float32 h = m_labelHeight[ index ];
    if ( w <= 0.0f || h <= 0.0f )
    {
        m_labelRect[ index ] = CRect();
        return;
    }
    const TPoint dir = DirectionOf( GetItemAngle( index ) );
    Float32 left = 0.0f, top = 0.0f;
    Int32 align = 0;
    if ( RADIALSTYLE_WEDGE == m_style )
    {
        const Float32 px = m_hub.x + ( m_wedgeOuter + LabelGap ) * dir.x;
        const Float32 py = m_hub.y + ( m_wedgeOuter + LabelGap ) * dir.y;
        if ( dir.x > 0.3f )
        {
            left = px;
            align = -1;
        }
        else
        if ( dir.x < -0.3f )
        {
            left = px - w;
            align = 1;
        }
        else
            left = px - 0.5f * w;
        if ( dir.y < -0.3f )
            top = py - h;
        else
        if ( dir.y > 0.3f )
            top = py;
        else
            top = py - 0.5f * h;
    }
    else
    {
        const CRect& item = m_itemRect[ index ];
        const Float32 centreX = (Float32) item.left + 0.5f * (Float32) item.width;
        const Float32 centreY = (Float32) item.top + 0.5f * (Float32) item.height;
        const bool above = m_portraitLabels ? dir.y < -0.38f : ( dir.x > -0.2f && dir.x < 0.2f && dir.y < 0.0f );
        const bool below = m_portraitLabels ? !above : ( dir.x > -0.2f && dir.x < 0.2f && dir.y > 0.0f );
        if ( above )
        {
            left = centreX - 0.5f * w;
            top = (Float32) item.top - LabelGap - h;
        }
        else
        if ( below )
        {
            left = centreX - 0.5f * w;
            top = (Float32) item.Bottom() + LabelGap;
        }
        else
        if ( dir.x > 0.0f )
        {
            left = (Float32) item.Right() + LabelGap;
            top = centreY - 0.5f * h;
            align = -1;
        }
        else
        {
            left = (Float32) item.left - LabelGap - w;
            top = centreY - 0.5f * h;
            align = 1;
        }
    }
    m_labelRect[ index ] = CRect( Round( left ), Round( top ), Round( w ), Round( h ) );
    m_labelAlign[ index ] = align;
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::Compute( const TPoint& hub, Float32 scale )
{GUCEF_TRACE;

    m_hub = hub;
    m_scale = scale;
    m_ringRadius = m_sizes.Get( CMenuMetrics::CSizes::SIZE_RINGRADIUS ) * scale;
    m_itemSide = m_sizes.Get( CMenuMetrics::CSizes::SIZE_ITEM ) * scale * ( RADIALSTYLE_ROUND == m_style ? RoundItemFactor : 1.0f );
    m_hubRadius = 0.5f * m_sizes.Get( CMenuMetrics::CSizes::SIZE_HUBDIAMETER ) * scale;
    m_wedgeInner = m_sizes.Get( CMenuMetrics::CSizes::SIZE_WEDGEINNER ) * scale;
    m_wedgeOuter = m_sizes.Get( CMenuMetrics::CSizes::SIZE_WEDGEOUTER ) * scale;
    if ( RADIALSTYLE_WEDGE == m_style )
        m_outerLimit = m_wedgeOuter + OuterLimitMargin;
    else
        // the corner of a tile is the farthest point of an item
        m_outerLimit = m_ringRadius + 0.5f * m_itemSide * ( RADIALSTYLE_TILE == m_style ? 1.2f : 1.0f ) + OuterLimitMargin;

    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        if ( m_itemSector[ i ] < 0 )
        {
            m_itemRect[ i ] = CRect();
            m_labelRect[ i ] = CRect();
            continue;
        }
        const TPoint dir = DirectionOf( GetItemAngle( i ) );
        if ( RADIALSTYLE_WEDGE == m_style )
        {
            const Float32 middle = 0.5f * ( m_wedgeInner + m_wedgeOuter );
            m_itemRect[ i ] = SquareAround( m_hub.x + middle * dir.x, m_hub.y + middle * dir.y, ( m_wedgeOuter - m_wedgeInner ) * WedgeIconFactor );
        }
        else
        {
            m_itemRect[ i ] = SquareAround( m_hub.x + m_ringRadius * dir.x, m_hub.y + m_ringRadius * dir.y, m_itemSide );
        }
        PlaceLabel( i );
    }
    SeparateLabels();
    ComputeBounds();
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::SeparateLabels( void )
{GUCEF_TRACE;

    // pairs of labels that come closer than the spacing: the one nearer to the vertical axis moves outward in steps of
    // 2 logical pixels; a bounded number of rounds, so a ring of labels that cannot be separated still lays out
    const Int32 half = Round( 0.5f * LabelSpacing );
    const Float32 step = 2.0f;
    for ( UInt32 round=0; round<96; ++round )
    {
        bool moved = false;
        for ( UInt32 i=0; i<m_itemCount; ++i )
        {
            const CRect& a = m_labelRect[ i ];
            if ( m_itemSector[ i ] < 0 || a.IsEmpty() )
                continue;
            // a label on the body of another item moves outward along its own direction
            for ( UInt32 j=0; j<m_itemCount; ++j )
            {
                if ( j == i || m_itemSector[ j ] < 0 || !m_itemRect[ j ].Intersects( a ) )
                    continue;
                const TPoint dir = DirectionOf( GetItemAngle( i ) );
                m_labelRect[ i ].left += Round( dir.x * step );
                m_labelRect[ i ].top += Round( dir.y * step );
                moved = true;
                break;
            }
            for ( UInt32 j=i+1; j<m_itemCount; ++j )
            {
                const CRect& b = m_labelRect[ j ];
                if ( m_itemSector[ j ] < 0 || b.IsEmpty() )
                    continue;
                const CRect grownA( a.left - half, a.top - half, a.width + 2 * half, a.height + 2 * half );
                const CRect grownB( b.left - half, b.top - half, b.width + 2 * half, b.height + 2 * half );
                if ( !grownA.Intersects( grownB ) )
                    continue;
                const TPoint dirA = DirectionOf( GetItemAngle( i ) );
                const TPoint dirB = DirectionOf( GetItemAngle( j ) );
                const bool moveA = fabs( dirA.y ) > fabs( dirB.y ) || ( fabs( dirA.y ) == fabs( dirB.y ) && i > j );
                const UInt32 index = moveA ? i : j;
                const TPoint dir = moveA ? dirA : dirB;
                CRect& label = m_labelRect[ index ];
                label.left += Round( dir.x * step );
                label.top += Round( dir.y * step );
                moved = true;
            }
        }
        if ( !moved )
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::ComputeBounds( void )
{GUCEF_TRACE;

    bool empty = true;
    m_bounds = CRect();
    const Float32 ringExtent = RADIALSTYLE_WEDGE == m_style ? m_wedgeOuter : m_hubRadius;
    Grow( m_bounds, SquareAround( m_hub.x, m_hub.y, 2.0f * ringExtent ), empty );
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        Grow( m_bounds, m_itemRect[ i ], empty );
        Grow( m_bounds, m_labelRect[ i ], empty );
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::Translate( Float32 dx, Float32 dy )
{GUCEF_TRACE;

    const Int32 ix = Round( dx );
    const Int32 iy = Round( dy );
    m_hub.x += (Float32) ix;
    m_hub.y += (Float32) iy;
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        if ( !m_itemRect[ i ].IsEmpty() )
        {
            m_itemRect[ i ].left += ix;
            m_itemRect[ i ].top += iy;
        }
        if ( !m_labelRect[ i ].IsEmpty() )
        {
            m_labelRect[ i ].left += ix;
            m_labelRect[ i ].top += iy;
        }
    }
    m_bounds.left += ix;
    m_bounds.top += iy;
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::Place( const TPoint& subjectPoint, const CRect& safeArea, bool portraitLabels, bool hasSubject )
{GUCEF_TRACE;

    m_subject = subjectPoint;
    m_hasSubject = hasSubject;
    m_portraitLabels = portraitLabels;
    m_noRoom = false;

    const Float32 margin = SafeAreaMargin;
    const Float32 safeLeft = (Float32) safeArea.left + margin;
    const Float32 safeTop = (Float32) safeArea.top + margin;
    const Float32 safeWidth = (Float32) safeArea.width - 2.0f * margin;
    const Float32 safeHeight = (Float32) safeArea.height - 2.0f * margin;

    Float32 scale = 1.0f;
    Compute( subjectPoint, scale );
    for ( UInt32 attempt=0; attempt<4; ++attempt )
    {
        const bool fits = (Float32) m_bounds.width <= safeWidth && (Float32) m_bounds.height <= safeHeight;
        if ( fits )
            break;
        // the labels do not shrink with the ring: shrink a little further than the ratio says and try again
        Float32 ratio = safeWidth / (Float32) m_bounds.width;
        const Float32 ratioY = safeHeight / (Float32) m_bounds.height;
        if ( ratioY < ratio )
            ratio = ratioY;
        scale *= ratio * 0.98f;
        if ( scale < MinFitScale )
            scale = MinFitScale;
        Compute( subjectPoint, scale );
        if ( MinFitScale == scale )
            break;
    }
    if ( (Float32) m_bounds.width > safeWidth || (Float32) m_bounds.height > safeHeight )
        m_noRoom = true;

    // the least move that brings the bounds into the safe area; the shape and the directions stay
    Float32 dx = 0.0f, dy = 0.0f;
    if ( (Float32) m_bounds.left < safeLeft )
        dx = safeLeft - (Float32) m_bounds.left;
    else
    if ( (Float32) m_bounds.Right() > safeLeft + safeWidth )
        dx = safeLeft + safeWidth - (Float32) m_bounds.Right();
    if ( (Float32) m_bounds.top < safeTop )
        dy = safeTop - (Float32) m_bounds.top;
    else
    if ( (Float32) m_bounds.Bottom() > safeTop + safeHeight )
        dy = safeTop + safeHeight - (Float32) m_bounds.Bottom();
    if ( 0.0f != dx || 0.0f != dy )
        Translate( dx, dy );
    m_moved = fabs( m_hub.x - m_subject.x ) >= 0.5f || fabs( m_hub.y - m_subject.y ) >= 0.5f;
    MakeSectorPaths();
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::MakeSectorPaths( void )
{GUCEF_TRACE;

    const CRect box = GetWedgeRect();
    const Float32 cx = m_hub.x - (Float32) box.left;
    const Float32 cy = m_hub.y - (Float32) box.top;
    const Float32 half = GetSectorHalfWidth();
    for ( UInt32 s=0; s<MAX_ITEMS; ++s )
    {
        if ( s >= m_sectorCount || RADIALSTYLE_WEDGE != m_style )
        {
            m_sectorOutline[ s ].Clear();
            m_sectorWell[ s ].Clear();
            m_sectorEdge[ s ].Clear();
            continue;
        }
        const Float32 angle = GetSectorAngle( s );
        MakeSectorPath( cx, cy, m_wedgeInner, m_wedgeOuter, angle - half, angle + half, WedgeGap, m_sectorOutline[ s ] );
        MakeSectorPath( cx, cy, m_wedgeInner + WellInset, m_wedgeOuter - WellInset, angle - half, angle + half, WedgeGap + WellInset, m_sectorWell[ s ] );
        MakeSectorPath( cx, cy, m_wedgeOuter - EdgeBand, m_wedgeOuter, angle - half, angle + half, WedgeGap, m_sectorEdge[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

TRadialMenuStyle
CRadialLayout::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

TRadialMenuPlacement
CRadialLayout::GetPlacement( void ) const
{GUCEF_TRACE;

    return m_placement;
}

/*-------------------------------------------------------------------------*/

UInt32
CRadialLayout::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_itemCount;
}

/*-------------------------------------------------------------------------*/

bool
CRadialLayout::IsItemPlaced( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_itemCount && m_itemSector[ index ] >= 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CRadialLayout::GetSectorCount( void ) const
{GUCEF_TRACE;

    return m_sectorCount;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialLayout::GetSectorItem( UInt32 sector ) const
{GUCEF_TRACE;

    return sector < m_sectorCount ? m_sectorItem[ sector ] : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialLayout::GetItemSector( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_itemCount ? m_itemSector[ index ] : -1;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetSectorAngle( UInt32 sector ) const
{GUCEF_TRACE;

    return TwoPi * (Float32) sector / (Float32) ( m_sectorCount > 0 ? m_sectorCount : 1 );
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetSectorHalfWidth( void ) const
{GUCEF_TRACE;

    return Pi / (Float32) ( m_sectorCount > 0 ? m_sectorCount : 1 );
}

/*-------------------------------------------------------------------------*/

CRadialLayout::TPoint
CRadialLayout::GetHubCentre( void ) const
{GUCEF_TRACE;

    return m_hub;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetHubRadius( void ) const
{GUCEF_TRACE;

    return m_hubRadius;
}

/*-------------------------------------------------------------------------*/

CRadialLayout::TPoint
CRadialLayout::GetSubjectPoint( void ) const
{GUCEF_TRACE;

    return m_subject;
}

/*-------------------------------------------------------------------------*/

bool
CRadialLayout::HasSubject( void ) const
{GUCEF_TRACE;

    return m_hasSubject;
}

/*-------------------------------------------------------------------------*/

bool
CRadialLayout::IsMoved( void ) const
{GUCEF_TRACE;

    return m_moved;
}

/*-------------------------------------------------------------------------*/

bool
CRadialLayout::HasTether( void ) const
{GUCEF_TRACE;

    return m_moved && m_hasSubject;
}

/*-------------------------------------------------------------------------*/

CRadialLayout::TPoint
CRadialLayout::GetTetherStart( void ) const
{GUCEF_TRACE;

    const Float32 dx = m_subject.x - m_hub.x;
    const Float32 dy = m_subject.y - m_hub.y;
    const Float32 length = MATH::Sqrt( dx * dx + dy * dy );
    if ( length < 0.001f )
        return m_hub;
    return TPoint( m_hub.x + dx / length * m_hubRadius, m_hub.y + dy / length * m_hubRadius );
}

/*-------------------------------------------------------------------------*/

CRect
CRadialLayout::GetItemRect( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_itemCount ? m_itemRect[ index ] : CRect();
}

/*-------------------------------------------------------------------------*/

CRect
CRadialLayout::GetLabelRect( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_itemCount ? m_labelRect[ index ] : CRect();
}

/*-------------------------------------------------------------------------*/

Int32
CRadialLayout::GetLabelAlignment( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_itemCount ? m_labelAlign[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetItemAngle( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= m_itemCount || m_itemSector[ index ] < 0 )
        return 0.0f;
    return GetSectorAngle( (UInt32) m_itemSector[ index ] );
}

/*-------------------------------------------------------------------------*/

void
CRadialLayout::GetWedgeOutline( UInt32 index, CString& pathData ) const
{GUCEF_TRACE;

    if ( index >= m_itemCount || m_itemSector[ index ] < 0 )
    {
        pathData.Clear();
        return;
    }
    pathData = m_sectorOutline[ m_itemSector[ index ] ];
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialLayout::GetSectorOutline( UInt32 sector ) const
{GUCEF_TRACE;

    return m_sectorOutline[ sector < (UInt32) MAX_ITEMS ? sector : 0 ];
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialLayout::GetSectorWell( UInt32 sector ) const
{GUCEF_TRACE;

    return m_sectorWell[ sector < (UInt32) MAX_ITEMS ? sector : 0 ];
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialLayout::GetSectorEdge( UInt32 sector ) const
{GUCEF_TRACE;

    return m_sectorEdge[ sector < (UInt32) MAX_ITEMS ? sector : 0 ];
}

/*-------------------------------------------------------------------------*/

CRect
CRadialLayout::GetWedgeRect( void ) const
{GUCEF_TRACE;

    return SquareAround( m_hub.x, m_hub.y, 2.0f * m_wedgeOuter );
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetWedgeInner( void ) const
{GUCEF_TRACE;

    return m_wedgeInner;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetWedgeOuter( void ) const
{GUCEF_TRACE;

    return m_wedgeOuter;
}

/*-------------------------------------------------------------------------*/

CRect
CRadialLayout::GetBounds( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetOuterLimit( void ) const
{GUCEF_TRACE;

    return m_outerLimit;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::GetFitScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

bool
CRadialLayout::IsNoRoom( void ) const
{GUCEF_TRACE;

    return m_noRoom;
}

/*-------------------------------------------------------------------------*/

CRadialLayout::TPoint
CRadialLayout::DirectionOf( Float32 angle )
{GUCEF_TRACE;

    return TPoint( MATH::Sin( MATH::CTRadian< Float32 >( angle ) ), -MATH::Cos( MATH::CTRadian< Float32 >( angle ) ) );
}

/*-------------------------------------------------------------------------*/

Float32
CRadialLayout::AngleOf( Float32 dx, Float32 dy )
{GUCEF_TRACE;

    Float32 angle = MATH::Atan2( dx, -dy ).GetValue();
    if ( angle < 0.0f )
        angle += TwoPi;
    if ( angle >= TwoPi )
        angle -= TwoPi;
    return angle;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
