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

#ifndef GUCEF_ANIMATION_CTRACKSAMPLER_H
#define GUCEF_ANIMATION_CTRACKSAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_CROTATIONTRACK_H
#include "gucefANIMATION_CRotationTrack.h"
#define GUCEF_ANIMATION_CROTATIONTRACK_H
#endif /* GUCEF_ANIMATION_CROTATIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CVECTORTRACK_H
#include "gucefANIMATION_CVectorTrack.h"
#define GUCEF_ANIMATION_CVECTORTRACK_H
#endif /* GUCEF_ANIMATION_CVECTORTRACK_H ? */

#ifndef GUCEF_ANIMATION_CSCALARTRACK_H
#include "gucefANIMATION_CScalarTrack.h"
#define GUCEF_ANIMATION_CSCALARTRACK_H
#endif /* GUCEF_ANIMATION_CSCALARTRACK_H ? */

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

class CAnimationClip;
class CPose;

/*-------------------------------------------------------------------------*/

/**
 *  Evaluates tracks at a time. Before the first key and after the last key the first and last value are held; a track
 *  without keys gives the identity rotation, the zero vector or 0. A time that is not a number counts as the start.
 *  Cubic scalar tracks are CTCurves: outside their keys their wrap modes apply (clamping unless set otherwise).
 *
 *  The cursor is the index of the segment found last, owned by whoever plays the track (one per track). The search
 *  starts there and moves a few keys forward or backward, so playback is constant time per sample; a larger jump is
 *  a binary search. The result never depends on the value of the cursor. Cursor-free variants search every time.
 *
 *  Cubic keys are glTF cubic splines: Hermite per component with the tangents scaled by the key spacing, rotations
 *  normalised afterwards. Linear and uniform rotations take the shorter arc, as normalised linear interpolation or
 *  as slerp (the glTF rule for linear rotation keys) as asked.
 *
 *  Every function is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTrackSampler
{
    public:

    /**
     *  The segment i with times[ i ] <= time < times[ i + 1 ], clamped to 0 .. count - 2; 0 for fewer than two keys.
     *  'cursor' is the first guess and receives the result.
     */
    static UInt32 FindSegment( const Float32* times, UInt32 count, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static MATH::TFloat32Quaternion SampleRotation( const CRotationTrack& track, Float32 time, UInt32& cursor, TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static MATH::TFloat32Quaternion SampleRotation( const CRotationTrack& track, Float32 time, TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static MATH::TFloat32Vector3D SampleVector( const CVectorTrack& track, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static MATH::TFloat32Vector3D SampleVector( const CVectorTrack& track, Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static Float32 SampleScalar( const CScalarTrack& track, Float32 time, UInt32& cursor ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    static Float32 SampleScalar( const CScalarTrack& track, Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The clip-local time of an accumulated time: clamped for once and clamp-forever, wrapped into [ 0, duration )
     *  for loop and reflected for ping-pong. 0 for a duration of 0 or a time that is not finite.
     */
    static Float32 WrapTime( Float64 time, Float32 duration, TAnimationLoopMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Samples every track of a clip into a pose. All arrays have one element per entry of the track directory:
     *
     *  @param trackBones    the bone each entry writes, a negative or out of range index skips a transform track
     *  @param cursors       the sampling cursors, zeroed before first use; NULL to search every time
     *  @param pose          only the channels that have a track are written; the bones written are flagged
     *  @param scalarValues  receives the value of every scalar track at the index of its entry; NULL to skip them
     */
    static void SampleClip( const CAnimationClip& clip                       ,
                            Float32 time                                     ,
                            const Int32* trackBones                          ,
                            UInt32* cursors                                  ,
                            CPose& pose                                      ,
                            Float32* scalarValues = GUCEF_NULL               ,
                            TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP ) GUCEF_ANIMATION_REALTIME_CONTEXT;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTRACKSAMPLER_H ? */
