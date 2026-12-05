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


#ifndef GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H
#define GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGNAMEMATCHER_H
#include "gucefANIMATION_CRigNameMatcher.h"
#define GUCEF_ANIMATION_CRIGNAMEMATCHER_H
#endif /* GUCEF_ANIMATION_CRIGNAMEMATCHER_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */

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
 *  The structural stage of the auto mapper: gives roles of one profile to bones by their place in the hierarchy and
 *  their bind positions (CSkeletonTopologyAnalyzer), whatever their names. It serves generic names ("Bone_012") and
 *  is the second opinion on named bones.
 *
 *  Limbs are symmetric pairs of bones that hang on a bone of the middle with a reach of at least a share of the height;
 *  a limb whose lowest joint is near the ground is a leg, the others are arms or wings. The body plan of the profile
 *  follows from its role ids (humanoid, quadruped, bird, serpent); a profile of another plan gets no structural roles.
 *    - humanoid: arms (a free pair); hips the attachment of a leg pair, or without legs the first branch point below
 *      the arms; spine the bones between; neck and head above the arms up to the next branch or end joint; upper and
 *      lower arm the two longest consecutive segments of the arm with a shoulder before them; hand the bone after;
 *      fingers the sub-chains of the end of the arm, thumb the one furthest forward, then by position front to back;
 *      legs with the foot as the first joint near the ground; jaw and eyes below the head. With legs the spine must be
 *      upright, else the body is a bird's.
 *    - quadruped: two leg pairs, the front pair furthest forward; hips and chest their attachments.
 *    - bird: a leg pair and a free pair of wings on a spine that is not upright.
 *    - serpent: no limbs and one unbranched chain that holds at least half of the bones.
 *  Confidences are below those of names (at most 0.85) and carry the reasons TOPOLOGY, GEOMETRY and SYMMETRY.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigStructureMatcher
{
    public:

    typedef CSkeletonTopologyAnalyzer::TUInt32Vector TUInt32Vector;
    typedef CRigNameMatcher::TFlagVector TFlagVector;

    /** The kinds of body the matcher knows */
    enum EBodyPlan
    {
        BODYPLAN_NONE = 0   ,
        BODYPLAN_HUMANOID   ,
        BODYPLAN_QUADRUPED  ,
        BODYPLAN_BIRD       ,
        BODYPLAN_SERPENT
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SSettings
    {
        Float32 limbReach;          /**< the least reach of a limb, share of the height, default 0.15 */
        Float32 groundShare;        /**< a joint this close to the lowest one, share of the height, is on the ground, default 0.12 */
        Float32 uprightCosine;      /**< a spine is upright when its cosine with up is at least this, default 0.77 */
        Float32 serpentShare;       /**< the least share of the bones in the body chain of a serpent, default 0.5 */

        SSettings( void );
    };

    CRigStructureMatcher( void );

    SSettings& GetSettings( void );

    const SSettings& GetSettings( void ) const;

    /** The body plan whose role ids the profile has */
    static EBodyPlan GetBodyPlan( const CRigProfile& profile );

    /**
     *  Gives roles of 'profile' to bones by structure. The result has no matches when the body plan is not found.
     *
     *  @param analysis     the analysis of 'skeleton'
     *  @param options      excluded bones, one role, a subtree; with 'onlyRole' a chain role, the longest unbranched
     *                      run of bones that leaves 'belowBone' backwards or downwards is taken (a tail)
     *  @return             false when the arguments do not fit together
     */
    bool Match( const CSkeletonTopologyAnalyzer::SAnalysis& analysis ,
                const CRigProfile& profile                           ,
                const CRigNameMatcher::SOptions& options             ,
                CRigNameMatcher::SResult& result                     ) const;

    private:

    struct SLimb;
    struct SState;

    void FindLimbs( SState& state ) const;

    void MatchHumanoid( SState& state ) const;

    void MatchQuadruped( SState& state ) const;

    void MatchBird( SState& state ) const;

    void MatchSerpent( SState& state ) const;

    void MatchTail( SState& state ) const;

    static void MatchNeckAndHead( SState& state, UInt32 start, const char* faceRole, const char* earRole );

    static void LongestRunBelow( const SState& state, UInt32 bone, const TUInt32Vector& skip, TUInt32Vector& best );

    private:

    SSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGSTRUCTUREMATCHER_H ? */
