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

#ifndef ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H
#define ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#include "AssetConverterLib_CAssetMuscleClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the foot goal tracks of a role space clip made of a Unity humanoid muscle space clip.
 *
 *  The scalar tracks "LeftFootT.x", ".y", ".z" (and the right foot's) that the muscle decode keeps are positions of the
 *  feet in the space of the body position of the Animator, in units of the height of the source. The role space clip
 *  stores the translation of its root role relative to the place of that role in the reference pose, in the profile
 *  frame, and a clip that has the motion of its root extracted (CAssetRootMotionExtractor) stores what is left. A goal
 *  is carried the same way: its position in the profile frame, the extracted motion taken out (turned by the extracted
 *  yaw and moved by the extracted translation), minus the place of the root role. The result is written as the scalar
 *  tracks "LeftFootGoal.x" .. "RightFootGoal.z" that ANIMATION::CHumanoidFootIk puts the feet on. The tracks the muscle
 *  decode kept stay in the clip.
 *
 *  Unity does not document the space of the goals; this reading (the space of the body position) has not been
 *  validated against a reference.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetHumanoidGoals
{
    public:

    /**
     *  Adds the goal tracks of the feet that have all three position curves in the clip. Call it with the clip as the
     *  root motion extraction left it.
     *
     *  @param builder  the builder that made the clip: the mirror of the muscle space and the place of the root role
     *  @param clip     the role space clip, receives the goal tracks
     *  @return the number of feet that got goal tracks
     */
    static UInt32 AddFootGoals( const CAssetMuscleClipBuilder& builder, ANIMATION::CAnimationClip& clip );

    private:

    CAssetHumanoidGoals( void );
    ~CAssetHumanoidGoals();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETHUMANOIDGOALS_H ? */
