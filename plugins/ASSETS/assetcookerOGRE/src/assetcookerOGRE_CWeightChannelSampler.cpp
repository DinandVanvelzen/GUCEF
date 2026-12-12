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

#include "assetcookerOGRE_CWeightChannelSampler.h"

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

static const UInt32 MaxCurveDepth = 8;
static const Float32 CurveTolerance = 0.001f;
static const Float32 StepHoldGap = 1e-4f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWeightChannelSampler::CWeightChannelSampler( const ASSETCONVERTER::CAssetAnimationChannel& channel, UInt32 targetCount )
    : m_channel( channel )
    , m_targetCount( targetCount )
    , m_stride( 0 )
    , m_cubic( false )
{GUCEF_TRACE;

    if ( !channel.times.empty() )
        m_stride = channel.values.size() / channel.times.size();
    m_cubic = ASSETCONVERTER::ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation && m_stride >= (size_t) 3 * targetCount;
}

/*-------------------------------------------------------------------------*/

void
CWeightChannelSampler::ReadKey( UInt32 key, Float32* out ) const
{GUCEF_TRACE;

    // the value of a cubic spline key is the middle of its three parts
    const size_t offset = m_cubic ? m_targetCount : 0;
    for ( UInt32 i=0; i<m_targetCount; ++i )
    {
        const size_t index = (size_t) key * m_stride + offset + i;
        out[ i ] = ( offset + i < m_stride && index < m_channel.values.size() ) ? m_channel.values[ index ] : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightChannelSampler::Sample( Float32 time, Float32* out ) const
{GUCEF_TRACE;

    const TFloatVector& times = m_channel.times;
    const size_t keys = times.size();
    if ( 0 == keys )
    {
        for ( UInt32 i=0; i<m_targetCount; ++i )
            out[ i ] = 0.0f;
        return;
    }

    // before the first and after the last key the value holds
    if ( 1 == keys || time <= times[ 0 ] )
    {
        ReadKey( 0, out );
        return;
    }
    if ( time >= times[ keys-1 ] )
    {
        ReadKey( (UInt32) keys-1, out );
        return;
    }
    size_t next = 1;
    while ( next < keys-1 && times[ next ] < time )
        ++next;
    const size_t previous = next - 1;

    GUCEF::vector< Float32 > a( m_targetCount, 0.0f );
    GUCEF::vector< Float32 > b( m_targetCount, 0.0f );
    if ( 0 == m_targetCount )
        return;
    ReadKey( (UInt32) previous, &a[ 0 ] );
    ReadKey( (UInt32) next, &b[ 0 ] );
    const Float32 span = times[ next ] - times[ previous ];

    if ( ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP == m_channel.interpolation )
    {
        for ( UInt32 i=0; i<m_targetCount; ++i )
            out[ i ] = time < times[ next ] ? a[ i ] : b[ i ];
        return;
    }
    const Float32 t = span > 0.0f ? ( time - times[ previous ] ) / span : 0.0f;
    if ( m_cubic && span > 0.0f )
    {
        // the glTF Hermite curve: the out tangent of the previous key and the in tangent of the next, scaled by the span
        const Float32 t2 = t * t;
        const Float32 t3 = t2 * t;
        const Float32 h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;
        const Float32 h10 = t3 - 2.0f * t2 + t;
        const Float32 h01 = -2.0f * t3 + 3.0f * t2;
        const Float32 h11 = t3 - t2;
        for ( UInt32 i=0; i<m_targetCount; ++i )
        {
            const size_t outTangent = (size_t) previous * m_stride + 2 * m_targetCount + i;
            const size_t inTangent = (size_t) next * m_stride + i;
            const Float32 m0 = outTangent < m_channel.values.size() ? m_channel.values[ outTangent ] : 0.0f;
            const Float32 m1 = inTangent < m_channel.values.size() ? m_channel.values[ inTangent ] : 0.0f;
            out[ i ] = h00 * a[ i ] + h10 * span * m0 + h01 * b[ i ] + h11 * span * m1;
        }
        return;
    }
    for ( UInt32 i=0; i<m_targetCount; ++i )
        out[ i ] = a[ i ] + ( b[ i ] - a[ i ] ) * t;
}

/*-------------------------------------------------------------------------*/

bool
CWeightChannelSampler::FollowsCurve( Float32 from, Float32 to ) const
{GUCEF_TRACE;

    if ( 0 == m_targetCount )
        return true;
    GUCEF::vector< Float32 > a( m_targetCount, 0.0f );
    GUCEF::vector< Float32 > b( m_targetCount, 0.0f );
    GUCEF::vector< Float32 > curve( m_targetCount, 0.0f );
    Sample( from, &a[ 0 ] );
    Sample( to, &b[ 0 ] );
    // a curve can cross its chord half way, so it is compared at the quarters too
    for ( UInt32 quarter=1; quarter<4; ++quarter )
    {
        const Float32 t = 0.25f * (Float32) quarter;
        Sample( from + ( to - from ) * t, &curve[ 0 ] );
        for ( UInt32 i=0; i<m_targetCount; ++i )
            if ( fabsf( a[ i ] + ( b[ i ] - a[ i ] ) * t - curve[ i ] ) > CurveTolerance )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightChannelSampler::SubdivideCurve( Float32 from, Float32 to, UInt32 depth, TFloatVector& times ) const
{GUCEF_TRACE;

    if ( depth >= MaxCurveDepth || FollowsCurve( from, to ) )
        return;
    const Float32 middle = from + ( to - from ) * 0.5f;
    SubdivideCurve( from, middle, depth+1, times );
    times.push_back( middle );
    SubdivideCurve( middle, to, depth+1, times );
}

/*-------------------------------------------------------------------------*/

void
CWeightChannelSampler::GetPlaybackTimes( TFloatVector& times ) const
{GUCEF_TRACE;

    times = m_channel.times;
    const TFloatVector& keys = m_channel.times;
    for ( size_t k=1; k<keys.size(); ++k )
    {
        if ( ASSETCONVERTER::ANIMATIONINTERPOLATION_STEP == m_channel.interpolation )
        {
            if ( keys[ k ] - StepHoldGap > keys[ k-1 ] )
                times.push_back( keys[ k ] - StepHoldGap );
        }
        else
        if ( m_cubic && keys[ k ] > keys[ k-1 ] )
        {
            SubdivideCurve( keys[ k-1 ], keys[ k ], 0, times );
        }
    }
    std::sort( times.begin(), times.end() );
    times.erase( std::unique( times.begin(), times.end() ), times.end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */
