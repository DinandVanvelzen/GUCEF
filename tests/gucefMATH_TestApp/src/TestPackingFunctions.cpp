/*
 *  gucefMATH_TestApp: GUCEF test application for the Math module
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#include "TestPackingFunctions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** An unsigned small float code made of a 5 bit exponent and the given mantissa */
static MATH::UInt32
SmallFloatCode( MATH::UInt32 exponent, MATH::UInt32 mantissa, MATH::UInt32 mantissaBits )
{
    return ( exponent << mantissaBits ) | mantissa;
}

/** A packed R11G11B10 word: red in bits 0-10, green in bits 11-21, blue in bits 22-31 */
static MATH::UInt32
R11G11B10Word( MATH::UInt32 red, MATH::UInt32 green, MATH::UInt32 blue )
{
    return ( red & 0x7FF ) | ( ( green & 0x7FF ) << 11 ) | ( ( blue & 0x3FF ) << 22 );
}

/** Independent decoding of an unsigned small float pattern with Float64 arithmetic: 2^( e - 15 ) ( 1 + m / 2^mantissaBits ) */
static MATH::Float64
ReferenceDecode( MATH::UInt32 code, MATH::UInt32 mantissaBits )
{
    const MATH::UInt32 steps = (MATH::UInt32) 1 << mantissaBits;
    const MATH::UInt32 mantissa = code & ( steps - 1 );
    const MATH::UInt32 exponent = ( code >> mantissaBits ) & 31;
    if ( 0 == exponent )
        return ldexp( (MATH::Float64) mantissa / (MATH::Float64) steps, -14 );           /* denormal: 2^-14 * fraction */
    return ldexp( 1.0 + (MATH::Float64) mantissa / (MATH::Float64) steps, (int) exponent - 15 );
}

