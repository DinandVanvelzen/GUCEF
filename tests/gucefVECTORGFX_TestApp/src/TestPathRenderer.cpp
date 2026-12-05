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
#include "TestPathRenderer.h"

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPathRendererTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.PathRenderer" );

    GUCEF_TESTFW_TESTCASE( "Module: loads, unloads and gives its global" )
    try
    {
        ASSERT_TRUE( CModule::Load() && VectorGfxModuleLoadProbe() );
        ASSERT_TRUE( GUCEF_NULL != CGfxGlobal::Instance() && CGfxGlobal::Instance() == CGfxGlobal::Instance() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: a filled circle has the area of the circle, in the colour asked for" )
    try
    {
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 64, 64 );
        CPathRenderer renderer;
        CShapePath circle;
        AddCircle( circle, 32.0, 32.0, 20.0 );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, circle, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 255, 0, 0, 255 ) ) ) );
        // the polygon of the flattened circle lies within the tolerance (0.1 pixel) of it: the area is short by at most that times the perimeter
        const double area = 3.14159265358979 * 400.0;
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *target, 3 ) - area ) < 0.1 * 2.0 * 3.14159265358979 * 20.0 );
        const UInt8* inside = TestPixels::TexelAt( *target, 32, 32 );
        ASSERT_TRUE( 255 == inside[ 0 ] && 0 == inside[ 1 ] && 0 == inside[ 2 ] && 255 == inside[ 3 ] );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *target, 2, 2 )[ 3 ] );
        // a second shape draws over it, translucent: premultiplied mixing
        CShapePath square;
        AddRectangle( square, 24.0, 24.0, 16.0, 16.0 );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, square, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 0, 0, 255, 128 ) ) ) );
        const UInt8* mixed = TestPixels::TexelAt( *target, 32, 32 );
        ASSERT_TRUE( 127 == mixed[ 0 ] && 128 == mixed[ 2 ] && 255 == mixed[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: opacity, a clip, the rule and a transform" )
    try
    {
        CPathRenderer renderer;
        CShapePath box;
        AddRectangle( box, 0.0, 0.0, 10.0, 10.0 );
        // the transform places and scales the 10 x 10 box
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 40, 40 );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, box, CAffine2D::Translation( 5.0, 5.0 ).Multiply( CAffine2D::Scaling( 2.0, 2.0 ) ), FILLRULE_NON_ZERO, CPaint( SRgba8( 0, 255, 0, 255 ) ), 0.5f ) );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *target, 10, 10 )[ 3 ] && 0 == TestPixels::TexelAt( *target, 4, 10 )[ 3 ] && 0 == TestPixels::TexelAt( *target, 26, 10 )[ 3 ] && 128 == TestPixels::TexelAt( *target, 24, 24 )[ 3 ] );
        ASSERT_TRUE( 400.0 * 0.5 + 1.0 >= TestPixels::SumOfChannel( *target, 3 ) && fabs( TestPixels::SumOfChannel( *target, 3 ) - 200.0 ) < 1.0 );

        // a clip of the right half of the target
        CCoverageRasterizer rasterizer;
        CCoverageMask clip;
        const double half[ 8 ] = { 20.0, 0.0, 40.0, 0.0, 40.0, 40.0, 20.0, 40.0 };
        rasterizer.Begin( 0, 0, 40, 40 );
        rasterizer.AddContour( half, 4 );
        rasterizer.Finish( FILLRULE_NON_ZERO, clip );
        IMAGE::TPixelMapPtr clipped = TestPixels::MakeTarget( 40, 40 );
        CShapePath all;
        AddRectangle( all, 0.0, 0.0, 40.0, 40.0 );
        ASSERT_TRUE( renderer.FillPath( *clipped, 0, 0, all, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 9, 9, 9, 255 ) ), 1.0f, &clip ) );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *clipped, 10, 10 )[ 3 ] && 255 == TestPixels::TexelAt( *clipped, 30, 10 )[ 3 ] && 800.0 == TestPixels::SumOfChannel( *clipped, 3 ) );
        // a clip placed in device space, with the target placed there too: target pixel ( 0, 0 ) is device ( 100, 100 )
        IMAGE::TPixelMapPtr placed = TestPixels::MakeTarget( 20, 20 );
        CCoverageMask deviceClip;
        const double deviceHalf[ 8 ] = { 110.0, 100.0, 120.0, 100.0, 120.0, 120.0, 110.0, 120.0 };
        rasterizer.Begin( 100, 100, 20, 20 );
        rasterizer.AddContour( deviceHalf, 4 );
        rasterizer.Finish( FILLRULE_NON_ZERO, deviceClip );
        CShapePath tile;
        AddRectangle( tile, 100.0, 100.0, 20.0, 20.0 );
        ASSERT_TRUE( renderer.FillPath( *placed, 100, 100, tile, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 1, 2, 3, 255 ) ), 1.0f, &deviceClip ) );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *placed, 3, 3 )[ 3 ] && 255 == TestPixels::TexelAt( *placed, 15, 3 )[ 3 ] && 200.0 == TestPixels::SumOfChannel( *placed, 3 ) );

        // even-odd: a ring from two circles running the same way
        IMAGE::TPixelMapPtr ring = TestPixels::MakeTarget( 40, 40 );
        CShapePath rings;
        AddCircle( rings, 20.0, 20.0, 18.0 );
        AddCircle( rings, 20.0, 20.0, 8.0 );
        ASSERT_TRUE( renderer.FillPath( *ring, 0, 0, rings, CAffine2D(), FILLRULE_EVEN_ODD, CPaint( SRgba8( 255, 255, 255, 255 ) ) ) );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *ring, 20, 20 )[ 3 ] && 255 == TestPixels::TexelAt( *ring, 20, 5 )[ 3 ] );
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *ring, 3 ) - 3.14159265 * ( 324.0 - 64.0 ) ) < 0.1 * 2.0 * 3.14159265 * 26.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: gradient fills use the colours of the paint through the coverage" )
    try
    {
        CPathRenderer renderer;
        CPaint paint;
        paint.SetLinearGradient( 0.0, 0.0, 64.0, 0.0 );
        paint.GetGradient().AddStop( 0.0f, SRgba8( 255, 0, 0, 255 ) );
        paint.GetGradient().AddStop( 1.0f, SRgba8( 0, 0, 255, 255 ) );
        paint.SetDithering( false );
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 64, 32 );
        CShapePath shape;
        AddRoundedRectangle( shape, 0.0, 0.0, 64.0, 32.0, 8.0, 8.0 );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, shape, CAffine2D(), FILLRULE_NON_ZERO, paint ) );
        const UInt8* left = TestPixels::TexelAt( *target, 4, 16 );
        const UInt8* right = TestPixels::TexelAt( *target, 60, 16 );
        ASSERT_TRUE( left[ 0 ] > 230 && left[ 2 ] < 25 && right[ 2 ] > 230 && right[ 0 ] < 25 && 255 == left[ 3 ] && 255 == right[ 3 ] );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *target, 0, 0 )[ 3 ] );          // the rounded corner
        const UInt8* middle = TestPixels::TexelAt( *target, 32, 16 );
        ASSERT_TRUE( abs( (int) middle[ 0 ] - (int) middle[ 2 ] ) <= 6 && 255 == middle[ 3 ] );
        // the same with opacity
        IMAGE::TPixelMapPtr faint = TestPixels::MakeTarget( 64, 32 );
        ASSERT_TRUE( renderer.FillPath( *faint, 0, 0, shape, CAffine2D(), FILLRULE_NON_ZERO, paint, 0.5f ) );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *faint, 32, 16 )[ 3 ] );
        // the placement in device space moves the gradient with the shape
        IMAGE::TPixelMapPtr moved = TestPixels::MakeTarget( 64, 32 );
        ASSERT_TRUE( renderer.FillPath( *moved, 64, 0, shape, CAffine2D::Translation( 64.0, 0.0 ), FILLRULE_NON_ZERO, paint ) );
        ASSERT_TRUE( 0 == TestPixels::MaxDifference( *target, *moved ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: tiles drawn apart match the picture drawn whole, for solid and gradient fills" )
    try
    {
        CPathRenderer renderer;
        CShapePath shape;
        AddRoundedRectangle( shape, 7.3, 9.1, 100.4, 46.2, 14.0, 10.0 );
        AddCircle( shape, 64.0, 32.0, 9.0 );
        CPaint gradient;
        gradient.SetRadialGradient( 60.0, 30.0, 70.0, 40.0, 20.0 );
        gradient.GetGradient().AddStop( 0.0f, SRgba8( 255, 240, 120, 255 ) );
        gradient.GetGradient().AddStop( 0.6f, SRgba8( 200, 40, 60, 220 ) );
        gradient.GetGradient().AddStop( 1.0f, SRgba8( 20, 20, 90, 255 ) );
        const CPaint solid( SRgba8( 30, 140, 200, 230 ) );
        const CPaint* paints[ 2 ] = { &solid, &gradient };
        for ( UInt32 p=0; p<2; ++p )
        {
            IMAGE::TPixelMapPtr whole = TestPixels::MakeTarget( 128, 64 );
            ASSERT_TRUE( renderer.FillPath( *whole, 0, 0, shape, CAffine2D(), FILLRULE_EVEN_ODD, *paints[ p ] ) );
            IMAGE::TPixelMapPtr stitched = TestPixels::MakeTarget( 128, 64 );
            for ( Int32 ty=0; ty<2; ++ty )
            {
                for ( Int32 tx=0; tx<2; ++tx )
                {
                    IMAGE::TPixelMapPtr tile = TestPixels::MakeTarget( 64, 32 );
                    ASSERT_TRUE( renderer.FillPath( *tile, tx * 64, ty * 32, shape, CAffine2D(), FILLRULE_EVEN_ODD, *paints[ p ] ) );
                    ASSERT_TRUE( IMAGE::CPixelMapCompositor::CopyRect( *tile, 0, 0, 64, 32, *stitched, tx * 64, ty * 32 ) );
                }
            }
            ASSERT_TRUE( TestPixels::MaxDifference( *whole, *stitched ) <= 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: other target formats, empty and invisible shapes, and reuse" )
    try
    {
        CPathRenderer renderer;
        CShapePath box;
        AddRectangle( box, 1.0, 1.0, 6.0, 6.0 );
        IMAGE::TPixelMapPtr bgra = TestPixels::MakeTarget( 8, 8, IMAGE::PSF_BGRA );
        ASSERT_TRUE( renderer.FillPath( *bgra, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 255, 0, 0, 255 ) ) ) );
        const UInt8* texel = TestPixels::TexelAt( *bgra, 3, 3 );
        ASSERT_TRUE( 0 == texel[ 0 ] && 0 == texel[ 1 ] && 255 == texel[ 2 ] && 255 == texel[ 3 ] );          // red lands in the third channel of BGRA
        // gradient fills on a BGRA target too
        CPaint gradient;
        gradient.SetLinearGradient( 0.0, 0.0, 8.0, 0.0 );
        gradient.GetGradient().AddStop( 0.0f, SRgba8( 255, 0, 0, 255 ) );
        gradient.GetGradient().AddStop( 1.0f, SRgba8( 255, 0, 0, 255 ) );
        IMAGE::TPixelMapPtr bgraGradient = TestPixels::MakeTarget( 8, 8, IMAGE::PSF_BGRA );
        ASSERT_TRUE( renderer.FillPath( *bgraGradient, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, gradient ) );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *bgraGradient, 3, 3 )[ 0 ] && 255 == TestPixels::TexelAt( *bgraGradient, 3, 3 )[ 2 ] );
        // a target of another format is refused
        IMAGE::TPixelMapPtr rgb = TestPixels::MakeTarget( 8, 8, IMAGE::PSF_RGB );
        ASSERT_FALSE( renderer.FillPath( *rgb, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, CPaint() ) );
        // nothing to draw: empty path, a shape outside the target, a transparent paint, zero opacity
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 8, 8 );
        CShapePath empty;
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, empty, CAffine2D(), FILLRULE_NON_ZERO, CPaint() ) );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, box, CAffine2D::Translation( 100.0, 100.0 ), FILLRULE_NON_ZERO, CPaint() ) );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, CPaint( SRgba8( 5, 5, 5, 0 ) ) ) );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, CPaint(), 0.0f ) );
        ASSERT_TRUE( 0.0 == TestPixels::SumOfChannel( *target, 3 ) );
        // a shape that covers part of the target only, drawn after a larger one: the buffers of the renderer are reused
        IMAGE::TPixelMapPtr big = TestPixels::MakeTarget( 100, 100 );
        CShapePath large;
        AddRectangle( large, 0.0, 0.0, 100.0, 100.0 );
        ASSERT_TRUE( renderer.FillPath( *big, 0, 0, large, CAffine2D(), FILLRULE_NON_ZERO, gradient ) );
        ASSERT_TRUE( renderer.FillPath( *target, 0, 0, box, CAffine2D(), FILLRULE_NON_ZERO, gradient ) );
        ASSERT_TRUE( 36.0 == TestPixels::SumOfChannel( *target, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PathRenderer: a button plate with a gradient, a border and a highlight is drawn in a few milliseconds" )
    try
    {
        // the size of a menu button plate: 880 x 192, a rounded plate with a gradient fill, a lighter inner shape and a thin bright border
        CPathRenderer renderer;
        IMAGE::TPixelMapPtr plate = TestPixels::MakeTarget( 880, 192 );
        CShapePath outer, inner, rim;
        AddRoundedRectangle( outer, 18.0, 30.0, 844.0, 132.0, 40.0, 40.0 );
        AddRoundedRectangle( inner, 26.0, 36.0, 828.0, 120.0, 34.0, 34.0 );
        AddRoundedRectangle( rim, 26.0, 36.0, 828.0, 60.0, 34.0, 34.0 );
        CPaint border( SRgba8( 96, 226, 236, 255 ) );
        CPaint fill;
        fill.SetLinearGradient( 0.0, 36.0, 0.0, 156.0 );
        fill.GetGradient().AddStop( 0.0f, SRgba8( 22, 48, 68, 232 ) );
        fill.GetGradient().AddStop( 1.0f, SRgba8( 5, 12, 22, 240 ) );
        CPaint sheen( SRgba8( 255, 255, 255, 20 ) );
        const UInt64 start = MT::PrecisionTickCount();
        for ( int i=0; i<20; ++i )
        {
            ASSERT_TRUE( renderer.FillPath( *plate, 0, 0, outer, CAffine2D(), FILLRULE_NON_ZERO, border ) );
            ASSERT_TRUE( renderer.FillPath( *plate, 0, 0, inner, CAffine2D(), FILLRULE_NON_ZERO, fill ) );
            ASSERT_TRUE( renderer.FillPath( *plate, 0, 0, rim, CAffine2D(), FILLRULE_NON_ZERO, sheen ) );
        }
        const double milliseconds = (double) ( MT::PrecisionTickCount() - start ) * 1000.0 / (double) MT::PrecisionTimerResolution() / 20.0;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx: a button plate of 880 x 192 with three fills takes " << milliseconds << " ms" );
        // the plate has its border, its gradient and the edge of its rounded corners
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *plate, 440, 31 )[ 3 ] && 0 == TestPixels::TexelAt( *plate, 20, 32 )[ 3 ] && 0 == TestPixels::TexelAt( *plate, 5, 5 )[ 3 ] );
        ASSERT_TRUE( TestPixels::TexelAt( *plate, 440, 50 )[ 2 ] > TestPixels::TexelAt( *plate, 440, 150 )[ 2 ] );
        // a generous limit: the point is that it is nowhere near a frame
        ASSERT_TRUE( milliseconds < 200.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "PathRenderer: a hard shadow, a soft one, one that falls in from outside, and a glow" )
    try
    {
        CPathRenderer renderer;
        CFlattenedPath square;
        square.BeginContour();
        square.AddPoint( 20.0, 20.0 ); square.AddPoint( 30.0, 20.0 ); square.AddPoint( 30.0, 30.0 ); square.AddPoint( 20.0, 30.0 );
        square.EndContour( true );
        // moved by ( 5, 3 ): x 25 .. 35, y 23 .. 33; the shape itself is not drawn
        IMAGE::TPixelMapPtr hard = TestPixels::MakeTarget( 64, 64 );
        ASSERT_TRUE( renderer.DrawShadow( *hard, 0, 0, square, FILLRULE_NON_ZERO, SShadowEffect( 5.0, 3.0, 0.0f, SRgba8( 0, 0, 0, 255 ) ) ) );
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *hard, 3 ) - 100.0 ) < 1.0 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *hard, 27, 25 )[ 3 ] && 0 == TestPixels::TexelAt( *hard, 22, 22 )[ 3 ] && 0 == TestPixels::TexelAt( *hard, 36, 30 )[ 3 ] );
        // soft: the same amount of colour, spread out, and weaker at the edge
        IMAGE::TPixelMapPtr soft = TestPixels::MakeTarget( 64, 64 );
        ASSERT_TRUE( renderer.DrawShadow( *soft, 0, 0, square, FILLRULE_NON_ZERO, SShadowEffect( 5.0, 3.0, 3.0f, SRgba8( 0, 0, 0, 255 ) ) ) );
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *soft, 3 ) - 100.0 ) < 3.0 );
        ASSERT_TRUE( TestPixels::TexelAt( *soft, 30, 28 )[ 3 ] > 100 && TestPixels::TexelAt( *soft, 30, 28 )[ 3 ] < 255 && TestPixels::TexelAt( *soft, 22, 22 )[ 3 ] > 0 && TestPixels::TexelAt( *soft, 22, 22 )[ 3 ] < 100 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *soft, 60, 60 )[ 3 ] );
        // the colour and strength: half strength red is premultiplied
        IMAGE::TPixelMapPtr red = TestPixels::MakeTarget( 64, 64 );
        ASSERT_TRUE( renderer.DrawShadow( *red, 0, 0, square, FILLRULE_NON_ZERO, SShadowEffect( 0.0, 0.0, 0.0f, SRgba8( 255, 0, 0, 128 ) ) ) );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *red, 25, 25 )[ 0 ] && 0 == TestPixels::TexelAt( *red, 25, 25 )[ 1 ] && 128 == TestPixels::TexelAt( *red, 25, 25 )[ 3 ] );
        // falling in from outside the target: the shape lies to the left of it and its blur reaches in
        CFlattenedPath outside;
        outside.BeginContour();
        outside.AddPoint( -30.0, 20.0 ); outside.AddPoint( -1.0, 20.0 ); outside.AddPoint( -1.0, 40.0 ); outside.AddPoint( -30.0, 40.0 );
        outside.EndContour( true );
        IMAGE::TPixelMapPtr reach = TestPixels::MakeTarget( 64, 64 );
        ASSERT_TRUE( renderer.DrawShadow( *reach, 0, 0, outside, FILLRULE_NON_ZERO, SShadowEffect( 0.0, 0.0, 4.0f, SRgba8( 0, 0, 0, 255 ) ) ) );
        ASSERT_TRUE( TestPixels::TexelAt( *reach, 0, 30 )[ 3 ] > 40 && TestPixels::TexelAt( *reach, 0, 30 )[ 3 ] < 128 && 0 == TestPixels::TexelAt( *reach, 20, 30 )[ 3 ] );
        // nothing for an invisible effect
        IMAGE::TPixelMapPtr none = TestPixels::MakeTarget( 64, 64 );
        ASSERT_TRUE( renderer.DrawShadow( *none, 0, 0, square, FILLRULE_NON_ZERO, SShadowEffect( 5.0, 3.0, 2.0f, SRgba8( 0, 0, 0, 0 ) ) ) );
        ASSERT_TRUE( renderer.DrawShadow( *none, 0, 0, square, FILLRULE_NON_ZERO, SShadowEffect( 5.0, 3.0, 2.0f, SRgba8( 0, 0, 0, 255 ) ), 0.0f ) );
        ASSERT_TRUE( 0.0 == TestPixels::SumOfChannel( *none, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
