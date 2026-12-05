/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMANGUI_CAccentColour.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CAccentColour::MinimumTextContrast = 4.5f;
const Float32 CAccentColour::MinimumShapeContrast = 3.0f;

/*-------------------------------------------------------------------------*/

CAccentColour::CAccentColour( void )
    : m_colour( 0, 0, 0, 255 )
    , m_isSet( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAccentColour::CAccentColour( const GUI::CColour& colour )
    : m_colour( colour )
    , m_isSet( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAccentColour::CAccentColour( const CAccentColour& src )
    : m_colour( src.m_colour )
    , m_isSet( src.m_isSet )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAccentColour::~CAccentColour()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAccentColour&
CAccentColour::operator=( const CAccentColour& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_colour = src.m_colour;
        m_isSet = src.m_isSet;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CAccentColour::IsSet( void ) const
{GUCEF_TRACE;

    return m_isSet;
}

/*-------------------------------------------------------------------------*/

bool
CAccentColour::SetFromText( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
    {
        Clear();
        return true;
    }
    GUI::CColour colour;
    if ( !GUI::CColour::FromString( text, colour ) )
        return false;

    // an accent is a solid colour: a translucent fill would let the surface change what the contrast is
    colour.a = 255;
    m_colour = colour;
    m_isSet = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAccentColour::SetColour( const GUI::CColour& colour )
{GUCEF_TRACE;

    m_colour = colour;
    m_colour.a = 255;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

void
CAccentColour::Clear( void )
{GUCEF_TRACE;

    m_colour = GUI::CColour( 0, 0, 0, 255 );
    m_isSet = false;
}

/*-------------------------------------------------------------------------*/

const GUI::CColour&
CAccentColour::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

Float32
CAccentColour::GetLuminance( const GUI::CColour& colour )
{GUCEF_TRACE;

    const double channels[ 3 ] = { colour.r / 255.0, colour.g / 255.0, colour.b / 255.0 };
    double linear[ 3 ];
    for ( int i=0; i<3; ++i )
        linear[ i ] = channels[ i ] <= 0.03928 ? channels[ i ] / 12.92 : pow( ( channels[ i ] + 0.055 ) / 1.055, 2.4 );
    return (Float32) ( 0.2126 * linear[ 0 ] + 0.7152 * linear[ 1 ] + 0.0722 * linear[ 2 ] );
}

/*-------------------------------------------------------------------------*/

Float32
CAccentColour::GetContrastRatio( const GUI::CColour& first, const GUI::CColour& second )
{GUCEF_TRACE;

    Float32 a = GetLuminance( first );
    Float32 b = GetLuminance( second );
    if ( a < b )
    {
        const Float32 swap = a;
        a = b;
        b = swap;
    }
    return ( a + 0.05f ) / ( b + 0.05f );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetReadableTextColour( const GUI::CColour& background )
{GUCEF_TRACE;

    const GUI::CColour white( 255, 255, 255, 255 );
    const GUI::CColour black( 0, 0, 0, 255 );
    return GetContrastRatio( background, white ) >= GetContrastRatio( background, black ) ? white : black;
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetFocusRingColour( const GUI::CColour& surface )
{GUCEF_TRACE;

    return GetReadableTextColour( surface );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::Mix( const GUI::CColour& first, const GUI::CColour& second, Float32 part )
{GUCEF_TRACE;

    if ( part < 0.0f )
        part = 0.0f;
    if ( part > 1.0f )
        part = 1.0f;
    GUI::CColour mixed;
    mixed.r = (UInt8) ( first.r + ( second.r - (Float32) first.r ) * part + 0.5f );
    mixed.g = (UInt8) ( first.g + ( second.g - (Float32) first.g ) * part + 0.5f );
    mixed.b = (UInt8) ( first.b + ( second.b - (Float32) first.b ) * part + 0.5f );
    mixed.a = first.a;
    return mixed;
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetTextColour( void ) const
{GUCEF_TRACE;

    return GetReadableTextColour( m_colour );
}

/*-------------------------------------------------------------------------*/

Float32
CAccentColour::GetTextContrast( void ) const
{GUCEF_TRACE;

    return GetContrastRatio( m_colour, GetTextColour() );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetHoverColour( void ) const
{GUCEF_TRACE;

    // away from the text colour: dark text makes the fill lighter, light text makes it darker, so the contrast rises
    const GUI::CColour text = GetTextColour();
    const GUI::CColour away = text.r > 127 ? GUI::CColour( 0, 0, 0, 255 ) : GUI::CColour( 255, 255, 255, 255 );
    return Mix( m_colour, away, 0.18f );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetPressedColour( void ) const
{GUCEF_TRACE;

    const GUI::CColour text = GetTextColour();
    const GUI::CColour away = text.r > 127 ? GUI::CColour( 0, 0, 0, 255 ) : GUI::CColour( 255, 255, 255, 255 );
    return Mix( m_colour, away, 0.32f );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetDisabledColour( void ) const
{GUCEF_TRACE;

    return Mix( m_colour, GUI::CColour( 48, 51, 58, 255 ), 0.82f );
}

/*-------------------------------------------------------------------------*/

GUI::CColour
CAccentColour::GetBarColour( const GUI::CColour& trackColour ) const
{GUCEF_TRACE;

    GUI::CColour bar = m_colour;
    const GUI::CColour lift = GetLuminance( trackColour ) > 0.5f ? GUI::CColour( 0, 0, 0, 255 ) : GUI::CColour( 255, 255, 255, 255 );
    for ( UInt32 step=0; step<20 && GetContrastRatio( bar, trackColour ) < MinimumShapeContrast; ++step )
        bar = Mix( bar, lift, 0.15f );
    return bar;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
