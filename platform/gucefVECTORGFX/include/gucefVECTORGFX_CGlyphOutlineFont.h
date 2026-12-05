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

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H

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

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H
#include "gucefVECTORGFX_SGlyphFontMetrics.h"
#define GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H
#endif /* GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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
 *  A font that gives the outlines of its glyphs, as a plugin opens it from font data (see CGlyphOutlineRegistry).
 *
 *  All measures are in ems: a glyph that is as high as the font size is 1 high. Outlines have their origin on the baseline at the left
 *  of the glyph and run with Y downward (a glyph rises toward negative Y), like the drawings that text is part of. A font is used by
 *  several threads: its calls are safe to make at the same time.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CGlyphOutlineFont
{
    public:

    CGlyphOutlineFont( void );

    virtual ~CGlyphOutlineFont();

    virtual SGlyphFontMetrics GetMetrics( void ) const = 0;

    /** Whether the font has a glyph of its own for the code point (not the replacement glyph) */
    virtual bool HasGlyph( UInt32 codePoint ) const = 0;

    /**
     *  The outline (appended to 'outline') and the advance of the glyph of the code point; the replacement glyph of the font for a code
     *  point it does not have. A glyph without a shape (a space) gives an empty outline and its advance. False when there is no glyph at all.
     */
    virtual bool GetGlyph( UInt32 codePoint, CShapePath& outline, Float64& advance ) const = 0;

    /** The adjustment of the distance between two glyphs, in ems (0 when the font has none) */
    virtual Float64 GetKerning( UInt32 leftCodePoint, UInt32 rightCodePoint ) const = 0;

    private:

    CGlyphOutlineFont( const CGlyphOutlineFont& src );
    CGlyphOutlineFont& operator=( const CGlyphOutlineFont& src );
};

typedef CORE::CTSharedPtr< CGlyphOutlineFont, MT::CMutex >  TGlyphOutlineFontPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */
