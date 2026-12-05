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
#include <string.h>

#include <limits>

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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestAllocationCounter.h"

#include "TestTracks.h"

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

typedef MATH::TFloat32Quaternion TQuat;
typedef MATH::TFloat32Vector3D TVec;

static const Float32 Pi = 3.14159265358979323846f;

/*-------------------------------------------------------------------------*/

static TQuat
AboutY( Float32 degrees )
{
    const Float32 half = degrees * Pi / 360.0f;
    return TQuat::FromXYZW( 0.0f, sinf( half ), 0.0f, cosf( half ) );
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabsf( a - b ) <= tolerance;
}

static bool
Near( const TVec& a, const TVec& b, Float32 tolerance = 1.0e-5f )
{
    return Near( a.x, b.x, tolerance ) && Near( a.y, b.y, tolerance ) && Near( a.z, b.z, tolerance );
}

/** Component by component, so the sign counts */
static bool
NearComponents( const TQuat& a, const TQuat& b, Float32 tolerance = 1.0e-5f )
{
    return Near( a.x, b.x, tolerance ) && Near( a.y, b.y, tolerance ) && Near( a.z, b.z, tolerance ) && Near( a.w, b.w, tolerance );
}

static bool
SameRotation( const TQuat& a, const TQuat& b )
{
    return fabsf( fabsf( a.Dot( b ) ) - 1.0f ) < 1.0e-5f;
}

/*-------------------------------------------------------------------------*/

/** Deterministic values in [ 0, 1 ] */
static Float32
Random( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return static_cast< Float32 >( ( state >> 8 ) & 0xFFFFU ) / 65535.0f;
}

/*-------------------------------------------------------------------------*/

static TQuat
RandomRotation( UInt32& state )
{
    for ( ;; )
    {
        const Float32 x = Random( state ) * 2.0f - 1.0f;
        const Float32 y = Random( state ) * 2.0f - 1.0f;
        const Float32 z = Random( state ) * 2.0f - 1.0f;
        const Float32 w = Random( state ) * 2.0f - 1.0f;
        const TQuat q = TQuat::FromXYZW( x, y, z, w );
        if ( q.Dot( q ) > 0.01f )
            return q.Normalized();
    }
}

/*-------------------------------------------------------------------------*/

/** Tracks of every encoding with 'count' keys over uneven times */
static void
MakeRandomTracks( UInt32 count, GUCEF::vector< CRotationTrack >& rotations, GUCEF::vector< CVectorTrack >& vectors, GUCEF::vector< CScalarTrack >& scalars )
{
    UInt32 state = 7;
    GUCEF::vector< Float32 > times;
    GUCEF::vector< TQuat > q;
    GUCEF::vector< TQuat > qt;
    GUCEF::vector< TVec > v;
    GUCEF::vector< TVec > vt;
    GUCEF::vector< Float32 > s;
    GUCEF::vector< Float32 > st;
    Float32 time = 0.05f;
    for ( UInt32 i=0; i<count; ++i )
    {
        times.push_back( time );
        time += 0.01f + 0.1f * Random( state );
        q.push_back( RandomRotation( state ) );
        qt.push_back( RandomRotation( state ) );
        v.push_back( TVec( Random( state ), Random( state ), Random( state ) ) );
        vt.push_back( TVec( Random( state ), Random( state ), Random( state ) ) );
        s.push_back( Random( state ) );
        st.push_back( Random( state ) );
    }

    rotations.resize( 5 );
    vectors.resize( 5 );
    scalars.resize( 6 );
    rotations[ 0 ].SetConstant( q[ 0 ] );
    rotations[ 1 ].SetUniform( 30.0f, &q[ 0 ], count );
    rotations[ 2 ].SetKeyedLinear( &times[ 0 ], &q[ 0 ], count );
    rotations[ 3 ].SetKeyedStep( &times[ 0 ], &q[ 0 ], count );
    rotations[ 4 ].SetKeyedCubic( &times[ 0 ], &qt[ 0 ], &q[ 0 ], &qt[ 0 ], count );
    vectors[ 0 ].SetConstant( v[ 0 ] );
    vectors[ 1 ].SetUniform( 30.0f, &v[ 0 ], count );
    vectors[ 2 ].SetKeyedLinear( &times[ 0 ], &v[ 0 ], count );
    vectors[ 3 ].SetKeyedStep( &times[ 0 ], &v[ 0 ], count );
    vectors[ 4 ].SetKeyedCubic( &times[ 0 ], &vt[ 0 ], &v[ 0 ], &vt[ 0 ], count );
    scalars[ 0 ].SetConstant( s[ 0 ] );
    scalars[ 1 ].SetUniform( 30.0f, &s[ 0 ], count );
    scalars[ 2 ].SetKeyedLinear( &times[ 0 ], &s[ 0 ], count );
    scalars[ 3 ].SetKeyedStep( &times[ 0 ], &s[ 0 ], count );
    scalars[ 4 ].SetKeyedCubic( &times[ 0 ], &st[ 0 ], &s[ 0 ], &st[ 0 ], count );
    CScalarTrack::TCurve curve;
    for ( UInt32 i=0; i<count; ++i )
        curve.AddKey( times[ i ], s[ i ] );
    scalars[ 5 ].SetCurve( curve );
}

/*-------------------------------------------------------------------------*/

/** Forward playback, then backward, then jumps */
static Float32
SequenceTime( UInt32 step, Float32 end, UInt32& state, Float32& current )
{
    if ( step < 200 )
        current += 0.4f * end / 100.0f;
    else
    if ( step < 400 )
        current -= 0.4f * end / 100.0f;
    else
        current = Random( state ) * ( end + 0.4f ) - 0.2f;
    return current;
}

/*-------------------------------------------------------------------------*/

