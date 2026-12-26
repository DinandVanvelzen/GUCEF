/*
 *  the behaviour of a facial rig as data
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

#ifndef ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#define ASSETCONVERTERLIB_CASSETRIGLOGIC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The behaviour of a facial rig as data (the DNA behaviour of a MetaHuman): controls that drive raw controls, raw
 *  controls that drive pose space deformers (PSD), the matrix that turns the control values into joint deltas, and
 *  the blend shape and animated map outputs. gucefANIMATION evaluates it (CRigLogicInstance). A value type.
 *
 *  Names: 'guiControls' are the inputs a person or animation drives, 'rawControls' the values the matrix reads,
 *  'blendShapes' the blend shape channels (named like the morph targets they drive), 'animatedMaps' the mask weights.
 *
 *  Joints: 'jointOfOutput' maps every joint of the rig (its own numbering) to a joint of the skin 'skin'
 *  (NoJoint: not in the skin). Each joint has OutputsPerJoint outputs: translation xyz, rotation xyz (degrees), scale
 *  xyz; output o belongs to joint o / OutputsPerJoint. The joint matrix has 'jointRows' rows (outputs) and 'jointColumns'
 *  columns (inputs: the raw controls, the PSD values and the solver inputs, in that order; 'jointColumns' is the number of
 *  inputs that are read, so an input of a group can lie above it) in groups: group g holds the rows named by 'outputs' and
 *  the columns named by 'inputs' as a dense row-major block (one row per output) in 'values', for the joints in 'joints'.
 *  'lods' holds per level of detail the number of rows (the first ones) that are in use; an empty list uses all.
 *
 *  The neutral pose (the rig's joints at rest) is 3 translation floats per joint and the rotation of every joint:
 *  3 floats (Euler angles in degrees, applied about the fixed axes in the order of 'rotationOrder', "XYZ" applies X first, with
 *  the direction of each axis in 'rotationSigns') or 4 floats (a quaternion xyzw) with 'neutralRotationsAreQuaternions' set.
 *  Euler angles add up in the axes of the DNA; the rotation they make is seen through 'quaternionSpace'.
 *
 *  The arrays are carried as buffers (the scene extension GUCEF_rig_logic); Serialize() writes the rest.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetRigLogic
{
    public:

    typedef GUCEF::vector< CAssetRigLogic > TRigLogicVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    static const UInt32 OutputsPerJoint = 9;                /**< translation xyz, rotation xyz, scale xyz */
    static const UInt32 NoJoint = 0xFFFFFFFFu;

    /** A table of conditional values: value 'inputs[ i ]' maps to 'outputs[ i ]' through from, to, slope and cut of entry i */
    class ASSETCONVERTERLIB_PUBLIC_CPP SConditionalTable
    {
        public:

        TUInt16Vector inputs;
        TUInt16Vector outputs;
        TFloatVector from;
        TFloatVector to;
        TFloatVector slope;
        TFloatVector cut;

        SConditionalTable( void );

        /** Whether the six lists have one size */
        bool HasConsistentSizes( void ) const;
    };

    /** A block of the joint matrix */
    class ASSETCONVERTERLIB_PUBLIC_CPP SJointGroup
    {
        public:

        typedef GUCEF::vector< SJointGroup > TVector;

        TUInt16Vector lods;
        TUInt16Vector inputs;
        TUInt16Vector outputs;
        TFloatVector values;                                /**< outputs.size() rows of inputs.size() values */
        TUInt16Vector joints;

        SJointGroup( void );
    };

    /** Values of SRbfSolver::solverType, the numbers the DNA behaviour layer stores */
    enum ERbfSolverType { RBFSOLVER_ADDITIVE = 0, RBFSOLVER_INTERPOLATIVE = 1 };

    /** A radial basis function solver: from the raw controls 'rawControls' it computes a weight for each pose in 'poses' (gucefANIMATION CRigLogicRbfSolver evaluates it) */
    class ASSETCONVERTERLIB_PUBLIC_CPP SRbfSolver
    {
        public:

        typedef GUCEF::vector< SRbfSolver > TVector;

        CORE::CString name;
        TUInt16Vector rawControls;                          /**< the raw controls the solver reads: indices into CAssetRigLogic::rawControls */
        TUInt16Vector poses;                                /**< indices into CAssetRigLogic::rbfPoses */
        TFloatVector targetValues;                          /**< per pose of the solver (in the order of 'poses') the values the inputs have at that pose: poses.size() rows of rawControls.size() values */
        Float32 radius;                                     /**< radians */
        bool automaticRadius;                               /**< the radius is the mean distance between the targets, 'radius' is not used */
        Float32 weightThreshold;
        UInt16 solverType;                                  /**< 0 additive, 1 interpolative */
        UInt16 distanceMethod;                              /**< 0 Euclidean, 1 quaternion, 2 swing angle, 3 twist angle */
        UInt16 normalizeMethod;                             /**< 0 only above one, 1 always */
        UInt16 functionType;                                /**< 0 Gaussian, 1 exponential, 2 linear, 3 cubic, 4 quintic */
        UInt16 twistAxis;                                   /**< 0 x, 1 y, 2 z */

        SRbfSolver( void );
    };

    /** A pose of the RBF solvers: its weight times 'scale' times the product of the controls 'inputControls', times 'outputWeights[ i ]', is added to the solver input 'outputControls[ i ]' */
    class ASSETCONVERTERLIB_PUBLIC_CPP SRbfPose
    {
        public:

        typedef GUCEF::vector< SRbfPose > TVector;

        CORE::CString name;
        Float32 scale;
        TUInt16Vector inputControls;                        /**< raw controls */
        TUInt16Vector outputControls;                       /**< inputs after the raw controls and the PSDs: raw count + PSD count + the solver input */
        TFloatVector outputWeights;

        SRbfPose( void );
    };

    /** A twist or swing setup of the DNA (see ANIMATION::CRigLogicDefinition::SRotationSetup) */
    class ASSETCONVERTERLIB_PUBLIC_CPP SRotationSetup
    {
        public:

        typedef GUCEF::vector< SRotationSetup > TVector;

        UInt16 twistAxis;                                   /**< 0 x, 1 y, 2 z */
        TFloatVector blendWeights;                          /**< per output joint */
        TUInt16Vector outputJoints;                         /**< joints of the rig with the quaternion rotation representation */
        TUInt16Vector inputControls;                        /**< 4 inputs: the quaternion x, y, z, w */

        SRotationSetup( void );
    };

    CORE::CString name;
    Int32 skin;                                             /**< index into CAssetScene::skins that jointOfOutput refers to; -1: none */
    UInt32 lodCount;

    CORE::CString::StringVector guiControls;
    CORE::CString::StringVector rawControls;
    CORE::CString::StringVector blendShapes;
    CORE::CString::StringVector animatedMaps;
    TUInt32Vector jointOfOutput;                            /**< one per joint of the rig: index into the joints of the skin, or NoJoint */

    TFloatVector neutralTranslations;                       /**< 3 per joint of the rig, scene units */
    TFloatVector neutralRotations;                          /**< 3 (Euler degrees) or 4 (quaternion) per joint of the rig */
    bool neutralRotationsAreQuaternions;
    CORE::CString rotationOrder;                            /**< the order of the Euler angles: three axis letters */

    SConditionalTable guiToRaw;                             /**< gui control values to raw control values */
    SConditionalTable rawToAnimatedMaps;                    /**< raw control values to animated map weights */
    UInt32 psdCount;
    UInt32 solverInputCount;                                /**< inputs after the raw controls and the PSDs that solvers produce: the machine learned controls, then the pose controls of the RBF solvers */
    CORE::CString::StringVector mlControls;                 /**< the names of the machine learned controls (the first inputs after the PSDs) */
    ANIMATION::CRigLogicDefinition::SMlBehavior ml;          /**< the machine learned behaviour (mlbh, mlbe) in the form of the runtime: its operations read and write the inputs; in the document (all of it, base64 arrays) its keys are those of the .guprig form; TakeArrays() leaves it */
    CORE::CString::StringVector rbfPoseControls;            /**< the names of the pose controls of the RBF solvers (the solver inputs after the machine learned ones) */
    SRbfSolver::TVector rbfSolvers;
    SRbfPose::TVector rbfPoses;
    GUCEF::vector< TUInt16Vector > rbfLodSolvers;           /**< per level of detail the solvers in use; empty: every solver at every level */
    TUInt16Vector jointRotationRepresentations;             /**< per joint 0 Euler angles, 1 quaternion (jbmd); empty: all Euler. The rotation rows of a joint are Euler angle deltas in the axes of the DNA: ConvertSpace leaves them and converts the rotation that they make through quaternionSpace */
    TFloatVector rotationSigns;                             /**< per axis +1 or -1: the rotation direction of the Euler angles (dsce); empty: all +1 */
    SRotationSetup::TVector twists;                         /**< twist setups (twsw) */
    SRotationSetup::TVector swings;                         /**< swing setups (twsw) */
    TFloatVector quaternionSpace;                           /**< the column-major 3x3 matrix P that ConvertSpace applied: the vector part of a rotation (neutral and delta, quaternion and Euler joints) becomes quaternionSpaceDeterminant * P * vector part; empty: the axes of the DNA */
    Float32 quaternionSpaceDeterminant;
    TUInt16Vector psdRows;
    TUInt16Vector psdColumns;
    TFloatVector psdValues;
    UInt32 jointRows;
    UInt32 jointColumns;
    SJointGroup::TVector jointGroups;
    TUInt16Vector blendShapeLods;
    TUInt16Vector blendShapeInputs;
    TUInt16Vector blendShapeOutputs;
    TUInt16Vector animatedMapLods;
    CORE::CDataNode solvers;                                /**< the RBF, twist and swing solvers, as decoded data */
    TInt32Vector blendShapeToMorph;                         /**< per blend shape: the slot of the morph weight it drives; -1: none */
    CORE::CDataNode extras;

    CAssetRigLogic( void );

    UInt32 GetJointCount( void ) const;

    /** The rotation of joint 'joint' of the rig at rest as a quaternion xyzw in the axes of the scene (Euler angles in the sequence and with the signs of the DNA, then through quaternionSpace); false for a joint beyond the neutral pose */
    bool GetNeutralRotation( UInt32 joint, Float32 rotation[ 4 ] ) const;

    /** Sets the rotation of joint 'joint' at rest to the quaternion xyzw in the axes of the scene, so that GetNeutralRotation() gives it back: Euler neutral rotations are decomposed in the sequence of the DNA; false for a joint beyond the neutral pose */
    bool SetNeutralRotation( UInt32 joint, const Float32 rotation[ 4 ] );

    /**
     *  Whether the sizes and indices agree: the conditional tables of one size with indices inside the control lists,
     *  the PSD lists of one size, the joint groups holding a block of outputs x inputs values with outputs inside the
     *  rows, inputs inside the columns and joints inside the rig, the neutral pose of one entry per joint and the
     *  blend shape lists of one size with outputs inside the blend shapes, the RBF solvers with targets of poses x inputs values, raw
     *  controls, poses and LOD lists inside their lists and poses that write solver inputs only. 'problem' tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Everything but the arrays: names, scalars, the group count, the solver data */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the arrays are left alone, the joint groups are made empty (one per written group) */
    bool Deserialize( const CORE::CDataNode& node );

    /**
     *  Takes the arrays of 'source' (the rig as the scene file carries it: Serialize() holds the rest): the neutral pose, the
     *  conditional tables, the PSD, the blend shape and animated map lists, the entries of the joint groups, solvers and poses. False, with
     *  nothing taken, when the counts of groups, solvers and poses of the two rigs differ.
     */
    bool TakeArrays( const CAssetRigLogic& source );

    /**
     *  Converts to another coordinate system: the neutral translations and the translation outputs of the joint matrix
     *  as v' = scale * P v, the scale outputs by the absolute axis mapping. The rotations are not recombined: the Euler
     *  neutral rotations and the rotation rows stay in the axes of the DNA, since Euler angles of different axes only
     *  add there; the rotation that they make becomes the rotation P R P^-1 (the vector part times the determinant) through
     *  quaternionSpace, and quaternion neutral rotations are converted. The three rows of a translation or scale output triple
     *  that is split over groups cannot be recombined when P moves axes: those rows stay, the function returns false and the
     *  rig is marked in 'extras' ("spaceConversionIncomplete"). P is column-major; a P that is not orthogonal leaves the rotations as they are, which is reported the same way.
     *  A rig with ML joints records the conversion of the translation and scale outputs in ml.outputSpace and ml.outputTranslationScale.
     */
    bool ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant );

    /** Changes the skin joints of jointOfOutput; a joint that 'jointMap' gives a negative value becomes NoJoint */
    void RemapJoints( const GUCEF::vector< Int32 >& jointMap );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETRIGLOGIC_H ? */
