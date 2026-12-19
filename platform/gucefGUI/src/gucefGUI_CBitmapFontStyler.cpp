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

#include "gucefGUI_CBitmapFontStyler.h"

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

/** Divides a length in atlas pixels by the density, rounded to the nearest whole pixel (halves away from zero) */
Int32
ToLogical( Int32 value, UInt32 density )
{
    if ( density <= 1 )
        return value;
    const Float32 result = (Float32) value / (Float32) density;
    return (Int32) ( result < 0.0f ? result - 0.5f : result + 0.5f );
}

/**
 *  Divides an exact length in atlas pixels (whole pixels plus a fraction) by the density: the whole logical pixels as
 *  ToLogical() rounds them, the rest in 'fraction'
 */
Int32
ToLogicalExact( Int32 value, Float32 valueFraction, UInt32 density, Float32& fraction )
{
    const Float64 exact = ( (Float64) value + (Float64) valueFraction ) / (Float64) density;
    const Int32 result = (Int32) ( exact < 0.0 ? exact - 0.5 : exact + 0.5 );
    fraction = (Float32) ( exact - (Float64) result );
    return result;
}

/** The font with every property of the source except the glyphs and the atlas */
TBitmapFontPtr
CopyProperties( const CBitmapFont& font )
{
    TBitmapFontPtr copy( GUCEF_NEW CBitmapFont( font ) );
    return copy;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

TBitmapFontPtr
CBitmapFontStyler::WithSpacing( const CBitmapFont& font, Int32 extraSpacing )
{GUCEF_TRACE;

    TBitmapFontPtr copy = CopyProperties( font );
    copy->SetSpacing( font.GetSpacing() + extraSpacing );
    return copy;
}

/*-------------------------------------------------------------------------*/

TBitmapFontPtr
CBitmapFontStyler::ToLogicalDensity( const CBitmapFont& font, UInt32 density )
{GUCEF_TRACE;

    TBitmapFontPtr copy = CopyProperties( font );
    if ( density <= 1 )
        return copy;

    const CBitmapFont::TGlyphMap& glyphs = font.GetGlyphs();
    for ( CBitmapFont::TGlyphMap::const_iterator i=glyphs.begin(); i!=glyphs.end(); ++i )
    {
        CBitmapFont::TGlyph glyph = (*i).second;
        glyph.offsetX = ToLogicalExact( glyph.offsetX, glyph.offsetXFraction, density, glyph.offsetXFraction );
        glyph.offsetY = ToLogicalExact( glyph.offsetY, glyph.offsetYFraction, density, glyph.offsetYFraction );
        glyph.advance = ToLogicalExact( glyph.advance, glyph.advanceFraction, density, glyph.advanceFraction );
        copy->SetGlyph( (*i).first, glyph );
    }
    const CBitmapFont::TKerningMap& pairs = font.GetKerningPairs();
    for ( CBitmapFont::TKerningMap::const_iterator k=pairs.begin(); k!=pairs.end(); ++k )
        copy->SetKerning( (UInt32) ( (*k).first >> 32 ), (UInt32) ( (*k).first & 0xFFFFFFFFu ), ToLogical( (*k).second, density ) );
    copy->SetLineHeight( ToLogical( font.GetLineHeight(), density ) );
    copy->SetBaseline( ToLogical( font.GetBaseline(), density ) );
    copy->SetSpacing( ToLogical( font.GetSpacing(), density ) );
    copy->SetDensity( font.GetDensity() * density );
    return copy;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
