/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

#include "TestPixelHelpers.h"
#include "TestFlattening.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** The distance of a point to a polyline (a contour of the flattened path) */
double
DistanceToContour( const CFlattenedPath& flat, UInt32 contour, double x, double y )
{
    const Float64* p = flat.GetPoints() + (size_t) flat.GetContourStart( contour ) * 2;
    const UInt32 count = flat.GetContourPointCount( contour );
    double best = 1e300;
    for ( UInt32 i=0; i+1<count; ++i )
    {
        const double ax = p[ i * 2 ], ay = p[ i * 2 + 1 ], bx = p[ i * 2 + 2 ], by = p[ i * 2 + 3 ];
        const double dx = bx - ax, dy = by - ay;
        const double length2 = dx * dx + dy * dy;
        double t = length2 > 0.0 ? ( ( x - ax ) * dx + ( y - ay ) * dy ) / length2 : 0.0;
        t = t < 0.0 ? 0.0 : ( t > 1.0 ? 1.0 : t );
        const double ex = ax + dx * t - x, ey = ay + dy * t - y;
        const double d = sqrt( ex * ex + ey * ey );
        if ( d < best )
            best = d;
    }
    return best;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFlatteningTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Flattening" );

    GUCEF_TESTFW_TESTCASE( "Flattening: a polyline of a curve stays within the tolerance of the curve, for random cubics and quadratics" )
    try
    {
        TestPixels::CRandom random( 12345 );
        CFlattenedPath flat;
        const double tolerances[ 3 ] = { 0.5, 0.1, 0.02 };
        for ( int round=0; round<150; ++round )
        {
            const double tolerance = tolerances[ round % 3 ];
            double q[ 8 ];
            for ( int i=0; i<8; ++i )
                q[ i ] = random.Range( -80.0, 80.0 );
            const bool cubic = 0 == ( round & 1 );
            CShapePath path;
            path.MoveTo( q[ 0 ], q[ 1 ] );
            if ( cubic )
                path.CubicTo( q[ 2 ], q[ 3 ], q[ 4 ], q[ 5 ], q[ 6 ], q[ 7 ] );
            else
                path.QuadTo( q[ 2 ], q[ 3 ], q[ 4 ], q[ 5 ] );
            CPathFlattener::Flatten( path, CAffine2D(), tolerance, flat );
            ASSERT_TRUE( 1 == flat.GetContourCount() && flat.GetContourPointCount( 0 ) >= 2 );
            double worst = 0.0;
            for ( int i=0; i<=2000; ++i )
            {
                const double t = i / 2000.0, u = 1.0 - t;
                double x, y;
                if ( cubic )
                {
                    x = u * u * u * q[ 0 ] + 3 * u * u * t * q[ 2 ] + 3 * u * t * t * q[ 4 ] + t * t * t * q[ 6 ];
                    y = u * u * u * q[ 1 ] + 3 * u * u * t * q[ 3 ] + 3 * u * t * t * q[ 5 ] + t * t * t * q[ 7 ];
                }
                else
                {
                    x = u * u * q[ 0 ] + 2 * u * t * q[ 2 ] + t * t * q[ 4 ];
                    y = u * u * q[ 1 ] + 2 * u * t * q[ 3 ] + t * t * q[ 5 ];
                }
                const double d = DistanceToContour( flat, 0, x, y );
                if ( d > worst )
                    worst = d;
            }
            ASSERT_TRUE( worst <= tolerance * 1.001 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flattening: finer tolerances give more segments, straight curves one, and the count is capped" )
    try
    {
        const Float64 bend[ 8 ] = { 0.0, 0.0, 0.0, 50.0, 50.0, 50.0, 50.0, 0.0 };
        const UInt32 coarse = CPathFlattener::CountCubicSegments( bend, 1.0 );
        const UInt32 fine = CPathFlattener::CountCubicSegments( bend, 0.01 );
        ASSERT_TRUE( coarse >= 1 && fine > coarse );
        const Float64 straight[ 8 ] = { 0.0, 0.0, 1.0, 1.0, 2.0, 2.0, 3.0, 3.0 };
        ASSERT_TRUE( 1 == CPathFlattener::CountCubicSegments( straight, 0.1 ) );
        const Float64 quadStraight[ 6 ] = { 0.0, 0.0, 1.0, 0.0, 2.0, 0.0 };
        ASSERT_TRUE( 1 == CPathFlattener::CountQuadSegments( quadStraight, 0.1 ) );
        const Float64 huge[ 8 ] = { 0.0, 0.0, 0.0, 1e9, 1e9, 1e9, 1e9, 0.0 };
        ASSERT_TRUE( CPathFlattener::MaxSegmentsPerCurve() == CPathFlattener::CountCubicSegments( huge, 0.1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flattening: contours, closing, transforms and degenerate paths" )
    try
    {
        CShapePath path;
        AddRectangle( path, 0.0, 0.0, 4.0, 2.0 );
        path.MoveTo( 10.0, 10.0 );
        path.LineTo( 12.0, 10.0 );
        path.MoveTo( 20.0, 20.0 );     // a single point: dropped
        CFlattenedPath flat;
        CPathFlattener::Flatten( path, CAffine2D(), 0.1, flat );
        ASSERT_TRUE( 2 == flat.GetContourCount() );
        ASSERT_TRUE( flat.IsContourClosed( 0 ) && !flat.IsContourClosed( 1 ) );
        ASSERT_TRUE( 4 == flat.GetContourPointCount( 0 ) && 2 == flat.GetContourPointCount( 1 ) && 0 == flat.GetContourStart( 0 ) && 4 == flat.GetContourStart( 1 ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( flat.GetBounds( x0, y0, x1, y1 ) && 0.0 == x0 && 0.0 == y0 && 12.0 == x1 && 10.0 == y1 );
        // the transform is applied before flattening: a scale of 10 gives a rectangle of 40 x 20
        CPathFlattener::Flatten( path, CAffine2D::Scaling( 10.0, 10.0 ), 0.1, flat );
        ASSERT_TRUE( flat.GetBounds( x0, y0, x1, y1 ) && 120.0 == x1 && 100.0 == y1 );
        // an empty path, and a tolerance that is not positive falls back to the default
        CShapePath empty;
        CPathFlattener::Flatten( empty, CAffine2D(), 0.1, flat );
        ASSERT_TRUE( 0 == flat.GetContourCount() && !flat.GetBounds( x0, y0, x1, y1 ) );
        CShapePath circle;
        AddCircle( circle, 0.0, 0.0, 50.0 );
        CFlattenedPath a, b;
        CPathFlattener::Flatten( circle, CAffine2D(), 0.0, a );
        CPathFlattener::Flatten( circle, CAffine2D(), CPathFlattener::FillTolerance(), b );
        ASSERT_TRUE( a.GetPointCount() == b.GetPointCount() && a.GetPointCount() > 16 );
        // a circle of radius 100 at the fill tolerance: every point within the cubic approximation and the tolerance of the circle
        CShapePath big;
        AddCircle( big, 0.0, 0.0, 100.0 );
        CPathFlattener::Flatten( big, CAffine2D(), CPathFlattener::FillTolerance(), flat );
        for ( UInt32 i=0; i<flat.GetPointCount(); ++i )
        {
            const double x = flat.GetPoints()[ i * 2 ], y = flat.GetPoints()[ i * 2 + 1 ];
            ASSERT_TRUE( fabs( sqrt( x * x + y * y ) - 100.0 ) < 0.05 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
