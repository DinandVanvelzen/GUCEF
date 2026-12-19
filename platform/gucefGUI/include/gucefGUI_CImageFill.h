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


#ifndef GUCEF_GUI_CIMAGEFILL_H
#define GUCEF_GUI_CIMAGEFILL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws part of a picture, for a progress bar, a cooldown or a picture that repeats: the drawing commands of a filled picture
 *  (FillMethod, FillAmount, FillOrigin and FillClockwise) and of a tiled one. The commands are plain image commands, so every driver
 *  draws them.
 *
 *  A horizontal or vertical fill shows the part of the picture that is the amount of its width or height from the origin edge. A radial
 *  fill shows the part of a pie that the amount of its sweep covers: Radial90 around a corner (the origins BottomLeft, TopLeft,
 *  TopRight, BottomRight), Radial180 around the middle of an edge (Bottom, Left, Top, Right), Radial360 around the centre, starting at
 *  an edge (Bottom, Right, Top, Left). Clockwise fills from the start of the origin on in the direction of the clock; counter
 *  clockwise fills from the far end of a quarter or half, and from the start of a full circle. The pie is drawn as rows of the
 *  picture, at most RADIALROWS of them: the edge of the pie is as exact as the height of a row.
 */
class GUCEF_GUI_PUBLIC_CPP CImageFill
{
    public:

    enum EMethod
    {
        METHOD_NONE         = 0 ,
        METHOD_HORIZONTAL   = 1 ,
        METHOD_VERTICAL     = 2 ,
        METHOD_RADIAL90     = 3 ,
        METHOD_RADIAL180    = 4 ,
        METHOD_RADIAL360    = 5
    };

    /** The most rows a radial fill is made of */
    enum
    {
        RADIALROWS = 256
    };

    /** The most images a tiled picture is made of; a bigger number is drawn as one stretched picture */
    enum
    {
        MAXTILES = 4096
    };

    /** The method a FillMethod text names; METHOD_NONE for "None", an empty text and any other text */
    static EMethod ParseMethod( const CString& method );

    /**
     *  Adds the commands that draw the part of the picture. 'target' is where the whole picture goes, 'source' the part of the picture
     *  that is the whole one (in logical pixels of the picture, empty for all of it, of the size 'imageWidth' x 'imageHeight'),
     *  'amount' the part that is shown, 0 to 1. An origin that does not belong to the method is the first one of the method
     *  (Left, Bottom, BottomLeft, Bottom, Bottom).
     */
    static void AddFilled( CDrawSurface::TCommandVector& commands, const CString& image, Int32 imageWidth, Int32 imageHeight, const CRect& target, const CRect& source,
                           EMethod method, Float32 amount, const CString& origin, bool clockwise, const CColour& tint );

    /** Adds the commands that draw the picture repeated at its own size from the top left of 'target', the last picture of a row or column cut off */
    static void AddTiled( CDrawSurface::TCommandVector& commands, const CString& image, Int32 imageWidth, Int32 imageHeight, const CRect& target, const CRect& source, const CColour& tint );

    /**
     *  The parts of the row at height 'y' (the middle of the row, from the top of the picture) of a pie of the given size that are
     *  filled: pairs of x positions (start, end) in 'spans'. The pie is around the point ('centreX','centreY') in a picture of
     *  'width' x 'height', starts at 'startTurn' (the part of a full turn clockwise from straight up) and covers 'sweepTurn' of a turn.
     */
    static void ComputeRowSpans( Float32 width, Float32 y, Float32 centreX, Float32 centreY, Float32 startTurn, Float32 sweepTurn, GUCEF::vector< Float32 >& spans );

    private:

    CImageFill( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIMAGEFILL_H ? */
