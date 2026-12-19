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

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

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

class CAnimationPlayer;

/**
 *  Puts the feet of a humanoid role space clip on the foot goals the clip carries: the IK goals of the Animator of a
 *  Unity humanoid clip ("IK On Feet" of a state).
 *
 *  The goals are the scalar tracks "LeftFootGoal.x", ".y", ".z" and "RightFootGoal.x" .. of the clip: the position of
 *  the foot as an offset in role space (the profile frame, in heights of the source) from the reference position of
 *  the root role, with the motion the clip extracted from its root taken out. That is the quantity a role space clip
 *  stores for the translation of its root role, so a goal maps to the model space of the skeleton the way the root
 *  translation does: the model space position of the root role in the reference pose plus the offset scaled by the
 *  binding (CRetargetBinding::ScaleRoleOffset(), which applies the height of the skeleton and the root scales of the
 *  mapping).
 *
 *  Per leg that has the roles LeftUpperLeg, LeftLowerLeg and LeftFoot (RightXxx) mapped to a chain of three bones and
 *  has goal tracks: the pose is moved to model space, CTwoBoneIkSolver turns the upper and lower bone so the foot
 *  reaches the goal (a goal out of reach gives the straight leg towards it, the bend plane stays that of the pose), and
 *  the foot keeps its model space rotation. A pose that has the root motion applied (CAnimationPlayer with
 *  ROOTMOTIONMODE_APPLY_TO_ROOT) moves the goals along.
 *
 *  Bind() allocates; the rest is realtime-safe. Not thread safe: one object per player.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CHumanoidFootIk
{
    public:

    static const char* const LeftFootGoalName;      /**< "LeftFootGoal" */
    static const char* const RightFootGoalName;     /**< "RightFootGoal" */

    /** "LeftFootGoal.x" for ( true, 0 ), "RightFootGoal.z" for ( false, 2 ) */
    static CORE::CString GetGoalTrackName( bool isLeft, UInt32 component );

    CHumanoidFootIk( void );

    ~CHumanoidFootIk();

    /**
     *  Finds the legs and the goal tracks and sizes the buffers.
     *
     *  @param binding  the binding of a role space clip
     *  @param problem  receives why no leg can be solved
     *  @return false when the clip is no role space clip, no leg is mapped or the clip has no goal track of a mapped leg
     */
    bool Bind( const TClipBindingPtr& binding, CORE::CString& problem );

    void Unbind( void );

    bool IsBound( void ) const;

    /** The number of legs that are solved: 0, 1 or 2 */
    UInt32 GetLegCount( void ) const;

    /** The buffer for the scalar values of an evaluation of the clip: one value per track entry; NULL when unbound */
    Float32* GetScalarValues( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Moves the feet of 'local' onto the goals in 'GetScalarValues()', which the evaluation of the clip filled.
     *
     *  @param player   the player the pose is from, to move the goals with the root motion it applied
     *  @param applied  the root motion the player applied to the pose
     *  @param weight   0 leaves the pose, 1 puts the feet on the goals
     */
    void Apply( CPose& local, const CAnimationPlayer& player, const SRootMotionSample& applied, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CHumanoidFootIk( const CHumanoidFootIk& src );                  /**< not implemented */
    CHumanoidFootIk& operator=( const CHumanoidFootIk& src );       /**< not implemented */

    private:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    TClipBindingPtr m_binding;
    CModelSpacePose m_model;
    TFloat32Vector m_scalarValues;
    MATH::TFloat32Vector3D m_rootReference;     /**< model space position of the root role in the reference pose */
    Int32 m_upper[ 2 ];                         /**< per leg ( left, right ) the bones, -1 when the leg is not solved */
    Int32 m_lower[ 2 ];
    Int32 m_end[ 2 ];
    Int32 m_goalEntries[ 2 ][ 3 ];              /**< per leg the track entries of the goal components */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */
