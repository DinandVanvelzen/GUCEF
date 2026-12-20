/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#include <string.h>
#include <math.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "gucefGUI_TestCommon.h"

#ifndef GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#include "gucefCORE_CNativeFileSystemAccess.h"
#define GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H
#include "guidriverRmlUI_CRmlUIContext.h"
#define GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H
#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUICONTEXT_H ? */

#ifndef GUCEF_GUI_CBITMAPFONTSTYLER_H
#include "gucefGUI_CBitmapFontStyler.h"
#define GUCEF_GUI_CBITMAPFONTSTYLER_H
#endif /* GUCEF_GUI_CBITMAPFONTSTYLER_H ? */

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

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

/** Same colour, give or take a little for the rounding of blending on a GPU */
bool
Near( const GUI::CColour& a, const GUI::CColour& b, Int32 tolerance = 2 )
{
    return abs( (Int32) a.r - (Int32) b.r ) <= tolerance && abs( (Int32) a.g - (Int32) b.g ) <= tolerance &&
           abs( (Int32) a.b - (Int32) b.b ) <= tolerance;
}

/** Counts the pixels of a colour in a rectangle */
UInt32
CountColour( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect, const GUI::CColour& colour )
{
    UInt32 count = 0;
    for ( Int32 y=rect.top; y<rect.Bottom(); ++y )
        for ( Int32 x=rect.left; x<rect.Right(); ++x )
            if ( Near( PixelAt( pixels, x, y ), colour ) )
                ++count;
    return count;
}

GUI::CWidget*
Screen( GUI::CGUIContext* context )
{
    GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
    root->SetProperty( "Size", "1,0 1,0" );
    context->ShowRoot( root, false );
    return root;
}

bool
Capture( GUI::CGUIContext* context, IMAGE::TPixelMapPtr& pixels )
{
    context->RenderFrame( 16 );
    return context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 == pixels->GetWidthInPixels() && 480 == pixels->GetHeightInPixels();
}

GUI::CVideoOptions::TDisplayMode
TestDisplayMode( UInt32 width, UInt32 height )
{
    GUI::CVideoOptions::TDisplayMode mode;
    mode.widthInPixels = width;
    mode.heightInPixels = height;
    mode.depthInBits = 32;
    mode.frequency = 60;
    return mode;
}

const GUI::CColour Black( 0, 0, 0, 255 );
const GUI::CColour Red( 255, 0, 0, 255 );
const GUI::CColour Green( 0, 255, 0, 255 );
const GUI::CColour Blue( 0, 0, 255, 255 );
const GUI::CColour White( 255, 255, 255, 255 );
const GUI::CColour Yellow( 255, 255, 0, 255 );

/** A picture with a different colour for every pixel */
IMAGE::TPixelMapPtr
MakeGradientImage( UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr pixels = MakeSolidImage( width, height, 0, 0, 0, 255 );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = data + ( (size_t) y * width + x ) * 4;
            p[ 0 ] = (UInt8) ( 20 + x * 25 );
            p[ 1 ] = (UInt8) ( 20 + y * 25 );
            p[ 2 ] = (UInt8) ( 200 - ( x + y ) * 10 );
        }
    return pixels;
}

/** The picture blown up 'factor' times with every pixel a block */
IMAGE::TPixelMapPtr
Blocks( const IMAGE::CPixelMap& source, UInt32 factor )
{
    UInt32 width = source.GetWidthInPixels(), height = source.GetHeightInPixels();
    IMAGE::TPixelMapPtr result = MakeSolidImage( width * factor, height * factor, 0, 0, 0, 0 );
    const UInt8* in = static_cast< const UInt8* >( source.GetDataPtr() );
    UInt8* out = static_cast< UInt8* >( result->GetDataPtr() );
    for ( UInt32 y=0; y<height*factor; ++y )
        for ( UInt32 x=0; x<width*factor; ++x )
            memcpy( out + ( (size_t) y * width * factor + x ) * 4, in + ( (size_t) ( y / factor ) * width + x / factor ) * 4, 4 );
    return result;
}

/** At a render scale of 2: pictures and a font of density 2 next to ones of density 1, a fill, a line and text */
void
BuildDensityScene( GUI::CGUIContext* context )
{
    context->SetRenderScale( 2 );

    IMAGE::TPixelMapPtr fine = MakeGradientImage( 8, 8 );
    IMAGE::TPixelMapPtr coarse = MakeGradientImage( 4, 4 );
    context->RegisterImage( "Fine", fine, 2 );
    context->RegisterImage( "Coarse", coarse );

    // the same font as a density 2 copy with its atlas blown up
    GUI::TBitmapFontPtr font = MakeTestFont( 6, 9 );
    GUI::TBitmapFontPtr font2( GUCEF_NEW GUI::CBitmapFont( *font ) );
    font2->SetAtlas( Blocks( *font->GetAtlas(), 2 ) );
    font2->SetDensity( 2 );
    GUI::CBitmapFont::TGlyphMap glyphs = font->GetGlyphs();
    for ( GUI::CBitmapFont::TGlyphMap::iterator g=glyphs.begin(); g!=glyphs.end(); ++g )
    {
        GUI::CBitmapFont::TGlyph glyph = (*g).second;
        glyph.source = GUI::CRect( glyph.source.left * 2, glyph.source.top * 2, glyph.source.width * 2, glyph.source.height * 2 );
        font2->SetGlyph( (*g).first, glyph );
    }
    context->RegisterFont( "Block", font );
    context->RegisterFont( "Block2", font2 );

    GUI::CWidget* screen = Screen( context );
    screen->SetColourProperty( "BackgroundColour", GUI::CColour( 30, 30, 30, 255 ) );
    const char* names[] = { "Fine", "Coarse" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* frame = context->CreateWidget( "ImageFrame", names[ i ], screen );
        frame->SetProperty( "Position", "0," + CORE::Int32ToString( 10 + (Int32) i * 20 ) + " 0,10" );
        frame->SetProperty( "Size", "0,4 0,4" );
        frame->SetProperty( "Image", names[ i ] );
        frame->SetProperty( "ScaleMode", "None" );
    }
    GUI::CWidget* panel = context->CreateWidget( "Panel", "Fill", screen );
    panel->SetProperty( "Position", "0,60 0,10" );
    panel->SetProperty( "Size", "0,5 0,5" );
    panel->SetColourProperty( "BackgroundColour", GUI::CColour( 250, 100, 0, 255 ) );
    const char* fonts[] = { "Block", "Block2" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* label = context->CreateWidget( "Label", CORE::CString( "Text" ) + fonts[ i ], screen );
        label->SetProperty( "Position", "0,10 0," + CORE::Int32ToString( 40 + (Int32) i * 20 ) );
        label->SetProperty( "Size", "0,100 0,15" );
        label->SetProperty( "Font", fonts[ i ] );
        label->SetProperty( "Text", "AbCd" );
        label->SetColourProperty( "TextColour", GUI::CColour( 255, 255, 255, 255 ) );
    }
    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
    surface->SetProperty( "Position", "0,120 0,10" );
    surface->SetProperty( "Size", "0,40 0,40" );
    surface->DrawLine( 0, 0, 30, 20, GUI::CColour( 0, 255, 0, 255 ) );
    surface->Commit();
}

/** Panels, borders, clipping, opacity, scaled and tinted pictures, text, lines and points in one picture */
void
BuildMixedScene( GUI::CGUIContext* context )
{
    context->RegisterFont( "Block", MakeTestFont( 6, 9 ) );
    IMAGE::TPixelMapPtr checker = MakeSolidImage( 4, 4, 255, 255, 255, 255 );
    UInt8* data = static_cast< UInt8* >( checker->GetDataPtr() );
    for ( UInt32 i=0; i<16; ++i )
    {
        if ( 0 == ( ( i % 4 ) + ( i / 4 ) ) % 2 )
        {
            data[ i*4 ] = 200; data[ i*4+1 ] = 30; data[ i*4+2 ] = 60; data[ i*4+3 ] = ( i % 3 ) ? 255 : 128;
        }
    }
    context->RegisterImage( "Checker", checker );

    GUI::CWidget* screen = Screen( context );
    screen->SetColourProperty( "BackgroundColour", GUI::CColour( 20, 40, 60, 255 ) );

    GUI::CWidget* panel = context->CreateWidget( "Panel", "Panel", screen );
    panel->SetProperty( "Position", "0,13 0,17" );
    panel->SetProperty( "Size", "0,201 0,143" );
    panel->SetColourProperty( "BackgroundColour", GUI::CColour( 90, 120, 30, 200 ) );
    panel->SetColourProperty( "BorderColour", White );
    panel->SetBoolProperty( "Clip", true );
    GUI::CWidget* inner = context->CreateWidget( "Panel", "Inner", panel );
    inner->SetProperty( "Position", "0,150 0,100" );
    inner->SetProperty( "Size", "0,90 0,70" );
    inner->SetColourProperty( "BackgroundColour", GUI::CColour( 250, 200, 10, 255 ) );
    inner->SetFloatProperty( "Opacity", 0.6f );

    GUI::CWidget* frame = context->CreateWidget( "ImageFrame", "Checker", screen );
    frame->SetProperty( "Position", "0,240 0,20" );
    frame->SetProperty( "Size", "0,48 0,36" );
    frame->SetProperty( "Image", "Checker" );
    frame->SetProperty( "ScaleMode", "Stretch" );

    GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
    label->SetProperty( "Position", "0,300 0,40" );
    label->SetProperty( "Size", "0,120 0,40" );
    label->SetProperty( "Font", "Block" );
    label->SetProperty( "Text", "Hello there wide world" );
    label->SetBoolProperty( "WordWrap", true );
    label->SetColourProperty( "TextColour", GUI::CColour( 120, 220, 255, 230 ) );

    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
    surface->SetProperty( "Position", "0,20 0,200" );
    surface->SetProperty( "Size", "0,300 0,200" );
    surface->FillRect( GUI::CRect( 5, 5, 40, 30 ), GUI::CColour( 255, 0, 255, 160 ) );
    surface->StrokeRect( GUI::CRect( 50, 5, 40, 30 ), Green, 3 );
    surface->DrawLine( 0, 199, 299, 50, Yellow );
    surface->DrawLine( 10, 60, 120, 190, Red, 3 );
    surface->DrawLine( 150, 120, 150, 180, White );
    GUI::CDrawSurface::TPointVector points;
    for ( Int32 i=0; i<30; ++i )
    {
        GUI::CDrawSurface::SPoint point;
        point.x = 200 + i * 3;
        point.y = 20 + ( i * 7 ) % 40;
        points.push_back( point );
    }
    surface->DrawPoints( points, White );
    surface->PushClip( GUI::CRect( 100, 60, 50, 50 ) );
    surface->DrawImage( "Checker", GUI::CRect( 90, 50, 70, 70 ), GUI::CRect( 1, 1, 3, 3 ), GUI::CColour( 255, 255, 128, 200 ) );
    surface->PopClip();
    surface->DrawString( "Block", "Text!", 170, 150, GUI::CColour( 255, 160, 0, 255 ) );
    surface->Commit();
}

