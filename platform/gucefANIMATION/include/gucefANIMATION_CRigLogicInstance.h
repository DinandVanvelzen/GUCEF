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

#ifndef GUCEF_ANIMATION_CRIGLOGICINSTANCE_H
#define GUCEF_ANIMATION_CRIGLOGICINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H
#include "gucefANIMATION_CRigLogicRbfSolver.h"
#define GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H
#include "gucefANIMATION_CRigLogicMlEvaluator.h"
#define GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H
#endif /* GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H
#include "gucefANIMATION_CRigLogicMlJoints.h"
#define GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H
#endif /* GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H ? */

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
 *  The control values and outputs of one face of a CRigLogicDefinition. Bind() sizes everything; after that no call
 *  allocates, so the evaluation is realtime-safe. One owner thread at a time.
 *
 *  The controls come from two sources, the last one set wins: SetGuiControl() makes Evaluate() map the GUI controls
 *  to the raw controls first (the table of the definition); SetRawControl() sets the raw controls directly and
 *  Evaluate() leaves them as they are.
 *
 *  Evaluate( lod ) computes, from the raw controls: first the machine learned behaviour (the operations of the LOD read and
 *  write the input vector, see CRigLogicMlEvaluator; the masks of the mesh regions weigh the networks, see SetMlRegionMask()), then
 *  the solver inputs written by the RBF solvers of the LOD (per solver
 *  the solver inputs of its poses are set to 0, then each pose adds its weight times its output weights, times the product
 *  of its input controls, to its outputs), the PSD values (per PSD row the product over its entries of
 *  raw control times entry factor), then per joint group row the sum of the matrix row times the inputs (raw controls,
 *  PSD values and solver inputs in one vector), the rotations of the quaternion joints, the twists and swings, then the ML joints (their
 *  inputs added to the joint outputs, see CRigLogicMlJoints), the blend shape weights (the input of each entry), and the animated map weights
 *  (the conditional table over the inputs, limited to [ 0, 1 ]). Rows, entries and table entries beyond the
 *  count of the LOD give 0.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicInstance
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    CRigLogicInstance( void );

    /** Sizes the buffers for the definition, which must outlive the instance and stay unchanged; false for a definition that is not valid */
    bool Bind( const CRigLogicDefinition& definition );

    /**
     *  All controls and outputs to 0 and the machine learned buffers to 0, except the initial values of RigLogic: 1 for the ML controls
     *  whose name ends in ".w" or ".qw" and for the raw controls with such a name that RBF solvers, twists or swings read. Bind() sets them too.
     */
    void Reset( void );

    /** Sets the mask of mesh region 'index' (SMlBehavior::regionNames), 1 after Bind(); false for an index beyond the regions */
    bool SetMlRegionMask( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetMlRegionCount( void ) const;

    UInt32 FindGuiControl( const CORE::CString& name ) const;

    UInt32 FindRawControl( const CORE::CString& name ) const;

    /** False for an index beyond the controls; the value is kept as given */
    bool SetGuiControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool SetRawControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Sets solver input 'index' (input rawCount + psdCount + index); false for an index beyond the solver inputs.
     *  Evaluate() sets the solver inputs that the RBF solvers of the LOD write (the solvers give the weights of their
     *  poses, see CRigLogicRbfSolver); a solver input that no solver writes keeps the value set here, 0 until set,
     *  and Reset() sets it to 0.
     */
    bool SetSolverInput( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool SetGuiControl( const CORE::CString& name, Float32 value );

    bool SetRawControl( const CORE::CString& name, Float32 value );

    /** The raw controls from the GUI controls: the sum of the table rows whose input is in range, limited when the definition says so */
    void MapGuiToRaw( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The outputs for the controls as they are; a LOD beyond the last uses the last */
    void Evaluate( UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetGuiControlCount( void ) const;
    UInt32 GetRawControlCount( void ) const;
    UInt32 GetPsdCount( void ) const;
    UInt32 GetSolverInputCount( void ) const;
    UInt32 GetJointCount( void ) const;
    UInt32 GetBlendShapeCount( void ) const;
    UInt32 GetAnimatedMapCount( void ) const;

    /** The raw controls, the PSD values, then the solver inputs, as the last Evaluate() left them */
    const Float32* GetInputs( void ) const;

    /**
     *  OutputsPerJoint per joint: translation xyz, rotation xyz in degrees, scale xyz. The rotation of a joint with the
     *  quaternion representation is not in here (its entries stay 0): see GetJointRotationDeltas().
     */
    const Float32* GetJointDeltas( void ) const;

    /**
     *  4 per joint: the rotation delta x, y, z, w of the joints with the quaternion rotation representation (the product, over the
     *  inputs of the joint group, of the rotations of its columns blended with the identity by the input value, then the twist and
     *  swing setups), the identity for the other joints.
     */
    const Float32* GetJointRotationDeltas( void ) const;

    const Float32* GetBlendShapeWeights( void ) const;

    const Float32* GetAnimatedMapWeights( void ) const;

    const CRigLogicDefinition* GetDefinition( void ) const;

    private:

    CRigLogicInstance( const CRigLogicInstance& src );                /**< not implemented */
    CRigLogicInstance& operator=( const CRigLogicInstance& src );     /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TNameMap;

    const CRigLogicDefinition* m_definition;
    TNameMap m_guiNames;
    TNameMap m_rawNames;
    TFloat32Vector m_guiValues;
    TFloat32Vector m_inputs;            /**< raw controls, then PSD values, then solver inputs */
    TFloat32Vector m_initialInputs;     /**< the values Reset() gives the inputs */
    CRigLogicMlEvaluator m_mlEvaluator;
    CRigLogicMlJoints m_mlJoints;
    TFloat32Vector m_mlMasks;           /**< per mesh region */
    typedef GUCEF::vector< CRigLogicRbfSolver > TRbfSolverVector;

    TRbfSolverVector m_rbfSolvers;
    TFloat32Vector m_rbfInput;          /**< the scratch of the solver that is evaluated */
    TFloat32Vector m_rbfScratch;
    TFloat32Vector m_rbfWeights;
    TFloat32Vector m_psdSeed;           /**< per PSD value 1 when it has entries, else 0 */
    TFloat32Vector m_jointDeltas;

    /** A joint of a group with the quaternion rotation representation: the first row of its rotation and the offset of its quaternions (one per column) in m_quaternionValues */
    struct SQuaternionEntry
    {
        UInt32 joint;
        UInt32 firstRow;
        size_t offset;
    };
    struct SQuaternionGroup
    {
        UInt32 group;
        GUCEF::vector< SQuaternionEntry > entries;
    };
    /** A twist and swing pair with the inputs they share, the shape the DNA evaluation takes (see CRigLogicTwistSwing) */
    struct SRotationPair
    {
        const CRigLogicDefinition::SRotationSetup* twist;
        const CRigLogicDefinition::SRotationSetup* swing;
    };

    GUCEF::vector< SQuaternionGroup > m_quaternionGroups;
    TFloat32Vector m_quaternionValues;
    GUCEF::vector< SRotationPair > m_rotationPairs;
    TFloat32Vector m_jointRotations;
    bool m_hasQuaternionJoints;
    TFloat32Vector m_blendShapeWeights;
    TFloat32Vector m_animatedMapWeights;
    bool m_rawFromGui;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICINSTANCE_H ? */
