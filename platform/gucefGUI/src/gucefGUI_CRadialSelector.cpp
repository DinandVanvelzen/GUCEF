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

#include "gucefGUI_CRadialSelector.h"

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

const Int32 CRadialSelector::HIT_HUB = -1;
const Int32 CRadialSelector::HIT_NEUTRAL = -2;
const Int32 CRadialSelector::HIT_OUTSIDE = -3;
const Float32 CRadialSelector::LabelHitMargin = 4.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = 3.14159265358979f;
const Float32 TwoPi = 6.28318530717959f;
const Float32 DegreesToRadians = 0.0174532925199433f;
const Float32 AngleEpsilon = 0.00001f;

/** The signed difference a - b folded into (-pi, pi] */
Float32
SignedDifference( Float32 a, Float32 b )
{
    Float32 d = a - b;
    while ( d > Pi )
        d -= TwoPi;
    while ( d <= -Pi )
        d += TwoPi;
    return d;
}

bool
ContainsWithMargin( const CRect& rect, Float32 x, Float32 y, Float32 margin )
{
    if ( rect.IsEmpty() )
        return false;
    return x >= (Float32) rect.left - margin && x < (Float32) rect.Right() + margin &&
           y >= (Float32) rect.top - margin && y < (Float32) rect.Bottom() + margin;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRadialSelector::CRadialSelector( void )
    : m_itemCount( 0 )
    , m_sectorCount( 8 )
    , m_sectorHalf( Pi / 8.0f )
    , m_hubX( 0.0f )
    , m_hubY( 0.0f )
    , m_hubRadius( 0.0f )
    , m_outerLimit( 0.0f )
    , m_takeover( 22.5f * DegreesToRadians )
    , m_hysteresis( 8.0f * DegreesToRadians )
    , m_take( 0.5f )
    , m_keep( 0.35f )
    , m_dwellPulses( 2 )
    , m_stickFocus( -1 )
    , m_candidate( -1 )
    , m_candidatePulses( 0 )
    , m_atRest( true )
    , m_released( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CRadialLayout::MAX_ITEMS; ++i )
    {
        m_sectorItem[ i ] = -1;
        m_itemSector[ i ] = -1;
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialSelector::Configure( const CRadialLayout& layout, Float32 angularTakeoverDegrees, Float32 angularHysteresisDegrees )
{GUCEF_TRACE;

    m_itemCount = layout.GetItemCount();
    m_sectorCount = layout.GetSectorCount();
    m_sectorHalf = layout.GetSectorHalfWidth();
    const CRadialLayout::TPoint hub = layout.GetHubCentre();
    m_hubX = hub.x;
    m_hubY = hub.y;
    m_hubRadius = layout.GetHubRadius();
    m_outerLimit = layout.GetOuterLimit();
    m_takeover = ( angularTakeoverDegrees > 0.0f ? angularTakeoverDegrees : 0.0f ) * DegreesToRadians;
    m_hysteresis = ( angularHysteresisDegrees > 0.0f ? angularHysteresisDegrees : 0.0f ) * DegreesToRadians;
    for ( UInt32 i=0; i<CRadialLayout::MAX_ITEMS; ++i )
    {
        m_sectorItem[ i ] = layout.GetSectorItem( i );
        m_itemSector[ i ] = layout.GetItemSector( i );
        m_itemRect[ i ] = layout.GetItemRect( i );
        m_labelRect[ i ] = layout.GetLabelRect( i );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CRadialSelector::AngularDistance( Float32 a, Float32 b )
{GUCEF_TRACE;

    return (Float32) fabs( SignedDifference( a, b ) );
}

/*-------------------------------------------------------------------------*/

bool
CRadialSelector::IsInItemArea( Int32 item, Float32 angle, Float32 extra ) const
{GUCEF_TRACE;

    if ( item < 0 || (UInt32) item >= m_itemCount || m_itemSector[ item ] < 0 )
        return false;
    if ( m_sectorCount <= 1 )
        return true;
    const UInt32 sector = (UInt32) m_itemSector[ item ];
    const Float32 centre = TwoPi * (Float32) sector / (Float32) m_sectorCount;
    const Float32 delta = SignedDifference( angle, centre );
    const UInt32 next = ( sector + 1 ) % m_sectorCount;
    const UInt32 previous = ( sector + m_sectorCount - 1 ) % m_sectorCount;
    const Float32 limitClockwise = m_sectorHalf + ( m_sectorItem[ next ] < 0 ? m_takeover : 0.0f ) + extra;
    const Float32 limitCounterClockwise = m_sectorHalf + ( m_sectorItem[ previous ] < 0 ? m_takeover : 0.0f ) + extra;
    return delta <= limitClockwise + AngleEpsilon && delta >= -limitCounterClockwise - AngleEpsilon;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialSelector::OwnerOf( Float32 angle ) const
{GUCEF_TRACE;

    if ( 0 == m_sectorCount )
        return HIT_NEUTRAL;
    UInt32 sector = (UInt32) floor( ( angle + m_sectorHalf ) / ( 2.0f * m_sectorHalf ) );
    sector %= m_sectorCount;
    if ( m_sectorItem[ sector ] >= 0 )
        return m_sectorItem[ sector ];

    // an empty sector: the neighbours that take it over, the nearest own direction first, then the earlier from north
    Int32 best = HIT_NEUTRAL;
    Float32 bestDistance = 0.0f;
    UInt32 bestSector = 0;
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        if ( m_itemSector[ i ] < 0 || !IsInItemArea( (Int32) i, angle, 0.0f ) )
            continue;
        const UInt32 itemSector = (UInt32) m_itemSector[ i ];
        const Float32 distance = AngularDistance( angle, TwoPi * (Float32) itemSector / (Float32) m_sectorCount );
        if ( HIT_NEUTRAL == best || distance < bestDistance - AngleEpsilon ||
             ( distance <= bestDistance + AngleEpsilon && itemSector < bestSector ) )
        {
            best = (Int32) i;
            bestDistance = distance;
            bestSector = itemSector;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialSelector::SelectPointer( Float32 dx, Float32 dy, Int32 currentFocus ) const
{GUCEF_TRACE;

    const Float32 radius = (Float32) sqrt( dx * dx + dy * dy );
    if ( radius <= m_hubRadius )
        return HIT_HUB;

    // the drawn body and the label of an item are that item, wherever they are
    const Float32 x = m_hubX + dx;
    const Float32 y = m_hubY + dy;
    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( m_itemSector[ i ] >= 0 && ContainsWithMargin( m_itemRect[ i ], x, y, 0.0f ) )
            return (Int32) i;
    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( m_itemSector[ i ] >= 0 && ContainsWithMargin( m_labelRect[ i ], x, y, LabelHitMargin ) )
            return (Int32) i;
    if ( radius > m_outerLimit )
        return HIT_OUTSIDE;

    const Float32 angle = CRadialLayout::AngleOf( dx, dy );
    const Int32 owner = OwnerOf( angle );
    if ( owner != currentFocus && IsInItemArea( currentFocus, angle, m_hysteresis ) )
        return currentFocus;
    return owner;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialSelector::SelectNearest( Float32 dx, Float32 dy ) const
{GUCEF_TRACE;

    if ( 0.0f == dx && 0.0f == dy )
        return -1;
    const Float32 angle = CRadialLayout::AngleOf( dx, dy );
    Int32 best = -1;
    Float32 bestDistance = 0.0f;
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        if ( m_itemSector[ i ] < 0 )
            continue;
        const Float32 distance = AngularDistance( angle, TwoPi * (Float32) m_itemSector[ i ] / (Float32) m_sectorCount );
        if ( best < 0 || distance < bestDistance - AngleEpsilon ||
             ( distance <= bestDistance + AngleEpsilon && m_itemSector[ i ] < m_itemSector[ best ] ) )
        {
            best = (Int32) i;
            bestDistance = distance;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialSelector::SelectStick( const INPUT::CInputAxisSample& sample )
{GUCEF_TRACE;

    const Float32 magnitude = sample.GetProcessedMagnitude();
    if ( sample.IsReleasing() )
    {
        // a stick that is let go never moves the focus
        m_released = true;
        if ( magnitude < m_keep )
            m_atRest = true;
        m_candidate = -1;
        m_candidatePulses = 0;
        return m_stickFocus;
    }
    if ( magnitude < m_keep )
    {
        m_atRest = true;
        m_released = false;
        m_candidate = -1;
        m_candidatePulses = 0;
        return m_stickFocus;
    }

    Int32 target = SelectNearest( sample.GetProcessedX(), sample.GetProcessedY() );
    if ( m_atRest )
    {
        if ( magnitude < m_take )
            return m_stickFocus;
        m_atRest = false;
        if ( !m_released && target >= 0 )
        {
            // from rest with a rising magnitude: at once
            m_stickFocus = target;
            m_candidate = -1;
            m_candidatePulses = 0;
            return m_stickFocus;
        }
    }
    if ( target < 0 )
        return m_stickFocus;
    if ( m_stickFocus >= 0 && (UInt32) m_stickFocus < m_itemCount && target != m_stickFocus && m_itemSector[ m_stickFocus ] >= 0 )
    {
        // the focus stays until the direction is the hysteresis past the border between the two
        const Float32 angle = CRadialLayout::AngleOf( sample.GetProcessedX(), sample.GetProcessedY() );
        const Float32 current = AngularDistance( angle, TwoPi * (Float32) m_itemSector[ m_stickFocus ] / (Float32) m_sectorCount );
        const Float32 wanted = AngularDistance( angle, TwoPi * (Float32) m_itemSector[ target ] / (Float32) m_sectorCount );
        if ( current - wanted <= 2.0f * m_hysteresis )
            target = m_stickFocus;
    }
    if ( target == m_stickFocus )
    {
        m_candidate = -1;
        m_candidatePulses = 0;
        return m_stickFocus;
    }
    if ( target == m_candidate )
        ++m_candidatePulses;
    else
    {
        m_candidate = target;
        m_candidatePulses = 1;
    }
    if ( m_candidatePulses >= m_dwellPulses )
    {
        m_stickFocus = target;
        m_candidate = -1;
        m_candidatePulses = 0;
        m_released = false;
    }
    return m_stickFocus;
}

/*-------------------------------------------------------------------------*/

void
CRadialSelector::ResetStick( Int32 focus )
{GUCEF_TRACE;

    m_stickFocus = focus;
    m_candidate = -1;
    m_candidatePulses = 0;
    m_atRest = true;
    m_released = false;
}

/*-------------------------------------------------------------------------*/

bool
CRadialSelector::IsStickAtRest( void ) const
{GUCEF_TRACE;

    return m_atRest;
}

/*-------------------------------------------------------------------------*/

void
CRadialSelector::SetStickThresholds( Float32 take, Float32 keep )
{GUCEF_TRACE;

    m_take = take;
    m_keep = keep < take ? keep : take;
}

/*-------------------------------------------------------------------------*/

void
CRadialSelector::SetStickDwellPulses( UInt32 pulses )
{GUCEF_TRACE;

    m_dwellPulses = pulses > 0 ? pulses : 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
