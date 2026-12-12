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

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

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

class CSkeletonDefinition;

/**
 *  A full body inverse kinematics solver: it moves and rotates the bones of a skeleton so that several goal bones (feet,
 *  hands, the head) reach goal transforms at the same time, with the bones in between following. It is position based:
 *  the bones from the root bone of the solver to the goal bones are bodies whose joint positions are pulled to the goals
 *  and held to their bone lengths by distance constraints, in sweeps from the goals to the root and back, after which the
 *  positions are turned into local rotations with the joint limits. The semantics of the settings follow the full body
 *  IK of Unreal (PBIK); the numerics are those of this solver.
 *
 *  Settings, a DataNode object (the solver node of an IK rig of type "fullBodyIK", CIkRigDefinition); a missing member has
 *  the default given:
 *  - "rootBone": the bone name of the root of the solver (required); the solver only changes this bone (its translation,
 *    depending on the root behavior) and the bones below it;
 *  - "iterations" (20), "subIterations" (0, extra constraint sweeps per iteration), "massMultiplier" (1; the mass of a
 *    body is this times the number of bodies at and below it, a heavy body moves less), "allowStretch" (false: bone
 *    lengths are kept; true: bones may become longer to reach a goal), "globalPullChainAlpha" (1), "maxAngle" (30, the
 *    most a joint turns in one iteration, in degrees), "overRelaxation" (1.3, the factor on the constraint corrections);
 *  - "rootBehavior": "pinToInput" (default; the root keeps the transform of the input pose), "prePull" (the root is
 *    first moved and turned to fit the goals on average, with the alphas of "prePull", then kept there) or "free" (the
 *    root is solved like every other body);
 *  - "prePull": { "rotationAlpha" (0), "rotationAlphaX/Y/Z" (1), "positionAlpha" (1), "positionAlphaX/Y/Z" (1) };
 *  - "goals": [ { "goal" (name), "bone" (bone name), "chainDepth" (0: up to the root), "strengthAlpha" (1),
 *    "pullChainAlpha" (1), "pinRotation" (1) } ]: the goal slots, in order. A goal pulls its bone to the goal position with
 *    its strength and the bones above it with the pull chain alpha, falling off towards the root; pinRotation is how much
 *    the bone takes the goal rotation;
 *  - "bones": [ { "bone", "rotationStiffness" (0), "positionStiffness" (0), "x", "y", "z" ("free", "limited" or
 *    "locked"), "minX", "maxX", "minY", "maxY", "minZ", "maxZ" (degrees), "usePreferredAngles" (false), "preferredAngles"
 *    ([x, y, z] degrees) } ]: per bone limits of the rotation relative to the local rotation in the input pose, per axis of
 *    the bone (the euler decomposition of ToEulerDegrees()). Stiffness 1 makes the bone ignore what pulls it. The
 *    preferred angles are applied to the input pose of a bone that is nearly straight (its parent and child bones in
 *    line) before the iterations, which decides the direction a straight leg or arm bends in.
 *
 *  Goals are in model space. The solver changes the local pose and the model pose of the bones it moves, and of the bones
 *  below them (whose local transforms stay as they are), with Solve(). Bind() allocates; Solve() does not, and the same
 *  input gives the same output. One thread at a time per solver.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CFullBodyIkSolver
{
    public:

    /** A goal for one solve. The solver gives the defaults of the slots of its settings with GetGoalDefaults() */
    struct GUCEF_ANIMATION_PUBLIC_CPP SGoal
    {
        Int32 bone;                                 /**< skeleton bone the goal drives; a bone that is not a body of the solver is ignored */
        MATH::TFloat32Vector3D position;            /**< model space */
        MATH::TFloat32Quaternion rotation;          /**< model space, used with pinRotation */
        Float32 strengthAlpha;                      /**< how much the bone is pulled to the goal position, [0, 1] */
        Float32 pullChainAlpha;                     /**< how much the bones above pull along, [0, 1] */
        Float32 pinRotation;                        /**< how much the bone takes the goal rotation, [0, 1] */
        UInt32 chainDepth;                          /**< how many bones above are pulled along; 0 for up to the root */
        bool enabled;

        SGoal( void );
    };

    enum ERootBehavior
    {
        ROOTBEHAVIOR_PINTOINPUT = 0     ,
        ROOTBEHAVIOR_PREPULL            ,
        ROOTBEHAVIOR_FREE
    };
    typedef enum ERootBehavior TRootBehavior;

    enum ELimitType
    {
        LIMITTYPE_FREE = 0              ,
        LIMITTYPE_LIMITED               ,
        LIMITTYPE_LOCKED
    };
    typedef enum ELimitType TLimitType;

    /** The value of the member "type" of the solver node: "fullBodyIK" */
    static const char* const TypeName;

    CFullBodyIkSolver( void );
    ~CFullBodyIkSolver();

    /**
     *  Binds to a skeleton with the settings. Goals and bone settings that name bones the skeleton lacks, or that are not at or
     *  below the root bone, are left out and named in GetBindWarnings(). Fails, with the reason in 'problem', for settings
     *  that are invalid, a root bone that is not a bone, or when no goal is left. The skeleton must outlive the binding.
     *  Allocates everything Solve() uses.
     */
    bool Bind( const CSkeletonDefinition& skeleton, const CORE::CDataNode& solverSettings, CORE::CString& problem );

    bool IsBound( void ) const;

    const CORE::CString::StringVector& GetBindWarnings( void ) const;

    /**
     *  Moves the bones of the solver towards the goals. 'model' is the model pose of 'local' and is kept current for the
     *  bones that change. Goals with another bone than a body of the solver, or not enabled, are ignored. Does nothing for
     *  pose with another bone count than the skeleton.
     */
    void Solve( CModelSpacePose& model, CPose& local, const SGoal* goals, UInt32 goalCount ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The slot of the goal with the name of the settings, -1 for none */
    Int32 FindGoalSlot( const CORE::CString& goalName ) const;

    /** The number of goal slots of the settings */
    UInt32 GetGoalSlotCount( void ) const;

    /**
     *  The goal of a slot with the values of the settings, at the position and rotation of the bone in the bind pose
     *  of the skeleton and not enabled. False for a slot out of range; 'goal.bone' is -1 for a slot that was left out.
     */
    bool GetGoalDefaults( UInt32 slot, SGoal& goal ) const;

    /** The skeleton bone index of the root of the solver, -1 when not bound */
    Int32 GetRootBone( void ) const;

    /** The bones that Solve() can change in the local pose (the bodies), ascending; 'count' receives the number */
    const UInt32* GetBodyBones( UInt32& count ) const;

    /** The bones whose model transform Solve() updates: the root and everything below it, ascending */
    const UInt32* GetUpdatedBones( UInt32& count ) const;

    /** The rotation as euler angles in degrees, for the order of the limits: rotation = Rx( x ) * Ry( y ) * Rz( z ); y in [-90, 90] */
    static void ToEulerDegrees( const MATH::TFloat32Quaternion& rotation, Float32& x, Float32& y, Float32& z ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The inverse of ToEulerDegrees() */
    static MATH::TFloat32Quaternion FromEulerDegrees( Float32 x, Float32 y, Float32 z ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CFullBodyIkSolver( const CFullBodyIkSolver& src );              /**< not implemented */
    CFullBodyIkSolver& operator=( const CFullBodyIkSolver& src );   /**< not implemented */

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

#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */
