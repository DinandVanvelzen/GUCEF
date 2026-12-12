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

#ifndef GUCEF_VECTORGFX_CDRAWINGNODE_H
#include "gucefVECTORGFX_CDrawingNode.h"
#define GUCEF_VECTORGFX_CDRAWINGNODE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGNODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#include "gucefVECTORGFX_CDrawingEffect.h"
#define GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#endif /* GUCEF_VECTORGFX_CDRAWINGEFFECT_H ? */

#include "gucefVECTORGFX_CTextDrawingBuilder.h"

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

/** A shape node with the glyphs of the text, moved to (x, y): filled in a colour, and stroked in a colour when 'strokeWidth' is more than 0 */
CDrawingNode*
MakeShape( const CShapePath& glyphs, Float64 x, Float64 y, const SRgba8& fill, Float64 strokeWidth, const SRgba8& stroke )
{GUCEF_TRACE;

    CShapePath placed( glyphs );
    placed.Transform( CAffine2D::Translation( x, y ) );

    CDrawingNode* node = GUCEF_NEW CDrawingNode();
    node->kind = DRAWINGNODE_SHAPE;
    node->SetPath( placed );
    node->style.base.fill.SetSolid( CDrawingValue::FromColour( fill ) );
    if ( strokeWidth > 0.0 )
    {
        node->style.base.stroke.SetSolid( CDrawingValue::FromColour( stroke ) );
        node->style.base.strokeWidth = CDrawingValue::FromNumber( strokeWidth );
        node->style.base.join = (Int32) JOIN_ROUND;
        node->style.base.cap = (Int32) CAP_ROUND;
    }
    else
    {
        node->style.base.stroke.SetNone();
    }
    node->style.base.fillRule = (Int32) FILLRULE_NON_ZERO;
    return node;
}

}

/*-------------------------------------------------------------------------*/

UInt32
CTextDrawingBuilder::AddText( const STextLayoutResult& layout, const STextEffects& effects, Float64 originX, Float64 originY, CDrawing& drawing )
{GUCEF_TRACE;

    if ( layout.outline.IsEmpty() )
        return 0;

    UInt32 added = 0;
    const bool outlined = effects.outlineWidth > 0.0;
    const Float64 strokeWidth = outlined ? 2.0 * effects.outlineWidth : 0.0;
    const bool softShadow = effects.hasShadow && effects.shadowBlur > 0.0;

    // a hard shadow is a copy of what is above it, the outline included
    if ( effects.hasShadow && !softShadow )
    {
        drawing.AddNode( MakeShape( layout.outline, originX + effects.shadowOffsetX, originY + effects.shadowOffsetY, effects.shadowColour, strokeWidth, effects.shadowColour ) );
        ++added;
    }

    CDrawingNode* lowest = GUCEF_NULL;
    if ( outlined )
    {
        lowest = MakeShape( layout.outline, originX, originY, effects.outlineColour, strokeWidth, effects.outlineColour );
        drawing.AddNode( lowest );
        ++added;
    }

    CDrawingNode* fill = MakeShape( layout.outline, originX, originY, effects.fillColour, 0.0, effects.fillColour );
    drawing.AddNode( fill );
    ++added;
    if ( GUCEF_NULL == lowest )
        lowest = fill;

    // a soft shadow is an effect of the lowest shape: the drawing makes the blur
    if ( softShadow )
    {
        CDrawingEffect effect;
        effect.kind = DRAWINGEFFECT_SHADOW;
        effect.offsetX = CDrawingValue::FromNumber( effects.shadowOffsetX );
        effect.offsetY = CDrawingValue::FromNumber( effects.shadowOffsetY );
        effect.blur = CDrawingValue::FromNumber( effects.shadowBlur );
        effect.colour = CDrawingValue::FromColour( effects.shadowColour );
        effect.strength = CDrawingValue::FromNumber( 1.0 );
        lowest->style.base.hasEffects = true;
        lowest->style.base.effects.push_back( effect );
    }
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CTextDrawingBuilder::BuildDrawing( CTextLayoutCache& cache, const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options,
                                   const STextEffects& effects, CDrawing& drawing, Float64& originX, Float64& originY )
{GUCEF_TRACE;

    TTextLayoutResultNoLockPtr layout = cache.Get( font, text, options );
    if ( layout.IsNULL() )
        return false;

    Float64 left, top, right, bottom;
    effects.GetReach( left, top, right, bottom );
    originX = left;
    originY = top;

    drawing.Clear();
    drawing.SetSize( left + layout->width + right, top + layout->height + bottom );
    AddText( *layout, effects, originX, originY, drawing );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextDrawingBuilder::GetInkBounds( const STextLayoutResult& layout, const STextEffects& effects, Float64 originX, Float64 originY,
                                   Float64& left, Float64& top, Float64& right, Float64& bottom )
{GUCEF_TRACE;

    Float64 minX, minY, maxX, maxY;
    if ( layout.outline.IsEmpty() || !layout.outline.GetBounds( minX, minY, maxX, maxY ) )
        return false;

    Float64 reachLeft, reachTop, reachRight, reachBottom;
    effects.GetReach( reachLeft, reachTop, reachRight, reachBottom );
    left = originX + minX - reachLeft;
    top = originY + minY - reachTop;
    right = originX + maxX + reachRight;
    bottom = originY + maxY + reachBottom;
    return true;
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
