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

#ifndef GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H
#define GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#include "gucefANIMATION_CIProceduralClipGenerator.h"
#define GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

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
 *  Generator type "quadrupedGait": a walk cycle of four legs from a gait table. Each leg
 *  has a phase offset and the gait a duty factor (the share of the cycle a foot is on the ground). In stance the foot
 *  slides back along the ground by one stride (speed / frequency); in swing it moves forward on an arc of the lift
 *  height. The legs reach their feet with CTwoBoneIkSolver (upper leg, lower leg, foot joint; the foot keeps its bind
 *  rotation in model space, which fixes the hock of three bone legs). The body bobs and pitches with the lifted legs,
 *  the head turns against the pitch. Settings:
 *  - "gait": "walk" (default), "trot", "pace", "canter" or "gallop"; "phases": four phase offsets in cycles for the
 *    left front, right front, left hind and right hind legs, and "duty", replace those of the table;
 *  - "frequency": strides per second (default 1.2); "speed": model units per second, "liftHeight" and "bob" in model
 *    units: without them they follow the leg length L of the bound skeleton (the mean over the legs of upper plus lower
 *    leg): a stride of L (speed = frequency * L), a lift of 0.08 L and a bob of 0.02 L; SaveBoundConfig() gives them;
 *    "pitch": degrees (default 2); "headCounter": the share of the pitch the head turns back (default 0.5);
 *    "rootMotion" (default true);
 *  - "legBones": twelve bones, upper, lower and foot of the left front, right front, left hind and right hind leg;
 *    without it the quadruped roles of the rig mapping ("LeftFrontUpperLeg", ...);
 *  - "body": the bone that bobs (default the role "Hips"), "head" (default the role "Head", optional).
 *  Pure in t.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CQuadrupedGaitGenerator : public CIProceduralClipGenerator
{
    public:

    static const char* const TypeName;

    CQuadrupedGaitGenerator( void );

    virtual ~CQuadrupedGaitGenerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton ,
                       const CRigProfile* profile          ,
                       const CRigMapping* mapping          ,
                       CORE::CString& problem              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsEvaluateAt( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual Float64 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual SRootMotionSample GetRootMotion( Float64 from, Float64 to ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The phase offset of a leg (0 left front, 1 right front, 2 left hind, 3 right hind) and the duty factor in use */
    Float32 GetPhaseOffset( UInt32 leg ) const;

    Float32 GetDutyFactor( void ) const;

    /** The foot bone of a leg, -1 before Bind() */
    Int32 GetFootBone( UInt32 leg ) const;

    /** The speed, lift height and bob in use: the settings, or the values that follow the leg length of the bound skeleton */
    Float32 GetSpeed( void ) const;

    Float32 GetLiftHeight( void ) const;

    Float32 GetBob( void ) const;

    /** Whether a gait name is in the table, with its phase offsets and duty factor */
    static bool GetGait( const CORE::CString& name, Float32* phases, Float32& duty );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CQuadrupedGaitGenerator( const CQuadrupedGaitGenerator& src );              /**< not implemented */
    CQuadrupedGaitGenerator& operator=( const CQuadrupedGaitGenerator& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;

    struct SLeg
    {
        UInt32 upper;
        UInt32 lower;
        UInt32 end;
        MATH::TFloat32Vector3D foot;    /**< the bind position of the end, model space */
    };

    const CSkeletonDefinition* m_skeleton;
    CORE::CString m_gait;
    Float32 m_phases[ 4 ];
    Float32 m_duty;
    Float32 m_frequency;
    Float32 m_speed;
    bool m_speedGiven;
    bool m_liftHeightGiven;
    bool m_bobGiven;
    Float32 m_liftHeight;
    Float32 m_bob;
    Float32 m_pitch;
    Float32 m_headCounter;
    bool m_rootMotion;
    CORE::CString::StringVector m_legNames;
    CORE::CString m_bodyName;
    CORE::CString m_headName;
    SLeg m_legs[ 4 ];
    Int32 m_body;
    Int32 m_head;
    MATH::TFloat32Vector3D m_bodyAxis;  /**< the pitch axis in the frame of the body */
    MATH::TFloat32Vector3D m_bodyUp;    /**< model +Y in the parent frame of the body */
    MATH::TFloat32Vector3D m_headAxis;
    CModelSpacePose m_bindModel;
    mutable CModelSpacePose m_model;    /**< scratch of EvaluateAt() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CQUADRUPEDGAITGENERATOR_H ? */
