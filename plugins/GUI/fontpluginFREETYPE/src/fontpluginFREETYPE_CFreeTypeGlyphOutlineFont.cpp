/*
 *  fontpluginFREETYPE: GUCEF GUI plugin that rasterizes TrueType and OpenType fonts with FreeType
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

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
#include FT_TRUETYPE_TABLES_H

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "fontpluginFREETYPE_CFreeTypeGlyphOutlineFont.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace FONTPLUGINFREETYPE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** What the decomposition of an outline builds: the path in ems, with Y running down */
struct SOutlineSink
{
    VECTORGFX::CShapePath* path;
    Float64 scale;
    bool open;

    Float64 X( const FT_Vector* v ) const { return (Float64) v->x * scale; }
    Float64 Y( const FT_Vector* v ) const { return -(Float64) v->y * scale; }
};

int
MoveTo( const FT_Vector* to, void* user )
{
    SOutlineSink* sink = static_cast< SOutlineSink* >( user );
    if ( sink->open )
        sink->path->Close();
    sink->path->MoveTo( sink->X( to ), sink->Y( to ) );
    sink->open = true;
    return 0;
}

int
LineTo( const FT_Vector* to, void* user )
{
    SOutlineSink* sink = static_cast< SOutlineSink* >( user );
    sink->path->LineTo( sink->X( to ), sink->Y( to ) );
    return 0;
}

int
ConicTo( const FT_Vector* control, const FT_Vector* to, void* user )
{
    SOutlineSink* sink = static_cast< SOutlineSink* >( user );
    sink->path->QuadTo( sink->X( control ), sink->Y( control ), sink->X( to ), sink->Y( to ) );
    return 0;
}

int
CubicTo( const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user )
{
    SOutlineSink* sink = static_cast< SOutlineSink* >( user );
    sink->path->CubicTo( sink->X( control1 ), sink->Y( control1 ), sink->X( control2 ), sink->Y( control2 ), sink->X( to ), sink->Y( to ) );
    return 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFreeTypeGlyphOutlineFont::CFreeTypeGlyphOutlineFont( const CORE::CDynamicBuffer& fontData )
    : VECTORGFX::CGlyphOutlineFont() ,
      m_data( fontData, true )       ,
      m_library( GUCEF_NULL )        ,
      m_face( GUCEF_NULL )           ,
      m_unitsPerEm( 1.0 )            ,
      m_metrics()                    ,
      m_glyphs()                     ,
      m_lock()
{GUCEF_TRACE;

    FT_Library library = GUCEF_NULL;
    if ( 0 != FT_Init_FreeType( &library ) )
        return;
    FT_Face face = GUCEF_NULL;
    if ( 0 != FT_New_Memory_Face( library, static_cast< const FT_Byte* >( m_data.GetConstBufferPtr() ), (FT_Long) m_data.GetDataSize(), 0, &face ) || GUCEF_NULL == face ||
         !FT_IS_SCALABLE( face ) || face->units_per_EM <= 0 )
    {
        if ( GUCEF_NULL != face )
            FT_Done_Face( face );
        FT_Done_FreeType( library );
        return;
    }
    m_library = library;
    m_face = face;
    m_unitsPerEm = (Float64) face->units_per_EM;

    m_metrics.SetAscent( (Float64) face->ascender / m_unitsPerEm );
    m_metrics.SetDescent( -(Float64) face->descender / m_unitsPerEm );
    const Float64 height = (Float64) face->height / m_unitsPerEm;
    m_metrics.SetLineGap( height > m_metrics.GetAscent() + m_metrics.GetDescent() ? height - m_metrics.GetAscent() - m_metrics.GetDescent() : 0.0 );

    // the capitals and the small letters: from the font when it says so, else from the shape of an H and an x
    const TT_OS2* os2 = static_cast< const TT_OS2* >( FT_Get_Sfnt_Table( face, ft_sfnt_os2 ) );
    if ( GUCEF_NULL != os2 && os2->version >= 2 && os2->sCapHeight > 0 )
        m_metrics.SetCapHeight( (Float64) os2->sCapHeight / m_unitsPerEm );
    else
    if ( 0 == FT_Load_Glyph( face, FT_Get_Char_Index( face, 'H' ), FT_LOAD_NO_SCALE | FT_LOAD_NO_BITMAP ) )
        m_metrics.SetCapHeight( (Float64) face->glyph->metrics.horiBearingY / m_unitsPerEm );
    if ( GUCEF_NULL != os2 && os2->version >= 2 && os2->sxHeight > 0 )
        m_metrics.SetXHeight( (Float64) os2->sxHeight / m_unitsPerEm );
    else
    if ( 0 == FT_Load_Glyph( face, FT_Get_Char_Index( face, 'x' ), FT_LOAD_NO_SCALE | FT_LOAD_NO_BITMAP ) )
        m_metrics.SetXHeight( (Float64) face->glyph->metrics.horiBearingY / m_unitsPerEm );
}

/*-------------------------------------------------------------------------*/

CFreeTypeGlyphOutlineFont::~CFreeTypeGlyphOutlineFont()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_face )
        FT_Done_Face( static_cast< FT_Face >( m_face ) );
    if ( GUCEF_NULL != m_library )
        FT_Done_FreeType( static_cast< FT_Library >( m_library ) );
}