/** Advances in atlas pixels of the glyphs 'A' to 'F' of the font of MakeUnevenFont(): none of them a multiple of 2 or 3 */
const Int32 UnevenAdvances[ 6 ] = { 7, 5, 11, 13, 17, 19 };

/**
 *  A font made for 'density' with metrics that are no whole logical pixels: in atlas pixels every glyph is a white block of
 *  its advance minus 3 wide, one pixel right of the pen and 'density' + 1 below the top of the line, 3 * 'density' + 1 high.
 *  Drawn at a render scale equal to the density there are 3 pixels between every two glyphs
 */
GUI::TBitmapFontPtr
MakeUnevenFont( UInt32 density )
{
    const Int32 height = 3 * (Int32) density + 1;
    GUI::TBitmapFontPtr font( GUCEF_NEW GUI::CBitmapFont() );
    font->SetAtlas( MakeSolidImage( 128, (UInt32) height, 255, 255, 255, 255 ) );
    Int32 left = 0;
    for ( UInt32 i=0; i<6; ++i )
    {
        GUI::CBitmapFont::TGlyph glyph;
        glyph.source = GUI::CRect( left, 0, UnevenAdvances[ i ] - 3, height );
        glyph.offsetX = 1;
        glyph.offsetY = (Int32) density + 1;
        glyph.advance = UnevenAdvances[ i ];
        font->SetGlyph( 'A' + i, glyph );
        left += UnevenAdvances[ i ] - 3;
    }
    font->SetLineHeight( 6 * (Int32) density );
    font->SetBaseline( 5 * (Int32) density );
    return GUI::CBitmapFontStyler::ToLogicalDensity( *font, density );
}

/** The runs of white pixels along a row of a frame: where each starts and how long it is */
void
WhiteRuns( const IMAGE::TPixelMapPtr& pixels, Int32 y, GUCEF::vector< Int32 >& starts, GUCEF::vector< Int32 >& lengths )
{
    starts.clear();
    lengths.clear();
    const Int32 width = (Int32) pixels->GetWidthInPixels();
    Int32 runStart = -1;
    for ( Int32 x=0; x<=width; ++x )
    {
        const bool white = x < width && Near( PixelAt( pixels, x, y ), White );
        if ( white && runStart < 0 )
            runStart = x;
        if ( !white && runStart >= 0 )
        {
            starts.push_back( runStart );
            lengths.push_back( x - runStart );
            runStart = -1;
        }
    }
}

/**
 *  Draws "ABCDEFFEDCBA" in the font of MakeUnevenFont() at a render scale equal to its density and checks that every glyph is
 *  where its metrics in atlas pixels put it, so the space between every two glyphs is the same 3 pixels of the frame
 */
void
CheckGlyphSpacing( GUI::CGUIContext* context, UInt32 scale )
{
    const Int32 s = (Int32) scale;
    context->SetLogicalResolution( 320, 60 );
    context->SetRenderScale( scale );
    context->RegisterFont( "Uneven", MakeUnevenFont( scale ) );
    GUI::CWidget* screen = Screen( context );
    screen->SetColourProperty( "BackgroundColour", Black );
    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
    surface->SetProperty( "Position", "0,10 0,10" );
    surface->SetProperty( "Size", "0,300 0,40" );
    const char* text = "ABCDEFFEDCBA";
    surface->DrawString( "Uneven", text, 5, 4, White );
    surface->Commit();

    context->RenderFrame( 16 );
    IMAGE::TPixelMapPtr pixels;
    ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() );
    if ( pixels.IsNULL() )
        return;
    ASSERT_TRUE( 320 * scale == pixels->GetWidthInPixels() && 60 * scale == pixels->GetHeightInPixels() );
    if ( 320 * scale != pixels->GetWidthInPixels() || 60 * scale != pixels->GetHeightInPixels() )
        return;

    // the pen starts at logical 15,14: in frame pixels the glyphs follow their metrics in atlas pixels exactly
    const Int32 top = 14 * s + s + 1;
    GUCEF::vector< Int32 > starts, lengths;
    WhiteRuns( pixels, top + 1, starts, lengths );
    const UInt32 count = (UInt32) strlen( text );
    if ( count != (UInt32) starts.size() )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Glyph spacing at render scale " << scale << ": " << (UInt32) starts.size() << " glyphs found instead of " << count );
    ASSERT_TRUE( count == (UInt32) starts.size() );
    Int32 pen = 15 * s;
    UInt32 misplaced = 0;
    for ( UInt32 i=0; i<count && i<(UInt32)starts.size(); ++i )
    {
        const Int32 advance = UnevenAdvances[ text[ i ] - 'A' ];
        const Int32 left = pen + 1;
        if ( starts[ i ] != left || lengths[ i ] != advance - 3 || !Near( PixelAt( pixels, left, top ), White ) || Near( PixelAt( pixels, left, top - 1 ), White ) )
        {
            if ( 0 == misplaced )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Glyph spacing at render scale " << scale << ": glyph " << i << " covers " << starts[ i ] << " + " << lengths[ i ]
                                 << " instead of " << left << " + " << ( advance - 3 ) );
            ++misplaced;
        }
        if ( i > 0 )
        {
            const Int32 gap = starts[ i ] - ( starts[ i - 1 ] + lengths[ i - 1 ] );
            ASSERT_TRUE( 3 == gap );
        }
        pen += advance;
    }
    ASSERT_TRUE( 0 == misplaced );
}

/*-------------------------------------------------------------------------*/

