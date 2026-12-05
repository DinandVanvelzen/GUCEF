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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#include "gucefANIMATION_CGucAnimBinaryCodec.h"
#define GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#endif /* GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H ? */

#include "gucefANIMATION_CClipBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CClipBaker::DefaultRotationTolerance = 0.05f;
const Float32 CClipBaker::DefaultTranslationTolerance = 0.0001f;
const Float32 CClipBaker::DefaultScaleTolerance = 0.001f;
const Float32 CClipBaker::DefaultScalarTolerance = 0.001f;
const Float32 CClipBaker::DefaultSampleRate = 30.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Vector3D TVector;
typedef GUCEF::vector< Float32 > TFloat32Vector;

namespace {

UInt32
ComponentsOf( TAnimationTrackChannel channel )
{
    switch ( channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION: return 4;
        case ANIMATIONTRACKCHANNEL_SCALAR: return 1;
        default: return 3;
    }
}

/*-------------------------------------------------------------------------*/

/** Linear interpolation of 'components' floats; quaternions in the hemisphere of 'a' and normalised */
void
Interpolate( const Float32* a, const Float32* b, Float32 t, UInt32 components, TAnimationTrackChannel channel, Float32* out )
{
    if ( ANIMATIONTRACKCHANNEL_ROTATION == channel )
    {
        const Float32 dot = a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ] + a[ 3 ] * b[ 3 ];
        const Float32 sign = dot < 0.0f ? -1.0f : 1.0f;
        Float32 length = 0.0f;
        for ( UInt32 c=0; c<4; ++c )
        {
            out[ c ] = a[ c ] + ( sign * b[ c ] - a[ c ] ) * t;
            length += out[ c ] * out[ c ];
        }
        length = sqrtf( length );
        if ( length > 0.0f )
        {
            for ( UInt32 c=0; c<4; ++c )
                out[ c ] /= length;
        }
        return;
    }
    for ( UInt32 c=0; c<components; ++c )
        out[ c ] = a[ c ] + ( b[ c ] - a[ c ] ) * t;
}

/*-------------------------------------------------------------------------*/

