/*
 *  pluginglueOGRE_TestApp: Tests of the terrain builder helpers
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#include "TestTerrainBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CTerrainDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CTerrainBuilder TBuilder;

bool
Near( Float32 a, Float32 b )
{
    return a - b < 0.0001f && b - a < 0.0001f;
}

/** A grid of columns x rows samples of the value 100 * column + row, for a definition of pages of 'quads' quads */
TDefinition
MakeGrid( UInt32 columns, UInt32 rows, UInt32 quads, UInt32 pagesX, UInt32 pagesZ, GUCEF::vector< UInt16 >& samples )
{
    TDefinition d;
    d.name = "Grid";
    d.heightFile = "grid.r16";
    d.columns = columns;
    d.rows = rows;
    d.heightScale = 1.0f;
    d.heightBias = 0.0f;
    d.spacing = 1.0f;
    d.pageQuads = quads;
    d.pagesX = pagesX;
    d.pagesZ = pagesZ;
    samples.resize( (size_t) columns * rows );
    for ( UInt32 r=0; r<rows; ++r )
        for ( UInt32 c=0; c<columns; ++c )
            samples[ (size_t) r * columns + c ] = (UInt16) ( 100 * c + r );
    return d;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTerrainBuilderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.TerrainBuilder" );

    GUCEF_TESTFW_TESTCASE( "Terrain builder: the heights of a page run from the largest row of the page to the smallest" )
        try
        {
            GUCEF::vector< UInt16 > samples;
            TDefinition d = MakeGrid( 9, 9, 8, 1, 1, samples );
            GUCEF::vector< Float32 > out;
            TBuilder::ComputePageHeights( d, samples, 0, 0, out );
            ASSERT_TRUE( 81 == out.size() );
            ASSERT_TRUE( Near( 8.0f, out[ 0 ] ) );                  // S( 0, 8 )
            ASSERT_TRUE( Near( 300.0f, out[ 8*9 + 3 ] ) );          // S( 3, 0 )
            ASSERT_TRUE( Near( 808.0f, out[ 8 ] ) );                // S( 8, 8 )
            ASSERT_TRUE( Near( 800.0f, out[ 80 ] ) );               // S( 8, 0 )

            // scale and bias
            d.heightScale = 0.5f;
            d.heightBias = -10.0f;
            TBuilder::ComputePageHeights( d, samples, 0, 0, out );
            ASSERT_TRUE( Near( -6.0f, out[ 0 ] ) );                 // -10 + 0.5 * 8
            ASSERT_TRUE( Near( 140.0f, out[ 8*9 + 3 ] ) );          // -10 + 0.5 * 300
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain builder: a page inside a larger grid reads its own part of the grid" )
        try
        {
            GUCEF::vector< UInt16 > samples;
            TDefinition d = MakeGrid( 17, 25, 8, 2, 3, samples );
            GUCEF::vector< Float32 > out;
            TBuilder::ComputePageHeights( d, samples, 1, 2, out );
            ASSERT_TRUE( 81 == out.size() );
            ASSERT_TRUE( Near( 824.0f, out[ 0 ] ) );                // S( 8, 24 )
            ASSERT_TRUE( Near( 1616.0f, out[ 80 ] ) );              // S( 16, 16 )
            ASSERT_TRUE( Near( 1624.0f, out[ 8 ] ) );               // S( 16, 24 )

            // a grid that is smaller than the pages cover takes the bias for the samples that are not there
            TDefinition small = MakeGrid( 5, 5, 8, 1, 1, samples );
            TBuilder::ComputePageHeights( small, samples, 0, 0, out );
            ASSERT_TRUE( 81 == out.size() && Near( 0.0f, out[ 0 ] ) && Near( 404.0f, out[ 4*9 + 4 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain builder: slots, group origin and bounds" )
        try
        {
            long x = 0, y = 0;
            TBuilder::GetPageSlot( 1, 2, x, y );
            ASSERT_TRUE( 1 == x && -2 == y );
            TBuilder::GetPageSlot( 0, 0, x, y );
            ASSERT_TRUE( 0 == x && 0 == y );

            const Ogre::Vector3 origin = TBuilder::GetGroupOrigin( Ogre::Vector3( 10.0f, 0.0f, 20.0f ), 8, 2.0f );
            ASSERT_TRUE( Near( 18.0f, origin.x ) && Near( 0.0f, origin.y ) && Near( 28.0f, origin.z ) );

            GUCEF::vector< UInt16 > samples;
            TDefinition d = MakeGrid( 17, 9, 8, 2, 1, samples );
            d.spacing = 2.0f;
            d.heightScale = 0.5f;
            d.heightBias = 1.0f;
            Ogre::Vector3 low, high;
            TBuilder::GetBounds( d, samples, Ogre::Vector3( 10.0f, 100.0f, 20.0f ), low, high );
            ASSERT_TRUE( Near( 10.0f, low.x ) && Near( 20.0f, low.z ) && Near( 42.0f, high.x ) && Near( 36.0f, high.z ) );
            ASSERT_TRUE( Near( 101.0f, low.y ) && Near( 100.0f + 1.0f + 0.5f * 1608.0f, high.y ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain builder: a blend image is resampled with its corners on the corners of the blend map" )
        try
        {
            // 3 x 3 image: the left column 255, the middle 128, the right 0
            GUCEF::vector< UInt8 > image( 9 );
            for ( UInt32 y=0; y<3; ++y )
            {
                image[ y*3 + 0 ] = 255;
                image[ y*3 + 1 ] = 0;
                image[ y*3 + 2 ] = 255;
            }
            GUCEF::vector< Float32 > out;
            TBuilder::ResampleBlend( image, 3, 3, out );
            ASSERT_TRUE( 9 == out.size() && Near( 1.0f, out[ 0 ] ) && Near( 0.0f, out[ 1 ] ) && Near( 1.0f, out[ 2 ] ) );
            TBuilder::ResampleBlend( image, 3, 5, out );
            ASSERT_TRUE( 25 == out.size() );
            ASSERT_TRUE( Near( 1.0f, out[ 0 ] ) && Near( 0.5f, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) && Near( 0.5f, out[ 3 ] ) && Near( 1.0f, out[ 4 ] ) );
            ASSERT_TRUE( Near( 1.0f, out[ 20 ] ) && Near( 1.0f, out[ 24 ] ) );
            TBuilder::ResampleBlend( image, 3, 2, out );
            ASSERT_TRUE( 4 == out.size() && Near( 1.0f, out[ 0 ] ) && Near( 1.0f, out[ 1 ] ) );
            // an image that is too small gives zeros
            TBuilder::ResampleBlend( GUCEF::vector< UInt8 >( 3, 255 ), 3, 2, out );
            ASSERT_TRUE( 4 == out.size() && Near( 0.0f, out[ 0 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
