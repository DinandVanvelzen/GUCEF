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

#include "TestAllocationCounter.h"
#include "TestRigSupport.h"

#include "TestBlendSpace.h"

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

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

/** A deterministic pseudo random number in [ 0, 1 ) */
static Float32
Random( UInt32& state )
{
    state = state * 1664525u + 1013904223u;
    return static_cast< Float32 >( ( state >> 8 ) & 0xFFFFFF ) / 16777216.0f;
}

/*-------------------------------------------------------------------------*/

/** Weights are not negative, sum to 1 and as many are above 0 as reported */
static bool
WeightsValid( const Float32* weights, UInt32 count, UInt32 active, UInt32 mostActive )
{
    Float32 sum = 0.0f;
    UInt32 positive = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( weights[ i ] < 0.0f || !( weights[ i ] <= 1.0f ) )
            return false;
        sum += weights[ i ];
        positive += weights[ i ] > 0.0f ? 1 : 0;
    }
    return fabsf( sum - 1.0f ) < 1.0e-5f && positive == active && active <= mostActive;
}

/*-------------------------------------------------------------------------*/

static Float32
LargestDifference( const Float32* a, const Float32* b, UInt32 count )
{
    Float32 largest = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 difference = fabsf( a[ i ] - b[ i ] );
        largest = difference > largest ? difference : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

static TSkeletonDefinitionPtr
MakeSkeleton( void )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 1.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "spine", "root", TVector( 0.0f, 1.5f, 0.0f ), TQuaternion() );
    rig.AddAt( "head", "spine", TVector( 0.0f, 2.0f, 0.0f ), TQuaternion() );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A looping clip of 'duration' seconds with the markers given as ( name, time ) pairs, bound to the skeleton */
static TClipBindingPtr
MakeMarkedClip( const TSkeletonDefinitionPtr& skeleton, Float32 duration, const char* const* names, const Float32* times, UInt32 markerCount )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = "marked";
    clip->GetInfo().duration = duration;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = true;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    TQuaternion rotations[ 2 ];
    CRotationTrack track;
    if ( !track.SetUniform( 1.0f / duration, rotations, 2 ) || !clip->AddRotationTrack( "spine", track ) )
        return TClipBindingPtr();
    for ( UInt32 m=0; m<markerCount; ++m )
    {
        if ( !clip->GetSyncMarkers().AddMarker( times[ m ], names[ m ] ) )
            return TClipBindingPtr();
    }
    CClipBinding* binding = GUCEF_NEW CClipBinding();
    const TClipBindingPtr bindingPtr( Share( binding ) );
    if ( !binding->Bind( clipPtr, skeleton ) )
        return TClipBindingPtr();
    return bindingPtr;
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