/** A clip of 70 uniform rotation tracks, a translation, a scale, a scalar curve, root motion, events and markers */
static bool
BuildPlaybackClip( CAnimationClip& clip, UInt32 boneCount )
{
    UInt32 state = 99;
    clip.GetInfo().name = "playback";
    clip.GetInfo().duration = 2.0f;
    clip.GetInfo().frameRate = 30.0f;
    clip.GetInfo().loop = true;
    const UInt32 frames = 61;
    GUCEF::vector< TQuat > rotations( frames );
    GUCEF::vector< TVec > translations( frames );
    GUCEF::vector< Float32 > scalars( frames );
    GUCEF::vector< Float32 > xz( 2*frames );
    GUCEF::vector< Float32 > yaw( frames );
    bool ok = true;
    for ( UInt32 bone=0; bone<boneCount; ++bone )
    {
        const TQuat start = RandomRotation( state );
        for ( UInt32 f=0; f<frames; ++f )
        {
            rotations[ f ] = start * AboutY( static_cast< Float32 >( f ) );
            translations[ f ] = TVec( Random( state ), Random( state ), Random( state ) );
            scalars[ f ] = Random( state );
            xz[ 2*f ] = 0.0f;
            xz[ 2*f+1 ] = 0.05f * static_cast< Float32 >( f );
            yaw[ f ] = 0.01f * static_cast< Float32 >( f );
        }
        CORE::CString name = CORE::CString( "bone" ) + CORE::ToString( bone );
        CRotationTrack rotation;
        ok = ok && rotation.SetUniform( 30.0f, &rotations[ 0 ], frames ) && clip.AddRotationTrack( name, rotation );
        if ( 0 == bone )
        {
            CVectorTrack translation;
            ok = ok && translation.SetUniform( 30.0f, &translations[ 0 ], frames ) && clip.AddTranslationTrack( name, translation );
            const Float32 times[ 3 ] = { 0.0f, 1.0f, 2.0f };
            const TVec values[ 3 ] = { TVec( 1.0f, 1.0f, 1.0f ), TVec( 2.0f, 2.0f, 2.0f ), TVec( 1.0f, 1.0f, 1.0f ) };
            CVectorTrack scale;
            ok = ok && scale.SetKeyedLinear( times, values, 3 ) && clip.AddScaleTrack( name, scale );
            CScalarTrack::TCurve curve;
            curve.AddKey( 0.0f, 0.0f );
            curve.AddKey( 1.0f, 1.0f );
            curve.AddKey( 2.0f, 0.0f );
            CScalarTrack scalar;
            ok = ok && scalar.SetCurve( curve ) && clip.AddScalarTrack( "blink", scalar );
        }
    }
    ok = ok && clip.GetRootMotion().Set( 30.0f, frames, &xz[ 0 ], GUCEF_NULL, &yaw[ 0 ], CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW );
    ok = ok && clip.GetEvents().AddEvent( 0.5f, "footstep", 0 ) && clip.GetEvents().AddEvent( 1.5f, "footstep", 1, 0.0f, "gravel" );
    ok = ok && clip.GetSyncMarkers().AddMarker( 0.5f, "LeftFootDown" ) && clip.GetSyncMarkers().AddMarker( 1.5f, "RightFootDown" );
    return ok && clip.Validate();
}

/*-------------------------------------------------------------------------*/

static Float64
TicksToMicroseconds( UInt64 ticks, UInt32 iterations )
{
    return static_cast< Float64 >( ticks ) * 1000000.0 / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / iterations;
}

/*-------------------------------------------------------------------------*/

