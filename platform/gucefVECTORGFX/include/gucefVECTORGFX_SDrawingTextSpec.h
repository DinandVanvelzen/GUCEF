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

#ifndef GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H
#define GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H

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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#include "gucefVECTORGFX_STextLayoutOptions.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H ? */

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


/** Where text sits in its box vertically */
enum EDrawingVerticalAlign
{
    DRAWINGVALIGN_TOP = 0 ,     /**< the top of the capital letters of the first line is at the top of the box */
    DRAWINGVALIGN_MIDDLE  ,     /**< the lines, from the top of the capitals of the first to the baseline of the last, are centred in the box */
    DRAWINGVALIGN_BOTTOM  ,     /**< the baseline of the last line is at the bottom of the box */
    DRAWINGVALIGN_BASELINE      /**< the baseline of the first line is at the top of the box (its y) */
};
typedef enum EDrawingVerticalAlign TDrawingVerticalAlign;

/**
 *  The text of a text shape of a drawing: what is written, with which font and where. The text becomes the outline of a shape
 *  (BuildPath), so it is filled, stroked and given effects like any other shape, with a gradient over the box of the letters.
 *
 *  Attributes of the node: text (the text or a "$parameter"), font (the name of a font in CGlyphOutlineRegistry), font-size, letter-spacing
 *  (in ems), text-box ("x y width height"), text-align (left, center, right), text-valign (top, middle, bottom, baseline), text-fit (none,
 *  shrink) and text-min-size. A box with a width makes the text break into lines of that width, unless it is to shrink: then it stays
 *  on one line and the size is made smaller, down to the minimum, until it fits. Without a box width the x of the box is where the
 *  text starts, is centred on or ends, as the alignment says.
 */
struct GUCEF_VECTORGFX_PUBLIC_CPP SDrawingTextSpec
{
    CDrawingValue text;
    CORE::CString font;
    CDrawingValue size;
    CDrawingValue letterSpacing;
    CDrawingValue box[ 4 ];
    Int32 align;                    /**< a TTextAlign */
    Int32 verticalAlign;            /**< a TDrawingVerticalAlign */
    bool shrink;
    CDrawingValue minSize;

    SDrawingTextSpec( void );

    bool operator==( const SDrawingTextSpec& other ) const;

    /** The outline of the text with the values of the parameters, placed in the units of the drawing; false when the font is not registered */
    bool BuildPath( const CDrawingParameters& parameters, CShapePath& path ) const;

    bool Write( CORE::CDataNode& node ) const;

    bool Read( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H ? */