/*-------------------------------------------------------------------------*/

bool
CFreeTypeGlyphOutlineFont::IsValid( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_face;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::CGlyphFontMetrics
CFreeTypeGlyphOutlineFont::GetMetrics( void ) const
{GUCEF_TRACE;

    return m_metrics;
}

/*-------------------------------------------------------------------------*/

bool
CFreeTypeGlyphOutlineFont::HasGlyph( UInt32 codePoint ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_face )
        return false;
    MT::CScopeMutex lock( m_lock );
    return 0 != FT_Get_Char_Index( static_cast< FT_Face >( m_face ), codePoint );
}

/*-------------------------------------------------------------------------*/

const CFreeTypeGlyphOutlineFont::SCachedGlyph*
CFreeTypeGlyphOutlineFont::Load( UInt32 codePoint ) const
{GUCEF_TRACE;

    // the caller holds the lock
    TGlyphCache::const_iterator known = m_glyphs.find( codePoint );
    if ( known != m_glyphs.end() )
        return &known->second;

    FT_Face face = static_cast< FT_Face >( m_face );
    SCachedGlyph glyph;
    glyph.advance = 0.0;
    glyph.found = false;
    // glyph 0 of a font is its replacement for what it does not have
    const FT_UInt index = FT_Get_Char_Index( face, codePoint );
    if ( 0 == FT_Load_Glyph( face, index, FT_LOAD_NO_SCALE | FT_LOAD_NO_BITMAP ) && FT_GLYPH_FORMAT_OUTLINE == face->glyph->format )
    {
        glyph.found = true;
        glyph.advance = (Float64) face->glyph->metrics.horiAdvance / m_unitsPerEm;
        SOutlineSink sink;
        sink.path = &glyph.outline;
        sink.scale = 1.0 / m_unitsPerEm;
        sink.open = false;
        FT_Outline_Funcs funcs;
        funcs.move_to = MoveTo;
        funcs.line_to = LineTo;
        funcs.conic_to = ConicTo;
        funcs.cubic_to = CubicTo;
        funcs.shift = 0;
        funcs.delta = 0;
        if ( 0 != FT_Outline_Decompose( &face->glyph->outline, &funcs, &sink ) )
        {
            glyph.outline.Clear();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FreeTypeGlyphOutlineFont: The outline of code point " << codePoint << " cannot be read" );
        }
        else
        if ( sink.open )
            glyph.outline.Close();
    }
    return &( m_glyphs[ codePoint ] = glyph );
}

/*-------------------------------------------------------------------------*/

bool
CFreeTypeGlyphOutlineFont::GetGlyph( UInt32 codePoint, VECTORGFX::CShapePath& outline, Float64& advance ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_face )
        return false;
    MT::CScopeMutex lock( m_lock );
    const SCachedGlyph* glyph = Load( codePoint );
    if ( GUCEF_NULL == glyph || !glyph->found )
        return false;
    outline.Append( glyph->outline );
    advance = glyph->advance;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CFreeTypeGlyphOutlineFont::GetKerning( UInt32 leftCodePoint, UInt32 rightCodePoint ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_face )
        return 0.0;
    MT::CScopeMutex lock( m_lock );
    FT_Face face = static_cast< FT_Face >( m_face );
    if ( !FT_HAS_KERNING( face ) )
        return 0.0;
    FT_Vector delta;
    if ( 0 != FT_Get_Kerning( face, FT_Get_Char_Index( face, leftCodePoint ), FT_Get_Char_Index( face, rightCodePoint ), FT_KERNING_UNSCALED, &delta ) )
        return 0.0;
    return (Float64) delta.x / m_unitsPerEm;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FONTPLUGINFREETYPE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
