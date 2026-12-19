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

#ifndef GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H
#define GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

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
 *  One radial basis function solver of a rig (CRigLogicDefinition::SRbfSolver): from the values of its control inputs it
 *  computes a weight per pose target. The evaluation is that of the DNA behaviour layer:
 *
 *  1. The input values are converted by the distance method: Euclidean and Quaternion use them as given (Quaternion reads
 *     groups of 4 as unit quaternions xyzw), SwingAngle replaces every quaternion by its swing about the twist axis, TwistAngle
 *     by the unwound twist angle in radians about the twist axis (slot 0 of the group, the other three 0). The target
 *     rows are converted the same way once when the solver is set up.
 *  2. The distance of the input to a target: Euclidean the length of the difference; Quaternion and SwingAngle the root of the
 *     sum of squares over the quaternions of the arc length acos( 2 * dot^2 - 1 ) (0 when dot^2 is above 1); TwistAngle the
 *     root of the sum of squares of the differences of the twist angles (not wrapped).
 *  3. The kernel turns a distance d into a weight, with the radius r: Gaussian exp( -d / r^2 ), Exponential exp( -2 d / r ),
 *     Linear max( 0, 1 - d / r ), Cubic max( 0, 1 - ( d / r )^3 ), Quintic max( 0, 1 - ( d / r )^5 ).
 *  4. Additive: the kernel weights are the pose weights. Interpolative: the pose weights are the kernel weights multiplied
 *     by the inverse of the matrix of kernel values between the targets, limited to [ 0, 1 ].
 *  5. Normalisation: the weights are divided by their sum when it is above 1 (OnlyNormalizeAboveOne) or always
 *     (AlwaysNormalize); each is multiplied by the scale of its pose and set to 0 when it is not above the weight threshold.
 *
 *  An automatic radius is the mean distance over all pairs of targets. Set up once; Solve() allocates nothing.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicRbfSolver
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    CRigLogicRbfSolver( void );

    /**
     *  Builds the solver from its definition; 'poseScales' holds the scale of each target (one per pose index of the solver).
     *  False with the reason in 'problem' for a definition that cannot be evaluated: a target row of another width than the
     *  input list, an input count that is not a multiple of 4 for a quaternion based distance method, an enum value that is not
     *  defined, an automatic radius with fewer than two targets, a singular interpolation matrix.
     */
    bool Setup( const CRigLogicDefinition::SRbfSolver& definition, const TFloat32Vector& poseScales, CORE::CString& problem );

    UInt32 GetInputCount( void ) const;
    UInt32 GetTargetCount( void ) const;

    /** The radius in use: the one of the definition or the automatic one */
    Float32 GetRadius( void ) const;

    /**
     *  The weights of the targets for the inputs: 'input' holds GetInputCount() values and is overwritten by the converted
     *  values, 'scratch' and 'weights' hold GetTargetCount() values each.
     */
    void Solve( Float32* input, Float32* scratch, Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< TFloat32Vector > TMatrix;

    void ConvertInput( Float32* input ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void GetDistances( const TMatrix& targets, const Float32* input, UInt32 first, Float32* distances ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    Float32 GetKernel( Float32 distance ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void NormalizeAndCutOff( Float32* weights ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    UInt32 m_inputCount;
    UInt32 m_distanceMethod;
    UInt32 m_functionType;
    UInt32 m_normalizeMethod;
    UInt32 m_twistAxis;
    UInt32 m_solverType;
    Float32 m_radius;
    Float32 m_weightThreshold;
    TMatrix m_targets;                  /**< the target rows in the form of the input conversion */
    TMatrix m_distanceTargets;          /**< TwistAngle only: the target rows as twist angles */
    TFloat32Vector m_scales;
    TMatrix m_coefficients;             /**< Interpolative only: the inverse of the kernel matrix of the targets */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H ? */
