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

#include <math.h>

#include "gucefVECTORGFX_CTextLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The glyph of a code point as the layout needs it */
struct SGlyph
{
    CShapePath outline;
    Float64 advance;
    bool visible;
};

typedef GUCEF::map< UInt32, SGlyph > TGlyphCache;

const SGlyph*
GlyphOf( const CGlyphOutlineFont& font, UInt32 codePoint, TGlyphCache& cache )
{
    TGlyphCache::iterator i = cache.find( codePoint );
    if ( i != cache.end() )
        return &i->second;
    SGlyph glyph;
    glyph.advance = 0.0;
    if ( !font.GetGlyph( codePoint, glyph.outline, glyph.advance ) )
        return GUCEF_NULL;
    glyph.visible = !glyph.outline.IsEmpty();
    return &( cache[ codePoint ] = glyph );
}

/** One line: the code points it has, from 'first' up to 'last' (not including) */
struct SLine
{
    UInt32 first;
    UInt32 last;
    Float64 width;
};

/** The width of the code points [ first, last ) in ems: advances, kerning and the spacing behind all but the last */
Float64
WidthOf( const CGlyphOutlineFont& font, const GUCEF::vector< UInt32 >& cp, UInt32 first, UInt32 last, Float64 spacing, bool kerning, TGlyphCache& cache )
{
    Float64 width = 0.0;
    for ( UInt32 i=first; i<last; ++i )
    {
        const SGlyph* glyph = GlyphOf( font, cp[ i ], cache );
        if ( GUCEF_NULL == glyph )
            continue;
        width += glyph->advance;
        if ( i + 1 < last )
        {
            width += spacing;
            if ( kerning )
                width += font.GetKerning( cp[ i ], cp[ i + 1 ] );
        }
    }
    return width;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTextLayout::DecodeUtf8( const char* text, UInt32 byteLength, GUCEF::vector< UInt32 >& codePoints )
{GUCEF_TRACE;

    UInt32 i = 0;
    while ( i < byteLength )
    {
        const UInt8 b = (UInt8) text[ i ];
        UInt32 extra = 0, value = 0, minimum = 0;
        if ( b < 0x80 )                 { value = b; extra = 0; minimum = 0; }
        else if ( ( b & 0xE0 ) == 0xC0 ) { value = b & 0x1F; extra = 1; minimum = 0x80; }
        else if ( ( b & 0xF0 ) == 0xE0 ) { value = b & 0x0F; extra = 2; minimum = 0x800; }
        else if ( ( b & 0xF8 ) == 0xF0 ) { value = b & 0x07; extra = 3; minimum = 0x10000; }
        else { codePoints.push_back( 0xFFFD ); ++i; continue; }
        bool valid = 0 == extra || i + extra < byteLength;
        for ( UInt32 k=1; valid && k<=extra; ++k )
        {
            const UInt8 c = (UInt8) text[ i + k ];
            if ( ( c & 0xC0 ) != 0x80 )
                valid = false;
            else
                value = ( value << 6 ) | ( c & 0x3F );
        }
        if ( !valid || value < minimum || value > 0x10FFFF || ( value >= 0xD800 && value <= 0xDFFF ) )
        {
            codePoints.push_back( 0xFFFD );
            ++i;
            continue;
        }
        codePoints.push_back( value );
        i += extra + 1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTextLayout::Layout( const CGlyphOutlineFont& font, const CORE::CString& text, const STextLayoutOptions& options, STextLayoutResult& result )
{GUCEF_TRACE;

    result = STextLayoutResult();
    if ( !( options.size > 0.0 ) )
        return false;
    const SGlyphFontMetrics metrics = font.GetMetrics();
    result.lineAdvance = metrics.GetLineHeight() * options.lineHeight * options.size;
    result.firstBaseline = metrics.ascent * options.size;
    result.capHeight = metrics.capHeight * options.size;

    GUCEF::vector< UInt32 > cp;
    DecodeUtf8( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, cp );

    TGlyphCache cache;
    const Float64 boxEms = options.boxWidth > 0.0 ? options.boxWidth / options.size : 0.0;
    const Float64 space = options.letterSpacing;

    // the lines: cut at the line feeds, then at the spaces where a word no longer fits
    GUCEF::vector< SLine > lines;
    UInt32 start = 0;
    const UInt32 count = (UInt32) cp.size();
    while ( start <= count )
    {
        UInt32 end = start;
        while ( end < count && 10 != cp[ end ] )
            ++end;
        // the paragraph [ start, end )
        if ( boxEms <= 0.0 )
        {
            SLine line;
            line.first = start;
            line.last = end;
            line.width = WidthOf( font, cp, start, end, space, options.kerning, cache );
            lines.push_back( line );
        }
        else
        {
            UInt32 lineStart = start;
            bool firstLine = true;
            while ( firstLine || lineStart < end )
            {
                firstLine = false;
                // the longest run of whole words that fits
                UInt32 fit = lineStart;
                UInt32 position = lineStart;
                while ( position < end )
                {
                    UInt32 wordStart = position;
                    while ( wordStart < end && 32 == cp[ wordStart ] )
                        ++wordStart;
                    if ( wordStart >= end )
                        break;
                    UInt32 wordEnd = wordStart;
                    while ( wordEnd < end && 32 != cp[ wordEnd ] )
                        ++wordEnd;
                    if ( WidthOf( font, cp, lineStart, wordEnd, space, options.kerning, cache ) > boxEms )
                        break;
                    fit = wordEnd;
                    position = wordEnd;
                }
                if ( fit == lineStart && lineStart < end )
                {
                    // the first word is wider than the box: it is cut where it no longer fits (at least one glyph is kept)
                    UInt32 cut = lineStart + 1;
                    while ( cut < end && 32 != cp[ cut ] && WidthOf( font, cp, lineStart, cut + 1, space, options.kerning, cache ) <= boxEms )
                        ++cut;
                    fit = cut;
                }
                // the spaces at the end of a line do not count
                UInt32 shown = fit;
                while ( shown > lineStart && 32 == cp[ shown - 1 ] )
                    --shown;
                SLine line;
                line.first = lineStart;
                line.last = shown;
                line.width = WidthOf( font, cp, lineStart, shown, space, options.kerning, cache );
                lines.push_back( line );
                lineStart = fit;
                while ( lineStart < end && 32 == cp[ lineStart ] )
                    ++lineStart;
            }
        }
        if ( end >= count )
            break;
        start = end + 1;
    }

    Float64 widest = 0.0;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        if ( lines[ l ].width > widest )
            widest = lines[ l ].width;
    }
    const Float64 blockWidth = boxEms > 0.0 ? boxEms : widest;

    for ( size_t l=0; l<lines.size(); ++l )
    {
        Float64 offset = 0.0;
        if ( TEXTALIGN_CENTER == options.align )
            offset = ( blockWidth - lines[ l ].width ) / 2.0;
        else
        if ( TEXTALIGN_RIGHT == options.align )
            offset = blockWidth - lines[ l ].width;
        Float64 pen = offset;
        const Float64 baseline = result.firstBaseline + (Float64) l * result.lineAdvance;
        for ( UInt32 i=lines[ l ].first; i<lines[ l ].last; ++i )
        {
            const SGlyph* glyph = GlyphOf( font, cp[ i ], cache );
            if ( GUCEF_NULL == glyph )
                continue;
            if ( glyph->visible )
            {
                CShapePath placed( glyph->outline );
                placed.Transform( SAffine2D::Translation( pen * options.size, baseline ).Multiply( SAffine2D::Scaling( options.size, options.size ) ) );
                result.outline.Append( placed );
            }
            pen += glyph->advance + space;
            if ( options.kerning && i + 1 < lines[ l ].last )
                pen += font.GetKerning( cp[ i ], cp[ i + 1 ] );
        }
    }
    result.lineCount = (UInt32) lines.size();
    result.width = blockWidth * options.size;
    result.height = (Float64) lines.size() * result.lineAdvance;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CTextLayout::MeasureWidth( const CGlyphOutlineFont& font, const CORE::CString& text, Float64 size, Float64 letterSpacing, bool kerning )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > cp;
    DecodeUtf8( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, cp );
    TGlyphCache cache;
    return WidthOf( font, cp, 0, (UInt32) cp.size(), letterSpacing, kerning, cache ) * size;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
