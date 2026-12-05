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

#ifndef GUCEF_VECTORGFX_CPATHSTROKER_H
#define GUCEF_VECTORGFX_CPATHSTROKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

#ifndef GUCEF_VECTORGFX_CSTROKESTYLE_H
#include "gucefVECTORGFX_CStrokeStyle.h"
#define GUCEF_VECTORGFX_CSTROKESTYLE_H
#endif /* GUCEF_VECTORGFX_CSTROKESTYLE_H ? */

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
 *  Makes the outline of a stroke. The result is a set of closed pieces (every segment, join and cap is one convex piece, all in
 *  the same direction) whose union is the stroke: fill it with the non-zero rule. Nothing is merged, so the cost is linear in the
 *  number of segments and the pieces overlap where the stroke does.
 *
 *  - The path is flattened already, and in the units that the width is given in (device pixels when the stroke is drawn).
 *  - Joins and caps: see CStrokeStyle. A join is only added where its corner would show (a bend that opens a gap of more than a
 *    twentieth of a pixel), so the many tiny bends of a flattened curve add nothing.
 *  - Closed contours have joins all round and no caps. A contour of one point (or of several equal points) is a dot with a round
 *    or square cap and nothing with a butt cap.
 *  - Dashes split every contour into open pieces first, each with its own caps.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CPathStroker
{
    public:

    /** Strokes every contour of 'path'; 'result' is emptied first. 'tolerance' is the accuracy of round joins and caps */
    static void Stroke( const CFlattenedPath& path, const CStrokeStyle& style, Float64 tolerance, CFlattenedPath& result );

    /**
     *  The stroke of a pen: a polyline of 'count' points ( x and y pairs ) with a width at every point (interpolated between points),
     *  with round ends and corners. For handwriting and drawing tools, where the width follows the pressure.
     */
    static void StrokeVariableWidth( const Float64* points, const Float64* widths, UInt32 count, Float64 tolerance, CFlattenedPath& result );

    private:

    CPathStroker( void );
    ~CPathStroker();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CPATHSTROKER_H ? */
