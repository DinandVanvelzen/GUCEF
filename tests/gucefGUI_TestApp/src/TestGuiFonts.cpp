/*
 *  gucefGUI_TestApp: GUCEF test application for the GUI module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_GUI_CBITMAPFONTSTYLER_H
#include "gucefGUI_CBitmapFontStyler.h"
#define GUCEF_GUI_CBITMAPFONTSTYLER_H
#endif /* GUCEF_GUI_CBITMAPFONTSTYLER_H ? */

#ifndef GUCEF_GUI_CFONTVARIANT_H
#include "gucefGUI_CFontVariant.h"
#define GUCEF_GUI_CFONTVARIANT_H
#endif /* GUCEF_GUI_CFONTVARIANT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** The alpha of an atlas pixel */
UInt8
AlphaAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return data[ 3 ];
}

/** The bounds of the pixels in a rectangle that are not the background colour, empty when there are none */
GUI::CRect
InkBounds( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect, UInt8 background )
{
    Int32 left = rect.Right(), top = rect.Bottom(), right = rect.left, bottom = rect.top;
    for ( Int32 y=rect.top; y<rect.Bottom(); ++y )
    {
        for ( Int32 x=rect.left; x<rect.Right(); ++x )
        {
            const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
            if ( data[ 0 ] == background && data[ 1 ] == background && data[ 2 ] == background )
                continue;
            if ( x < left ) left = x;
            if ( y < top ) top = y;
            if ( x + 1 > right ) right = x + 1;
            if ( y + 1 > bottom ) bottom = y + 1;
        }
    }
    if ( right <= left || bottom <= top )
        return GUI::CRect();
    return GUI::CRect( left, top, right - left, bottom - top );
}

/** The pixel of a captured frame of 640 pixels wide */
void
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8& r, UInt8& g, UInt8& b )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    r = data[ 0 ];
    g = data[ 1 ];
    b = data[ 2 ];
}

bool
IsColour( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 er, UInt8 eg, UInt8 eb )
{
    UInt8 r = 0, g = 0, b = 0;
    PixelAt( pixels, x, y, r, g, b );
    return r == er && g == eg && b == eb;
}

}

/*-------------------------------------------------------------------------*/

