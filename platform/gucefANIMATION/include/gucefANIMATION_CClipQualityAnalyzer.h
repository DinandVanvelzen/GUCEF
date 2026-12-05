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

#ifndef GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H
#define GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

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
 *  Checks of a clip on a skeleton, on data only. The clip is sampled at 'sampleRate' over its duration (role space clips
 *  through the retarget binding of the rig mapping); lengths are judged relative to the height of the skeleton in its bind pose
 *  along the up axis CRetargeter::FindAxes() gives. The checks and their codes:
 *  - loop-pop: a looping clip whose last frame differs from its first: a joint whose local rotation differs by more than
 *    loopPopDegrees, or whose local position differs by more than loopPopRelative of the height (error); the joints below it
 *    that only follow are not named;
 *  - joint-limit: a role of the rig mapping whose rotation in role space leaves the CJointLimit of its profile role by more
 *    than jointLimitToleranceDegrees (warning); needs a rig mapping; roles without an enabled limit, and roles whose bone a
 *    skeleton space clip does not turn, are not checked;
 *  - foot-sliding: a bone of a mapped role whose name has "Foot" (not "Toe") that is in contact (within footContactRelative of
 *    the height above its lowest point in the clip) and moves along the ground by more than footSlideRelative of the height during
 *    one contact; the root motion of the clip is applied first, so an in place walk is judged as it walks (warning);
 *  - root-drift: the root (the root motion bone of the mapping, else the first bone without a parent) ends further along the
 *    ground than rootDriftRelative of the height from where it started; for a looping clip with root motion also a heading that
 *    changes by more than rootHeadingDegrees over the clip (warning).
 *  A check that cannot run (no mapping, no foot role) is listed in SResult::skipped with the reason. Not for the hot path;
 *  allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClipQualityAnalyzer
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    enum ECheck
    {
        CHECK_LOOP_POP      = 0x01  ,
        CHECK_JOINT_LIMIT   = 0x02  ,
        CHECK_FOOT_SLIDING  = 0x04  ,
        CHECK_ROOT_DRIFT    = 0x08  ,
        CHECK_ALL           = 0x0F
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SSettings
    {
        UInt32 checks;                          /**< ECheck bits, CHECK_ALL by default */
        Float32 sampleRate;                     /**< samples per second, 30 */
        Float32 loopPopDegrees;                 /**< 5 */
        Float32 loopPopRelative;                /**< of the height, 0.02 */
        Float32 jointLimitToleranceDegrees;     /**< 2 */
        Float32 footContactRelative;            /**< of the height, 0.03 */
        Float32 footSlideRelative;              /**< of the height, 0.03 */
        Float32 rootDriftRelative;              /**< of the height, 0.05 */
        Float32 rootHeadingDegrees;             /**< 5 */
        UInt32 maxTimes;                        /**< times kept per finding, 8 */

        SSettings( void );
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SFinding
    {
        CORE::CString code;                     /**< loop-pop, joint-limit, foot-sliding, root-drift */
        CORE::CString severity;                 /**< error or warning */
        TStringVector joints;                   /**< the worst first; a joint-limit names "<bone> (<profile>.<role>)" */
        TFloat32Vector times;                   /**< seconds, at most maxTimes */
        Float32 value;                          /**< the worst value found */
        Float32 limit;                          /**< the threshold it was compared with */
        CORE::CString unit;                     /**< degrees or model units */

        SFinding( void );
    };
    typedef GUCEF::vector< SFinding > TFindingVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SResult
    {
        TFindingVector findings;
        TStringVector skipped;                  /**< "<code>: <reason>" per check that could not run */
        UInt32 samples;
        Float32 height;
        CORE::CString problem;                  /**< why Analyze() failed */

        SResult( void );
        void Clear( void );
    };

    /** The registry must outlive the analyzer */
    explicit CClipQualityAnalyzer( const CRigProfileRegistry& profiles );

    /**
     *  Runs the checks of the settings.
     *
     *  @param mapping  the rig mapping of the skeleton, may be NULL: joint-limit and foot-sliding are then skipped, and a role
     *                  space clip cannot be checked
     *  @return false, with SResult::problem, when the clip cannot be sampled on the skeleton
     */
    bool Analyze( const TAnimationClipPtr& clip            ,
                  const TSkeletonDefinitionPtr& skeleton   ,
                  const TRigMappingPtr& mapping            ,
                  const SSettings& settings                ,
                  SResult& result                          ) const;

    /** The code of a check: loop-pop, joint-limit, foot-sliding, root-drift */
    static const char* GetCheckCode( ECheck check );

    /** The check of a code; false for another code */
    static bool ParseCheckCode( const CORE::CString& code, ECheck& check );

    private:

    typedef GUCEF::vector< CPose > TPoseVector;
    typedef GUCEF::vector< CModelSpacePose > TModelPoseVector;

    void CheckLoopPop( const CSkeletonDefinition& skeleton, const TPoseVector& locals, Float32 duration, Float32 height,
                       const SSettings& settings, SResult& result ) const;
    void CheckJointLimits( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping& mapping,
                           const SSettings& settings, SResult& result ) const;
    void CheckFootSliding( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping& mapping,
                           const TModelPoseVector& models, const TFloat32Vector& times, const MATH::TFloat32Vector3D& up,
                           Float32 height, const SSettings& settings, SResult& result ) const;
    void CheckRootDrift( const CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CRigMapping* mapping,
                         const TModelPoseVector& models, const TFloat32Vector& times, const MATH::TFloat32Vector3D& up,
                         Float32 height, const SSettings& settings, SResult& result ) const;

    CClipQualityAnalyzer( const CClipQualityAnalyzer& src );              /**< not implemented */
    CClipQualityAnalyzer& operator=( const CClipQualityAnalyzer& src );   /**< not implemented */

    private:

    const CRigProfileRegistry& m_profiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLIPQUALITYANALYZER_H ? */
