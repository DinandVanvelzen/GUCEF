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

#ifndef GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H
#define GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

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
 *  Modifier type "springChain": secondary motion of tails, ears, hair, cloth strips. Per
 *  joint of a chain a damped spring pulls the end of its bone towards where the animated pose puts it, relative to the
 *  simulated parent; the ends keep their place in model space while the parents move, so the chain lags, swings and
 *  settles. Settings:
 *  - "bones": the chain, by bone name or role (a chain role adds all its bones), each bone the parent of the next
 *    (required, at least two);
 *  - "stiffness": per joint along the chain, samples of a curve from the first to the last joint (default [ 80 ]);
 *  - "damping": samples like "stiffness"; when absent "dampingRatio" (default 0.7) of critical damping;
 *  - "gravity": an acceleration in model space (default [0, 0, 0]);
 *  - "maxAngle": the largest deviation of a bone from its animated direction in degrees (default 60);
 *  - "subStep": the fixed internal step in seconds (default 1/120); "maxSubSteps": the most steps per update
 *    (default 16), time beyond them is dropped;
 *  - "velocityParam": a vector3 parameter with the velocity of the character in model space, so the chain also lags
 *    behind motion of the whole character (optional).
 *  The simulation runs in Apply(), over the time Update() collected, in whole sub-steps; the rest carries over. So
 *  the result depends on the history of updates (stateful), but not on how the time was split into updates beyond the
 *  sub-step grid: graph instances evaluate it deterministically with EvaluateAt(). Stiffness and damping are capped to
 *  what the sub-step keeps stable.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSpringChainModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;

    CSpringChainModifier( void );

    virtual ~CSpringChainModifier() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The number of sub-steps run since Bind() or Reset() */
    UInt32 GetStepCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSpringChainModifier( const CSpringChainModifier& src );              /**< not implemented */
    CSpringChainModifier& operator=( const CSpringChainModifier& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;
    typedef GUCEF::vector< MATH::TFloat32Quaternion > TQuaternionVector;

    void Simulate( const CModelSpacePose& model, UInt32 steps ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CSkeletonDefinition* m_skeleton;
    CORE::CString::StringVector m_boneNames;
    TFloat32Vector m_stiffnessCurve;
    TFloat32Vector m_dampingCurve;
    Float32 m_dampingRatio;
    MATH::TFloat32Vector3D m_gravity;
    Float32 m_maxAngle;
    Float32 m_subStep;
    UInt32 m_maxSubSteps;
    CORE::CString m_velocityName;
    UInt32 m_velocityParameter;
    TUInt32Vector m_bones;
    TFloat32Vector m_stiffness;         /**< per joint, capped */
    TFloat32Vector m_damping;           /**< per joint, capped */
    TVectorVector m_tips;               /**< per joint the simulated end of its bone, model space */
    TVectorVector m_velocities;
    TVectorVector m_positions;          /**< scratch: the animated joint positions */
    TVectorVector m_directions;         /**< scratch: the animated bone directions */
    TFloat32Vector m_lengths;           /**< scratch: the animated bone lengths */
    TQuaternionVector m_deltas;         /**< scratch: per joint the model rotation added to the animated one */
    MATH::TFloat32Vector3D m_velocity;
    Float64 m_pendingTime;
    UInt32 m_stepCount;
    bool m_started;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSPRINGCHAINMODIFIER_H ? */
