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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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
 *  Carries the foot goal tracks of a role space clip made of a humanoid muscle space clip through the root motion
 *  extraction.
 *
 *  The muscle decode (ANIMATION::CMuscleSpaceDecoder) writes the goals of a foot as the scalar tracks
 *  "LeftFootGoal.x" .. "RightFootGoal.z" that ANIMATION::CHumanoidFootIk puts the feet on: offsets of the foot joint
 *  from the reference position of the root role, as the translation of that role is one. A clip that has the motion of
 *  its root extracted (CAssetRootMotionExtractor) stores what is left of that translation, and the goals have to lose
 *  the same motion: turned back by the extracted yaw and moved back by the extracted translation.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetHumanoidGoals
{
    public:

    /**
     *  Takes the extracted root motion of the clip out of its foot goal tracks. Call it with the clip as the root motion
     *  extraction left it, once.
     *
     *  @param rootPlace    the place of the root role in the reference pose, in the profile frame and in units of its height
     *  @return the number of feet that have goal tracks
     */
    static UInt32 RemoveRootMotion( const MATH::TFloat32Vector3D& rootPlace, ANIMATION::CAnimationClip& clip );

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
