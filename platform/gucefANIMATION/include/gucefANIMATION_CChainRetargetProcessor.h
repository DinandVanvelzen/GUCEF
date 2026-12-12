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

#ifndef GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H
#define GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#include "gucefANIMATION_CIkRigDefinition.h"
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H
#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#include "gucefANIMATION_CRetargeterDefinition.h"
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */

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
 *  Retargets the pose of a source skeleton onto a target skeleton with the operations of a retargeter
 *  (CRetargeterDefinition), the way the retargeter of Unreal does it: both skeletons are brought into their retarget
 *  pose, then the operations run in the order of the list, each working on the pose of the target as the operations
 *  before it left it. Both skeletons are taken to be in the same frame (axes and units; the up axis is that of the
 *  default coordinate system of GUCEF), which the importer makes so.
 *
 *  Retarget pose: the bind pose of the skeleton with the rotation offsets of the retarget pose (the local rotation of a
 *  bone is its bind rotation times the offset) and the root translation offset added to the model space position of the
 *  retarget root bone of the rig.
 *
 *  The settings of the operations (members of CRetargeterDefinition::SOp::settings); a missing member has the
 *  default given. Vectors are arrays of 3 numbers, rotations are euler angles in degrees about x, y and z (the order
 *  of CFullBodyIkSolver::FromEulerDegrees()). An operation is skipped when it is not enabled or when the operation it
 *  belongs to (parent) is not enabled. Types that are not listed are skipped.
 *
 *  - pelvisMotion: "sourcePelvisBone", "targetPelvisBone" (bone names, default the retarget root of the rig),
 *    "rotationAlpha" (1), "rotationOffset" (0, 0, 0), "translationAlpha" (1), "translationOffset" (0, 0, 0; model space
 *    of the target), "blendToSourceTranslation" (0), "blendToSourceTranslationWeights" (1, 1, 1), "scaleHorizontal" (1),
 *    "scaleVertical" (1), "affectIKHorizontal" (1), "affectIKVertical" (0). The translation of the target pelvis is its
 *    retarget position plus the movement of the source pelvis from its retarget position, scaled by the ratio of the
 *    heights of the two pelvis bones in the retarget pose (and by the horizontal and vertical scale); the rotation is
 *    the rotation of the source pelvis relative to its retarget rotation, applied to the target retarget rotation;
 *  - fkChains: "chains": [ { "targetChain", "enableFK" (true), "rotationMode", "rotationAlpha" (1), "translationMode",
 *    "translationAlpha" (1) } ]. Rotation modes: "interpolated" (the default; the source rotation at the position of
 *    the target bone along the chain, measured as the fraction of the chain length), "oneToOne" (bone n takes bone n),
 *    "oneToOneReversed" (counted from the ends of the chains), "matchChain" and "matchScaledChain" (the bones aim along
 *    the shape of the source chain), "copyLocal" (the local rotation of the source bone of the same index), "none". The
 *    rotation of a bone is the rotation of its source bone relative to the retarget rotation, applied to the target
 *    retarget rotation. Translation modes: "none" (the default; the local translation of the retarget pose),
 *    "globallyScaled" (the movement of the source bone, scaled by the height ratio, added to the retarget position),
 *    "absolute" (the position of the source), "stretchBoneLengthUniformly" (the bone lengths follow the stretch of the
 *    whole source chain), "stretchBoneLengthNonUniformly" (every bone length follows the stretch of the source at that
 *    place). The alphas blend from the pose before the operation;
 *  - ikChains: "chains": [ { "targetChain", "enableIK" (true), "blendToSource" (0), "blendToSourceTranslation" (1),
 *    "blendToSourceRotation" (0), "blendToSourceWeights" (1, 1, 1), "staticOffset" (0, 0, 0; model space),
 *    "staticLocalOffset" (0, 0, 0; in the frame of the goal), "staticRotationOffset" (0, 0, 0), "scaleVertical" (1),
 *    "extension" (1) } ]. For every target chain with a goal in the target rig the goal transform is made: the end of
 *    the source chain relative to the start of the source chain, scaled by the ratio of the lengths of the target and
 *    source chains and by extension, placed at the start of the target chain; mixed per axis with the same movement
 *    taken from the retarget position of the end of the chain (so the goal does not follow the pelvis), by the pelvis
 *    settings affectIKHorizontal and affectIKVertical. The goal rotation is the rotation of the end of the source chain
 *    relative to its retarget rotation, applied to the target. The goals are kept for the operations after this one;
 *  - speedPlanting: "chains": [ { "targetChain", "speedCurveName" } ], "speedThreshold" (15), "stiffness" (250),
 *    "criticalDamping" (1). A goal of a chain is held where it is while the value of the speed curve is below the
 *    threshold; when the curve rises the goal returns to where it should be through a spring. Stateful; runs after
 *    ikChains and before runIkRig. The curves are given to Retarget() in the order of GetSpeedCurveName();
 *  - strideWarping: "directionSource" ("goals" (the default), "chain", "rootBone"), "forwardDirection" (an axis "x",
 *    "y", "z", "-x", "-y" or "-z", default the forward axis of the default coordinate system), "directionChain" (target
 *    chain name), "warpForwards" (1), "sidewaysOffset" (0), "warpSplay" (1). The goals are moved relative to the target
 *    retarget root along and across the forward direction: along it by warpForwards, across it by warpSplay and the
 *    sideways offset away from the middle. Runs after ikChains and before runIkRig;
 *  - runIkRig: "excludedGoals" (goal names). Runs the solvers of type fullBodyIK of the target rig with the goals of
 *    the ikChains that name them;
 *  - pinBones: "pinTo" ("target" (the default) or "source"), "maintainOffset" (false), "bones": [ { "bone" (target
 *    bone name), "pinToBone" (bone name in the skeleton given by pinTo) } ]. The global transform of the bone becomes
 *    that of the pinToBone, with the offset of the retarget pose when maintainOffset is set;
 *  - alignPoleVector: "chains": [ { "targetChain", "enabled" (true), "alignAlpha" (1), "staticAngularOffset" (0 degrees),
 *    "maintainOffset" (false) } ]. A chain of at least 3 bones is turned about the line from its start to its end
 *    so the bend direction matches that of the source chain, by alignAlpha, plus the static angle.
 *
 *  Bind() allocates. Retarget() does not and is not thread safe on one processor; BakeClip() uses state of its own and
 *  can run beside Retarget() on another thread when the processor is not rebound meanwhile.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CChainRetargetProcessor
{
    public:

    CChainRetargetProcessor( void );

    ~CChainRetargetProcessor();

    /**
     *  Binds the skeletons, their IK rigs and the retargeter. Bones of the rigs and of the retarget poses that a skeleton
     *  lacks, chains of the chain map that a rig lacks and solvers that are not supported are left out and named in
     *  'problems', one line each. The skeletons must outlive the binding (they are held).
     *
     *  @return false, with the reason in 'problems', for a missing skeleton, a rig or retargeter that is not valid, or a
     *          source skeleton that shares no bone name with the source rig
     */
    bool Bind( const TSkeletonDefinitionPtr& source             ,
               const CIkRigDefinition& sourceRig                ,
               const TSkeletonDefinitionPtr& target             ,
               const CIkRigDefinition& targetRig                ,
               const CRetargeterDefinition& retargeter          ,
               CORE::CString::StringVector& problems            );

    bool IsBound( void ) const;

    /** Back to the first frame: the state of speed planting and of the springs */
    void Reset( void );

    /** The skeletons of the binding, NULL pointers when not bound */
    const TSkeletonDefinitionPtr& GetSourceSkeleton( void ) const;
    const TSkeletonDefinitionPtr& GetTargetSkeleton( void ) const;

    /** The curves that Retarget() reads, in the order of its 'sourceCurves' */
    UInt32 GetSpeedCurveCount( void ) const;
    const CORE::CString& GetSpeedCurveName( UInt32 index ) const;

    /** Whether any operation keeps state between frames (speed planting) */
    bool IsStateful( void ) const;

    /**
     *  The target pose for a source pose.
     *
     *  @param sourceLocal  the local pose of the source skeleton
     *  @param sourceCurves GetSpeedCurveCount() curve values, may be NULL: speed planting then never plants
     *  @param dt           the time since the previous call, for the stateful operations
     *  @param targetLocal  receives the local pose of the target skeleton; every bone is flagged as written. Nothing is
     *                      written when the pose sizes do not match the skeletons
     */
    void Retarget( const CPose& sourceLocal, const Float32* sourceCurves, Float32 dt, CPose& targetLocal ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Retargets a clip of the source skeleton: samples it at 'sampleRate' samples per second, retargets every sample
     *  and writes the result as a skeleton space clip of the target skeleton, with a rotation and a translation track
     *  per bone. Events, sync markers, root motion, extras and scalar curves of the source clip are copied. Allocates.
     *
     *  @return false when the clip is not a skeleton space clip, the rate is not positive or the processor is not bound
     */
    bool BakeClip( const CAnimationClip& source, Float32 sampleRate, CAnimationClip& target ) const;

    private:

    CChainRetargetProcessor( const CChainRetargetProcessor& src );              /**< not implemented */
    CChainRetargetProcessor& operator=( const CChainRetargetProcessor& src );   /**< not implemented */

    class CImpl;

    private:

    CImpl* m_impl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H ? */
