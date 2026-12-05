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

#ifndef GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H
#define GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H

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
struct GUCEF_VECTORGFX_PUBLIC_CPP SGlyphFontMetrics
{
    Float64 ascent;         /**< above the baseline */
    Float64 descent;        /**< below the baseline, a positive number */
    Float64 lineGap;        /**< extra room between two lines */
    Float64 capHeight;      /**< height of the capital letters */
    Float64 xHeight;        /**< height of the small letters without ascenders */

    SGlyphFontMetrics( void ) : ascent( 0.8 ), descent( 0.2 ), lineGap( 0.0 ), capHeight( 0.7 ), xHeight( 0.5 ) {}

    /** The distance from baseline to baseline of two lines of text, in ems */
    Float64 GetLineHeight( void ) const { return ascent + descent + lineGap; }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H ? */
