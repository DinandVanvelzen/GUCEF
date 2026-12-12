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

#ifndef GUCEF_VECTORGFX_STEXTEFFECTS_H
#include "gucefVECTORGFX_STextEffects.h"
#define GUCEF_VECTORGFX_STEXTEFFECTS_H
#endif /* GUCEF_VECTORGFX_STEXTEFFECTS_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H
#include "gucefVECTORGFX_CTextLayoutCache.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H
#include "gucefVECTORGFX_CTextDrawingBuilder.h"
#define GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H
#endif /* GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H ? */

#include <math.h>

#include "TestTextEffects.h"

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
 *  A font made for the tests: every letter is a box 0.5 em wide and 0.7 em high (the capitals) with an advance of 0.6, the space has an
 *  advance of 0.3 and no shape. It counts how often a glyph was asked for, which tells whether a layout was made or came from the cache.
 */
class CCountingBoxFont : public CGlyphOutlineFont
{
    public:

    CCountingBoxFont( void ) : CGlyphOutlineFont(), m_glyphRequests( 0 ) {}

    virtual CGlyphFontMetrics GetMetrics( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        CGlyphFontMetrics metrics;
        metrics.SetAscent( 0.8 );
        metrics.SetDescent( 0.2 );
        metrics.SetLineGap( 0.0 );
        metrics.SetCapHeight( 0.7 );
        return metrics;
    }

    virtual bool HasGlyph( UInt32 codePoint ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return codePoint < 0x80;
    }

    virtual bool GetGlyph( UInt32 codePoint, CShapePath& outline, Float64& advance ) const GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_glyphRequests;
        if ( 32 == codePoint )
        {
            advance = 0.3;
            return true;
        }
        AddRectangle( outline, 0.05, -0.7, 0.5, 0.7 );
        advance = 0.6;
        return true;
    }

    virtual Float64 GetKerning( UInt32, UInt32 ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0.0;
    }

    mutable UInt32 m_glyphRequests;
};

STextLayoutOptions
Options( Float64 size )
{
    STextLayoutOptions options;
    options.size = size;
    return options;
}

bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/** The bounds of the vertices of the mesh that a drawing becomes, in the units of the drawing (no fringe, no fit) */
bool
MeshBounds( const CDrawing& drawing, Float32& left, Float32& top, Float32& right, Float32& bottom, UInt32* vertexCount = GUCEF_NULL )
{
    STessellationOptions options;
    options.fringe = 0.0;
    CMeshTessellator tessellator;
    CTessellatedMesh mesh;
    if ( !tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), options, mesh ) )
        return false;
    if ( GUCEF_NULL != vertexCount )
        *vertexCount = mesh.GetVertexCount();
    return mesh.GetBounds( left, top, right, bottom );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTextEffectsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.TextEffects" );

    GUCEF_TESTFW_TESTCASE( "TextEffects: the layout cache gives the layout of the font, text and options it was made for, once" )
    try
    {
        CCountingBoxFont* boxFont = GUCEF_NEW CCountingBoxFont();
        TGlyphOutlineFontPtr font( boxFont );
        CTextLayoutCache cache;

        TTextLayoutResultNoLockPtr first = cache.Get( font, "AB A", Options( 20.0 ) );
        ASSERT_TRUE( !first.IsNULL() && 1 == first->lineCount && 0 == cache.GetHitCount() && 1 == cache.GetMissCount() && 1 == cache.GetEntryCount() );
        const UInt32 requestsAfterFirst = boxFont->m_glyphRequests;
        ASSERT_TRUE( requestsAfterFirst > 0 );

        // the same question: the same layout, and the font is not asked anything
        TTextLayoutResultNoLockPtr again = cache.Get( font, "AB A", Options( 20.0 ) );
        ASSERT_TRUE( again.GetPointerAlways() == first.GetPointerAlways() && 1 == cache.GetHitCount() && requestsAfterFirst == boxFont->m_glyphRequests );
        ASSERT_TRUE( cache.Find( font, "AB A", Options( 20.0 ) ).GetPointerAlways() == first.GetPointerAlways() );

        // the cached layout is what the layout gives
        STextLayoutResult direct;
        ASSERT_TRUE( CTextLayout::Layout( *font, "AB A", Options( 20.0 ), direct ) );
        ASSERT_TRUE( Near( direct.width, first->width, 1e-12 ) && Near( direct.height, first->height, 1e-12 ) && direct.outline.GetPointCount() == first->outline.GetPointCount() );

        // every part of the question counts: size, text, spacing, box width, alignment, line height and kerning
        STextLayoutOptions other = Options( 20.0 );
        TTextLayoutResultNoLockPtr sizeTwenty = first;
        ASSERT_TRUE( cache.Get( font, "AB A", Options( 21.0 ) ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        ASSERT_TRUE( cache.Get( font, "AB B", Options( 20.0 ) ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        other.letterSpacing = 0.1;
        TTextLayoutResultNoLockPtr spaced = cache.Get( font, "AB A", other );
        ASSERT_TRUE( spaced.GetPointerAlways() != sizeTwenty.GetPointerAlways() && spaced->width > sizeTwenty->width );
        other = Options( 20.0 );
        other.boxWidth = 30.0;
        ASSERT_TRUE( cache.Get( font, "AB A", other ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        other = Options( 20.0 );
        other.align = TEXTALIGN_RIGHT;
        ASSERT_TRUE( cache.Get( font, "AB A", other ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        other = Options( 20.0 );
        other.lineHeight = 1.5;
        ASSERT_TRUE( cache.Get( font, "AB A", other ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        other = Options( 20.0 );
        other.kerning = false;
        ASSERT_TRUE( cache.Get( font, "AB A", other ).GetPointerAlways() != sizeTwenty.GetPointerAlways() );
        ASSERT_TRUE( 8 == cache.GetEntryCount() );

        // a size that differs by the last bit is another size
        ASSERT_TRUE( cache.Find( font, "AB A", Options( 20.0 + 1e-12 ) ).IsNULL() );

        // another font object is another font, even with the same glyphs
        TGlyphOutlineFontPtr twin( GUCEF_NEW CCountingBoxFont() );
        ASSERT_TRUE( cache.Find( twin, "AB A", Options( 20.0 ) ).IsNULL() );
        ASSERT_TRUE( cache.Get( twin, "AB A", Options( 20.0 ) ).GetPointerAlways() != sizeTwenty.GetPointerAlways() && 9 == cache.GetEntryCount() );

        // no font gives no layout
        ASSERT_TRUE( cache.Get( TGlyphOutlineFontPtr(), "AB", Options( 20.0 ) ).IsNULL() );

        // the font of a registry by name
        CGlyphOutlineRegistry registry;
        ASSERT_TRUE( registry.RegisterFont( "box", font ) );
        ASSERT_TRUE( cache.Get( registry, "box", "AB A", Options( 20.0 ) ).GetPointerAlways() == sizeTwenty.GetPointerAlways() );
        ASSERT_TRUE( cache.Get( registry, "missing", "AB A", Options( 20.0 ) ).IsNULL() );

        // dropping the entries of a font leaves the pointers that were handed out valid
        cache.RemoveFont( font );
        ASSERT_TRUE( 1 == cache.GetEntryCount() && cache.Find( font, "AB A", Options( 20.0 ) ).IsNULL() );
        ASSERT_TRUE( sizeTwenty->lineCount == 1 && sizeTwenty->width > 0.0 );
        cache.Clear();
        ASSERT_TRUE( 0 == cache.GetEntryCount() && 0 == cache.GetByteSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEffects: the layout cache drops the least recently used layouts over its budget" )
    try
    {
        TGlyphOutlineFontPtr font( GUCEF_NEW CCountingBoxFont() );
        CTextLayoutCache cache( 1024 * 1024 );

        TTextLayoutResultNoLockPtr oldest = cache.Get( font, "AAAAAAAAAAAAAAAAAAAA", Options( 10.0 ) );
        ASSERT_TRUE( !oldest.IsNULL() );
        const UInt32 oneEntry = cache.GetByteSize();
        ASSERT_TRUE( oneEntry > 100 );

        // a budget for two entries
        cache.SetMaxBytes( oneEntry * 2 + oneEntry / 2 );
        cache.Get( font, "AAAAAAAAAAAAAAAAAAAA", Options( 11.0 ) );
        // the oldest is used again, so the next one to go is the second
        ASSERT_TRUE( cache.Get( font, "AAAAAAAAAAAAAAAAAAAA", Options( 10.0 ) ).GetPointerAlways() == oldest.GetPointerAlways() );
        cache.Get( font, "AAAAAAAAAAAAAAAAAAAA", Options( 12.0 ) );
        ASSERT_TRUE( 2 == cache.GetEntryCount() && cache.GetByteSize() <= cache.GetMaxBytes() );
        ASSERT_TRUE( !cache.Find( font, "AAAAAAAAAAAAAAAAAAAA", Options( 10.0 ) ).IsNULL() && cache.Find( font, "AAAAAAAAAAAAAAAAAAAA", Options( 11.0 ) ).IsNULL() );

        // a layout that is over the budget on its own is kept, and the one that was held stays valid when it is evicted
        cache.SetMaxBytes( 10 );
        ASSERT_TRUE( cache.GetEntryCount() <= 1 );
        ASSERT_TRUE( oldest->lineCount == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEffects: the effects know their reach and tell themselves apart" )
    try
    {
        STextEffects none;
        Float64 l = 1, t = 1, r = 1, b = 1;
        none.GetReach( l, t, r, b );
        ASSERT_TRUE( !none.HasEffects() && 0.0 == l && 0.0 == t && 0.0 == r && 0.0 == b );

        STextEffects outline;
        outline.outlineWidth = 2.0;
        outline.GetReach( l, t, r, b );
        ASSERT_TRUE( outline.HasEffects() && 2.0 == l && 2.0 == t && 2.0 == r && 2.0 == b );

        // a hard shadow down and to the right reaches further there, and nothing to the left and above when the outline is there
        STextEffects shadow;
        shadow.hasShadow = true;
        shadow.shadowOffsetX = 3.0;
        shadow.shadowOffsetY = 4.0;
        shadow.GetReach( l, t, r, b );
        ASSERT_TRUE( 0.0 == l && 0.0 == t && 3.0 == r && 4.0 == b );
        shadow.outlineWidth = 2.0;
        shadow.GetReach( l, t, r, b );
        ASSERT_TRUE( 2.0 == l && 2.0 == t && 5.0 == r && 6.0 == b );

        // a blur adds three standard deviations on every side of the shadow
        shadow.outlineWidth = 0.0;
        shadow.shadowBlur = 2.0;
        shadow.GetReach( l, t, r, b );
        ASSERT_TRUE( 3.0 == l && 2.0 == t && 9.0 == r && 10.0 == b );

        // the key and the comparison see every setting that matters
        STextEffects a, c;
        CORE::CString keyA, keyC;
        a.AppendKey( keyA );
        c.AppendKey( keyC );
        ASSERT_TRUE( a == c && keyA == keyC );
        c.fillColour = SRgba8( 255, 255, 254, 255 );
        keyC = CORE::CString::Empty;
        c.AppendKey( keyC );
        ASSERT_TRUE( !( a == c ) && keyA != keyC );
        c = a;
        c.outlineWidth = 1.0;
        keyC = CORE::CString::Empty;
        c.AppendKey( keyC );
        ASSERT_TRUE( !( a == c ) && keyA != keyC );
        c = a;
        c.hasShadow = true;
        keyC = CORE::CString::Empty;
        c.AppendKey( keyC );
        ASSERT_TRUE( !( a == c ) && keyA != keyC );
        // the settings of a shadow that is not there do not count
        c = a;
        c.shadowOffsetX = 5.0;
        keyC = CORE::CString::Empty;
        c.AppendKey( keyC );
        ASSERT_TRUE( a == c && keyA == keyC );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEffects: the nodes of a text are the shadow, the outline and the fill, from the bottom up" )
    try
    {
        STextLayoutResult layout;
        TGlyphOutlineFontPtr font( GUCEF_NEW CCountingBoxFont() );
        ASSERT_TRUE( CTextLayout::Layout( *font, "AB", Options( 100.0 ), layout ) );

        STextEffects effects;
        effects.fillColour = SRgba8( 255, 0, 0, 255 );
        CDrawing plain;
        ASSERT_TRUE( 1 == CTextDrawingBuilder::AddText( layout, effects, 0.0, 0.0, plain ) && 1 == plain.GetNodeCount() );
        SRgba8 colour;
        ASSERT_TRUE( plain.GetNode( 0 ).style.base.fill.GetColour().ResolveColour( CDrawingParameters(), colour ) && 255 == colour.r && 0 == colour.g );
        ASSERT_FALSE( plain.GetNode( 0 ).style.base.stroke.IsVisible() );

        // an outline: a stroke of twice its width in its colour, round, below the fill
        effects.outlineWidth = 4.0;
        effects.outlineColour = SRgba8( 0, 0, 255, 255 );
        CDrawing outlined;
        ASSERT_TRUE( 2 == CTextDrawingBuilder::AddText( layout, effects, 0.0, 0.0, outlined ) && 2 == outlined.GetNodeCount() );
        const CDrawingNode& band = outlined.GetNode( 0 );
        ASSERT_TRUE( band.style.base.stroke.IsVisible() && 8.0 == band.style.base.strokeWidth.ResolveNumber( CDrawingParameters(), 0.0 ) && (Int32) JOIN_ROUND == band.style.base.join );
        ASSERT_TRUE( band.style.base.stroke.GetColour().ResolveColour( CDrawingParameters(), colour ) && 255 == colour.b && 0 == colour.r );
        ASSERT_TRUE( outlined.GetNode( 1 ).style.base.fill.GetColour().ResolveColour( CDrawingParameters(), colour ) && 255 == colour.r && !outlined.GetNode( 1 ).style.base.stroke.IsVisible() );
        // both are made of the same outlines
        ASSERT_TRUE( band.pathData == outlined.GetNode( 1 ).pathData && !band.pathData.IsNULLOrEmpty() );

        // a hard shadow is a node below that takes the outline with it, moved by the offset
        effects.hasShadow = true;
        effects.shadowOffsetX = 6.0;
        effects.shadowOffsetY = 7.0;
        effects.shadowColour = SRgba8( 0, 0, 0, 255 );
        CDrawing shadowed;
        ASSERT_TRUE( 3 == CTextDrawingBuilder::AddText( layout, effects, 0.0, 0.0, shadowed ) );
        ASSERT_TRUE( 8.0 == shadowed.GetNode( 0 ).style.base.strokeWidth.ResolveNumber( CDrawingParameters(), 0.0 ) && shadowed.GetNode( 0 ).pathData != shadowed.GetNode( 1 ).pathData );
        ASSERT_TRUE( shadowed.GetNode( 0 ).style.base.fill.GetColour().ResolveColour( CDrawingParameters(), colour ) && 0 == colour.r && 0 == colour.b && 255 == colour.a );

        // a soft shadow is an effect of the lowest shape, not a node
        effects.shadowBlur = 3.0;
        CDrawing soft;
        ASSERT_TRUE( 2 == CTextDrawingBuilder::AddText( layout, effects, 0.0, 0.0, soft ) );
        ASSERT_TRUE( soft.GetNode( 0 ).style.base.hasEffects && 1 == soft.GetNode( 0 ).style.base.effects.size() && !soft.GetNode( 1 ).style.base.hasEffects );
        ASSERT_TRUE( 3.0 == soft.GetNode( 0 ).style.base.effects[ 0 ].blur.ResolveNumber( CDrawingParameters(), 0.0 ) && 6.0 == soft.GetNode( 0 ).style.base.effects[ 0 ].offsetX.ResolveNumber( CDrawingParameters(), 0.0 ) );
        effects.outlineWidth = 0.0;
        CDrawing softPlain;
        ASSERT_TRUE( 1 == CTextDrawingBuilder::AddText( layout, effects, 0.0, 0.0, softPlain ) && softPlain.GetNode( 0 ).style.base.hasEffects );

        // text without shapes gives no nodes
        STextLayoutResult blank;
        ASSERT_TRUE( CTextLayout::Layout( *font, "   ", Options( 100.0 ), blank ) );
        CDrawing nothing;
        ASSERT_TRUE( 0 == CTextDrawingBuilder::AddText( blank, effects, 0.0, 0.0, nothing ) && 0 == nothing.GetNodeCount() );

        // the drawing can be written and read as any drawing
        CORE::CDataNode node;
        ASSERT_TRUE( shadowed.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
        CDrawing read;
        ASSERT_TRUE( read.Deserialize( node, CORE::CDataNodeSerializableSettings() ) && 3 == read.GetNodeCount() && read.GetNode( 0 ).pathData == shadowed.GetNode( 0 ).pathData );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEffects: the outline reaches its width beyond the glyphs and the shadow lies where it is offset to" )
    try
    {
        STextLayoutResult layout;
        TGlyphOutlineFontPtr font( GUCEF_NEW CCountingBoxFont() );
        ASSERT_TRUE( CTextLayout::Layout( *font, "A", Options( 100.0 ), layout ) );
        Float64 inkLeft = 0.0, inkTop = 0.0, inkRight = 0.0, inkBottom = 0.0;
        ASSERT_TRUE( layout.outline.GetBounds( inkLeft, inkTop, inkRight, inkBottom ) );

        // the letters alone
        STextEffects effects;
        CDrawing plain;
        CTextDrawingBuilder::AddText( layout, effects, 10.0, 20.0, plain );
        Float32 l = 0, t = 0, r = 0, b = 0;
        ASSERT_TRUE( MeshBounds( plain, l, t, r, b ) );
        ASSERT_TRUE( Near( l, 10.0 + inkLeft, 0.01 ) && Near( t, 20.0 + inkTop, 0.01 ) && Near( r, 10.0 + inkRight, 0.01 ) && Near( b, 20.0 + inkBottom, 0.01 ) );

        // the outline: its width on every side
        effects.outlineWidth = 4.0;
        CDrawing outlined;
        CTextDrawingBuilder::AddText( layout, effects, 10.0, 20.0, outlined );
        ASSERT_TRUE( MeshBounds( outlined, l, t, r, b ) );
        ASSERT_TRUE( Near( l, 10.0 + inkLeft - 4.0, 0.05 ) && Near( t, 20.0 + inkTop - 4.0, 0.05 ) && Near( r, 10.0 + inkRight + 4.0, 0.05 ) && Near( b, 20.0 + inkBottom + 4.0, 0.05 ) );

        // a hard shadow: the outlined letters again, moved by the offset, so the box reaches there and the other side stays
        effects.hasShadow = true;
        effects.shadowOffsetX = 6.0;
        effects.shadowOffsetY = 7.0;
        CDrawing shadowed;
        CTextDrawingBuilder::AddText( layout, effects, 10.0, 20.0, shadowed );
        ASSERT_TRUE( MeshBounds( shadowed, l, t, r, b ) );
        ASSERT_TRUE( Near( l, 10.0 + inkLeft - 4.0, 0.05 ) && Near( t, 20.0 + inkTop - 4.0, 0.05 ) && Near( r, 10.0 + inkRight + 4.0 + 6.0, 0.05 ) && Near( b, 20.0 + inkBottom + 4.0 + 7.0, 0.05 ) );

        // the ink bounds say the same
        Float64 bl, bt, br, bb;
        ASSERT_TRUE( CTextDrawingBuilder::GetInkBounds( layout, effects, 10.0, 20.0, bl, bt, br, bb ) );
        ASSERT_TRUE( Near( bl, l, 0.05 ) && Near( bt, t, 0.05 ) && Near( br, r, 0.05 ) && Near( bb, b, 0.05 ) );

        // a soft shadow adds geometry that reaches beyond the letters by at least the offset, and no further than the reach says
        effects.hasShadow = true;
        effects.outlineWidth = 0.0;
        effects.shadowBlur = 2.0;
        CDrawing soft;
        CTextDrawingBuilder::AddText( layout, effects, 10.0, 20.0, soft );
        UInt32 softVertices = 0, plainVertices = 0;
        Float32 sl, st, sr, sb;
        ASSERT_TRUE( MeshBounds( soft, sl, st, sr, sb, &softVertices ) && MeshBounds( plain, l, t, r, b, &plainVertices ) );
        ASSERT_TRUE( softVertices > plainVertices && sr >= r + 6.0f - 0.05f && sb >= b + 7.0f - 0.05f );
        ASSERT_TRUE( CTextDrawingBuilder::GetInkBounds( layout, effects, 10.0, 20.0, bl, bt, br, bb ) );
        ASSERT_TRUE( sl >= bl - 0.05 && st >= bt - 0.05 && sr <= br + 0.05 && sb <= bb + 0.05 );

        // no shapes, no bounds
        STextLayoutResult blank;
        ASSERT_FALSE( CTextDrawingBuilder::GetInkBounds( blank, effects, 0.0, 0.0, bl, bt, br, bb ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextEffects: the drawing of a text has room for its effects and takes its layout from the cache" )
    try
    {
        CCountingBoxFont* boxFont = GUCEF_NEW CCountingBoxFont();
        TGlyphOutlineFontPtr font( boxFont );
        CTextLayoutCache cache;
        STextEffects effects;
        effects.outlineWidth = 3.0;
        effects.hasShadow = true;
        effects.shadowOffsetX = 5.0;
        effects.shadowOffsetY = 2.0;

        CDrawing drawing;
        Float64 originX = 0.0, originY = 0.0;
        ASSERT_TRUE( CTextDrawingBuilder::BuildDrawing( cache, font, "AB", Options( 50.0 ), effects, drawing, originX, originY ) );
        TTextLayoutResultNoLockPtr layout = cache.Find( font, "AB", Options( 50.0 ) );
        ASSERT_TRUE( !layout.IsNULL() );
        ASSERT_TRUE( 3.0 == originX && 3.0 == originY && 3 == drawing.GetNodeCount() );
        ASSERT_TRUE( Near( drawing.GetWidth(), 3.0 + layout->width + 8.0, 1e-9 ) && Near( drawing.GetHeight(), 3.0 + layout->height + 5.0, 1e-9 ) );

        // everything that is drawn is inside of the drawing
        Float32 l = 0, t = 0, r = 0, b = 0;
        ASSERT_TRUE( MeshBounds( drawing, l, t, r, b ) );
        ASSERT_TRUE( l >= -0.05f && t >= -0.05f && r <= drawing.GetWidth() + 0.05 && b <= drawing.GetHeight() + 0.05 );

        // a second drawing of the same text does not lay out again, and a drawing that was filled is emptied first
        const UInt32 requests = boxFont->m_glyphRequests;
        ASSERT_TRUE( CTextDrawingBuilder::BuildDrawing( cache, font, "AB", Options( 50.0 ), effects, drawing, originX, originY ) && 3 == drawing.GetNodeCount() && requests == boxFont->m_glyphRequests );

        ASSERT_FALSE( CTextDrawingBuilder::BuildDrawing( cache, TGlyphOutlineFontPtr(), "AB", Options( 50.0 ), effects, drawing, originX, originY ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
