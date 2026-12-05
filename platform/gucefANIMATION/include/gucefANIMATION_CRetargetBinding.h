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

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#define GUCEF_ANIMATION_CRETARGETBINDING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CJOINTLIMIT_H
#include "gucefANIMATION_CJointLimit.h"
#define GUCEF_ANIMATION_CJOINTLIMIT_H
#endif /* GUCEF_ANIMATION_CJOINTLIMIT_H ? */

#ifndef GUCEF_ANIMATION_CSWINGTWIST_H
#include "gucefANIMATION_CSwingTwist.h"
#define GUCEF_ANIMATION_CSWINGTWIST_H
#endif /* GUCEF_ANIMATION_CSWINGTWIST_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#include "gucefANIMATION_CReferencePoseSolver.h"
#define GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H
#endif /* GUCEF_ANIMATION_CREFERENCEPOSESOLVER_H ? */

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

class CRigProfile;
class CSkeletonDefinition;
class CRigMapping;

/*-------------------------------------------------------------------------*/

/**
 *  The constants that play role space poses of one rig profile on one skeleton with one mapping. Made by
 *  CRetargeter::Bind(), immutable afterwards and shared through TRetargetBindingPtr.
 *
 *  Role space: the frame of the profile (+Y up, +Z forward, +X left) in which every role has the identity model space
 *  rotation in the reference pose. A role space pose holds per slot the rotation of a role relative to its parent role
 *  (q_r) and, for roles with a translation policy, the offset of the role from its reference position
 *  in the profile frame: in units of the height of the source (the height of its height role above its lowest
 *  reference joint) for the policy scaled, in metres for absolute. Role space clips store the same quantities, so a
 *  clip does not depend on the size of the rig it came from: the offsets are divided by the source height h_src and
 *  the target height h_tgt is applied here.
 *
 *  Slots: every bone and derived role of the profile has one slot, also when the skeleton does not map it (a role in
 *  between still passes its rotation on to the roles below it). A chain role has one slot per bone the mapping gives
 *  it on this skeleton and none when it is not mapped. Slots are in parent-first order.
 *
 *  Per evaluation (Apply), roles parent-first: Q_r = Q_parent * q_r, with q_r the identity for a slot that no source
 *  wrote; a derived role takes the given share of the twist of its source role about that role's direction; with the
 *  mapping's limits option the rotations of roles with an enabled limit are clamped about their direction. Bones
 *  parent-first: a mapped bone gets the model rotation Q_r * G_ref (G_ref its reference model rotation), any other bone
 *  keeps its reference local (or its bind local, per the mapping's unmapped bone mode), and the local rotation is
 *  inverse( G_parent ) * G. A bone of a role with translation gets the position p_ref + s * offset (scaled per axis by
 *  the mapping's horizontal and vertical root scales); every other bone keeps the translation and scale of its
 *  reference local.
 *
 *  Height: the height of the height role above the lowest reference joint. When the profile has roles below the
 *  height role that point down (legs) and the mapping maps none of them (a body without legs), that measure says
 *  nothing about the size of the body; the height is then estimated as LeglessHeightRatio times the height of the
 *  highest mapped role above the height role among the roles that point up from it (spine, neck, head). The per
 *  mapping root scales apply on top. Without a usable height role the extent of the skeleton along up is used.
 *
 *  Bones of the skeleton that another profile of the mapping binds (a serpent tail on a humanoid upper body) are not
 *  driven by this binding: they keep their reference locals and so follow their parents.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRetargetBinding
{
    public:

    typedef CReferencePoseSolver::SAxes SAxes;

    /**
     *  A standing humanoid has its hips about this many times as high above the ground as its head joint is above
     *  its hips; the estimate of the height of a mapping without legs
     */
    static const Float32 LeglessHeightRatio;

    CRetargetBinding( void );
    CRetargetBinding( const CRetargetBinding& src );
    ~CRetargetBinding();
    CRetargetBinding& operator=( const CRetargetBinding& src );

    /**
     *  Computes the constants. Allocates; not for the hot path.
     *
     *  @param profile  a finalised profile that 'mapping' has a binding for
     *  @param axes     the up and forward axes of the profile in the model space of the skeleton
     *  @return false, with this binding cleared, when the profile is not finalised, the mapping has no binding of the
     *          profile or names bones the skeleton lacks
     */
    bool Build( const CRigProfile& profile          ,
                const CSkeletonDefinition& skeleton ,
                const CRigMapping& mapping          ,
                const SAxes& axes                   );

    void Clear( void );

    bool IsValid( void ) const;

    const CORE::CString& GetProfileId( void ) const;

    /** CSkeletonDefinition::GetContentHash() of the skeleton it was built for */
    UInt64 GetSkeletonHash( void ) const;

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The size of a role space pose for this binding */
    UInt32 GetSlotCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The first slot of a role, -1 for a role without slots or an unknown role. Not for the hot path */
    Int32 FindSlot( const CORE::CString& roleId ) const;

    /** The number of slots of a role: 1 for bone and derived roles, the mapped bones of a chain */
    UInt32 GetSlotCountOfRole( const CORE::CString& roleId ) const;

    /** The bone a slot drives, -1 when the skeleton does not map the role */
    Int32 GetBoneOfSlot( UInt32 slot ) const;

    /**
     *  The arc fraction of the bone of a chain slot along its chain in the reference pose (0 at the first bone, 1 at
     *  the last, see CChainResampler); 0 for other slots
     */
    Float32 GetArcFractionOfSlot( UInt32 slot ) const;

    /** The number of bones this binding drives */
    UInt32 GetMappedBoneCount( void ) const;

    /** The height of the height role of the profile above the lowest reference joint, in metres */
    Float32 GetHeight( void ) const;

    /** The rotation from the model space of the skeleton to the profile frame */
    const MATH::TFloat32Quaternion& GetAxesRotation( void ) const;

    /** Root motion of a role space clip (in heights) in metres for this skeleton, per the mapping's root scales */
    SRootMotionSample ScaleRootMotion( const SRootMotionSample& roleSpace ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** A role space offset of the translation policy scaled, in metres in the model space of the skeleton */
    MATH::TFloat32Vector3D ScaleRoleOffset( const MATH::TFloat32Vector3D& roleSpace ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The local transforms the binding gives bones it does not drive: reference or bind locals per the mapping */
    void GetRestPose( CPose& pose ) const;

    /** Sizes the work poses of Apply(); allocates when their sizes differ */
    void PrepareWorkPoses( CPose& roleModel, CPose& boneModel ) const;

    /**
     *  Turns a role space pose into the local pose of the skeleton.
     *
     *  @param roleLocals   at least GetSlotCount() slots: the role local rotations and the role offsets; only slots
     *                      flagged POSEFLAG_WRITTEN count, the others are the identity and no offset; entries past
     *                      GetSlotCount() are ignored (CClipBinding keeps chain samples to resample there)
     *  @param roleModel    work pose of GetSlotCount() entries, receives the role model rotations Q_r
     *  @param boneModel    work pose of GetBoneCount() entries, receives the model rotations of the bones in the
     *                      profile frame and, when roles translate below driven bones, model translations and scales
     *  @param out          GetBoneCount() bones: every transform is written; the bones this binding drives are flagged
     *  @return false, writing nothing, when a pose has the wrong size or the binding is not valid
     */
    bool Apply( const CPose& roleLocals ,
                CPose& roleModel        ,
                CPose& boneModel        ,
                CPose& out              ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The height of 'heightBone' above the lowest joint of the model space transforms, along 'up'; 0 for an invalid bone */
    static Float32 ComputeHeight( const CReferencePoseSolver::TTransformVector& model ,
                                  Int32 heightBone                                    ,
                                  const MATH::TFloat32Vector3D& up                    );

    /** The rotation that turns 'axes' into the profile axes (+Y up, +Z forward) */
    static MATH::TFloat32Quaternion ComputeAxesRotation( const SAxes& axes );

    private:

    friend class CRetargeter;

    struct SSlot
    {
        CORE::CString role;                     /**< the role id, for tracks of the retargeter */
        Int32 chainIndex;                       /**< the place in a chain role, -1 for other roles */
        Float32 arcFraction;                    /**< chain slots: the arc fraction of the bone in the reference pose */
        bool derived;
        Int32 parent;                           /**< the slot whose model rotation is the parent frame, -1 for the identity */
        Int32 bone;                             /**< the bone it drives, -1 for none */
        Int32 deriveFrom;                       /**< derived roles: the slot whose twist is shared, -1 otherwise */
        Float32 twistFraction;
        MATH::TFloat32Vector3D direction;       /**< reference direction in the profile frame, the twist and limit axis */
        CJointLimit limit;
        CSwingTwist::SPreparedLimit preparedLimit;  /**< the limit about the direction, for the quick test before a clamp */
        TRoleTranslationPolicy translation;
        SSlot( void );
    };

    struct SBone
    {
        Int32 parent;
        Int32 slot;                             /**< -1 for a bone this binding does not drive */
        Int32 translationSlot;                  /**< the slot whose offset positions the bone, -1 for none */
        TRoleTranslationPolicy translation;
        bool constantParent;                    /**< no ancestor is driven or translated: the parent model transform is the reference one */
        MATH::TFloat32Quaternion reference;     /**< driven bones: axes rotation * reference model rotation */
        MATH::TFloat32Transform3D local;        /**< the local transform when not driven; translation and scale always */
        MATH::TFloat32Vector3D referencePosition;   /**< translated bones: model position in the reference pose */
        MATH::TFloat32Transform3D parentInverse;    /**< translated bones with a constant parent: inverse of its reference model transform */
        SBone( void );
    };

    typedef GUCEF::vector< SSlot > TSlotVector;
    typedef GUCEF::vector< SBone > TBoneVector;
    typedef GUCEF::map< CORE::CString, Int32 > TRoleSlotMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TRoleSlotCountMap;

    TSlotVector m_slots;
    TBoneVector m_bones;
    TRoleSlotMap m_roleSlots;
    TRoleSlotCountMap m_roleSlotCounts;
    CORE::CString m_profileId;
    UInt64 m_skeletonHash;
    MATH::TFloat32Quaternion m_axes;
    MATH::TFloat32Quaternion m_axesInverse;
    Float32 m_height;
    Float32 m_horizontalScale;                  /**< height times the horizontal root scale */
    Float32 m_verticalScale;                    /**< height times the vertical root scale */
    UInt32 m_mappedBoneCount;
    bool m_limits;
    bool m_needsPositions;
    bool m_valid;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable retarget binding */
typedef CORE::CTSharedPtr< const CRetargetBinding, MT::CMutex > TRetargetBindingPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */
