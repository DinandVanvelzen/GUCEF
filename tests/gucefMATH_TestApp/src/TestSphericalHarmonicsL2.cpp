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
#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#include "TestSphericalHarmonicsL2.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float64 g_pi = 3.14159265358979323846;

/*-------------------------------------------------------------------------*/

/** The i-th of n points of the Fibonacci sphere, a near uniform direction set */
static void
FibonacciDirection( UInt32 i, UInt32 n, Float32 ( &d )[ 3 ] )
{
    const Float64 golden = g_pi * ( 3.0 - sqrt( 5.0 ) );
    const Float64 z = 1.0 - 2.0 * ( (Float64) i + 0.5 ) / (Float64) n;
    const Float64 r = sqrt( 1.0 - z * z );
    d[ 0 ] = (Float32) ( r * cos( golden * i ) );
    d[ 1 ] = (Float32) ( r * sin( golden * i ) );
    d[ 2 ] = (Float32) z;
}

/*-------------------------------------------------------------------------*/

/** The projection of the radiance of one colour over the whole sphere, sampled on Fibonacci directions */
static void
ProjectUniform( CSphericalHarmonicsL2& sh, Float32 red, Float32 green, Float32 blue, UInt32 n )
{
    const Float32 weight = (Float32) ( 4.0 * g_pi / n );
    for ( UInt32 i=0; i<n; ++i )
    {
        Float32 d[ 3 ];
        FibonacciDirection( i, n, d );
        sh.AddRadiance( d[ 0 ], d[ 1 ], d[ 2 ], red, green, blue, weight );
    }
}

/*-------------------------------------------------------------------------*/

/** A rotation about the unit axis by 'angle', row-major, by Rodrigues' formula */
static void
MakeRotation( Float64 ax, Float64 ay, Float64 az, Float64 angle, Float32 ( &m )[ 9 ] )
{
    const Float64 length = sqrt( ax * ax + ay * ay + az * az );
    ax /= length; ay /= length; az /= length;
    const Float64 c = cos( angle ), s = sin( angle ), t = 1.0 - c;
    m[ 0 ] = (Float32) ( t * ax * ax + c );      m[ 1 ] = (Float32) ( t * ax * ay - s * az );  m[ 2 ] = (Float32) ( t * ax * az + s * ay );
    m[ 3 ] = (Float32) ( t * ax * ay + s * az ); m[ 4 ] = (Float32) ( t * ay * ay + c );       m[ 5 ] = (Float32) ( t * ay * az - s * ax );
    m[ 6 ] = (Float32) ( t * ax * az - s * ay ); m[ 7 ] = (Float32) ( t * ay * az + s * ax );  m[ 8 ] = (Float32) ( t * az * az + c );
}

/*-------------------------------------------------------------------------*/

static void
Transform( const Float32 ( &m )[ 9 ], const Float32 ( &v )[ 3 ], Float32 ( &out )[ 3 ] )
{
    for ( UInt32 r=0; r<3; ++r )
        out[ r ] = m[ r * 3 + 0 ] * v[ 0 ] + m[ r * 3 + 1 ] * v[ 1 ] + m[ r * 3 + 2 ] * v[ 2 ];
}

/*-------------------------------------------------------------------------*/

static void
Transpose( const Float32 ( &m )[ 9 ], Float32 ( &out )[ 9 ] )
{
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            out[ c * 3 + r ] = m[ r * 3 + c ];
}

/*-------------------------------------------------------------------------*/

/** Whether changing the basis of the projection of a few deltas gives the projection of the deltas in the new frame */
static bool
BasisChangeMatchesDeltas( const Float32 ( &m )[ 9 ] )
{
    const Float32 directions[ 4 ][ 3 ] = { { 0.3f, -0.5f, 0.8f }, { -0.9f, 0.1f, 0.2f }, { 0.0f, 0.0f, 1.0f }, { 0.4f, 0.4f, -0.8f } };
    const Float32 colours[ 4 ][ 3 ] = { { 1.0f, 0.5f, 0.25f }, { 0.1f, 2.0f, 0.0f }, { 3.0f, 3.0f, 3.0f }, { 0.0f, 0.2f, 1.0f } };

    CSphericalHarmonicsL2 source;
    CSphericalHarmonicsL2 expected;
    for ( UInt32 i=0; i<4; ++i )
    {
        Float32 mapped[ 3 ];
        Transform( m, directions[ i ], mapped );
        source.AddRadiance( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ], colours[ i ][ 0 ], colours[ i ][ 1 ], colours[ i ][ 2 ], 1.0f );
        expected.AddRadiance( mapped[ 0 ], mapped[ 1 ], mapped[ 2 ], colours[ i ][ 0 ], colours[ i ][ 1 ], colours[ i ][ 2 ], 1.0f );
    }
    return source.ChangeBasis( m ) && source.Equals( expected, 1e-4f, 1e-4f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSphericalHarmonicsL2Tests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SphericalHarmonicsL2" );

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: constant radiance gives the radiance as irradiance for every normal" )
    try
    {
        // the exact projection of a constant: only the coefficient of band 0
        CSphericalHarmonicsL2 exact;
        const Float32 radiance[ 3 ] = { 0.5f, 1.0f, 2.0f };
        for ( UInt32 c=0; c<3; ++c )
            exact.coefficients[ c * 9 ] = radiance[ c ] * (Float32) sqrt( 4.0 * g_pi );
        // the projection by sampling the sphere
        CSphericalHarmonicsL2 sampled;
        ProjectUniform( sampled, radiance[ 0 ], radiance[ 1 ], radiance[ 2 ], 4000 );

        bool allMatch = true;
        for ( UInt32 i=0; i<200; ++i )
        {
            Float32 n[ 3 ];
            FibonacciDirection( i, 200, n );
            Float32 e[ 3 ], s[ 3 ], r[ 3 ];
            exact.EvaluateIrradiance( n[ 0 ], n[ 1 ], n[ 2 ], e );
            sampled.EvaluateIrradiance( n[ 0 ], n[ 1 ], n[ 2 ], s );
            sampled.EvaluateRadiance( n[ 0 ], n[ 1 ], n[ 2 ], r );
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( fabsf( e[ c ] - radiance[ c ] ) > 1e-5f || fabsf( s[ c ] - radiance[ c ] ) > 0.01f || fabsf( r[ c ] - radiance[ c ] ) > 0.01f )
                    allMatch = false;
            }
        }
        ASSERT_TRUE( allMatch );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: a directional delta gives the clamped cosine within the band limit" )
    try
    {
        const Float32 axis[ 3 ] = { 0.36f, -0.48f, 0.8f };      // unit length
        CSphericalHarmonicsL2 sh;
        // radiance 1 with the solid angle pi: E / pi of a surface facing the delta is 1
        ASSERT_TRUE( sh.AddRadiance( axis[ 0 ], axis[ 1 ], axis[ 2 ], 1.0f, 1.0f, 1.0f, (Float32) g_pi ) );

        Float32 worst = 0.0f;
        for ( UInt32 i=0; i<1000; ++i )
        {
            Float32 n[ 3 ];
            FibonacciDirection( i, 1000, n );
            const Float32 cosine = n[ 0 ] * axis[ 0 ] + n[ 1 ] * axis[ 1 ] + n[ 2 ] * axis[ 2 ];
            const Float32 expected = cosine > 0.0f ? cosine : 0.0f;
            Float32 rgb[ 3 ];
            sh.EvaluateIrradiance( n[ 0 ], n[ 1 ], n[ 2 ], rgb );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 error = fabsf( rgb[ c ] - expected );
                if ( error > worst )
                    worst = error;
            }
            ASSERT_TRUE( rgb[ 0 ] == rgb[ 1 ] && rgb[ 1 ] == rgb[ 2 ] );
        }
        ASSERT_TRUE( worst < 0.1f );

        // a direction of length 0 is refused and changes nothing
        CSphericalHarmonicsL2 before = sh;
        ASSERT_FALSE( sh.AddRadiance( 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f ) );
        ASSERT_TRUE( sh.Equals( before, 0.0f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: the projection matches the orthonormal basis values" )
    try
    {
        CSphericalHarmonicsL2 sh;
        sh.AddRadiance( 0.0f, 0.0f, 1.0f, 1.0f, 2.0f, 3.0f, 1.0f );
        // Y00 = 0.282095, Y10 ( z ) = 0.488603 sqrt( 3 ) / sqrt( 3 ), Y20 = 0.315392 ( 3 z z - 1 )
        ASSERT_TRUE( fabsf( sh.coefficients[ 0 ] - 0.282095f ) < 1e-5f );
        ASSERT_TRUE( fabsf( sh.coefficients[ 2 ] - 0.488603f ) < 1e-5f );
        ASSERT_TRUE( fabsf( sh.coefficients[ 6 ] - 0.315392f * 2.0f ) < 1e-5f );
        ASSERT_TRUE( fabsf( sh.coefficients[ 9 + 0 ] - 2.0f * 0.282095f ) < 1e-5f );
        ASSERT_TRUE( fabsf( sh.coefficients[ 18 + 0 ] - 3.0f * 0.282095f ) < 1e-5f );
        ASSERT_TRUE( fabsf( sh.coefficients[ 1 ] ) < 1e-6f && fabsf( sh.coefficients[ 3 ] ) < 1e-6f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: basis changes map deltas to the transformed directions" )
    try
    {
        Float32 rotation[ 9 ];
        MakeRotation( 1.0, 2.0, -0.5, 1.1, rotation );
        ASSERT_TRUE( BasisChangeMatchesDeltas( rotation ) );

        // axis permutation ( x, y, z ) -> ( z, x, y ): a rotation
        const Float32 permutation[ 9 ] = { 0, 0, 1,  1, 0, 0,  0, 1, 0 };
        ASSERT_TRUE( BasisChangeMatchesDeltas( permutation ) );

        // mirroring and a handedness change
        const Float32 mirrorX[ 9 ] = { -1, 0, 0,  0, 1, 0,  0, 0, 1 };
        ASSERT_TRUE( BasisChangeMatchesDeltas( mirrorX ) );
        const Float32 swapYZ[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };
        ASSERT_TRUE( BasisChangeMatchesDeltas( swapYZ ) );
        const Float32 pointReflection[ 9 ] = { -1, 0, 0,  0, -1, 0,  0, 0, -1 };
        ASSERT_TRUE( BasisChangeMatchesDeltas( pointReflection ) );
        Float32 mirroredRotation[ 9 ];
        for ( UInt32 i=0; i<9; ++i )
            mirroredRotation[ i ] = -rotation[ i ];
        ASSERT_TRUE( BasisChangeMatchesDeltas( mirroredRotation ) );

        // the identity changes nothing
        const Float32 identity[ 9 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1 };
        CSphericalHarmonicsL2 sh;
        ProjectUniform( sh, 1.0f, 0.5f, 0.2f, 100 );
        sh.AddRadiance( 0.2f, 0.3f, 0.9f, 4.0f, 0.0f, 1.0f, 1.0f );
        CSphericalHarmonicsL2 copy = sh;
        ASSERT_TRUE( copy.ChangeBasis( identity ) && copy.Equals( sh, 1e-5f, 1e-5f ) );

        // there and back
        Float32 transposed[ 9 ];
        Transpose( mirroredRotation, transposed );
        ASSERT_TRUE( copy.ChangeBasis( mirroredRotation ) && copy.ChangeBasis( transposed ) && copy.Equals( sh, 1e-4f, 1e-4f ) );

        // the irradiance at a mapped normal is the same function in the new frame
        CSphericalHarmonicsL2 moved = sh;
        ASSERT_TRUE( moved.ChangeBasis( rotation ) );
        const Float32 normal[ 3 ] = { 0.6f, 0.0f, 0.8f };
        Float32 mappedNormal[ 3 ], a[ 3 ], b[ 3 ];
        Transform( rotation, normal, mappedNormal );
        sh.EvaluateIrradiance( normal[ 0 ], normal[ 1 ], normal[ 2 ], a );
        moved.EvaluateIrradiance( mappedNormal[ 0 ], mappedNormal[ 1 ], mappedNormal[ 2 ], b );
        ASSERT_TRUE( fabsf( a[ 0 ] - b[ 0 ] ) < 1e-4f && fabsf( a[ 1 ] - b[ 1 ] ) < 1e-4f && fabsf( a[ 2 ] - b[ 2 ] ) < 1e-4f );

        // a matrix that is not orthonormal is refused and changes nothing
        const Float32 scaled[ 9 ] = { 2, 0, 0,  0, 1, 0,  0, 0, 1 };
        const Float32 shear[ 9 ] = { 1, 0.5f, 0,  0, 1, 0,  0, 0, 1 };
        CSphericalHarmonicsL2 untouched = sh;
        ASSERT_FALSE( untouched.ChangeBasis( scaled ) );
        ASSERT_FALSE( untouched.ChangeBasis( shear ) );
        ASSERT_TRUE( untouched.Equals( sh, 0.0f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: the polynomial of the irradiance is the irradiance for every normal" )
    try
    {
        CSphericalHarmonicsL2 sh;
        for ( UInt32 i=0; i<CSphericalHarmonicsL2::CoefficientCount; ++i )
            sh.coefficients[ i ] = 0.3f + 0.7f * sinf( 1.7f * (Float32) i );
        Float32 constants[ 7 ][ 4 ];
        sh.GetIrradiancePolynomial( constants );
        ASSERT_TRUE( 0.0f == constants[ 6 ][ 3 ] );
        for ( UInt32 i=0; i<200; ++i )
        {
            const Float32 z = 1.0f - 2.0f * ( (Float32) i + 0.5f ) / 200.0f;
            const Float32 r = sqrtf( 1.0f - z * z );
            const Float32 x = r * cosf( 2.399963f * (Float32) i );
            const Float32 y = r * sinf( 2.399963f * (Float32) i );
            Float32 expected[ 3 ];
            sh.EvaluateIrradiance( x, y, z, expected );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 value = constants[ c ][ 0 ] * x + constants[ c ][ 1 ] * y + constants[ c ][ 2 ] * z + constants[ c ][ 3 ] +
                                      constants[ 3 + c ][ 0 ] * x * y + constants[ 3 + c ][ 1 ] * y * z + constants[ 3 + c ][ 2 ] * z * z + constants[ 3 + c ][ 3 ] * z * x +
                                      constants[ 6 ][ c ] * ( x * x - y * y );
                ASSERT_TRUE( fabsf( value - expected[ c ] ) < 1e-5f );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SphericalHarmonicsL2: add, scale and serialization round trip" )
    try
    {
        CSphericalHarmonicsL2 a, b;
        a.AddRadiance( 1.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f, 1.0f );
        b.AddRadiance( 0.0f, 1.0f, 0.0f, 3.0f, 2.0f, 1.0f, 1.0f );
        CSphericalHarmonicsL2 sum = a;
        sum.Add( b );
        CSphericalHarmonicsL2 both;
        both.AddRadiance( 1.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f, 1.0f );
        both.AddRadiance( 0.0f, 1.0f, 0.0f, 3.0f, 2.0f, 1.0f, 1.0f );
        ASSERT_TRUE( sum.Equals( both, 1e-6f, 1e-6f ) );
        CSphericalHarmonicsL2 doubled = a;
        doubled.Scale( 2.0f );
        CSphericalHarmonicsL2 twice = a;
        twice.Add( a );
        ASSERT_TRUE( doubled.Equals( twice, 0.0f, 0.0f ) );
        ASSERT_FALSE( a.Equals( b, 1e-6f, 1e-6f ) );

        CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode node( "probe", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( sum.Serialize( node, settings ) );
        ASSERT_TRUE( GUCEF_NULL != node.GetAttribute( "c0" ) && GUCEF_NULL != node.GetAttribute( "c26" ) && GUCEF_NULL == node.GetAttribute( "c27" ) );
        CSphericalHarmonicsL2 read;
        ASSERT_TRUE( read.Deserialize( node, settings ) );
        ASSERT_TRUE( read.Equals( sum, 0.0f, 0.0f ) );

        CORE::CDataNode partial( "probe", GUCEF_DATATYPE_OBJECT );
        partial.SetAttribute( "c0", CORE::CVariant( 1.0f ), false );
        CSphericalHarmonicsL2 unchanged = sum;
        ASSERT_FALSE( unchanged.Deserialize( partial, settings ) );
        ASSERT_TRUE( unchanged.Equals( sum, 0.0f, 0.0f ) );

        UInt8 bytes[ 108 ];
        sum.ToBytes( bytes );
        CSphericalHarmonicsL2 fromBytes;
        fromBytes.FromBytes( bytes );
        ASSERT_TRUE( fromBytes.Equals( sum, 0.0f, 0.0f ) );
        // little endian: the first float is coefficient 0
        UInt32 bits = 0;
        memcpy( &bits, &sum.coefficients[ 0 ], 4 );
        ASSERT_TRUE( bytes[ 0 ] == ( bits & 0xFF ) && bytes[ 3 ] == ( ( bits >> 24 ) & 0xFF ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
