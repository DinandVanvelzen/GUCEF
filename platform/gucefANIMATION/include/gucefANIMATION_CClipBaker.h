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

#ifndef GUCEF_ANIMATION_CCLIPBAKER_H
#define GUCEF_ANIMATION_CCLIPBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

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
 *  Bakes the tracks of a clip for playback and storage: every track is sampled at a
 *  chosen rate, a track whose samples all stay within the tolerance of the first becomes a constant track, the others
 *  become either uniform tracks or, with key reduction, linear keyed tracks that keep only the samples needed to stay
 *  within the tolerance at every sample time. With quantisation the result goes through the binary codec as the
 *  .gucanim file stores it (Pack48 uniform rotations, half float uniform vectors), so the clip in memory equals the
 *  saved one. Events, sync markers, root motion, chains and the other parts of the clip are copied unchanged.
 *
 *  Sampling is uniform: round( duration * rate ) intervals over the duration (as CRetargeter), the rate being the
 *  setting, else the frame rate of the clip, else 30 per second. Rotations are reduced against normalised linear
 *  interpolation, the runtime sampling of keyed tracks. Not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClipBaker
{
    public:

    /** Default tolerances: 0.05 degrees, 0.1 mm, 0.001 for scales and scalar curves */
    static const Float32 DefaultRotationTolerance;
    static const Float32 DefaultTranslationTolerance;
    static const Float32 DefaultScaleTolerance;
    static const Float32 DefaultScalarTolerance;

    /** The rate of clips that state no frame rate */
    static const Float32 DefaultSampleRate;

    struct GUCEF_ANIMATION_PUBLIC_CPP SSettings
    {
        Float32 sampleRate;             /**< samples per second, 0 for the frame rate of the clip */
        Float32 rotationTolerance;      /**< degrees */
        Float32 translationTolerance;   /**< metres (the distance) */
        Float32 scaleTolerance;         /**< per component */
        Float32 scalarTolerance;
        bool reduceKeys;                /**< linear keyed tracks with the needed samples only, else uniform tracks */
        bool detectConstantTracks;      /**< tracks within tolerance of their first sample become constant */
        bool quantize;                  /**< round trip through the binary codec (affects uniform tracks) */

        SSettings( void );
    };

    CClipBaker( void );

    /**
     *  @param source   any clip; it may be 'baked' itself
     *  @param baked    receives the baked clip
     *  @return false, leaving 'baked' unchanged, for an invalid clip or settings, with the reason
     */
    bool Bake( const CAnimationClip& source, CAnimationClip& baked, const SSettings& settings, CORE::CString* reason = GUCEF_NULL ) const;

    /** Bake() with the default settings */
    bool Bake( const CAnimationClip& source, CAnimationClip& baked, CORE::CString* reason = GUCEF_NULL ) const;

    /**
     *  The indices of the samples that linear interpolation needs to stay within 'tolerance' of every sample: the first,
     *  the last and the ones in between where the error would exceed it. Greedy from the start.
     *
     *  @param values       'count' samples of 'components' floats each (4: a quaternion x, y, z, w; 3: a vector; 1)
     *  @param channel      how errors are measured: rotation (angle in degrees), translation (distance), scale (largest
     *                      component difference) or scalar (difference)
     */
    static void ReduceSamples( const Float32* values                ,
                               UInt32 components                    ,
                               UInt32 count                         ,
                               TAnimationTrackChannel channel       ,
                               Float32 tolerance                    ,
                               GUCEF::vector< UInt32 >& kept        );

    /** The error between two values of a channel as ReduceSamples() measures it */
    static Float32 Error( const Float32* a, const Float32* b, UInt32 components, TAnimationTrackChannel channel );

    /** The tolerance of a channel in the settings */
    static Float32 GetTolerance( const SSettings& settings, TAnimationTrackChannel channel );

    /**
     *  Copies every part of a clip except its tracks into 'target' (cleared first): info, root motion, events, sync
     *  markers, chains, extras and opaque chunks. A building block of the baker and of CAnimationClipEditor.
     */
    static bool CopyAllButTracks( const CAnimationClip& source, CAnimationClip& target );

    private:

    CClipBaker( const CClipBaker& src );                /**< not implemented */
    CClipBaker& operator=( const CClipBaker& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLIPBAKER_H ? */
