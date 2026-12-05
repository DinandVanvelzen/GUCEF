/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include <algorithm>
#include <math.h>

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#include "assetcookerOGRE_CNodeAnimationSampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  How far linear playback between two cooked keys may be from a cubic spline of the source. A turn between two keys
 *  of a curve is limited too: up to it nlerp (skeletons) and slerp (scene files) differ by less than 0.01 degrees.
 *  The depth and the shortest span bound the keys that a curve with extreme tangents can cost
 */
static const Float32 CurveTurnTolerance = 0.05f;
static const Float32 CurveMoveTolerance = 0.0001f;
static const Float32 CurveScaleTolerance = 0.001f;
static const Float32 MaxCurveKeyTurnDegrees = 20.0f;
static const UInt32 MaxCurveDepth = 10;
static const Float32 MinCurveSpan = 0.001f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsCubic( const ASSETCONVERTER::CAssetAnimationChannel& channel, UInt32 components )
{GUCEF_TRACE;

    return ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation && channel.values.size() / channel.times.size() >= 3 * (size_t) components;
}

/*-------------------------------------------------------------------------*/

/** One of the parts of a cubic spline key: 0 the incoming tangent, 1 the value, 2 the outgoing tangent */
static void
ReadKeyPart( const ASSETCONVERTER::CAssetAnimationChannel& channel, size_t key, UInt32 part, UInt32 components, Float32* out )
{GUCEF_TRACE;

    const size_t stride = channel.values.size() / channel.times.size();
    for ( UInt32 i=0; i<components; ++i )
    {
        const size_t index = key * stride + part * components + i;
        out[ i ] = index < channel.values.size() ? channel.values[ index ] : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The value at a time inside the cubic spline segment that begins at the key 'previous', as the keyed sampler of
 *  gucefANIMATION evaluates it. False when the keys make no valid track
 */
static bool
SampleCubicSegment( const ASSETCONVERTER::CAssetAnimationChannel& channel, size_t previous, Float32 time, UInt32 components, Float32* out )
{GUCEF_TRACE;

    // the segment as a track of its two keys, from time 0
    const Float32 times[ 2 ] = { 0.0f, channel.times[ previous+1 ] - channel.times[ previous ] };
    const Float32 local = time - channel.times[ previous ];
    Float32 parts[ 2 ][ 3 ][ 4 ];
    for ( UInt32 k=0; k<2; ++k )
        for ( UInt32 part=0; part<3; ++part )
            ReadKeyPart( channel, previous + k, part, components, parts[ k ][ part ] );

    if ( 4 == components )
    {
        MATH::TFloat32Quaternion keys[ 3 ][ 2 ];
        for ( UInt32 k=0; k<2; ++k )
            for ( UInt32 part=0; part<3; ++part )
                keys[ part ][ k ] = MATH::TFloat32Quaternion::FromXYZW( parts[ k ][ part ][ 0 ], parts[ k ][ part ][ 1 ], parts[ k ][ part ][ 2 ], parts[ k ][ part ][ 3 ] );
        ANIMATION::CRotationTrack track;
        if ( !track.SetKeyedCubic( times, keys[ 0 ], keys[ 1 ], keys[ 2 ], 2 ) )
            return false;
        const MATH::TFloat32Quaternion q = ANIMATION::CTrackSampler::SampleRotation( track, local );
        out[ 0 ] = q.x; out[ 1 ] = q.y; out[ 2 ] = q.z; out[ 3 ] = q.w;
        return true;
    }

    MATH::TFloat32Vector3D keys[ 3 ][ 2 ];
    for ( UInt32 k=0; k<2; ++k )
        for ( UInt32 part=0; part<3; ++part )
            keys[ part ][ k ] = MATH::TFloat32Vector3D( parts[ k ][ part ][ 0 ], parts[ k ][ part ][ 1 ], parts[ k ][ part ][ 2 ] );
    ANIMATION::CVectorTrack track;
    if ( !track.SetKeyedCubic( times, keys[ 0 ], keys[ 1 ], keys[ 2 ], 2 ) )
        return false;
    const MATH::TFloat32Vector3D v = ANIMATION::CTrackSampler::SampleVector( track, local );
    out[ 0 ] = v.x; out[ 1 ] = v.y; out[ 2 ] = v.z;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The angle in degrees between two orientations; accurate for small angles too */
static Float32
DegreesApart( const Ogre::Quaternion& a, const Ogre::Quaternion& b )
{GUCEF_TRACE;

    const Ogre::Quaternion d = a.Inverse() * b;
    const double sine = sqrt( (double) d.x * d.x + (double) d.y * d.y + (double) d.z * d.z );
    return (Float32) Ogre::Radian( (Ogre::Real) ( 2.0 * atan2( sine, fabs( (double) d.w ) ) ) ).valueDegrees();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CNodeAnimationSampler::CNodeAnimationSampler( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetAnimation& animation, UInt32 node )
    : m_rest()
{GUCEF_TRACE;

    m_channels[ 0 ] = m_channels[ 1 ] = m_channels[ 2 ] = GUCEF_NULL;
    if ( node < scene.nodes.size() )
        m_rest = CSceneMath::ToTrs( scene.nodes[ node ].transform );
    for ( size_t c=0; c<animation.channels.size(); ++c )
    {
        const ASSETCONVERTER::CAssetAnimationChannel& channel = animation.channels[ c ];
        if ( channel.targetNode != node || channel.times.empty() )
            continue;
        if ( channel.path <= ASSETCONVERTER::ANIMATIONPATH_SCALE && GUCEF_NULL == m_channels[ channel.path ] )
            m_channels[ channel.path ] = &channel;
    }
}

/*-------------------------------------------------------------------------*/

bool
CNodeAnimationSampler::IsAnimated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_channels[ 0 ] || GUCEF_NULL != m_channels[ 1 ] || GUCEF_NULL != m_channels[ 2 ];
}

/*-------------------------------------------------------------------------*/

bool
CNodeAnimationSampler::HasStepKeys( void ) const
{GUCEF_TRACE;

    for ( UInt32 p=0; p<3; ++p )
        if ( GUCEF_NULL != m_channels[ p ] && ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP == m_channels[ p ]->interpolation && m_channels[ p ]->times.size() > 1 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

const CSceneMath::STrs&
CNodeAnimationSampler::GetRest( void ) const
{GUCEF_TRACE;

    return m_rest;
}

/*-------------------------------------------------------------------------*/

void
CNodeAnimationSampler::GetKeyTimes( TFloatVector& times ) const
{GUCEF_TRACE;

    times.clear();
    for ( UInt32 p=0; p<3; ++p )
        if ( GUCEF_NULL != m_channels[ p ] )
            times.insert( times.end(), m_channels[ p ]->times.begin(), m_channels[ p ]->times.end() );
    std::sort( times.begin(), times.end() );
    times.erase( std::unique( times.begin(), times.end() ), times.end() );
}

/*-------------------------------------------------------------------------*/

UInt32
CNodeAnimationSampler::AddCurveTimes( TFloatVector& times ) const
{GUCEF_TRACE;

    if ( times.size() < 2 )
        return 0;
    TFloatVector result;
    result.reserve( times.size() );
    result.push_back( times[ 0 ] );
    for ( size_t k=1; k<times.size(); ++k )
    {
        SubdivideCurve( times[ k-1 ], times[ k ], 0, result );
        result.push_back( times[ k ] );
    }
    const UInt32 added = (UInt32) ( result.size() - times.size() );
    times.swap( result );
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CNodeAnimationSampler::FollowsCurve( Float32 from, Float32 to ) const
{GUCEF_TRACE;

    for ( UInt32 p=0; p<3; ++p )
    {
        const ASSETCONVERTER::CAssetAnimationChannel* channel = m_channels[ p ];
        const UInt32 components = ASSETCONVERTER::ANIMATIONPATH_ROTATION == p ? 4 : 3;
        if ( GUCEF_NULL == channel || channel->times.size() < 2 || !IsCubic( *channel, components ) )
            continue;
        // outside its keys a channel holds its value
        if ( !( to > channel->times[ 0 ] ) || !( from < channel->times[ channel->times.size()-1 ] ) )
            continue;

        // the quaternions are used for rotations only
        Float32 a[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        Float32 b[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        SamplePath( p, from, a );
        SamplePath( p, to, b );
        const Ogre::Quaternion qa( a[ 3 ], a[ 0 ], a[ 1 ], a[ 2 ] );
        const Ogre::Quaternion qb( b[ 3 ], b[ 0 ], b[ 1 ], b[ 2 ] );
        if ( 4 == components && DegreesApart( qa, qb ) > MaxCurveKeyTurnDegrees )
            return false;

        // a curve can cross its chord half way, so it is compared at the quarters too
        for ( UInt32 quarter=1; quarter<4; ++quarter )
        {
            const Float32 t = 0.25f * (Float32) quarter;
            Float32 curve[ 4 ];
            SamplePath( p, from + ( to - from ) * t, curve );
            if ( 4 == components )
            {
                Ogre::Quaternion straight = Ogre::Quaternion::Slerp( t, qa, qb, true );
                straight.normalise();
                if ( DegreesApart( straight, Ogre::Quaternion( curve[ 3 ], curve[ 0 ], curve[ 1 ], curve[ 2 ] ) ) > CurveTurnTolerance )
                    return false;
                continue;
            }
            const Float32 tolerance = ASSETCONVERTER::ANIMATIONPATH_SCALE == p ? CurveScaleTolerance : CurveMoveTolerance;
            for ( UInt32 i=0; i<components; ++i )
                if ( fabsf( a[ i ] + ( b[ i ] - a[ i ] ) * t - curve[ i ] ) > tolerance )
                    return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CNodeAnimationSampler::SubdivideCurve( Float32 from, Float32 to, UInt32 depth, TFloatVector& times ) const
{GUCEF_TRACE;

    if ( depth >= MaxCurveDepth || !( to - from > 2.0f * MinCurveSpan ) || FollowsCurve( from, to ) )
        return;
    const Float32 middle = from + ( to - from ) * 0.5f;
    SubdivideCurve( from, middle, depth+1, times );
    times.push_back( middle );
    SubdivideCurve( middle, to, depth+1, times );
}

/*-------------------------------------------------------------------------*/

void
CNodeAnimationSampler::ReadKey( const ASSETCONVERTER::CAssetAnimationChannel& channel, UInt32 key, UInt32 components, Float32* out )
{GUCEF_TRACE;

    const size_t keys = channel.times.size();
    const size_t stride = keys > 0 ? channel.values.size() / keys : 0;
    const size_t offset = ( ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation && stride >= 3 * components ) ? components : 0;
    for ( UInt32 i=0; i<components; ++i )
    {
        const size_t index = (size_t) key * stride + offset + i;
        out[ i ] = index < channel.values.size() ? channel.values[ index ] : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CNodeAnimationSampler::SamplePath( UInt32 path, Float32 time, Float32* out ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetAnimationChannel& channel = *m_channels[ path ];
    const UInt32 components = ASSETCONVERTER::ANIMATIONPATH_ROTATION == path ? 4 : 3;
    const size_t keys = channel.times.size();

    // before the first and after the last key the value holds
    if ( keys == 1 || time <= channel.times[ 0 ] )
    {
        ReadKey( channel, 0, components, out );
        return;
    }
    if ( time >= channel.times[ keys-1 ] )
    {
        ReadKey( channel, (UInt32) keys-1, components, out );
        return;
    }
    size_t next = 1;
    while ( next < keys-1 && channel.times[ next ] < time )
        ++next;
    const size_t previous = next - 1;
    if ( IsCubic( channel, components ) && channel.times[ next ] > channel.times[ previous ] &&
         SampleCubicSegment( channel, previous, time, components, out ) )
        return;
    Float32 a[ 4 ];
    Float32 b[ 4 ];
    ReadKey( channel, (UInt32) previous, components, a );
    ReadKey( channel, (UInt32) next, components, b );
    if ( ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP == channel.interpolation )
    {
        for ( UInt32 i=0; i<components; ++i )
            out[ i ] = time < channel.times[ next ] ? a[ i ] : b[ i ];
        return;
    }
    const Float32 span = channel.times[ next ] - channel.times[ previous ];
    const Float32 t = span > 0.0f ? ( time - channel.times[ previous ] ) / span : 0.0f;
    if ( 4 == components )
    {
        const Ogre::Quaternion qa( a[ 3 ], a[ 0 ], a[ 1 ], a[ 2 ] );
        const Ogre::Quaternion qb( b[ 3 ], b[ 0 ], b[ 1 ], b[ 2 ] );
        Ogre::Quaternion q = Ogre::Quaternion::Slerp( t, qa, qb, true );
        q.normalise();
        out[ 0 ] = (Float32) q.x; out[ 1 ] = (Float32) q.y; out[ 2 ] = (Float32) q.z; out[ 3 ] = (Float32) q.w;
        return;
    }
    for ( UInt32 i=0; i<components; ++i )
        out[ i ] = a[ i ] + ( b[ i ] - a[ i ] ) * t;
}

/*-------------------------------------------------------------------------*/

CSceneMath::STrs
CNodeAnimationSampler::Sample( Float32 time ) const
{GUCEF_TRACE;

    CSceneMath::STrs trs = m_rest;
    Float32 values[ 4 ];
    if ( GUCEF_NULL != m_channels[ ASSETCONVERTER::ANIMATIONPATH_TRANSLATION ] )
    {
        SamplePath( ASSETCONVERTER::ANIMATIONPATH_TRANSLATION, time, values );
        trs.position = Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] );
    }
    if ( GUCEF_NULL != m_channels[ ASSETCONVERTER::ANIMATIONPATH_ROTATION ] )
    {
        SamplePath( ASSETCONVERTER::ANIMATIONPATH_ROTATION, time, values );
        trs.rotation = Ogre::Quaternion( values[ 3 ], values[ 0 ], values[ 1 ], values[ 2 ] );
        trs.rotation.normalise();
    }
    if ( GUCEF_NULL != m_channels[ ASSETCONVERTER::ANIMATIONPATH_SCALE ] )
    {
        SamplePath( ASSETCONVERTER::ANIMATIONPATH_SCALE, time, values );
        trs.scale = Ogre::Vector3( values[ 0 ], values[ 1 ], values[ 2 ] );
    }
    return trs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
