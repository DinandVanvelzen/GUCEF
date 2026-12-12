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

#ifndef GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H
#define GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#include "gucefANIMATION_CFullBodyIkSolver.h"
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */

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
 *  Modifier type "fullBodyIK": moves several bones (feet, hands, the head) to goal positions at the same time with
 *  CFullBodyIkSolver. Settings: the settings of the solver (rootBone, iterations, rootBehavior, bones, ...), and per
 *  entry of the array "goals" next to the members of the solver ("goal", "bone", "strengthAlpha", ...):
 *  - "positionParameter": a vector3 parameter with the goal position in model space;
 *  - "position": [x, y, z], a fixed goal position in model space, used when there is no positionParameter;
 *  - "rotationParameter": a vector3 parameter with the goal rotation as euler angles in degrees (the order of
 *    CFullBodyIkSolver::ToEulerDegrees()); without it the goal keeps the rotation of the bone in the bind pose;
 *  - "strengthParameter": a float parameter that replaces "strengthAlpha";
 *  - "enabledParameter": a bool parameter that switches the goal; a goal that has neither a positionParameter nor a
 *    position is not used.
 *  The weight of Apply() blends the result of the solver with the input pose. Pure: the result depends on the input
 *  pose and parameters only.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CFullBodyIkModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;              /**< "fullBodyIK" */

    CFullBodyIkModifier( void );

    virtual ~CFullBodyIkModifier() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The solver, for the goal slots and the warnings of Bind() */
    const CFullBodyIkSolver& GetSolver( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CFullBodyIkModifier( const CFullBodyIkModifier& src );              /**< not implemented */
    CFullBodyIkModifier& operator=( const CFullBodyIkModifier& src );   /**< not implemented */

    struct SGoalInput
    {
        CORE::CString positionName;
        CORE::CString rotationName;
        CORE::CString strengthName;
        CORE::CString enabledName;
        MATH::TFloat32Vector3D position;
        bool hasPosition;
        UInt32 positionParameter;
        UInt32 rotationParameter;
        UInt32 strengthParameter;
        UInt32 enabledParameter;

        SGoalInput( void );
    };

    typedef GUCEF::vector< SGoalInput > TGoalInputVector;
    typedef GUCEF::vector< CFullBodyIkSolver::SGoal > TGoalVector;
    typedef GUCEF::vector< MATH::TFloat32Quaternion > TQuaternionVector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;

    private:

    CORE::CDataNode m_settings;
    CFullBodyIkSolver m_solver;
    const CSkeletonDefinition* m_skeleton;
    TGoalInputVector m_inputs;
    TGoalVector m_goals;
    TQuaternionVector m_savedRotations;
    TVectorVector m_savedTranslations;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CFULLBODYIKMODIFIER_H ? */
