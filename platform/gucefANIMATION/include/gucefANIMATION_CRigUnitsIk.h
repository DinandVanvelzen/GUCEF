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

#ifndef GUCEF_ANIMATION_CRIGUNITSIK_H
#define GUCEF_ANIMATION_CRIGUNITSIK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#include "gucefANIMATION_CFullBodyIkSolver.h"
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#include "gucefANIMATION_CIRigUnit.h"
#define GUCEF_ANIMATION_CIRIGUNIT_H
#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITPINS_H
#include "gucefANIMATION_CRigUnitPins.h"
#define GUCEF_ANIMATION_CRIGUNITPINS_H
#endif /* GUCEF_ANIMATION_CRIGUNITPINS_H ? */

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
 *  The full body IK unit PBIK, on CFullBodyIkSolver. Pins:
 *  - Root (an item): the root bone of the solver;
 *  - the literals Settings.Iterations (20), Settings.SubIterations, Settings.MassMultiplier, Settings.MaxAngle (30),
 *    Settings.OverRelaxation (1.3), Settings.GlobalPullChainAlpha, Settings.RootBehavior (PinToInput, PrePull, Free),
 *    Settings.PrePull.RotationAlpha, ...RotationAlphaX/Y/Z, ...PositionAlpha, ...PositionAlphaX/Y/Z, bAllowStretch;
 *  - Effectors.N for N = 0, 1, ...: the literals Bone and ChainDepth; the pins Transform (model space), PositionAlpha,
 *    RotationAlpha, StrengthAlpha, PullChainAlpha and PinRotation (all 1): the goal pulls its bone with StrengthAlpha *
 *    PositionAlpha and takes the goal rotation with PinRotation * RotationAlpha;
 *  - BoneSettings.N: the literals Bone, RotationStiffness, PositionStiffness, X, Y, Z (Free, Limited, Locked), MinX,
 *    MaxX, MinY, MaxY, MinZ, MaxZ (degrees), bUsePreferredAngles and PreferredAngles.X/Y/Z.
 *  ExcludedBones and the Mass and Rotation of the editor's settings that the solver lacks are left out, and the bind says
 *  so in its warnings. The unit solves on the current hierarchy and writes the local transforms of
 *  the bodies of the solver back into it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsIk : public CIRigUnit
{
    public:

    CRigUnitsIk( void );

    virtual ~CRigUnitsIk() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsIk( const CRigUnitsIk& src );              /**< not implemented */
    CRigUnitsIk& operator=( const CRigUnitsIk& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< const CRigValue* > TValueVector;
    typedef GUCEF::vector< CFullBodyIkSolver::SGoal > TGoalVector;

    CFullBodyIkSolver m_solver;
    CPose m_local;
    CModelSpacePose m_model;
    TGoalVector m_goals;
    TValueVector m_transforms;
    TValueVector m_positionAlphas;
    TValueVector m_rotationAlphas;
    TValueVector m_strengthAlphas;
    TValueVector m_pullChainAlphas;
    TValueVector m_pinRotations;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSIK_H ? */
