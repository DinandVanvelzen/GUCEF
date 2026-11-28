/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "Launcher_CHeroArtPlacement.h"
#include "TestHeroArtPlacement.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)


using LAUNCHER::CHeroArtPlacement;

/** Whether the crop lies inside the image, has the aspect of the panel (within a pixel of rounding) and holds the focal point */
static bool
CropIsRight( UInt32 imageW, UInt32 imageH, UInt32 panelW, UInt32 panelH, UInt32 focalX, UInt32 focalY, Int32& x, Int32& y, UInt32& w, UInt32& h )
{
    if ( !CHeroArtPlacement::ComputeCoverCrop( imageW, imageH, panelW, panelH, focalX, focalY, x, y, w, h ) )
        return false;
    if ( w < 1 || h < 1 || w > imageW || h > imageH || x < 0 || y < 0 || (UInt32) x + w > imageW || (UInt32) y + h > imageH )
        return false;
    // the aspect: w / h = panelW / panelH within the rounding of one pixel of the longer side
    const Int64 left = (Int64) w * panelH;
    const Int64 right = (Int64) h * panelW;
    const Int64 slack = (Int64) ( panelW > panelH ? panelH : panelW ) + (Int64) ( w > h ? panelH : panelW );
    if ( left - right > slack || right - left > slack )
        return false;
    // the focal point is inside
    const Int64 fx = (Int64) imageW * ( focalX > 1000 ? 1000 : focalX ) / 1000;
    const Int64 fy = (Int64) imageH * ( focalY > 1000 ? 1000 : focalY ) / 1000;
    return fx >= x && fx <= (Int64) x + w && fy >= y && fy <= (Int64) y + h;
}

