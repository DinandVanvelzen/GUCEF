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

#include "gucefGUI_CTickerStrip.h"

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

/** More copies of a strip than this are never placed: a strip that short is an error of the application */
const UInt32 MaxCopies = 256;

/** Pixels per notch of the wheel when no step is set */
const Int32 DefaultScrollStep = 48;

Float32
FloorF( Float32 value )
{
    Float32 truncated = (Float32)(Int32) value;
    return truncated > value ? truncated - 1.0f : truncated;
}

Int32
RoundF( Float32 value )
{
    return (Int32) FloorF( value + 0.5f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTickerStrip::CTickerStrip( void )
    : m_direction( DIRECTION_LEFT )
    , m_speed( 0.0f )
    , m_loop( false )
    , m_spacing( 0 )
    , m_reducedMotion( false )
    , m_paused( false )
    , m_scrollStep( 0 )
    , m_viewport()
    , m_lineHeight( 1 )
    , m_lengths()
    , m_strip( 0 )
    , m_offset( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTickerStrip::~CTickerStrip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetDirection( EDirection direction )
{GUCEF_TRACE;

    m_direction = direction;
}

/*-------------------------------------------------------------------------*/

CTickerStrip::EDirection
CTickerStrip::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::IsVertical( void ) const
{GUCEF_TRACE;

    return DIRECTION_UP == m_direction || DIRECTION_DOWN == m_direction;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetSpeed( Float32 pixelsPerSecond )
{GUCEF_TRACE;

    m_speed = pixelsPerSecond;
}

/*-------------------------------------------------------------------------*/

Float32
CTickerStrip::GetSpeed( void ) const
{GUCEF_TRACE;

    return m_speed;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetLoop( bool loop )
{GUCEF_TRACE;

    m_loop = loop;
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::GetLoop( void ) const
{GUCEF_TRACE;

    return m_loop;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetSpacing( Int32 spacing )
{GUCEF_TRACE;

    const Int32 newSpacing = spacing < 0 ? 0 : spacing;
    if ( newSpacing == m_spacing )
        return;
    // the strip length holds a gap between every two items
    if ( !m_lengths.empty() )
        m_strip += ( newSpacing - m_spacing ) * (Int32)( m_lengths.size() - 1 );
    m_spacing = newSpacing;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetSpacing( void ) const
{GUCEF_TRACE;

    return m_spacing;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetReducedMotion( bool reducedMotion )
{GUCEF_TRACE;

    m_reducedMotion = reducedMotion;
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::IsMotionReduced( void ) const
{GUCEF_TRACE;

    return m_reducedMotion;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetPaused( bool paused )
{GUCEF_TRACE;

    m_paused = paused;
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::GetPaused( void ) const
{GUCEF_TRACE;

    return m_paused;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetScrollStep( Int32 step )
{GUCEF_TRACE;

    m_scrollStep = step;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetScrollStep( void ) const
{GUCEF_TRACE;

    return m_scrollStep > 0 ? m_scrollStep : DefaultScrollStep;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetViewport( const CRect& viewport )
{GUCEF_TRACE;

    m_viewport = viewport;
    if ( m_viewport.width < 0 )
        m_viewport.width = 0;
    if ( m_viewport.height < 0 )
        m_viewport.height = 0;
}

/*-------------------------------------------------------------------------*/

const CRect&
CTickerStrip::GetViewport( void ) const
{GUCEF_TRACE;

    return m_viewport;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetViewportLength( void ) const
{GUCEF_TRACE;

    return IsVertical() ? m_viewport.height : m_viewport.width;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetLineHeight( Int32 lineHeight )
{GUCEF_TRACE;

    m_lineHeight = lineHeight < 1 ? 1 : lineHeight;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetLineHeight( void ) const
{GUCEF_TRACE;

    return m_lineHeight;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::ClearItems( void )
{GUCEF_TRACE;

    m_lengths.clear();
    m_strip = 0;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::AddItem( Int32 length )
{GUCEF_TRACE;

    const Int32 itemLength = length < 0 ? 0 : length;
    m_strip += ( m_lengths.empty() ? 0 : m_spacing ) + itemLength;
    m_lengths.push_back( itemLength );
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::SetItemLength( UInt32 index, Int32 length )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_lengths.size() )
        return false;
    const Int32 itemLength = length < 0 ? 0 : length;
    m_strip += itemLength - m_lengths[ index ];
    m_lengths[ index ] = itemLength;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetItemLength( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_lengths.size() ? m_lengths[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTickerStrip::GetItemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_lengths.size();
}

/*-------------------------------------------------------------------------*/

Float32
CTickerStrip::GetOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::SetOffset( Float32 offset )
{GUCEF_TRACE;

    m_offset = offset;
    NormalizeOffset();
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::NormalizeOffset( void )
{GUCEF_TRACE;

    if ( m_loop )
    {
        const Int32 cycle = GetCycleLength();
        if ( cycle > 0 )
            m_offset -= (Float32) cycle * FloorF( m_offset / (Float32) cycle );
        else
            m_offset = 0.0f;
        return;
    }
    const Float32 end = (Float32)( GetViewportLength() + m_strip );
    if ( m_offset > end )
        m_offset = end;
    if ( m_offset < 0.0f )
        m_offset = 0.0f;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetStripLength( void ) const
{GUCEF_TRACE;

    return m_strip;
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetCycleLength( void ) const
{GUCEF_TRACE;

    if ( m_lengths.empty() )
        return 0;
    return m_strip + m_spacing;
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::IsFinished( void ) const
{GUCEF_TRACE;

    if ( m_loop || m_lengths.empty() )
        return false;
    return m_offset >= (Float32)( GetViewportLength() + m_strip );
}

/*-------------------------------------------------------------------------*/

bool
CTickerStrip::IsStill( void ) const
{GUCEF_TRACE;

    return m_paused || m_reducedMotion || m_speed <= 0.0f || IsFinished();
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::Update( UInt32 deltaInMs )
{GUCEF_TRACE;

    // a frame this long was not drawn: the time of it is not the time of the strip
    if ( deltaInMs >= (UInt32) MAX_UPDATE_STEP_MS || IsStill() )
        return;
    m_offset += m_speed * (Float32) deltaInMs / 1000.0f;
    NormalizeOffset();
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::ScrollByWheel( Int32 notches )
{GUCEF_TRACE;

    if ( m_lengths.empty() || 0 == notches )
        return;
    const bool forwards = DIRECTION_LEFT == m_direction || DIRECTION_UP == m_direction;
    SetOffset( m_offset + (Float32)( forwards ? -notches : notches ) * (Float32) GetScrollStep() );
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::Place( TPlacedItemVector* items, bool hitTest, Int32 x, Int32 y ) const
{GUCEF_TRACE;

    if ( m_lengths.empty() )
        return -1;

    const bool vertical = IsVertical();
    const Int32 viewportLength = GetViewportLength();
    const Int32 cycle = m_strip + m_spacing;
    const bool forwards = DIRECTION_LEFT == m_direction || DIRECTION_UP == m_direction;

    // where the first item of the strip starts, along the direction of the viewport
    Int32 start = 0;
    UInt32 copies = 1;
    if ( m_loop && cycle > 0 )
    {
        const Int32 wrapped = RoundF( m_offset );
        start = forwards ? -wrapped : wrapped - cycle;
        copies = (UInt32)( ( viewportLength - start ) / cycle ) + 2;
        if ( copies > MaxCopies )
            copies = MaxCopies;
    }
    else
    {
        start = forwards ? viewportLength - RoundF( m_offset ) : -m_strip + RoundF( m_offset );
    }

    const UInt32 count = (UInt32) m_lengths.size();
    for ( UInt32 k=0; k<copies; ++k )
    {
        Int32 at = start + (Int32) k * cycle;
        for ( UInt32 i=0; i<count; ++i )
        {
            const Int32 length = m_lengths[ i ];
            if ( at + length > 0 && at < viewportLength )
            {
                CRect rect;
                if ( vertical )
                    rect = CRect( m_viewport.left, m_viewport.top + at, m_viewport.width, length );
                else
                    rect = CRect( m_viewport.left + at, m_viewport.top + ( m_viewport.height - m_lineHeight ) / 2, length, m_lineHeight );
                if ( GUCEF_NULL != items )
                    items->push_back( CTickerPlacedItem( i, rect, CRect(), rect ) );
                if ( hitTest && rect.Contains( x, y ) )
                    return (Int32) i;
            }
            at += length + m_spacing;
        }
        if ( !m_loop )
            break;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CTickerStrip::GetPlacedItems( TPlacedItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    Place( &items, false, 0, 0 );
}

/*-------------------------------------------------------------------------*/

Int32
CTickerStrip::GetItemAt( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    if ( !m_viewport.Contains( x, y ) )
        return -1;
    return Place( GUCEF_NULL, true, x, y );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
