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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_STextEffects.h"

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

namespace {

/** The exact bits of a number, as text: a key must tell numbers apart that differ by the last bit */
void
AppendNumber( CORE::CString& key, Float64 value )
{
    union { Float64 number; UInt64 bits; } u;
    u.number = value;
    key += CORE::UInt64ToString( u.bits );
    key += ',';
}

void
AppendColour( CORE::CString& key, const SRgba8& colour )
{
    key += CORE::UInt32ToString( ( (UInt32) colour.r << 24 ) | ( (UInt32) colour.g << 16 ) | ( (UInt32) colour.b << 8 ) | (UInt32) colour.a );
    key += ',';
}

bool
SameColour( const SRgba8& a, const SRgba8& b )
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

}

/*-------------------------------------------------------------------------*/

STextEffects::STextEffects( void )
    : fillColour( 255, 255, 255, 255 ) ,
      hasShadow( false )               ,
      shadowOffsetX( 0.0 )             ,
      shadowOffsetY( 0.0 )             ,
      shadowBlur( 0.0 )                ,
      shadowColour( 0, 0, 0, 128 )     ,
      outlineWidth( 0.0 )              ,
      outlineColour( 0, 0, 0, 255 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
STextEffects::HasEffects( void ) const
{GUCEF_TRACE;

    return hasShadow || outlineWidth > 0.0;
}

/*-------------------------------------------------------------------------*/

void
STextEffects::GetReach( Float64& left, Float64& top, Float64& right, Float64& bottom ) const
{GUCEF_TRACE;

    const Float64 outline = outlineWidth > 0.0 ? outlineWidth : 0.0;
    left = top = right = bottom = outline;
    if ( hasShadow )
    {
        const Float64 soft = shadowBlur > 0.0 ? 3.0 * shadowBlur : 0.0;
        const Float64 reach = outline + soft;
        const Float64 l = reach - shadowOffsetX;
        const Float64 r = reach + shadowOffsetX;
        const Float64 t = reach - shadowOffsetY;
        const Float64 b = reach + shadowOffsetY;
        if ( l > left ) left = l;
        if ( r > right ) right = r;
        if ( t > top ) top = t;
        if ( b > bottom ) bottom = b;
    }
}

/*-------------------------------------------------------------------------*/

void
STextEffects::AppendKey( CORE::CString& key ) const
{GUCEF_TRACE;

    AppendColour( key, fillColour );
    key += hasShadow ? 'S' : 's';
    if ( hasShadow )
    {
        AppendNumber( key, shadowOffsetX );
        AppendNumber( key, shadowOffsetY );
        AppendNumber( key, shadowBlur );
        AppendColour( key, shadowColour );
    }
    AppendNumber( key, outlineWidth );
    if ( outlineWidth > 0.0 )
        AppendColour( key, outlineColour );
}

/*-------------------------------------------------------------------------*/

bool
STextEffects::operator==( const STextEffects& other ) const
{GUCEF_TRACE;

    if ( !SameColour( fillColour, other.fillColour ) || hasShadow != other.hasShadow || outlineWidth != other.outlineWidth )
        return false;
    if ( hasShadow && ( shadowOffsetX != other.shadowOffsetX || shadowOffsetY != other.shadowOffsetY || shadowBlur != other.shadowBlur || !SameColour( shadowColour, other.shadowColour ) ) )
        return false;
    return outlineWidth <= 0.0 || SameColour( outlineColour, other.outlineColour );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
