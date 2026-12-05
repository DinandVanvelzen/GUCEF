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
#include "TestStroker.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The summed alpha of the stroke of the polyline as drawn on a 64 x 64 target: its area in pixels */
double
StrokeArea( const double* xy, UInt32 count, bool closed, const CStrokeStyle& style, IMAGE::TPixelMapPtr* targetOut = GUCEF_NULL )
{
    CFlattenedPath line, outline;
    line.BeginContour();
    for ( UInt32 i=0; i<count; ++i )
        line.AddPoint( xy[ i * 2 ], xy[ i * 2 + 1 ] );
    line.EndContour( closed );
    CPathStroker::Stroke( line, style, 0.05, outline );
    IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 64, 64 );
    CPathRenderer renderer;
    renderer.FillFlattened( *target, 0, 0, outline, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 255, 255, 255, 255 ) ) );
    if ( GUCEF_NULL != targetOut )
        *targetOut = target;
    return TestPixels::SumOfChannel( *target, 3 );
}

CStrokeStyle
Style( Float64 width, TJoinStyle join, TCapStyle cap, Float64 miterLimit = 4.0 )
{
    CStrokeStyle style;
    style.SetWidth( width );
    style.SetJoin( join );
    style.SetCap( cap );
    style.SetMiterLimit( miterLimit );
    return style;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStrokerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Stroker" );

    GUCEF_TESTFW_TESTCASE( "Stroker: a straight line, with each of the caps" )
    try
    {
        const double line[ 4 ] = { 10.0, 32.0, 50.0, 32.0 };
        const double pi = 3.14159265358979;
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, Style( 6.0, JOIN_MITER, CAP_BUTT ) ) - 240.0 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, Style( 6.0, JOIN_MITER, CAP_SQUARE ) ) - 276.0 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, Style( 6.0, JOIN_MITER, CAP_ROUND ) ) - ( 240.0 + pi * 9.0 ) ) < 1.0 );
        // the same line the other way round is the same stroke
        const double back[ 4 ] = { 50.0, 32.0, 10.0, 32.0 };
        ASSERT_TRUE( fabs( StrokeArea( back, 2, false, Style( 6.0, JOIN_MITER, CAP_BUTT ) ) - 240.0 ) < 1.0 );
        // nothing without a width
        ASSERT_TRUE( 0.0 == StrokeArea( line, 2, false, Style( 0.0, JOIN_MITER, CAP_ROUND ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stroker: the joins of a right angle" )
    try
    {
        const double corner[ 6 ] = { 10.0, 10.0, 40.0, 10.0, 40.0, 40.0 };
        const double pi = 3.14159265358979;
        // two bars of 30 x 6 that share a 3 x 3 square: 351; the join adds to it on the outside of the corner
        ASSERT_TRUE( fabs( StrokeArea( corner, 3, false, Style( 6.0, JOIN_MITER, CAP_BUTT ) ) - 360.0 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( corner, 3, false, Style( 6.0, JOIN_BEVEL, CAP_BUTT ) ) - 355.5 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( corner, 3, false, Style( 6.0, JOIN_ROUND, CAP_BUTT ) ) - ( 351.0 + pi * 9.0 / 4.0 ) ) < 1.0 );
        // a miter that is longer than the limit allows is a bevel: the right angle has a ratio of 1.41
        ASSERT_TRUE( fabs( StrokeArea( corner, 3, false, Style( 6.0, JOIN_MITER, CAP_BUTT, 1.2 ) ) - 355.5 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( corner, 3, false, Style( 6.0, JOIN_MITER, CAP_BUTT, 1.5 ) ) - 360.0 ) < 1.0 );
        // the corner turning the other way
        const double other[ 6 ] = { 10.0, 40.0, 40.0, 40.0, 40.0, 10.0 };
        ASSERT_TRUE( fabs( StrokeArea( other, 3, false, Style( 6.0, JOIN_MITER, CAP_BUTT ) ) - 360.0 ) < 1.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stroker: a closed outline has the join at every corner, in either direction" )
    try
    {
        const double square[ 8 ] = { 20.0, 20.0, 40.0, 20.0, 40.0, 40.0, 20.0, 40.0 };
        const double reversed[ 8 ] = { 20.0, 20.0, 20.0, 40.0, 40.0, 40.0, 40.0, 20.0 };
        // outside 24 x 24, inside 16 x 16
        ASSERT_TRUE( fabs( StrokeArea( square, 4, true, Style( 4.0, JOIN_MITER, CAP_BUTT ) ) - 320.0 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( reversed, 4, true, Style( 4.0, JOIN_MITER, CAP_BUTT ) ) - 320.0 ) < 1.0 );
        // the hole in the middle stays empty
        IMAGE::TPixelMapPtr target;
        StrokeArea( square, 4, true, Style( 4.0, JOIN_MITER, CAP_BUTT ), &target );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *target, 30, 30 )[ 3 ] && 255 == TestPixels::TexelAt( *target, 30, 20 )[ 3 ] && 255 == TestPixels::TexelAt( *target, 21, 30 )[ 3 ] );
        // round joins take the outside corners off the square: four quarter circles instead of the square corners
        const double pi = 3.14159265358979;
        ASSERT_TRUE( fabs( StrokeArea( square, 4, true, Style( 4.0, JOIN_ROUND, CAP_BUTT ) ) - ( 320.0 - 4.0 * ( 4.0 - pi ) ) ) < 1.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stroker: dashes follow the pattern by length, with an offset" )
    try
    {
        const double line[ 4 ] = { 10.0, 32.0, 50.0, 32.0 };
        const double pattern[ 2 ] = { 5.0, 5.0 };
        CStrokeStyle dashed = Style( 4.0, JOIN_MITER, CAP_BUTT );
        dashed.SetDashes( pattern, 2 );
        IMAGE::TPixelMapPtr target;
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, dashed, &target ) - 80.0 ) < 1.0 );
        // dash from 10 to 15, gap 15 to 20
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *target, 12, 32 )[ 3 ] && 0 == TestPixels::TexelAt( *target, 17, 32 )[ 3 ] && 255 == TestPixels::TexelAt( *target, 22, 32 )[ 3 ] );
        // offset by 5: the line starts in the gap
        dashed.SetDashes( pattern, 2, 5.0 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, dashed, &target ) - 80.0 ) < 1.0 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *target, 12, 32 )[ 3 ] && 255 == TestPixels::TexelAt( *target, 17, 32 )[ 3 ] );
        // offset by 2.5: the first dash is cut short
        dashed.SetDashes( pattern, 2, 2.5 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, dashed ) - 80.0 ) < 1.0 );
        // an odd number of values is repeated: a dash and a gap of 4
        const double odd[ 1 ] = { 4.0 };
        dashed.SetDashes( odd, 1 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, dashed ) - 80.0 ) < 1.0 );
        // round caps make the dashes longer by the width each
        const double pi = 3.14159265358979;
        CStrokeStyle dots = Style( 4.0, JOIN_ROUND, CAP_ROUND );
        const double spaced[ 2 ] = { 0.0, 10.0 };
        dots.SetDashes( spaced, 2 );
        ASSERT_TRUE( fabs( StrokeArea( line, 2, false, dots ) - 4.0 * ( pi * 4.0 ) ) < 2.0 );
        // dashes around the corners of a closed outline
        const double square[ 8 ] = { 20.0, 20.0, 40.0, 20.0, 40.0, 40.0, 20.0, 40.0 };
        const double fine[ 2 ] = { 4.0, 4.0 };
        CStrokeStyle outline = Style( 2.0, JOIN_MITER, CAP_BUTT );
        outline.SetDashes( fine, 2 );
        ASSERT_TRUE( fabs( StrokeArea( square, 4, true, outline ) - 80.0 * 2.0 / 2.0 * 1.0 ) < 8.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stroker: a dot, and a stroke that doubles back" )
    try
    {
        const double pi = 3.14159265358979;
        const double dot[ 4 ] = { 30.0, 30.0, 30.0, 30.0 };
        ASSERT_TRUE( fabs( StrokeArea( dot, 2, false, Style( 10.0, JOIN_MITER, CAP_ROUND ) ) - pi * 25.0 ) < 1.0 );
        ASSERT_TRUE( fabs( StrokeArea( dot, 2, false, Style( 10.0, JOIN_MITER, CAP_SQUARE ) ) - 100.0 ) < 1.0 );
        ASSERT_TRUE( 0.0 == StrokeArea( dot, 2, false, Style( 10.0, JOIN_MITER, CAP_BUTT ) ) );
        // a repeated point carries no direction and changes nothing
        const double repeated[ 8 ] = { 10.0, 32.0, 10.0, 32.0, 50.0, 32.0, 50.0, 32.0 };
        ASSERT_TRUE( fabs( StrokeArea( repeated, 4, false, Style( 6.0, JOIN_MITER, CAP_BUTT ) ) - 240.0 ) < 1.0 );
        // straight back over the same line adds nothing: the union is the bar
        const double there[ 6 ] = { 10.0, 32.0, 50.0, 32.0, 10.0, 32.0 };
        ASSERT_TRUE( fabs( StrokeArea( there, 3, false, Style( 6.0, JOIN_BEVEL, CAP_BUTT ) ) - 240.0 ) < 1.0 );
        // a gentle curve flattened finely has the area of the arc: length times width
        double arc[ 2 * 200 ];
        for ( UInt32 i=0; i<200; ++i )
        {
            arc[ i * 2 ] = 32.0 + 20.0 * cos( pi * (double) i / 199.0 );
            arc[ i * 2 + 1 ] = 40.0 - 20.0 * sin( pi * (double) i / 199.0 );
        }
        ASSERT_TRUE( fabs( StrokeArea( arc, 200, false, Style( 4.0, JOIN_ROUND, CAP_BUTT ) ) - pi * 20.0 * 4.0 ) < 3.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stroker: a pen of varying width" )
    try
    {
        const double pi = 3.14159265358979;
        const double points[ 4 ] = { 10.0, 32.0, 50.0, 32.0 };
        const double widths[ 2 ] = { 4.0, 8.0 };
        CFlattenedPath outline;
        CPathStroker::StrokeVariableWidth( points, widths, 2, 0.05, outline );
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 64, 64 );
        CPathRenderer renderer;
        renderer.FillFlattened( *target, 0, 0, outline, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 255, 255, 255, 255 ) ) );
        // a trapezoid of mean width 6 and a round end of each width
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *target, 3 ) - ( 240.0 + pi * 4.0 / 2.0 + pi * 16.0 / 2.0 ) ) < 3.0 );
        // thin at the start and thick at the end
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *target, 12, 27 )[ 3 ] && 255 == TestPixels::TexelAt( *target, 12, 32 )[ 3 ] );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *target, 48, 29 )[ 3 ] );
        // no points or no widths: nothing
        CPathStroker::StrokeVariableWidth( GUCEF_NULL, widths, 2, 0.05, outline );
        ASSERT_TRUE( 0 == outline.GetContourCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
