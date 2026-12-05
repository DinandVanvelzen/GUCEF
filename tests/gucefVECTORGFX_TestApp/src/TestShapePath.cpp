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
#include "TestShapePath.h"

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

bool
Near( double a, double b, double tolerance )
{
    return fabs( a - b ) <= tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformShapePathTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.ShapePath" );

    GUCEF_TESTFW_TESTCASE( "ShapePath: commands, implicit contours and Close" )
    try
    {
        CShapePath path;
        ASSERT_TRUE( path.IsEmpty() );
        Float64 x, y;
        ASSERT_FALSE( path.GetCurrentPoint( x, y ) );
        // a segment without a current point starts a contour at the origin
        path.LineTo( 4.0, 0.0 );
        ASSERT_TRUE( 2 == path.GetCommandCount() && PATHCOMMAND_MOVE_TO == path.GetCommand( 0 ) && PATHCOMMAND_LINE_TO == path.GetCommand( 1 ) );
        path.LineTo( 4.0, 3.0 );
        path.Close();
        ASSERT_TRUE( path.GetCurrentPoint( x, y ) && 0.0 == x && 0.0 == y );
        // after Close a new segment starts a new contour at the start of the closed one
        path.LineTo( 1.0, 1.0 );
        ASSERT_TRUE( PATHCOMMAND_CLOSE == path.GetCommand( 3 ) && PATHCOMMAND_MOVE_TO == path.GetCommand( 4 ) && PATHCOMMAND_LINE_TO == path.GetCommand( 5 ) );
        ASSERT_TRUE( 6 == path.GetCommandCount() && 5 == path.GetPointCount() );
        // a move after a move replaces it, a Close with no open contour is nothing
        path.MoveTo( 7.0, 7.0 );
        path.MoveTo( 8.0, 8.0 );
        ASSERT_TRUE( 7 == path.GetCommandCount() );
        path.Close();
        path.Close();
        ASSERT_TRUE( 8 == path.GetCommandCount() );
        path.Clear();
        ASSERT_TRUE( path.IsEmpty() && 0 == path.GetPointCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShapePath: the bounds are those of the curve, not of its control polygon" )
    try
    {
        Float64 x0, y0, x1, y1;
        CShapePath empty;
        ASSERT_FALSE( empty.GetBounds( x0, y0, x1, y1 ) );

        CShapePath quad;
        quad.MoveTo( 0.0, 0.0 );
        quad.QuadTo( 1.0, 2.0, 2.0, 0.0 );
        ASSERT_TRUE( quad.GetBounds( x0, y0, x1, y1 ) );
        ASSERT_TRUE( Near( x0, 0.0, 1e-12 ) && Near( x1, 2.0, 1e-12 ) && Near( y0, 0.0, 1e-12 ) && Near( y1, 1.0, 1e-12 ) );   // the control point is at 2, the curve reaches 1

        CShapePath cubic;
        cubic.MoveTo( 0.0, 0.0 );
        cubic.CubicTo( 0.0, 2.0, 3.0, 2.0, 3.0, 0.0 );
        ASSERT_TRUE( cubic.GetBounds( x0, y0, x1, y1 ) );
        ASSERT_TRUE( Near( x0, 0.0, 1e-12 ) && Near( x1, 3.0, 1e-12 ) && Near( y1, 1.5, 1e-12 ) );

        // against a dense sampling of a lopsided cubic
        CShapePath odd;
        odd.MoveTo( 1.0, 5.0 );
        odd.CubicTo( 9.0, -4.0, -6.0, 8.0, 4.0, 1.0 );
        ASSERT_TRUE( odd.GetBounds( x0, y0, x1, y1 ) );
        double sx0 = 1e300, sy0 = 1e300, sx1 = -1e300, sy1 = -1e300;
        const Float64 px[ 4 ] = { 1.0, 9.0, -6.0, 4.0 }, py[ 4 ] = { 5.0, -4.0, 8.0, 1.0 };
        for ( int i=0; i<=10000; ++i )
        {
            const double t = i / 10000.0, u = 1.0 - t;
            const double x = u * u * u * px[ 0 ] + 3 * u * u * t * px[ 1 ] + 3 * u * t * t * px[ 2 ] + t * t * t * px[ 3 ];
            const double y = u * u * u * py[ 0 ] + 3 * u * u * t * py[ 1 ] + 3 * u * t * t * py[ 2 ] + t * t * t * py[ 3 ];
            if ( x < sx0 ) sx0 = x;
            if ( x > sx1 ) sx1 = x;
            if ( y < sy0 ) sy0 = y;
            if ( y > sy1 ) sy1 = y;
        }
        ASSERT_TRUE( Near( x0, sx0, 1e-3 ) && Near( x1, sx1, 1e-3 ) && Near( y0, sy0, 1e-3 ) && Near( y1, sy1, 1e-3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShapePath: arcs become cubic curves on the ellipse, and degenerate arcs are handled" )
    try
    {
        // a quarter circle from ( 10, 0 ) to ( 0, 10 ) around the origin, increasing angle
        CShapePath quarter;
        quarter.MoveTo( 10.0, 0.0 );
        quarter.ArcTo( 10.0, 10.0, 0.0, false, true, 0.0, 10.0 );
        ASSERT_TRUE( 2 == quarter.GetCommandCount() && PATHCOMMAND_CUBIC_TO == quarter.GetCommand( 1 ) );
        CFlattenedPath flat;
        CPathFlattener::Flatten( quarter, CAffine2D(), 0.01, flat );
        for ( UInt32 i=0; i<flat.GetPointCount(); ++i )
        {
            const double x = flat.GetPoints()[ i * 2 ], y = flat.GetPoints()[ i * 2 + 1 ];
            ASSERT_TRUE( Near( sqrt( x * x + y * y ), 10.0, 0.02 ) && x >= -1e-9 && y >= -1e-9 );
        }
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( quarter.GetBounds( x0, y0, x1, y1 ) && Near( x0, 0.0, 0.01 ) && Near( x1, 10.0, 1e-9 ) && Near( y1, 10.0, 1e-9 ) );

        // the other sweep goes the long way round the other side: the same end points, a centre at ( 10, 10 )
        CShapePath other;
        other.MoveTo( 10.0, 0.0 );
        other.ArcTo( 10.0, 10.0, 0.0, false, false, 0.0, 10.0 );
        CPathFlattener::Flatten( other, CAffine2D(), 0.01, flat );
        for ( UInt32 i=0; i<flat.GetPointCount(); ++i )
        {
            const double x = flat.GetPoints()[ i * 2 ] - 10.0, y = flat.GetPoints()[ i * 2 + 1 ] - 10.0;
            ASSERT_TRUE( Near( sqrt( x * x + y * y ), 10.0, 0.02 ) );
        }

        // a half circle with a radius that is too small is scaled up until it fits
        CShapePath scaled;
        scaled.MoveTo( 0.0, 0.0 );
        scaled.ArcTo( 1.0, 1.0, 0.0, false, true, 10.0, 0.0 );
        ASSERT_TRUE( scaled.GetBounds( x0, y0, x1, y1 ) && Near( fabs( y0 ) > fabs( y1 ) ? y0 : y1, y0 < 0 ? -5.0 : 5.0, 0.01 ) );

        // a full circle from two arcs
        CShapePath circle;
        circle.MoveTo( 5.0, 0.0 );
        circle.ArcTo( 5.0, 5.0, 0.0, false, true, -5.0, 0.0 );
        circle.ArcTo( 5.0, 5.0, 0.0, false, true, 5.0, 0.0 );
        ASSERT_TRUE( 5 == circle.GetCommandCount() && circle.GetBounds( x0, y0, x1, y1 ) );
        ASSERT_TRUE( Near( x0, -5.0, 1e-6 ) && Near( x1, 5.0, 1e-6 ) && Near( y0, -5.0, 1e-6 ) && Near( y1, 5.0, 1e-6 ) );

        // a rotated ellipse: rx 10, ry 5, turned 90 degrees: the long axis is vertical
        CShapePath rotated;
        rotated.MoveTo( 0.0, 10.0 );
        rotated.ArcTo( 10.0, 5.0, 90.0, false, true, 0.0, -10.0 );
        ASSERT_TRUE( rotated.GetBounds( x0, y0, x1, y1 ) && Near( y0, -10.0, 1e-6 ) && Near( y1, 10.0, 1e-6 ) && Near( fabs( x0 ) > fabs( x1 ) ? x0 : x1, x0 < -1.0 ? -5.0 : 5.0, 0.01 ) );

        // a radius of 0 is a line, the same point is nothing
        CShapePath line;
        line.MoveTo( 1.0, 1.0 );
        line.ArcTo( 0.0, 5.0, 0.0, false, true, 4.0, 5.0 );
        ASSERT_TRUE( 2 == line.GetCommandCount() && PATHCOMMAND_LINE_TO == line.GetCommand( 1 ) );
        line.ArcTo( 3.0, 3.0, 0.0, false, true, 4.0, 5.0 );
        ASSERT_TRUE( 2 == line.GetCommandCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShapePath: the builders make closed contours with the expected bounds" )
    try
    {
        Float64 x0, y0, x1, y1;
        CShapePath rectangle;
        AddRectangle( rectangle, 2.0, 3.0, 10.0, 4.0 );
        ASSERT_TRUE( rectangle.GetBounds( x0, y0, x1, y1 ) && 2.0 == x0 && 3.0 == y0 && 12.0 == x1 && 7.0 == y1 );
        ASSERT_TRUE( PATHCOMMAND_CLOSE == rectangle.GetCommand( rectangle.GetCommandCount() - 1 ) );

        CShapePath rounded;
        AddRoundedRectangle( rounded, 0.0, 0.0, 20.0, 10.0, 4.0, 4.0 );
        ASSERT_TRUE( rounded.GetBounds( x0, y0, x1, y1 ) && Near( x0, 0.0, 1e-9 ) && Near( y0, 0.0, 1e-9 ) && Near( x1, 20.0, 1e-9 ) && Near( y1, 10.0, 1e-9 ) );
        // radii that are too large are limited: a stadium
        CShapePath stadium;
        AddRoundedRectangle( stadium, 0.0, 0.0, 20.0, 10.0, 100.0, 100.0 );
        ASSERT_TRUE( stadium.GetBounds( x0, y0, x1, y1 ) && Near( x1, 20.0, 1e-9 ) && Near( y1, 10.0, 1e-9 ) );
        // no radius: a plain rectangle
        CShapePath plain;
        AddRoundedRectangle( plain, 0.0, 0.0, 20.0, 10.0, 0.0, 3.0 );
        ASSERT_TRUE( 5 == plain.GetCommandCount() );

        CShapePath ellipse;
        AddEllipse( ellipse, 10.0, 20.0, 6.0, 3.0 );
        ASSERT_TRUE( ellipse.GetBounds( x0, y0, x1, y1 ) && Near( x0, 4.0, 1e-9 ) && Near( x1, 16.0, 1e-9 ) && Near( y0, 17.0, 1e-9 ) && Near( y1, 23.0, 1e-9 ) );

        const Float64 triangle[ 6 ] = { 0.0, 0.0, 6.0, 0.0, 3.0, 5.0 };
        CShapePath polygon;
        AddPolygon( polygon, triangle, 3 );
        ASSERT_TRUE( 4 == polygon.GetCommandCount() && PATHCOMMAND_CLOSE == polygon.GetCommand( 3 ) );
        CShapePath polyline;
        AddPolygon( polyline, triangle, 3, false );
        ASSERT_TRUE( 3 == polyline.GetCommandCount() );
        CShapePath none;
        AddPolygon( none, GUCEF_NULL, 3 );
        AddRegularPolygon( none, 0.0, 0.0, 5.0, 2 );
        ASSERT_TRUE( none.IsEmpty() );
        CShapePath hexagon;
        AddRegularPolygon( hexagon, 0.0, 0.0, 5.0, 6 );
        ASSERT_TRUE( 7 == hexagon.GetCommandCount() && hexagon.GetBounds( x0, y0, x1, y1 ) && Near( x1, 5.0, 1e-9 ) && Near( x0, -5.0, 1e-9 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ShapePath: transforms, Append and the affine transform" )
    try
    {
        CAffine2D t = CAffine2D::Translation( 10.0, 20.0 ).Multiply( CAffine2D::Scaling( 2.0, 3.0 ) );
        Float64 x, y;
        t.Apply( 1.0, 1.0, x, y );
        ASSERT_TRUE( Near( x, 12.0, 1e-12 ) && Near( y, 23.0, 1e-12 ) );       // scaled first, then moved
        t.ApplyVector( 1.0, 1.0, x, y );
        ASSERT_TRUE( Near( x, 2.0, 1e-12 ) && Near( y, 3.0, 1e-12 ) );
        CAffine2D inverse;
        ASSERT_TRUE( t.Invert( inverse ) );
        const CAffine2D identity = t.Multiply( inverse );
        ASSERT_TRUE( Near( identity.a, 1.0, 1e-12 ) && Near( identity.d, 1.0, 1e-12 ) && Near( identity.e, 0.0, 1e-12 ) && Near( identity.f, 0.0, 1e-12 ) && Near( identity.b, 0.0, 1e-12 ) );
        ASSERT_FALSE( CAffine2D::Scaling( 0.0, 1.0 ).Invert( inverse ) && !inverse.IsIdentity() );
        ASSERT_TRUE( CAffine2D().IsIdentity() && !t.IsIdentity() );
        // a quarter turn takes the x axis to the y axis (y down: clockwise)
        CAffine2D::Rotation( 1.5707963267948966 ).Apply( 1.0, 0.0, x, y );
        ASSERT_TRUE( Near( x, 0.0, 1e-12 ) && Near( y, 1.0, 1e-12 ) );

        CShapePath path;
        AddRectangle( path, 0.0, 0.0, 2.0, 2.0 );
        path.Transform( CAffine2D::Translation( 5.0, 6.0 ) );
        Float64 x0, y0, x1, y1;
        ASSERT_TRUE( path.GetBounds( x0, y0, x1, y1 ) && 5.0 == x0 && 6.0 == y0 && 7.0 == x1 && 8.0 == y1 );
        CShapePath other;
        AddCircle( other, 0.0, 0.0, 1.0 );
        const UInt32 before = path.GetCommandCount();
        path.Append( other );
        ASSERT_TRUE( path.GetCommandCount() == before + other.GetCommandCount() && path.GetBounds( x0, y0, x1, y1 ) && -1.0 == x0 );
        CShapePath copy( path );
        ASSERT_TRUE( copy.GetCommandCount() == path.GetCommandCount() && copy.GetPointCount() == path.GetPointCount() );
        copy.Clear();
        ASSERT_TRUE( path.GetCommandCount() == before + other.GetCommandCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
