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

#ifndef GUCEF_ANIMATION_CTRANSLATIONRETARGET_H
#define GUCEF_ANIMATION_CTRANSLATIONRETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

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
 *  The translation retarget modes of a skeleton applied to a clip that is played on another skeleton than the one it
 *  was authored for. The modes are those of the bones of the source skeleton (the skeleton the clip is made for,
 *  CSkeletonDefinition::GetTranslationRetargetMode()); the target skeleton is the one the clip is bound to. The
 *  reference poses that the modes compare are the local transforms of the bones:
 *  - the source reference pose is the retarget source of the clip: the named pose of the source skeleton that the
 *    member "retargetSource" of the extras of the clip names (CSkeletonDefinition::FindRetargetSource()), else the bind
 *    pose of the source skeleton;
 *  - the target reference pose is the bind pose of the target skeleton.
 *
 *  Per bone that has a translation track in the clip (and a rotation track for the rotation part), with 's' the
 *  source reference transform and 't' the target reference transform of the bone:
 *  - animation: the translation of the clip as it is;
 *  - skeleton: the translation of t;
 *  - animationScaled: the translation of the clip times |t.translation| / |s.translation| (1 when the source length is 0);
 *  - animationRelative: the translation of the clip plus ( t.translation - s.translation ), and the rotation of the clip
 *    r becomes r * inverse( s.rotation ) * t.rotation;
 *  - orientAndScale: the translation of the clip turned by the rotation that takes the direction of s.translation onto the
 *    direction of t.translation and scaled by the ratio of the lengths; unchanged when either length is 0.
 *
 *  Nothing is applied when the two skeletons are the same skeleton (equal content hash) or when no bone that the
 *  skeletons share differs in reference pose. Bones the target lacks, and bones the source lacks, are not changed.
 *
 *  Build() allocates; Apply() does not.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTranslationRetarget
{
    public:

    /** The member of the extras of a clip that names the retarget source of its source skeleton */
    static const char* const RetargetSourceMember;      /**< "retargetSource" */

    /** The member of the extras of a clip that holds the path of the source skeleton */
    static const char* const SourceSkeletonMember;      /**< "sourceSkeleton" */

    struct GUCEF_ANIMATION_PUBLIC_CPP SBoneFix
    {
        UInt32 bone;                                    /**< bone of the target skeleton */
        TTranslationRetargetMode mode;
        bool hasTranslation;                            /**< the clip drives the translation of the bone */
        bool hasRotation;                               /**< the clip drives the rotation of the bone */
        Float32 scale;                                  /**< animationScaled and orientAndScale */
        MATH::TFloat32Vector3D offset;                  /**< animationRelative: added; skeleton: the translation to use */
        MATH::TFloat32Quaternion turn;                  /**< orientAndScale: applied to the translation */
        MATH::TFloat32Quaternion rotationPre;           /**< animationRelative: the rotation of the clip is times this ... */
        MATH::TFloat32Quaternion rotationPost;          /**< ... and then this: r * pre * post */
        SBoneFix( void );
    };

    typedef GUCEF::vector< SBoneFix > TBoneFixVector;

    CTranslationRetarget( void );

    void Clear( void );

    /**
     *  Works out what has to be applied. Allocates.
     *
     *  @param clip     a skeleton space clip made for 'source'
     *  @param source   the skeleton the clip was authored for, with the modes
     *  @param target   the skeleton the clip is bound to
     *  @return whether anything has to be applied
     */
    bool Build( const CAnimationClip& clip, const CSkeletonDefinition& source, const CSkeletonDefinition& target );

    bool IsEmpty( void ) const;

    const TBoneFixVector& GetBoneFixes( void ) const;

    /** Applies the modes to a pose sampled from the clip; realtime safe */
    void Apply( CPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    TBoneFixVector m_fixes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTRANSLATIONRETARGET_H ? */
