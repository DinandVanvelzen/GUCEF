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

#ifndef GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#define GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The root motion of one update, blended from the deltas of the sources that played, and
 *  the total of all updates since the last reset.
 *
 *  A delta is a planar rigid motion in the frame of the root at the start of the update: the translation (x, z planar,
 *  y vertical, metres) and the turn about +Y (yaw, radians, right-handed: a quarter turn takes +Z to +X). The blended
 *  delta is the weighted mean of the deltas: translations linearly and the turns as the weighted mean of their angles,
 *  which is the spherical blend of rotations that share their axis and, unlike a normalised quaternion blend, keeps
 *  turns of more than half a revolution in one update (many loops at once). The weights are normalised, so a single
 *  source counts whole whatever its weight.
 *
 *  The total composes the blended deltas (each in the frame the previous ones end in) in Float64, so long sessions
 *  do not drift. The static functions compose, invert and repeat rigid motions in the same convention.
 *
 *  Every member is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRootMotionAccumulator
{
    public:

    CRootMotionAccumulator( void );

    /** Starts an update: forgets the deltas of the previous one; the total is kept */
    void Begin( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Adds the delta of a source; weights of 0 or below and deltas that are not finite are ignored */
    void Add( const SRootMotionSample& delta, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a source added a delta since Begin() */
    bool HasDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The sum of the weights added since Begin() */
    Float32 GetTotalWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The blended delta of this update; no motion when nothing was added */
    SRootMotionSample GetDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Ends an update: composes the blended delta into the total */
    void End( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The composition of every update since the last ResetTotal(), in the frame of the root at that reset */
    SRootMotionSample GetTotal( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ResetTotal( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'first' then 'second', the second in the frame the first ends in */
    static SRootMotionSample Compose( const SRootMotionSample& first, const SRootMotionSample& second ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The motion that undoes 'motion' */
    static SRootMotionSample Invert( const SRootMotionSample& motion ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'motion' repeated 'count' times (a whole number, negative for the inverse), in closed form */
    static SRootMotionSample Repeat( const SRootMotionSample& motion, Float64 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The motion from root sample 'from' to root sample 'to' of one track, in the frame of 'from' */
    static SRootMotionSample Difference( const SRootMotionSample& from, const SRootMotionSample& to ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    Float64 m_x;
    Float64 m_y;
    Float64 m_z;
    Float64 m_yaw;
    Float64 m_weight;
    Float64 m_totalX;
    Float64 m_totalY;
    Float64 m_totalZ;
    Float64 m_totalYaw;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H ? */