static bool
RotationsClose( const TQuaternion& a, const TQuaternion& b, Float32 tolerance )
{
    const Float32 dot = fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w );
    return dot > 1.0f - tolerance;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBlendSpaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 1D weights sum to 1, are exact at the samples and clamp at the ends" )
    try
    {
        CBlendSpace1D space;
        Float32 weights[ 5 ];
        ASSERT_FALSE( space.Build( GUCEF_NULL, 3 ) );
        const Float32 notFinite[] = { 0.0f, std::numeric_limits< Float32 >::infinity() };
        ASSERT_FALSE( space.Build( notFinite, 2 ) );
        ASSERT_TRUE( 0 == space.ComputeWeights( 1.0f, weights ) );

        // unsorted on purpose, with two samples at the same position
        const Float32 positions[] = { 4.5f, 0.0f, 1.5f, 1.5f, 8.0f };
        ASSERT_TRUE( space.Build( positions, 5 ) );
        ASSERT_TRUE( 5 == space.GetSampleCount() );
        ASSERT_TRUE( 0.0f == space.GetMinimum() && 8.0f == space.GetMaximum() );

        // exact at the samples; of the equal ones the first weighs
        static const Float32 exact[] = { 4.5f, 0.0f, 1.5f, 8.0f };
        static const UInt32 exactSample[] = { 0, 1, 2, 4 };
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( 1 == space.ComputeWeights( exact[ i ], weights ) );
            ASSERT_TRUE( 1.0f == weights[ exactSample[ i ] ] );
        }

        // linear between neighbours
        ASSERT_TRUE( 2 == space.ComputeWeights( 3.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 2 ] - 0.5f ) < 1.0e-6f && fabsf( weights[ 0 ] - 0.5f ) < 1.0e-6f && 0.0f == weights[ 3 ] );
        ASSERT_TRUE( 2 == space.ComputeWeights( 0.75f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 1 ] - 0.5f ) < 1.0e-6f && fabsf( weights[ 2 ] - 0.5f ) < 1.0e-6f );

        // clamped outside, NaN at the low end
        ASSERT_TRUE( 1 == space.ComputeWeights( -3.0f, weights ) && 1.0f == weights[ 1 ] );
        ASSERT_TRUE( 1 == space.ComputeWeights( 30.0f, weights ) && 1.0f == weights[ 4 ] );
        ASSERT_TRUE( 1 == space.ComputeWeights( sqrtf( -1.0f ), weights ) && 1.0f == weights[ 1 ] );

        // sums and continuity over a sweep
        Float32 previous[ 5 ];
        space.ComputeWeights( -1.0f, previous );
        for ( Float32 x=-1.0f; x<9.0f; x+=0.001f )
        {
            const UInt32 active = space.ComputeWeights( x, weights );
            ASSERT_TRUE( WeightsValid( weights, 5, active, 2 ) );
            ASSERT_TRUE( LargestDifference( weights, previous, 5 ) < 0.01f );
            for ( UInt32 i=0; i<5; ++i )
                previous[ i ] = weights[ i ];
        }

        // a single sample takes everything
        const Float32 single = 2.0f;
        ASSERT_TRUE( space.Build( &single, 1 ) );
        ASSERT_TRUE( 1 == space.ComputeWeights( -5.0f, weights ) && 1.0f == weights[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 2D triangulated weights are barycentric, exact at the samples, continuous across edges and projected outside the hull" )
    try
    {
        // a locomotion layout: idle, walk, run, strafes
        const Float32 samples[] = { 0.0f, 0.0f,   0.0f, 1.5f,   0.0f, 4.5f,   -1.0f, 1.5f,   1.0f, 1.5f,   -1.0f, 4.5f,   1.0f, 4.5f };
        const UInt32 count = 7;
        CBlendSpace2D space;
        ASSERT_TRUE( space.Build( samples, count ) );
        ASSERT_FALSE( space.IsDegenerate() );
        ASSERT_TRUE( space.GetTriangleCount() >= 5 );
        ASSERT_TRUE( 3 == space.GetMaximumActiveSamples() );
        Float32 weights[ 7 ];
        Float32 shifted[ 7 ];

        // exact at the samples
        for ( UInt32 s=0; s<count; ++s )
        {
            ASSERT_TRUE( 1 == space.ComputeWeights( samples[ 2 * s ], samples[ 2 * s + 1 ], weights ) );
            ASSERT_TRUE( 1.0f == weights[ s ] );
        }

        // barycentric: the weights reproduce the position inside the hull
        UInt32 state = 7;
        for ( UInt32 n=0; n<2000; ++n )
        {
            const Float32 x = -1.0f + 2.0f * Random( state );
            const Float32 y = 1.5f + 3.0f * Random( state );
            const UInt32 active = space.ComputeWeights( x, y, weights );
            ASSERT_TRUE( WeightsValid( weights, count, active, 3 ) );
            Float32 rx = 0.0f;
            Float32 ry = 0.0f;
            for ( UInt32 s=0; s<count; ++s )
            {
                rx += weights[ s ] * samples[ 2 * s ];
                ry += weights[ s ] * samples[ 2 * s + 1 ];
            }
            ASSERT_TRUE( fabsf( rx - x ) < 1.0e-4f && fabsf( ry - y ) < 1.0e-4f );
        }

        // continuous everywhere, edges and the hull included: small steps give small changes
        for ( UInt32 n=0; n<4000; ++n )
        {
            const Float32 x = -3.0f + 6.0f * Random( state );
            const Float32 y = -2.0f + 9.0f * Random( state );
            const Float32 angle = 2.0f * Pi * Random( state );
            const Float32 step = 1.0e-3f;
            const UInt32 active = space.ComputeWeights( x, y, weights );
            ASSERT_TRUE( WeightsValid( weights, count, active, 3 ) );
            space.ComputeWeights( x + step * cosf( angle ), y + step * sinf( angle ), shifted );
            ASSERT_TRUE( LargestDifference( weights, shifted, count ) < 0.01f );
        }

        // across the interior edge from walk ( 0, 1.5 ) to run ( 0, 4.5 ): both sides agree on the edge
        space.ComputeWeights( -1.0e-5f, 3.0f, weights );
        space.ComputeWeights( 1.0e-5f, 3.0f, shifted );
        ASSERT_TRUE( LargestDifference( weights, shifted, count ) < 1.0e-4f );
        ASSERT_TRUE( fabsf( weights[ 1 ] - 0.5f ) < 1.0e-3f && fabsf( weights[ 2 ] - 0.5f ) < 1.0e-3f );

        // outside the hull: the closest hull point, on an edge or at a corner
        ASSERT_TRUE( 2 == space.ComputeWeights( 3.0f, 3.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 4 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 6 ] - 0.5f ) < 1.0e-5f );
        ASSERT_TRUE( 1 == space.ComputeWeights( 3.0f, 9.0f, weights ) && 1.0f == weights[ 6 ] );
        ASSERT_TRUE( 1 == space.ComputeWeights( 0.0f, -2.0f, weights ) && 1.0f == weights[ 0 ] );
        // beyond the edge from idle ( 0, 0 ) to the right strafe ( 1, 1.5 ), off its middle along the outward normal
        ASSERT_TRUE( 2 == space.ComputeWeights( 0.5f + 0.3f * 1.5f, 0.75f - 0.3f * 1.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 4 ] - 0.5f ) < 1.0e-5f );

        // NaN counts as 0
        ASSERT_TRUE( 1 == space.ComputeWeights( sqrtf( -1.0f ), sqrtf( -1.0f ), weights ) && 1.0f == weights[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 2D collinear, duplicate and single sample sets weigh along their line" )
    try
    {
        CBlendSpace2D space;
        Float32 weights[ 4 ];

        // four samples on a diagonal, unsorted
        const Float32 line[] = { 2.0f, 2.0f,   0.0f, 0.0f,   3.0f, 3.0f,   1.0f, 1.0f };
        ASSERT_TRUE( space.Build( line, 4 ) );
        ASSERT_TRUE( space.IsDegenerate() );
        ASSERT_TRUE( 0 == space.GetTriangleCount() );
        ASSERT_TRUE( 2 == space.GetMaximumActiveSamples() );
        ASSERT_TRUE( 2 == space.ComputeWeights( 1.5f, 1.5f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 3 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f );
        // off the line: projected onto it
        ASSERT_TRUE( 2 == space.ComputeWeights( 1.0f, 2.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 3 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f );
        // beyond the ends
        ASSERT_TRUE( 1 == space.ComputeWeights( 9.0f, 9.0f, weights ) && 1.0f == weights[ 2 ] );
        ASSERT_TRUE( 1 == space.ComputeWeights( -9.0f, -5.0f, weights ) && 1.0f == weights[ 1 ] );
        for ( UInt32 s=0; s<4; ++s )
        {
            ASSERT_TRUE( 1 == space.ComputeWeights( line[ 2 * s ], line[ 2 * s + 1 ], weights ) );
            ASSERT_TRUE( 1.0f == weights[ s ] );
        }

        // two samples, and duplicates of a triangle's corner
        const Float32 two[] = { 0.0f, 0.0f,   0.0f, 2.0f };
        ASSERT_TRUE( space.Build( two, 2 ) );
        ASSERT_TRUE( 2 == space.ComputeWeights( 5.0f, 0.5f, weights ) && fabsf( weights[ 1 ] - 0.25f ) < 1.0e-5f );
        const Float32 duplicates[] = { 0.0f, 0.0f,   1.0f, 0.0f,   0.0f, 0.0f,   0.0f, 1.0f };
        ASSERT_TRUE( space.Build( duplicates, 4 ) );
        ASSERT_FALSE( space.IsDegenerate() );
        ASSERT_TRUE( 1 == space.ComputeWeights( 0.0f, 0.0f, weights ) && 1.0f == weights[ 0 ] && 0.0f == weights[ 2 ] );
        const UInt32 active = space.ComputeWeights( 0.25f, 0.25f, weights );
        ASSERT_TRUE( WeightsValid( weights, 4, active, 3 ) && 0.0f == weights[ 2 ] );

        // all samples at one point, and a single one
        const Float32 same[] = { 1.0f, 1.0f,   1.0f, 1.0f };
        ASSERT_TRUE( space.Build( same, 2 ) );
        ASSERT_TRUE( 1 == space.ComputeWeights( 4.0f, -1.0f, weights ) && 1.0f == weights[ 0 ] );
        ASSERT_TRUE( space.Build( same, 1 ) );
        ASSERT_TRUE( 1 == space.ComputeWeights( 4.0f, -1.0f, weights ) && 1.0f == weights[ 0 ] );

        const Float32 broken[] = { 0.0f, sqrtf( -1.0f ) };
        ASSERT_FALSE( space.Build( broken, 1 ) );
        ASSERT_TRUE( 0 == space.GetSampleCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 2D directional weights blend samples on rings by angle" )
    try
    {
        // idle at the origin, eight walk directions at 1.5, four run directions at 4.5
        Float32 samples[ 2 * 13 ];
        samples[ 0 ] = 0.0f;
        samples[ 1 ] = 0.0f;
        for ( UInt32 d=0; d<8; ++d )
        {
            samples[ 2 + 2 * d ] = 1.5f * sinf( d * Pi / 4.0f );
            samples[ 3 + 2 * d ] = 1.5f * cosf( d * Pi / 4.0f );
        }
        for ( UInt32 d=0; d<4; ++d )
        {
            samples[ 18 + 2 * d ] = 4.5f * sinf( d * Pi / 2.0f );
            samples[ 19 + 2 * d ] = 4.5f * cosf( d * Pi / 2.0f );
        }
        const UInt32 count = 13;
        CBlendSpace2D space;
        ASSERT_TRUE( space.Build( samples, count, BLENDSPACE2DMODE_DIRECTIONAL ) );
        ASSERT_TRUE( BLENDSPACE2DMODE_DIRECTIONAL == space.GetMode() );
        ASSERT_TRUE( count == space.GetMaximumActiveSamples() );
        Float32 weights[ 13 ];
        Float32 shifted[ 13 ];

        for ( UInt32 s=0; s<count; ++s )
        {
            ASSERT_TRUE( 1 == space.ComputeWeights( samples[ 2 * s ], samples[ 2 * s + 1 ], weights ) );
            ASSERT_TRUE( 1.0f == weights[ s ] );
        }

        // halfway between two walk directions on their ring: the two share the weight equally and hold most of it
        const Float32 a = Pi / 8.0f;
        space.ComputeWeights( 1.5f * sinf( a ), 1.5f * cosf( a ), weights );
        ASSERT_TRUE( fabsf( weights[ 1 ] - weights[ 2 ] ) < 1.0e-5f );
        ASSERT_TRUE( weights[ 1 ] + weights[ 2 ] > 0.9f );

        // the angle decides, not a straight line through the inside: halfway along the ring between forward and
        // right the diagonal sample takes it all
        ASSERT_TRUE( 1 == space.ComputeWeights( 1.5f * sinf( Pi / 4.0f ), 1.5f * cosf( Pi / 4.0f ), weights ) && 1.0f == weights[ 2 ] );

        // between the rings in one direction: the walk and the run of that direction
        space.ComputeWeights( 0.0f, 3.0f, weights );
        ASSERT_TRUE( weights[ 1 ] > 0.3f && weights[ 9 ] > 0.3f && weights[ 1 ] + weights[ 9 ] > 0.95f );

        UInt32 state = 11;
        for ( UInt32 n=0; n<3000; ++n )
        {
            const Float32 x = -6.0f + 12.0f * Random( state );
            const Float32 y = -6.0f + 12.0f * Random( state );
            const Float32 angle = 2.0f * Pi * Random( state );
            const UInt32 active = space.ComputeWeights( x, y, weights );
            ASSERT_TRUE( WeightsValid( weights, count, active, count ) );
            space.ComputeWeights( x + 1.0e-3f * cosf( angle ), y + 1.0e-3f * sinf( angle ), shifted );
            ASSERT_TRUE( LargestDifference( weights, shifted, count ) < 0.02f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    TSkeletonDefinitionPtr skeleton = MakeSkeleton();

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Layer stack overrides through masks and adds deltas in order" )
    try
    {
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt32 bones = skeleton->GetBoneCount();
        CPose base( bones );
        CPose layerPose( bones );
        CPose delta( bones );
        CPose out( bones );
        const TQuaternion turn = AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 0.8f );
        const TQuaternion tilt = AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), 0.3f );
        for ( UInt32 b=0; b<bones; ++b )
            layerPose.SetRotation( b, turn );
        CPose tilted( bones );
        for ( UInt32 b=0; b<bones; ++b )
            tilted.SetRotation( b, tilt );
        ASSERT_TRUE( CPoseBlender::MakeAdditive( tilted, base, delta ) );

        // upper body: the spine and below it
        CBoneMask mask( bones, 0.0f );
        ASSERT_TRUE( mask.SetSubtreeWeight( *skeleton, 1, 1.0f, 0 ) );

        CAnimationLayerStack stack;
        stack.SetLayerCount( 2 );
        ASSERT_TRUE( 2 == stack.GetLayerCount() );
        ASSERT_TRUE( stack.SetLayer( 0, ANIMATIONLAYERMODE_OVERRIDE, 1.0f, &mask ) );
        ASSERT_TRUE( stack.SetLayer( 1, ANIMATIONLAYERMODE_ADDITIVE, 2.0f ) );
        ASSERT_TRUE( 1.0f == stack.GetLayer( 1 ).weight );
        ASSERT_FALSE( stack.SetLayer( 2, ANIMATIONLAYERMODE_OVERRIDE, 1.0f ) );

        const CPose* layers[] = { &layerPose, &delta };
        ASSERT_TRUE( stack.Apply( base, layers, out ) );
        // the root keeps the base and gets the delta; the masked bones take the layer then the delta
        ASSERT_TRUE( RotationsClose( out.GetRotation( 0 ), tilt, 1.0e-6f ) );
        ASSERT_TRUE( RotationsClose( out.GetRotation( 1 ), tilt * turn, 1.0e-6f ) );
        ASSERT_TRUE( RotationsClose( out.GetRotation( 2 ), tilt * turn, 1.0e-6f ) );

        // a skipped layer and a layer of weight 0 change nothing; 'out' may be the base
        const CPose* onlyAdditive[] = { GUCEF_NULL, &delta };
        ASSERT_TRUE( stack.SetLayerWeight( 1, 0.0f ) );
        CPose copy( base );
        ASSERT_TRUE( stack.Apply( copy, onlyAdditive, copy ) );
        for ( UInt32 b=0; b<bones; ++b )
            ASSERT_TRUE( RotationsClose( copy.GetRotation( b ), base.GetRotation( b ), 1.0e-7f ) );

        // half an override without a mask
        ASSERT_TRUE( stack.SetLayer( 0, ANIMATIONLAYERMODE_OVERRIDE, 0.5f ) );
        ASSERT_TRUE( stack.Apply( base, layers, out ) );
        ASSERT_TRUE( RotationsClose( out.GetRotation( 0 ), AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 0.4f ), 1.0e-6f ) );

        // poses of another size are refused
        CPose wrong( bones + 1 );
        ASSERT_FALSE( stack.ApplyLayer( 0, wrong, out ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Sync groups keep followers at the normalised time of the leader" )
    try
    {
        ASSERT_TRUE( !skeleton.IsNULL() );
        const TClipBindingPtr walk = MakeMarkedClip( skeleton, 1.0f, GUCEF_NULL, GUCEF_NULL, 0 );
        const TClipBindingPtr run = MakeMarkedClip( skeleton, 0.6f, GUCEF_NULL, GUCEF_NULL, 0 );
        ASSERT_TRUE( !walk.IsNULL() && !run.IsNULL() );
        CAnimationPlayer walkPlayer;
        CAnimationPlayer runPlayer;
        ASSERT_TRUE( walkPlayer.Bind( walk ) && runPlayer.Bind( run ) );
        runPlayer.SetSpeed( 1.7f );

        CAnimationSyncGroup group;
        group.Reserve( 2 );
        CAnimationEventBuffer events;
        CRootMotionAccumulator root;
        for ( UInt32 i=0; i<500; ++i )
        {
            // the weight moves from walk to run and back: the leader changes on the way
            const Float32 t = 0.5f + 0.5f * sinf( 0.02f * static_cast< Float32 >( i ) );
            group.Clear();
            ASSERT_TRUE( group.AddMember( walkPlayer, 1.0f - t ) );
            ASSERT_TRUE( group.AddMember( runPlayer, t ) );
            ASSERT_FALSE( group.AddMember( walkPlayer, 0.5f ) );
            group.Advance( 0.0137f, &events, &root );
            ASSERT_TRUE( fabsf( walkPlayer.GetNormalizedTime() - runPlayer.GetNormalizedTime() ) < 1.0e-4f ||
                         fabsf( fabsf( walkPlayer.GetNormalizedTime() - runPlayer.GetNormalizedTime() ) - 1.0f ) < 1.0e-4f );
        }
        // the follower kept its own speed setting
        ASSERT_TRUE( 1.7f == runPlayer.GetSpeed() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Sync markers keep the feet of clips of other lengths and rhythms in step" )
    try
    {
        ASSERT_TRUE( !skeleton.IsNULL() );
        static const char* const walkNames[] = { "LeftFootDown", "RightFootDown" };
        static const Float32 walkTimes[] = { 0.1f, 0.6f };
        // the run starts with the right foot, at uneven spacing
        static const char* const runNames[] = { "RightFootDown", "LeftFootDown" };
        static const Float32 runTimes[] = { 0.15f, 0.55f };
        const TClipBindingPtr walk = MakeMarkedClip( skeleton, 1.0f, walkNames, walkTimes, 2 );
        const TClipBindingPtr run = MakeMarkedClip( skeleton, 0.8f, runNames, runTimes, 2 );
        ASSERT_TRUE( !walk.IsNULL() && !run.IsNULL() );
        CAnimationPlayer walkPlayer;
        CAnimationPlayer runPlayer;
        ASSERT_TRUE( walkPlayer.Bind( walk ) && runPlayer.Bind( run ) );

        CAnimationSyncGroup group;
        group.Reserve( 4 );
        UInt32 allocations = 0;
        UInt32 checked = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<600; ++i )
            {
                const Float32 t = 0.5f + 0.45f * sinf( 0.013f * static_cast< Float32 >( i ) );
                group.Clear();
                group.AddMember( walkPlayer, 1.0f - t );
                group.AddMember( runPlayer, t );
                group.Advance( 0.01f + 0.004f * static_cast< Float32 >( i % 3 ), GUCEF_NULL, GUCEF_NULL );

                UInt32 walkFrom = 0, walkTo = 0, runFrom = 0, runTo = 0;
                Float64 walkPhase = 0.0, runPhase = 0.0;
                const bool walkHas = CAnimationSyncGroup::GetMarkerPhase( walkPlayer, walkPlayer.GetTime(), walkFrom, walkTo, walkPhase );
                const bool runHas = CAnimationSyncGroup::GetMarkerPhase( runPlayer, runPlayer.GetTime(), runFrom, runTo, runPhase );
                if ( 1 == pass )
                    continue;
                ASSERT_TRUE( walkHas && runHas );
                if ( walkFrom == runFrom && walkTo == runTo )
                {
                    ASSERT_TRUE( fabs( walkPhase - runPhase ) < 1.0e-3 );
                }
                else
                {
                    // at a marker within rounding: one clip is at the end of an interval, the other at the start of
                    // the next one, at the same marker
                    const UInt32 walkMarker = walkPhase < 1.0e-3 ? walkFrom : ( walkPhase > 1.0 - 1.0e-3 ? walkTo : 0 );
                    const UInt32 runMarker = runPhase < 1.0e-3 ? runFrom : ( runPhase > 1.0 - 1.0e-3 ? runTo : 0 );
                    ASSERT_TRUE( 0 != walkMarker && walkMarker == runMarker );
                }
                ++checked;
            }
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        ASSERT_TRUE( 600 == checked );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestBlendSpace: allocations while syncing warm: " << allocations );
        ASSERT_TRUE( 0 == allocations );

        // without markers in the follower the normalised time is used
        const TClipBindingPtr plain = MakeMarkedClip( skeleton, 0.5f, GUCEF_NULL, GUCEF_NULL, 0 );
        CAnimationPlayer plainPlayer;
        ASSERT_TRUE( plainPlayer.Bind( plain ) );
        walkPlayer.SetTime( 0.35 );
        ASSERT_TRUE( fabs( CAnimationSyncGroup::GetSyncPosition( walkPlayer, plainPlayer, true ) - 0.175 ) < 1.0e-6 );
        // the marker phase of the walk at 0.35: half way from the left foot to the right foot; the run puts that
        // half way between its left foot ( 0.55 ) and its right foot ( 0.15 + 0.8 )
        ASSERT_TRUE( fabs( CAnimationSyncGroup::GetSyncPosition( walkPlayer, runPlayer, true ) - 0.75 ) < 1.0e-6 );
        ASSERT_TRUE( fabs( CAnimationSyncGroup::GetSyncPosition( walkPlayer, runPlayer, false ) - 0.28 ) < 1.0e-6 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Weights of both dimensions allocate nothing" )
    try
    {
        const Float32 samples[] = { 0.0f, 0.0f,   0.0f, 1.5f,   0.0f, 4.5f,   -1.0f, 1.5f,   1.0f, 1.5f };
        CBlendSpace2D triangulated;
        CBlendSpace2D directional;
        CBlendSpace1D line;
        ASSERT_TRUE( triangulated.Build( samples, 5 ) );
        ASSERT_TRUE( directional.Build( samples, 5, BLENDSPACE2DMODE_DIRECTIONAL ) );
        ASSERT_TRUE( line.Build( samples, 5 ) );
        Float32 weights[ 5 ];
        UInt32 active = 0;
        StartCountingAllocations();
        for ( UInt32 i=0; i<1000; ++i )
        {
            const Float32 x = -2.0f + 0.004f * static_cast< Float32 >( i );
            active += triangulated.ComputeWeights( x, 0.005f * static_cast< Float32 >( i ), weights );
            active += directional.ComputeWeights( x, 0.005f * static_cast< Float32 >( i ), weights );
            active += line.ComputeWeights( x, weights );
        }
        const UInt32 allocations = StopCountingAllocations();
        ASSERT_TRUE( active > 0 );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 2D explicit triangles replace the triangulation, are turned counter-clockwise and refused when they have no area or a sample outside the set" )
    try
    {
        // a unit square: its two diagonals are equally valid, the triangles given choose
        const Float32 coordinates[] = { 0.0f, 0.0f,  1.0f, 0.0f,  1.0f, 1.0f,  0.0f, 1.0f };
        const UInt32 triangles[] = { 0, 1, 3,  1, 2, 3 };
        CBlendSpace2D space;
        Float32 weights[ 4 ];
        ASSERT_TRUE( space.BuildWithTriangles( coordinates, 4, triangles, 2 ) );
        ASSERT_TRUE( 2 == space.GetTriangleCount() && 4 == space.GetSampleCount() );
        ASSERT_TRUE( 0 < space.ComputeWeights( 0.25f, 0.25f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.25f ) < 1.0e-5f && 0.0f == weights[ 2 ] && fabsf( weights[ 3 ] - 0.25f ) < 1.0e-5f );
        space.ComputeWeights( 0.75f, 0.75f, weights );
        ASSERT_TRUE( 0.0f == weights[ 0 ] && fabsf( weights[ 1 ] - 0.25f ) < 1.0e-5f && fabsf( weights[ 2 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 3 ] - 0.25f ) < 1.0e-5f );

        // outside: the closest point of the hull, (1, 0.5) on the edge between samples 1 and 2
        space.ComputeWeights( 2.0f, 0.5f, weights );
        ASSERT_TRUE( 0.0f == weights[ 0 ] && fabsf( weights[ 1 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 2 ] - 0.5f ) < 1.0e-5f && 0.0f == weights[ 3 ] );

        // the other diagonal, with clockwise triangles
        const UInt32 other[] = { 0, 3, 2,  0, 2, 1 };
        ASSERT_TRUE( space.BuildWithTriangles( coordinates, 4, other, 2 ) );
        space.ComputeWeights( 0.5f, 0.25f, weights );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.25f ) < 1.0e-5f && fabsf( weights[ 2 ] - 0.25f ) < 1.0e-5f && 0.0f == weights[ 3 ] );

        const UInt32 outside[] = { 0, 1, 4 };
        ASSERT_FALSE( space.BuildWithTriangles( coordinates, 4, outside, 1 ) );
        ASSERT_TRUE( 0 == space.GetSampleCount() );
        const UInt32 flat[] = { 0, 1, 1 };
        ASSERT_FALSE( space.BuildWithTriangles( coordinates, 4, flat, 1 ) );
        ASSERT_FALSE( space.BuildWithTriangles( coordinates, 4, triangles, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 2D grid weighs bilinearly over the cell of the position and clamps into the range" )
    try
    {
        // grid points ( x-major ) hold one sample each: A at (0,0), B at (100,0), C at (0,100), D at (100,100)
        const Float32 minimum[ 2 ] = { 0.0f, 0.0f };
        const Float32 maximum[ 2 ] = { 100.0f, 100.0f };
        const UInt32 divisions[ 2 ] = { 1, 1 };
        const Int32 samples[] = { 0, -1, -1,  1, -1, -1,  2, -1, -1,  3, -1, -1 };
        const Float32 gridWeights[] = { 1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f };
        CBlendSpace2D space;
        Float32 weights[ 4 ];
        ASSERT_TRUE( space.BuildGrid( 4, minimum, maximum, divisions, samples, gridWeights ) );
        ASSERT_TRUE( space.IsGrid() && 4 == space.GetSampleCount() );
        ASSERT_TRUE( 4 == space.ComputeWeights( 25.0f, 50.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.375f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.125f ) < 1.0e-5f && fabsf( weights[ 2 ] - 0.375f ) < 1.0e-5f && fabsf( weights[ 3 ] - 0.125f ) < 1.0e-5f );
        ASSERT_TRUE( 1 == space.ComputeWeights( 500.0f, -50.0f, weights ) && 1.0f == weights[ 1 ] );

        // a point that holds two samples with weights, a second cell column
        const UInt32 wide[ 2 ] = { 2, 1 };
        const Int32 wideSamples[] = { 0, -1, -1,  0, 1, -1,  1, -1, -1,  0, -1, -1,  0, 1, -1,  1, -1, -1 };
        const Float32 wideWeights[] = { 1.0f, 0.0f, 0.0f,  0.5f, 0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  0.5f, 0.5f, 0.0f,  1.0f, 0.0f, 0.0f };
        ASSERT_TRUE( space.BuildGrid( 2, minimum, maximum, wide, wideSamples, wideWeights ) );
        space.ComputeWeights( 50.0f, 10.0f, weights );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.5f ) < 1.0e-5f );

        ASSERT_FALSE( space.BuildGrid( 4, minimum, maximum, divisions, GUCEF_NULL, gridWeights ) );
        const UInt32 noCells[ 2 ] = { 0, 1 };
        ASSERT_FALSE( space.BuildGrid( 4, minimum, maximum, noCells, samples, gridWeights ) );
        const Int32 badSamples[] = { 0, -1, -1,  1, -1, -1,  2, -1, -1,  4, -1, -1 };
        ASSERT_FALSE( space.BuildGrid( 4, minimum, maximum, divisions, badSamples, gridWeights ) );
        ASSERT_FALSE( space.BuildGrid( 4, maximum, minimum, divisions, samples, gridWeights ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: 1D grid weighs linearly between its grid points, merged per sample" )
    try
    {
        // three grid points over [0, 200]: S0, half S0 and half S1, S1
        const Int32 samples[] = { 0, -1, -1,  0, 1, -1,  1, -1, -1 };
        const Float32 gridWeights[] = { 1.0f, 0.0f, 0.0f,  0.5f, 0.5f, 0.0f,  1.0f, 0.0f, 0.0f };
        CBlendSpace1D space;
        Float32 weights[ 2 ];
        ASSERT_TRUE( space.BuildGrid( 2, 0.0f, 200.0f, 3, samples, gridWeights ) );
        ASSERT_TRUE( space.IsGrid() && 2 == space.GetSampleCount() && 0.0f == space.GetMinimum() && 200.0f == space.GetMaximum() );
        ASSERT_TRUE( 2 == space.ComputeWeights( 50.0f, weights ) );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.75f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.25f ) < 1.0e-5f );
        ASSERT_TRUE( 1 == space.ComputeWeights( -10.0f, weights ) && 1.0f == weights[ 0 ] );
        ASSERT_TRUE( 1 == space.ComputeWeights( 999.0f, weights ) && 1.0f == weights[ 1 ] );
        space.ComputeWeights( 100.0f, weights );
        ASSERT_TRUE( fabsf( weights[ 0 ] - 0.5f ) < 1.0e-5f && fabsf( weights[ 1 ] - 0.5f ) < 1.0e-5f );
        ASSERT_FALSE( space.BuildGrid( 2, 0.0f, 200.0f, 1, samples, gridWeights ) );
        ASSERT_FALSE( space.BuildGrid( 2, 5.0f, 5.0f, 3, samples, gridWeights ) );
        const Int32 badSamples[] = { 0, -1, -1,  0, 2, -1,  1, -1, -1 };
        ASSERT_FALSE( space.BuildGrid( 2, 0.0f, 200.0f, 3, badSamples, gridWeights ) );
        ASSERT_TRUE( space.BuildGrid( 2, 0.0f, 200.0f, 3, samples, gridWeights ) );
        const Float32 line[] = { 0.0f, 1.0f };
        ASSERT_TRUE( space.Build( line, 2 ) && !space.IsGrid() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Input filters of the window types average, linear, cubic and easeInOut follow the weights of the updates of the last seconds" )
    try
    {
        // ten updates of 0 and then of 1, 0.1 s apart, over a window of 0.5 s
        static const Float32 averageSteps[] = { 0.2f, 0.4f, 0.6f, 0.8f, 1.0f };
        static const Float32 linearSteps[] = { 1.0f / 3.0f, 0.6f, 0.8f, 0.93333f, 1.0f };
        CBlendSpaceInputFilter average;
        average.Setup( CBlendSpaceInputFilter::TYPE_AVERAGE, 0.5f, 1.0f, 0.0f );
        CBlendSpaceInputFilter linear;
        linear.Setup( CBlendSpaceInputFilter::TYPE_LINEAR, 0.5f, 1.0f, 0.0f );
        CBlendSpaceInputFilter cubic;
        cubic.Setup( CBlendSpaceInputFilter::TYPE_CUBIC, 0.5f, 1.0f, 0.0f );
        CBlendSpaceInputFilter eased;
        eased.Setup( CBlendSpaceInputFilter::TYPE_EASEINOUT, 0.5f, 1.0f, 0.0f );
        for ( UInt32 i=0; i<10; ++i )
        {
            ASSERT_TRUE( 0.0f == average.Update( 0.0f, 0.1f ) );
            linear.Update( 0.0f, 0.1f );
            cubic.Update( 0.0f, 0.1f );
            eased.Update( 0.0f, 0.1f );
        }
        for ( UInt32 i=0; i<5; ++i )
        {
            const Float32 a = average.Update( 1.0f, 0.1f );
            const Float32 l = linear.Update( 1.0f, 0.1f );
            ASSERT_TRUE( fabsf( a - averageSteps[ i ] ) < 1.0e-5f );
            ASSERT_TRUE( fabsf( l - linearSteps[ i ] ) < 1.0e-4f );
            const Float32 c = cubic.Update( 1.0f, 0.1f );
            const Float32 e = eased.Update( 1.0f, 0.1f );
            if ( 0 == i )
            {
                ASSERT_TRUE( fabsf( c - 0.555556f ) < 1.0e-5f );
                // alphas 1, 0.8, 0.6, 0.4, 0.2 through alpha^2 ( 3 - 2 alpha ): 1, 0.896, 0.648, 0.352, 0.104
                ASSERT_TRUE( fabsf( e - 1.0f / 3.0f ) < 1.0e-5f );
            }
        }
        // a filter without time or type returns its input; the window holds at most maxSamples updates
        CBlendSpaceInputFilter none;
        none.Setup( CBlendSpaceInputFilter::TYPE_AVERAGE, 0.0f, 1.0f, 0.0f );
        ASSERT_TRUE( 3.0f == none.Update( 3.0f, 0.1f ) );
        CBlendSpaceInputFilter small;
        small.Setup( CBlendSpaceInputFilter::TYPE_AVERAGE, 100.0f, 1.0f, 0.0f, 2 );
        small.Update( 0.0f, 0.1f );
        small.Update( 2.0f, 0.1f );
        ASSERT_TRUE( fabsf( small.Update( 4.0f, 0.1f ) - 3.0f ) < 1.0e-5f );
        // reset makes the history one sample
        average.Reset( 7.0f );
        ASSERT_TRUE( fabsf( average.Update( 7.0f, 0.1f ) - 7.0f ) < 1.0e-5f );

        CBlendSpaceInputFilter::EType type = CBlendSpaceInputFilter::TYPE_NONE;
        ASSERT_TRUE( CBlendSpaceInputFilter::FromString( "easeInOut", type ) && CBlendSpaceInputFilter::TYPE_EASEINOUT == type );
        ASSERT_TRUE( CBlendSpaceInputFilter::FromString( "SpringDamper", type ) && CBlendSpaceInputFilter::TYPE_SPRINGDAMPER == type );
        ASSERT_TRUE( !CBlendSpaceInputFilter::FromString( "bouncy", type ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlendSpace: Input filters exponential and spring damper reach the input with the closed forms, the spring speed limit holds" )
    try
    {
        CBlendSpaceInputFilter exponential;
        exponential.Setup( CBlendSpaceInputFilter::TYPE_EXPONENTIAL, 1.0f, 1.0f, 0.0f );
        exponential.Reset( 0.0f );
        ASSERT_TRUE( fabsf( exponential.Update( 1.0f, 0.1f ) - ( 1.0f - expf( -0.1f ) ) ) < 1.0e-6f );

        // critical damping: x = 1 - ( 1 + w t ) e^( -w t ) for a step input at t = 0
        static const Float32 omega = 2.0f * Pi;
        CBlendSpaceInputFilter critical;
        critical.Setup( CBlendSpaceInputFilter::TYPE_SPRINGDAMPER, 1.0f, 1.0f, 0.0f );
        critical.Reset( 0.0f );
        Float32 value = 0.0f;
        for ( UInt32 i=0; i<60; ++i )
            value = critical.Update( 1.0f, 1.0f / 60.0f );
        ASSERT_TRUE( fabsf( value - ( 1.0f - ( 1.0f + omega ) * expf( -omega ) ) ) < 1.0e-4f );

        // the closed form does not depend on how the time is divided
        CBlendSpaceInputFilter coarse;
        coarse.Setup( CBlendSpaceInputFilter::TYPE_SPRINGDAMPER, 1.0f, 1.0f, 0.0f );
        coarse.Reset( 0.0f );
        ASSERT_TRUE( fabsf( coarse.Update( 1.0f, 1.0f ) - value ) < 1.0e-4f );

        // under damped: overshoots the input, over damped: does not and is slower than critical
        CBlendSpaceInputFilter springy;
        springy.Setup( CBlendSpaceInputFilter::TYPE_SPRINGDAMPER, 1.0f, 0.2f, 0.0f );
        springy.Reset( 0.0f );
        Float32 highest = 0.0f;
        for ( UInt32 i=0; i<120; ++i )
        {
            const Float32 v = springy.Update( 1.0f, 1.0f / 60.0f );
            highest = v > highest ? v : highest;
        }
        ASSERT_TRUE( highest > 1.2f );
        CBlendSpaceInputFilter heavy;
        heavy.Setup( CBlendSpaceInputFilter::TYPE_SPRINGDAMPER, 1.0f, 3.0f, 0.0f );
        heavy.Reset( 0.0f );
        Float32 slow = 0.0f;
        for ( UInt32 i=0; i<60; ++i )
        {
            slow = heavy.Update( 1.0f, 1.0f / 60.0f );
            ASSERT_TRUE( slow <= 1.0f );
        }
        ASSERT_TRUE( slow < value && slow > 0.0f );

        // the speed limit
        CBlendSpaceInputFilter limited;
        limited.Setup( CBlendSpaceInputFilter::TYPE_SPRINGDAMPER, 1.0f, 1.0f, 0.5f );
        limited.Reset( 0.0f );
        Float32 reached = 0.0f;
        for ( UInt32 i=0; i<60; ++i )
            reached = limited.Update( 1.0f, 1.0f / 60.0f );
        ASSERT_TRUE( reached <= 0.5f + 1.0e-4f && reached > 0.1f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
