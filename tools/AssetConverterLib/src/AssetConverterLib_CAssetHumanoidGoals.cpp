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

const char* const SourceNames[ 2 ] = { "LeftFootT", "RightFootT" };
const char* const Components[ 3 ] = { ".x", ".y", ".z" };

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
CAssetHumanoidGoals::AddFootGoals( const CAssetMuscleClipBuilder& builder, ANIMATION::CAnimationClip& clip )
{GUCEF_TRACE;

    // the samples of the clip: the rate and the count the root motion extraction uses
    const Float32 duration = clip.GetInfo().duration;
    if ( !( duration > 0.0f ) || !( clip.GetInfo().frameRate > 0.0f ) )
        return 0;
    const Float32 intervalCount = floorf( duration * clip.GetInfo().frameRate + 0.5f );
    const UInt32 intervals = intervalCount < 1.0f ? 1 : static_cast< UInt32 >( intervalCount );
    const Float32 rate = static_cast< Float32 >( intervals ) / duration;
    const UInt32 count = intervals + 1;
    const TVector place = builder.GetRootPlace();
    const bool moves = !clip.GetRootMotion().IsEmpty();

    UInt32 added = 0;
    for ( UInt32 foot=0; foot<2; ++foot )
    {
        const ANIMATION::CScalarTrack* sources[ 3 ];
        bool found = true;
        for ( UInt32 c=0; c<3 && found; ++c )
        {
            const Int32 entry = clip.FindTrack( CORE::CString( SourceNames[ foot ] ) + Components[ c ], ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR );
            sources[ c ] = entry < 0 ? GUCEF_NULL : clip.GetScalarTrack( static_cast< UInt32 >( entry ) );
            found = GUCEF_NULL != sources[ c ];
        }
        if ( !found )
            continue;

        GUCEF::vector< Float32 > values[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            values[ c ].resize( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            const Float32 time = i >= intervals ? duration : duration * static_cast< Float32 >( i ) / static_cast< Float32 >( intervals );
            const TVector goal = builder.GetRolePosition( TVector( ANIMATION::CTrackSampler::SampleScalar( *sources[ 0 ], time ),
                                                                   ANIMATION::CTrackSampler::SampleScalar( *sources[ 1 ], time ),
                                                                   ANIMATION::CTrackSampler::SampleScalar( *sources[ 2 ], time ) ) );
            TVector kept = goal;
            if ( moves )
            {
                const ANIMATION::SRootMotionSample motion = clip.GetRootMotion().Sample( time );
                kept = Turn( -motion.yaw, goal - TVector( motion.x, motion.y, motion.z ) );
            }
            const TVector offset = kept - place;
            values[ 0 ][ i ] = offset.x;
            values[ 1 ][ i ] = offset.y;
            values[ 2 ][ i ] = offset.z;
        }

        bool written = true;
        for ( UInt32 c=0; c<3 && written; ++c )
        {
            ANIMATION::CScalarTrack track;
            written = track.SetUniform( rate, &values[ c ][ 0 ], count ) &&
                      clip.AddScalarTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( 0 == foot, c ), track );
        }
        if ( written )
            ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
