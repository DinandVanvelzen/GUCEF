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

#ifndef GUCEF_VECTORGFX_CGLYPHFONTMETRICS_H
#define GUCEF_VECTORGFX_CGLYPHFONTMETRICS_H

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


/** The vertical measures of a font, in ems (one em is the size the font is set at) */
class GUCEF_VECTORGFX_PUBLIC_CPP CGlyphFontMetrics
{
    public:

    CGlyphFontMetrics( void ) : m_ascent( 0.8 ), m_descent( 0.2 ), m_lineGap( 0.0 ), m_capHeight( 0.7 ), m_xHeight( 0.5 ) {}

    /** Above the baseline */
    Float64 GetAscent( void ) const { return m_ascent; }
    void SetAscent( Float64 ascent ) { m_ascent = ascent; }

    /** Below the baseline, a positive number */
    Float64 GetDescent( void ) const { return m_descent; }
    void SetDescent( Float64 descent ) { m_descent = descent; }

    /** Extra room between two lines */
    Float64 GetLineGap( void ) const { return m_lineGap; }
    void SetLineGap( Float64 lineGap ) { m_lineGap = lineGap; }

    /** Height of the capital letters */
    Float64 GetCapHeight( void ) const { return m_capHeight; }
    void SetCapHeight( Float64 capHeight ) { m_capHeight = capHeight; }

    /** Height of the small letters without ascenders */
    Float64 GetXHeight( void ) const { return m_xHeight; }
    void SetXHeight( Float64 xHeight ) { m_xHeight = xHeight; }

    /** The distance from baseline to baseline of two lines of text, in ems */
    Float64 GetLineHeight( void ) const { return m_ascent + m_descent + m_lineGap; }

    private:

    Float64 m_ascent;
    Float64 m_descent;
    Float64 m_lineGap;
    Float64 m_capHeight;
    Float64 m_xHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CGLYPHFONTMETRICS_H ? */