/** The glyph spacing test at render scales 1, 2 and 3 for a driver, each in a context of its own */
void
RunGlyphSpacingTests( const char* driverName, GUI::TGuiContextPtr ( *createContext )( UInt32 windowWidth, UInt32 windowHeight ) )
{
    CORE::CString prefix = CORE::CString( "Render (" ) + driverName + "): ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "Text at render scales 1, 2 and 3 has its glyphs where the metrics of the font in atlas pixels put them, as far apart as the font has them" ).C_String() )
    try
    {
        for ( UInt32 scale=1; scale<=3; ++scale )
        {
            GUI::TGuiContextPtr contextPtr = createContext( 320 * scale, 60 * scale );
            GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
            ASSERT_TRUE( GUCEF_NULL != context );
            if ( GUCEF_NULL != context )
                CheckGlyphSpacing( context, scale );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/** A null context: it draws to memory, so the size of a window does not matter */
GUI::TGuiContextPtr
CreateNullContextOfSize( UInt32, UInt32 )
{
    return CreateNullContext();
}

/** An ImGui context: it captures at the render size whatever the size of its window */
GUI::TGuiContextPtr
CreateImGuiContextOfSize( UInt32, UInt32 )
{
    return CreateImGuiContext();
}

/*-------------------------------------------------------------------------*/

/** The same drawing tests for every driver that can capture what it draws */
void
RunRenderTests( const char* driverName, GUI::TGuiContextPtr ( *createContext )( void ) )
{
    CORE::CString prefix = CORE::CString( "Render (" ) + driverName + "): ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "Panels fill and draw borders, children are cut off where Clip is set" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* panel = context->CreateWidget( "Panel", "Panel", screen );
        panel->SetProperty( "Position", "0,10 0,10" );
        panel->SetProperty( "Size", "0,100 0,50" );
        panel->SetColourProperty( "BackgroundColour", Blue );
        panel->SetColourProperty( "BorderColour", White );
        GUI::CWidget* child = context->CreateWidget( "Panel", "Child", panel );
        child->SetProperty( "Position", "0,80 0,20" );
        child->SetProperty( "Size", "0,50 0,10" );
        child->SetColourProperty( "BackgroundColour", Red );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 5, 5 ), Black ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 10, 10 ), White ) && Near( PixelAt( pixels, 109, 59 ), White ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 50, 30 ), Blue ) );
        // the child sticks out of the panel: shown outside without Clip
        ASSERT_TRUE( Near( PixelAt( pixels, 95, 35 ), Red ) && Near( PixelAt( pixels, 130, 35 ), Red ) );
        panel->SetBoolProperty( "Clip", true );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 95, 35 ), Red ) && Near( PixelAt( pixels, 130, 35 ), Black ) );

        // half transparent over blue
        child->SetProperty( "Position", "0,20 0,20" );
        child->SetFloatProperty( "Opacity", 0.5f );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 35 ), GUI::CColour( 128, 0, 128, 255 ), 3 ) );

        // hidden: gone
        panel->SetVisibility( false );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 50, 30 ), Black ) );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "A group box draws a frame whose top line has a gap for the caption" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CWidget* screen = Screen( context );
        GUI::CGroupBox* group = GUI::CWidget::As< GUI::CGroupBox >( context->CreateWidget( "GroupBox", "Group", screen ) );
        ASSERT_TRUE( GUCEF_NULL != group );
        if ( GUCEF_NULL == group )
            return;
        group->SetProperty( "Position", "0,20 0,20" );
        group->SetProperty( "Size", "0,200 0,0" );
        group->SetProperty( "AutoHeight", "false" );
        group->SetProperty( "Size", "0,200 0,100" );
        group->SetColourProperty( "FrameColour", White );
        group->SetCaption( "Group" );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        const Int32 lineY = 20 + group->GetCaptionHeight() / 2;
        // the sides and the bottom
        ASSERT_TRUE( Near( PixelAt( pixels, 20, 80 ), White ) && Near( PixelAt( pixels, 219, 80 ), White ) && Near( PixelAt( pixels, 100, 119 ), White ) );
        // the top line left of the caption and right of it, and the gap before the caption
        ASSERT_TRUE( Near( PixelAt( pixels, 24, lineY ), White ) && Near( PixelAt( pixels, 210, lineY ), White ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 30, lineY ), Black ) );
        // nothing above the line
        ASSERT_TRUE( Near( PixelAt( pixels, 20, 20 ), Black ) || 0 == group->GetCaptionHeight() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "A menu of a menu bar is opaque over what is behind it, with a border and the row under the pointer marked, with and without a theme" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        context->RegisterFont( "Block", MakeTestFont( 6, 9 ) );
        GUI::CWidget* screen = Screen( context );
        // a blue panel with white text behind the menu: neither may show through it
        GUI::CWidget* behind = context->CreateWidget( "Panel", "Behind", screen );
        behind->SetProperty( "Position", "0,0 0,20" );
        behind->SetProperty( "Size", "0,300 0,200" );
        behind->SetColourProperty( "BackgroundColour", Blue );
        GUI::CMenuBar* bar = GUI::CWidget::As< GUI::CMenuBar >( context->CreateWidget( "MenuBar", "Menus", screen ) );
        ASSERT_TRUE( GUCEF_NULL != bar );
        if ( GUCEF_NULL == bar )
            return;
        bar->SetProperty( "Font", "Block" );
        bar->SetProperty( "Size", "1,0 0,20" );
        GUI::CMenuBar::TStringVector items;
        items.push_back( "File/Open folder..." );
        items.push_back( "File/Open archive or pack..." );
        items.push_back( "File/Settings..." );
        bar->SetProperty( "Items", GUI::JoinStringList( items ) );
        context->FlushChanges();
        ASSERT_TRUE( bar->OpenMenu( 0 ) && GUCEF_NULL != context->GetPopup() );
        GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( context->GetPopup() );
        ASSERT_TRUE( GUCEF_NULL != menu );
        if ( GUCEF_NULL == menu )
            return;
        // no colours on the bar and no theme: the menu does not take the empty background of the bar
        ASSERT_FALSE( menu->IsPropertySet( "BackgroundColour" ) );
        menu->SetIntProperty( "HoverIndex", 1 );
        context->FlushChanges();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        const GUI::CRect rect = menu->GetRect();
        ASSERT_TRUE( rect.width > 20 && rect.height >= 3 * menu->GetRowHeight() && rect.Bottom() < 220 );
        const Int32 rowHeight = menu->GetRowHeight();
        // the right end of the first row has no text: the surface of the menu, not the blue panel
        const GUI::CColour surface = PixelAt( pixels, rect.Right() - 3, rect.top + rowHeight / 2 );
        ASSERT_FALSE( Near( surface, Blue, 40 ) );
        // the background of the menu (of the theme of the context, when it has one), else the look of a box
        GUI::CColour expected( 48, 48, 52, 255 );
        GUI::CColour own;
        if ( menu->TryGetColourProperty( GUI::EWidgetProperty_BackgroundColour, own ) && own.a > 0 )
            expected = GUI::CColour( own.r, own.g, own.b, 255 );
        if ( !Near( surface, expected, 3 ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Popup menu test: the surface is " << (UInt32) surface.r << "," << (UInt32) surface.g << "," << (UInt32) surface.b
                             << ", expected " << (UInt32) expected.r << "," << (UInt32) expected.g << "," << (UInt32) expected.b );
        ASSERT_TRUE( Near( surface, expected, 3 ) );
        // the whole of the first row right of its text is that surface: nothing of what is behind shows
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( rect.left + 1, rect.top + 1, rect.width - 2, rect.height - 2 ), Blue ) );
        // a border around it, and the row under the pointer marked
        ASSERT_FALSE( Near( PixelAt( pixels, rect.left, rect.top + rowHeight / 2 ), surface, 3 ) );
        ASSERT_FALSE( Near( PixelAt( pixels, rect.Right() - 3, rect.top + rowHeight + rowHeight / 2 ), surface, 3 ) );

        // with the standard theme: the surface of the theme, still opaque
        CORE::CDataNode theme;
        GUI::BuildDarkTheme( theme, "Block" );
        ASSERT_TRUE( context->SetTheme( theme ) );
        bar->OpenMenu( 0 );
        menu->SetIntProperty( "HoverIndex", -1 );
        context->FlushChanges();
        ASSERT_TRUE( Capture( context, pixels ) );
        const GUI::CRect themed = menu->GetRect();
        ASSERT_TRUE( Near( PixelAt( pixels, themed.Right() - 3, themed.top + rowHeight / 2 ), GUI::CColour( 34, 37, 45, 255 ), 3 ) );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( themed.left + 1, themed.top + 1, themed.width - 2, themed.height - 2 ), Blue ) );

        // a background that is set transparent on the bar still gives an opaque menu
        bar->SetProperty( "BackgroundColour", "0,0,0,0" );
        bar->OpenMenu( 0 );
        context->FlushChanges();
        ASSERT_TRUE( Capture( context, pixels ) );
        const GUI::CRect clear = menu->GetRect();
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( clear.left + 1, clear.top + 1, clear.width - 2, clear.height - 2 ), Blue ) );
        context->ClosePopup();
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Picture buttons show the picture of their state, images scale, cut out and tint" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        context->RegisterImage( "Normal", MakeSolidImage( 20, 10, 255, 0, 0, 255 ) );
        context->RegisterImage( "Hover", MakeSolidImage( 20, 10, 0, 255, 0, 255 ) );
        context->RegisterImage( "Pushed", MakeSolidImage( 20, 10, 0, 0, 255, 255 ) );
        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* button = context->CreateWidget( "Button", "Button", screen );
        button->SetProperty( "Position", "0,100 0,100" );
        button->SetProperty( "NormalImage", "Normal" );
        button->SetProperty( "HoverImage", "Hover" );
        button->SetProperty( "PushedImage", "Pushed" );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 100, 100, 20, 10 ), Red ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 120, 105 ), Black ) );
        context->InjectMouseMove( 105, 105 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 105, 105 ), Green ) );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 105, 105 ), Blue ) );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );

        // a 2x2 picture of four colours, made larger: nearest pixel, no blurring
        IMAGE::TPixelMapPtr quad = MakeSolidImage( 2, 2, 0, 0, 0, 255 );
        UInt8* q = static_cast< UInt8* >( quad->GetDataPtr() );
        q[ 0 ] = 255;                 // top left red
        q[ 5 ] = 255;                 // top right green
        q[ 10 ] = 255;                // bottom left blue
        q[ 12 ] = q[ 13 ] = q[ 14 ] = 255;  // bottom right white
        context->RegisterImage( "Quad", quad );
        GUI::CWidget* frame = context->CreateWidget( "ImageFrame", "Frame", screen );
        frame->SetProperty( "Position", "0,200 0,200" );
        frame->SetProperty( "Size", "0,40 0,20" );
        frame->SetProperty( "Image", "Quad" );
        ASSERT_TRUE( Capture( context, pixels ) );
        // stretched
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 200, 200, 20, 10 ), Red ) );
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 220, 210, 20, 10 ), White ) );
        // fitted: 20x20 in the middle of 40x20
        frame->SetProperty( "ScaleMode", "Fit" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 205, 205 ), Black ) && Near( PixelAt( pixels, 212, 205 ), Red ) && Near( PixelAt( pixels, 227, 215 ), White ) );
        // one pixel of it, tinted
        frame->SetProperty( "ScaleMode", "Stretch" );
        frame->SetProperty( "SubRect", "1,1,1,1" );
        frame->SetColourProperty( "Tint", GUI::CColour( 255, 255, 0, 255 ) );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 800 == CountColour( pixels, GUI::CRect( 200, 200, 40, 20 ), Yellow ) );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Parts of a premultiplied atlas draw from its texture, and a region that changes shows without a new texture" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        const bool rml = context->GetClassTypeName().HasSubstr( "RmlUI", true ) >= 0;

        // an atlas of two pictures side by side: red on the left, green on the right, translucent pixels premultiplied
        IMAGE::TPixelMapPtr atlas = MakeSolidImage( 40, 10, 255, 0, 0, 255 );
        UInt8* data = static_cast< UInt8* >( atlas->GetDataPtr() );
        for ( UInt32 y=0; y<10; ++y )
        {
            for ( UInt32 x=20; x<40; ++x )
            {
                UInt8* p = data + ( (size_t) y * 40 + x ) * 4;
                p[ 0 ] = 0; p[ 1 ] = 255; p[ 2 ] = 0; p[ 3 ] = 255;
            }
        }
        ASSERT_TRUE( context->RegisterImage( "Atlas", atlas, 1, true ) );
        ASSERT_TRUE( context->RegisterSubImage( "Red", "Atlas", GUI::CRect( 0, 0, 20, 10 ) ) );
        ASSERT_TRUE( context->RegisterSubImage( "Green", "Atlas", GUI::CRect( 20, 0, 20, 10 ) ) );

        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* button = context->CreateWidget( "Button", "Button", screen );
        button->SetProperty( "Position", "0,100 0,100" );
        button->SetProperty( "NormalImage", "Red" );
        button->SetProperty( "HoverImage", "Green" );
        GUI::CWidget* frame = context->CreateWidget( "ImageFrame", "Frame", screen );
        frame->SetProperty( "Position", "0,200 0,200" );
        frame->SetProperty( "Size", "0,40 0,20" );
        frame->SetProperty( "Image", "Green" );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        // each part shows its own pixels and nothing of the other
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 100, 100, 20, 10 ), Red ) );
        ASSERT_TRUE( 800 == CountColour( pixels, GUI::CRect( 200, 200, 40, 20 ), Green ) );
        context->InjectMouseMove( 105, 105 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 100, 100, 20, 10 ), Green ) );
        // a cut-out of a part is a cut-out of that part, not of the atlas
        frame->SetProperty( "SubRect", "0,0,5,5" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 800 == CountColour( pixels, GUI::CRect( 200, 200, 40, 20 ), Green ) );

        // one region of the atlas changes: the part shows it, and the picture is not made again where the driver can write a region
        const UInt32 created = rml ? static_cast< guidriverRmlUI::CRmlUIContext* >( context )->GetTextureCreationCount() : 0;
        for ( UInt32 y=0; y<10; ++y )
        {
            for ( UInt32 x=20; x<40; ++x )
            {
                UInt8* p = data + ( (size_t) y * 40 + x ) * 4;
                p[ 0 ] = 0; p[ 1 ] = 0; p[ 2 ] = 255;
            }
        }
        ASSERT_TRUE( context->UpdateImageRegion( "Green", GUI::CRect( 0, 0, 20, 10 ) ) );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 800 == CountColour( pixels, GUI::CRect( 200, 200, 40, 20 ), Blue ) );
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 100, 100, 20, 10 ), Blue ) );
        context->InjectMouseMove( 400, 400 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 200 == CountColour( pixels, GUI::CRect( 100, 100, 20, 10 ), Red ) );
        if ( rml )
        {
            // the drivers that cannot write a region make the texture again, the OpenGL driver does not
            const UInt32 now = static_cast< guidriverRmlUI::CRmlUIContext* >( context )->GetTextureCreationCount();
            fprintf( stderr, "Render: textures made before the region %u, after %u\n", (unsigned) created, (unsigned) now );
            ASSERT_TRUE( now >= created && now <= created + 1 );
        }

        // a translucent premultiplied pixel is drawn as the same pixel registered the usual way
        IMAGE::TPixelMapPtr translucent = MakeSolidImage( 20, 10, 100, 0, 0, 128 );        // premultiplied: the colour is 200 over alpha 128, as half red
        IMAGE::TPixelMapPtr plain = MakeSolidImage( 20, 10, 200, 0, 0, 128 );               // not premultiplied
        ASSERT_TRUE( context->RegisterImage( "TranslucentPremultiplied", translucent, 1, true ) );
        ASSERT_TRUE( context->RegisterImage( "TranslucentPlain", plain, 1 ) );
        GUI::CWidget* a = context->CreateWidget( "ImageFrame", "A", screen );
        a->SetProperty( "Position", "0,300 0,300" );
        a->SetProperty( "Size", "0,20 0,10" );
        a->SetProperty( "Image", "TranslucentPremultiplied" );
        GUI::CWidget* b = context->CreateWidget( "ImageFrame", "B", screen );
        b->SetProperty( "Position", "0,400 0,300" );
        b->SetProperty( "Size", "0,20 0,10" );
        b->SetProperty( "Image", "TranslucentPlain" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 305, 305 ), PixelAt( pixels, 405, 305 ) ) );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Text in a bitmap font is drawn in its colour, aligned in the label" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        context->RegisterFont( "Block", MakeTestFont( 8, 10 ) );
        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
        label->SetProperty( "Position", "0,100 0,50" );
        label->SetProperty( "Size", "0,100 0,30" );
        label->SetProperty( "Font", "Block" );
        label->SetProperty( "Text", "abc" );
        label->SetColourProperty( "TextColour", Yellow );
        label->SetProperty( "HTextAlign", "Center" );
        label->SetProperty( "VTextAlign", "Center" );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        // 24x10 of text in the middle of 100x30: from (138,60)
        ASSERT_TRUE( 240 == CountColour( pixels, GUI::CRect( 100, 50, 100, 30 ), Yellow ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 138, 60 ), Yellow ) && Near( PixelAt( pixels, 161, 69 ), Yellow ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 137, 60 ), Black ) && Near( PixelAt( pixels, 162, 60 ), Black ) );

        // a picture with transparent parts lets the background through
        IMAGE::TPixelMapPtr holes = MakeSolidImage( 2, 1, 255, 0, 0, 255 );
        static_cast< UInt8* >( holes->GetDataPtr() )[ 7 ] = 0;
        context->RegisterImage( "Holes", holes );
        GUI::CWidget* frame = context->CreateWidget( "ImageFrame", "Holes", screen );
        frame->SetProperty( "Position", "0,300 0,300" );
        frame->SetProperty( "Size", "0,20 0,10" );
        frame->SetProperty( "Image", "Holes" );
        screen->SetColourProperty( "BackgroundColour", Blue );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 305, 305 ), Red ) && Near( PixelAt( pixels, 315, 305 ), Blue ) );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "A draw surface draws its committed commands within its clip, roots stack in order, the cursor is on top" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        context->RegisterFont( "Block", MakeTestFont( 8, 10 ) );
        context->RegisterImage( "Dot", MakeSolidImage( 3, 3, 0, 255, 0, 255 ) );
        GUI::CWidget* screen = Screen( context );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Map", screen ) );
        surface->SetProperty( "Position", "0,10 0,10" );
        surface->SetProperty( "Size", "0,200 0,100" );
        surface->FillRect( GUI::CRect( 0, 0, 10, 10 ), Red );
        surface->DrawLine( 20, 5, 29, 5, White );
        GUI::CDrawSurface::TPointVector points( 1 );
        points[ 0 ].x = 40; points[ 0 ].y = 40;
        surface->DrawPoints( points, Yellow );
        surface->DrawImage( "Dot", GUI::CRect( 50, 50, 6, 6 ) );
        surface->PushClip( GUI::CRect( 100, 0, 5, 5 ) );
        surface->FillRect( GUI::CRect( 100, 0, 10, 10 ), Blue );
        surface->PopClip();
        surface->DrawString( "Block", "x", 150, 0, Yellow );
        // outside the surface: cut off
        surface->FillRect( GUI::CRect( 190, 90, 20, 20 ), Red );
        surface->Commit();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 100 == CountColour( pixels, GUI::CRect( 10, 10, 10, 10 ), Red ) );
        ASSERT_TRUE( 10 == CountColour( pixels, GUI::CRect( 30, 15, 10, 1 ), White ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 50, 50 ), Yellow ) );
        ASSERT_TRUE( 36 == CountColour( pixels, GUI::CRect( 60, 60, 6, 6 ), Green ) );
        ASSERT_TRUE( 25 == CountColour( pixels, GUI::CRect( 110, 10, 10, 10 ), Blue ) );
        ASSERT_TRUE( 80 == CountColour( pixels, GUI::CRect( 160, 10, 8, 10 ), Yellow ) );
        ASSERT_TRUE( 100 == CountColour( pixels, GUI::CRect( 200, 100, 20, 20 ), Red ) );

        // a second root over the first, then the cursor over both
        GUI::CWidget* top = context->CreateWidget( "Panel", "Top", GUCEF_NULL );
        top->SetProperty( "Position", "0,10 0,10" );
        top->SetProperty( "Size", "0,5 0,5" );
        top->SetColourProperty( "BackgroundColour", White );
        context->ShowRoot( top, false );
        context->RegisterImage( "Cursor", MakeSolidImage( 4, 4, 255, 0, 255, 255 ) );
        context->SetCursor( "Cursor", 1, 1 );
        context->InjectMouseMove( 300, 300 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 12, 12 ), White ) && Near( PixelAt( pixels, 16, 16 ), Red ) );
        ASSERT_TRUE( 16 == CountColour( pixels, GUI::CRect( 299, 299, 4, 4 ), GUI::CColour( 255, 0, 255, 255 ) ) );
        context->SetCursorVisible( false );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 299, 299, 4, 4 ), GUI::CColour( 255, 0, 255, 255 ) ) );

        // the tooltip comes when the pointer rests
        top->SetProperty( "Tooltip", "hi" );
        top->SetProperty( "Font", "Block" );
        context->InjectMouseMove( 12, 12 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 24, 28, 24, 14 ), GUI::CColour( 250, 250, 210, 255 ) ) );
        // after the show delay of the tooltip service (1000 ms by default)
        ASSERT_TRUE( 1000 == context->GetTooltipService().GetShowDelayInMs() );
        context->RenderFrame( 1000 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 24, 28, 24, 14 ), GUI::CColour( 250, 250, 210, 255 ) ) > 0 );
        context->DestroyWidget( top );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "A window has a fold button and folds up to its title bar, a scroll panel cuts off what is scrolled out and draws its scroll bar" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CWidget* screen = Screen( context );

        // a window: the title bar with a glyph on the fold button, the body with a red child
        GUI::CWindow* window = static_cast< GUI::CWindow* >( context->CreateWidget( "Window", "Window", screen ) );
        window->SetProperty( "Position", "0,20 0,20" );
        window->SetProperty( "Size", "0,200 0,100" );
        window->SetIntProperty( "TitleHeight", 20 );
        window->SetColourProperty( "BackgroundColour", Blue );
        window->SetColourProperty( "TitleBarColour", GUI::CColour( 40, 60, 110, 255 ) );
        window->SetColourProperty( "TitleColour", White );
        GUI::CWidget* child = context->CreateWidget( "Panel", "Child", window );
        child->SetProperty( "Position", "0,10 0,40" );
        child->SetProperty( "Size", "0,50 0,20" );
        child->SetColourProperty( "BackgroundColour", Red );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 25 ), GUI::CColour( 40, 60, 110, 255 ) ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 105 ), Blue ) && Near( PixelAt( pixels, 40, 70 ), Red ) );
        UInt32 glyph = 0;
        for ( Int32 y=20; y<40; ++y )
            for ( Int32 x=200; x<220; ++x )
                if ( Near( PixelAt( pixels, x, y ), White ) )
                    ++glyph;
        ASSERT_TRUE( glyph >= 10 && glyph <= 40 );

        // folded up: the title bar and the glyph, nothing of the body and its child
        window->SetBoolProperty( "Collapsed", true );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 25 ), GUI::CColour( 40, 60, 110, 255 ) ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 105 ), Black ) && Near( PixelAt( pixels, 40, 70 ), Black ) );
        UInt32 foldedGlyph = 0;
        for ( Int32 y=20; y<40; ++y )
            for ( Int32 x=200; x<220; ++x )
                if ( Near( PixelAt( pixels, x, y ), White ) )
                    ++foldedGlyph;
        ASSERT_TRUE( foldedGlyph == glyph );
        window->SetBoolProperty( "Collapsed", false );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 70 ), Red ) );

        // a scroll panel of 100 x 60 with a content of 100: a red and a blue part, the scroll bar on the right
        GUI::CScrollPanel* scroll = static_cast< GUI::CScrollPanel* >( context->CreateWidget( "ScrollPanel", "Scroll", screen ) );
        scroll->SetProperty( "Position", "0,300 0,140" );
        scroll->SetProperty( "Size", "0,100 0,60" );
        scroll->SetColourProperty( "TrackColour", GUI::CColour( 30, 30, 30, 255 ) );
        scroll->SetColourProperty( "ThumbColour", Yellow );
        GUI::CWidget* top = context->CreateWidget( "Panel", "Top", scroll );
        top->SetProperty( "Size", "1,0 0,50" );
        top->SetColourProperty( "BackgroundColour", Red );
        GUI::CWidget* bottom = context->CreateWidget( "Panel", "Bottom", scroll );
        bottom->SetProperty( "Position", "0,0 0,50" );
        bottom->SetProperty( "Size", "1,0 0,50" );
        bottom->SetColourProperty( "BackgroundColour", Blue );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 320, 160 ), Red ) && Near( PixelAt( pixels, 320, 195 ), Blue ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 320, 205 ), Black ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 394, 142 ), Yellow ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 394, 198 ), GUI::CColour( 30, 30, 30, 255 ) ) );

        // scrolled to the end: the blue part is at the top, the thumb at the bottom
        scroll->SetScrollPosition( 40 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 320, 145 ), Red ) && Near( PixelAt( pixels, 320, 195 ), Blue ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 394, 195 ), Yellow ) && Near( PixelAt( pixels, 394, 142 ), GUI::CColour( 30, 30, 30, 255 ) ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 320, 139 ), Black ) && Near( PixelAt( pixels, 320, 201 ), Black ) );
        context->DestroyWidget( screen );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/** Counts the log messages that contain a text */
class CLogTextCounter : public CORE::CILogger
{
    public:

    CORE::CString m_text;
    UInt32 m_count;
    MT::CMutex m_lock;

    CLogTextCounter( const CORE::CString& text ) : CORE::CILogger(), m_text( text ), m_count( 0 ), m_lock() {}

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        if ( logMessage.HasSubstr( m_text ) >= 0 )
            ++m_count;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }
};

/*-------------------------------------------------------------------------*/

/**
 *  The effects of the effect tests on the CPU, as their fragment programs compute them: "test-gradient" is the uv in red and
 *  green and the uniform 'blue' in blue, "test-cube" the colour of the cube texture in the uniform direction 'direction'
 */
class CTestCpuEffects : public GUI::CICpuEffect
{
    public:

    virtual bool RenderCpu( const GUI::CGuiEffect& effect, const GUI::CEffectParameters& parameters, const GUI::CGUIContext& context,
                            UInt32 rectWidth, UInt32 rectHeight, UInt32 left, UInt32 top, UInt32 width, UInt32 height,
                            Float32 /*scale*/, UInt8* rgba, UInt32 rowBytes ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( "test-gradient" == effect.GetName() )
        {
            const Float32 blue = parameters.GetValues()[ effect.GetUniforms()[ effect.FindUniform( "blue" ) ].GetOffset() ];
            for ( UInt32 y=0; y<height; ++y )
            {
                for ( UInt32 x=0; x<width; ++x )
                {
                    UInt8* p = rgba + y * rowBytes + x * 4;
                    p[ 0 ] = (UInt8) ( 255.0f * ( left + x + 0.5f ) / rectWidth + 0.5f );
                    p[ 1 ] = (UInt8) ( 255.0f * ( top + y + 0.5f ) / rectHeight + 0.5f );
                    p[ 2 ] = (UInt8) ( 255.0f * blue + 0.5f );
                    p[ 3 ] = 255;
                }
            }
            return true;
        }
        if ( "test-cube" == effect.GetName() )
        {
            const GUI::CGUIContext::CTextureEntry* texture = context.GetTexture( parameters.GetTextures()[ 0 ] );
            if ( GUCEF_NULL == texture )
                return false;
            const Float32* d = &parameters.GetValues()[ effect.GetUniforms()[ effect.FindUniform( "direction" ) ].GetOffset() ];
            // the face of the largest component of the direction (the faces of the test are one colour each)
            UInt32 face = 0;
            if ( fabs( d[ 0 ] ) >= fabs( d[ 1 ] ) && fabs( d[ 0 ] ) >= fabs( d[ 2 ] ) ) face = d[ 0 ] >= 0.0f ? 0 : 1;
            else if ( fabs( d[ 1 ] ) >= fabs( d[ 2 ] ) ) face = d[ 1 ] >= 0.0f ? 2 : 3;
            else face = d[ 2 ] >= 0.0f ? 4 : 5;
            const UInt8* c = static_cast< const UInt8* >( texture->GetFaces()[ face ]->GetDataPtr() );
            for ( UInt32 y=0; y<height; ++y )
                for ( UInt32 x=0; x<width; ++x )
                    memcpy( rgba + y * rowBytes + x * 4, c, 4 );
            return true;
        }
        return false;
    }
};