static void
PerformSamplingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Tracks: Constant, empty and invalid tracks" )
    try
    {
        CRotationTrack rotation;
        CVectorTrack vector;
        CScalarTrack scalar;
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( rotation, 1.0f ), TQuat() ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 1.0f ), TVec( 0.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( 0.0f == CTrackSampler::SampleScalar( scalar, 1.0f ) );

        ASSERT_TRUE( rotation.SetConstant( TQuat::FromXYZW( 0.0f, 2.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( vector.SetConstant( TVec( 1.0f, 2.0f, 3.0f ) ) );
        ASSERT_TRUE( scalar.SetConstant( 4.0f ) );
        ASSERT_TRUE( 1 == rotation.GetKeyCount() && 1 == vector.GetKeyCount() && 1 == scalar.GetKeyCount() );
        ASSERT_TRUE( NearComponents( CTrackSampler::SampleRotation( rotation, -5.0f ), TQuat::FromXYZW( 0.0f, 1.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 100.0f ), TVec( 1.0f, 2.0f, 3.0f ) ) );
        ASSERT_TRUE( 4.0f == CTrackSampler::SampleScalar( scalar, 100.0f ) );

        // refused input leaves the track as it was
        const Float32 nan = std::numeric_limits< Float32 >::quiet_NaN();
        const Float32 backwards[ 2 ] = { 1.0f, 0.5f };
        const Float32 twice[ 2 ] = { 1.0f, 1.0f };
        const Float32 negative[ 2 ] = { -1.0f, 1.0f };
        const Float32 good[ 2 ] = { 0.0f, 1.0f };
        const TQuat quats[ 2 ] = { TQuat(), AboutY( 10.0f ) };
        const TQuat zero[ 2 ] = { TQuat(), TQuat::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ) };
        const TVec bad[ 2 ] = { TVec( 0.0f, 0.0f, 0.0f ), TVec( nan, 0.0f, 0.0f ) };
        const Float32 badScalars[ 2 ] = { 0.0f, nan };
        ASSERT_FALSE( rotation.SetKeyedLinear( backwards, quats, 2 ) );
        ASSERT_FALSE( rotation.SetKeyedLinear( twice, quats, 2 ) );
        ASSERT_FALSE( rotation.SetKeyedStep( negative, quats, 2 ) );
        ASSERT_FALSE( rotation.SetKeyedLinear( good, zero, 2 ) );
        ASSERT_FALSE( rotation.SetUniform( 0.0f, quats, 2 ) );
        ASSERT_FALSE( rotation.SetUniform( 30.0f, quats, 0 ) );
        ASSERT_FALSE( rotation.SetKeyedCubic( good, GUCEF_NULL, quats, quats, 2 ) );
        ASSERT_FALSE( vector.SetKeyedLinear( good, bad, 2 ) );
        ASSERT_FALSE( scalar.SetUniform( 30.0f, badScalars, 2 ) );
        ASSERT_FALSE( scalar.SetCurve( CScalarTrack::TCurve() ) );
        ASSERT_TRUE( ANIMATIONTRACKENCODING_CONSTANT == rotation.GetEncoding() && 1 == rotation.GetKeyCount() );
        ASSERT_TRUE( ANIMATIONTRACKENCODING_CONSTANT == vector.GetEncoding() && 1 == vector.GetKeyCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tracks: Uniform, linear and step keys, clamped outside their range" )
    try
    {
        const TVec values[ 3 ] = { TVec( 0.0f, 0.0f, 0.0f ), TVec( 2.0f, 4.0f, 6.0f ), TVec( 4.0f, 4.0f, 4.0f ) };
        CVectorTrack uniform;
        ASSERT_TRUE( uniform.SetUniform( 10.0f, values, 3 ) );
        ASSERT_TRUE( Near( uniform.GetEndTime(), 0.2f ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, 0.05f ), TVec( 1.0f, 2.0f, 3.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, 0.1f ), values[ 1 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, 0.15f ), TVec( 3.0f, 4.0f, 5.0f ), 1.0e-4f ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, -1.0f ), values[ 0 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, 9.0f ), values[ 2 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( uniform, std::numeric_limits< Float32 >::quiet_NaN() ), values[ 0 ] ) );

        const Float32 times[ 3 ] = { 1.0f, 2.0f, 4.0f };
        CVectorTrack linear;
        CVectorTrack step;
        ASSERT_TRUE( linear.SetKeyedLinear( times, values, 3 ) && step.SetKeyedStep( times, values, 3 ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( linear, 1.5f ), TVec( 1.0f, 2.0f, 3.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( linear, 3.0f ), TVec( 3.0f, 4.0f, 5.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( linear, 0.0f ), values[ 0 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( linear, 5.0f ), values[ 2 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( step, 1.999f ), values[ 0 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( step, 2.0f ), values[ 1 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( step, 3.999f ), values[ 1 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( step, 4.0f ), values[ 2 ] ) );

        // linear rotation keys with slerp, the glTF rule: constant angular speed
        const TQuat rotations[ 2 ] = { AboutY( 0.0f ), AboutY( 120.0f ) };
        CRotationTrack rotation;
        ASSERT_TRUE( rotation.SetKeyedLinear( times, rotations, 2 ) );
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( rotation, 1.25f, ROTATIONBLENDMODE_SLERP ), AboutY( 30.0f ) ) );
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( rotation, 1.5f ), AboutY( 60.0f ) ) );

        const Float32 scalarValues[ 3 ] = { 1.0f, 3.0f, -1.0f };
        CScalarTrack scalar;
        ASSERT_TRUE( scalar.SetKeyedLinear( times, scalarValues, 3 ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleScalar( scalar, 3.0f ), 1.0f ) );
        ASSERT_TRUE( scalar.SetKeyedStep( times, scalarValues, 3 ) );
        ASSERT_TRUE( 3.0f == CTrackSampler::SampleScalar( scalar, 3.0f ) );
        ASSERT_TRUE( scalar.SetUniform( 2.0f, scalarValues, 3 ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleScalar( scalar, 0.25f ), 2.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tracks: Cubic keys give the reference values of the glTF cubic spline" )
    try
    {
        // keys at t = 1 and t = 3, so the tangents are scaled by a spacing of 2
        const Float32 times[ 2 ] = { 1.0f, 3.0f };
        const TVec values[ 2 ] = { TVec( 0.0f, 0.0f, 0.0f ), TVec( 2.0f, 4.0f, 0.0f ) };
        const TVec in[ 2 ] = { TVec( 9.0f, 9.0f, 9.0f ), TVec( 3.0f, 0.0f, 0.0f ) };
        const TVec out[ 2 ] = { TVec( 1.0f, 0.0f, 0.0f ), TVec( 9.0f, 9.0f, 9.0f ) };
        CVectorTrack vector;
        ASSERT_TRUE( vector.SetKeyedCubic( times, in, values, out, 2 ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 1.5f ), TVec( 0.3125f, 0.625f, 0.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 2.0f ), TVec( 0.5f, 2.0f, 0.0f ) ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 1.0f ), values[ 0 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 3.0f ), values[ 1 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 0.0f ), values[ 0 ] ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleVector( vector, 7.0f ), values[ 1 ] ) );

        // the same keys as a scalar track with free tangents
        const Float32 scalarValues[ 2 ] = { 0.0f, 2.0f };
        const Float32 scalarIn[ 2 ] = { 9.0f, 3.0f };
        const Float32 scalarOut[ 2 ] = { 1.0f, 9.0f };
        CScalarTrack scalar;
        ASSERT_TRUE( scalar.SetKeyedCubic( times, scalarIn, scalarValues, scalarOut, 2 ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleScalar( scalar, 1.5f ), 0.3125f ) );
        ASSERT_TRUE( Near( CTrackSampler::SampleScalar( scalar, 2.0f ), 0.5f ) );
        ASSERT_TRUE( Near( scalar.GetStartTime(), 1.0f ) && Near( scalar.GetEndTime(), 3.0f ) && 2 == scalar.GetKeyCount() );

        // rotations: Hermite per component, then normalised
        const TQuat rotations[ 2 ] = { TQuat(), AboutY( 90.0f ) };
        const TQuat none[ 2 ] = { TQuat::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ), TQuat::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ) };
        CRotationTrack rotation;
        ASSERT_TRUE( rotation.SetKeyedCubic( times, none, rotations, none, 2 ) );
        ASSERT_TRUE( NearComponents( CTrackSampler::SampleRotation( rotation, 2.0f ), TQuat::FromXYZW( 0.0f, 0.38268343f, 0.0f, 0.92387953f ) ) );

        const TQuat tangentOut[ 2 ] = { TQuat::FromXYZW( 0.0f, 0.5f, 0.0f, 0.0f ), none[ 1 ] };
        ASSERT_TRUE( rotation.SetKeyedCubic( times, none, rotations, tangentOut, 2 ) );
        // y = 0.5 * sin 45 + 0.25 * 0.5, w = 0.5 + 0.5 * cos 45
        const Float32 y = 0.35355339f + 0.125f;
        const Float32 w = 0.85355339f;
        const Float32 length = sqrtf( y*y + w*w );
        ASSERT_TRUE( NearComponents( CTrackSampler::SampleRotation( rotation, 2.0f ), TQuat::FromXYZW( 0.0f, y/length, 0.0f, w/length ) ) );

        // the signs of cubic keys are kept: a negated second key takes the long way, as glTF defines
        const TQuat negated[ 2 ] = { rotations[ 0 ], -rotations[ 1 ] };
        ASSERT_TRUE( rotation.SetKeyedCubic( times, none, negated, none, 2 ) );
        ASSERT_TRUE( rotation.GetValues()[ 1 ] == negated[ 1 ] );
        const Float32 ny = -0.35355339f;
        const Float32 nw = 0.5f - 0.35355339f;
        const Float32 nlength = sqrtf( ny*ny + nw*nw );
        ASSERT_TRUE( NearComponents( CTrackSampler::SampleRotation( rotation, 2.0f ), TQuat::FromXYZW( 0.0f, ny/nlength, 0.0f, nw/nlength ) ) );
        ASSERT_TRUE( NearComponents( CTrackSampler::SampleRotation( rotation, 3.0f ), negated[ 1 ] ) );

        // authored curves keep the tangent modes of gucefMATH curves
        CScalarTrack::TCurve curve;
        curve.AddKey( 0.0f, 0.0f );
        curve.AddKey( 1.0f, 1.0f );
        curve.AddKey( 2.0f, 4.0f );
        ASSERT_TRUE( scalar.SetCurve( curve ) );
        for ( UInt32 i=0; i<=20; ++i )
            ASSERT_TRUE( CTrackSampler::SampleScalar( scalar, 0.1f * i ) == curve.Evaluate( 0.1f * i ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tracks: Uniform and linear rotations stay in one hemisphere, wrapped times" )
    try
    {
        const TQuat values[ 3 ] = { AboutY( 10.0f ), -AboutY( 30.0f ), AboutY( 50.0f ) };
        const Float32 times[ 3 ] = { 0.0f, 1.0f, 2.0f };
        CRotationTrack uniform;
        CRotationTrack linear;
        CRotationTrack step;
        ASSERT_TRUE( uniform.SetUniform( 1.0f, values, 3 ) && linear.SetKeyedLinear( times, values, 3 ) && step.SetKeyedStep( times, values, 3 ) );
        for ( UInt32 i=1; i<3; ++i )
        {
            ASSERT_TRUE( uniform.GetValues()[ i-1 ].Dot( uniform.GetValues()[ i ] ) >= 0.0f );
            ASSERT_TRUE( linear.GetValues()[ i-1 ].Dot( linear.GetValues()[ i ] ) >= 0.0f );
        }
        ASSERT_TRUE( step.GetValues()[ 1 ] == values[ 1 ] );
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( uniform, 0.5f ), AboutY( 20.0f ) ) );
        ASSERT_TRUE( SameRotation( CTrackSampler::SampleRotation( linear, 1.5f ), AboutY( 40.0f ) ) );

        // between keys the sampler gives TQuat::Nlerp of the keys bit for bit
        UInt32 state = 77;
        UInt32 different = 0;
        for ( UInt32 i=0; i<5000; ++i )
        {
            const TQuat keys[ 2 ] = { RandomRotation( state ), RandomRotation( state ) };
            CRotationTrack pair;
            if ( !pair.SetUniform( 1.0f, keys, 2 ) )
                ++different;
            const Float32 u = 0.001f + 0.998f * Random( state );
            const TQuat expected = TQuat::Nlerp( pair.GetValues()[ 0 ], pair.GetValues()[ 1 ], u );
            const TQuat actual = CTrackSampler::SampleRotation( pair, u );
            if ( 0 != memcmp( &expected, &actual, sizeof( TQuat ) ) )
                ++different;
        }
        ASSERT_TRUE( 0 == different );

        ASSERT_TRUE( Near( CTrackSampler::WrapTime( 2.5, 2.0f, ANIMATIONLOOPMODE_LOOP ), 0.5f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( -0.5, 2.0f, ANIMATIONLOOPMODE_LOOP ), 1.5f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( 4.0, 2.0f, ANIMATIONLOOPMODE_LOOP ), 0.0f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( 2.5, 2.0f, ANIMATIONLOOPMODE_PINGPONG ), 1.5f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( -0.5, 2.0f, ANIMATIONLOOPMODE_PINGPONG ), 0.5f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( 4.5, 2.0f, ANIMATIONLOOPMODE_PINGPONG ), 0.5f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( 2.5, 2.0f, ANIMATIONLOOPMODE_ONCE ), 2.0f ) );
        ASSERT_TRUE( Near( CTrackSampler::WrapTime( -2.5, 2.0f, ANIMATIONLOOPMODE_CLAMPFOREVER ), 0.0f ) );
        ASSERT_TRUE( 0.0f == CTrackSampler::WrapTime( 2.5, 0.0f, ANIMATIONLOOPMODE_LOOP ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tracks: Sampling with a cursor equals sampling without, forward, backward and jumping" )
    try
    {
        GUCEF::vector< CRotationTrack > rotations;
        GUCEF::vector< CVectorTrack > vectors;
        GUCEF::vector< CScalarTrack > scalars;
        MakeRandomTracks( 64, rotations, vectors, scalars );

        bool same = true;
        for ( UInt32 t=0; t<6; ++t )
        {
            const Float32 end = scalars[ t ].GetEndTime() > 1.0f ? scalars[ t ].GetEndTime() : 2.2f;
            UInt32 state = 3 + t;
            Float32 current = 0.0f;
            UInt32 rotationCursor = 0;
            UInt32 vectorCursor = 0;
            UInt32 scalarCursor = 12345;     // a cursor out of range is harmless
            for ( UInt32 step=0; step<1000; ++step )
            {
                const Float32 time = SequenceTime( step, end, state, current );
                if ( t < 5 )
                {
                    same = same && CTrackSampler::SampleRotation( rotations[ t ], time, rotationCursor ) == CTrackSampler::SampleRotation( rotations[ t ], time );
                    const TVec a = CTrackSampler::SampleVector( vectors[ t ], time, vectorCursor );
                    const TVec b = CTrackSampler::SampleVector( vectors[ t ], time );
                    same = same && a.x == b.x && a.y == b.y && a.z == b.z;
                }
                same = same && CTrackSampler::SampleScalar( scalars[ t ], time, scalarCursor ) == CTrackSampler::SampleScalar( scalars[ t ], time );
            }
        }
        ASSERT_TRUE( same );

        // the segment against a linear search
        const Float32* times = rotations[ 2 ].GetTimes();
        const UInt32 count = rotations[ 2 ].GetKeyCount();
        UInt32 state = 41;
        UInt32 cursor = 0;
        bool found = true;
        for ( UInt32 i=0; i<2000; ++i )
        {
            const Float32 time = 0 == i % 5 ? times[ i % count ] : Random( state ) * ( times[ count-1 ] + 0.5f );
            UInt32 expected = 0;
            while ( expected + 2 < count && times[ expected+1 ] <= time )
                ++expected;
            found = found && expected == CTrackSampler::FindSegment( times, count, time, cursor ) && expected == cursor;
        }
        ASSERT_TRUE( found );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformClipDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "NameTable: Ids are stable, distinct and readable" )
    try
    {
        CAnimationNameTable table;
        ASSERT_TRUE( 0 == table.GetCount() );
        ASSERT_TRUE( CAnimationNameTable::InvalidId == table.GetOrAddId( CORE::CString() ) );
        const UInt32 first = table.GetOrAddId( "footstep" );
        const CORE::CString& name = table.GetName( first );
        ASSERT_TRUE( CAnimationNameTable::InvalidId != first );
        ASSERT_TRUE( CAnimationNameTable::InvalidId == table.FindId( "fire" ) );
        // enough names for several blocks
        for ( UInt32 i=0; i<1000; ++i )
            table.GetOrAddId( CORE::CString( "name" ) + CORE::ToString( i ) );
        ASSERT_TRUE( 1001 == table.GetCount() );
        ASSERT_TRUE( first == table.GetOrAddId( "footstep" ) && first == table.FindId( "footstep" ) );
        ASSERT_TRUE( name == CORE::CString( "footstep" ) );
        ASSERT_TRUE( table.GetName( table.FindId( "name999" ) ) == CORE::CString( "name999" ) );
        ASSERT_TRUE( table.GetName( CAnimationNameTable::InvalidId ).IsNULLOrEmpty() && table.GetName( 5000 ).IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Events, sync markers and root motion: Order, payloads and sampling" )
    try
    {
        CAnimationEventTrack events;
        ASSERT_TRUE( events.AddEvent( 1.0f, "sound", 0, 0.5f, "gravel" ) );
        ASSERT_TRUE( events.AddEvent( 0.25f, "footstep", 1 ) );
        ASSERT_TRUE( events.AddEvent( 1.0f, "footstep", 2 ) );
        ASSERT_TRUE( events.AddEvent( 0.5f, "sound", 0, 0.0f, "gravel" ) );
        ASSERT_FALSE( events.AddEvent( -1.0f, "footstep" ) );
        ASSERT_FALSE( events.AddEvent( 1.0f, CORE::CString() ) );
        ASSERT_TRUE( 4 == events.GetEventCount() );
        ASSERT_TRUE( 0.25f == events.GetTimes()[ 0 ] && 0.5f == events.GetTimes()[ 1 ] && 1.0f == events.GetTimes()[ 3 ] );
        ASSERT_TRUE( events.GetEventName( 2 ) == CORE::CString( "sound" ) && events.GetEventName( 3 ) == CORE::CString( "footstep" ) );
        ASSERT_TRUE( events.GetEvent( 0 ).id == events.GetEvent( 3 ).id && events.GetEvent( 0 ).id != events.GetEvent( 1 ).id );
        ASSERT_TRUE( events.GetEventString( 2 ) == CORE::CString( "gravel" ) && events.GetEvent( 1 ).stringIndex == events.GetEvent( 2 ).stringIndex );
        ASSERT_TRUE( events.GetEventString( 0 ).IsNULLOrEmpty() && -1 == events.GetEvent( 0 ).stringIndex );
        ASSERT_TRUE( 0.5f == events.GetEvent( 2 ).floatValue && 2 == events.GetEvent( 3 ).intValue );

        CSyncMarkerTrack markers;
        ASSERT_TRUE( markers.AddMarker( 0.8f, "RightFootDown" ) && markers.AddMarker( 0.2f, "LeftFootDown" ) );
        ASSERT_FALSE( markers.AddMarker( 0.2f, CORE::CString() ) );
        ASSERT_TRUE( 2 == markers.GetMarkerCount() && markers.GetMarkerName( 0 ) == CORE::CString( "LeftFootDown" ) );

        CRootMotionTrack root;
        ASSERT_TRUE( root.IsEmpty() && 0.0f == root.Sample( 1.0f ).x );
        const Float32 xz[ 6 ] = { 0.0f, 0.0f, 1.0f, 2.0f, 3.0f, 4.0f };
        const Float32 yaw[ 3 ] = { 0.0f, 4.0f, 8.0f };
        ASSERT_FALSE( root.Set( 2.0f, 3, xz, GUCEF_NULL, yaw, 0 ) );
        ASSERT_FALSE( root.Set( 2.0f, 3, GUCEF_NULL, GUCEF_NULL, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
        ASSERT_TRUE( root.Set( 2.0f, 3, xz, GUCEF_NULL, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) );
        ASSERT_TRUE( Near( root.GetDuration(), 1.0f ) );
        const SRootMotionSample sample = root.Sample( 0.75f );
        ASSERT_TRUE( Near( sample.x, 2.0f ) && Near( sample.z, 3.0f ) && Near( sample.yaw, 6.0f ) && 0.0f == sample.y );
        ASSERT_TRUE( Near( root.Sample( -1.0f ).yaw, 0.0f ) && Near( root.Sample( 5.0f ).yaw, 8.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EventCollector: Windows, loop wraps, ping-pong turns and end stops fire every time once" )
    try
    {
        const Float32 times[ 5 ] = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f };
        UInt32 found[ 32 ];

        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectWindow( times, 5, 0.25, 0.75, false, found, 32 ) && 2 == found[ 0 ] && 3 == found[ 1 ] );
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectWindow( times, 5, 0.75, 0.25, false, found, 32 ) && 2 == found[ 0 ] && 1 == found[ 1 ] );
        ASSERT_TRUE( 3 == CTimeWindowEventCollector::CollectWindow( times, 5, 0.25, 0.75, true, found, 32 ) && 1 == found[ 0 ] );
        ASSERT_TRUE( 3 == CTimeWindowEventCollector::CollectWindow( times, 5, 0.75, 0.25, true, found, 32 ) && 3 == found[ 0 ] );
        ASSERT_TRUE( 0 == CTimeWindowEventCollector::CollectWindow( times, 5, 0.3, 0.3, false, found, 32 ) );

        // a move over the wrap: the end, then the start
        Float64 position = 0.8;
        Int32 direction = 1;
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 0.3, direction, found, 32 ) );
        ASSERT_TRUE( 4 == found[ 0 ] && 0 == found[ 1 ] && fabs( position - 0.1 ) < 1.0e-12 );

        // landing exactly on the end stays there, the next move wraps
        position = 0.8;
        ASSERT_TRUE( 1 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 1.0 - position, direction, found, 32 ) );
        ASSERT_TRUE( 4 == found[ 0 ] && 1.0 == position );
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 0.25, direction, found, 32 ) );
        ASSERT_TRUE( 0 == found[ 0 ] && 1 == found[ 1 ] && 0.25 == position );

        // backward over the wrap
        position = 0.1;
        ASSERT_TRUE( 3 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, -0.35, direction, found, 32 ) );
        ASSERT_TRUE( 0 == found[ 0 ] && 4 == found[ 1 ] && 3 == found[ 2 ] && fabs( position - 0.75 ) < 1.0e-12 );

        // a move longer than the range fires every time once per pass
        position = 0.1;
        ASSERT_TRUE( 15 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 3.0, direction, found, 32 ) );
        position = 0.1;
        ASSERT_TRUE( 5000000 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 1000000.0, direction, found, 4 ) );
        ASSERT_TRUE( 1 == found[ 0 ] && 4 == found[ 3 ] && fabs( position - 0.1 ) < 1.0e-6 );
        position = 0.5;
        ASSERT_TRUE( 0 == CTimeWindowEventCollector::CollectAdvance( times, 0, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, 1.0e300, direction, found, 32 ) );

        // once and clamp-forever stop at the end and do not repeat it
        position = 0.6;
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_ONCE, position, 5.0, direction, found, 32 ) && 1.0 == position );
        ASSERT_TRUE( 0 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_ONCE, position, 5.0, direction, found, 32 ) );
        ASSERT_TRUE( 4 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_CLAMPFOREVER, position, -5.0, direction, found, 32 ) && 0.0 == position );

        // the first move of a playback may take its start
        position = 0.0;
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_ONCE, position, 0.25, direction, found, 32, true ) && 0 == found[ 0 ] );

        // ping-pong turns at the ends, an end fires once per turn
        position = 0.8;
        direction = 1;
        ASSERT_TRUE( 2 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_PINGPONG, position, 0.5, direction, found, 32 ) );
        ASSERT_TRUE( 4 == found[ 0 ] && 3 == found[ 1 ] && -1 == direction && fabs( position - 0.7 ) < 1.0e-12 );
        ASSERT_TRUE( 4 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_PINGPONG, position, 0.95, direction, found, 32 ) );
        ASSERT_TRUE( 2 == found[ 0 ] && 1 == found[ 1 ] && 0 == found[ 2 ] && 1 == found[ 3 ] && 1 == direction && fabs( position - 0.25 ) < 1.0e-12 );
        position = 0.1;
        direction = 1;
        ASSERT_TRUE( 8000 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.0, 1.0, ANIMATIONLOOPMODE_PINGPONG, position, 2000.0, direction, found, 2 ) );
        ASSERT_TRUE( 1 == direction && fabs( position - 0.1 ) < 1.0e-9 );

        // a range inside the list
        position = 0.25;
        ASSERT_TRUE( 4 == CTimeWindowEventCollector::CollectAdvance( times, 5, 0.25, 0.75, ANIMATIONLOOPMODE_LOOP, position, 0.75, direction, found, 32 ) );
        ASSERT_TRUE( 2 == found[ 0 ] && 3 == found[ 1 ] && 1 == found[ 2 ] && 2 == found[ 3 ] && 0.5 == position );

        // many small moves in both directions: every pass over a time is counted exactly once. Steps and times are
        // multiples of 1/256, so landing exactly on times and wraps happens and the arithmetic is exact
        const Float32 inner[ 3 ] = { 0.0f, 0.5f, 0.75f };
        UInt32 state = 17;
        Float64 unwrapped = 0.0;
        position = 0.0;
        UInt32 total = 0;
        for ( UInt32 i=0; i<4000; ++i )
        {
            const Float64 step = static_cast< Float64 >( static_cast< UInt32 >( Random( state ) * 96.0f ) ) / 256.0;
            total += CTimeWindowEventCollector::CollectAdvance( inner, 3, 0.0, 1.0, ANIMATIONLOOPMODE_LOOP, position, step, direction, found, 32 );
            unwrapped += step;
        }
        UInt32 expected = 0;
        for ( UInt32 cycle=0; cycle <= static_cast< UInt32 >( unwrapped ) + 1; ++cycle )
        {
            for ( UInt32 n=0; n<3; ++n )
            {
                const Float64 at = cycle + static_cast< Float64 >( inner[ n ] );
                // the start of a cycle belongs to the wrap into it, which happens when it is passed
                if ( inner[ n ] == 0.0f ? ( cycle > 0 && at < unwrapped ) || ( cycle > 0 && at == unwrapped && position == 0.0 ) : at <= unwrapped )
                    ++expected;
            }
        }
        ASSERT_TRUE( total == expected );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimationClip: The track directory is sorted, repeats are refused, parts are validated" )
    try
    {
        CAnimationClip clip;
        clip.GetInfo().duration = 1.0f;
        CRotationTrack rotation;
        CVectorTrack vector;
        CScalarTrack scalar;
        rotation.SetConstant( AboutY( 90.0f ) );
        vector.SetConstant( TVec( 1.0f, 2.0f, 3.0f ) );
        scalar.SetConstant( 0.5f );
        ASSERT_FALSE( clip.AddRotationTrack( "Hips", CRotationTrack() ) );
        ASSERT_FALSE( clip.AddRotationTrack( CORE::CString(), rotation ) );
        ASSERT_TRUE( clip.AddScaleTrack( "Spine", vector ) );
        ASSERT_TRUE( clip.AddRotationTrack( "Spine", rotation ) );
        ASSERT_TRUE( clip.AddTranslationTrack( "Hips", vector ) );
        ASSERT_TRUE( clip.AddScalarTrack( "weight", scalar ) );
        ASSERT_TRUE( clip.AddRotationTrack( "Hips", rotation ) );
        ASSERT_FALSE( clip.AddRotationTrack( "Hips", rotation ) );
        ASSERT_TRUE( 5 == clip.GetTrackCount() );
        ASSERT_TRUE( clip.GetTrackEntry( 0 ).target == CORE::CString( "Hips" ) && ANIMATIONTRACKCHANNEL_ROTATION == clip.GetTrackEntry( 0 ).channel );
        ASSERT_TRUE( 1 == clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_TRANSLATION ) );
        ASSERT_TRUE( 3 == clip.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_SCALE ) );
        ASSERT_TRUE( -1 == clip.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_TRANSLATION ) );
        ASSERT_TRUE( GUCEF_NULL != clip.GetRotationTrack( 0 ) && GUCEF_NULL == clip.GetVectorTrack( 0 ) && GUCEF_NULL != clip.GetScalarTrack( 4 ) );
        ASSERT_TRUE( clip.GetTrackEntry( 0 ).targetId == CAnimationGlobal::Instance()->GetNameTable().FindId( "Hips" ) );
        ASSERT_TRUE( clip.Validate() );

        CAnimationClip broken( clip );
        broken.GetEvents().AddEvent( 1.5f, "late" );
        CORE::CString reason;
        ASSERT_TRUE( !broken.Validate( &reason ) && !reason.IsNULLOrEmpty() );
        broken = clip;
        ASSERT_TRUE( broken.AddRotationTrack( "Tail", rotation, 2 ) && !broken.Validate() );
        broken.GetInfo().space = ANIMATIONCLIPSPACE_ROLE;
        ASSERT_TRUE( broken.Validate() );
        broken.GetInfo().additiveKind = ANIMATIONADDITIVEKIND_REFERENCE_CLIP;
        ASSERT_FALSE( broken.Validate() );

        const Float32 fractions[ 3 ] = { 0.0f, 0.5f, 1.0f };
        ASSERT_TRUE( broken.AddChain( "Tail", fractions, 3 ) );
        ASSERT_FALSE( broken.AddChain( "Tail", fractions, 3 ) );
        ASSERT_FALSE( broken.AddChain( "Neck", fractions, 0 ) );
        clip.Clear();
        ASSERT_TRUE( 0 == clip.GetTrackCount() && 0.0f == clip.GetInfo().duration );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformSamplingAllocationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Allocation-free: Sampling a clip, root motion and collecting events allocate nothing once warm; timing of 70 rotations" )
    try
    {
        const UInt32 boneCount = 70;
        CAnimationClip clip;
        ASSERT_TRUE( BuildPlaybackClip( clip, boneCount ) );
        GUCEF::vector< CRotationTrack > rotations;
        GUCEF::vector< CVectorTrack > vectors;
        GUCEF::vector< CScalarTrack > scalars;
        MakeRandomTracks( 64, rotations, vectors, scalars );

        const UInt32 trackCount = clip.GetTrackCount();
        GUCEF::vector< Int32 > trackBones( trackCount, -1 );
        for ( UInt32 i=0; i<trackCount; ++i )
        {
            const CORE::CString& target = clip.GetTrackEntry( i ).target;
            for ( UInt32 bone=0; bone<boneCount; ++bone )
            {
                if ( target == CORE::CString( "bone" ) + CORE::ToString( bone ) )
                    trackBones[ i ] = static_cast< Int32 >( bone );
            }
        }
        GUCEF::vector< UInt32 > cursors( trackCount, 0 );
        GUCEF::vector< Float32 > curveValues( trackCount, 0.0f );
        CPose pose( boneCount );
        CAnimationNameTable& names = CAnimationGlobal::Instance()->GetNameTable();

        Float64 position = 0.0;
        Int32 direction = 1;
        UInt32 found[ 8 ];
        UInt32 fired = 0;
        UInt32 nameBytes = 0;
        Float32 sum = 0.0f;
        UInt32 rotationCursors[ 5 ] = { 0, 0, 0, 0, 0 };
        UInt32 vectorCursors[ 5 ] = { 0, 0, 0, 0, 0 };
        UInt32 scalarCursors[ 6 ] = { 0, 0, 0, 0, 0, 0 };
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            // the first pass warms up (batch dispatch tables, lazily created statics), the second is counted
            if ( 1 == pass )
                StartCountingAllocations();
            UInt32 state = 5;
            for ( UInt32 i=0; i<1000; ++i )
            {
                const Float64 delta = 0 == i % 97 ? 7.3 : ( 0 == i % 3 ? -0.011 : 0.033 );
                const ANIMATION::TAnimationLoopMode mode = i < 500 ? ANIMATIONLOOPMODE_LOOP : ANIMATIONLOOPMODE_PINGPONG;
                const UInt32 crossed = CTimeWindowEventCollector::CollectAdvance( clip.GetEvents().GetTimes(), clip.GetEvents().GetEventCount(),
                                                                                  0.0, clip.GetInfo().duration, mode, position, delta, direction, found, 8 );
                for ( UInt32 n=0; n<crossed && n<8; ++n )
                {
                    nameBytes += names.GetName( clip.GetEvents().GetEvent( found[ n ] ).id ).ByteSize();
                    nameBytes += clip.GetEvents().GetEventString( found[ n ] ).ByteSize();
                }
                fired += crossed;

                const Float32 time = CTrackSampler::WrapTime( position, clip.GetInfo().duration, ANIMATIONLOOPMODE_CLAMPFOREVER );
                CTrackSampler::SampleClip( clip, time, &trackBones[ 0 ], &cursors[ 0 ], pose, &curveValues[ 0 ] );
                CTrackSampler::SampleClip( clip, Random( state ) * 2.0f, &trackBones[ 0 ], &cursors[ 0 ], pose, GUCEF_NULL, ROTATIONBLENDMODE_SLERP );
                CTrackSampler::SampleClip( clip, time, &trackBones[ 0 ], GUCEF_NULL, pose );
                sum += clip.GetRootMotion().Sample( time ).z;
                const Float32 jump = Random( state ) * 8.0f;
                for ( UInt32 t=0; t<5; ++t )
                {
                    sum += CTrackSampler::SampleRotation( rotations[ t ], jump, rotationCursors[ t ] ).w;
                    sum += CTrackSampler::SampleVector( vectors[ t ], jump, vectorCursors[ t ] ).x;
                }
                for ( UInt32 t=0; t<6; ++t )
                    sum += CTrackSampler::SampleScalar( scalars[ t ], jump, scalarCursors[ t ] );
            }
        }
        const UInt32 allocations = StopCountingAllocations();
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Track sampling: " << allocations << " allocations in 1000 warm iterations, " << fired << " events, checksum " << sum << " " << nameBytes );
        ASSERT_TRUE( 0 == allocations );
        ASSERT_TRUE( fired > 0 );
        ASSERT_TRUE( 0 != ( pose.GetFlags( boneCount-1 ) & CPose::POSEFLAG_WRITTEN ) );

        // SampleClip writes the sampled values
        CTrackSampler::SampleClip( clip, 0.75f, &trackBones[ 0 ], &cursors[ 0 ], pose, &curveValues[ 0 ] );
        const UInt32 rotationEntry = static_cast< UInt32 >( clip.FindTrack( "bone3", ANIMATIONTRACKCHANNEL_ROTATION ) );
        ASSERT_TRUE( pose.GetRotation( 3 ) == CTrackSampler::SampleRotation( *clip.GetRotationTrack( rotationEntry ), 0.75f ) );
        ASSERT_TRUE( Near( pose.GetScale( 0 ), TVec( 1.75f, 1.75f, 1.75f ) ) );
        const Int32 scalarEntry = clip.FindTrack( "blink", ANIMATIONTRACKCHANNEL_SCALAR );
        ASSERT_TRUE( scalarEntry >= 0 && curveValues[ scalarEntry ] == CTrackSampler::SampleScalar( *clip.GetScalarTrack( scalarEntry ), 0.75f ) );

        // timings, reported, not asserted
        const UInt32 iterations = 2000;
        const UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            CTrackSampler::SampleClip( clip, 0.001f * static_cast< Float32 >( i ), &trackBones[ 0 ], &cursors[ 0 ], pose, &curveValues[ 0 ] );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Track timings in microseconds per call: SampleClip of " << boneCount << " uniform rotations, a translation, a scale and a curve " << TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTrackTests( void )
{GUCEF_TRACE;

    PerformSamplingTests();
    PerformClipDataTests();
    PerformSamplingAllocationTests();
}

/*-------------------------------------------------------------------------*/
