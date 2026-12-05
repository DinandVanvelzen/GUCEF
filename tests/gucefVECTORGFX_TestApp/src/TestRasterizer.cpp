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
#include "TestRasterizer.h"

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

/** The coverage values of a region of a polygon, rasterized in one go */
void
Rasterize( CCoverageRasterizer& rasterizer, CCoverageMask& mask, Int32 left, Int32 top, UInt32 width, UInt32 height, const double* xy, UInt32 count, TFillRule rule )
{
    rasterizer.Begin( left, top, width, height );
    rasterizer.AddContour( xy, count );
    rasterizer.Finish( rule, mask );
}

double
CoverageSum( const CCoverageMask& mask )
{
    double sum = 0.0;
    for ( UInt32 y=0; y<mask.GetHeight(); ++y )
        for ( UInt32 x=0; x<mask.GetWidth(); ++x )
            sum += mask.GetRow( y )[ x ];
    return sum / 255.0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRasterizerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Rasterizer" );

    GUCEF_TESTFW_TESTCASE( "Rasterizer: a rectangle on pixel borders is exact, with half pixels it is the area of each pixel" )
    try
    {
        CCoverageRasterizer rasterizer;
        CCoverageMask mask;
        const double aligned[ 8 ] = { 2.0, 3.0, 7.0, 3.0, 7.0, 8.0, 2.0, 8.0 };
        Rasterize( rasterizer, mask, 0, 0, 10, 10, aligned, 4, FILLRULE_NON_ZERO );
        for ( UInt32 y=0; y<10; ++y )
            for ( UInt32 x=0; x<10; ++x )
                ASSERT_TRUE( mask.GetRow( y )[ x ] == ( x >= 2 && x < 7 && y >= 3 && y < 8 ? 255 : 0 ) );

        const double halves[ 8 ] = { 0.5, 0.5, 3.5, 0.5, 3.5, 2.5, 0.5, 2.5 };
        Rasterize( rasterizer, mask, 0, 0, 5, 4, halves, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 64 == mask.GetRow( 0 )[ 0 ] && 128 == mask.GetRow( 0 )[ 1 ] && 64 == mask.GetRow( 0 )[ 3 ] );      // the corner a quarter, the top edge half
        ASSERT_TRUE( 128 == mask.GetRow( 1 )[ 0 ] && 255 == mask.GetRow( 1 )[ 1 ] && 128 == mask.GetRow( 1 )[ 3 ] );
        ASSERT_TRUE( 64 == mask.GetRow( 2 )[ 0 ] && 128 == mask.GetRow( 2 )[ 1 ] && 0 == mask.GetRow( 3 )[ 1 ] && 0 == mask.GetRow( 1 )[ 4 ] );
        // the direction of the points does not matter for one contour
        const double reversed[ 8 ] = { 0.5, 2.5, 3.5, 2.5, 3.5, 0.5, 0.5, 0.5 };
        CCoverageMask other;
        Rasterize( rasterizer, other, 0, 0, 5, 4, reversed, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 0 == memcmp( mask.GetRow( 1 ), other.GetRow( 1 ), 5 ) );
        // a mask of a region that is not at the origin: positions follow
        Rasterize( rasterizer, mask, 100, 200, 10, 10, aligned, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 0 == CoverageSum( mask ) && 100 == mask.GetLeft() && 200 == mask.GetTop() );
        const double shifted[ 8 ] = { 102.0, 203.0, 107.0, 203.0, 107.0, 208.0, 102.0, 208.0 };
        Rasterize( rasterizer, mask, 100, 200, 10, 10, shifted, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 25.0 == CoverageSum( mask ) && 255 == mask.GetCoverageAt( 102, 203 ) && 0 == mask.GetCoverageAt( 101, 203 ) && 0 == mask.GetCoverageAt( 90, 90 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rasterizer: the total coverage is the area, for random convex polygons inside and partly outside the region" )
    try
    {
        TestPixels::CRandom random( 424242 );
        CCoverageRasterizer rasterizer;
        CCoverageMask mask;
        for ( int round=0; round<400; ++round )
        {
            // a convex polygon: points on an ellipse in the order of their angle, with random centre and radii, some reaching outside the 32 x 32 region
            const UInt32 count = 3 + (UInt32) ( random.Next() % 5 );
            const double cx = random.Range( 4.0, 28.0 ), cy = random.Range( 4.0, 28.0 );
            const double rx = random.Range( 1.0, 18.0 ), ry = random.Range( 1.0, 18.0 );
            double angles[ 8 ];
            for ( UInt32 i=0; i<count; ++i )
                angles[ i ] = random.Range( 0.0, 6.283185307 );
            for ( UInt32 i=1; i<count; ++i )
                for ( UInt32 j=i; j>0 && angles[ j - 1 ] > angles[ j ]; --j )
                {
                    const double t = angles[ j ]; angles[ j ] = angles[ j - 1 ]; angles[ j - 1 ] = t;
                }
            double xy[ 32 ];
            for ( UInt32 i=0; i<count; ++i )
            {
                xy[ i * 2 ] = cx + rx * cos( angles[ i ] );
                xy[ i * 2 + 1 ] = cy + ry * sin( angles[ i ] );
            }
            Rasterize( rasterizer, mask, 0, 0, 32, 32, xy, count, FILLRULE_NON_ZERO );
            const double expected = TestPixels::ClippedArea( xy, count, 32.0, 32.0 );
            // each pixel is rounded to a 255th: at most half a level of error for each pixel that an edge touches (fewer than two hundred here)
            ASSERT_TRUE( fabs( CoverageSum( mask ) - expected ) <= 0.5 / 255.0 * 200.0 + 0.01 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rasterizer: the fill rules decide overlapping and nested contours" )
    try
    {
        CCoverageRasterizer rasterizer;
        CCoverageMask mask;
        // two squares around ( 10, 10 ) running the same way: non-zero fills both, even-odd leaves a hole
        const double outer[ 8 ] = { 2.0, 2.0, 18.0, 2.0, 18.0, 18.0, 2.0, 18.0 };
        const double inner[ 8 ] = { 6.0, 6.0, 14.0, 6.0, 14.0, 14.0, 6.0, 14.0 };
        const double innerOpposite[ 8 ] = { 6.0, 6.0, 6.0, 14.0, 14.0, 14.0, 14.0, 6.0 };
        const TFillRule rules[ 2 ] = { FILLRULE_NON_ZERO, FILLRULE_EVEN_ODD };
        for ( UInt32 r=0; r<3; ++r )
        {
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                const TFillRule rule = rules[ variant ];
                rasterizer.Begin( 0, 0, 20, 20 );
                rasterizer.AddContour( outer, 4 );
                rasterizer.AddContour( 0 == r ? inner : innerOpposite, 4 );
                rasterizer.Finish( rule, mask );
                const bool sameWay = 0 == r;
                const bool holeExpected = FILLRULE_EVEN_ODD == rule || !sameWay;
                ASSERT_TRUE( 255 == mask.GetRow( 4 )[ 4 ] );
                ASSERT_TRUE( holeExpected ? 0 == mask.GetRow( 10 )[ 10 ] : 255 == mask.GetRow( 10 )[ 10 ] );
                ASSERT_TRUE( 0 == mask.GetRow( 0 )[ 0 ] );
            }
        }
        // a pentagram drawn in one stroke: the centre has winding 2: filled by non-zero, a hole for even-odd
        double star[ 10 ];
        for ( UInt32 i=0; i<5; ++i )
        {
            const double angle = -1.5707963 + 2.0 * 6.283185307 * i / 5.0;
            star[ i * 2 ] = 20.0 + 18.0 * cos( angle );
            star[ i * 2 + 1 ] = 20.0 + 18.0 * sin( angle );
        }
        Rasterize( rasterizer, mask, 0, 0, 40, 40, star, 5, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 255 == mask.GetRow( 20 )[ 20 ] && 255 == mask.GetRow( 6 )[ 20 ] );
        Rasterize( rasterizer, mask, 0, 0, 40, 40, star, 5, FILLRULE_EVEN_ODD );
        ASSERT_TRUE( 0 == mask.GetRow( 20 )[ 20 ] && 255 == mask.GetRow( 6 )[ 20 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rasterizer: what lies outside the region is cut off exactly, also edges far to the left and right" )
    try
    {
        CCoverageRasterizer rasterizer;
        CCoverageMask mask;
        // a polygon far left of the region adds nothing; one around the whole region fills it
        const double farLeft[ 8 ] = { -100.0, 0.0, -50.0, 0.0, -50.0, 20.0, -100.0, 20.0 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, farLeft, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 0 == CoverageSum( mask ) );
        const double around[ 8 ] = { -1e6, -1e6, 1e6, -1e6, 1e6, 1e6, -1e6, 1e6 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, around, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 400.0 == CoverageSum( mask ) );
        // the right half of a rectangle that reaches beyond the region on the left, the right, the top and the bottom
        const double wide[ 8 ] = { -10.0, -10.0, 10.5, -10.0, 10.5, 30.0, -10.0, 30.0 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, wide, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 255 == mask.GetRow( 7 )[ 3 ] && 128 == mask.GetRow( 7 )[ 10 ] && 0 == mask.GetRow( 7 )[ 11 ] && fabs( CoverageSum( mask ) - 10.5 * 20.0 ) < 0.2 );
        // a triangle with one corner far outside
        const double spike[ 6 ] = { 5.0, 5.0, 15.0, 5.0, 10.0, 500.0 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, spike, 3, FILLRULE_NON_ZERO );
        ASSERT_TRUE( fabs( CoverageSum( mask ) - TestPixels::ClippedArea( spike, 3, 20.0, 20.0 ) ) < 0.5 );
        // not finite coordinates and degenerate input are ignored
        const double bad[ 8 ] = { 1.0, 1.0, 1e300 * 1e300, 1.0, 5.0, 5.0, 1.0, 5.0 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, bad, 4, FILLRULE_NON_ZERO );
        const double flat[ 6 ] = { 1.0, 1.0, 5.0, 1.0, 9.0, 1.0 };
        Rasterize( rasterizer, mask, 0, 0, 20, 20, flat, 3, FILLRULE_NON_ZERO );
        ASSERT_TRUE( 0 == CoverageSum( mask ) );
        rasterizer.Begin( 0, 0, 0, 0 );
        rasterizer.AddContour( flat, 3 );
        rasterizer.Finish( FILLRULE_NON_ZERO, mask );
        ASSERT_TRUE( 0 == mask.GetWidth() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rasterizer: tiles rasterized apart match the picture rasterized in one piece" )
    try
    {
        // a circle and an odd triangle across the border of four tiles of 32 x 32
        CShapePath path;
        AddCircle( path, 30.0, 33.0, 21.3 );
        AddRegularPolygon( path, 40.0, 20.0, 12.7, 3, 0.4 );
        CFlattenedPath flat;
        CPathFlattener::Flatten( path, CAffine2D(), CPathFlattener::FillTolerance(), flat );
        CCoverageRasterizer rasterizer;
        CCoverageMask whole;
        rasterizer.Begin( 0, 0, 64, 64 );
        rasterizer.AddFlattened( flat );
        rasterizer.Finish( FILLRULE_NON_ZERO, whole );
        UInt32 compared = 0, exact = 0, worst = 0;
        for ( Int32 ty=0; ty<2; ++ty )
        {
            for ( Int32 tx=0; tx<2; ++tx )
            {
                CCoverageMask tile;
                rasterizer.Begin( tx * 32, ty * 32, 32, 32 );
                rasterizer.AddFlattened( flat );
                rasterizer.Finish( FILLRULE_NON_ZERO, tile );
                for ( UInt32 y=0; y<32; ++y )
                {
                    for ( UInt32 x=0; x<32; ++x )
                    {
                        const UInt32 a = tile.GetRow( y )[ x ], b = whole.GetRow( ty * 32 + y )[ tx * 32 + x ];
                        const UInt32 d = a > b ? a - b : b - a;
                        ++compared;
                        if ( 0 == d ) ++exact;
                        if ( d > worst ) worst = d;
                    }
                }
            }
        }
        ASSERT_TRUE( 4096 == compared && worst <= 1 && exact * 100 >= compared * 99 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rasterizer: a mask can be reused for other sizes and intersected with a clip" )
    try
    {
        CCoverageRasterizer rasterizer;
        CCoverageMask mask, clip;
        const double box[ 8 ] = { 0.0, 0.0, 8.0, 0.0, 8.0, 8.0, 0.0, 8.0 };
        Rasterize( rasterizer, mask, 0, 0, 16, 16, box, 4, FILLRULE_NON_ZERO );
        IMAGE::CPixelMap* map = mask.GetPixelMap();
        Rasterize( rasterizer, mask, 0, 0, 8, 8, box, 4, FILLRULE_NON_ZERO );
        ASSERT_TRUE( map == mask.GetPixelMap() && 64.0 == CoverageSum( mask ) );       // the smaller size reuses the map
        // the clip covers the right half and half of that left at 50 percent
        const double half[ 8 ] = { 4.0, -2.0, 20.0, -2.0, 20.0, 20.0, 4.0, 20.0 };
        Rasterize( rasterizer, clip, 0, 0, 12, 12, half, 4, FILLRULE_NON_ZERO );
        mask.IntersectWith( clip );
        ASSERT_TRUE( 0 == mask.GetRow( 3 )[ 3 ] && 255 == mask.GetRow( 3 )[ 5 ] && 32.0 == CoverageSum( mask ) );
        // a clip that does not overlap clears everything
        const double away[ 8 ] = { 50.0, 50.0, 60.0, 50.0, 60.0, 60.0, 50.0, 60.0 };
        Rasterize( rasterizer, clip, 50, 50, 10, 10, away, 4, FILLRULE_NON_ZERO );
        mask.IntersectWith( clip );
        ASSERT_TRUE( 0.0 == CoverageSum( mask ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