CTestCpuEffects g_testCpuEffects;

/** Registers the effects of the effect tests and the cube texture they read */
void
RegisterTestEffects( GUI::CGUIContext* context )
{
    GUI::CGuiEffect gradient;
    gradient.SetName( "test-gradient" );
    gradient.AddUniform( "blue", GUI::CGuiEffect::UNIFORM_FLOAT );
    gradient.SetSource( "vec4 Effect( vec2 uv ) { return vec4( uv.x, uv.y, blue, 1.0 ); }\n" );
    context->RegisterEffect( gradient, &g_testCpuEffects );

    GUI::CGuiEffect cube;
    cube.SetName( "test-cube" );
    cube.AddSampler( "faces", GUI::CGuiEffect::SAMPLER_CUBE );
    cube.AddUniform( "direction", GUI::CGuiEffect::UNIFORM_VEC3 );
    cube.SetSource( "vec4 Effect( vec2 uv ) { return texture( faces, direction ); }\n" );
    context->RegisterEffect( cube, &g_testCpuEffects );

    const UInt8 colours[ 6 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 255, 255, 0 }, { 0, 255, 255 }, { 255, 0, 255 } };
    GUCEF::vector< IMAGE::TPixelMapPtr > faces;
    for ( UInt32 f=0; f<6; ++f )
        faces.push_back( MakeSolidImage( 4, 4, colours[ f ][ 0 ], colours[ f ][ 1 ], colours[ f ][ 2 ], 255 ) );
    GUI::CTextureDescription description;
    description.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
    description.SetMipmaps( true );
    context->RegisterTexture( "test-faces", description, faces );
}

/** The effect tests for a driver: 'gpu' says whether it draws effects on a GPU (else with the CPU versions of the effects) */
void
RunEffectTests( const char* driverName, GUI::TGuiContextPtr ( *createContext )( void ), bool gpu )
{
    CORE::CString prefix = CORE::CString( "Render (" ) + driverName + "): ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "An effect fills its rectangle per pixel with its uniforms, cut to the clip and at the opacity of the tint" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL == context )
            GUCEF_TESTFW_SKIP( "no context" );
        ASSERT_TRUE( gpu == context->AreGpuEffectsSupported() );
        RegisterTestEffects( context );
        ASSERT_TRUE( context->IsEffectAvailable( "test-gradient" ) );
        ASSERT_TRUE( !context->IsEffectAvailable( "no-such-effect" ) );

        GUI::CWidget* screen = Screen( context );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
        surface->SetProperty( "Size", "1,0 1,0" );
        const GUI::CGuiEffect* gradient = context->GetEffect( "test-gradient" );
        GUI::CEffectParameters parameters;
        gradient->MakeParameters( parameters );
        ASSERT_TRUE( gradient->SetUniform( parameters, "blue", 0.5f ) );
        surface->Clear();
        surface->DrawEffect( "test-gradient", GUI::CRect( 100, 100, 256, 128 ), parameters );
        surface->DrawEffect( "no-such-effect", GUI::CRect( 400, 100, 50, 50 ), parameters );
        surface->PushClip( GUI::CRect( 100, 300, 128, 100 ) );
        surface->DrawEffect( "test-gradient", GUI::CRect( 100, 300, 256, 100 ), parameters, GUI::CColour( 255, 255, 255, 128 ) );
        surface->PopClip();
        surface->Commit();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        // uv of pixel centres: ( x + 0.5 ) / width
        ASSERT_TRUE( Near( PixelAt( pixels, 100, 100 ), GUI::CColour( 0, 1, 128, 255 ), 3 ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 227, 163 ), GUI::CColour( 127, 128, 128, 255 ), 3 ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 355, 227 ), GUI::CColour( 254, 254, 128, 255 ), 3 ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 99, 100 ), Black ) && Near( PixelAt( pixels, 356, 100 ), Black ) );
        // an effect that is not registered draws nothing
        ASSERT_TRUE( Near( PixelAt( pixels, 420, 120 ), Black ) );
        // half the opacity, and nothing right of the clip
        ASSERT_TRUE( Near( PixelAt( pixels, 163, 349 ), GUI::CColour( 32, 64, 64, 255 ), 3 ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 240, 349 ), Black ) );
        context->DestroyWidget( screen );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "An effect reads a cube texture of the context; a texture that is not there leaves the draw out" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL == context )
            GUCEF_TESTFW_SKIP( "no context" );
        RegisterTestEffects( context );
        ASSERT_TRUE( context->HasTexture( "test-faces" ) );

        GUI::CWidget* screen = Screen( context );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
        surface->SetProperty( "Size", "1,0 1,0" );
        const GUI::CGuiEffect* cube = context->GetEffect( "test-cube" );
        const Float32 directions[ 4 ][ 3 ] = { { 1.0f, 0.1f, 0.2f }, { 0.1f, -1.0f, 0.3f }, { -0.2f, 0.1f, 1.0f }, { 0.0f, 0.0f, -1.0f } };
        surface->Clear();
        for ( UInt32 i=0; i<4; ++i )
        {
            GUI::CEffectParameters parameters;
            cube->MakeParameters( parameters );
            ASSERT_TRUE( cube->SetTexture( parameters, "faces", i < 3 ? "test-faces" : "no-such-texture" ) );
            ASSERT_TRUE( cube->SetUniform( parameters, "direction", directions[ i ], 3 ) );
            surface->DrawEffect( "test-cube", GUI::CRect( 50 + 100 * (Int32) i, 50, 64, 64 ), parameters );
        }
        surface->Commit();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 82, 82 ), Red ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 182, 82 ), Yellow ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 282, 82 ), GUI::CColour( 0, 255, 255, 255 ) ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 382, 82 ), Black ) );

        // a new revision of the texture is drawn
        GUCEF::vector< IMAGE::TPixelMapPtr > faces;
        for ( UInt32 f=0; f<6; ++f )
            faces.push_back( MakeSolidImage( 4, 4, 255, 255, 255, 255 ) );
        GUI::CTextureDescription description;
        description.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
        ASSERT_TRUE( context->RegisterTexture( "test-faces", description, faces ) );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 82, 82 ), White ) );
        context->DestroyWidget( screen );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( !gpu )
        return;

    GUCEF_TESTFW_TESTCASE( ( prefix + "Effects switched off or one that does not compile are not available, and draw nothing" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL == context )
            GUCEF_TESTFW_SKIP( "no context" );
        RegisterTestEffects( context );
        GUI::CGuiEffect broken;
        broken.SetName( "test-broken" );
        broken.SetSource( "vec4 Effect( vec2 uv ) { return this is not GLSL; }\n" );
        ASSERT_TRUE( context->RegisterEffect( broken ) );
        ASSERT_TRUE( context->IsEffectAvailable( "test-broken" ) );

        GUI::CWidget* screen = Screen( context );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
        surface->SetProperty( "Size", "1,0 1,0" );
        GUI::CEffectParameters parameters;
        context->GetEffect( "test-gradient" )->MakeParameters( parameters );
        GUI::CEffectParameters none;
        surface->Clear();
        surface->DrawEffect( "test-gradient", GUI::CRect( 100, 100, 100, 100 ), parameters );
        surface->DrawEffect( "test-broken", GUI::CRect( 300, 100, 100, 100 ), none );
        surface->Commit();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( !Near( PixelAt( pixels, 150, 150 ), Black ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 350, 150 ), Black ) );
        ASSERT_TRUE( !context->IsEffectAvailable( "test-broken" ) );
        ASSERT_TRUE( context->GetEffectSupportNote().HasSubstr( "test-broken" ) >= 0 );

        context->SetEffectsEnabled( false );
        ASSERT_TRUE( !context->IsEffectAvailable( "test-gradient" ) );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 150, 150 ), Black ) );
        context->SetEffectsEnabled( true );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( !Near( PixelAt( pixels, 150, 150 ), Black ) );
        context->DestroyWidget( screen );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Render" );

    // the null driver draws with the reference software renderer
    RunRenderTests( "Null", &CreateNullContext );
    RunEffectTests( "Null", &CreateNullContext, false );
    RunGlyphSpacingTests( "Null", &CreateNullContextOfSize );

    GUCEF_TESTFW_TESTCASE( "Render: The metrics of a font made logical keep the part below a whole pixel, and text is measured with it" )
    try
    {
        GUI::TBitmapFontPtr font = MakeUnevenFont( 2 );
        const GUI::CBitmapFont::TGlyph* a = font->GetGlyph( 'A' );
        const GUI::CBitmapFont::TGlyph* b = font->GetGlyph( 'B' );
        ASSERT_TRUE( GUCEF_NULL != a && GUCEF_NULL != b );
        if ( GUCEF_NULL != a && GUCEF_NULL != b )
        {
            // 7 and 5 atlas pixels at density 2: 3.5 and 2.5 logical pixels, rounded away from zero with the rest kept
            ASSERT_TRUE( 4 == a->advance && fabs( a->advanceFraction + 0.5f ) < 0.001f );
            ASSERT_TRUE( 3 == b->advance && fabs( b->advanceFraction + 0.5f ) < 0.001f );
            ASSERT_TRUE( 1 == a->offsetX && fabs( a->offsetXFraction + 0.5f ) < 0.001f );
            ASSERT_TRUE( 2 == a->offsetY && fabs( a->offsetYFraction + 0.5f ) < 0.001f );
            ASSERT_TRUE( 2 == font->GetDensity() );
        }
        // "AB" is 12 atlas pixels, 6 logical; "ABC" 23 atlas pixels, 11.5 logical, measured as 12 so it fits
        ASSERT_TRUE( 6 == font->GetTextWidth( "AB" ) );
        ASSERT_TRUE( 12 == font->GetTextWidth( "ABC" ) );

        // a font of density 1 has no fractions and measures as it always did
        GUI::TBitmapFontPtr whole = MakeUnevenFont( 1 );
        ASSERT_TRUE( 7 + 5 + 11 == whole->GetTextWidth( "ABC" ) );
        ASSERT_TRUE( 0.0f == whole->GetGlyph( 'C' )->advanceFraction );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // Dear ImGui drawing with OpenGL in an offscreen window: the same tests, then the same pixels as the reference
    bool haveImGui = false;
    GUCEF_TESTFW_TESTCASE( "Render (ImGui): The ImGui driver makes a context in an offscreen EGL window" )
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    GUCEF_TESTFW_SKIP( "the ImGui driver is not part of the web build of this test" );
    #endif
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateImGuiContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        if ( GUCEF_NULL == context )
            GUCEF_TESTFW_SKIP( "there is no ImGui driver (guidriverImGuiOpenGL), no FreeType font plugin or no offscreen window" );
        ASSERT_TRUE( "ImGui" == context->GetDriver()->GetDriverName() );
        ASSERT_TRUE( context->GetDriver()->HasCapability( "CaptureFrame" ) && context->GetDriver()->HasCapability( "ImmediateMode" ) );
        haveImGui = true;
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( haveImGui )
    {
        RunRenderTests( "ImGui", &CreateImGuiContext );
        RunEffectTests( "ImGui", &CreateImGuiContext, true );
        RunGlyphSpacingTests( "ImGui", &CreateImGuiContextOfSize );

        GUCEF_TESTFW_TESTCASE( "Render (ImGui): A scene of every kind of drawing has the same pixels as the software reference" )
        try
        {
            GUI::TGuiContextPtr referencePtr = CreateNullContext();
            GUI::TGuiContextPtr imguiPtr = CreateImGuiContext();
            GUI::CGUIContext* reference = static_cast< GUI::CGUIContext* >( referencePtr.GetPointerAlways() );
            GUI::CGUIContext* imgui = static_cast< GUI::CGUIContext* >( imguiPtr.GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != reference && GUCEF_NULL != imgui );
            if ( GUCEF_NULL == reference || GUCEF_NULL == imgui )
                GUCEF_TESTFW_SKIP( "a context is missing" );
            BuildMixedScene( reference );
            BuildMixedScene( imgui );

            IMAGE::TPixelMapPtr expected, actual;
            ASSERT_TRUE( Capture( reference, expected ) );
            ASSERT_TRUE( Capture( imgui, actual ) );
            UInt32 different = 0;
            Int32 firstX = -1, firstY = -1;
            for ( Int32 y=0; y<480; ++y )
            {
                for ( Int32 x=0; x<640; ++x )
                {
                    if ( !Near( PixelAt( expected, x, y ), PixelAt( actual, x, y ) ) )
                    {
                        if ( 0 == different )
                        {
                            firstX = x;
                            firstY = y;
                        }
                        ++different;
                    }
                }
            }
            if ( 0 != different )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImGui differs from the reference in " << different << " pixels, the first at " << firstX << "," << firstY );
            ASSERT_TRUE( 0 == different );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    // RmlUi drawing with OpenGL in an offscreen window (WebGL in a canvas in a browser): the same tests, then the
    // same pixels as the reference
    bool haveRmlUi = false;
    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The RmlUi driver makes a context in a window, offscreen with EGL or a WebGL canvas in a browser" )
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    if ( !IsInBrowser() )
        GUCEF_TESTFW_SKIP( "there is no web page to draw in outside a browser" );
    #endif
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateRmlUiContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( GUCEF_NULL != context && "RmlUi" == context->GetDriver()->GetDriverName() );
        ASSERT_TRUE( GUCEF_NULL != context && context->GetDriver()->HasCapability( "CaptureFrame" ) );
        haveRmlUi = GUCEF_NULL != context;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( !haveRmlUi )
        return;
    RunRenderTests( "RmlUi", &CreateRmlUiContext );
    RunEffectTests( "RmlUi", &CreateRmlUiContext, true );
    RunGlyphSpacingTests( "RmlUi", &CreateRmlUiContextInWindow );

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): A scene of every kind of drawing has the same pixels as the software reference" )
    try
    {
        GUI::TGuiContextPtr referencePtr = CreateNullContext();
        GUI::TGuiContextPtr rmlPtr = CreateRmlUiContext();
        GUI::CGUIContext* reference = static_cast< GUI::CGUIContext* >( referencePtr.GetPointerAlways() );
        GUI::CGUIContext* rml = static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() );
        BuildMixedScene( reference );
        BuildMixedScene( rml );

        IMAGE::TPixelMapPtr expected, actual;
        ASSERT_TRUE( Capture( reference, expected ) );
        ASSERT_TRUE( Capture( rml, actual ) );
        UInt32 different = 0;
        Int32 firstX = -1, firstY = -1;
        for ( Int32 y=0; y<480; ++y )
        {
            for ( Int32 x=0; x<640; ++x )
            {
                if ( !Near( PixelAt( expected, x, y ), PixelAt( actual, x, y ) ) )
                {
                    if ( 0 == different )
                    {
                        firstX = x;
                        firstY = y;
                    }
                    ++different;
                }
            }
        }
        if ( 0 != different )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUi differs from the reference in " << different << " pixels, the first at " << firstX << "," << firstY );
        ASSERT_TRUE( 0 == different );

        // nothing changed: the second frame draws from the geometry and textures of the first
        UInt32 textures = static_cast< guidriverRmlUI::CRmlUIContext* >( rml )->GetTextureCreationCount();
        ASSERT_TRUE( Capture( rml, actual ) );
        ASSERT_TRUE( textures == static_cast< guidriverRmlUI::CRmlUIContext* >( rml )->GetTextureCreationCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The file open dialog in the dark theme with a TrueType font has the same pixels as the software reference" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefGUI_TestApp_DialogRender" ) );
        CORE::DeleteDir( dir, true );
        ASSERT_TRUE( CORE::CreateDirs( CORE::CombinePath( dir, "Saves" ) ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "disc.cue" ), "FILE disc.bin BINARY" ) );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( dir, "notes.txt" ), "notes" ) );
        CORE::TFileSystemAccessPtr native = ( GUCEF_NEW CORE::CNativeFileSystemAccess( "This computer" ) )->CreateSharedPtr();

        GUI::TGuiContextPtr referencePtr = CreateNullContext();
        GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( 1280, 960 );
        GUI::CGUIContext* contexts[ 2 ] = { static_cast< GUI::CGUIContext* >( referencePtr.GetPointerAlways() ), static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() ) };
        ASSERT_TRUE( GUCEF_NULL != contexts[ 0 ] && GUCEF_NULL != contexts[ 1 ] && GUI::CGuiGlobal::Instance()->MountData() );

        GUI::CFileOpenDialogForm* dialogs[ 2 ] = { GUCEF_NULL, GUCEF_NULL };
        IMAGE::TPixelMapPtr frames[ 2 ];
        for ( UInt32 c=0; c<2 && GUCEF_NULL != contexts[ 1 ]; ++c )
        {
            GUI::CGUIContext* context = contexts[ c ];
            context->SetLogicalResolution( 1280, 960 );
            ASSERT_TRUE( context->RegisterFont( "UI", GUI::CGuiGlobal::DefaultUiFontPath, 18 ) );
            CORE::CDataNode theme;
            GUI::BuildDarkTheme( theme, "UI" );
            context->SetTheme( theme );
            Screen( context )->SetColourProperty( "BackgroundColour", GUI::CColour( 60, 70, 40, 255 ) );

            dialogs[ c ] = GUCEF_NEW GUI::CFileOpenDialogForm( context );
            dialogs[ c ]->GetOptions().acceptDirectoriesToo = true;
            dialogs[ c ]->AddRoot( "This computer", native, dir );
            CORE::CString::StringVector disc;
            disc.push_back( "*.cue" );
            disc.push_back( "*.iso" );
            dialogs[ c ]->AddFileType( "Game disc", disc );
            ASSERT_TRUE( dialogs[ c ]->Open() );
            context->RenderFrame( 16 );
            CORE::CString::StringVector pick;
            pick.push_back( "disc.cue" );
            ASSERT_TRUE( dialogs[ c ]->SelectNames( pick ) );

            context->RenderFrame( 16 );
            ASSERT_TRUE( context->CaptureFrame( frames[ c ] ) && !frames[ c ].IsNULL() && 1280 == frames[ c ]->GetWidthInPixels() );
        }
        if ( !frames[ 0 ].IsNULL() && !frames[ 1 ].IsNULL() )
        {
            UInt32 different = 0;
            for ( Int32 y=0; y<960; ++y )
                for ( Int32 x=0; x<1280; ++x )
                    if ( !Near( PixelAt( frames[ 0 ], x, y ), PixelAt( frames[ 1 ], x, y ) ) )
                        ++different;
            if ( 0 != different )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUi differs from the reference in " << different << " pixels" );
            ASSERT_TRUE( 0 == different );
        }
        for ( UInt32 c=0; c<2; ++c )
            GUCEF_DELETE dialogs[ c ];
        CORE::DeleteDir( dir, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The settings form in the dark theme with a TrueType font has the same pixels as the software reference" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr referencePtr = CreateNullContext();
        GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( 1280, 960 );
        GUI::CGUIContext* contexts[ 2 ] = { static_cast< GUI::CGUIContext* >( referencePtr.GetPointerAlways() ), static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() ) };
        ASSERT_TRUE( GUCEF_NULL != contexts[ 0 ] && GUCEF_NULL != contexts[ 1 ] && GUI::CGuiGlobal::Instance()->MountData() );

        GUI::CSettingsForm* forms[ 2 ] = { GUCEF_NULL, GUCEF_NULL };
        IMAGE::TPixelMapPtr frames[ 2 ];
        for ( UInt32 c=0; c<2 && GUCEF_NULL != contexts[ 1 ]; ++c )
        {
            GUI::CGUIContext* context = contexts[ c ];
            context->SetLogicalResolution( 1280, 960 );
            ASSERT_TRUE( context->RegisterFont( "UI", GUI::CGuiGlobal::DefaultUiFontPath, 18 ) );
            CORE::CDataNode theme;
            GUI::BuildDarkTheme( theme, "UI" );
            context->SetTheme( theme );
            Screen( context )->SetColourProperty( "BackgroundColour", GUI::CColour( 60, 70, 40, 255 ) );

            forms[ c ] = GUCEF_NEW GUI::CSettingsForm( context );
            GUI::CVideoSettingsForm* video = static_cast< GUI::CVideoSettingsForm* >( forms[ c ]->AddPage( "Video" ) );
            forms[ c ]->AddPage( "General" );
            GUI::CVideoOptions options;
            options.AddDisplayMode( TestDisplayMode( 1920, 1080 ) );
            video->SetVideoOptions( options );
            GUI::CVideoSettingsForm::TStringVector filters;
            filters.push_back( "fsr1" );
            video->SetAvailablePresentFilters( filters );
            ASSERT_TRUE( forms[ c ]->Open() );
            video->ShowProgress( "Upscaling the pictures for 1920 x 1080", 0.4f );

            context->RenderFrame( 16 );
            ASSERT_TRUE( context->CaptureFrame( frames[ c ] ) && !frames[ c ].IsNULL() && 1280 == frames[ c ]->GetWidthInPixels() );
        }
        if ( !frames[ 0 ].IsNULL() && !frames[ 1 ].IsNULL() )
        {
            UInt32 different = 0;
            for ( Int32 y=0; y<960; ++y )
                for ( Int32 x=0; x<1280; ++x )
                    if ( !Near( PixelAt( frames[ 0 ], x, y ), PixelAt( frames[ 1 ], x, y ) ) )
                        ++different;
            if ( 0 != different )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUi differs from the reference in " << different << " pixels" );
            ASSERT_TRUE( 0 == different );
        }
        for ( UInt32 c=0; c<2; ++c )
            GUCEF_DELETE forms[ c ];
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): At a render scale of 2 pictures and fonts of density 2 are drawn pixel for pixel, the same as the reference" )
    try
    {
        GUI::TGuiContextPtr referencePtr = CreateNullContext();
        GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( 1280, 960 );
        GUI::CGUIContext* contexts[ 2 ] = { static_cast< GUI::CGUIContext* >( referencePtr.GetPointerAlways() ), static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() ) };
        ASSERT_TRUE( GUCEF_NULL != contexts[ 0 ] && GUCEF_NULL != contexts[ 1 ] );
        IMAGE::TPixelMapPtr frames[ 2 ];
        for ( UInt32 c=0; c<2 && GUCEF_NULL != contexts[ 1 ]; ++c )
        {
            BuildDensityScene( contexts[ c ] );
            ASSERT_TRUE( 1280 == contexts[ c ]->GetRenderWidth() && 960 == contexts[ c ]->GetRenderHeight() );
            Int32 w = 0, h = 0;
            ASSERT_TRUE( contexts[ c ]->GetImageLogicalSize( "Fine", w, h ) && 4 == w && 4 == h && 2 == contexts[ c ]->GetImageDensity( "Fine" ) );
            contexts[ c ]->RenderFrame( 16 );
            ASSERT_TRUE( contexts[ c ]->CaptureFrame( frames[ c ] ) && !frames[ c ].IsNULL() && 1280 == frames[ c ]->GetWidthInPixels() && 960 == frames[ c ]->GetHeightInPixels() );
        }

        if ( !frames[ 0 ].IsNULL() && !frames[ 1 ].IsNULL() )
        {
            // the density 2 picture pixel for pixel, the density 1 picture in blocks of 2 x 2
            IMAGE::TPixelMapPtr fine = MakeGradientImage( 8, 8 ), coarse = MakeGradientImage( 4, 4 );
            UInt32 wrong = 0;
            for ( Int32 y=0; y<8; ++y )
                for ( Int32 x=0; x<8; ++x )
                {
                    if ( !Near( PixelAt( frames[ 0 ], 20 + x, 20 + y ), PixelAt( fine, x, y ), 0 ) )
                        ++wrong;
                    if ( !Near( PixelAt( frames[ 0 ], 60 + x, 20 + y ), PixelAt( coarse, x / 2, y / 2 ), 0 ) )
                        ++wrong;
                }
            ASSERT_TRUE( 0 == wrong );

            // the fill covers 2 x 2 pixels for every logical pixel
            ASSERT_TRUE( Near( PixelAt( frames[ 0 ], 120, 20 ), GUI::CColour( 250, 100, 0, 255 ) ) && Near( PixelAt( frames[ 0 ], 129, 29 ), GUI::CColour( 250, 100, 0, 255 ) ) );
            ASSERT_FALSE( Near( PixelAt( frames[ 0 ], 130, 30 ), GUI::CColour( 250, 100, 0, 255 ) ) );

            // the font of density 2 draws what the scaled up font of density 1 draws, and both draw something
            UInt32 textDiffers = 0, inked = 0;
            for ( Int32 y=0; y<30; ++y )
                for ( Int32 x=0; x<200; ++x )
                {
                    GUI::CColour a = PixelAt( frames[ 0 ], 20 + x, 80 + y ), b = PixelAt( frames[ 0 ], 20 + x, 120 + y );
                    if ( !Near( a, b, 0 ) )
                        ++textDiffers;
                    if ( Near( a, GUI::CColour( 255, 255, 255, 255 ) ) )
                        ++inked;
                }
            ASSERT_TRUE( 0 == textDiffers && inked > 50 );

            // RmlUi draws the same pixels
            UInt32 different = 0;
            for ( Int32 y=0; y<960; ++y )
                for ( Int32 x=0; x<1280; ++x )
                    if ( !Near( PixelAt( frames[ 0 ], x, y ), PixelAt( frames[ 1 ], x, y ) ) )
                        ++different;
            if ( 0 != different )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "At render scale 2 RmlUi differs from the reference in " << different << " pixels" );
            ASSERT_TRUE( 0 == different );
        }

        // back at render scale 1 the frame is the logical resolution again
        for ( UInt32 c=0; c<2 && GUCEF_NULL != contexts[ 1 ]; ++c )
        {
            contexts[ c ]->SetRenderScale( 1 );
            contexts[ c ]->RenderFrame( 16 );
            ASSERT_TRUE( contexts[ c ]->CaptureFrame( frames[ c ] ) && 640 == frames[ c ]->GetWidthInPixels() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The present filters the driver offers upscale the picture as each of them should" )
    try
    {
        GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( 1280, 960 );
        GUI::CGUIContext* rml = static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != rml && rml->GetDriver()->HasCapability( "PresentFilters" ) );
        if ( GUCEF_NULL != rml )
        {
            GUI::CGUIContext::TPresentFilterNames filters = rml->GetAvailablePresentFilters();
            bool hasMmpx = false, hasFsr = false, hasAnime4k = false;
            for ( UInt32 i=0; i<(UInt32)filters.size(); ++i )
            {
                hasMmpx = hasMmpx || "mmpx" == filters[ i ];
                hasFsr = hasFsr || "fsr" == filters[ i ];
                hasAnime4k = hasAnime4k || "anime4k" == filters[ i ];
            }
            ASSERT_TRUE( hasMmpx && hasFsr );
            GUI::CGUIContext::TPresentFilterParameters noParameters;
            ASSERT_FALSE( rml->SetPresentFilter( "no such filter", noParameters ) );
            ASSERT_TRUE( rml->GetPresentFilter().IsNULLOrEmpty() );

            // pixel art: lines of 1:1 and 2:1 slopes, a thick diagonal, a flat block, on a flat background
            const GUI::CColour background( 20, 30, 60, 255 ), white( 255, 255, 255, 255 ), red( 220, 40, 40, 255 ), yellow( 240, 200, 40, 255 );
            IMAGE::TPixelMapPtr pattern = MakeSolidImage( 640, 480, background.r, background.g, background.b, 255 );
            UInt8* data = static_cast< UInt8* >( pattern->GetDataPtr() );
            struct SPut { static void At( UInt8* d, Int32 x, Int32 y, const GUI::CColour& c ) { UInt8* p = d + ( (size_t) y * 640 + x ) * 4; p[ 0 ] = c.r; p[ 1 ] = c.g; p[ 2 ] = c.b; p[ 3 ] = 255; } };
            for ( Int32 i=0; i<200; ++i )
            {
                SPut::At( data, 100 + i, 100 + i, white );
                SPut::At( data, 100 + i, 300 + i / 2, white );
                for ( Int32 t=0; t<4; ++t )
                    SPut::At( data, 360 + i + t, 60 + i, red );
            }
            for ( Int32 y=320; y<420; ++y )
                for ( Int32 x=400; x<560; ++x )
                    SPut::At( data, x, y, yellow );
            rml->RegisterImage( "Pattern", pattern );
            GUI::CWidget* frame = rml->CreateWidget( "ImageFrame", "Pattern", GUCEF_NULL );
            frame->SetProperty( "Size", "1,0 1,0" );
            frame->SetProperty( "Image", "Pattern" );
            frame->SetProperty( "ScaleMode", "Stretch" );
            rml->ShowRoot( frame, false );

            IMAGE::TPixelMapPtr nearest, filtered;
            rml->RenderFrame( 16 );
            ASSERT_TRUE( rml->CapturePresentedFrame( nearest ) && 1280 == nearest->GetWidthInPixels() );
            ASSERT_TRUE( Near( PixelAt( nearest, 1000, 700 ), yellow ) && Near( PixelAt( nearest, 201, 201 ), white ) );

            struct SFilterCheck { const char* name; bool available; };
            const SFilterCheck checks[] = { { "mmpx", hasMmpx }, { "fsr", hasFsr }, { "anime4k", hasAnime4k } };
            for ( UInt32 c=0; c<3 && !nearest.IsNULL(); ++c )
            {
                if ( !checks[ c ].available )
                    continue;
                GUI::CGUIContext::TPresentFilterParameters parameters;
                parameters[ "sharpness" ] = "0.5";
                ASSERT_TRUE( rml->SetPresentFilter( checks[ c ].name, parameters ) );
                rml->RenderFrame( 16 );
                ASSERT_TRUE( rml->CapturePresentedFrame( filtered ) && !filtered.IsNULL() );
                if ( filtered.IsNULL() )
                    continue;

                UInt32 differ = 0, notInPalette = 0, farOff = 0;
                UInt64 totalDifference = 0;
                for ( Int32 y=0; y<960; ++y )
                {
                    for ( Int32 x=0; x<1280; ++x )
                    {
                        GUI::CColour a = PixelAt( filtered, x, y ), n = PixelAt( nearest, x, y );
                        Int32 d = abs( (Int32) a.r - n.r ) + abs( (Int32) a.g - n.g ) + abs( (Int32) a.b - n.b );
                        totalDifference += (UInt64) d;
                        if ( d > 3 )
                            ++differ;
                        if ( d > 96 )
                            ++farOff;
                        if ( !Near( a, background, 1 ) && !Near( a, white, 1 ) && !Near( a, red, 1 ) && !Near( a, yellow, 1 ) )
                            ++notInPalette;
                    }
                }
                Float64 meanDifference = (Float64) totalDifference / ( 1280.0 * 960.0 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Present filter " << checks[ c ].name << ": " << differ << " pixels differ from nearest, " << notInPalette << " are not in the palette, mean difference " << meanDifference );

                // every filter keeps a flat area flat and only changes the picture near edges
                ASSERT_TRUE( Near( PixelAt( filtered, 960, 760 ), yellow, 6 ) && Near( PixelAt( filtered, 40, 900 ), background, 6 ) );
                ASSERT_TRUE( differ > 200 && meanDifference < 8.0 );
                if ( 0 == c )
                {
                    // pixel art stays pixel art: only colours of the picture
                    ASSERT_TRUE( 0 == notInPalette );
                }
                else
                {
                    // the smooth upscalers blend edges
                    ASSERT_TRUE( notInPalette > 200 && farOff < 20000 );
                }
            }

            // without a filter it is the picture scaled as the present mode says again
            ASSERT_TRUE( rml->SetPresentFilter( "", GUI::CGUIContext::TPresentFilterParameters() ) );
            rml->RenderFrame( 16 );
            ASSERT_TRUE( rml->CapturePresentedFrame( filtered ) && !filtered.IsNULL() && !nearest.IsNULL() );
            UInt32 changed = 0;
            for ( Int32 y=0; y<960 && !filtered.IsNULL(); y+=3 )
                for ( Int32 x=0; x<1280; x+=3 )
                    if ( !Near( PixelAt( filtered, x, y ), PixelAt( nearest, x, y ) ) )
                        ++changed;
            ASSERT_TRUE( 0 == changed );
            rml->DestroyWidget( frame );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The present pass shows the picture in the window as the present mode says" )
    try
    {
        // each window pixel shows the picture pixel at its centre: blocks when scaled up, black around the picture
        struct SCase { UInt32 windowWidth; UInt32 windowHeight; GUI::TPresentMode mode; };
        const SCase cases[] = { { 1280, 960, GUI::PRESENTMODE_NEAREST }, { 1000, 600, GUI::PRESENTMODE_NEAREST }, { 1000, 600, GUI::PRESENTMODE_INTEGER } };
        for ( size_t c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( cases[ c ].windowWidth, cases[ c ].windowHeight );
            GUI::CGUIContext* rml = static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != rml );
            if ( GUCEF_NULL == rml )
                continue;
            rml->SetPresentMode( cases[ c ].mode );
            BuildMixedScene( rml );
            rml->RenderFrame( 16 );

            IMAGE::TPixelMapPtr picture, presented;
            ASSERT_TRUE( rml->CaptureFrame( picture ) );
            ASSERT_TRUE( rml->CapturePresentedFrame( presented ) );
            ASSERT_TRUE( !presented.IsNULL() && cases[ c ].windowWidth == presented->GetWidthInPixels() && cases[ c ].windowHeight == presented->GetHeightInPixels() );
            if ( picture.IsNULL() || presented.IsNULL() )
                continue;

            const GUI::CRect area = rml->GetPresentRect();
            UInt32 wrong = 0;
            for ( Int32 y=0; y<(Int32) cases[ c ].windowHeight; ++y )
            {
                for ( Int32 x=0; x<(Int32) cases[ c ].windowWidth; ++x )
                {
                    const GUI::CColour actual = PixelAt( presented, x, y );
                    if ( x < area.left || x >= area.Right() || y < area.top || y >= area.Bottom() )
                    {
                        if ( !Near( actual, Black ) )
                            ++wrong;
                        continue;
                    }

                    // a pixel centre exactly on the edge of two picture pixels may show either of them
                    const double fx = ( ( x - area.left ) + 0.5 ) * 640.0 / area.width;
                    const double fy = ( ( y - area.top ) + 0.5 ) * 480.0 / area.height;
                    const Int32 px = (Int32) fx;
                    const Int32 py = (Int32) fy;
                    const bool edgeX = px > 0 && fx - px < 1e-6;
                    const bool edgeY = py > 0 && fy - py < 1e-6;
                    bool match = Near( actual, PixelAt( picture, px, py ) );
                    if ( !match && edgeX )
                        match = Near( actual, PixelAt( picture, px - 1, py ) );
                    if ( !match && edgeY )
                        match = Near( actual, PixelAt( picture, px, py - 1 ) );
                    if ( !match && edgeX && edgeY )
                        match = Near( actual, PixelAt( picture, px - 1, py - 1 ) );
                    if ( !match )
                        ++wrong;
                }
            }
            if ( 0 != wrong )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Present case " << (UInt32) c << ": " << wrong << " pixels differ" );
            ASSERT_TRUE( 0 == wrong );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): The pointer of the window is where the widget is drawn: a thin bar is hit at its drawn pixels in windows of every size and present mode" )
    try
    {
        struct SWindow { UInt32 width; UInt32 height; };
        const SWindow windows[] = { { 1079, 843 }, { 1280, 960 }, { 1600, 1200 }, { 3840, 1080 } };
        const GUI::TPresentMode modes[] = { GUI::PRESENTMODE_NEAREST, GUI::PRESENTMODE_INTEGER, GUI::PRESENTMODE_LINEAR, GUI::PRESENTMODE_STRETCH };
        const GUI::CColour barColour( 255, 0, 255, 255 );
        for ( size_t w=0; w<sizeof( windows ) / sizeof( windows[ 0 ] ); ++w )
        {
            // the picture at its own size (a game screen) and the picture that is the size of the window (a layer over it)
            for ( UInt32 own=0; own<2; ++own )
            {
                for ( size_t m=0; m<sizeof( modes ) / sizeof( modes[ 0 ] ); ++m )
                {
                    if ( 1 == own && GUI::PRESENTMODE_NEAREST != modes[ m ] )
                        continue;
                    GUI::TGuiContextPtr rmlPtr = CreateRmlUiContextInWindow( windows[ w ].width, windows[ w ].height );
                    GUI::CGUIContext* rml = static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() );
                    ASSERT_TRUE( GUCEF_NULL != rml );
                    if ( GUCEF_NULL == rml )
                        continue;
                    if ( 1 == own )
                        rml->SetLogicalResolution( 0, 0 );
                    rml->SetPresentMode( modes[ m ] );

                    // a 16 pixel bar of the picture, near its right edge, as high as most of the picture
                    const Int32 pictureWidth = (Int32) rml->GetLogicalWidth();
                    const Int32 pictureHeight = (Int32) rml->GetLogicalHeight();
                    GUI::CWidget* screen = Screen( rml );
                    GUI::CWidget* bar = rml->CreateWidget( "Panel", "Bar", screen );
                    bar->SetProperty( "Position", "0," + CORE::Int32ToString( pictureWidth - 40 ) + " 0,10" );
                    bar->SetProperty( "Size", "0,16 0," + CORE::Int32ToString( pictureHeight - 20 ) );
                    bar->SetColourProperty( "BackgroundColour", barColour );
                    rml->FlushChanges();
                    rml->RenderFrame( 16 );
                    IMAGE::TPixelMapPtr presented;
                    ASSERT_TRUE( rml->CapturePresentedFrame( presented ) && !presented.IsNULL() );
                    if ( presented.IsNULL() )
                        continue;

                    // the pixels of the window that show the bar, found in the picture the window shows, and what the pointer says there
                    Int32 left = -1, right = -1, top = -1, bottom = -1;
                    for ( Int32 y=0; y<(Int32) windows[ w ].height; ++y )
                    {
                        for ( Int32 x=0; x<(Int32) windows[ w ].width; ++x )
                        {
                            if ( Near( PixelAt( presented, x, y ), barColour ) )
                            {
                                if ( left < 0 || x < left ) left = x;
                                if ( x > right ) right = x;
                                if ( top < 0 || y < top ) top = y;
                                if ( y > bottom ) bottom = y;
                            }
                        }
                    }
                    ASSERT_TRUE( left >= 0 && right - left >= 8 && bottom - top >= 100 );
                    if ( left < 0 )
                        continue;
                    UInt32 wrong = 0;
                    const Int32 centreY = ( top + bottom ) / 2;
                    // inside the drawn bar: hit; clearly outside it: not hit
                    for ( Int32 x=left+1; x<right; ++x )
                    {
                        rml->ProcessWindowMouseMove( x, centreY );
                        if ( rml->HitTest( rml->GetPointerX(), rml->GetPointerY() ) != bar )
                            ++wrong;
                    }
                    rml->ProcessWindowMouseMove( left + 1, top + 2 );
                    if ( rml->HitTest( rml->GetPointerX(), rml->GetPointerY() ) != bar )
                        ++wrong;
                    rml->ProcessWindowMouseMove( right - 1, bottom - 2 );
                    if ( rml->HitTest( rml->GetPointerX(), rml->GetPointerY() ) != bar )
                        ++wrong;
                    // (a picture that is scaled up with a filter has a soft edge of up to a picture pixel, 8 window pixels is further out than that is wide)
                    rml->ProcessWindowMouseMove( left - 8, centreY );
                    if ( rml->HitTest( rml->GetPointerX(), rml->GetPointerY() ) == bar )
                        ++wrong;
                    rml->ProcessWindowMouseMove( right + 8, centreY );
                    if ( rml->HitTest( rml->GetPointerX(), rml->GetPointerY() ) == bar )
                        ++wrong;
                    if ( 0 != wrong )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Window " << windows[ w ].width << "x" << windows[ w ].height << ", mode " << (Int32) modes[ m ] << ", own " << own << ": " << wrong << " places where the bar is drawn and the pointer says otherwise, the bar is drawn at " << left << ".." << right );
                    ASSERT_TRUE( 0 == wrong );
                    rml->DestroyWidget( screen );
                }
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): A higher layer is drawn over the lower one in the same window, at its own resolution" )
    try
    {
        GUI::TGuiContextPtr bottomPtr = CreateRmlUiContext();
        GUI::CGUIContext* bottom = static_cast< GUI::CGUIContext* >( bottomPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != bottom );
        if ( GUCEF_NULL != bottom )
        {
            GUI::TGuiContextPtr topPtr = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( "RmlUi", bottom->GetWindowContext() );
            GUI::CGUIContext* top = static_cast< GUI::CGUIContext* >( topPtr.GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != top );
            top->SetLogicalResolution( 0, 0 );

            // the layer numbers decide the order, not the order of making
            bottom->SetLayer( 1 );
            ASSERT_TRUE( top->IsBottomLayer() && !bottom->IsBottomLayer() );
            top->SetLayer( 2 );
            ASSERT_TRUE( bottom->IsBottomLayer() && !top->IsBottomLayer() );

            GUI::CWidget* red = Screen( bottom );
            red->SetColourProperty( "BackgroundColour", Red );
            GUI::CWidget* overlay = top->CreateWidget( "Panel", "Overlay", GUCEF_NULL );
            overlay->SetProperty( "Position", "0,100 0,100" );
            overlay->SetProperty( "Size", "0,50 0,50" );
            overlay->SetColourProperty( "BackgroundColour", Green );
            top->ShowRoot( overlay, false );

            bottom->RenderWindowLayers( 16 );
            IMAGE::TPixelMapPtr presented;
            ASSERT_TRUE( top->CapturePresentedFrame( presented ) );
            ASSERT_TRUE( Near( PixelAt( presented, 10, 10 ), Red ) );
            ASSERT_TRUE( Near( PixelAt( presented, 120, 120 ), Green ) );
            ASSERT_TRUE( Near( PixelAt( presented, 160, 160 ), Red ) );

            // without the higher layer the lower one is all there is
            topPtr.Unlink();
            ASSERT_TRUE( 1 == bottom->GetWindowContext()->GetGuiLayers().size() );
            bottom->RenderWindowLayers( 16 );
            ASSERT_TRUE( bottom->CapturePresentedFrame( presented ) );
            ASSERT_TRUE( Near( PixelAt( presented, 120, 120 ), Red ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render (RmlUi): A context that goes gives everything back to RmlUi before its renderer goes" )
    try
    {
        // RmlUi keeps what it made through a renderer until it is told to let go; a renderer deleted before that is
        // used after it is gone when RmlUi shuts down
        CLogTextCounter counter( "RenderInterface is being destroyed" );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &counter );
        {
            GUI::TGuiContextPtr rmlPtr = CreateRmlUiContext();
            GUI::CGUIContext* rml = static_cast< GUI::CGUIContext* >( rmlPtr.GetPointerAlways() );
            BuildMixedScene( rml );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( Capture( rml, pixels ) );
        }
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( &counter );
        ASSERT_TRUE( 0 == counter.m_count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
