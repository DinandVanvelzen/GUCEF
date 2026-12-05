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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefVECTORGFX_PathBuilders.h"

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

namespace {

/** The distance of the control points of a cubic quarter ellipse from its end points, as a part of the radius */
const Float64 QuarterKappa = 0.5522847498307936;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
AddRectangle( CShapePath& path, Float64 x, Float64 y, Float64 width, Float64 height )
{GUCEF_TRACE;

    path.MoveTo( x, y );
    path.LineTo( x + width, y );
    path.LineTo( x + width, y + height );
    path.LineTo( x, y + height );
    path.Close();
}

/*-------------------------------------------------------------------------*/

void
AddRoundedRectangle( CShapePath& path, Float64 x, Float64 y, Float64 width, Float64 height, Float64 radiusX, Float64 radiusY )
{GUCEF_TRACE;

    Float64 rx = fabs( radiusX ), ry = fabs( radiusY );
    if ( rx > width / 2.0 ) rx = width / 2.0;
    if ( ry > height / 2.0 ) ry = height / 2.0;
    if ( rx <= 0.0 || ry <= 0.0 )
    {
        AddRectangle( path, x, y, width, height );
        return;
    }
    const Float64 kx = rx * QuarterKappa, ky = ry * QuarterKappa;
    const Float64 right = x + width, bottom = y + height;
    path.MoveTo( x + rx, y );
    path.LineTo( right - rx, y );
    path.CubicTo( right - rx + kx, y, right, y + ry - ky, right, y + ry );
    path.LineTo( right, bottom - ry );
    path.CubicTo( right, bottom - ry + ky, right - rx + kx, bottom, right - rx, bottom );
    path.LineTo( x + rx, bottom );
    path.CubicTo( x + rx - kx, bottom, x, bottom - ry + ky, x, bottom - ry );
    path.LineTo( x, y + ry );
    path.CubicTo( x, y + ry - ky, x + rx - kx, y, x + rx, y );
    path.Close();
}

/*-------------------------------------------------------------------------*/

void
AddEllipse( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radiusX, Float64 radiusY )
{GUCEF_TRACE;

    const Float64 rx = fabs( radiusX ), ry = fabs( radiusY );
    const Float64 kx = rx * QuarterKappa, ky = ry * QuarterKappa;
    path.MoveTo( centreX + rx, centreY );
    path.CubicTo( centreX + rx, centreY + ky, centreX + kx, centreY + ry, centreX, centreY + ry );
    path.CubicTo( centreX - kx, centreY + ry, centreX - rx, centreY + ky, centreX - rx, centreY );
    path.CubicTo( centreX - rx, centreY - ky, centreX - kx, centreY - ry, centreX, centreY - ry );
    path.CubicTo( centreX + kx, centreY - ry, centreX + rx, centreY - ky, centreX + rx, centreY );
    path.Close();
}

/*-------------------------------------------------------------------------*/

void
AddCircle( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radius )
{GUCEF_TRACE;

    AddEllipse( path, centreX, centreY, radius, radius );
}

/*-------------------------------------------------------------------------*/

void
AddPolygon( CShapePath& path, const Float64* points, UInt32 pointCount, bool close )
{GUCEF_TRACE;

    if ( GUCEF_NULL == points || 0 == pointCount )
        return;
    path.MoveTo( points[ 0 ], points[ 1 ] );
    for ( UInt32 i=1; i<pointCount; ++i )
        path.LineTo( points[ i * 2 ], points[ i * 2 + 1 ] );
    if ( close )
        path.Close();
}

/*-------------------------------------------------------------------------*/

void
AddRegularPolygon( CShapePath& path, Float64 centreX, Float64 centreY, Float64 radius, UInt32 sides, Float64 rotationRadians )
{GUCEF_TRACE;

    if ( sides < 3 )
        return;
    const Float64 step = 6.283185307179586 / (Float64) sides;
    for ( UInt32 i=0; i<sides; ++i )
    {
        const Float64 angle = rotationRadians + step * (Float64) i;
        const Float64 px = centreX + radius * cos( angle ), py = centreY + radius * sin( angle );
        if ( 0 == i )
            path.MoveTo( px, py );
        else
            path.LineTo( px, py );
    }
    path.Close();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
