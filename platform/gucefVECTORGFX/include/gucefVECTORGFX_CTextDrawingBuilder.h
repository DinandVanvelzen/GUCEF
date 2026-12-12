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


#ifndef GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H
#define GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#include "gucefVECTORGFX_STextLayoutOptions.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#include "gucefVECTORGFX_STextLayoutResult.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H ? */

#ifndef GUCEF_VECTORGFX_STEXTEFFECTS_H
#include "gucefVECTORGFX_STextEffects.h"
#define GUCEF_VECTORGFX_STEXTEFFECTS_H
#endif /* GUCEF_VECTORGFX_STEXTEFFECTS_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H
#include "gucefVECTORGFX_CTextLayoutCache.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUTCACHE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the shapes of a laid out text with its effects (see STextEffects) as nodes of a drawing, so that the text is tessellated,
 *  rasterized, cached and fitted like any other drawing: from the bottom up the shadow, the outline stroke and the fill, all of them
 *  made of the same glyph outlines of the layout (CShapePath). The outline is a stroke of those outlines (CPathStroker, by way of the
 *  drawing), twice the outline width wide, drawn below the fill so that only the half outside of the glyphs shows.
 *
 *  The shapes are plain nodes with the paths of the text and no parameters, so a drawing made here can be written as a .gupvgfx file.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CTextDrawingBuilder
{
    public:

    /**
     *  Adds the shapes of the text to the end of 'drawing' (so on top of what is there), with the top left corner of the text block at
     *  (originX, originY) in the units of the drawing. Gives the number of nodes added: 0 for a text without shapes (blank text).
     */
    static UInt32 AddText( const STextLayoutResult& layout, const STextEffects& effects, Float64 originX, Float64 originY, CDrawing& drawing );

    /**
     *  Makes 'drawing' the drawing of one text: its size is that of the text block with room around it for what the effects reach, and
     *  the text sits where that room leaves it, so the drawing shows all of the effects when it is placed with a fit. The layout comes
     *  from the cache. 'originX' and 'originY' are given back as the place of the text block in the drawing. False when there is no font
     *  or the layout fails.
     */
    static bool BuildDrawing( CTextLayoutCache& cache, const TGlyphOutlineFontPtr& font, const CORE::CString& text, const STextLayoutOptions& options,
                              const STextEffects& effects, CDrawing& drawing, Float64& originX, Float64& originY );

    /**
     *  The box that the letters and their effects cover, for a text block at (originX, originY): the bounds of the glyph outlines grown by
     *  the reach of the effects. False when the layout has no shapes.
     */
    static bool GetInkBounds( const STextLayoutResult& layout, const STextEffects& effects, Float64 originX, Float64 originY,
                              Float64& left, Float64& top, Float64& right, Float64& bottom );

    private:

    CTextDrawingBuilder( void );
    ~CTextDrawingBuilder();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CTEXTDRAWINGBUILDER_H ? */
