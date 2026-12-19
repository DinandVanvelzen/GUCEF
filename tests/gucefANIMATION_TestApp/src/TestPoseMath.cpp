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
#include "TestAnimationSupport.h"
#include "TestPoseMath.h"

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

static Float32
Radians( Float32 degrees )
{
    return degrees * Pi / 180.0f;
}

/*-------------------------------------------------------------------------*/

/** 'axis' of unit length */
static TQuat
About( const TVec& axis, Float32 degrees )
{
    const Float32 half = Radians( degrees ) * 0.5f;
    return TQuat::FromXYZW( axis.x * sinf( half ), axis.y * sinf( half ), axis.z * sinf( half ), cosf( half ) );
}

/*-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuat& a, const TQuat& b )
{
    return fabsf( fabsf( a.Dot( b ) ) - 1.0f ) < 1.0e-5f;
}

/*-------------------------------------------------------------------------*/

static bool
NearAngle( Float32 radians, Float32 degrees )
{
    return fabsf( radians - Radians( degrees ) ) < 2.0e-4f;
}

/*-------------------------------------------------------------------------*/

/** Deterministic values in [-1, 1] */
static Float32
NextValue( UInt32& state )
{
    state = state * 1664525U + 1013904223U;
    return static_cast< Float32 >( ( state >> 8 ) & 0xFFFFU ) / 32767.5f - 1.0f;
}

/*-------------------------------------------------------------------------*/

static TQuat
NextRotation( UInt32& state )
{
    for ( ;; )
    {
        const Float32 x = NextValue( state );
        const Float32 y = NextValue( state );
        const Float32 z = NextValue( state );
        const Float32 w = NextValue( state );
        const TQuat q = TQuat::FromXYZW( x, y, z, w );
        if ( q.Dot( q ) > 0.01f )
            return q.Normalized();
    }
}

/*-------------------------------------------------------------------------*/

static TVec
NextAxis( UInt32& state )
{
    for ( ;; )
    {
        const Float32 x = NextValue( state );
        const Float32 y = NextValue( state );
        const Float32 z = NextValue( state );
        const TVec v( x, y, z );
        if ( v.Dot( v ) > 0.01f )
            return v.Normalized();
    }
}

/*-------------------------------------------------------------------------*/

