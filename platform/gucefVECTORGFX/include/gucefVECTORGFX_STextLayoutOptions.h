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

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#define GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H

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


/** How lines of text are aligned inside the width of the box */
enum ETextAlign
{
    TEXTALIGN_LEFT = 0 ,
    TEXTALIGN_CENTER   ,
    TEXTALIGN_RIGHT
};
typedef enum ETextAlign TTextAlign;

/** What CTextLayout is asked for */
struct GUCEF_VECTORGFX_PUBLIC_CPP STextLayoutOptions
{
    Float64 size;               /**< the size of the font (one em) in the units of the output */
    Float64 letterSpacing;      /**< extra room behind every glyph, in ems */
    Float64 boxWidth;           /**< the width that lines break at and are aligned in; 0 for lines that are as long as their text */
    TTextAlign align;
    Float64 lineHeight;         /**< the distance between lines as a factor of the line height of the font */
    bool kerning;               /**< use the kerning of the font */

    STextLayoutOptions( void ) : size( 16.0 ), letterSpacing( 0.0 ), boxWidth( 0.0 ), align( TEXTALIGN_LEFT ), lineHeight( 1.0 ), kerning( true ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H ? */
