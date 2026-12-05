/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <string.h>
#include <fstream>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"

#include "TestPixelHelpers.h"
#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "TestText.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  A font made for the tests: every letter is a box of 0.5 em wide and the height of the capitals (0.7 em) with an advance of 0.6,
 *  the space has an advance of 0.3 and no shape, 'W' is 0.9 wide with an advance of 1.0, and "AV" is kerned by -0.1.
 *  The replacement glyph (for what the font does not have) is a box of 0.4.
 */
class CBoxFont : public CGlyphOutlineFont
{
    public:

    CBoxFont( void ) : CGlyphOutlineFont(), m_requested() {}

    virtual CGlyphFontMetrics GetMetrics( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        CGlyphFontMetrics metrics;
        metrics.SetAscent( 0.8 );
        metrics.SetDescent( 0.2 );
        metrics.SetLineGap( 0.1 );
        metrics.SetCapHeight( 0.7 );
        return metrics;
    }

    virtual bool HasGlyph( UInt32 codePoint ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return codePoint < 0x80;
    }

    virtual bool GetGlyph( UInt32 codePoint, CShapePath& outline, Float64& advance ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const_cast< CBoxFont* >( this )->m_requested.push_back( codePoint );
        if ( 32 == codePoint )
        {
            advance = 0.3;
            return true;
        }
        const Float64 w = 'W' == codePoint ? 0.9 : ( codePoint < 0x80 ? 0.5 : 0.4 );
        AddRectangle( outline, 0.05, -0.7, w, 0.7 );
        advance = 'W' == codePoint ? 1.0 : 0.6;
        return true;
    }

    virtual Float64 GetKerning( UInt32 left, UInt32 right ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 'A' == left && 'V' == right ? -0.1 : 0.0;
    }

    GUCEF::vector< UInt32 > m_requested;
};

STextLayoutOptions
Options( Float64 size )
{
    STextLayoutOptions options;
    options.size = size;
    return options;
}

bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-9;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Text" );

    GUCEF_TESTFW_TESTCASE( "Text: UTF-8 is decoded to code points, and what is not UTF-8 to U+FFFD" )
    try
    {
        GUCEF::vector< UInt32 > cp;
        const char text[] = "A\xC3\xA9\xE2\x82\xAC\xF0\x9F\x98\x80z";
        CORE::CUtf8String::DecodeCodepoints( text, (UInt32) strlen( text ), cp );
        ASSERT_TRUE( 5 == cp.size() && 'A' == cp[ 0 ] && 0xE9 == cp[ 1 ] && 0x20AC == cp[ 2 ] && 0x1F600 == cp[ 3 ] && 'z' == cp[ 4 ] );
        cp.clear();
        const char broken[] = "a\xC3z\xFF\xE2\x82" "b\xC0\x80";
        CORE::CUtf8String::DecodeCodepoints( broken, (UInt32) strlen( broken ), cp );
        // a, then the cut-off two byte sequence (FFFD) and z, FF (FFFD), the cut-off three byte sequence ( FFFD, FFFD ) and b, the overlong NUL ( FFFD, FFFD )
        ASSERT_TRUE( 'a' == cp[ 0 ] && 0xFFFD == cp[ 1 ] && 'z' == cp[ 2 ] && 0xFFFD == cp[ 3 ] );
        ASSERT_TRUE( 0xFFFD == cp[ cp.size() - 1 ] && 0xFFFD == cp[ cp.size() - 2 ] && 'b' == cp[ cp.size() - 3 ] );
        cp.clear();
        CORE::CUtf8String::DecodeCodepoints( GUCEF_NULL, 0, cp );
        ASSERT_TRUE( cp.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: one line has the advances, the kerning and the spacing, with the glyphs where they belong" )
    try
    {
        CBoxFont font;
        STextLayoutResult r;
        ASSERT_TRUE( CTextLayout::Layout( font, "AB", Options( 10.0 ), r ) );
        // 0.6 + 0.6 ems, the spacing only between
        ASSERT_TRUE( Near( 12.0, r.width ) && 1 == r.lineCount );
        // the baseline: the ascent below the top; the line: ascent, descent and gap
        ASSERT_TRUE( Near( 8.0, r.firstBaseline ) && Near( 11.0, r.lineAdvance ) && Near( 11.0, r.height ) && Near( 7.0, r.capHeight ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( r.outline.GetBounds( x0, y0, x1, y1 ) );
        // two boxes: the first from 0.05 em to 0.55 em, the second from 0.65 em; their tops 0.7 em above the baseline
        ASSERT_TRUE( Near( 0.5, x0 ) && Near( 11.5, x1 ) && Near( 1.0, y0 ) && Near( 8.0, y1 ) );
        // spacing and kerning
        STextLayoutOptions spaced = Options( 10.0 );
        spaced.letterSpacing = 0.1;
        ASSERT_TRUE( CTextLayout::Layout( font, "AB", spaced, r ) && Near( 13.0, r.width ) );
        ASSERT_TRUE( CTextLayout::Layout( font, "AV", Options( 10.0 ), r ) && Near( 11.0, r.width ) );
        STextLayoutOptions plain = Options( 10.0 );
        plain.kerning = false;
        ASSERT_TRUE( CTextLayout::Layout( font, "AV", plain, r ) && Near( 12.0, r.width ) );
        // the measure is the same as the layout of one line
        ASSERT_TRUE( Near( 11.0, CTextLayout::MeasureWidth( font, "AV", 10.0, 0.0 ) ) && Near( 12.0, CTextLayout::MeasureWidth( font, "AV", 10.0, 0.0, false ) ) );
        // a space moves on and shows nothing; text that is empty has a line and no outline
        ASSERT_TRUE( CTextLayout::Layout( font, "A B", Options( 10.0 ), r ) && Near( 15.0, r.width ) );
        ASSERT_TRUE( CTextLayout::Layout( font, "", Options( 10.0 ), r ) && 1 == r.lineCount && r.outline.IsEmpty() && Near( 0.0, r.width ) );
        // a code point the font does not have comes out as its replacement
        font.m_requested.clear();
        ASSERT_TRUE( CTextLayout::Layout( font, "\xC3\xA9", Options( 10.0 ), r ) && 1 == font.m_requested.size() && 0xE9 == font.m_requested[ 0 ] );
        // a glyph is asked for once however often it comes up
        font.m_requested.clear();
        ASSERT_TRUE( CTextLayout::Layout( font, "ABABAB", Options( 10.0 ), r ) && 2 == font.m_requested.size() );
        // no size, no text
        ASSERT_FALSE( CTextLayout::Layout( font, "A", Options( 0.0 ), r ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: line feeds, alignment and breaking at the width of a box" )
    try
    {
        CBoxFont font;
        STextLayoutResult r;
        ASSERT_TRUE( CTextLayout::Layout( font, "AB\nA", Options( 10.0 ), r ) && 2 == r.lineCount && Near( 22.0, r.height ) );
        // the second line lies a line below, from the left
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( r.outline.GetBounds( x0, y0, x1, y1 ) && Near( 8.0 + 11.0, y1 ) );
        ASSERT_TRUE( CTextLayout::Layout( font, "AB\n", Options( 10.0 ), r ) && 2 == r.lineCount );
        ASSERT_TRUE( CTextLayout::Layout( font, "\n\n", Options( 10.0 ), r ) && 3 == r.lineCount );
        // alignment against the longest line
        STextLayoutOptions options = Options( 10.0 );
        options.align = TEXTALIGN_RIGHT;
        ASSERT_TRUE( CTextLayout::Layout( font, "ABC\nA", options, r ) );
        // the glyphs of both lines end at the right edge of the block ( 18 wide, a box of a glyph ends 0.5 before its advance )
        ASSERT_TRUE( r.outline.GetBounds( x0, y0, x1, y1 ) && Near( 18.0, r.width ) && Near( 17.5, x1 ) );
        options.align = TEXTALIGN_CENTER;
        ASSERT_TRUE( CTextLayout::Layout( font, "ABC\nA", options, r ) && r.outline.GetBounds( x0, y0, x1, y1 ) && Near( 0.5, x0 ) );

        // breaking at the spaces of a box 40 wide at size 10 ( 4 ems )
        STextLayoutOptions boxed = Options( 10.0 );
        boxed.boxWidth = 40.0;
        // "AB CD EF": each word is 1.2 em, a space 0.3: two words are 2.7, three are 4.2 ( too wide )
        ASSERT_TRUE( CTextLayout::Layout( font, "AB CD EF", boxed, r ) && 2 == r.lineCount && Near( 40.0, r.width ) );
        ASSERT_TRUE( CTextLayout::Layout( font, "AB CD", boxed, r ) && 1 == r.lineCount );
        // spaces at the end of a line do not count, and a space that causes a break is dropped
        ASSERT_TRUE( CTextLayout::Layout( font, "AB CD      EF", boxed, r ) && 2 == r.lineCount );
        // a word wider than the box is cut where it stops fitting: 6 glyphs of 0.6 em do not fit 4 ems, 6 do ( 3.6 )
        ASSERT_TRUE( CTextLayout::Layout( font, "ABCDEFGHIJ", boxed, r ) && 2 == r.lineCount );
        ASSERT_TRUE( CTextLayout::Layout( font, "ABCDEFGHIJKLM", boxed, r ) && 3 == r.lineCount );
        // a box that is narrower than a glyph still moves on, a glyph at a time
        STextLayoutOptions narrow = Options( 10.0 );
        narrow.boxWidth = 1.0;
        ASSERT_TRUE( CTextLayout::Layout( font, "ABC", narrow, r ) && 3 == r.lineCount );
        // the alignment inside the box
        boxed.align = TEXTALIGN_RIGHT;
        ASSERT_TRUE( CTextLayout::Layout( font, "AB", boxed, r ) && r.outline.GetBounds( x0, y0, x1, y1 ) && Near( 40.0 - 12.0 + 11.5, x1 ) );
        boxed.align = TEXTALIGN_CENTER;
        ASSERT_TRUE( CTextLayout::Layout( font, "AB", boxed, r ) && r.outline.GetBounds( x0, y0, x1, y1 ) && Near( 14.0 + 0.5, x0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: the registry opens fonts with the extractors and gives them by name" )
    try
    {
        CGlyphOutlineRegistry registry;
        class CBoxExtractor : public CGlyphOutlineExtractor
        {
            public:
            virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "boxes"; }
            virtual bool CanOpen( const CORE::CDynamicBuffer& data ) const GUCEF_VIRTUAL_OVERRIDE { return data.GetDataSize() > 0 && 'B' == *static_cast< const char* >( data.GetConstBufferPtr() ); }
            virtual TGlyphOutlineFontPtr Open( const CORE::CDynamicBuffer& ) GUCEF_VIRTUAL_OVERRIDE { return TGlyphOutlineFontPtr( GUCEF_NEW CBoxFont() ); }
        } extractor;
        ASSERT_FALSE( registry.HasExtractors() );
        ASSERT_TRUE( registry.RegisterExtractor( &extractor ) && registry.HasExtractors() );
        ASSERT_FALSE( registry.RegisterExtractor( &extractor ) );
        ASSERT_FALSE( registry.RegisterExtractor( GUCEF_NULL ) );
        CORE::CDynamicBuffer good, bad;
        good.CopyFrom( 4, "Bxyz" );
        bad.CopyFrom( 4, "Zxyz" );
        TGlyphOutlineFontPtr font = registry.OpenFont( good );
        ASSERT_FALSE( font.IsNULL() );
        ASSERT_TRUE( registry.OpenFont( bad ).IsNULL() && registry.OpenFont( CORE::CDynamicBuffer() ).IsNULL() );
        ASSERT_TRUE( registry.FindFont( "ui" ).IsNULL() );
        ASSERT_TRUE( registry.RegisterFont( "ui", font ) && !registry.FindFont( "ui" ).IsNULL() && 1 == registry.GetFontNames().size() );
        ASSERT_FALSE( registry.RegisterFont( "", font ) );
        ASSERT_FALSE( registry.RegisterFont( "empty", TGlyphOutlineFontPtr() ) );
        ASSERT_TRUE( registry.UnregisterFont( "ui" ) && !registry.UnregisterFont( "ui" ) && registry.FindFont( "ui" ).IsNULL() );
        ASSERT_TRUE( registry.UnregisterExtractor( "boxes" ) && !registry.HasExtractors() && registry.OpenFont( good ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Text: a text shape of a drawing: placed in its box, filled, with a parameter for the words, shrunk to fit" )
    try
    {
        TGlyphOutlineFontPtr font( GUCEF_NEW CBoxFont() );
        CGlyphOutlineRegistry& registry = CGfxGlobal::Instance()->GetGlyphOutlineRegistry();
        ASSERT_TRUE( registry.RegisterFont( "boxes", font ) );

        CDrawing drawing;
        drawing.SetSize( 100.0, 40.0 );
        drawing.GetParameters().Set( "caption", "AB" );
        CDrawingNode* label = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        label->geometry = DRAWINGGEOMETRY_TEXT;
        label->text.text = CDrawingValue( "$caption" );
        label->text.font = "boxes";
        label->text.size = CDrawingValue( "20" );
        label->text.box[ 0 ] = CDrawingValue( "0" );
        label->text.box[ 1 ] = CDrawingValue( "0" );
        label->text.box[ 2 ] = CDrawingValue( "100" );
        label->text.box[ 3 ] = CDrawingValue( "40" );
        label->text.align = TEXTALIGN_CENTER;
        label->text.verticalAlign = DRAWINGVALIGN_MIDDLE;
        label->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );

        // "AB" at size 20 is 24 wide ( 1.2 ems ): glyph boxes of 10 x 14 from x 38 + 1, centred vertically on the capitals
        CShapePath outline;
        ASSERT_TRUE( label->BuildPath( drawing.GetParameters(), outline ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( outline.GetBounds( x0, y0, x1, y1 ) && Near( 39.0, x0 ) && Near( 61.0, x1 ) && Near( 13.0, y0 ) && Near( 27.0, y1 ) );
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 100, 40 );
        CDrawingRenderer renderer;
        ASSERT_TRUE( renderer.RenderFit( drawing, CDrawingParameters(), *target, DRAWINGFIT_STRETCH ) );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *target, 45, 20 )[ 3 ] && 0 == TestPixels::TexelAt( *target, 5, 20 )[ 3 ] && 0 == TestPixels::TexelAt( *target, 45, 5 )[ 3 ] );
        // the caption is a parameter: twice the text is twice as wide
        CDrawingParameters twice( drawing.GetParameters() );
        twice.Set( "caption", "ABAB" );
        ASSERT_TRUE( label->BuildPath( twice, outline ) && outline.GetBounds( x0, y0, x1, y1 ) && Near( 46.0, x1 - x0 ) );
        // longer text on one line and a box that is too small: shrunk, down to the minimum
        label->text.shrink = true;
        label->text.minSize = CDrawingValue( "5" );
        CDrawingParameters wider( drawing.GetParameters() );
        wider.Set( "caption", "ABABABABABAB" );     // 7.2 ems: 144 at size 20, the box is 100 wide
        ASSERT_TRUE( label->BuildPath( wider, outline ) && outline.GetBounds( x0, y0, x1, y1 ) && fabs( ( x1 - x0 ) - 7.1 * 100.0 / 7.2 ) < 1e-6 );
        // not below the minimum
        label->text.minSize = CDrawingValue( "19" );
        ASSERT_TRUE( label->BuildPath( wider, outline ) && outline.GetBounds( x0, y0, x1, y1 ) && fabs( ( x1 - x0 ) - 7.1 * 19.0 ) < 1e-6 );
        // a font that is not registered is an error of the shape
        label->text.font = "missing";
        ASSERT_FALSE( label->BuildPath( drawing.GetParameters(), outline ) );
        ASSERT_FALSE( renderer.RenderFit( drawing, CDrawingParameters(), *target, DRAWINGFIT_STRETCH ) );
        // the text shape goes through the data tree
        label->text.font = "boxes";
        label->text.shrink = false;
        CORE::CDataNode tree;
        ASSERT_TRUE( drawing.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        CDrawing read;
        ASSERT_TRUE( read.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) && read == drawing );
        ASSERT_TRUE( registry.UnregisterFont( "boxes" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Text: a drawing is loaded from the VFS and its fonts are opened from files next to it" )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        {
            CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
            if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) )
                pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
        }
        // before the try: a skip is thrown
        if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
            GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );

        try
        {
            const char* document = "{ \"format\": \"gupvgfx\", \"version\": 1, \"width\": 50, \"height\": 20, \"fonts\": { \"loaded\": \"fake.font\" },\n"
                                   "  \"nodes\": [ { \"type\": \"shape\", \"text\": \"AB\", \"font\": \"loaded\", \"font-size\": 20, \"text-valign\": \"top\", \"fill\": \"#ffffff\" } ] }";
            { std::ofstream out( "gucefVECTORGFX_TestApp_Loader.gupvgfx", std::ios::binary ); out << document; }
            { std::ofstream out( "gucefVECTORGFX_TestApp_Fake.font", std::ios::binary ); out << "FAKE"; }
            { std::ofstream out( "fake.font", std::ios::binary ); out << "FAKE"; }
            ASSERT_TRUE( vfs.AddRoot( "$CURWORKDIR$", "VgfxLoaderDir", false, false, "vgfxloader" ) );

            class CFakeExtractor : public CGlyphOutlineExtractor
            {
                public:
                virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "fake"; }
                virtual bool CanOpen( const CORE::CDynamicBuffer& data ) const GUCEF_VIRTUAL_OVERRIDE { return data.GetDataSize() >= 4 && 0 == memcmp( data.GetConstBufferPtr(), "FAKE", 4 ); }
                virtual TGlyphOutlineFontPtr Open( const CORE::CDynamicBuffer& ) GUCEF_VIRTUAL_OVERRIDE { return TGlyphOutlineFontPtr( GUCEF_NEW CBoxFont() ); }
            } extractor;
            CGlyphOutlineRegistry& registry = CGfxGlobal::Instance()->GetGlyphOutlineRegistry();
            ASSERT_TRUE( registry.RegisterExtractor( &extractor ) );

            CDrawing drawing;
            ASSERT_TRUE( CDrawingLoader::Load( "vgfxloader/gucefVECTORGFX_TestApp_Loader.gupvgfx", drawing ) );
            ASSERT_TRUE( 1 == drawing.GetNodeCount() && 1 == drawing.GetFonts().size() && 50.0 == drawing.GetWidth() );
            // the font is next to the drawing, by the path that the drawing gives
            ASSERT_TRUE( registry.FindFont( "loaded" ).IsNULL() );
            ASSERT_TRUE( CDrawingLoader::EnsureFonts( "vgfxloader/gucefVECTORGFX_TestApp_Loader.gupvgfx", drawing ) && !registry.FindFont( "loaded" ).IsNULL() );
            // and a font that is registered is left alone
            TGlyphOutlineFontPtr before = registry.FindFont( "loaded" );
            ASSERT_TRUE( CDrawingLoader::EnsureFonts( "vgfxloader/gucefVECTORGFX_TestApp_Loader.gupvgfx", drawing ) && before.GetPointer() == registry.FindFont( "loaded" ).GetPointer() );
            IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 50, 20 );
            CDrawingRenderer renderer;
            ASSERT_TRUE( renderer.RenderFit( drawing, CDrawingParameters(), *target, DRAWINGFIT_STRETCH ) && TestPixels::SumOfChannel( *target, 3 ) > 100.0 );
            // a file that is not there or not a drawing is refused, and a font that nobody reads
            CDrawing other;
            ASSERT_FALSE( CDrawingLoader::Load( "vgfxloader/not-there.gupvgfx", other ) );
            ASSERT_FALSE( CDrawingLoader::Parse( "{ \"format\": \"other\" }", 22, other ) );
            ASSERT_FALSE( CDrawingLoader::Parse( GUCEF_NULL, 0, other ) );
            ASSERT_TRUE( registry.UnregisterFont( "loaded" ) && registry.UnregisterExtractor( "fake" ) );
            ASSERT_FALSE( CDrawingLoader::EnsureFonts( "vgfxloader/gucefVECTORGFX_TestApp_Loader.gupvgfx", drawing ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
