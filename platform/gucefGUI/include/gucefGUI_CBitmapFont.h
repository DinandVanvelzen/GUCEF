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

#ifndef GUCEF_GUI_CBITMAPFONT_H
#define GUCEF_GUI_CBITMAPFONT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A font made of pictures: an atlas (RGBA, glyphs in white with their coverage in alpha so a driver
 *  can colour them) plus where each glyph sits in it. An application registers it with a GUI
 *  context under a name; widgets then use that name as their font on any backend.
 *
 *  The text measuring and line breaking here are the rules every driver follows for bitmap fonts,
 *  so text looks the same on every backend.
 */
class GUCEF_GUI_PUBLIC_CPP CBitmapFont
{
    public:

    /**
     *  Where a glyph is and how it is placed: a plain record set up field by field by the font loaders. The offsets and
     *  the advance are whole logical pixels; a font made for a density above 1 keeps the part below a whole pixel in the
     *  fractions (the exact value is the whole pixels plus the fraction, the fraction between -0.5 and 0.5), so text drawn
     *  at a render scale is placed as exactly as the atlas pixels of the font allow
     */
    struct GUCEF_GUI_PUBLIC_CPP SGlyph
    {
        CRect source;               /**< where the glyph is in the atlas */
        Int32 offsetX;              /**< where the top left of the glyph goes relative to the pen position */
        Int32 offsetY;              /**< relative to the top of the line */
        Int32 advance;              /**< how far the pen moves after the glyph */
        Float32 offsetXFraction;    /**< the part of the exact horizontal offset below a whole logical pixel, 0 by default */
        Float32 offsetYFraction;    /**< the part of the exact vertical offset below a whole logical pixel, 0 by default */
        Float32 advanceFraction;    /**< the part of the exact advance below a whole logical pixel, 0 by default */

        SGlyph( void );
    };
    typedef struct SGlyph TGlyph;

    typedef GUCEF::map< UInt32, TGlyph > TGlyphMap;
    typedef GUCEF::vector< CString > TStringVector;

    /** The code points of a kerning pair: 'first' is drawn before 'second' */
    typedef GUCEF::map< UInt64, Int32 > TKerningMap;

    CBitmapFont( void );
    ~CBitmapFont();

    void SetAtlas( const IMAGE::TPixelMapPtr& atlas );
    const IMAGE::TPixelMapPtr& GetAtlas( void ) const;

    void SetGlyph( UInt32 codePoint, const TGlyph& glyph );
    const TGlyph* GetGlyph( UInt32 codePoint ) const;
    const TGlyphMap& GetGlyphs( void ) const;

    /** The glyph used for code points the font does not have, 0 for none */
    void SetFallbackCodePoint( UInt32 codePoint );
    UInt32 GetFallbackCodePoint( void ) const;

    void SetLineHeight( Int32 lineHeight );
    Int32 GetLineHeight( void ) const;

    /** Extra pixels between two glyphs, on top of their advance */
    void SetSpacing( Int32 spacing );
    Int32 GetSpacing( void ) const;

    /**
     *  Pen adjustment in logical pixels for a pair of code points, on top of the advance of the first and the spacing:
     *  negative moves the second glyph towards the first. A pair that is not set has none. Setting 0 removes the pair
     */
    void SetKerning( UInt32 first, UInt32 second, Int32 adjustment );
    Int32 GetKerning( UInt32 first, UInt32 second ) const;
    const TKerningMap& GetKerningPairs( void ) const;

    /** How far the pen moves from the end of the advance of the glyph of 'previous' to the glyph of 'current': the spacing plus the kerning of the pair */
    Int32 GetPairAdjustment( UInt32 previous, UInt32 current ) const;

    /** Distance from the top of the line to the baseline */
    void SetBaseline( Int32 baseline );
    Int32 GetBaseline( void ) const;

    /**
     *  Atlas pixels per logical pixel in each direction, 1 by default. The source rectangles of the glyphs
     *  are in atlas pixels, everything else (offsets, advance, line height, spacing, baseline) in logical
     *  pixels: a glyph covers its source size divided by the density. A font for a render scale (see
     *  CGUIContext::SetRenderScale()) has its atlas at that density.
     */
    void SetDensity( UInt32 density );
    UInt32 GetDensity( void ) const;

    /** The glyph for the code point, the fallback glyph when the font lacks it, NULL when neither exists */
    const TGlyph* ResolveGlyph( UInt32 codePoint ) const;

    /** How far the pen moves after the glyph in exact logical pixels: its advance plus its fraction */
    static Float64 GetExactAdvance( const TGlyph& glyph );

    /**
     *  Where the top left of the glyph goes in the pixels of a frame drawn at 'scale' times the logical size, with the pen at
     *  'penX' exact logical pixels on a line whose top is at logical 'lineTop'. The drivers move the pen in exact logical
     *  pixels (GetExactAdvance(), GetPairAdjustment()) and round only here, in frame pixels, so the space between the glyphs
     *  is the same at every render scale as the atlas pixels of the font have it. At scale 1 with whole metrics this is the
     *  pen plus the offsets.
     */
    static void GetGlyphFramePosition( const TGlyph& glyph, Float64 penX, Int32 lineTop, Int32 scale, Int32& left, Int32& top );

    /**
     *  Width in pixels of one line of text (no line breaks are interpreted): the exact advances of its glyphs added up and
     *  rounded up to a whole pixel, so the text fits in it as it is drawn at any render scale
     */
    Int32 GetTextWidth( const CString& text ) const;

    /**
     *  Breaks the text into lines: on '\n' always, and when 'maxWidth' > 0 also between words so no
     *  line is wider than 'maxWidth' (a single word wider than that is broken between characters)
     */
    TStringVector BreakLines( const CString& text, Int32 maxWidth ) const;

    /** The size of the text when broken with BreakLines() */
    void MeasureText( const CString& text, Int32 maxWidth, Int32& width, Int32& height ) const;

    private:

    IMAGE::TPixelMapPtr m_atlas;
    TGlyphMap m_glyphs;
    UInt32 m_fallback;
    Int32 m_lineHeight;
    Int32 m_spacing;
    Int32 m_baseline;
    UInt32 m_density;
    TKerningMap m_kerning;
};

typedef CORE::CTSharedPtr< CBitmapFont, MT::CMutex > TBitmapFontPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CBITMAPFONT_H ? */
