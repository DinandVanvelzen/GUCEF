/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#include "gucefANIMATION_CTrackSampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The keys searched from the cursor before the search becomes a binary one */
const UInt32 ForwardSteps = 4;

/*-------------------------------------------------------------------------*/

/** The weights of a cubic Hermite segment of 'spacing' seconds at the parameter u (glTF cubic spline) */
struct SHermiteWeights
{
    Float32 value0;
    Float32 tangent0;
    Float32 value1;
    Float32 tangent1;

    SHermiteWeights( Float32 u, Float32 spacing ) GUCEF_ANIMATION_REALTIME_CONTEXT
    {
        const Float32 u2 = u * u;
        const Float32 u3 = u2 * u;
        value0 = 2.0f * u3 - 3.0f * u2 + 1.0f;
        tangent0 = spacing * ( u3 - 2.0f * u2 + u );
        value1 = -2.0f * u3 + 3.0f * u2;
        tangent1 = spacing * ( u3 - u2 );
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  The position of a time on a uniform track of 'count' frames. True when it lies between 'frame' and the next one at
 *  the parameter u, false when the value is that of 'frame' alone.
 */
bool
FindFrame( Float32 time, Float32 frameRate, UInt32 count, UInt32& frame, Float32& u ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 position = time * frameRate;
    if ( !( position > 0.0f ) || 1 == count )
    {
        frame = 0;
        return false;
    }
    if ( position >= static_cast< Float32 >( count-1 ) )
    {
        frame = count - 1;
        return false;
    }
    frame = static_cast< UInt32 >( position );
    u = position - static_cast< Float32 >( frame );
    return true;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
Unit( const MATH::TFloat32Quaternion& q ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // keys of unit length are returned bit for bit
    const Float32 squaredLength = q.Dot( q );
    if ( squaredLength > 0.999999f && squaredLength < 1.000001f )
        return q;
    return q.Normalized();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
Interpolate( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 u, TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( ROTATIONBLENDMODE_SLERP == mode )
        return MATH::TFloat32Quaternion::Slerp( a, b, u );

    // TFloat32Quaternion::Nlerp inline, with the same operations through the same kernels: the same results without
    // calls into gucefMATH per track
    typedef MATH::CTQuaternionOps< Float32 > TQuaternionOps;
    typedef MATH::CTMathComponentTraits< Float32 >::TKernels TKernels;
    const Float32 ca[ 4 ] = { a.x, a.y, a.z, a.w };
    Float32 cb[ 4 ] = { b.x, b.y, b.z, b.w };
    if ( TQuaternionOps::Dot( ca, cb ) < 0.0f )
    {
        for ( UInt32 i=0; i<4; ++i )
            cb[ i ] = -cb[ i ];
    }
    const Float32 weights[ 2 ] = { 1.0f - u, u };
    Float32 blended[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        const Float32 values[ 2 ] = { ca[ i ], cb[ i ] };
        blended[ i ] = TKernels::Dot( values, weights );
    }
    Float32 out[ 4 ];
    if ( !TQuaternionOps::Normalize( blended, out ) )
        return MATH::TFloat32Quaternion();
    return MATH::TFloat32Quaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], out[ 3 ] );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
Lerp( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b, Float32 u ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 v = 1.0f - u;
    return MATH::TFloat32Vector3D( a.x * v + b.x * u, a.y * v + b.y * u, a.z * v + b.z * u );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CTrackSampler::FindSegment( const Float32* times, UInt32 count, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == times || count < 2 )
    {
        cursor = 0;
        return 0;
    }
    const UInt32 last = count - 2;
    UInt32 segment = cursor <= last ? cursor : last;

    if ( time >= times[ segment ] )
    {
        // forward from the cursor
        for ( UInt32 step=0; step<=ForwardSteps; ++step )
        {
            if ( segment == last || time < times[ segment+1 ] )
            {
                cursor = segment;
                return segment;
            }
            ++segment;
        }
    }
    else
    {
        // backward from the cursor
        for ( UInt32 step=0; step<=ForwardSteps; ++step )
        {
            if ( 0 == segment || time >= times[ segment ] )
            {
                cursor = segment;
                return segment;
            }
            --segment;
        }
    }

    UInt32 low = 0;
    UInt32 high = count - 1;
    while ( high - low > 1 )
    {
        const UInt32 middle = low + ( high - low ) / 2;
        if ( times[ middle ] <= time )
            low = middle;
        else
            high = middle;
    }
    cursor = low;
    return low;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CTrackSampler::SampleRotation( const CRotationTrack& track, Float32 time, UInt32& cursor, TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = track.GetKeyCount();
    const MATH::TFloat32Quaternion* values = track.GetValues();
    if ( 0 == count )
        return MATH::TFloat32Quaternion();

    const TAnimationTrackEncoding encoding = track.GetEncoding();
    if ( ANIMATIONTRACKENCODING_CONSTANT == encoding )
        return values[ 0 ];

    if ( ANIMATIONTRACKENCODING_UNIFORM == encoding )
    {
        UInt32 frame = 0;
        Float32 u = 0.0f;
        if ( !FindFrame( time, track.GetFrameRate(), count, frame, u ) )
        {
            cursor = frame;
            return values[ frame ];
        }
        cursor = frame;
        return Interpolate( values[ frame ], values[ frame+1 ], u, mode );
    }

    const Float32* times = track.GetTimes();
    if ( !( time > times[ 0 ] ) || 1 == count )
    {
        cursor = 0;
        return Unit( values[ 0 ] );
    }
    if ( time >= times[ count-1 ] )
    {
        cursor = count - 1;
        return Unit( values[ count-1 ] );
    }
    const UInt32 i = FindSegment( times, count, time, cursor );
    if ( ANIMATIONTRACKENCODING_KEYED_STEP == encoding )
        return values[ i ];

    const Float32 spacing = times[ i+1 ] - times[ i ];
    const Float32 u = ( time - times[ i ] ) / spacing;
    if ( ANIMATIONTRACKENCODING_KEYED_LINEAR == encoding )
        return Interpolate( values[ i ], values[ i+1 ], u, mode );

    const SHermiteWeights w( u, spacing );
    const MATH::TFloat32Quaternion& p0 = values[ i ];
    const MATH::TFloat32Quaternion& m0 = track.GetOutTangents()[ i ];
    const MATH::TFloat32Quaternion& p1 = values[ i+1 ];
    const MATH::TFloat32Quaternion& m1 = track.GetInTangents()[ i+1 ];
    return Unit( MATH::TFloat32Quaternion::FromXYZW( w.value0 * p0.x + w.tangent0 * m0.x + w.value1 * p1.x + w.tangent1 * m1.x ,
                                                     w.value0 * p0.y + w.tangent0 * m0.y + w.value1 * p1.y + w.tangent1 * m1.y ,
                                                     w.value0 * p0.z + w.tangent0 * m0.z + w.value1 * p1.z + w.tangent1 * m1.z ,
                                                     w.value0 * p0.w + w.tangent0 * m0.w + w.value1 * p1.w + w.tangent1 * m1.w ) );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CTrackSampler::SampleRotation( const CRotationTrack& track, Float32 time, TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 cursor = 0;
    return SampleRotation( track, time, cursor, mode );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CTrackSampler::SampleVector( const CVectorTrack& track, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = track.GetKeyCount();
    const MATH::TFloat32Vector3D* values = track.GetValues();
    if ( 0 == count )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );

    const TAnimationTrackEncoding encoding = track.GetEncoding();
    if ( ANIMATIONTRACKENCODING_CONSTANT == encoding )
        return values[ 0 ];

    if ( ANIMATIONTRACKENCODING_UNIFORM == encoding )
    {
        UInt32 frame = 0;
        Float32 u = 0.0f;
        const bool between = FindFrame( time, track.GetFrameRate(), count, frame, u );
        cursor = frame;
        return between ? Lerp( values[ frame ], values[ frame+1 ], u ) : values[ frame ];
    }

    const Float32* times = track.GetTimes();
    if ( !( time > times[ 0 ] ) || 1 == count )
    {
        cursor = 0;
        return values[ 0 ];
    }
    if ( time >= times[ count-1 ] )
    {
        cursor = count - 1;
        return values[ count-1 ];
    }
    const UInt32 i = FindSegment( times, count, time, cursor );
    if ( ANIMATIONTRACKENCODING_KEYED_STEP == encoding )
        return values[ i ];

    const Float32 spacing = times[ i+1 ] - times[ i ];
    const Float32 u = ( time - times[ i ] ) / spacing;
    if ( ANIMATIONTRACKENCODING_KEYED_LINEAR == encoding )
        return Lerp( values[ i ], values[ i+1 ], u );

    const SHermiteWeights w( u, spacing );
    const MATH::TFloat32Vector3D& p0 = values[ i ];
    const MATH::TFloat32Vector3D& m0 = track.GetOutTangents()[ i ];
    const MATH::TFloat32Vector3D& p1 = values[ i+1 ];
    const MATH::TFloat32Vector3D& m1 = track.GetInTangents()[ i+1 ];
    return MATH::TFloat32Vector3D( w.value0 * p0.x + w.tangent0 * m0.x + w.value1 * p1.x + w.tangent1 * m1.x ,
                                   w.value0 * p0.y + w.tangent0 * m0.y + w.value1 * p1.y + w.tangent1 * m1.y ,
                                   w.value0 * p0.z + w.tangent0 * m0.z + w.value1 * p1.z + w.tangent1 * m1.z );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CTrackSampler::SampleVector( const CVectorTrack& track, Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 cursor = 0;
    return SampleVector( track, time, cursor );
}

/*-------------------------------------------------------------------------*/

Float32
CTrackSampler::SampleScalar( const CScalarTrack& track, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = track.GetKeyCount();
    if ( 0 == count )
        return 0.0f;

    const TAnimationTrackEncoding encoding = track.GetEncoding();
    if ( ANIMATIONTRACKENCODING_KEYED_CUBIC == encoding )
    {
        // a time that is not a number counts as the start
        return track.GetCurve().Evaluate( time == time ? time : 0.0f, cursor );
    }

    const Float32* values = track.GetValues();
    if ( ANIMATIONTRACKENCODING_CONSTANT == encoding )
        return values[ 0 ];

    if ( ANIMATIONTRACKENCODING_UNIFORM == encoding )
    {
        UInt32 frame = 0;
        Float32 u = 0.0f;
        const bool between = FindFrame( time, track.GetFrameRate(), count, frame, u );
        cursor = frame;
        return between ? values[ frame ] * ( 1.0f - u ) + values[ frame+1 ] * u : values[ frame ];
    }

    const Float32* times = track.GetTimes();
    if ( !( time > times[ 0 ] ) || 1 == count )
    {
        cursor = 0;
        return values[ 0 ];
    }
    if ( time >= times[ count-1 ] )
    {
        cursor = count - 1;
        return values[ count-1 ];
    }
    const UInt32 i = FindSegment( times, count, time, cursor );
    if ( ANIMATIONTRACKENCODING_KEYED_STEP == encoding )
        return values[ i ];
    const Float32 u = ( time - times[ i ] ) / ( times[ i+1 ] - times[ i ] );
    return values[ i ] * ( 1.0f - u ) + values[ i+1 ] * u;
}

/*-------------------------------------------------------------------------*/

Float32
CTrackSampler::SampleScalar( const CScalarTrack& track, Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 cursor = 0;
    return SampleScalar( track, time, cursor );
}

/*-------------------------------------------------------------------------*/

Float32
CTrackSampler::WrapTime( Float64 time, Float32 duration, TAnimationLoopMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // time - time is 0 for finite values only
    if ( !( duration > 0.0f ) || !( 0.0 == time - time ) )
        return 0.0f;

    const Float64 length = duration;
    switch ( mode )
    {
        case ANIMATIONLOOPMODE_LOOP:
        {
            Float64 wrapped = fmod( time, length );
            if ( wrapped < 0.0 )
                wrapped += length;
            const Float32 result = static_cast< Float32 >( wrapped );
            return result < duration ? result : 0.0f;
        }
        case ANIMATIONLOOPMODE_PINGPONG:
        {
            Float64 wrapped = fmod( time, 2.0 * length );
            if ( wrapped < 0.0 )
                wrapped += 2.0 * length;
            if ( wrapped > length )
                wrapped = 2.0 * length - wrapped;
            return static_cast< Float32 >( wrapped );
        }
        default:
        {
            if ( time <= 0.0 )
                return 0.0f;
            return time >= length ? duration : static_cast< Float32 >( time );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTrackSampler::SampleClip( const CAnimationClip& clip  ,
                           Float32 time                ,
                           const Int32* trackBones     ,
                           UInt32* cursors             ,
                           CPose& pose                 ,
                           Float32* scalarValues       ,
                           TRotationBlendMode mode     ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 trackCount = clip.GetTrackCount();
    const UInt32 boneCount = pose.GetBoneCount();
    UInt8* flags = pose.GetFlagArray();
    // the arrays of the pose directly: the bone index is checked below
    MATH::TFloat32Quaternion* rotations = pose.GetRotations();
    MATH::TFloat32Vector4D* translations = pose.GetTranslations();
    MATH::TFloat32Vector4D* scales = pose.GetScales();
    for ( UInt32 i=0; i<trackCount; ++i )
    {
        UInt32 local = 0;
        UInt32& cursor = GUCEF_NULL != cursors ? cursors[ i ] : local;
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( i );
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
        {
            if ( GUCEF_NULL != scalarValues )
                scalarValues[ i ] = SampleScalar( *clip.GetScalarTrack( i ), time, cursor );
            continue;
        }
        const Int32 bone = GUCEF_NULL != trackBones ? trackBones[ i ] : -1;
        if ( bone < 0 || static_cast< UInt32 >( bone ) >= boneCount )
            continue;
        if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
            rotations[ bone ] = SampleRotation( *clip.GetRotationTrack( i ), time, cursor, mode );
        else
        if ( ANIMATIONTRACKCHANNEL_TRANSLATION == entry.channel )
        {
            const MATH::TFloat32Vector3D t = SampleVector( *clip.GetVectorTrack( i ), time, cursor );
            translations[ bone ] = MATH::TFloat32Vector4D( t.x, t.y, t.z, 0.0f );
        }
        else
        {
            const MATH::TFloat32Vector3D s = SampleVector( *clip.GetVectorTrack( i ), time, cursor );
            scales[ bone ] = MATH::TFloat32Vector4D( s.x, s.y, s.z, 0.0f );
        }
        flags[ bone ] = static_cast< UInt8 >( flags[ bone ] | CPose::POSEFLAG_WRITTEN );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
