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

#ifndef GUCEF_VECTORGFX_PATHBUILDERS_H
#define GUCEF_VECTORGFX_PATHBUILDERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Builders of common shapes: each adds one closed contour to a path. Contours run in the direction of increasing angle (clockwise
 *  on a screen with y down), so two shapes added to one path with the non-zero fill rule add up, and a shape added with its points
 *  reversed (AddPolygon with reversed order) cuts a hole in it.
 */

/** A rectangle with its top left corner at ( x, y ) */
GUCEF_VECTORGFX_PUBLIC_CPP void
AddRectangle( CShapePath& path, Float64 x, Float64 y, Float64 width, Float64 height );

/** A rectangle with elliptic corners; the radii are limited to half the width and height */
GUCEF_VECTORGFX_PUBLIC_CPP void
AddRoundedRectangle( CShapePath& path, Float64 x, Float64 y, Float64 width, Float64 height, Float64 radiusX, Float64 radiusY );

/** An ellipse around a centre, as four cubic curves (the error of the shape is about 0.03 percent of the radius) */
GUCEF_VECTORGFX_PUBLIC_CPP void
AddEllipse( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radiusX, Float64 radiusY );

GUCEF_VECTORGFX_PUBLIC_CPP void
AddCircle( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radius );

/** A polygon or, with 'close' false, an open polyline through the given points ( x and y pairs, 'pointCount' of them ) */
GUCEF_VECTORGFX_PUBLIC_CPP void
AddPolygon( CShapePath& path, const Float64* points, UInt32 pointCount, bool close = true );

/** A regular polygon with its first point at the angle 'rotationRadians' from the x axis */
GUCEF_VECTORGFX_PUBLIC_CPP void
AddRegularPolygon( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radius, UInt32 sides, Float64 rotationRadians = 0.0 );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_PATHBUILDERS_H ? */
