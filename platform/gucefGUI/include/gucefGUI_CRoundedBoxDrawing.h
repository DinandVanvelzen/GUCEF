/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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


#ifndef GUCEF_GUI_CROUNDEDBOXDRAWING_H
#define GUCEF_GUI_CROUNDEDBOXDRAWING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

class CGUIContext;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The vector drawing that draws a box with rounded corners: a fill, and an outline that lies inside the box. Every context registers it
 *  under GetDrawingName() when it is made, so a skin (CVectorSkin) and the CornerRadii property of a widget draw boxes of any size with
 *  true corners and a true outline width.
 *
 *  Drawing in the units of logical pixels (VECTORFIT_UNITS) with the parameters width and height (the size of the box, set by the
 *  command), rtl, rtr, rbr and rbl (the radius of the top left, top right, bottom right and bottom left corner; a radius is never larger
 *  than half of the shortest side), fill and outline (colours "#rrggbbaa") and outlineWidth.
 */
class GUCEF_GUI_PUBLIC_CPP CRoundedBoxDrawing
{
    public:

    /** The name the drawing is registered under */
    static const CString& GetDrawingName( void );

    /** The drawing; a new one for every call */
    static VECTORGFX::TDrawingNoLockPtr Create( void );

    /**
     *  The radii of the text of the CornerRadii property: one number for all four corners, or "topleft,topright,bottomright,bottomleft".
     *  False, with zeros, when the text is empty or no such list.
     */
    static bool ParseRadii( const CString& radii, Float32 values[ 4 ] );

    /**
     *  The parameters of the drawing (the 'name=value' pairs joined with ';' that a vector command holds) for a box: the radii are the text
     *  of the CornerRadii property, 'scale' multiplies the radii and the outline width (the layout scale of the widget)
     */
    static CString MakeParameters( const CString& radii, const CColour& fill, const CColour& outline, Int32 outlineWidth, Float32 scale );

    /** Adds the vector command that draws a box in 'area' to 'commands'; false when the context has no such drawing */
    static bool Paint( CGUIContext& context, const CRect& area, const CString& radii, const CColour& fill, const CColour& outline, Int32 outlineWidth, Float32 scale, CDrawSurface::TCommandVector& commands );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CROUNDEDBOXDRAWING_H ? */
