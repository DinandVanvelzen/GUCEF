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

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUT_H
#define GUCEF_VECTORGFX_CTEXTLAYOUT_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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
 *  Lays out text with the glyphs of a font: UTF-8 in, outlines out. Lines break at the line feed characters, and at spaces when the box
 *  has a width (a word that is wider than the box is cut where it no longer fits). Kerning is the pair adjustment of the font; there is no
 *  shaping of scripts that need it (Arabic, Indic scripts) and no right to left text: such text comes out in the order it is written.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CTextLayout
{
    public:

    /** The code points of UTF-8 text; bytes that are not valid UTF-8 give U+FFFD */
    static void DecodeUtf8( const char* text, UInt32 byteLength, GUCEF::vector< UInt32 >& codePoints );

    static bool Layout( const CGlyphOutlineFont& font, const CORE::CString& text, const STextLayoutOptions& options, STextLayoutResult& result );

    /** The width of the text on one line, without breaking it: what Layout() gives as 'width' for a box of no width and a text without line feeds */
    static Float64 MeasureWidth( const CGlyphOutlineFont& font, const CORE::CString& text, Float64 size, Float64 letterSpacing, bool kerning = true );

    private:

    CTextLayout( void );
    ~CTextLayout();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CTEXTLAYOUT_H ? */
