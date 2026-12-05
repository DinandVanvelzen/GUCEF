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

#ifndef GUCEF_ANIMATION_CHUMANOIDPLACEHOLDERCLIPS_H
#define GUCEF_ANIMATION_CHUMANOIDPLACEHOLDERCLIPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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
 *  A starter set of humanoid clips made in code: idle, an idle of the upper body, walk, run, wave, dodge (a side
 *  step), dodge roll, shoot (upper body) and jump. They are placeholders: synthetic motion of a few sine curves and
 *  envelopes, no captured or authored animation.
 *  Every clip says so: its name ends in " (placeholder)", its source names this class and its tags include
 *  "humanoid/placeholder".
 *
 *  The clips are role space clips of the profile "humanoid" (+Y up, +Z forward, +X left, T reference pose), so they
 *  play on every skeleton with a humanoid binding in its rig mapping, through the retargeter.
 *  Rotations are local rotations of the roles relative to their parent roles; the hips translation is an offset in
 *  heights of the source (CRetargetBinding); walk, run, dodge and dodge roll carry root motion. Clips of the upper body
 *  (idle upper, wave, shoot) only have tracks from the spine up, for layers with the mask "upper-body".
 *
 *  GetLibraryPath() gives the path the example graphs of the module (data/animgraphs) name each motion by, so a game
 *  or a tool can hand them to a graph definition (CAnimationGraphDefinition::SetClip()) where there is no authored
 *  clip, or write them as .gucanim files (Apache 2.0, made by this code) to ship them as data.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CHumanoidPlaceholderClips
{
    public:

    /** The tag every placeholder clip has */
    static const char* const PlaceholderTag;

    /** The licence id of the clips: they are made by this code */
    static const char* const LicenceId;

    /** The sample rate of the tracks in frames per second */
    static const Float32 FrameRate;

    static UInt32 GetMotionCount( void );

    /** The short name of a motion ("walk", "dodge-roll", ...); NULL for an index out of range */
    static const char* GetMotionName( UInt32 index );

    /** What the motion does, in words; NULL for an index out of range */
    static const char* GetMotionDescription( UInt32 index );

    /** Whether the motion only drives the spine, the head and the arms */
    static bool IsUpperBodyMotion( UInt32 index );

    /** The path of the motion in the layout of the example graphs, "clips/humanoid/locomotion/walk.gucanim"; empty out of range */
    static CORE::CString GetLibraryPath( UInt32 index );

    /**
     *  The motion of a name or a path: the motion name itself, or the file name of a path without its extensions
     *  ("clips/humanoid/combat/dodge-roll.gucanim" gives "dodge-roll"), whatever the case. -1 when it names none
     */
    static Int32 FindMotion( const CORE::CString& nameOrPath );

    /** Makes the clip of a motion; false for an index out of range or a clip that does not validate */
    static bool Build( UInt32 index, CAnimationClip& out );

    /** As Build(), shared; NULL when it fails */
    static TAnimationClipPtr Create( UInt32 index );

    private:

    CHumanoidPlaceholderClips( void );      /**< not implemented: the class has static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CHUMANOIDPLACEHOLDERCLIPS_H ? */