/** The normalised ellipse value of the swing of 'q' in the tan( angle / 4 ) plane of the limit: at most 1 within it */
static Float32
EllipseValue( const TQuat& q, const TVec& axis, const CJointLimit& limit )
{
    TQuat swing;
    TQuat twist;
    CSwingTwist::Decompose( q, axis, swing, twist );
    TVec first;
    TVec second;
    CSwingTwist::GetSwingBasis( axis, CSwingTwist::GetDefaultSwingReference( axis ), first, second );
    const TVec tilted = swing.Rotate( axis );
    const TVec across = tilted - axis * tilted.Dot( axis );
    const Float32 length = across.GetLength();
    if ( length < 1.0e-6f )
        return 0.0f;
    const Float32 radius = tanf( CSwingTwist::GetSwingAngle( swing ) * 0.25f ) / length;
    const Float32 u = radius * across.Dot( first ) / tanf( limit.swingFirst * 0.25f );
    const Float32 v = radius * across.Dot( second ) / tanf( limit.swingSecond * 0.25f );
    return u*u + v*v;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPoseMathTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Known rotations decompose into their swing and twist" )
    try
    {
        const TVec x = TVec::UnitX();
        TQuat swing;
        TQuat twist;
        ASSERT_TRUE( CSwingTwist::Decompose( About( x, 50.0f ), x, swing, twist ) );
        ASSERT_TRUE( SameRotation( swing, TQuat::Identity() ) && SameRotation( twist, About( x, 50.0f ) ) );
        ASSERT_TRUE( CSwingTwist::Decompose( About( TVec::UnitY(), 70.0f ), x, swing, twist ) );
        ASSERT_TRUE( SameRotation( swing, About( TVec::UnitY(), 70.0f ) ) && SameRotation( twist, TQuat::Identity() ) );

        const TQuat composed = CSwingTwist::Compose( About( TVec::UnitZ(), 30.0f ), About( x, -120.0f ) );
        ASSERT_TRUE( CSwingTwist::Decompose( composed, x * 5.0f, swing, twist ) );
        ASSERT_TRUE( SameRotation( swing, About( TVec::UnitZ(), 30.0f ) ) && SameRotation( twist, About( x, -120.0f ) ) );
        ASSERT_TRUE( NearAngle( CSwingTwist::GetTwistAngle( twist, x ), -120.0f ) );
        ASSERT_TRUE( NearAngle( CSwingTwist::GetTwistAngle( -twist, x ), -120.0f ) );
        ASSERT_TRUE( NearAngle( CSwingTwist::GetTwistAngle( twist, -x ), 120.0f ) );
        ASSERT_TRUE( NearAngle( CSwingTwist::GetSwingAngle( swing ), 30.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Random rotations recompose, the swing axis is perpendicular to the twist axis" )
    try
    {
        UInt32 state = 12345;
        UInt32 failures = 0;
        for ( UInt32 i=0; i<2000; ++i )
        {
            const TQuat q = NextRotation( state );
            const TVec axis = NextAxis( state );
            TQuat swing;
            TQuat twist;
            if ( !CSwingTwist::Decompose( q, axis, swing, twist ) )
                ++failures;
            if ( !SameRotation( CSwingTwist::Compose( swing, twist ), q ) )
                ++failures;
            if ( fabsf( swing.GetVectorPart().Dot( axis ) ) > 1.0e-4f )
                ++failures;
            if ( twist.GetVectorPart().Cross( axis ).GetLength() > 1.0e-5f )
                ++failures;
            if ( swing.w < 0.0f || twist.w < 0.0f )
                ++failures;
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: A swing of 180 degrees and an axis without direction" )
    try
    {
        const TVec x = TVec::UnitX();
        TQuat swing;
        TQuat twist;
        const TQuat half = TQuat::FromXYZW( 0.0f, 1.0f, 0.0f, 0.0f );
        ASSERT_TRUE( CSwingTwist::Decompose( half, x, swing, twist ) );
        ASSERT_TRUE( twist == TQuat::Identity() );
        ASSERT_TRUE( SameRotation( swing, half ) );

        const TQuat q = About( TVec::UnitZ(), 40.0f );
        ASSERT_FALSE( CSwingTwist::Decompose( q, TVec::Zero(), swing, twist ) );
        ASSERT_TRUE( SameRotation( swing, q ) && twist == TQuat::Identity() );
        ASSERT_FALSE( CSwingTwist::Decompose( q, TVec( std::numeric_limits< Float32 >::quiet_NaN(), 0.0f, 0.0f ), swing, twist ) );
        ASSERT_TRUE( 0.0f == CSwingTwist::GetTwistAngle( q, TVec::Zero() ) );
        TVec first;
        TVec second;
        ASSERT_FALSE( CSwingTwist::GetSwingBasis( TVec::Zero(), TVec::UnitY(), first, second ) );
        ASSERT_TRUE( q == CSwingTwist::Clamp( q, TVec::Zero(), CJointLimit::FromDegrees( 1.0f, 1.0f, -1.0f, 1.0f ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: The swing basis" )
    try
    {
        TVec first;
        TVec second;
        ASSERT_TRUE( CSwingTwist::GetSwingBasis( TVec::UnitX(), CSwingTwist::GetDefaultSwingReference( TVec::UnitX() ), first, second ) );
        ASSERT_TRUE( first.Equals( TVec::UnitY(), 1.0e-6f, 1.0e-6f ) && second.Equals( TVec::UnitZ(), 1.0e-6f, 1.0e-6f ) );
        ASSERT_TRUE( CSwingTwist::GetDefaultSwingReference( -TVec::UnitY() ) == TVec::UnitZ() );
        // a reference along the axis gives way to the default one
        ASSERT_TRUE( CSwingTwist::GetSwingBasis( TVec::UnitX(), TVec::UnitX(), first, second ) );
        ASSERT_TRUE( first.Equals( TVec::UnitY(), 1.0e-6f, 1.0e-6f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Rotations within a limit and limits that are not enabled change nothing" )
    try
    {
        const TVec x = TVec::UnitX();
        const CJointLimit limit = CJointLimit::FromDegrees( 100.0f, 90.0f, -90.0f, 90.0f );
        const TQuat inside = CSwingTwist::Compose( About( TVec::UnitZ(), 60.0f ), About( x, 45.0f ) );
        ASSERT_TRUE( inside == CSwingTwist::Clamp( inside, x, limit ) );
        ASSERT_TRUE( -inside == CSwingTwist::Clamp( -inside, x, limit ) );
        const TQuat outside = About( x, 150.0f );
        ASSERT_TRUE( outside == CSwingTwist::Clamp( outside, x, CJointLimit() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Twist is clamped to the nearer end of its range" )
    try
    {
        const TVec x = TVec::UnitX();
        const CJointLimit limit = CJointLimit::FromDegrees( 180.0f, 180.0f, -30.0f, 60.0f );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( x, 100.0f ), x, limit ), About( x, 60.0f ) ) );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( x, -100.0f ), x, limit ), About( x, -30.0f ) ) );
        // along the circle 179 degrees is nearer to -180 than to 90
        const CJointLimit back = CJointLimit::FromDegrees( 180.0f, 180.0f, -180.0f, -100.0f );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( x, 179.0f ), x, back ), About( x, -180.0f ) ) );

        // the swing is untouched
        const TQuat q = CSwingTwist::Compose( About( TVec::UnitY(), 20.0f ), About( x, 100.0f ) );
        const TQuat clamped = CSwingTwist::Clamp( q, x, limit );
        ASSERT_TRUE( SameRotation( clamped, CSwingTwist::Compose( About( TVec::UnitY(), 20.0f ), About( x, 60.0f ) ) ) );
        ASSERT_TRUE( clamped.Dot( q ) > 0.0f );
        ASSERT_TRUE( CSwingTwist::Clamp( -q, x, limit ).Dot( -q ) > 0.0f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Swing is clamped to the elliptical cone" )
    try
    {
        const TVec x = TVec::UnitX();
        const CJointLimit limit = CJointLimit::FromDegrees( 100.0f, 40.0f, -180.0f, 180.0f );
        // about +Z the axis tilts to +Y, the first direction; about -Y it tilts to +Z, the second
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitZ(), 120.0f ), x, limit ), About( TVec::UnitZ(), 100.0f ) ) );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitZ(), -120.0f ), x, limit ), About( TVec::UnitZ(), -100.0f ) ) );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( -TVec::UnitY(), 70.0f ), x, limit ), About( -TVec::UnitY(), 40.0f ) ) );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitY(), 70.0f ), x, limit ), About( TVec::UnitY(), 40.0f ) ) );

        // diagonal: onto the ellipse, the direction of the tilt kept
        const TVec diagonal = TVec( 0.0f, -1.0f, 1.0f ).Normalized();
        const TQuat q = About( diagonal, 130.0f );
        const TQuat clamped = CSwingTwist::Clamp( q, x, limit );
        ASSERT_TRUE( fabsf( EllipseValue( clamped, x, limit ) - 1.0f ) < 1.0e-4f );
        TQuat swing;
        TQuat twist;
        CSwingTwist::Decompose( clamped, x, swing, twist );
        ASSERT_TRUE( swing.GetVectorPart().Normalized().Equals( diagonal, 1.0e-5f, 1.0e-5f ) );
        ASSERT_TRUE( SameRotation( twist, TQuat::Identity() ) );

        // an explicit swing reference exchanges the two directions
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitZ(), 120.0f ), x, TVec::UnitZ(), limit ), About( TVec::UnitZ(), 40.0f ) ) );

        // a flat cone allows swing in one plane only
        const CJointLimit hinge = CJointLimit::FromDegrees( 90.0f, 0.0f, 0.0f, 0.0f );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitZ(), 50.0f ), x, hinge ), About( TVec::UnitZ(), 50.0f ) ) );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( About( TVec::UnitY(), 50.0f ), x, hinge ), TQuat::Identity() ) );
        const CJointLimit rigid = CJointLimit::FromDegrees( 0.0f, 0.0f, 0.0f, 0.0f );
        ASSERT_TRUE( SameRotation( CSwingTwist::Clamp( q, x, rigid ), TQuat::Identity() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: Clamped random rotations are within the limit and clamping again changes nothing" )
    try
    {
        const CJointLimit limit = CJointLimit::FromDegrees( 70.0f, 35.0f, -25.0f, 80.0f );
        UInt32 state = 98765;
        UInt32 failures = 0;
        for ( UInt32 i=0; i<2000; ++i )
        {
            const TQuat q = NextRotation( state );
            const TVec axis = NextAxis( state );
            const TQuat clamped = CSwingTwist::Clamp( q, axis, limit );
            TQuat swing;
            TQuat twist;
            CSwingTwist::Decompose( clamped, axis, swing, twist );
            const Float32 angle = CSwingTwist::GetTwistAngle( twist, axis );
            if ( angle < limit.twistMinimum - 1.0e-4f || angle > limit.twistMaximum + 1.0e-4f )
                ++failures;
            if ( EllipseValue( clamped, axis, limit ) > 1.0f + 1.0e-3f )
                ++failures;
            if ( !SameRotation( clamped, CSwingTwist::Clamp( clamped, axis, limit ) ) )
                ++failures;
            if ( fabsf( clamped.Dot( clamped ) - 1.0f ) > 1.0e-5f )
                ++failures;
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SwingTwist: The quick test of a prepared limit accepts only rotations that Clamp returns unchanged, and most of those" )
    try
    {
        // wide, narrow, one-sided, flat and full limits; rotations of any length, near the limits and far beyond them
        const CJointLimit limits[] = { CJointLimit::FromDegrees( 70.0f, 35.0f, -25.0f, 80.0f ), CJointLimit::FromDegrees( 5.0f, 3.0f, -2.0f, 2.0f ),
                                       CJointLimit::FromDegrees( 120.0f, 160.0f, 10.0f, 175.0f ), CJointLimit::FromDegrees( 90.0f, 0.0f, 0.0f, 0.0f ),
                                       CJointLimit::FromDegrees( 180.0f, 180.0f, -180.0f, 180.0f ), CJointLimit() };
        const UInt32 limitCount = sizeof( limits ) / sizeof( limits[ 0 ] );
        UInt32 state = 4242;
        UInt32 wrong = 0;
        UInt32 unchanged = 0;
        UInt32 accepted = 0;
        for ( UInt32 i=0; i<60000; ++i )
        {
            const CJointLimit& limit = limits[ i % limitCount ];
            const TVec axis = 0 == i % 7 ? TVec::Zero() : NextAxis( state ) * ( 0.5f + NextValue( state ) * 0.25f );
            const TVec reference = 0 == i % 3 ? CSwingTwist::GetDefaultSwingReference( axis ) : NextAxis( state );
            CSwingTwist::SPreparedLimit prepared;
            CSwingTwist::PrepareLimit( axis, reference, limit, prepared );
            // a rotation about the axis and a swing of a fraction of the limit, or a random one, of a random length
            TQuat q = NextRotation( state );
            if ( 0 == i % 2 )
            {
                const Float32 scale = 1.3f * fabsf( NextValue( state ) );
                const TVec unitAxis = axis.GetLength() > 0.0f ? axis.Normalized() : TVec::UnitX();
                const TVec swingAxis = NextAxis( state ).Cross( unitAxis );
                const Float32 twist = limit.twistMinimum + ( limit.twistMaximum - limit.twistMinimum ) * 0.5f * ( 1.0f + NextValue( state ) * 1.2f );
                q = CSwingTwist::Compose( About( swingAxis.GetLength() > 1.0e-3f ? swingAxis.Normalized() : TVec::UnitY(), scale * 57.29578f * limit.swingSecond ),
                                          About( unitAxis, 57.29578f * twist ) );
            }
            const Float32 length = 0.25f + 2.0f * fabsf( NextValue( state ) );
            q = TQuat::FromXYZW( q.x * length, q.y * length, q.z * length, q.w * length );
            const bool same = q == CSwingTwist::Clamp( q, axis, reference, limit );
            const bool quick = CSwingTwist::IsWithin( q, prepared );
            if ( quick && !same )
                ++wrong;
            if ( same )
                ++unchanged;
            if ( quick && same )
                ++accepted;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SwingTwist: the quick test accepted " << accepted << " of " << unchanged << " rotations that Clamp returns unchanged" );
        ASSERT_TRUE( 0 == wrong );
        ASSERT_TRUE( accepted > unchanged * 3 / 4 );

        // the prepared form of a limit that is not enabled, or of an axis without direction, accepts everything
        CSwingTwist::SPreparedLimit open;
        CSwingTwist::PrepareLimit( TVec::UnitX(), TVec::UnitY(), CJointLimit(), open );
        ASSERT_TRUE( open.unlimited && CSwingTwist::IsWithin( About( TVec::UnitX(), 170.0f ), open ) );
        CSwingTwist::PrepareLimit( TVec::Zero(), TVec::UnitY(), limits[ 0 ], open );
        ASSERT_TRUE( open.unlimited );
        // a flat cone is left to Clamp
        CSwingTwist::PrepareLimit( TVec::UnitX(), TVec::UnitY(), limits[ 3 ], open );
        ASSERT_TRUE( !open.unlimited && !open.testable && !CSwingTwist::IsWithin( TQuat::Identity(), open ) );

        // the prepared Clamp gives the result of Clamp bit for bit
        UInt32 different = 0;
        for ( UInt32 i=0; i<20000; ++i )
        {
            const CJointLimit& limit = limits[ i % limitCount ];
            const TVec axis = NextAxis( state );
            const TVec reference = NextAxis( state );
            CSwingTwist::SPreparedLimit prepared;
            CSwingTwist::PrepareLimit( axis, reference, limit, prepared );
            const TQuat q = NextRotation( state );
            const TQuat expected = CSwingTwist::Clamp( q, axis, reference, limit );
            const TQuat actual = CSwingTwist::Clamp( q, prepared, limit );
            if ( 0 != memcmp( &expected, &actual, sizeof( TQuat ) ) )
                ++different;
        }
        ASSERT_TRUE( 0 == different );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JointLimit: Defaults, validity and the DataNode and JSON forms" )
    try
    {
        const CJointLimit none;
        ASSERT_TRUE( !none.enabled && none.IsValid() );
        const CJointLimit limit = CJointLimit::FromDegrees( 100.0f, 90.0f, -45.0f, 30.0f );
        ASSERT_TRUE( limit.enabled && limit.IsValid() && limit != none );
        ASSERT_TRUE( NearAngle( limit.swingFirst, 100.0f ) && NearAngle( limit.twistMinimum, -45.0f ) );
        ASSERT_FALSE( CJointLimit::FromDegrees( -1.0f, 90.0f, 0.0f, 0.0f ).IsValid() );
        ASSERT_FALSE( CJointLimit::FromDegrees( 10.0f, 181.0f, 0.0f, 0.0f ).IsValid() );
        ASSERT_FALSE( CJointLimit::FromDegrees( 10.0f, 10.0f, 20.0f, -20.0f ).IsValid() );
        ASSERT_TRUE( CJointLimit::FromDegrees( 180.0f, 180.0f, -180.0f, 180.0f ).IsValid() );

        CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode node( "limit", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( limit.Serialize( node, settings ) );
        CJointLimit back;
        ASSERT_TRUE( back.Deserialize( node, settings ) );
        ASSERT_TRUE( back.enabled && fabsf( back.swingFirst - limit.swingFirst ) < 1.0e-5f && fabsf( back.swingSecond - limit.swingSecond ) < 1.0e-5f &&
                     fabsf( back.twistMinimum - limit.twistMinimum ) < 1.0e-5f && fabsf( back.twistMaximum - limit.twistMaximum ) < 1.0e-5f );
        ASSERT_TRUE( limit.Serialize( node, settings ) );
        ASSERT_TRUE( back.Deserialize( node, settings ) );
        ASSERT_FALSE( CJointLimit::FromDegrees( -1.0f, 90.0f, 0.0f, 0.0f ).Serialize( node, settings ) );

        ASSERT_TRUE( LoadJsonCodecForTests() );
        CORE::CString text;
        ASSERT_TRUE( WriteJsonText( node, text ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ParseJsonText( text, parsed ) );
        const CORE::CDataNode* holder = FindNodeWithMember( parsed, "swing" );
        ASSERT_TRUE( GUCEF_NULL != holder );
        CJointLimit fromJson;
        ASSERT_TRUE( GUCEF_NULL != holder && fromJson.Deserialize( *holder, settings ) );
        ASSERT_TRUE( fabsf( fromJson.swingSecond - limit.swingSecond ) < 1.0e-5f && fabsf( fromJson.twistMaximum - limit.twistMaximum ) < 1.0e-5f );

        // the form of a rig profile file, without the enabled member
        ASSERT_TRUE( ParseJsonText( "{ \"swing\": [ 100, 90 ], \"twist\": [ -90, 90 ] }", parsed ) );
        holder = FindNodeWithMember( parsed, "swing" );
        CJointLimit profile;
        ASSERT_TRUE( GUCEF_NULL != holder && profile.Deserialize( *holder, settings ) );
        ASSERT_TRUE( profile.enabled && NearAngle( profile.swingFirst, 100.0f ) && NearAngle( profile.swingSecond, 90.0f ) &&
                     NearAngle( profile.twistMinimum, -90.0f ) && NearAngle( profile.twistMaximum, 90.0f ) );

        const char* const invalid[ 3 ] = { "{ \"swing\": [ 100 ] }", "{ \"swing\": [ 10, 20, 30 ] }", "{ \"twist\": [ 50, -50 ] }" };
        for ( UInt32 i=0; i<3; ++i )
        {
            ASSERT_TRUE( ParseJsonText( invalid[ i ], parsed ) );
            holder = FindNodeWithMember( parsed, 2 == i ? "twist" : "swing" );
            CJointLimit untouched = limit;
            ASSERT_TRUE( GUCEF_NULL != holder && !untouched.Deserialize( *holder, settings ) );
            ASSERT_TRUE( untouched == limit );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES: POSES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Transform3D TTransform;
typedef MATH::TFloat32Vector4D TVec4;
typedef MATH::TFloat32Matrix4D TMatrix;

/*-------------------------------------------------------------------------*/

static TTransform
MakeTransform( const TVec& position, const TQuat& rotation, Float32 scale )
{
    return TTransform( position, rotation, TVec( scale, scale, scale ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  A root with 'chains' chains of 'chainLength' bones each, bind rotations of random small angles. With 'scaled' a few
 *  bones get a uniform scale and one a non-uniform scale.
 */
static bool
BuildChainSkeleton( UInt32 chains, UInt32 chainLength, bool scaled, UInt32 seed, CSkeletonDefinition& out )
{
    UInt32 state = seed;
    CSkeletonDefinitionBuilder builder;
    builder.AddBone( "root", -1, MakeTransform( TVec( 0.0f, 1.0f, 0.0f ), TQuat::Identity(), 1.0f ) );
    for ( UInt32 c=0; c<chains; ++c )
    {
        for ( UInt32 b=0; b<chainLength; ++b )
        {
            const UInt32 index = builder.GetBoneCount();
            const Int32 parent = 0 == b ? 0 : static_cast< Int32 >( index - 1 );
            const TQuat rotation = TQuat::Nlerp( TQuat::Identity(), NextRotation( state ), 0.3f );
            const TVec position( 0.1f * NextValue( state ), 0.15f + 0.05f * NextValue( state ), 0.1f * NextValue( state ) );
            TTransform bind = MakeTransform( position, rotation, 1.0f );
            if ( scaled && 2 == b )
                bind.scale = TVec( 1.25f, 1.25f, 1.25f );
            if ( scaled && 1 == c && 4 == b )
                bind.scale = TVec( 1.0f, 2.0f, 0.5f );
            builder.AddBone( CORE::CString( "bone" ) + CORE::ToString( index ), parent, bind );
        }
    }
    return builder.Build( out );
}

/*-------------------------------------------------------------------------*/

/** Random local transforms with uniform scales near 1 */
static void
FillRandomPose( UInt32& state, CPose& pose )
{
    for ( UInt32 i=0; i<pose.GetBoneCount(); ++i )
    {
        const TVec position( NextValue( state ), NextValue( state ), NextValue( state ) );
        const Float32 scale = 1.0f + 0.25f * NextValue( state );
        pose.SetTransform( i, MakeTransform( position, NextRotation( state ), scale ) );
    }
}

/*-------------------------------------------------------------------------*/

static bool
NearVector( const TVec& a, const TVec& b, Float32 tolerance )
{
    return fabsf( a.x - b.x ) <= tolerance && fabsf( a.y - b.y ) <= tolerance && fabsf( a.z - b.z ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static bool
NearRotation( const TQuat& a, const TQuat& b, Float32 tolerance )
{
    return fabsf( fabsf( a.Dot( b ) ) - 1.0f ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** Same bits in all transforms */
static bool
IdenticalTransforms( const CPose& a, const CPose& b )
{
    const UInt32 count = a.GetBoneCount();
    if ( count != b.GetBoneCount() )
        return false;
    if ( 0 == count )
        return true;
    return 0 == memcmp( a.GetRotations(), b.GetRotations(), count * sizeof( TQuat ) ) &&
           0 == memcmp( a.GetTranslations(), b.GetTranslations(), count * sizeof( TVec4 ) ) &&
           0 == memcmp( a.GetScales(), b.GetScales(), count * sizeof( TVec4 ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsAligned16( const void* pointer )
{
    return 0 == ( reinterpret_cast< size_t >( pointer ) % 16 );
}

/*-------------------------------------------------------------------------*/

/** The model transform of 'bone' as the Combine chain from its root down */
static TTransform
CombineChain( const CSkeletonDefinition& skeleton, const CPose& local, UInt32 bone )
{
    UInt32 chain[ 64 ];
    UInt32 length = 0;
    Int32 current = static_cast< Int32 >( bone );
    while ( current >= 0 && length < 64 )
    {
        chain[ length++ ] = static_cast< UInt32 >( current );
        current = skeleton.GetBone( static_cast< UInt32 >( current ) ).parent;
    }
    TTransform model = local.GetTransform( chain[ length-1 ] );
    for ( UInt32 i=length-1; i>0; --i )
        model = TTransform::Combine( model, local.GetTransform( chain[ i-1 ] ) );
    return model;
}

/*-------------------------------------------------------------------------*/

/** The model matrix of 'bone' as the product of the local matrices from its root down */
static TMatrix
MatrixChain( const CSkeletonDefinition& skeleton, const CPose& local, UInt32 bone )
{
    const Int32 parent = skeleton.GetBone( bone ).parent;
    const TMatrix own = local.GetTransform( bone ).ToMatrix();
    return parent < 0 ? own : MatrixChain( skeleton, local, static_cast< UInt32 >( parent ) ) * own;
}

/*-------------------------------------------------------------------------*/

static Float64
TicksToMicroseconds( UInt64 ticks, UInt32 iterations )
{
    return static_cast< Float64 >( ticks ) * 1.0e6 / static_cast< Float64 >( MT::PrecisionTimerResolution() ) / static_cast< Float64 >( iterations );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS: POSES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPoseTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pose: Layout, alignment, accessors, copies and the bind pose of a skeleton" )
    try
    {
        CPose empty;
        ASSERT_TRUE( 0 == empty.GetBoneCount() && GUCEF_NULL == empty.GetRotations() && GUCEF_NULL == empty.GetFlagArray() );

        CPose pose( 7 );
        ASSERT_TRUE( 7 == pose.GetBoneCount() );
        ASSERT_TRUE( IsAligned16( pose.GetRotations() ) && IsAligned16( pose.GetTranslations() ) && IsAligned16( pose.GetScales() ) );
        for ( UInt32 i=0; i<7; ++i )
        {
            ASSERT_TRUE( pose.GetRotation( i ) == TQuat::Identity() );
            ASSERT_TRUE( pose.GetTranslation( i ) == TVec( 0.0f, 0.0f, 0.0f ) && pose.GetScale( i ) == TVec( 1.0f, 1.0f, 1.0f ) );
            ASSERT_TRUE( 0 == pose.GetFlags( i ) );
        }

        const TTransform t = TTransform( TVec( 1.0f, 2.0f, 3.0f ), About( TVec::UnitY(), 40.0f ), TVec( 1.0f, 2.0f, 0.5f ) );
        pose.SetTransform( 3, t );
        pose.SetFlags( 3, CPose::POSEFLAG_WRITTEN );
        ASSERT_TRUE( pose.GetTransform( 3 ) == t && CPose::POSEFLAG_WRITTEN == pose.GetFlags( 3 ) );
        ASSERT_TRUE( 0.0f == pose.GetTranslations()[ 3 ].w && 0.0f == pose.GetScales()[ 3 ].w );

        CPose copy( pose );
        ASSERT_TRUE( IdenticalTransforms( copy, pose ) && CPose::POSEFLAG_WRITTEN == copy.GetFlags( 3 ) );
        CPose assigned( 2 );
        assigned = pose;
        ASSERT_TRUE( 7 == assigned.GetBoneCount() && IdenticalTransforms( assigned, pose ) );
        CPose same( 7 );
        ASSERT_TRUE( same.CopyFrom( pose ) && IdenticalTransforms( same, pose ) );
        same.ClearFlags();
        ASSERT_TRUE( 0 == same.GetFlags( 3 ) );
        same.SetIdentity();
        ASSERT_TRUE( same.GetTransform( 3 ) == TTransform::Identity() );

        CModelSpacePose model( 4 );
        CModelSpacePose modelCopy( model );
        ASSERT_TRUE( 4 == modelCopy.GetBoneCount() && IdenticalTransforms( model, modelCopy ) );

        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( 2, 3, true, 11, skeleton ) );
        CPose bind;
        skeleton.GetBindPose( bind );
        ASSERT_TRUE( skeleton.GetBoneCount() == bind.GetBoneCount() );
        for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
        {
            ASSERT_TRUE( bind.GetTransform( i ) == skeleton.GetBone( i ).bindLocal );
            ASSERT_TRUE( 0 == bind.GetFlags( i ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseStack: Push and pop in order, overflow is refused and counted, scoped poses pop" )
    try
    {
        CPoseStack stack( 10, 3 );
        ASSERT_TRUE( 3 == stack.GetCapacity() && 10 == stack.GetBoneCount() && 0 == stack.GetDepth() );
        CPose* first = stack.Push();
        CPose* second = stack.Push();
        CPose* third = stack.Push();
        ASSERT_TRUE( GUCEF_NULL != first && GUCEF_NULL != second && GUCEF_NULL != third );
        ASSERT_TRUE( first != second && second != third && 10 == third->GetBoneCount() );
        ASSERT_TRUE( GUCEF_NULL == stack.Push() && 1 == stack.GetOverflowCount() && 3 == stack.GetDepth() );
        stack.Pop();
        third->SetFlags( 0, CPose::POSEFLAG_WRITTEN );
        ASSERT_TRUE( stack.Push() == third && 0 == third->GetFlags( 0 ) );
        stack.Pop();
        stack.Pop();
        ASSERT_TRUE( 1 == stack.GetDepth() && 3 == stack.GetMaximumDepth() );
        {
            CPoseStack::CScopedPose scoped( stack );
            ASSERT_TRUE( scoped.GetPose() == second && 2 == stack.GetDepth() );
        }
        ASSERT_TRUE( 1 == stack.GetDepth() );
        stack.Pop();
        stack.ResetStatistics();
        ASSERT_TRUE( 0 == stack.GetDepth() && 0 == stack.GetMaximumDepth() && 0 == stack.GetOverflowCount() );

        CPoseStack none( 10, 0 );
        CPoseStack::CScopedPose nothing( none );
        ASSERT_TRUE( GUCEF_NULL == nothing.GetPose() && 1 == none.GetOverflowCount() && 0 == none.GetDepth() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseBlender: Blend is exact at the ends, takes the shorter arc and matches nlerp and slerp" )
    try
    {
        UInt32 state = 5;
        CPose a( 20 );
        CPose b( 20 );
        FillRandomPose( state, a );
        FillRandomPose( state, b );
        a.SetFlags( 1, CPose::POSEFLAG_WRITTEN );
        b.SetFlags( 2, CPose::POSEFLAG_WRITTEN );
        CPose out( 20 );

        ASSERT_TRUE( CPoseBlender::Blend( a, b, 0.0f, out ) && IdenticalTransforms( out, a ) );
        ASSERT_TRUE( CPoseBlender::Blend( a, b, 0.0f, out, ROTATIONBLENDMODE_SLERP ) && IdenticalTransforms( out, a ) );
        ASSERT_TRUE( CPoseBlender::Blend( a, b, 1.0f, out ) );
        for ( UInt32 i=0; i<20; ++i )
        {
            ASSERT_TRUE( SameRotation( out.GetRotation( i ), b.GetRotation( i ) ) );
            ASSERT_TRUE( out.GetTranslation( i ) == b.GetTranslation( i ) && out.GetScale( i ) == b.GetScale( i ) );
        }
        ASSERT_TRUE( CPose::POSEFLAG_WRITTEN == out.GetFlags( 1 ) && CPose::POSEFLAG_WRITTEN == out.GetFlags( 2 ) && 0 == out.GetFlags( 3 ) );

        // b with every quaternion negated is the same pose: the blend must not change
        CPose negated( b );
        for ( UInt32 i=0; i<20; ++i )
            negated.SetRotation( i, -b.GetRotation( i ) );
        CPose fromNegated( 20 );
        for ( UInt32 mode=0; mode<ROTATIONBLENDMODE_COUNT; ++mode )
        {
            const TRotationBlendMode rotationMode = static_cast< TRotationBlendMode >( mode );
            ASSERT_TRUE( CPoseBlender::Blend( a, b, 0.3f, out, rotationMode ) );
            ASSERT_TRUE( CPoseBlender::Blend( a, negated, 0.3f, fromNegated, rotationMode ) );
            for ( UInt32 i=0; i<20; ++i )
            {
                const TQuat expected = ROTATIONBLENDMODE_SLERP == rotationMode ? TQuat::Slerp( a.GetRotation( i ), b.GetRotation( i ), 0.3f )
                                                                                : TQuat::Nlerp( a.GetRotation( i ), b.GetRotation( i ), 0.3f );
                ASSERT_TRUE( NearRotation( out.GetRotation( i ), expected, 1.0e-6f ) );
                ASSERT_TRUE( NearRotation( fromNegated.GetRotation( i ), expected, 1.0e-6f ) );
                // the shorter arc: never further from a than b is
                ASSERT_TRUE( fabsf( out.GetRotation( i ).Dot( a.GetRotation( i ) ) ) + 1.0e-6f >= fabsf( b.GetRotation( i ).Dot( a.GetRotation( i ) ) ) );
                ASSERT_TRUE( NearVector( out.GetTranslation( i ), a.GetTranslation( i ) * 0.7f + b.GetTranslation( i ) * 0.3f, 1.0e-6f ) );
            }
        }

        // in place
        CPose inPlace( a );
        ASSERT_TRUE( CPoseBlender::Blend( inPlace, b, 0.3f, inPlace ) && CPoseBlender::Blend( a, b, 0.3f, out ) && IdenticalTransforms( inPlace, out ) );
        ASSERT_TRUE( ToString( ROTATIONBLENDMODE_SLERP ) == CORE::CString( "slerp" ) );
        TRotationBlendMode parsedMode = ROTATIONBLENDMODE_SLERP;
        ASSERT_TRUE( FromString( "NLERP", parsedMode ) && ROTATIONBLENDMODE_NLERP == parsedMode && !FromString( "cubic", parsedMode ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseBlender: BlendN aligns signs to the first source and normalises once" )
    try
    {
        UInt32 state = 77;
        CPose a( 16 );
        CPose b( 16 );
        CPose c( 16 );
        FillRandomPose( state, a );
        FillRandomPose( state, b );
        FillRandomPose( state, c );
        CPose negatedB( b );
        for ( UInt32 i=0; i<16; ++i )
            negatedB.SetRotation( i, -b.GetRotation( i ) );
        CPose out( 16 );
        CPose fromNegated( 16 );
        CPose pair( 16 );

        // two equal weights equal Nlerp at one half
        const CPose* two[ 2 ] = { &a, &b };
        const Float32 equal[ 2 ] = { 2.0f, 2.0f };
        ASSERT_TRUE( CPoseBlender::BlendN( two, equal, 2, out ) && CPoseBlender::Blend( a, b, 0.5f, pair ) );
        for ( UInt32 i=0; i<16; ++i )
        {
            ASSERT_TRUE( NearRotation( out.GetRotation( i ), pair.GetRotation( i ), 1.0e-6f ) );
            ASSERT_TRUE( NearVector( out.GetTranslation( i ), pair.GetTranslation( i ), 1.0e-6f ) && NearVector( out.GetScale( i ), pair.GetScale( i ), 1.0e-6f ) );
        }

        // three sources, one of them negated: the same result
        const CPose* three[ 3 ] = { &a, &b, &c };
        const CPose* threeNegated[ 3 ] = { &a, &negatedB, &c };
        const Float32 weights[ 3 ] = { 0.5f, 0.3f, 0.2f };
        ASSERT_TRUE( CPoseBlender::BlendN( three, weights, 3, out ) && CPoseBlender::BlendN( threeNegated, weights, 3, fromNegated ) );
        for ( UInt32 i=0; i<16; ++i )
        {
            ASSERT_TRUE( NearRotation( out.GetRotation( i ), fromNegated.GetRotation( i ), 1.0e-6f ) );
            ASSERT_TRUE( fabsf( out.GetRotation( i ).GetLength() - 1.0f ) < 1.0e-5f );
            const TVec expected = a.GetTranslation( i ) * 0.5f + b.GetTranslation( i ) * 0.3f + c.GetTranslation( i ) * 0.2f;
            ASSERT_TRUE( NearVector( out.GetTranslation( i ), expected, 1.0e-5f ) );
        }

        // a weight of 0 and a negative weight skip the source; no positive weight fails
        const Float32 single[ 3 ] = { 0.0f, 1.0f, -1.0f };
        ASSERT_TRUE( CPoseBlender::BlendN( three, single, 3, out ) );
        for ( UInt32 i=0; i<16; ++i )
        {
            ASSERT_TRUE( NearRotation( out.GetRotation( i ), b.GetRotation( i ), 1.0e-6f ) );
            ASSERT_TRUE( NearVector( out.GetTranslation( i ), b.GetTranslation( i ), 1.0e-6f ) );
        }
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        ASSERT_FALSE( CPoseBlender::BlendN( three, zero, 3, out ) );
        ASSERT_FALSE( CPoseBlender::BlendN( three, weights, 0, out ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseBlender: Additive is the identity at weight 0, exact at weight 1, and slerps between" )
    try
    {
        UInt32 state = 1234;
        CPose reference( 12 );
        CPose target( 12 );
        CPose base( 12 );
        FillRandomPose( state, reference );
        FillRandomPose( state, target );
        FillRandomPose( state, base );
        CPose additive( 12 );
        CPose out( 12 );
        ASSERT_TRUE( CPoseBlender::MakeAdditive( target, reference, additive ) );

        ASSERT_TRUE( CPoseBlender::ApplyAdditive( base, additive, 0.0f, out ) && IdenticalTransforms( out, base ) );
        ASSERT_TRUE( CPoseBlender::ApplyAdditive( reference, additive, 1.0f, out ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            ASSERT_TRUE( NearRotation( out.GetRotation( i ), target.GetRotation( i ), 1.0e-6f ) );
            ASSERT_TRUE( NearVector( out.GetTranslation( i ), target.GetTranslation( i ), 1.0e-6f ) );
            ASSERT_TRUE( NearVector( out.GetScale( i ), target.GetScale( i ), 1.0e-6f ) );
        }
        ASSERT_TRUE( CPoseBlender::ApplyAdditive( base, additive, 0.4f, out ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            const TQuat expected = TQuat::Slerp( TQuat::Identity(), additive.GetRotation( i ), 0.4f ) * base.GetRotation( i );
            ASSERT_TRUE( NearRotation( out.GetRotation( i ), expected, 1.0e-6f ) );
            ASSERT_TRUE( NearVector( out.GetTranslation( i ), base.GetTranslation( i ) + additive.GetTranslation( i ) * 0.4f, 1.0e-6f ) );
            const TVec deltaScale = additive.GetScale( i );
            const TVec expectedScale = base.GetScale( i ).ComponentMultiply( TVec( 1.0f, 1.0f, 1.0f ) * 0.6f + deltaScale * 0.4f );
            ASSERT_TRUE( NearVector( out.GetScale( i ), expectedScale, 1.0e-6f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoneMask: Subtree weights with falloff, inversion and masked blends" )
    try
    {
        // root(0), chain 1..5, chain 6..10
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( 2, 5, false, 3, skeleton ) );
        CBoneMask mask( skeleton.GetBoneCount(), 0.0f );
        ASSERT_TRUE( 11 == mask.GetBoneCount() && 0.0f == mask.GetWeight( 3 ) );
        ASSERT_TRUE( mask.SetSubtreeWeight( skeleton, 1, 1.0f, 2 ) );
        ASSERT_TRUE( fabsf( mask.GetWeight( 1 ) - 1.0f / 3.0f ) < 1.0e-6f && fabsf( mask.GetWeight( 2 ) - 2.0f / 3.0f ) < 1.0e-6f );
        ASSERT_TRUE( 1.0f == mask.GetWeight( 3 ) && 1.0f == mask.GetWeight( 5 ) );
        ASSERT_TRUE( 0.0f == mask.GetWeight( 0 ) && 0.0f == mask.GetWeight( 6 ) && 0.0f == mask.GetWeight( 10 ) );
        ASSERT_TRUE( mask.SetWeight( 6, 7.0f ) && 1.0f == mask.GetWeight( 6 ) && !mask.SetWeight( 11, 0.5f ) );
        ASSERT_TRUE( !mask.SetSubtreeWeight( skeleton, 11, 1.0f, 0 ) );
        CBoneMask wrongSize( 4, 1.0f );
        ASSERT_TRUE( !wrongSize.SetSubtreeWeight( skeleton, 1, 1.0f, 0 ) );
        mask.SetWeight( 6, 0.0f );
        CBoneMask inverted( mask );
        inverted.Invert();
        ASSERT_TRUE( 1.0f == inverted.GetWeight( 0 ) && 0.0f == inverted.GetWeight( 4 ) && fabsf( inverted.GetWeight( 1 ) - 2.0f / 3.0f ) < 1.0e-6f );

        UInt32 state = 99;
        CPose a( 11 );
        CPose b( 11 );
        FillRandomPose( state, a );
        FillRandomPose( state, b );
        b.SetFlags( 0, CPose::POSEFLAG_WRITTEN );
        b.SetFlags( 4, CPose::POSEFLAG_WRITTEN );
        CPose masked( 11 );
        CPose full( 11 );
        ASSERT_TRUE( CPoseBlender::BlendMasked( a, b, mask, 0.8f, masked ) && CPoseBlender::Blend( a, b, 0.8f, full ) );
        for ( UInt32 i=0; i<11; ++i )
        {
            const Float32 w = mask.GetWeight( i );
            if ( 0.0f == w )
            {
                ASSERT_TRUE( masked.GetRotation( i ) == a.GetRotation( i ) && masked.GetTranslation( i ) == a.GetTranslation( i ) );
            }
            else if ( 1.0f == w )
            {
                ASSERT_TRUE( masked.GetRotation( i ) == full.GetRotation( i ) && masked.GetTranslation( i ) == full.GetTranslation( i ) );
            }
            else
            {
                ASSERT_TRUE( NearRotation( masked.GetRotation( i ), TQuat::Nlerp( a.GetRotation( i ), b.GetRotation( i ), 0.8f * w ), 1.0e-6f ) );
            }
        }
        // b writes bone 4 (in the mask) but not bone 0 (outside it)
        ASSERT_TRUE( 0 == masked.GetFlags( 0 ) && CPose::POSEFLAG_WRITTEN == masked.GetFlags( 4 ) );

        CPose additive( 11 );
        CPose maskedAdditive( 11 );
        CPose fullAdditive( 11 );
        ASSERT_TRUE( CPoseBlender::MakeAdditive( b, a, additive ) );
        ASSERT_TRUE( CPoseBlender::ApplyAdditiveMasked( a, additive, mask, 1.0f, maskedAdditive ) && CPoseBlender::ApplyAdditive( a, additive, 1.0f, fullAdditive ) );
        for ( UInt32 i=0; i<11; ++i )
        {
            const Float32 w = mask.GetWeight( i );
            if ( 0.0f == w )
            {
                ASSERT_TRUE( maskedAdditive.GetTransform( i ) == a.GetTransform( i ) );
            }
            else if ( 1.0f == w )
            {
                ASSERT_TRUE( maskedAdditive.GetTransform( i ) == fullAdditive.GetTransform( i ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformHierarchySolver: Local to model equals Combine chains and matrix products, model to local inverts it" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( 3, 6, true, 21, skeleton ) );
        const UInt32 count = skeleton.GetBoneCount();
        CPose local( count );
        skeleton.GetBindPose( local );
        CModelSpacePose model( count );
        CPose back( count );

        // the bind pose, with a non-uniform scale in one chain: the Combine chain bit for bit
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, local, model ) );
        for ( UInt32 i=0; i<count; ++i )
            ASSERT_TRUE( model.GetTransform( i ) == CombineChain( skeleton, local, i ) );

        // random uniform scales: equal to the matrix products, and ModelToLocal restores the local pose
        UInt32 state = 8;
        FillRandomPose( state, local );
        local.SetFlags( 2, CPose::POSEFLAG_WRITTEN );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, local, model ) );
        ASSERT_TRUE( CPose::POSEFLAG_WRITTEN == model.GetFlags( 2 ) );
        for ( UInt32 i=0; i<count; ++i )
        {
            ASSERT_TRUE( model.GetTransform( i ) == CombineChain( skeleton, local, i ) );
            ASSERT_TRUE( model.GetTransform( i ).ToMatrix().Equals( MatrixChain( skeleton, local, i ), 1.0e-4f, 1.0e-4f ) );
        }
        ASSERT_TRUE( CTransformHierarchySolver::ModelToLocal( skeleton, model, back ) );
        for ( UInt32 i=0; i<count; ++i )
        {
            ASSERT_TRUE( NearRotation( back.GetRotation( i ), local.GetRotation( i ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( back.GetTranslation( i ), local.GetTranslation( i ), 1.0e-4f ) );
            ASSERT_TRUE( NearVector( back.GetScale( i ), local.GetScale( i ), 1.0e-4f ) );
        }

        // the generic form over a parent array
        CPose generic( count );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton.GetParentArray(), count, local, generic ) && IdenticalTransforms( generic, model ) );

        // mirrored and non-uniform scales: still the Combine chain bit for bit
        CPose mirrored( local );
        for ( UInt32 i=0; i<count; ++i )
        {
            const TVec4& s = local.GetScales()[ i ];
            const Float32 signX = 0 == i % 3 ? -1.0f : 1.0f;
            const Float32 signZ = 0 == i % 5 ? -1.0f : 1.0f;
            mirrored.SetScale( i, TVec( signX * s.x, 1.5f * s.y, signZ * s.z ) );
        }
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, mirrored, model ) );
        UInt32 different = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            const TTransform expected = CombineChain( skeleton, mirrored, i );
            const TTransform actual = model.GetTransform( i );
            if ( 0 != memcmp( &expected.rotation, &actual.rotation, sizeof( TQuat ) ) || 0 != memcmp( &expected.position, &actual.position, sizeof( actual.position ) ) ||
                 0 != memcmp( &expected.scale, &actual.scale, sizeof( TVec ) ) )
                ++different;
        }
        ASSERT_TRUE( 0 == different );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkinningPalette: The bind pose gives identities, a pose gives model times inverse bind" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( 3, 5, true, 31, skeleton ) );
        const UInt32 count = skeleton.GetBoneCount();
        CSkinningPalette palette;
        palette.Bind( skeleton );
        ASSERT_TRUE( count == palette.GetBoneCount() );

        CPose local( count );
        CModelSpacePose model( count );
        skeleton.GetBindPose( local );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, local, model ) );
        ASSERT_TRUE( palette.Compute( model ) );
        for ( UInt32 i=0; i<count; ++i )
            ASSERT_TRUE( palette.GetMatrices()[ i ].Equals( TMatrix::Identity(), 1.0e-4f, 1.0e-4f ) );

        UInt32 state = 41;
        FillRandomPose( state, local );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, local, model ) );
        ASSERT_TRUE( palette.Compute( model ) );
        GUCEF::vector< Float32 > rows( 12 * count );
        palette.CopyTo3x4Rows( &rows[ 0 ] );
        for ( UInt32 i=0; i<count; ++i )
        {
            const TMatrix expected = model.GetTransform( i ).ToMatrix() * skeleton.GetBone( i ).inverseBind;
            const TMatrix& actual = palette.GetMatrices()[ i ];
            ASSERT_TRUE( actual.Equals( expected, 1.0e-5f, 1.0e-5f ) );
            for ( UInt32 row=0; row<3; ++row )
                for ( UInt32 column=0; column<4; ++column )
                    ASSERT_TRUE( rows[ 12 * i + 4 * row + column ] == actual( row, column ) );
        }

        CModelSpacePose wrong( count + 1 );
        ASSERT_FALSE( palette.Compute( wrong ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Allocation-free: Pose, stack, blend, mask, solve and palette allocate nothing once warm; timings of 71 bones" )
    try
    {
        // a 71 bone rig (root and 7 chains of 10)
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( 7, 10, false, 51, skeleton ) );
        const UInt32 count = skeleton.GetBoneCount();
        CPose bind( count );
        CPose a( count );
        CPose b( count );
        CPose c( count );
        CPose out( count );
        CPose additive( count );
        CModelSpacePose model( count );
        CPose back( count );
        CPoseStack stack( count, 4 );
        CBoneMask mask( count, 0.0f );
        CSkinningPalette palette;
        GUCEF::vector< Float32 > rows( 12 * count );
        UInt32 state = 61;
        FillRandomPose( state, a );
        FillRandomPose( state, b );
        FillRandomPose( state, c );
        ASSERT_TRUE( mask.SetSubtreeWeight( skeleton, 1, 1.0f, 3 ) );
        palette.Bind( skeleton );
        const CPose* sources[ 3 ] = { &a, &b, &c };
        const Float32 weights[ 3 ] = { 0.5f, 0.25f, 0.25f };

        bool ok = true;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            // the first pass warms up (the batch dispatch table, lazily created statics), the second is counted
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 iteration=0; iteration<10; ++iteration )
            {
                skeleton.GetBindPose( bind );
                ok = ok && CPoseBlender::Blend( a, b, 0.25f, out );
                ok = ok && CPoseBlender::Blend( a, b, 0.25f, out, ROTATIONBLENDMODE_SLERP );
                ok = ok && CPoseBlender::BlendN( sources, weights, 3, out );
                ok = ok && CPoseBlender::BlendMasked( out, c, mask, 0.7f, out );
                ok = ok && CPoseBlender::MakeAdditive( c, bind, additive );
                ok = ok && CPoseBlender::ApplyAdditive( out, additive, 0.5f, out );
                ok = ok && CPoseBlender::ApplyAdditiveMasked( out, additive, mask, 0.5f, out );
                {
                    CPoseStack::CScopedPose scratch( stack );
                    ok = ok && GUCEF_NULL != scratch.GetPose() && scratch.GetPose()->CopyFrom( out );
                    ok = ok && CPoseBlender::Blend( *scratch.GetPose(), a, 0.5f, out );
                }
                ok = ok && CTransformHierarchySolver::LocalToModel( skeleton, out, model );
                ok = ok && CTransformHierarchySolver::ModelToLocal( skeleton, model, back );
                ok = ok && palette.Compute( model );
                palette.CopyTo3x4Rows( &rows[ 0 ] );
                ok = ok && out.CopyFrom( a );
            }
        }
        const UInt32 allocations = StopCountingAllocations();
        ASSERT_TRUE( ok );
        ASSERT_TRUE( 0 == allocations );

        // the counter counts: a direct call of the allocation function cannot be elided by the compiler
        StartCountingAllocations();
        void* probe = ::operator new( 16 );
        const UInt32 counted = StopCountingAllocations();
        ::operator delete( probe );
        ASSERT_TRUE( 1 == counted );

        // timings, reported, not asserted
        const UInt32 iterations = 2000;
        UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            CPoseBlender::Blend( a, b, 0.25f + 0.0001f * static_cast< Float32 >( i % 7 ), out );
        const Float64 blendMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            CPoseBlender::BlendMasked( a, b, mask, 0.75f, out );
        const Float64 maskedMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            CPoseBlender::BlendN( sources, weights, 3, out );
        const Float64 blendNMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            CTransformHierarchySolver::LocalToModel( skeleton, a, model );
        const Float64 solveMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );
        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<iterations; ++i )
            palette.Compute( model );
        const Float64 paletteMicroseconds = TicksToMicroseconds( MT::PrecisionTickCount() - start, iterations );

        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "PoseMath timings for " << count << " bones in microseconds per call: Blend nlerp " << blendMicroseconds <<
                                             ", BlendMasked " << maskedMicroseconds << ", BlendN of 3 " << blendNMicroseconds << ", LocalToModel " << solveMicroseconds <<
                                             ", palette " << paletteMicroseconds << ", local to model plus palette " << ( solveMicroseconds + paletteMicroseconds ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
