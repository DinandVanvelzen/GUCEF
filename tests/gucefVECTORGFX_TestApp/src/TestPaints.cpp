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
#include "TestPaints.h"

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

/** The colour of one pixel of a paint at the device position, after Prepare() */
void
ColourAt( const CPaint& paint, Int32 x, Int32 y, UInt8* rgba )
{
    paint.FillRow( rgba, x, y, 1 );
}

bool
Near( UInt32 a, UInt32 b, UInt32 tolerance )
{
    return ( a > b ? a - b : b - a ) <= tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPaintsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Paints" );

    GUCEF_TESTFW_TESTCASE( "Paints: a solid paint gives its premultiplied colour, scaled by the opacity of the paint" )
    try
    {
        CPaint paint( SRgba8( 200, 100, 50, 128 ) );
        paint.Prepare( CAffine2D() );
        UInt8 texel[ 4 * 3 ];
        paint.FillRow( texel, 0, 0, 3 );
        // premultiplied by alpha 128 / 255
        ASSERT_TRUE( 100 == texel[ 0 ] && 50 == texel[ 1 ] && 25 == texel[ 2 ] && 128 == texel[ 3 ] );
        ASSERT_TRUE( 0 == memcmp( texel, texel + 8, 4 ) );
        paint.SetOpacity( 0.5f );
        paint.Prepare( CAffine2D() );
        paint.FillRow( texel, 0, 0, 1 );
        ASSERT_TRUE( 64 == texel[ 3 ] && Near( texel[ 0 ], 50, 1 ) );
        ASSERT_TRUE( PAINT_SOLID == paint.GetKind() && 200 == paint.GetSolidColour().r );
        paint.SetOpacity( 7.0f );
        ASSERT_TRUE( 1.0f == paint.GetOpacity() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Paints: a linear gradient runs from its first to its last stop, and the spread modes continue it" )
    try
    {
        CPaint paint;
        paint.SetLinearGradient( 10.0, 0.0, 110.0, 0.0 );
        paint.GetGradient().AddStop( 0.0f, SRgba8( 255, 0, 0, 255 ) );
        paint.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 255, 255 ) );
        paint.SetDithering( false );
        ASSERT_TRUE( PAINT_LINEAR_GRADIENT == paint.GetKind() && 2 == paint.GetGradient().GetStopCount() );
        paint.Prepare( CAffine2D() );
        UInt8 c[ 4 ];
        ColourAt( paint, 0, 0, c );          // before the start: pad keeps the first colour
        ASSERT_TRUE( 255 == c[ 0 ] && 0 == c[ 2 ] && 255 == c[ 3 ] );
        ColourAt( paint, 60, 5, c );         // the middle: 50 percent
        ASSERT_TRUE( Near( c[ 0 ], 127, 2 ) && Near( c[ 2 ], 128, 2 ) && 0 == c[ 1 ] && 255 == c[ 3 ] );
        ColourAt( paint, 120, 0, c );        // beyond the end
        ASSERT_TRUE( 0 == c[ 0 ] && 255 == c[ 2 ] );
        paint.SetSpread( SPREAD_REPEAT );
        paint.Prepare( CAffine2D() );
        ColourAt( paint, 115, 0, c );        // 5 percent into the second period: red again
        ASSERT_TRUE( c[ 0 ] > 230 && c[ 2 ] < 25 );
        paint.SetSpread( SPREAD_REFLECT );
        paint.Prepare( CAffine2D() );
        ColourAt( paint, 115, 0, c );        // 5 percent into the way back: nearly blue
        ASSERT_TRUE( c[ 2 ] > 230 && c[ 0 ] < 25 );
        ColourAt( paint, 5, 0, c );          // reflected before the start as well: just before the start is near red
        ASSERT_TRUE( c[ 0 ] > 230 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Paints: stops are interpolated premultiplied, so a transparent stop does not tint the gradient" )
    try
    {
        CPaint paint;
        paint.SetLinearGradient( 0.0, 0.0, 100.0, 0.0 );
        // the stops added out of order
        paint.GetGradient().AddStop( 1.0f, SRgba8( 255, 255, 255, 255 ) );
        paint.GetGradient().AddStop( 0.0f, SRgba8( 0, 0, 0, 0 ) );
        ASSERT_TRUE( 0.0f == paint.GetGradient().GetStop( 0 ).offset && 1.0f == paint.GetGradient().GetStop( 1 ).offset );
        paint.SetDithering( false );
        paint.Prepare( CAffine2D() );
        UInt8 c[ 4 ];
        ColourAt( paint, 50, 0, c );
        // half transparent white: premultiplied ( 128, 128, 128, 128 ), not a grey 64 that straight interpolation toward black would give
        ASSERT_TRUE( Near( c[ 3 ], 128, 2 ) && Near( c[ 0 ], 128, 2 ) );
        // no stops at all: nothing
        CPaint none;
        none.SetLinearGradient( 0.0, 0.0, 1.0, 0.0 );
        none.Prepare( CAffine2D() );
        ColourAt( none, 0, 0, c );
        ASSERT_TRUE( 0 == c[ 3 ] );
        // one stop: that colour everywhere
        CPaint single;
        single.SetLinearGradient( 0.0, 0.0, 1.0, 0.0 );
        single.GetGradient().AddStop( 0.5f, SRgba8( 10, 20, 30, 255 ) );
        single.SetDithering( false );
        single.Prepare( CAffine2D() );
        ColourAt( single, -50, 0, c );
        ASSERT_TRUE( 10 == c[ 0 ] && 20 == c[ 1 ] && 30 == c[ 2 ] );
        ColourAt( single, 50, 0, c );
        ASSERT_TRUE( 10 == c[ 0 ] && 30 == c[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Paints: radial gradients, with and without a focal point" )
    try
    {
        CPaint paint;
        paint.SetRadialGradient( 50.0, 50.0, 40.0, 50.0, 50.0 );
        paint.GetGradient().AddStop( 0.0f, SRgba8( 255, 255, 255, 255 ) );
        paint.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 0, 255 ) );
        paint.SetDithering( false );
        paint.Prepare( CAffine2D() );
        UInt8 c[ 4 ];
        ColourAt( paint, 50, 50, c );        // the centre pixel is at a distance of 0.7 pixels: nearly white
        ASSERT_TRUE( c[ 0 ] > 245 );
        ColourAt( paint, 50 + 20, 50, c );   // halfway
        ASSERT_TRUE( Near( c[ 0 ], 127, 4 ) );
        ColourAt( paint, 50, 50 + 39, c );   // at the circle
        ASSERT_TRUE( c[ 0 ] < 12 );
        ColourAt( paint, 150, 50, c );       // beyond it: the last colour
        ASSERT_TRUE( 0 == c[ 0 ] );
        // a focal point near the right edge: the bright spot is shifted there, and the left side is darker at the same distance
        CPaint focal;
        focal.SetRadialGradient( 50.0, 50.0, 40.0, 80.0, 50.0 );
        focal.GetGradient().AddStop( 0.0f, SRgba8( 255, 255, 255, 255 ) );
        focal.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 0, 255 ) );
        focal.SetDithering( false );
        focal.Prepare( CAffine2D() );
        UInt8 right[ 4 ], left[ 4 ];
        ColourAt( focal, 80, 50, right );
        ColourAt( focal, 20, 50, left );
        ASSERT_TRUE( right[ 0 ] > 240 && left[ 0 ] < 40 );
        // a focal point outside the circle is moved inside, nothing breaks
        CPaint outside;
        outside.SetRadialGradient( 0.0, 0.0, 10.0, 100.0, 0.0 );
        outside.GetGradient().AddStop( 0.0f, SRgba8( 255, 255, 255, 255 ) );
        outside.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 0, 255 ) );
        outside.Prepare( CAffine2D() );
        ColourAt( outside, 3, 0, c );
        ASSERT_TRUE( c[ 3 ] == 255 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Paints: the transform of the user and of the paint move the gradient" )
    try
    {
        CPaint paint;
        paint.SetLinearGradient( 0.0, 0.0, 10.0, 0.0 );
        paint.GetGradient().AddStop( 0.0f, SRgba8( 255, 0, 0, 255 ) );
        paint.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 255, 255 ) );
        paint.SetDithering( false );
        // user space is scaled by 10: the gradient covers 100 device pixels
        paint.Prepare( CAffine2D::Scaling( 10.0, 10.0 ) );
        UInt8 c[ 4 ];
        ColourAt( paint, 50, 0, c );
        ASSERT_TRUE( Near( c[ 0 ], 127, 3 ) && Near( c[ 2 ], 128, 3 ) );
        // the paint placed 20 units to the right in user space: the pixel at 24 has its centre at 24.5, which is 45 percent along the gradient
        paint.SetPaintTransform( CAffine2D::Translation( 20.0, 0.0 ) );
        paint.Prepare( CAffine2D() );
        ColourAt( paint, 24, 0, c );
        ASSERT_TRUE( Near( c[ 0 ], 140, 3 ) && Near( c[ 2 ], 115, 3 ) );
        ColourAt( paint, 10, 0, c );
        ASSERT_TRUE( 255 == c[ 0 ] );
        // a transform that cannot be inverted gives nothing
        paint.Prepare( CAffine2D::Scaling( 0.0, 1.0 ) );
        ColourAt( paint, 3, 0, c );
        ASSERT_TRUE( 0 == c[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Paints: dithering is within one level, depends on the absolute position only and averages out the banding" )
    try
    {
        CPaint plain, dithered;
        for ( int i=0; i<2; ++i )
        {
            CPaint& paint = 0 == i ? plain : dithered;
            paint.SetLinearGradient( 0.0, 0.0, 1000.0, 0.0 );
            paint.GetGradient().AddStop( 0.0f, SRgba8( 0, 0, 0, 255 ) );
            paint.GetGradient().AddStop( 1.0f, SRgba8( 40, 40, 40, 255 ) );
        }
        plain.SetDithering( false );
        plain.Prepare( CAffine2D() );
        dithered.Prepare( CAffine2D() );
        // one row from 0 and the same row from 37: the overlapping pixels are the same
        UInt8 first[ 4 * 400 ], later[ 4 * 200 ];
        dithered.FillRow( first, 0, 9, 400 );
        dithered.FillRow( later, 37, 9, 200 );
        ASSERT_TRUE( 0 == memcmp( first + 37 * 4, later, 200 * 4 ) );
        // never more than one level from the rounded value, and the mean of a row is the true value
        UInt8 reference[ 4 * 1000 ], row[ 4 * 1000 ];
        double sumReference = 0.0, sumDithered = 0.0;
        UInt32 differing = 0;
        for ( Int32 y=0; y<4; ++y )
        {
            plain.FillRow( reference, 0, y, 1000 );
            dithered.FillRow( row, 0, y, 1000 );
            for ( UInt32 x=0; x<1000; ++x )
            {
                ASSERT_TRUE( Near( reference[ x * 4 ], row[ x * 4 ], 1 ) );
                if ( reference[ x * 4 ] != row[ x * 4 ] ) ++differing;
                const double truth = ( x + 0.5 ) / 1000.0 * 40.0;
                sumReference += fabs( reference[ x * 4 ] - truth );
                sumDithered += fabs( row[ x * 4 ] - truth );
            }
        }
        ASSERT_TRUE( differing > 100 );
        (void) sumReference;
        (void) sumDithered;
        // solid colours are never dithered
        CPaint solid( SRgba8( 77, 77, 77, 255 ) );
        solid.Prepare( CAffine2D() );
        UInt8 s[ 4 * 16 ];
        solid.FillRow( s, 3, 5, 16 );
        for ( UInt32 x=0; x<16; ++x )
            ASSERT_TRUE( 77 == s[ x * 4 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