/** The samples of track 'entry' of the clip at 'count' times i / rate, the last one at the duration */
void
SampleEntry( const CAnimationClip& clip, UInt32 entry, Float32 rate, UInt32 count, Float32 duration, TFloat32Vector& values )
{
    const CAnimationClip::STrackEntry& info = clip.GetTrackEntry( entry );
    const UInt32 components = ComponentsOf( info.channel );
    values.resize( count * components );
    for ( UInt32 i=0; i<count; ++i )
    {
        Float32 t = static_cast< Float32 >( i ) / rate;
        if ( i + 1 == count || t > duration )
            t = duration;
        Float32* out = &values[ i * components ];
        switch ( info.channel )
        {
            case ANIMATIONTRACKCHANNEL_ROTATION:
            {
                TQuaternion q = CTrackSampler::SampleRotation( *clip.GetRotationTrack( entry ), t );
                // consecutive samples in one hemisphere
                if ( i > 0 )
                {
                    const Float32* previous = &values[ ( i - 1 ) * 4 ];
                    if ( previous[ 0 ] * q.x + previous[ 1 ] * q.y + previous[ 2 ] * q.z + previous[ 3 ] * q.w < 0.0f )
                        q = TQuaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
                }
                out[ 0 ] = q.x;
                out[ 1 ] = q.y;
                out[ 2 ] = q.z;
                out[ 3 ] = q.w;
                break;
            }
            case ANIMATIONTRACKCHANNEL_SCALAR:
            {
                out[ 0 ] = CTrackSampler::SampleScalar( *clip.GetScalarTrack( entry ), t );
                break;
            }
            default:
            {
                const TVector v = CTrackSampler::SampleVector( *clip.GetVectorTrack( entry ), t );
                out[ 0 ] = v.x;
                out[ 1 ] = v.y;
                out[ 2 ] = v.z;
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
AddBakedTrack( CAnimationClip& baked                    ,
               const CAnimationClip::STrackEntry& info  ,
               TAnimationTrackEncoding encoding         ,
               Float32 rate                             ,
               const Float32* times                     ,
               const Float32* values                    ,
               UInt32 count                             )
{
    const UInt32 components = ComponentsOf( info.channel );
    if ( ANIMATIONTRACKCHANNEL_ROTATION == info.channel )
    {
        GUCEF::vector< TQuaternion > keys( count );
        for ( UInt32 i=0; i<count; ++i )
            keys[ i ] = TQuaternion::FromXYZW( values[ i*4 ], values[ i*4+1 ], values[ i*4+2 ], values[ i*4+3 ] );
        CRotationTrack track;
        const bool set = ANIMATIONTRACKENCODING_CONSTANT == encoding ? track.SetConstant( keys[ 0 ] ) :
                         ( ANIMATIONTRACKENCODING_UNIFORM == encoding ? track.SetUniform( rate, &keys[ 0 ], count ) :
                                                                        track.SetKeyedLinear( times, &keys[ 0 ], count ) );
        return set && baked.AddRotationTrack( info.target, track, info.chainSample );
    }
    if ( ANIMATIONTRACKCHANNEL_SCALAR == info.channel )
    {
        CScalarTrack track;
        const bool set = ANIMATIONTRACKENCODING_CONSTANT == encoding ? track.SetConstant( values[ 0 ] ) :
                         ( ANIMATIONTRACKENCODING_UNIFORM == encoding ? track.SetUniform( rate, values, count ) :
                                                                        track.SetKeyedLinear( times, values, count ) );
        return set && baked.AddScalarTrack( info.target, track );
    }
    GUCEF::vector< TVector > keys( count );
    for ( UInt32 i=0; i<count; ++i )
        keys[ i ] = TVector( values[ i*components ], values[ i*components+1 ], values[ i*components+2 ] );
    CVectorTrack track;
    const bool set = ANIMATIONTRACKENCODING_CONSTANT == encoding ? track.SetConstant( keys[ 0 ] ) :
                     ( ANIMATIONTRACKENCODING_UNIFORM == encoding ? track.SetUniform( rate, &keys[ 0 ], count ) :
                                                                    track.SetKeyedLinear( times, &keys[ 0 ], count ) );
    if ( !set )
        return false;
    if ( ANIMATIONTRACKCHANNEL_TRANSLATION == info.channel )
        return baked.AddTranslationTrack( info.target, track, info.chainSample );
    return baked.AddScaleTrack( info.target, track, info.chainSample );
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipBaker::SSettings::SSettings( void )
    : sampleRate( 0.0f )
    , rotationTolerance( DefaultRotationTolerance )
    , translationTolerance( DefaultTranslationTolerance )
    , scaleTolerance( DefaultScaleTolerance )
    , scalarTolerance( DefaultScalarTolerance )
    , reduceKeys( true )
    , detectConstantTracks( true )
    , quantize( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CClipBaker::CClipBaker( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CClipBaker::GetTolerance( const SSettings& settings, TAnimationTrackChannel channel )
{GUCEF_TRACE;

    switch ( channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION: return settings.rotationTolerance;
        case ANIMATIONTRACKCHANNEL_TRANSLATION: return settings.translationTolerance;
        case ANIMATIONTRACKCHANNEL_SCALE: return settings.scaleTolerance;
        default: return settings.scalarTolerance;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CClipBaker::Error( const Float32* a, const Float32* b, UInt32 components, TAnimationTrackChannel channel )
{GUCEF_TRACE;

    switch ( channel )
    {
        case ANIMATIONTRACKCHANNEL_ROTATION:
        {
            // the angle between the rotations, in double: acos is coarse near 1 in float
            Float64 dot = 0.0;
            Float64 lengthA = 0.0;
            Float64 lengthB = 0.0;
            for ( UInt32 c=0; c<4; ++c )
            {
                dot += static_cast< Float64 >( a[ c ] ) * b[ c ];
                lengthA += static_cast< Float64 >( a[ c ] ) * a[ c ];
                lengthB += static_cast< Float64 >( b[ c ] ) * b[ c ];
            }
            if ( lengthA <= 0.0 || lengthB <= 0.0 )
                return 180.0f;
            dot = fabs( dot ) / sqrt( lengthA * lengthB );
            if ( dot > 1.0 )
                dot = 1.0;
            return static_cast< Float32 >( 2.0 * acos( dot ) * 180.0 / 3.14159265358979323846 );
        }
        case ANIMATIONTRACKCHANNEL_TRANSLATION:
        {
            Float32 sum = 0.0f;
            for ( UInt32 c=0; c<components; ++c )
                sum += ( a[ c ] - b[ c ] ) * ( a[ c ] - b[ c ] );
            return sqrtf( sum );
        }
        default:
        {
            Float32 largest = 0.0f;
            for ( UInt32 c=0; c<components; ++c )
            {
                const Float32 d = fabsf( a[ c ] - b[ c ] );
                largest = d > largest ? d : largest;
            }
            return largest;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CClipBaker::ReduceSamples( const Float32* values                ,
                           UInt32 components                    ,
                           UInt32 count                         ,
                           TAnimationTrackChannel channel       ,
                           Float32 tolerance                    ,
                           GUCEF::vector< UInt32 >& kept        )
{GUCEF_TRACE;

    kept.clear();
    if ( 0 == count )
        return;
    kept.push_back( 0 );
    if ( 1 == count )
        return;

    Float32 interpolated[ 4 ];
    UInt32 start = 0;
    UInt32 end = start + 2;
    while ( end < count )
    {
        // does the segment start..end reproduce every sample between them?
        bool fits = true;
        const Float32 span = static_cast< Float32 >( end - start );
        for ( UInt32 i=start+1; i<end && fits; ++i )
        {
            Interpolate( &values[ start * components ], &values[ end * components ], static_cast< Float32 >( i - start ) / span,
                         components, channel, interpolated );
            fits = Error( interpolated, &values[ i * components ], components, channel ) <= tolerance;
        }
        if ( fits )
        {
            ++end;
            continue;
        }
        // the sample before 'end' becomes a key
        start = end - 1;
        kept.push_back( start );
        end = start + 2;
    }
    kept.push_back( count - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CClipBaker::CopyAllButTracks( const CAnimationClip& source, CAnimationClip& target )
{GUCEF_TRACE;

    if ( &source == &target )
        return false;
    target.Clear();
    target.GetInfo() = source.GetInfo();
    target.GetRootMotion() = source.GetRootMotion();
    const CAnimationEventTrack& events = source.GetEvents();
    for ( UInt32 e=0; e<events.GetEventCount(); ++e )
    {
        const CAnimationEventTrack::SEvent& event = events.GetEvent( e );
        if ( !target.GetEvents().AddEvent( event.time, events.GetEventName( e ), event.intValue, event.floatValue, events.GetEventString( e ) ) )
            return false;
    }
    const CSyncMarkerTrack& markers = source.GetSyncMarkers();
    for ( UInt32 m=0; m<markers.GetMarkerCount(); ++m )
    {
        if ( !target.GetSyncMarkers().AddMarker( markers.GetMarker( m ).time, markers.GetMarkerName( m ) ) )
            return false;
    }
    for ( UInt32 c=0; c<source.GetChainCount(); ++c )
    {
        const CAnimationClip::SChain& chain = source.GetChain( c );
        if ( chain.arcFractions.empty() || !target.AddChain( chain.role, &chain.arcFractions[ 0 ], static_cast< UInt32 >( chain.arcFractions.size() ) ) )
            return false;
    }
    target.GetExtras() = source.GetExtras();
    for ( UInt32 o=0; o<source.GetOpaqueChunkCount(); ++o )
    {
        const CAnimationClip::SOpaqueChunk& chunk = source.GetOpaqueChunk( o );
        target.AddOpaqueChunk( chunk.fourCC, chunk.flags, chunk.data.GetConstBufferPtr(), chunk.data.GetDataSize() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClipBaker::Bake( const CAnimationClip& source, CAnimationClip& baked, CORE::CString* reason ) const
{GUCEF_TRACE;

    return Bake( source, baked, SSettings(), reason );
}

/*-------------------------------------------------------------------------*/

bool
CClipBaker::Bake( const CAnimationClip& source, CAnimationClip& baked, const SSettings& settings, CORE::CString* reason ) const
{GUCEF_TRACE;

    CORE::CString why;
    if ( !source.Validate( &why ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the clip is not valid: " + why;
        return false;
    }
    if ( !( settings.sampleRate >= 0.0f ) || !( settings.rotationTolerance >= 0.0f ) || !( settings.translationTolerance >= 0.0f ) ||
         !( settings.scaleTolerance >= 0.0f ) || !( settings.scalarTolerance >= 0.0f ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the rate and the tolerances may not be negative";
        return false;
    }

    // uniform sampling over the duration
    const Float32 duration = source.GetInfo().duration;
    Float32 rate = settings.sampleRate > 0.0f ? settings.sampleRate : source.GetInfo().frameRate;
    if ( !( rate > 0.0f ) )
        rate = DefaultSampleRate;
    UInt32 intervals = static_cast< UInt32 >( floorf( duration * rate + 0.5f ) );
    if ( 0 == intervals && duration > 0.0f )
        intervals = 1;
    const UInt32 count = intervals + 1;
    const Float32 effectiveRate = intervals > 0 ? static_cast< Float32 >( intervals ) / duration : rate;

    CAnimationClip result;
    if ( !CopyAllButTracks( source, result ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = "the parts of the clip could not be copied";
        return false;
    }
    if ( settings.sampleRate > 0.0f || !( result.GetInfo().frameRate > 0.0f ) )
        result.GetInfo().frameRate = effectiveRate;

    TFloat32Vector values;
    TFloat32Vector keyValues;
    TFloat32Vector keyTimes;
    GUCEF::vector< UInt32 > kept;
    for ( UInt32 e=0; e<source.GetTrackCount(); ++e )
    {
        const CAnimationClip::STrackEntry& info = source.GetTrackEntry( e );
        const UInt32 components = ComponentsOf( info.channel );
        const Float32 tolerance = GetTolerance( settings, info.channel );
        SampleEntry( source, e, effectiveRate, count, duration, values );

        bool constant = settings.detectConstantTracks || 1 == count;
        for ( UInt32 i=1; i<count && constant; ++i )
            constant = Error( &values[ 0 ], &values[ i * components ], components, info.channel ) <= tolerance;

        bool added = false;
        if ( constant )
        {
            added = AddBakedTrack( result, info, ANIMATIONTRACKENCODING_CONSTANT, 0.0f, GUCEF_NULL, &values[ 0 ], 1 );
        }
        else
        if ( settings.reduceKeys )
        {
            ReduceSamples( &values[ 0 ], components, count, info.channel, tolerance, kept );
            keyTimes.resize( kept.size() );
            keyValues.resize( kept.size() * components );
            for ( size_t k=0; k<kept.size(); ++k )
            {
                keyTimes[ k ] = kept[ k ] + 1 == count ? duration : static_cast< Float32 >( kept[ k ] ) / effectiveRate;
                for ( UInt32 c=0; c<components; ++c )
                    keyValues[ k * components + c ] = values[ kept[ k ] * components + c ];
            }
            added = AddBakedTrack( result, info, ANIMATIONTRACKENCODING_KEYED_LINEAR, 0.0f, &keyTimes[ 0 ], &keyValues[ 0 ], static_cast< UInt32 >( kept.size() ) );
        }
        else
        {
            added = AddBakedTrack( result, info, ANIMATIONTRACKENCODING_UNIFORM, effectiveRate, GUCEF_NULL, &values[ 0 ], count );
        }
        if ( !added )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the baked track of \"" + info.target + "\" could not be made";
            return false;
        }
    }

    if ( settings.quantize )
    {
        CGucAnimBinaryCodec codec;
        codec.SetPackSampledRotations( true );
        codec.SetUseHalfFloatVectors( true );
        CORE::CDynamicBuffer file;
        CAnimationClip quantized;
        if ( !codec.WriteClipToBuffer( result, file, why ) ||
             !codec.ReadClipFromMemory( file.GetConstBufferPtr(), file.GetDataSize(), quantized, why ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "quantisation through the binary codec failed: " + why;
            return false;
        }
        baked = quantized;
        return true;
    }
    baked = result;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