void
PerformHeroArtPlacementTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.HeroArtPlacement" );

    GUCEF_TESTFW_TESTCASE( "Cover crop: an image of the aspect of the panel is used whole" )
    try
    {
        Int32 x = -1, y = -1; UInt32 w = 0, h = 0;
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1920, 1080, 1280, 720, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 0 == x && 0 == y && 1920 == w && 1080 == h );
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 2560, 1080, 2560, 1080, 900, 100, x, y, w, h ) );
        ASSERT_TRUE( 0 == x && 0 == y && 2560 == w && 1080 == h );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cover crop: 16:9, 21:9, 32:9 and 4:3 panels over a 16:9 image keep the focal point and never stretch" )
    try
    {
        static const UInt32 panels[][ 2 ] = { { 1280, 720 }, { 2560, 1080 }, { 3840, 1080 }, { 5120, 1440 }, { 1024, 768 }, { 800, 600 }, { 400, 900 } };
        static const UInt32 focals[][ 2 ] = { { 500, 500 }, { 0, 0 }, { 1000, 1000 }, { 1000, 0 }, { 0, 1000 }, { 600, 400 }, { 250, 750 } };
        for ( UInt32 p=0; p<7; ++p )
        {
            for ( UInt32 f=0; f<7; ++f )
            {
                Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
                ASSERT_TRUE( CropIsRight( 1920, 1080, panels[ p ][ 0 ], panels[ p ][ 1 ], focals[ f ][ 0 ], focals[ f ][ 1 ], x, y, w, h ) );
                // as large as the image allows: one side is the whole side of the image
                ASSERT_TRUE( 1920 == w || 1080 == h );
            }
        }
        // a 21:9 panel over a 16:9 image crops the height, a 4:3 panel crops the width
        Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1920, 1080, 2560, 1080, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 1920 == w && h < 1080 && 0 == x );
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1920, 1080, 1024, 768, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 1080 == h && w < 1920 && 0 == y );
        // a portrait panel crops the width a lot
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1920, 1080, 400, 900, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 1080 == h && w < 600 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cover crop: the crop is centred on the focal point as far as the image allows" )
    try
    {
        Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
        // a 32:9 panel over a square image: the crop is as wide as the image and 9/32 as high, centred on the focal height
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1000, 1000, 3200, 900, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 1000 == w && 281 == h && 0 == x );
        ASSERT_TRUE( y >= 359 && y <= 360 );
        // at the top and the bottom edge the crop stays in the image
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1000, 1000, 3200, 900, 500, 0, x, y, w, h ) && 0 == y );
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1000, 1000, 3200, 900, 500, 1000, x, y, w, h ) && (UInt32) y + h == 1000 );
        // a focal point beyond 1000 is the edge
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 1000, 1000, 3200, 900, 500, 5000, x, y, w, h ) && (UInt32) y + h == 1000 );
        // a tall panel over a wide image: the left focal point keeps the left of the image
        ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( 2000, 1000, 500, 1000, 100, 500, x, y, w, h ) && 500 == w && 1000 == h && x >= 0 && x <= 50 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cover crop: degenerate and tiny sizes, and rounding never leaves the image" )
    try
    {
        Int32 x = 7, y = 7; UInt32 w = 7, h = 7;
        ASSERT_FALSE( CHeroArtPlacement::ComputeCoverCrop( 0, 100, 100, 100, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 0 == w );
        ASSERT_FALSE( CHeroArtPlacement::ComputeCoverCrop( 100, 100, 0, 100, 500, 500, x, y, w, h ) );
        ASSERT_TRUE( 100 == w && 100 == h && 0 == x && 0 == y );
        ASSERT_FALSE( CHeroArtPlacement::ComputeCoverCrop( 100, 100, 100, 0, 500, 500, x, y, w, h ) );

        // tiny panels and tiny images, an extreme aspect
        static const UInt32 sizes[][ 2 ] = { { 1, 1 }, { 1, 5000 }, { 5000, 1 }, { 3, 2 }, { 17, 1000 }, { 16384, 16384 }, { 16384, 1 } };
        for ( UInt32 i=0; i<7; ++i )
        {
            for ( UInt32 j=0; j<7; ++j )
            {
                for ( UInt32 f=0; f<=1000; f+=250 )
                {
                    ASSERT_TRUE( CHeroArtPlacement::ComputeCoverCrop( sizes[ i ][ 0 ], sizes[ i ][ 1 ], sizes[ j ][ 0 ], sizes[ j ][ 1 ], f, 1000 - f, x, y, w, h ) );
                    ASSERT_TRUE( w >= 1 && h >= 1 && w <= sizes[ i ][ 0 ] && h <= sizes[ i ][ 1 ] );
                    ASSERT_TRUE( x >= 0 && y >= 0 && (UInt32) x + w <= sizes[ i ][ 0 ] && (UInt32) y + h <= sizes[ i ][ 1 ] );
                }
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sub rect: the text the image frame wants" )
    try
    {
        ASSERT_TRUE( "10,20,300,400" == CHeroArtPlacement::SubRectText( 10, 20, 300, 400 ) );
        ASSERT_TRUE( "0,0,1,1" == CHeroArtPlacement::SubRectText( 0, 0, 1, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Safe area: the default one is the left third of the width and the lower half, inside the panel" )
    try
    {
        Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
        CHeroArtPlacement::GetDefaultSafeArea( 2560, 1080, x, y, w, h );
        ASSERT_TRUE( x >= 0 && y >= 540 - 1 && w > 0 && h > 0 );
        ASSERT_TRUE( (UInt32) x + w <= 2560 * 38 / 100 + 1 && (UInt32) y + h <= 1080 );
        CHeroArtPlacement::GetDefaultSafeArea( 0, 0, x, y, w, h );
        ASSERT_TRUE( 0 == w && 0 == h );
        CHeroArtPlacement::GetDefaultSafeArea( 10, 10, x, y, w, h );
        ASSERT_TRUE( (UInt32) x + w <= 10 && (UInt32) y + h <= 10 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Safe area: the area of the image moves with the crop and stays inside the panel (ultrawide panel, 16:9 image)" )
    try
    {
        PRODMAN::CContentHeroImage hero;
        hero.SetFocalX( 700 );
        hero.SetFocalY( 500 );
        hero.SetSafeX( 50 );
        hero.SetSafeY( 400 );
        hero.SetSafeWidth( 400 );
        hero.SetSafeHeight( 300 );

        Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
        // the panel has the aspect of the image: the area maps one to one, scaled
        ASSERT_TRUE( CHeroArtPlacement::MapSafeArea( hero, 1920, 1080, 1280, 720, x, y, w, h ) );
        ASSERT_TRUE( x >= 63 && x <= 65 && y >= 287 && y <= 289 && w >= 511 && w <= 513 && h >= 215 && h <= 217 );

        // a 32:9 panel crops the height of the image to a ninth of 32: the area is cut to the crop and mapped, inside the panel
        CHeroArtPlacement::MapSafeArea( hero, 1920, 1080, 3840, 1080, x, y, w, h );
        ASSERT_TRUE( x >= 0 && y >= 0 && (UInt32) x + w <= 3840 && (UInt32) y + h <= 1080 );

        // an area at the edge that the crop of the panel cuts off completely is the default one
        PRODMAN::CContentHeroImage top;
        top.SetFocalX( 500 );
        top.SetFocalY( 1000 );
        top.SetSafeX( 0 );
        top.SetSafeY( 0 );
        top.SetSafeWidth( 300 );
        top.SetSafeHeight( 100 );
        ASSERT_FALSE( CHeroArtPlacement::MapSafeArea( top, 1920, 1080, 3840, 540, x, y, w, h ) );
        Int32 dx = 0, dy = 0; UInt32 dw = 0, dh = 0;
        CHeroArtPlacement::GetDefaultSafeArea( 3840, 540, dx, dy, dw, dh );
        ASSERT_TRUE( dx == x && dy == y && dw == w && dh == h );

        // art without a safe area: the default one and false
        PRODMAN::CContentHeroImage none;
        ASSERT_FALSE( CHeroArtPlacement::MapSafeArea( none, 1920, 1080, 1280, 720, x, y, w, h ) );
        CHeroArtPlacement::GetDefaultSafeArea( 1280, 720, dx, dy, dw, dh );
        ASSERT_TRUE( dx == x && dy == y && dw == w && dh == h );
        // unusable sizes: the default one
        ASSERT_FALSE( CHeroArtPlacement::MapSafeArea( hero, 0, 0, 1280, 720, x, y, w, h ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Safe area: for every panel shape the mapped area is inside the panel" )
    try
    {
        PRODMAN::CContentHeroImage hero;
        hero.SetFocalX( 300 );
        hero.SetFocalY( 600 );
        hero.SetSafeX( 20 );
        hero.SetSafeY( 500 );
        hero.SetSafeWidth( 500 );
        hero.SetSafeHeight( 450 );
        static const UInt32 panels[][ 2 ] = { { 1280, 720 }, { 2560, 1080 }, { 3840, 1080 }, { 5120, 1440 }, { 1024, 768 }, { 300, 900 }, { 40, 30 }, { 3, 1 } };
        for ( UInt32 i=0; i<8; ++i )
        {
            Int32 x = 0, y = 0; UInt32 w = 0, h = 0;
            CHeroArtPlacement::MapSafeArea( hero, 1920, 1080, panels[ i ][ 0 ], panels[ i ][ 1 ], x, y, w, h );
            ASSERT_TRUE( x >= 0 && y >= 0 && (UInt32) x + w <= panels[ i ][ 0 ] && (UInt32) y + h <= panels[ i ][ 1 ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
