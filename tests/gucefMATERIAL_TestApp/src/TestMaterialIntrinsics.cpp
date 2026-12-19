/*
 *  gucefMATERIAL_TestApp: Tests of the intrinsics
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestMaterialSupport.h"
#include "TestMaterialIntrinsics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMaterialIntrinsicsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialIntrinsics" );

    GUCEF_TESTFW_TESTCASE( "MaterialIntrinsics: the intrinsics (dither, colour spaces, black body, hue shift, noise) have the documented values" )
    try
    {
        typedef CMaterialGraphIntrinsics TI;
        // the 4x4 Bayer thresholds are k / 17: every value once in a 4x4 block
        Float32 sum = 0.0f;
        bool inRange = true;
        for ( UInt32 y=0; y<4; ++y )
            for ( UInt32 x=0; x<4; ++x )
            {
                const Float32 t = TI::DitherThreshold( (Float32) x, (Float32) y );
                sum += t;
                inRange = inRange && t > 0.0f && t < 1.0f;
            }
        ASSERT_TRUE( inRange && Near( 8.0f, sum, 1e-3f ) );     // 1 + 2 + ... + 16 = 136; 136 / 17 = 8
        ASSERT_TRUE( Near( TI::DitherThreshold( 1.0f, 2.0f ), TI::DitherThreshold( 5.0f, 6.0f ) ) );

        // colour spaces: sRGB 0.5 is linear 0.2140; the round trip returns the colour; HSV of pure red
        const Float32 rgb[ 3 ] = { 0.5f, 0.25f, 0.75f };
        Float32 linear[ 3 ], back[ 3 ], hsv[ 3 ];
        TI::ConvertColourSpace( rgb, TI::SPACE_RGB, TI::SPACE_LINEAR, linear );
        ASSERT_TRUE( Near( 0.2140f, linear[ 0 ], 1e-3f ) );
        TI::ConvertColourSpace( linear, TI::SPACE_LINEAR, TI::SPACE_RGB, back );
        ASSERT_TRUE( Near( 0.5f, back[ 0 ], 1e-3f ) && Near( 0.25f, back[ 1 ], 1e-3f ) && Near( 0.75f, back[ 2 ], 1e-3f ) );
        const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f };
        TI::ConvertColourSpace( red, TI::SPACE_RGB, TI::SPACE_HSV, hsv );
        ASSERT_TRUE( Near( 0.0f, hsv[ 0 ], 1e-3f ) && Near( 1.0f, hsv[ 1 ], 1e-3f ) && Near( 1.0f, hsv[ 2 ], 1e-3f ) );
        const Float32 green[ 3 ] = { 0.0f, 1.0f, 0.0f };
        TI::ConvertColourSpace( green, TI::SPACE_RGB, TI::SPACE_HSV, hsv );
        ASSERT_TRUE( Near( 1.0f / 3.0f, hsv[ 0 ], 1e-3f ) );
        TI::ConvertColourSpace( hsv, TI::SPACE_HSV, TI::SPACE_RGB, back );
        ASSERT_TRUE( Near( 0.0f, back[ 0 ], 1e-3f ) && Near( 1.0f, back[ 1 ], 1e-3f ) && Near( 0.0f, back[ 2 ], 1e-3f ) );

        // the hue shift: a full turn is the identity, a third of a turn takes red to green, the grey axis stays
        Float32 shifted[ 3 ];
        TI::HueShift( red, 1.0f, shifted );
        ASSERT_TRUE( Near( 1.0f, shifted[ 0 ], 1e-3f ) && Near( 0.0f, shifted[ 1 ], 1e-3f ) );
        TI::HueShift( red, 1.0f / 3.0f, shifted );
        ASSERT_TRUE( Near( 0.0f, shifted[ 0 ], 1e-3f ) && Near( 1.0f, shifted[ 1 ], 1e-3f ) && Near( 0.0f, shifted[ 2 ], 1e-3f ) );
        const Float32 grey[ 3 ] = { 0.4f, 0.4f, 0.4f };
        TI::HueShift( grey, 0.3f, shifted );
        ASSERT_TRUE( Near( 0.4f, shifted[ 0 ], 1e-3f ) && Near( 0.4f, shifted[ 2 ], 1e-3f ) );

        // black body: warm below the white point, cold above it
        Float32 warm[ 3 ], cold[ 3 ];
        TI::BlackBody( 2000.0f, warm );
        TI::BlackBody( 12000.0f, cold );
        ASSERT_TRUE( warm[ 0 ] > warm[ 2 ] && cold[ 2 ] > cold[ 0 ] );

        // noise: deterministic, within the output range, and different for different positions
        TI::SNoiseParameters parameters;
        parameters.outputMin = 0.0f; parameters.outputMax = 1.0f;
        for ( UInt32 f=0; f<=(UInt32) TI::NOISE_VORONOI; ++f )
        {
            parameters.function = (TI::ENoiseFunction) f;
            parameters.levels = 3;
            bool inside = true, varies = false, repeats = true;
            Float32 first = 0.0f;
            for ( UInt32 i=0; i<40; ++i )
            {
                const Float32 position[ 3 ] = { 0.37f * i, 1.13f * i + 0.2f, 0.71f * i };
                const Float32 value = TI::Noise( position, parameters );
                inside = inside && value >= -1e-4f && value <= 1.0001f;
                repeats = repeats && Near( value, TI::Noise( position, parameters ), 1e-6f );
                if ( 0 == i ) first = value; else varies = varies || !Near( first, value, 1e-3f );
            }
            ASSERT_TRUE( inside && repeats && varies );
        }

        // the Unity nodes stay in their range
        bool unityInside = true;
        for ( UInt32 i=0; i<30; ++i )
        {
            const Float32 gradient = TI::UnityGradientNoise( 0.13f * i, 0.29f * i, 7.0f );
            const Float32 simple = TI::UnitySimpleNoise( 0.13f * i, 0.29f * i, 7.0f );
            Float32 distance = 0.0f, cell = 0.0f;
            TI::UnityVoronoi( 0.13f * i, 0.29f * i, 2.0f, 5.0f, distance, cell );
            unityInside = unityInside && gradient >= 0.0f && gradient <= 1.0f && simple >= 0.0f && simple <= 1.0f && distance >= 0.0f && cell >= 0.0f && cell <= 1.0f;
        }
        ASSERT_TRUE( unityInside );

        // the deterministic hash of the Unity nodes: the values of an independent implementation of Hash_Tchou_2_1 and of the two functions at UV ( 0.37, 0.62 ), scale 5,
        // a negative cell, and the range
        ASSERT_TRUE( Near( 0.69732078f, TI::UnityGradientNoiseDeterministic( 0.37f, 0.62f, 5.0f ), 1e-4f ) );
        ASSERT_TRUE( Near( 0.39167793f, TI::UnitySimpleNoiseDeterministic( 0.37f, 0.62f, 5.0f ), 1e-4f ) );
        ASSERT_TRUE( Near( 0.25225070f, TI::UnityGradientNoiseDeterministic( -0.8f, 0.3f, 4.0f ), 1e-4f ) );
        ASSERT_FALSE( Near( TI::UnityGradientNoise( 0.37f, 0.62f, 5.0f ), TI::UnityGradientNoiseDeterministic( 0.37f, 0.62f, 5.0f ), 1e-3f ) );
        bool deterministicInside = true;
        for ( UInt32 i=0; i<60; ++i )
        {
            const Float32 gradient = TI::UnityGradientNoiseDeterministic( 0.13f * i - 3.0f, 0.29f * i - 5.0f, 7.0f );
            const Float32 simple = TI::UnitySimpleNoiseDeterministic( 0.13f * i - 3.0f, 0.29f * i - 5.0f, 7.0f );
            deterministicInside = deterministicInside && gradient >= -0.01f && gradient <= 1.01f && simple >= 0.0f && simple <= 1.0f;
        }
        ASSERT_TRUE( deterministicInside );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
