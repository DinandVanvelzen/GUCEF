/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#include "TestSceneBuilders.h"
#include "TestLightmapFilters.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;
using namespace SceneBuilders;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A page of 'size' x 'size' covered texels of 0.25 m: the left half lies flat on the floor, the right half stands up as a wall (a crease in the middle) */
static void
MakeCreasedPage( CLightmapPage& page, UInt32 size )
{
    page.Initialize( size, size, false, false );
    const Float32 step = 0.25f;
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const UInt32 t = y * size + x;
            page.SetCoverage( t, 2 );
            if ( x < size / 2 )
            {
                page.SetPosition( t, TVector3( (Float32) x * step, 0.0f, (Float32) y * step ) );
                page.SetNormal( t, TVector3( 0.0f, 1.0f, 0.0f ) );
                page.SetGeometricNormal( t, TVector3( 0.0f, 1.0f, 0.0f ) );
            }
            else
            {
                page.SetPosition( t, TVector3( (Float32) ( size / 2 ) * step, (Float32) ( x - size / 2 ) * step, (Float32) y * step ) );
                page.SetNormal( t, TVector3( -1.0f, 0.0f, 0.0f ) );
                page.SetGeometricNormal( t, TVector3( -1.0f, 0.0f, 0.0f ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
PerformLightmapFiltersTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LightmapFilters" );

    GUCEF_TESTFW_TESTCASE( "LightmapFilters: the denoiser leaves a uniform page as it is" )
    try
    {
        CLightmapPage page;
        MakeCreasedPage( page, 32 );
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
            page.SetRadiance( t, TVector3( 0.7f, 0.3f, 0.1f ) );

        CLightmapDenoiser denoiser;
        denoiser.Denoise( page, 5, 0.25f );
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            const TVector3 value = page.GetRadiance( t );
            ASSERT_TRUE( IsNear( value.x, 0.7, 1.0e-5, 1.0e-6 ) && IsNear( value.y, 0.3, 1.0e-5, 1.0e-6 ) && IsNear( value.z, 0.1, 1.0e-5, 1.0e-6 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapFilters: the denoiser removes noise, keeps the mean of each side of a crease and does not blend across it" )
    try
    {
        const UInt32 size = 32;
        CLightmapPage page;
        MakeCreasedPage( page, size );
        // noise of +-0.1 around 0.2 on the floor and 1.0 on the wall
        UInt32 state = 12345;
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            state = state * 1664525u + 1013904223u;
            const Float32 noise = ( (Float32) ( ( state >> 8 ) & 0xFFFF ) / 65535.0f - 0.5f ) * 0.2f;
            const bool isFloor = ( t % size ) < size / 2;
            const Float32 base = isFloor ? 0.2f : 1.0f;
            page.SetRadiance( t, TVector3( base + noise, base + noise, base + noise ) );
        }

        // the deviation from the base, over the texels not next to the crease
        Float64 before[ 2 ] = { 0.0, 0.0 };
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            const UInt32 x = t % size;
            if ( x >= size / 2 - 3 && x < size / 2 + 3 )
                continue;
            const Float64 base = x < size / 2 ? 0.2 : 1.0;
            const Float64 d = page.GetRadiance( t ).x - base;
            before[ x < size / 2 ? 0 : 1 ] += d * d;
        }

        CLightmapDenoiser denoiser;
        denoiser.Denoise( page, 3, 0.25f );

        Float64 after[ 2 ] = { 0.0, 0.0 };
        Float64 mean[ 2 ] = { 0.0, 0.0 };
        UInt32 count[ 2 ] = { 0, 0 };
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            const UInt32 x = t % size;
            const UInt32 side = x < size / 2 ? 0 : 1;
            const Float64 base = 0 == side ? 0.2 : 1.0;
            const Float64 value = page.GetRadiance( t ).x;
            // no blending across the crease, also not in the texels next to it: the floor never sees the wall level
            if ( 0 == side )
                ASSERT_TRUE( value < 0.35 );
            else
                ASSERT_TRUE( value > 0.85 );
            if ( x >= size / 2 - 3 && x < size / 2 + 3 )
                continue;
            const Float64 d = value - base;
            after[ side ] += d * d;
            mean[ side ] += value;
            ++count[ side ];
        }
        for ( UInt32 side=0; side<2; ++side )
        {
            ASSERT_TRUE( after[ side ] < 0.5 * before[ side ] );
            ASSERT_TRUE( IsNear( mean[ side ] / count[ side ], 0 == side ? 0.2 : 1.0, 0.05, 0.0 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapFilters: the dilator grows the charts into the padding with the light of the texels next to it and marks them" )
    try
    {
        CLightmapPage page;
        page.Initialize( 16, 16, true, true );
        for ( UInt32 y=4; y<12; ++y )
        {
            for ( UInt32 x=4; x<12; ++x )
            {
                const UInt32 t = y * 16 + x;
                page.SetCoverage( t, 2 );
                page.SetRadiance( t, TVector3( 0.5f, 0.25f, 0.125f ) );
                const Float32 direction[ 4 ] = { 0.5f, 1.0f, 0.5f, 1.5f };
                page.SetDirection( t, direction );
                page.SetShadowMask( t, 0, 1.0f );
            }
        }

        CLightmapDilator dilator;
        // two passes grow a ring of two texels: 12 x 12 - 8 x 8
        ASSERT_TRUE( 80 == dilator.Dilate( page, 2 ) );
        for ( UInt32 y=0; y<16; ++y )
        {
            for ( UInt32 x=0; x<16; ++x )
            {
                const UInt32 t = y * 16 + x;
                const bool isCore = x >= 4 && x < 12 && y >= 4 && y < 12;
                const bool isRing = x >= 2 && x < 14 && y >= 2 && y < 14 && !isCore;
                if ( isCore )
                    ASSERT_TRUE( 2 == page.GetCoverage( t ) );
                else if ( isRing )
                {
                    ASSERT_TRUE( 3 == page.GetCoverage( t ) );
                    const TVector3 value = page.GetRadiance( t );
                    ASSERT_TRUE( IsNear( value.x, 0.5, 1.0e-5, 1.0e-6 ) && IsNear( value.y, 0.25, 1.0e-5, 1.0e-6 ) );
                    Float32 direction[ 4 ];
                    page.GetDirection( t, direction );
                    ASSERT_TRUE( IsNear( direction[ 1 ], 1.0, 1.0e-5, 1.0e-6 ) );
                    ASSERT_TRUE( IsNear( page.GetShadowMask( t, 0 ), 1.0, 1.0e-5, 1.0e-6 ) );
                }
                else
                {
                    ASSERT_TRUE( 0 == page.GetCoverage( t ) );
                    ASSERT_TRUE( IsNear( page.GetRadiance( t ).x, 0.0, 1.0e-6, 1.0e-6 ) );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
