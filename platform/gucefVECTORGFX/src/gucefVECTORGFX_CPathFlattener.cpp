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

#include "gucefVECTORGFX_CPathFlattener.h"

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

inline UInt32
SegmentsFor( Float64 value )
{
    if ( !( value > 1.0 ) )
        return 1;
    const Float64 limit = (Float64) CPathFlattener::MaxSegmentsPerCurve();
    return value >= limit ? CPathFlattener::MaxSegmentsPerCurve() : (UInt32) ceil( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CPathFlattener::CountQuadSegments( const Float64* p, Float64 tolerance )
{GUCEF_TRACE;

    // p0 p1 p2: n = sqrt( d ( d - 1 ) / ( 8 tolerance ) * |p0 - 2 p1 + p2| ) with d = 2
    const Float64 ddx = p[ 0 ] - 2.0 * p[ 2 ] + p[ 4 ];
    const Float64 ddy = p[ 1 ] - 2.0 * p[ 3 ] + p[ 5 ];
    const Float64 dd = sqrt( ddx * ddx + ddy * ddy );
    return SegmentsFor( sqrt( 0.25 * dd / tolerance ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CPathFlattener::CountCubicSegments( const Float64* p, Float64 tolerance )
{GUCEF_TRACE;

    // d = 3: n = sqrt( 6 / ( 8 tolerance ) * max( |p0 - 2 p1 + p2|, |p1 - 2 p2 + p3| ) )
    const Float64 ax = p[ 0 ] - 2.0 * p[ 2 ] + p[ 4 ], ay = p[ 1 ] - 2.0 * p[ 3 ] + p[ 5 ];
    const Float64 bx = p[ 2 ] - 2.0 * p[ 4 ] + p[ 6 ], by = p[ 3 ] - 2.0 * p[ 5 ] + p[ 7 ];
    const Float64 da = sqrt( ax * ax + ay * ay ), db = sqrt( bx * bx + by * by );
    const Float64 dd = da > db ? da : db;
    return SegmentsFor( sqrt( 0.75 * dd / tolerance ) );
}

/*-------------------------------------------------------------------------*/

void
CPathFlattener::Flatten( const CShapePath& path, const CAffine2D& transform, Float64 tolerance, CFlattenedPath& result )
{GUCEF_TRACE;

    result.Clear();
    if ( !( tolerance > 0.0 ) )
        tolerance = FillTolerance();
    const UInt8* commands = path.GetCommandData();
    const Float64* points = path.GetPointData();
    const UInt32 count = path.GetCommandCount();
    Float64 cx = 0.0, cy = 0.0;     // the current point, transformed
    bool open = false;
    for ( UInt32 i=0; i<count; ++i )
    {
        switch ( commands[ i ] )
        {
            case PATHCOMMAND_MOVE_TO :
            {
                if ( open )
                    result.EndContour( false );
                transform.Apply( points[ 0 ], points[ 1 ], cx, cy );
                points += 2;
                result.BeginContour();
                result.AddPoint( cx, cy );
                open = true;
                break;
            }
            case PATHCOMMAND_LINE_TO :
            {
                transform.Apply( points[ 0 ], points[ 1 ], cx, cy );
                points += 2;
                result.AddPoint( cx, cy );
                break;
            }
            case PATHCOMMAND_QUAD_TO :
            {
                Float64 q[ 6 ] = { cx, cy, 0.0, 0.0, 0.0, 0.0 };
                transform.Apply( points[ 0 ], points[ 1 ], q[ 2 ], q[ 3 ] );
                transform.Apply( points[ 2 ], points[ 3 ], q[ 4 ], q[ 5 ] );
                points += 4;
                const UInt32 n = CountQuadSegments( q, tolerance );
                for ( UInt32 s=1; s<n; ++s )
                {
                    const Float64 t = (Float64) s / (Float64) n, u = 1.0 - t;
                    result.AddPoint( u * u * q[ 0 ] + 2.0 * u * t * q[ 2 ] + t * t * q[ 4 ], u * u * q[ 1 ] + 2.0 * u * t * q[ 3 ] + t * t * q[ 5 ] );
                }
                cx = q[ 4 ]; cy = q[ 5 ];
                result.AddPoint( cx, cy );
                break;
            }
            case PATHCOMMAND_CUBIC_TO :
            {
                Float64 q[ 8 ] = { cx, cy, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
                transform.Apply( points[ 0 ], points[ 1 ], q[ 2 ], q[ 3 ] );
                transform.Apply( points[ 2 ], points[ 3 ], q[ 4 ], q[ 5 ] );
                transform.Apply( points[ 4 ], points[ 5 ], q[ 6 ], q[ 7 ] );
                points += 6;
                const UInt32 n = CountCubicSegments( q, tolerance );
                for ( UInt32 s=1; s<n; ++s )
                {
                    const Float64 t = (Float64) s / (Float64) n, u = 1.0 - t;
                    const Float64 w0 = u * u * u, w1 = 3.0 * u * u * t, w2 = 3.0 * u * t * t, w3 = t * t * t;
                    result.AddPoint( w0 * q[ 0 ] + w1 * q[ 2 ] + w2 * q[ 4 ] + w3 * q[ 6 ], w0 * q[ 1 ] + w1 * q[ 3 ] + w2 * q[ 5 ] + w3 * q[ 7 ] );
                }
                cx = q[ 6 ]; cy = q[ 7 ];
                result.AddPoint( cx, cy );
                break;
            }
            case PATHCOMMAND_CLOSE :
            {
                if ( open )
                    result.EndContour( true );
                open = false;
                break;
            }
            default :
            {
                break;
            }
        }
    }
    if ( open )
        result.EndContour( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