void
PerformGuiFontTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Fonts" );

    GUCEF_TESTFW_TESTCASE( "Fonts: Without a rasterizer that reads it, font data gives no bitmap font" )
    try
    {
        GUI::CFontRasterizerRegistry registry;
        CORE::CDynamicBuffer notAFont;
        notAFont.CopyFrom( 8, "not font" );
        ASSERT_FALSE( registry.HasRasterizers() );
        ASSERT_TRUE( registry.RasterizeFont( notAFont, 16, GUI::CFontRasterizer::GetLatin1Ranges() ).IsNULL() );

        if ( LoadFreeTypeFontPlugin() )
        {
            GUI::CFontRasterizer* freeType = GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry().Get( "FreeType" );
            ASSERT_FALSE( freeType->CanRasterize( notAFont ) );
            ASSERT_TRUE( freeType->Rasterize( notAFont, 16, GUI::CFontRasterizer::GetLatin1Ranges() ).IsNULL() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: The FreeType plugin rasterizes the user interface font gucefGUI comes with" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        ASSERT_TRUE( GUI::CGuiGlobal::Instance()->MountData() );
        ASSERT_TRUE( GUI::CGuiGlobal::Instance()->MountData() );

        GUI::CFontRasterizerRegistry& registry = GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry();
        ASSERT_TRUE( registry.HasRasterizers() && 1 == registry.GetNames().count( "FreeType" ) );
        GUI::TBitmapFontPtr font = registry.RasterizeFont( GUI::CGuiGlobal::DefaultUiFontPath, 20, GUI::CFontRasterizer::GetLatin1Ranges() );
        ASSERT_TRUE( !font.IsNULL() && !font->GetAtlas().IsNULL() );
        if ( !font.IsNULL() && !font->GetAtlas().IsNULL() && GUCEF_NULL != font->GetGlyph( 'H' ) )
        {
            // every code point of the ranges is there: 95 ASCII and 96 Latin-1
            ASSERT_TRUE( 95 + 96 == font->GetGlyphs().size() );
            ASSERT_TRUE( font->GetLineHeight() >= 20 && font->GetLineHeight() <= 40 );
            ASSERT_TRUE( font->GetBaseline() > 10 && font->GetBaseline() < font->GetLineHeight() );

            // the space moves the pen and draws nothing, a W is wider than an i
            const GUI::CBitmapFont::TGlyph* space = font->GetGlyph( ' ' );
            ASSERT_TRUE( GUCEF_NULL != space && space->advance > 0 && space->source.IsEmpty() );
            ASSERT_TRUE( font->GetGlyph( 'W' )->advance > font->GetGlyph( 'i' )->advance );

            // an H stands on the baseline and its coverage is anti-aliased: solid in the stems, partial at some edges
            const GUI::CBitmapFont::TGlyph* h = font->GetGlyph( 'H' );
            ASSERT_TRUE( GUCEF_NULL != h && h->offsetY + h->source.height == font->GetBaseline() );
            const IMAGE::TPixelMapPtr& atlas = font->GetAtlas();
            UInt32 solid = 0, partial = 0;
            for ( Int32 y=h->source.top; y<h->source.Bottom(); ++y )
            {
                for ( Int32 x=h->source.left; x<h->source.Right(); ++x )
                {
                    UInt8 alpha = AlphaAt( atlas, x, y );
                    if ( 255 == alpha )
                        ++solid;
                    else if ( 0 < alpha )
                        ++partial;
                }
            }
            ASSERT_TRUE( solid > 20 && partial > 0 );

            // the glyphs of a font do not overlap in the atlas
            const GUI::CBitmapFont::TGlyph* e = font->GetGlyph( 0xE9 );
            ASSERT_TRUE( GUCEF_NULL != e && !e->source.IsEmpty() );
            GUI::CRect overlap = h->source.Intersection( e->source );
            ASSERT_TRUE( overlap.IsEmpty() );

            // code points it does not have become a question mark
            ASSERT_TRUE( '?' == font->GetFallbackCodePoint() );
            ASSERT_TRUE( font->ResolveGlyph( 0x4E2D ) == font->GetGlyph( '?' ) );

            // a bigger size gives bigger glyphs
            GUI::TBitmapFontPtr big = registry.RasterizeFont( GUI::CGuiGlobal::DefaultUiFontPath, 40, GUI::CFontRasterizer::GetLatin1Ranges() );
            ASSERT_TRUE( !big.IsNULL() && big->GetGlyph( 'H' )->source.height > h->source.height + 10 );
        }

        ASSERT_TRUE( registry.RasterizeFont( "gucefGUI/fonts/NoSuchFont.ttf", 20, GUI::CFontRasterizer::GetLatin1Ranges() ).IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: Text in a rasterized font is drawn where its glyph metrics put it" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context && GUI::CGuiGlobal::Instance()->MountData() );

        GUI::TBitmapFontPtr font = GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry().RasterizeFont( GUI::CGuiGlobal::DefaultUiFontPath, 24, GUI::CFontRasterizer::GetLatin1Ranges() );
        ASSERT_TRUE( GUCEF_NULL != context && !font.IsNULL() && context->RegisterFont( "UI", font ) );
        if ( GUCEF_NULL != context )
        {
            GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
            screen->SetProperty( "Size", "1,0 1,0" );
            screen->SetColourProperty( "BackgroundColour", GUI::CColour( 255, 255, 255, 255 ) );
            context->ShowRoot( screen, false );
            GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
            label->SetProperty( "Position", "0,100 0,50" );
            label->SetProperty( "Size", "0,200 0,60" );
            label->SetProperty( "Font", "UI" );
            label->SetProperty( "Text", "H" );
            label->SetColourProperty( "TextColour", GUI::CColour( 0, 0, 0, 255 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
            if ( !pixels.IsNULL() && !font.IsNULL() && GUCEF_NULL != font->GetGlyph( 'H' ) )
            {
                // the ink is the H glyph: as wide and as high as its picture, inside the label, nothing outside of it
                const GUI::CBitmapFont::TGlyph* h = font->GetGlyph( 'H' );
                GUI::CRect ink = InkBounds( pixels, GUI::CRect( 0, 0, 640, 480 ), 255 );
                ASSERT_TRUE( ink.width == h->source.width && ink.height == h->source.height );
                ASSERT_TRUE( ink.left >= 100 && ink.top >= 50 && ink.Right() <= 300 && ink.Bottom() <= 110 );

                // the stems are solid text colour
                UInt32 black = 0;
                for ( Int32 y=ink.top; y<ink.Bottom(); ++y )
                {
                    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * 640 + ink.left + 1 ) * 4;
                    if ( data[ 0 ] < 8 && data[ 1 ] < 8 && data[ 2 ] < 8 )
                        ++black;
                }
                ASSERT_TRUE( black + 2 >= (UInt32) ink.height );
            }
            context->DestroyWidget( screen );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: Kerning pairs of a bitmap font move the pen in the measured width" )
    try
    {
        GUI::TBitmapFontPtr font = MakeTestFont( 6, 8 );
        const Int32 plain = font->GetTextWidth( "AB" );
        ASSERT_TRUE( 0 == font->GetKerning( 'A', 'B' ) && plain > 0 );

        font->SetKerning( 'A', 'B', -2 );
        ASSERT_TRUE( -2 == font->GetKerning( 'A', 'B' ) && 0 == font->GetKerning( 'B', 'A' ) );
        ASSERT_TRUE( plain - 2 == font->GetTextWidth( "AB" ) && plain == font->GetTextWidth( "BA" ) );

        // the spacing comes on top of the kerning
        font->SetSpacing( 3 );
        ASSERT_TRUE( 3 - 2 == font->GetPairAdjustment( 'A', 'B' ) );
        ASSERT_TRUE( plain - 2 + 3 == font->GetTextWidth( "AB" ) );

        // a pair is cleared by setting it to 0
        GUI::CBitmapFont empty;
        empty.SetKerning( 'T', 'o', -2 );
        ASSERT_TRUE( -2 == empty.GetKerning( 'T', 'o' ) && 1 == empty.GetKerningPairs().size() );
        empty.SetKerning( 'T', 'o', 0 );
        ASSERT_TRUE( 0 == empty.GetKerning( 'T', 'o' ) && empty.GetKerningPairs().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: Shadow and outline of the text of a label are drawn around its glyphs" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL != context )
        {
            ASSERT_TRUE( context->RegisterFont( "T", MakeTestFont( 6, 8 ) ) );
            GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
            screen->SetProperty( "Size", "1,0 1,0" );
            screen->SetColourProperty( "BackgroundColour", GUI::CColour( 255, 255, 255, 255 ) );
            context->ShowRoot( screen, false );
            GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
            label->SetProperty( "Position", "0,50 0,50" );
            label->SetProperty( "Size", "0,106 0,24" );
            label->SetProperty( "HTextAlign", "Center" );
            label->SetProperty( "VTextAlign", "Center" );
            label->SetProperty( "Font", "T" );
            label->SetProperty( "Text", "A" );
            label->SetColourProperty( "TextColour", GUI::CColour( 0, 0, 0, 255 ) );

            // the glyph is a block of 6 by 8 at (100,58), in the middle of the label so that the effects around it stay inside of the label
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
            if ( !pixels.IsNULL() )
            {
                ASSERT_TRUE( IsColour( pixels, 100, 58, 0, 0, 0 ) && IsColour( pixels, 105, 65, 0, 0, 0 ) && IsColour( pixels, 106, 66, 255, 255, 255 ) );
            }

            // a red shadow 2 pixels to the right and down shows along the right and the bottom edge
            label->SetProperty( "TextShadowColour", "255,0,0,255" );
            label->SetProperty( "TextShadowOffset", "2,2" );
            ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
            if ( !pixels.IsNULL() )
            {
                ASSERT_TRUE( IsColour( pixels, 100, 58, 0, 0, 0 ) && IsColour( pixels, 105, 65, 0, 0, 0 ) );
                ASSERT_TRUE( IsColour( pixels, 106, 60, 255, 0, 0 ) && IsColour( pixels, 107, 67, 255, 0, 0 ) && IsColour( pixels, 102, 66, 255, 0, 0 ) );
                ASSERT_TRUE( IsColour( pixels, 108, 60, 255, 255, 255 ) && IsColour( pixels, 100, 68, 255, 255, 255 ) && IsColour( pixels, 99, 58, 255, 255, 255 ) );
            }

            // a blue outline of one pixel is around the glyph on its four sides (not at the corners); the shadow now has it too
            label->SetProperty( "TextOutlineColour", "0,0,255,255" );
            label->SetProperty( "TextOutlineWidth", "1" );
            ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
            if ( !pixels.IsNULL() )
            {
                ASSERT_TRUE( IsColour( pixels, 100, 58, 0, 0, 0 ) && IsColour( pixels, 105, 65, 0, 0, 0 ) );
                ASSERT_TRUE( IsColour( pixels, 99, 60, 0, 0, 255 ) && IsColour( pixels, 102, 57, 0, 0, 255 ) && IsColour( pixels, 106, 60, 0, 0, 255 ) && IsColour( pixels, 102, 66, 0, 0, 255 ) );
                // the corner of the outline is not drawn: the shadow shows there
                ASSERT_TRUE( IsColour( pixels, 99, 57, 255, 255, 255 ) && IsColour( pixels, 106, 66, 255, 0, 0 ) );
                // the shadow has the outline too: one pixel of red beyond the shadow at the right, not at its corner
                ASSERT_TRUE( IsColour( pixels, 108, 67, 255, 0, 0 ) && IsColour( pixels, 109, 68, 255, 255, 255 ) );
            }

            // underline and strike-through are lines in the text colour under and across the glyphs
            label->SetProperty( "TextShadowColour", "" );
            label->SetProperty( "TextOutlineColour", "" );
            label->SetProperty( "TextStyle", "Underline" );
            ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
            if ( !pixels.IsNULL() )
            {
                GUI::CRect ink = InkBounds( pixels, GUI::CRect( 0, 0, 640, 480 ), 255 );
                ASSERT_TRUE( 6 == ink.width && ink.height > 8 );
            }
            context->DestroyWidget( screen );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: A font variant name round trips and the style words are understood" )
    try
    {
        GUI::CFontVariant plain;
        ASSERT_FALSE( GUI::CFontVariant::Parse( "UI", plain ) );
        ASSERT_TRUE( "UI" == plain.baseName && !plain.HasFontChanges() && !plain.HasEffects() && "UI" == plain.Format() );

        GUI::CFontVariant variant;
        variant.baseName = "Body";
        variant.size = 24;
        variant.letterSpacing = -1;
        variant.style = GUI::CFontVariant::ParseStyle( "Bold, italic;Underline  UpperCase bogus" );
        variant.fitMinimum = 8;
        variant.fitMaximum = 40;
        variant.hasShadow = true;
        variant.shadowOffsetX = 2;
        variant.shadowOffsetY = -3;
        variant.shadowColour = GUI::CColour( 1, 2, 3, 4 );
        variant.outlineWidth = 2;
        variant.outlineColour = GUI::CColour( 250, 251, 252, 253 );
        ASSERT_TRUE( ( GUI::CFontVariant::STYLE_BOLD | GUI::CFontVariant::STYLE_ITALIC | GUI::CFontVariant::STYLE_UNDERLINE | GUI::CFontVariant::STYLE_UPPERCASE ) == variant.style );

        const CORE::CString name = variant.Format();
        GUI::CFontVariant parsed;
        ASSERT_TRUE( GUI::CFontVariant::Parse( name, parsed ) );
        ASSERT_TRUE( "Body" == parsed.baseName && 24 == parsed.size && -1 == parsed.letterSpacing && variant.style == parsed.style );
        ASSERT_TRUE( 8 == parsed.fitMinimum && 40 == parsed.fitMaximum && parsed.HasAutomaticFit() );
        ASSERT_TRUE( parsed.hasShadow && 2 == parsed.shadowOffsetX && -3 == parsed.shadowOffsetY && GUI::CColour( 1, 2, 3, 4 ) == parsed.shadowColour );
        ASSERT_TRUE( 2 == parsed.outlineWidth && GUI::CColour( 250, 251, 252, 253 ) == parsed.outlineColour );
        ASSERT_TRUE( name == parsed.Format() );

        // the font key holds what the glyphs depend on: size, spacing, bold, italic
        ASSERT_TRUE( "Body|s=24|ls=-1|st=bold+italic" == variant.FormatFont() );
        ASSERT_TRUE( "Body|s=30|ls=-1|st=bold+italic|st=bold+italic" != variant.FormatWithSize( 30 ) );
        GUI::CFontVariant sized;
        ASSERT_TRUE( GUI::CFontVariant::Parse( variant.FormatWithSize( 30 ), sized ) && 30 == sized.size && !sized.HasAutomaticFit() );

        // case: Latin, Latin-1, Greek and Cyrillic letters change case, the rest stays
        ASSERT_TRUE( "HELLO WORLD 1" == GUI::CFontVariant::ApplyCase( "Hello World 1", GUI::CFontVariant::STYLE_UPPERCASE ) );
        ASSERT_TRUE( "hello world 1" == GUI::CFontVariant::ApplyCase( "Hello World 1", GUI::CFontVariant::STYLE_LOWERCASE ) );
        ASSERT_TRUE( "HELLO" == GUI::CFontVariant::ApplyCase( "Hello", GUI::CFontVariant::STYLE_SMALLCAPS ) );
        ASSERT_TRUE( "Hello" == GUI::CFontVariant::ApplyCase( "Hello", GUI::CFontVariant::STYLE_BOLD ) );
        GUI::TCodePointVector codes;
        GUI::DecodeUtf8( GUI::CFontVariant::ApplyCase( CORE::CString( "\xC3\xA9\xCE\xB1\xD0\xB4" ), GUI::CFontVariant::STYLE_UPPERCASE ), codes );
        ASSERT_TRUE( 3 == codes.size() && 0xC9 == codes[ 0 ] && 0x391 == codes[ 1 ] && 0x414 == codes[ 2 ] );
        GUI::DecodeUtf8( GUI::CFontVariant::ApplyCase( CORE::CString( "\xC3\x89\xCE\x91\xD0\x94" ), GUI::CFontVariant::STYLE_LOWERCASE ), codes );
        ASSERT_TRUE( 3 == codes.size() && 0xE9 == codes[ 0 ] && 0x3B1 == codes[ 1 ] && 0x434 == codes[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: The context makes a font file at the size of each request and keeps it" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context && GUI::CGuiGlobal::Instance()->MountData() );
        if ( GUCEF_NULL != context )
        {
            ASSERT_FALSE( context->RegisterFontFile( "", GUI::CGuiGlobal::DefaultUiFontPath ) || context->RegisterFontFile( "Body", "" ) );
            ASSERT_TRUE( GUCEF_NULL == context->GetBitmapFont( "Body" ).GetPointerAlways() );
            ASSERT_TRUE( context->RegisterFontFile( "Body", GUI::CGuiGlobal::DefaultUiFontPath ) && context->HasFontFile( "Body" ) );

            GUI::TBitmapFontPtr small = context->GetBitmapFont( "Body", 20 );
            GUI::TBitmapFontPtr large = context->GetBitmapFont( "Body", 40 );
            ASSERT_TRUE( !small.IsNULL() && !large.IsNULL() && small.GetPointerAlways() != large.GetPointerAlways() );
            if ( !small.IsNULL() && !large.IsNULL() )
            {
                ASSERT_TRUE( large->GetLineHeight() > small->GetLineHeight() + 10 && large->GetGlyph( 'H' )->source.height > small->GetGlyph( 'H' )->source.height + 10 );
                ASSERT_TRUE( small.GetPointerAlways() == context->GetBitmapFont( "Body", 20 ).GetPointerAlways() );
                ASSERT_TRUE( small.GetPointerAlways() == context->GetBitmapFont( "Body|s=20" ).GetPointerAlways() );

                // the size of the registry rasterizer at that size is what the context made
                GUI::TBitmapFontPtr direct = GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry().RasterizeFont( GUI::CGuiGlobal::DefaultUiFontPath, 20, GUI::CFontRasterizer::GetUiRanges() );
                ASSERT_TRUE( !direct.IsNULL() && direct->GetLineHeight() == small->GetLineHeight() && direct->GetGlyph( 'H' )->advance == small->GetGlyph( 'H' )->advance );
            }

            // no size: the default size of a font file
            GUI::TBitmapFontPtr unsized = context->GetBitmapFont( "Body" );
            ASSERT_TRUE( !unsized.IsNULL() && unsized.GetPointerAlways() == context->GetBitmapFont( "Body", GUI::CGUIContext::DefaultFontFileSize ).GetPointerAlways() );

            // a render scale rasterizes at the physical size: the pixels of the atlas double, the logical metrics stay
            context->SetRenderScale( 2 );
            GUI::TBitmapFontPtr scaled = context->GetBitmapFont( "Body", 20 );
            ASSERT_TRUE( !scaled.IsNULL() && 2 == scaled->GetDensity() && scaled.GetPointerAlways() != small.GetPointerAlways() );
            if ( !scaled.IsNULL() && !small.IsNULL() )
            {
                ASSERT_TRUE( scaled->GetLineHeight() >= small->GetLineHeight() - 1 && scaled->GetLineHeight() <= small->GetLineHeight() + 1 );
                ASSERT_TRUE( scaled->GetGlyph( 'H' )->source.height >= small->GetGlyph( 'H' )->source.height * 2 - 3 );
            }
            context->SetRenderScale( 1 );

            // a font registered under the same name as a bitmap font is the bitmap font
            GUI::TBitmapFontPtr own = MakeTestFont( 6, 8 );
            ASSERT_TRUE( context->RegisterFont( "Body", own ) );
            ASSERT_TRUE( context->GetBitmapFont( "Body" ).GetPointerAlways() == own.GetPointerAlways() );
            ASSERT_TRUE( context->UnregisterFont( "Body" ) && context->UnregisterFontFile( "Body" ) && context->GetBitmapFont( "Body", 20 ).IsNULL() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: The font size, spacing and style of a label change how its text is measured and drawn" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context && GUI::CGuiGlobal::Instance()->MountData() );
        if ( GUCEF_NULL != context )
        {
            ASSERT_TRUE( context->RegisterFontFile( "Body", GUI::CGuiGlobal::DefaultUiFontPath ) );
            GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
            screen->SetProperty( "Size", "1,0 1,0" );
            screen->SetColourProperty( "BackgroundColour", GUI::CColour( 255, 255, 255, 255 ) );
            context->ShowRoot( screen, false );
            GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
            label->SetProperty( "Position", "0,100 0,50" );
            label->SetProperty( "Size", "0,300 0,80" );
            label->SetProperty( "Font", "Body" );
            label->SetProperty( "Text", "HHH" );
            label->SetColourProperty( "TextColour", GUI::CColour( 0, 0, 0, 255 ) );

            IMAGE::TPixelMapPtr pixels;
            Int32 naturalWidth16 = 0, naturalHeight16 = 0, naturalWidth32 = 0, naturalHeight32 = 0;
            GUI::CWidget* typed = label;
            if ( GUCEF_NULL != typed )
            {
                ASSERT_TRUE( typed->GetNaturalSize( naturalWidth16, naturalHeight16 ) );
                label->SetProperty( "FontSize", "32" );
                ASSERT_TRUE( typed->GetNaturalSize( naturalWidth32, naturalHeight32 ) );
                GUI::TBitmapFontPtr font32 = context->GetBitmapFont( "Body", 32 );
                ASSERT_TRUE( !font32.IsNULL() && font32->GetTextWidth( "HHH" ) == naturalWidth32 && font32->GetLineHeight() == naturalHeight32 );
                ASSERT_TRUE( naturalWidth32 > naturalWidth16 + 10 && naturalHeight32 > naturalHeight16 + 8 );

                // the text is drawn with the glyphs of that size
                ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
                if ( !pixels.IsNULL() && !font32.IsNULL() )
                {
                    GUI::CRect ink = InkBounds( pixels, GUI::CRect( 0, 0, 640, 480 ), 255 );
                    ASSERT_TRUE( ink.height == font32->GetGlyph( 'H' )->source.height && ink.width >= font32->GetGlyph( 'H' )->source.width * 2 );
                }

                // letter spacing adds its pixels between the glyphs
                label->SetProperty( "LetterSpacing", "5" );
                Int32 spacedWidth = 0, spacedHeight = 0;
                ASSERT_TRUE( typed->GetNaturalSize( spacedWidth, spacedHeight ) );
                ASSERT_TRUE( naturalWidth32 + 10 == spacedWidth );

                label->SetProperty( "LetterSpacing", "0" );
                label->SetProperty( "TextStyle", "Bold" );
                // a registered face of the family is used for a bold text; without one the regular face is used
                GUI::TBitmapFontPtr ownBold = MakeTestFont( 6, 8 );
                ASSERT_TRUE( context->RegisterFont( "Body Bold", ownBold ) );
                ASSERT_TRUE( context->GetBitmapFont( "Body|s=32|st=bold" ).GetPointerAlways() == ownBold.GetPointerAlways() );
                ASSERT_TRUE( context->UnregisterFont( "Body Bold" ) );
                ASSERT_TRUE( context->GetBitmapFont( "Body|s=32|st=bold" ).GetPointerAlways() != ownBold.GetPointerAlways() && context->GetBitmapFont( "Body|s=32|st=bold" )->GetLineHeight() == font32->GetLineHeight() );
            }
            context->DestroyWidget( screen );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: The automatic fit takes the largest size at which the text fits its area" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context && GUI::CGuiGlobal::Instance()->MountData() );
        if ( GUCEF_NULL != context )
        {
            ASSERT_TRUE( context->RegisterFontFile( "Body", GUI::CGuiGlobal::DefaultUiFontPath ) );
            GUI::CWidgetPainter::TCommandVector commands;
            const GUI::CRect area( 0, 0, 200, 60 );
            GUI::CWidgetPainter::PaintText( *context, "Body|af=8,100", "Fit the area", area, "Left", "Top", false, GUI::CColour( 0, 0, 0, 255 ), commands );
            ASSERT_TRUE( 1 == commands.size() );
            if ( 1 == commands.size() )
            {
                GUI::CFontVariant chosen;
                ASSERT_TRUE( GUI::CFontVariant::Parse( commands[ 0 ].font, chosen ) && chosen.size >= 8 && chosen.size <= 100 );
                GUI::TBitmapFontPtr fits = context->GetBitmapFont( commands[ 0 ].font );
                GUI::TBitmapFontPtr tooBig = context->GetBitmapFont( "Body", chosen.size + 1 );
                ASSERT_TRUE( !fits.IsNULL() && !tooBig.IsNULL() );
                if ( !fits.IsNULL() && !tooBig.IsNULL() )
                {
                    ASSERT_TRUE( fits->GetTextWidth( "Fit the area" ) <= area.width && fits->GetLineHeight() <= area.height );
                    ASSERT_TRUE( tooBig->GetTextWidth( "Fit the area" ) > area.width || tooBig->GetLineHeight() > area.height );
                }
            }

            // a text that fits at no size gets the smallest
            commands.clear();
            GUI::CWidgetPainter::PaintText( *context, "Body|af=12,30", "A text that is much too long for this little area", GUI::CRect( 0, 0, 20, 10 ), "Left", "Top", false, GUI::CColour( 0, 0, 0, 255 ), commands );
            GUI::CFontVariant smallest;
            ASSERT_TRUE( !commands.empty() && GUI::CFontVariant::Parse( commands[ 0 ].font, smallest ) && 12 == smallest.size );

            // upper case style is applied to the text of the command
            commands.clear();
            GUI::CWidgetPainter::PaintText( *context, "Body|s=16|st=upper", "shout", area, "Left", "Top", false, GUI::CColour( 0, 0, 0, 255 ), commands );
            ASSERT_TRUE( 1 == commands.size() && "SHOUT" == commands[ 0 ].text && "Body|s=16" == commands[ 0 ].font );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fonts: Derived fonts keep the glyphs and the atlas of the font they come from" )
    try
    {
        GUI::TBitmapFontPtr base = MakeTestFont( 6, 8 );
        base->SetSpacing( 1 );
        base->SetKerning( 'A', 'B', -1 );

        GUI::TBitmapFontPtr spaced = GUI::CBitmapFontStyler::WithSpacing( *base, 2 );
        ASSERT_TRUE( !spaced.IsNULL() && 3 == spaced->GetSpacing() && 1 == base->GetSpacing() && spaced->GetAtlas().GetPointerAlways() == base->GetAtlas().GetPointerAlways() );
        ASSERT_TRUE( -1 == spaced->GetKerning( 'A', 'B' ) && base->GetGlyphs().size() == spaced->GetGlyphs().size() );

        // a font made at twice its logical size gets metrics in logical pixels and keeps its picture
        GUI::TBitmapFontPtr doubled = MakeTestFont( 12, 16 );
        GUI::TBitmapFontPtr logical = GUI::CBitmapFontStyler::ToLogicalDensity( *doubled, 2 );
        ASSERT_TRUE( !logical.IsNULL() && 2 == logical->GetDensity() && 6 == logical->GetGlyph( 'A' )->advance && 8 == logical->GetLineHeight() && 12 == logical->GetGlyph( 'A' )->source.width );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