static bool
IsPositiveInfinity( MATH::Float64 value )
{
    volatile MATH::Float64 zero = 0.0;
    return value == (MATH::Float64) ( 1.0 / zero );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackingFunctionsTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING PackingFunctions TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "PackingFunctions" );

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: 11 bit unsigned small float bit patterns" )
    try
    {
        // 6 mantissa bits above 5 exponent bits with a bias of 15
        ASSERT_TRUE( 0.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 0, 6 ) );
        ASSERT_TRUE( 1.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 15, 0, 6 ), 6 ) );
        ASSERT_TRUE( 2.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 16, 0, 6 ), 6 ) );
        ASSERT_TRUE( 0.5 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 14, 0, 6 ), 6 ) );
        ASSERT_TRUE( 1.5 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 15, 32, 6 ), 6 ) );
        ASSERT_TRUE( 0.75 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 14, 32, 6 ), 6 ) );
        ASSERT_TRUE( 3.25 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 16, 40, 6 ), 6 ) );
        ASSERT_TRUE( 1000.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 24, 61, 6 ), 6 ) );

        // exponent 0 is denormal: 2^-14 * mantissa / 64
        ASSERT_TRUE( ldexp( 1.0, -20 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 1, 6 ) );                          // smallest denormal
        ASSERT_TRUE( ldexp( 63.0, -20 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 63, 6 ) );                        // largest denormal
        ASSERT_TRUE( ldexp( 1.0, -14 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 1, 0, 6 ), 6 ) );  // smallest normal

        ASSERT_TRUE( 65024.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 30, 63, 6 ), 6 ) );           // largest finite

        ASSERT_TRUE( IsPositiveInfinity( MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 31, 0, 6 ), 6 ) ) );
        const MATH::Float64 nan = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 31, 1, 6 ), 6 );
        ASSERT_TRUE( nan != nan );

        // the same patterns in Float32, all of which are exactly representable
        ASSERT_TRUE( 0.0f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( 0, 6 ) );
        ASSERT_TRUE( 1.0f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 15, 0, 6 ), 6 ) );
        ASSERT_TRUE( 0.75f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 14, 32, 6 ), 6 ) );
        ASSERT_TRUE( ldexpf( 1.0f, -20 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( 1, 6 ) );
        ASSERT_TRUE( 65024.0f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 30, 63, 6 ), 6 ) );
        ASSERT_TRUE( IsPositiveInfinity( MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 31, 0, 6 ), 6 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: 10 bit unsigned small float bit patterns" )
    try
    {
        // 5 mantissa bits above 5 exponent bits with a bias of 15
        ASSERT_TRUE( 0.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 0, 5 ) );
        ASSERT_TRUE( 1.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 15, 0, 5 ), 5 ) );
        ASSERT_TRUE( 2.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 16, 0, 5 ), 5 ) );
        ASSERT_TRUE( 0.5 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 14, 0, 5 ), 5 ) );
        ASSERT_TRUE( 1.5 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 15, 16, 5 ), 5 ) );
        ASSERT_TRUE( 0.75 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 14, 16, 5 ), 5 ) );

        // exponent 0 is denormal: 2^-14 * mantissa / 32
        ASSERT_TRUE( ldexp( 1.0, -19 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 1, 5 ) );                          // smallest denormal
        ASSERT_TRUE( ldexp( 31.0, -19 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( 31, 5 ) );                        // largest denormal
        ASSERT_TRUE( ldexp( 1.0, -14 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 1, 0, 5 ), 5 ) );  // smallest normal

        ASSERT_TRUE( 64512.0 == MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 30, 31, 5 ), 5 ) );           // largest finite

        ASSERT_TRUE( IsPositiveInfinity( MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 31, 0, 5 ), 5 ) ) );
        const MATH::Float64 nan = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( SmallFloatCode( 31, 1, 5 ), 5 );
        ASSERT_TRUE( nan != nan );

        ASSERT_TRUE( 0.75f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 14, 16, 5 ), 5 ) );
        ASSERT_TRUE( ldexpf( 1.0f, -19 ) == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( 1, 5 ) );
        ASSERT_TRUE( 64512.0f == MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( SmallFloatCode( 30, 31, 5 ), 5 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: every finite small float code comes back from its value; between two codes the nearest is taken; the range is kept" )
    try
    {
        for ( MATH::UInt32 bits=5; bits<=6; ++bits )
        {
            const MATH::UInt32 largest = SmallFloatCode( 30, ( (MATH::UInt32) 1 << bits ) - 1, bits );
            MATH::UInt32 wrong = 0;
            for ( MATH::UInt32 code=0; code<=largest; ++code )
            {
                const MATH::Float64 value = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code, bits );
                wrong += MATH::PackUnsignedSmallFloat< MATH::Float64 >( value, bits ) == code ? 0 : 1;
                if ( code < largest )
                {
                    const MATH::Float64 next = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code + 1, bits );
                    wrong += MATH::PackUnsignedSmallFloat< MATH::Float64 >( value + 0.4 * ( next - value ), bits ) == code ? 0 : 1;
                    wrong += MATH::PackUnsignedSmallFloat< MATH::Float64 >( value + 0.6 * ( next - value ), bits ) == code + 1 ? 0 : 1;
                }
            }
            ASSERT_TRUE( 0 == wrong );
            ASSERT_TRUE( largest == MATH::PackUnsignedSmallFloat< MATH::Float64 >( 1.0e9, bits ) && largest == MATH::PackUnsignedSmallFloat< MATH::Float64 >( 65535.0, bits ) );
            ASSERT_TRUE( 0 == MATH::PackUnsignedSmallFloat< MATH::Float64 >( -3.0, bits ) );
            ASSERT_TRUE( 0 == MATH::PackUnsignedSmallFloat< MATH::Float64 >( std::numeric_limits< MATH::Float64 >::quiet_NaN(), bits ) );
        }
        const MATH::Float32 rgb[ 3 ] = { 0.75f, 2.0f, 1.0f };
        ASSERT_TRUE( R11G11B10Word( SmallFloatCode( 14, 32, 6 ), SmallFloatCode( 16, 0, 6 ), SmallFloatCode( 15, 0, 5 ) ) == MATH::PackR11G11B10Float< MATH::Float32 >( rgb ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: a packed R11G11B10 word unpacks into its three components" )
    try
    {
        MATH::Float64 rgb[ 3 ] = { 1.0, 1.0, 1.0 };

        MATH::UnpackR11G11B10Float< MATH::Float64 >( R11G11B10Word( SmallFloatCode( 15, 0, 6 ),
                                                                    SmallFloatCode( 16, 0, 6 ),
                                                                    SmallFloatCode( 15, 0, 5 ) ), rgb );
        ASSERT_TRUE( 1.0 == rgb[ 0 ] && 2.0 == rgb[ 1 ] && 1.0 == rgb[ 2 ] );

        MATH::UnpackR11G11B10Float< MATH::Float64 >( 0, rgb );
        ASSERT_TRUE( 0.0 == rgb[ 0 ] && 0.0 == rgb[ 1 ] && 0.0 == rgb[ 2 ] );

        // the largest finite: 65024 for the 11 bit red and green, 64512 for the 10 bit blue
        MATH::UnpackR11G11B10Float< MATH::Float64 >( R11G11B10Word( SmallFloatCode( 30, 63, 6 ),
                                                                    SmallFloatCode( 30, 63, 6 ),
                                                                    SmallFloatCode( 30, 31, 5 ) ), rgb );
        ASSERT_TRUE( 65024.0 == rgb[ 0 ] && 65024.0 == rgb[ 1 ] && 64512.0 == rgb[ 2 ] );

        // 0.75 in every component: 32 of 64 mantissa steps for red and green, 16 of 32 for blue
        MATH::UnpackR11G11B10Float< MATH::Float64 >( R11G11B10Word( SmallFloatCode( 14, 32, 6 ),
                                                                    SmallFloatCode( 14, 32, 6 ),
                                                                    SmallFloatCode( 14, 16, 5 ) ), rgb );
        ASSERT_TRUE( 0.75 == rgb[ 0 ] && 0.75 == rgb[ 1 ] && 0.75 == rgb[ 2 ] );

        // a NaN in red and an infinity in blue, whose exponent 31 reaches bit 31
        MATH::UnpackR11G11B10Float< MATH::Float64 >( 0xF80007C1u, rgb );
        ASSERT_TRUE( rgb[ 0 ] != rgb[ 0 ] && 0.0 == rgb[ 1 ] && IsPositiveInfinity( rgb[ 2 ] ) );

        // a single bit stays within the component it belongs to
        MATH::UnpackR11G11B10Float< MATH::Float64 >( (MATH::UInt32) 1, rgb );
        ASSERT_TRUE( ldexp( 1.0, -20 ) == rgb[ 0 ] && 0.0 == rgb[ 1 ] && 0.0 == rgb[ 2 ] );
        MATH::UnpackR11G11B10Float< MATH::Float64 >( (MATH::UInt32) 1 << 11, rgb );
        ASSERT_TRUE( 0.0 == rgb[ 0 ] && ldexp( 1.0, -20 ) == rgb[ 1 ] && 0.0 == rgb[ 2 ] );
        MATH::UnpackR11G11B10Float< MATH::Float64 >( (MATH::UInt32) 1 << 22, rgb );
        ASSERT_TRUE( 0.0 == rgb[ 0 ] && 0.0 == rgb[ 1 ] && ldexp( 1.0, -19 ) == rgb[ 2 ] );

        MATH::Float32 rgb32[ 3 ] = { 0.0f, 0.0f, 0.0f };
        MATH::UnpackR11G11B10Float< MATH::Float32 >( R11G11B10Word( SmallFloatCode( 14, 32, 6 ),
                                                                    SmallFloatCode( 15, 0, 6 ),
                                                                    SmallFloatCode( 30, 31, 5 ) ), rgb32 );
        ASSERT_TRUE( 0.75f == rgb32[ 0 ] && 1.0f == rgb32[ 1 ] && 64512.0f == rgb32[ 2 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: every 11 bit and 10 bit code decodes to its reference value" )
    try
    {
        UInt32 failures = 0;
        for ( UInt32 code = 0; code < 0x800; ++code )
        {
            const MATH::Float64 value = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code, 6 );
            if ( 31 == ( code >> 6 ) )
            {
                if ( 0 == ( code & 0x3F ) )
                {
                    if ( !IsPositiveInfinity( value ) ) ++failures;
                }
                else if ( value == value ) ++failures;
            }
            else if ( value != ReferenceDecode( code, 6 ) ||
                      (MATH::Float64) MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( code, 6 ) != ReferenceDecode( code, 6 ) )
            {
                ++failures;
            }
        }
        for ( UInt32 code = 0; code < 0x400; ++code )
        {
            const MATH::Float64 value = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code, 5 );
            if ( 31 == ( code >> 5 ) )
            {
                if ( 0 == ( code & 0x1F ) )
                {
                    if ( !IsPositiveInfinity( value ) ) ++failures;
                }
                else if ( value == value ) ++failures;
            }
            else if ( value != ReferenceDecode( code, 5 ) ||
                      (MATH::Float64) MATH::UnpackUnsignedSmallFloat< MATH::Float32 >( code, 5 ) != ReferenceDecode( code, 5 ) )
            {
                ++failures;
            }
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: decoded values are never negative and never decrease with the code" )
    try
    {
        UInt32 failures = 0;
        for ( UInt32 code = 0; code + 1 < 0x800; ++code )
        {
            if ( 31 == ( ( code + 1 ) >> 6 ) ) break;        // infinity and NaN are outside the ordering
            const MATH::Float64 value = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code, 6 );
            const MATH::Float64 next = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code + 1, 6 );
            if ( value < 0.0 || next < value ) ++failures;
        }
        for ( UInt32 code = 0; code + 1 < 0x400; ++code )
        {
            if ( 31 == ( ( code + 1 ) >> 5 ) ) break;        // infinity and NaN are outside the ordering
            const MATH::Float64 value = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code, 5 );
            const MATH::Float64 next = MATH::UnpackUnsignedSmallFloat< MATH::Float64 >( code + 1, 5 );
            if ( value < 0.0 || next < value ) ++failures;
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PackingFunctions: exactly representable values survive a packed word round trip" )
    try
    {
        // red and green are 11 bit with 6 mantissa bits, blue is 10 bit with 5 mantissa bits and
        // carries the values of that format which fit its 5 mantissa bits
        // per row: the value, then the exponent and the mantissa of the code that carries it
        const MATH::Float64 rgValue[] = { 0.0, ldexp( 1.0, -20 ), 0.5, 1.0, 3.25, 1000.0, 65024.0 };
        const MATH::UInt32 rgExponent[] = { 0, 0, 14, 15, 16, 24, 30 };
        const MATH::UInt32 rgMantissa[] = { 0, 1, 0, 0, 40, 61, 63 };                  // 1: the smallest denormal, 63: the largest finite
        const MATH::Float64 blueValue[] = { 0.0, ldexp( 1.0, -19 ), 0.5, 1.0, 3.25, 64512.0, 0.0 };
        const MATH::UInt32 blueExponent[] = { 0, 0, 14, 15, 16, 30, 0 };
        const MATH::UInt32 blueMantissa[] = { 0, 1, 0, 0, 20, 31, 0 };

        UInt32 failures = 0;
        for ( UInt32 i = 0; i < sizeof( rgValue ) / sizeof( MATH::Float64 ); ++i )
        {
            MATH::Float64 rgb[ 3 ] = { -1.0, -1.0, -1.0 };
            MATH::UnpackR11G11B10Float< MATH::Float64 >( R11G11B10Word( SmallFloatCode( rgExponent[ i ], rgMantissa[ i ], 6 ),
                                                                        SmallFloatCode( rgExponent[ i ], rgMantissa[ i ], 6 ),
                                                                        SmallFloatCode( blueExponent[ i ], blueMantissa[ i ], 5 ) ), rgb );
            if ( rgValue[ i ] != rgb[ 0 ] || rgValue[ i ] != rgb[ 1 ] || blueValue[ i ] != rgb[ 2 ] ) ++failures;
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackingFunctions TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
