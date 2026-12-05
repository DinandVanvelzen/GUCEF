/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CGradient.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGradient::CGradient( void )
    : m_stops()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGradient::~CGradient()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGradient::Clear( void )
{GUCEF_TRACE;

    m_stops.clear();
}

/*-------------------------------------------------------------------------*/

void
CGradient::AddStop( Float32 offset, const SRgba8& colour )
{GUCEF_TRACE;

    if ( !( offset > 0.0f ) ) offset = 0.0f;
    if ( offset > 1.0f ) offset = 1.0f;
    // kept sorted by offset; a stop goes after those with an equal offset
    size_t at = m_stops.size();
    while ( at > 0 && m_stops[ at - 1 ].offset > offset )
        --at;
    m_stops.insert( m_stops.begin() + at, SGradientStop( offset, colour ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGradient::GetStopCount( void ) const
{
    return (UInt32) m_stops.size();
}

/*-------------------------------------------------------------------------*/

const SGradientStop&
CGradient::GetStop( UInt32 index ) const
{
    static const SGradientStop none;
    return index < m_stops.size() ? m_stops[ index ] : none;
}

/*-------------------------------------------------------------------------*/

void
CGradient::BuildTable( UInt16* table, Float32 opacity ) const
{GUCEF_TRACE;

    const UInt32 size = TableSize();
    if ( !( opacity > 0.0f ) ) opacity = 0.0f;
    if ( opacity > 1.0f ) opacity = 1.0f;
    if ( m_stops.empty() )
    {
        for ( UInt32 i=0; i<size * 4; ++i )
            table[ i ] = 0;
        return;
    }
    // the stops as premultiplied values 0 .. 1
    const size_t count = m_stops.size();
    GUCEF::vector< Float32 > premultiplied( count * 4 );
    for ( size_t s=0; s<count; ++s )
    {
        const Float32 alpha = (Float32) m_stops[ s ].colour.a / 255.0f;
        premultiplied[ s * 4 + 0 ] = (Float32) m_stops[ s ].colour.r / 255.0f * alpha;
        premultiplied[ s * 4 + 1 ] = (Float32) m_stops[ s ].colour.g / 255.0f * alpha;
        premultiplied[ s * 4 + 2 ] = (Float32) m_stops[ s ].colour.b / 255.0f * alpha;
        premultiplied[ s * 4 + 3 ] = alpha;
    }
    size_t segment = 0;     // the stop at or before the offset
    for ( UInt32 i=0; i<size; ++i )
    {
        const Float32 t = (Float32) i / (Float32) ( size - 1 );
        while ( segment + 1 < count && m_stops[ segment + 1 ].offset <= t )
            ++segment;
        Float32 value[ 4 ];
        if ( t <= m_stops[ 0 ].offset || segment + 1 >= count )
        {
            // before the first stop and after the last: the end colour
            const size_t end = t <= m_stops[ 0 ].offset ? 0 : count - 1;
            for ( UInt32 c=0; c<4; ++c )
                value[ c ] = premultiplied[ end * 4 + c ];
        }
        else
        {
            const Float32 from = m_stops[ segment ].offset, to = m_stops[ segment + 1 ].offset;
            const Float32 f = to > from ? ( t - from ) / ( to - from ) : 1.0f;
            for ( UInt32 c=0; c<4; ++c )
                value[ c ] = premultiplied[ segment * 4 + c ] + ( premultiplied[ ( segment + 1 ) * 4 + c ] - premultiplied[ segment * 4 + c ] ) * f;
        }
        for ( UInt32 c=0; c<4; ++c )
        {
            const Float32 v = value[ c ] * opacity * 65535.0f + 0.5f;
            table[ i * 4 + c ] = (UInt16) ( v > 65535.0f ? 65535.0f : v );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
