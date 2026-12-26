/*
 *  AssetConverterLib: the foot goals of a humanoid role space clip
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

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#include "gucefANIMATION_CHumanoidFootIk.h"
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#include "gucefANIMATION_CTrackSampler.h"
#define GUCEF_ANIMATION_CTRACKSAMPLER_H
#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H
#include "AssetConverterLib_CAssetHumanoidGoals.h"
#define ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H
#endif /* ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVector;

/** Turns a vector about +Y as the root motion extraction does: a quarter turn takes +Z to +X */
TVector
Turn( Float32 yaw, const TVector& v )
{
    const Float32 c = cosf( yaw );
    const Float32 s = sinf( yaw );
    return TVector( c * v.x + s * v.z, v.y, c * v.z - s * v.x );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CAssetHumanoidGoals::RemoveRootMotion( const MATH::TFloat32Vector3D& rootPlace, ANIMATION::CAnimationClip& clip )
{GUCEF_TRACE;

    // the samples of the clip: the rate and the count the root motion extraction uses
    const Float32 duration = clip.GetInfo().duration;
    const bool moves = !clip.GetRootMotion().IsEmpty() && duration > 0.0f && clip.GetInfo().frameRate > 0.0f;
    const Float32 intervalCount = moves ? floorf( duration * clip.GetInfo().frameRate + 0.5f ) : 1.0f;
    const UInt32 intervals = intervalCount < 1.0f ? 1 : static_cast< UInt32 >( intervalCount );
    const UInt32 count = intervals + 1;

    UInt32 feet = 0;
    for ( UInt32 foot=0; foot<2; ++foot )
    {
        Int32 entries[ 3 ];
        bool found = true;
        for ( UInt32 c=0; c<3; ++c )
        {
            entries[ c ] = clip.FindTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( 0 == foot, c ), ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR );
            found = found && entries[ c ] >= 0;
        }
        if ( !found )
            continue;
        ++feet;
        if ( !moves )
            continue;

        GUCEF::vector< Float32 > values[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            values[ c ].resize( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float32 time = i >= intervals ? duration : duration * static_cast< Float32 >( i ) / static_cast< Float32 >( intervals );
            const TVector goal( ANIMATION::CTrackSampler::SampleScalar( *clip.GetScalarTrack( static_cast< UInt32 >( entries[ 0 ] ) ), time ),
                                ANIMATION::CTrackSampler::SampleScalar( *clip.GetScalarTrack( static_cast< UInt32 >( entries[ 1 ] ) ), time ),
                                ANIMATION::CTrackSampler::SampleScalar( *clip.GetScalarTrack( static_cast< UInt32 >( entries[ 2 ] ) ), time ) );
            const ANIMATION::SRootMotionSample motion = clip.GetRootMotion().Sample( time );
            const TVector kept = Turn( -motion.yaw, goal + rootPlace - TVector( motion.x, motion.y, motion.z ) ) - rootPlace;
            values[ 0 ][ i ] = kept.x;
            values[ 1 ][ i ] = kept.y;
            values[ 2 ][ i ] = kept.z;
        }
        for ( UInt32 c=0; c<3; ++c )
        {
            ANIMATION::CScalarTrack track;
            if ( track.SetUniform( static_cast< Float32 >( intervals ) / duration, &values[ c ][ 0 ], count ) )
                clip.SetScalarTrack( static_cast< UInt32 >( entries[ c ] ), track );
        }
    }
    return feet;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
