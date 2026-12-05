/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAllocationCounter.h"

#include "TestChainResample.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef GUCEF::vector< TQuaternion > TQuaternionVector;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

/** A repeatable pseudo random value in [-1, 1] */
static Float32
NextRandom( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return static_cast< Float32 >( ( state >> 8 ) & 0xFFFF ) / 32767.5f - 1.0f;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

/*-------------------------------------------------------------------------*/

/** The angle in degrees between two rotations, sign-insensitive */
static Float32
RotationDegrees( const TQuaternion& a, const TQuaternion& b )
{
    const TQuaternion d = a.Conjugate() * b;
    return 2.0f * atan2f( sqrtf( d.x * d.x + d.y * d.y + d.z * d.z ), fabsf( d.w ) ) * 180.0f / Pi;
}

/*-------------------------------------------------------------------------*/

/** The model rotation of the last joint of a chain of local rotations */
static TQuaternion
ChainProduct( const TQuaternionVector& locals )
{
    TQuaternion product;
    for ( size_t i=0; i<locals.size(); ++i )
        product = ( product * locals[ i ] ).Normalized();
    return product;
}

/*-------------------------------------------------------------------------*/

/** Local rotations about one axis or, with 'mixed', about random axes, of up to 'degrees' each */
static void
MakeChain( UInt32 count, Float32 degrees, bool mixed, UInt32 seed, TQuaternionVector& out )
{
    out.clear();
    UInt32 state = seed;
    for ( UInt32 i=0; i<count; ++i )
    {
        TVector axis( 0.0f, 0.0f, 1.0f );
        if ( mixed )
            axis = TVector( NextRandom( state ), NextRandom( state ), NextRandom( state ) + 0.01f );
        out.push_back( AxisAngle( axis, NextRandom( state ) * degrees * Pi / 180.0f ) );
    }
}

/*-------------------------------------------------------------------------*/

static bool
Resample( UInt32 sourceCount, UInt32 targetCount, const TQuaternionVector& source, TQuaternionVector& target )
{
    CChainResampler resampler;
    if ( !resampler.BuildUniform( sourceCount, targetCount ) )
        return false;
    target.assign( targetCount, TQuaternion() );
    resampler.Resample( &source[ 0 ], &target[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The worst error of the tip rotation over a few random mixed-axis chains */
static Float32
MixedTipError( UInt32 sourceCount, UInt32 targetCount, Float32 degrees )
{
    Float32 worst = 0.0f;
    for ( UInt32 seed=1; seed<=8; ++seed )
    {
        TQuaternionVector source;
        TQuaternionVector target;
        MakeChain( sourceCount, degrees, true, seed * 7919U, source );
        if ( !Resample( sourceCount, targetCount, source, target ) )
            return 180.0f;
        const Float32 error = RotationDegrees( ChainProduct( source ), ChainProduct( target ) );
        worst = error > worst ? error : worst;
    }
    return worst;
}

/*-------------------------------------------------------------------------*/

void
PerformChainResampleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChainResample: Equal counts at equal spacing are the identity" )
    try
    {
        CChainResampler resampler;
        ASSERT_TRUE( resampler.BuildUniform( 7, 7 ) );
        ASSERT_TRUE( resampler.IsIdentity() );
        TQuaternionVector source;
        TQuaternionVector target( 7 );
        MakeChain( 7, 40.0f, true, 11, source );
        resampler.Resample( &source[ 0 ], &target[ 0 ] );
        for ( UInt32 i=0; i<7; ++i )
            ASSERT_TRUE( RotationDegrees( source[ i ], target[ i ] ) < 1.0e-4f );

        // the weights are the identity too, so other fractions of the same count are not
        ASSERT_TRUE( fabsf( resampler.GetWeight( 3, 3 ) - 1.0f ) < 1.0e-6f );
        const Float32 a[] = { 0.0f, 0.5f, 1.0f };
        const Float32 b[] = { 0.0f, 0.2f, 1.0f };
        ASSERT_TRUE( resampler.Build( a, 3, b, 3 ) );
        ASSERT_FALSE( resampler.IsIdentity() );

        // a single joint takes the whole rotation
        ASSERT_TRUE( resampler.BuildUniform( 1, 1 ) );
        ASSERT_TRUE( resampler.IsIdentity() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainResample: Every source joint is shared out whole over the target joints" )
    try
    {
        const UInt32 counts[][ 2 ] = { { 12, 30 }, { 30, 8 }, { 5, 9 }, { 9, 4 }, { 1, 6 }, { 6, 1 } };
        for ( UInt32 c=0; c<sizeof( counts ) / sizeof( counts[ 0 ] ); ++c )
        {
            CChainResampler resampler;
            ASSERT_TRUE( resampler.BuildUniform( counts[ c ][ 0 ], counts[ c ][ 1 ] ) );
            ASSERT_TRUE( counts[ c ][ 0 ] == resampler.GetSourceCount() && counts[ c ][ 1 ] == resampler.GetTargetCount() );
            for ( UInt32 i=0; i<counts[ c ][ 0 ]; ++i )
            {
                Float32 sum = 0.0f;
                for ( UInt32 j=0; j<counts[ c ][ 1 ]; ++j )
                    sum += resampler.GetWeight( j, i );
                ASSERT_TRUE( fabsf( sum - 1.0f ) < 1.0e-5f );
            }
        }

        // uneven spacing and a repeated fraction (two joints at one place)
        const Float32 source[] = { 0.0f, 0.1f, 0.1f, 0.7f, 1.0f };
        const Float32 target[] = { 0.0f, 0.3f, 0.6f, 1.0f };
        CChainResampler resampler;
        ASSERT_TRUE( resampler.Build( source, 5, target, 4 ) );
        for ( UInt32 i=0; i<5; ++i )
        {
            Float32 sum = 0.0f;
            for ( UInt32 j=0; j<4; ++j )
                sum += resampler.GetWeight( j, i );
            ASSERT_TRUE( fabsf( sum - 1.0f ) < 1.0e-5f );
        }

        // invalid input is refused
        const Float32 descending[] = { 0.0f, 0.6f, 0.4f, 1.0f };
        const Float32 outside[] = { 0.0f, 1.5f };
        const Float32 notANumber[] = { 0.0f, sqrtf( -1.0f ) };
        ASSERT_FALSE( resampler.Build( descending, 4, target, 4 ) );
        ASSERT_FALSE( resampler.IsValid() );
        ASSERT_FALSE( resampler.Build( outside, 2, target, 4 ) );
        ASSERT_FALSE( resampler.Build( notANumber, 2, target, 4 ) );
        ASSERT_FALSE( resampler.Build( source, 0, target, 4 ) );
        ASSERT_FALSE( resampler.Build( GUCEF_NULL, 3, target, 4 ) );
        ASSERT_FALSE( resampler.BuildUniform( 3, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainResample: Planar bends of other counts keep the total angle and the tip direction" )
    try
    {
        const UInt32 counts[][ 2 ] = { { 12, 30 }, { 30, 8 }, { 5, 9 }, { 9, 4 }, { 4, 4 }, { 10, 12 }, { 3, 1 } };
        Float32 worst = 0.0f;
        for ( UInt32 c=0; c<sizeof( counts ) / sizeof( counts[ 0 ] ); ++c )
        {
            TQuaternionVector source;
            TQuaternionVector target;
            MakeChain( counts[ c ][ 0 ], 25.0f, false, 100 + c, source );
            ASSERT_TRUE( Resample( counts[ c ][ 0 ], counts[ c ][ 1 ], source, target ) );
            Float32 total = 0.0f;
            for ( size_t i=0; i<source.size(); ++i )
                total += CChainResampler::Log( source[ i ] ).z;
            Float32 resampled = 0.0f;
            for ( size_t j=0; j<target.size(); ++j )
            {
                const TVector v = CChainResampler::Log( target[ j ] );
                ASSERT_TRUE( fabsf( v.x ) < 1.0e-6f && fabsf( v.y ) < 1.0e-6f );
                resampled += v.z;
            }
            ASSERT_TRUE( fabsf( total - resampled ) < 1.0e-4f );

            // the direction of the tip: the model rotation of the last joint applied to the bone axis
            const TVector axis( 0.0f, 1.0f, 0.0f );
            const TVector a = ChainProduct( source ).Rotate( axis );
            const TVector b = ChainProduct( target ).Rotate( axis );
            const Float32 cosine = a.Dot( b );
            const Float32 degrees = acosf( cosine > 1.0f ? 1.0f : cosine ) * 180.0f / Pi;
            worst = degrees > worst ? degrees : worst;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestChainResample: planar bends: worst tip direction " << worst << " degrees" );
        ASSERT_TRUE( worst < 0.05f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainResample: Serpent chains 12 to 30 and 30 to 8 with mixed axes err in second order of the angle" )
    try
    {
        const UInt32 counts[][ 2 ] = { { 12, 30 }, { 30, 8 } };
        for ( UInt32 c=0; c<2; ++c )
        {
            const Float32 coarse = MixedTipError( counts[ c ][ 0 ], counts[ c ][ 1 ], 8.0f );
            const Float32 fine = MixedTipError( counts[ c ][ 0 ], counts[ c ][ 1 ], 4.0f );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestChainResample: " << counts[ c ][ 0 ] << " to " << counts[ c ][ 1 ] << " joints, mixed axes: tip error " <<
                       coarse << " degrees at 8 degrees per joint, " << fine << " at 4" );
            ASSERT_TRUE( coarse < 6.0f );
            // halving the angle per joint quarters the error (second order), with room for the higher orders
            ASSERT_TRUE( fine < 0.35f * coarse );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainResample: Arc fractions, log and exp, flags, and resampling without allocation" )
    try
    {
        const TVector points[] = { TVector( 0.0f, 0.0f, 0.0f ), TVector( 0.0f, 1.0f, 0.0f ), TVector( 0.0f, 1.0f, 3.0f ) };
        Float32 fractions[ 3 ];
        CChainResampler::ComputeArcFractions( points, 3, fractions );
        ASSERT_TRUE( 0.0f == fractions[ 0 ] && fabsf( fractions[ 1 ] - 0.25f ) < 1.0e-6f && 1.0f == fractions[ 2 ] );
        const TVector same[] = { TVector( 1.0f, 1.0f, 1.0f ), TVector( 1.0f, 1.0f, 1.0f ), TVector( 1.0f, 1.0f, 1.0f ) };
        CChainResampler::ComputeArcFractions( same, 3, fractions );
        ASSERT_TRUE( 0.0f == fractions[ 0 ] && fabsf( fractions[ 1 ] - 0.5f ) < 1.0e-6f && 1.0f == fractions[ 2 ] );

        // log and exp are inverse, also near the identity and near half a turn
        const Float32 angles[] = { 0.0f, 1.0e-6f, 0.3f, 2.0f, 3.14f };
        for ( UInt32 i=0; i<5; ++i )
        {
            const TQuaternion q = AxisAngle( TVector( 0.3f, -0.5f, 0.8f ), angles[ i ] );
            ASSERT_TRUE( RotationDegrees( q, CChainResampler::Exp( CChainResampler::Log( q ) ) ) < 1.0e-3f );
            const TQuaternion negated = TQuaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
            ASSERT_TRUE( fabsf( CChainResampler::Log( negated ).GetLength() - angles[ i ] ) < 1.0e-4f );
        }

        CChainResampler resampler;
        ASSERT_TRUE( resampler.BuildUniform( 3, 6 ) );
        UInt8 sourceFlags[ 3 ] = { 1, 0, 0 };
        UInt8 targetFlags[ 6 ] = { 0, 0, 0, 0, 0, 1 | 2 };
        resampler.ResampleFlags( sourceFlags, targetFlags, 1 );
        ASSERT_TRUE( 1 == targetFlags[ 0 ] && 0 == targetFlags[ 3 ] && 2 == targetFlags[ 5 ] );

        ASSERT_TRUE( resampler.BuildUniform( 12, 30 ) );
        TQuaternionVector source;
        TQuaternionVector target( 30 );
        MakeChain( 12, 20.0f, true, 5, source );
        StartCountingAllocations();
        for ( UInt32 i=0; i<100; ++i )
            resampler.Resample( &source[ 0 ], &target[ 0 ] );
        const UInt32 allocations = StopCountingAllocations();
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
