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

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The behaviour of a facial rig: how control values become joint deltas, blend shape weights and animated map
 *  weights (the form of the DNA behaviour layer). Evaluated by CRigLogicInstance. A value type.
 *
 *  Controls: the GUI controls are the inputs a person or an animation drives; the conditional table 'guiToRaw' turns
 *  them into the raw controls. The pose space deformer (PSD) values are products of raw controls. Raw controls,
 *  PSD values and solver inputs together form one input vector for everything after them: index i below the raw
 *  control count is raw control i, index rawCount + k is PSD value k, index rawCount + psdCount + s is solver input s.
 *  Solver inputs are the controls that the RBF solvers of a rig write (the pose controls): the solvers (SRbfSolver, SRbfPose)
 *  read raw controls and add the weights of their poses to solver inputs, see CRigLogicRbfSolver. Solver inputs that no
 *  solver of the LOD writes keep what the owner set with CRigLogicInstance::SetSolverInput(), 0 until it does.
 *
 *  Per level of detail (LOD) the rows, blend shape entries or table entries in use are the first lods[ lod ] of their
 *  list (a LOD beyond the list uses the last count, an empty list uses everything).
 *
 *  Joint outputs: joint j of the rig owns the outputs j * OutputsPerJoint + { 0..2 translation, 3..5 rotation in
 *  degrees, 6..8 scale }. The joint matrix is stored in groups; group g holds the rows named by 'outputs' and the
 *  columns named by 'inputs' as a dense block, row-major, one row per output.
 *
 *  The neutral pose of the joints (at rest) is 3 translation floats per joint and the rotation per joint as 3 Euler
 *  angles in degrees about the fixed axes in the order of 'rotationOrder' (the first letter turns first) with the
 *  direction of each axis in 'rotationSigns', or as a quaternion xyzw (4 floats) when 'neutralRotationsAreQuaternions' is set.
 *  The Euler angles of a joint at rest and its rotation rows add up (in the axes of the DNA) before the sequence turns them; the
 *  rotation that results is seen in the axes of the scene through 'quaternionSpace'.
 *
 *  The persistent form is a data node document (format "riglogic", version 1) that Serialize() writes and Deserialize() reads; it
 *  is stored as "<name>.guprig.<codec>" with the codec of the data store registry that the last extension names, so it works
 *  in text and binary data store codecs. The arrays of numbers (UInt16 and Float32 lists, and every float on its own) are
 *  attributes of base64 text of little-endian values (the "encoding" attribute "base64-le"); the name lists are arrays of strings;
 *  joint groups, RBF poses, RBF solvers, twists and swings are arrays of objects; the tables are objects.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicDefinition
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;

    static const UInt32 OutputsPerJoint = 9;
    static const UInt32 InvalidIndex = 0xFFFFFFFFu;

    static const char* const FileExtension;             /**< the kind extension of the file form: "<name>.guprig.<codec>" */

    /** An entry per row: control 'inputs[ i ]' in [ from, to ] adds slope * value + cut to 'outputs[ i ]'. The layout of the table in the file */
    struct GUCEF_ANIMATION_PUBLIC_CPP SConditionalTable
    {
        TUInt16Vector inputs;
        TUInt16Vector outputs;
        TFloat32Vector from;
        TFloat32Vector to;
        TFloat32Vector slope;
        TFloat32Vector cut;

        SConditionalTable( void );

        bool HasConsistentSizes( void ) const;
    };

    /** A block of the joint matrix. The layout of a group in the file */
    struct GUCEF_ANIMATION_PUBLIC_CPP SJointGroup
    {
        typedef GUCEF::vector< SJointGroup > TVector;

        TUInt16Vector lods;                             /**< per LOD the number of rows in use */
        TUInt16Vector inputs;                           /**< the columns */
        TUInt16Vector outputs;                          /**< the rows */
        TFloat32Vector values;                          /**< outputs.size() rows of inputs.size() values */
        TUInt16Vector joints;                           /**< the joints the group moves */

        SJointGroup( void );
    };

    /** Values of SRbfSolver::solverType, the numbers the DNA behaviour layer stores */
    enum ERbfSolverType { RBFSOLVER_ADDITIVE = 0, RBFSOLVER_INTERPOLATIVE = 1 };

    /** Values of SRbfSolver::distanceMethod */
    enum ERbfDistanceMethod { RBFDISTANCE_EUCLIDEAN = 0, RBFDISTANCE_QUATERNION = 1, RBFDISTANCE_SWINGANGLE = 2, RBFDISTANCE_TWISTANGLE = 3 };

    /** Values of SRbfSolver::functionType */
    enum ERbfFunctionType { RBFFUNCTION_GAUSSIAN = 0, RBFFUNCTION_EXPONENTIAL = 1, RBFFUNCTION_LINEAR = 2, RBFFUNCTION_CUBIC = 3, RBFFUNCTION_QUINTIC = 4 };

    /** Values of SRbfSolver::normalizeMethod */
    enum ERbfNormalizeMethod { RBFNORMALIZE_ONLYABOVEONE = 0, RBFNORMALIZE_ALWAYS = 1 };

    /** Values of SRbfSolver::twistAxis */
    enum ERbfTwistAxis { RBFTWISTAXIS_X = 0, RBFTWISTAXIS_Y = 1, RBFTWISTAXIS_Z = 2 };

    /**
     *  A radial basis function solver: from the raw controls 'rawControlIndices' it computes a weight for each pose in
     *  'poseIndices' (see CRigLogicRbfSolver). 'targetValues' holds per pose of the solver (in the order of 'poseIndices') the values the
     *  inputs have at that pose, poseIndices.size() rows of rawControlIndices.size() values. The radius is in radians.
     */
    struct GUCEF_ANIMATION_PUBLIC_CPP SRbfSolver
    {
        typedef GUCEF::vector< SRbfSolver > TVector;

        CORE::CString name;
        TUInt16Vector rawControlIndices;                /**< the raw controls the solver reads, below the raw control count */
        TUInt16Vector poseIndices;                      /**< indices into SContent::rbfPoses */
        TFloat32Vector targetValues;
        Float32 radius;
        bool automaticRadius;                           /**< the radius is the mean distance between the targets, 'radius' is not used */
        Float32 weightThreshold;                        /**< weights that are not above it are 0 */
        UInt16 solverType;
        UInt16 distanceMethod;
        UInt16 normalizeMethod;
        UInt16 functionType;
        UInt16 twistAxis;

        SRbfSolver( void );
    };

    /**
     *  A pose of the RBF solvers: its weight (from the solver, times 'scale', times the product of the controls
     *  'inputControlIndices') is added, times 'outputControlWeights[ i ]', to the input 'outputControlIndices[ i ]'.
     */
    struct GUCEF_ANIMATION_PUBLIC_CPP SRbfPose
    {
        typedef GUCEF::vector< SRbfPose > TVector;

        Float32 scale;
        TUInt16Vector inputControlIndices;              /**< raw controls, below the raw control count */
        TUInt16Vector outputControlIndices;             /**< solver inputs: from the raw control count plus the PSD count up */
        TFloat32Vector outputControlWeights;

        SRbfPose( void );
    };

    /** Values of SContent::jointRotationRepresentations, the numbers of the joint behaviour metadata of the DNA */
    enum ERotationRepresentation { ROTATION_EULER = 0, ROTATION_QUATERNION = 1 };

    /**
     *  A twist or swing setup of the DNA: from the quaternion held by the 4 controls 'inputControls' (x, y, z, w) the twist component
     *  about 'twistAxis' (0 x, 1 y, 2 z) is separated; each output joint receives a rotation that is the twist (or the inverse of the
     *  swing) blended towards the identity by its entry of 'blendWeights', see CRigLogicTwistSwing. The output joints have the
     *  quaternion rotation representation.
     */
    struct GUCEF_ANIMATION_PUBLIC_CPP SRotationSetup
    {
        typedef GUCEF::vector< SRotationSetup > TVector;

        UInt16 twistAxis;
        TFloat32Vector blendWeights;                    /**< per output joint */
        TUInt16Vector outputJoints;
        TUInt16Vector inputControls;                    /**< 4 inputs (raw controls, PSD values or solver inputs) forming x, y, z, w */

        SRotationSetup( void );
    };

    /** Everything the definition holds; the layout of the file */
    struct GUCEF_ANIMATION_PUBLIC_CPP SContent
    {
        CORE::CString name;
        UInt32 lodCount;
        bool clampRawControls;                          /**< raw control values are limited to [ 0, 1 ] after the mapping from the GUI controls */

        CORE::CString::StringVector guiControls;
        CORE::CString::StringVector rawControls;
        CORE::CString::StringVector blendShapes;
        CORE::CString::StringVector animatedMaps;
        CORE::CString::StringVector jointNames;         /**< one per joint of the rig: the name of the bone it moves */

        TUInt16Vector jointRotationRepresentations;     /**< per joint ERotationRepresentation: the rotation rows of a quaternion joint are the Euler angle deltas of one quaternion per input, blended into one rotation; empty: every joint is Euler */
        TFloat32Vector rotationSigns;                   /**< per axis the rotation direction (+1 or -1) of the Euler angles of the DNA; empty: all +1 */
        TFloat32Vector quaternionSpace;                 /**< a column-major 3x3 matrix P: the vector part of every rotation (the rotation that the neutral Euler angles plus the delta rows make, the rotation delta of a quaternion joint; a neutral quaternion is already in the axes of the scene) is made quaternionSpaceDeterminant * P * vector part (the conversion of the axes of the DNA to those of the scene); empty: not converted */
        Float32 quaternionSpaceDeterminant;

        TFloat32Vector neutralTranslations;             /**< 3 per joint */
        TFloat32Vector neutralRotations;                /**< 3 (Euler degrees) or 4 (quaternion xyzw) per joint */
        bool neutralRotationsAreQuaternions;
        CORE::CString rotationOrder;                    /**< three axis letters */

        SConditionalTable guiToRaw;
        SConditionalTable rawToAnimatedMaps;            /**< inputs index the raw controls, PSD values and solver inputs together */
        TUInt16Vector animatedMapLods;                  /**< per LOD the number of entries of rawToAnimatedMaps in use */

        UInt32 psdCount;
        TUInt16Vector psdRows;                          /**< per entry the PSD value it belongs to */
        TUInt16Vector psdColumns;                       /**< per entry the input it reads: a raw control or a solver input (ML control, RBF pose control), never a PSD value */
        TFloat32Vector psdValues;                       /**< per entry its factor */

        UInt32 jointRows;                               /**< OutputsPerJoint times the joint count */
        UInt32 solverInputCount;                        /**< inputs after the raw controls and the PSD values that solvers produce */
        UInt32 jointColumns;                            /**< the number of columns of the joint matrix: the inputs from 0 up that joints read, at most the raw control count plus the PSD count plus the solver input count */
        SJointGroup::TVector jointGroups;

        TUInt16Vector blendShapeLods;                   /**< per LOD the number of entries in use */
        TUInt16Vector blendShapeInputs;                 /**< per entry the index into raw controls, PSD values and solver inputs */
        TUInt16Vector blendShapeOutputs;                /**< per entry the blend shape it sets */

        SRbfSolver::TVector rbfSolvers;
        SRbfPose::TVector rbfPoses;
        GUCEF::vector< TUInt16Vector > rbfLodSolvers;   /**< per LOD the solvers in use; empty: every solver at every LOD */

        SRotationSetup::TVector twists;                 /**< evaluated after the joint groups: setups of twist rotations */
        SRotationSetup::TVector swings;                 /**< evaluated after the joint groups: setups of swing rotations */

        SContent( void );
    };

    CRigLogicDefinition( void );

    const SContent& GetContent( void ) const;

    /** Replaces the content; the definition is not checked, see IsValid() */
    void SetContent( const SContent& content );

    UInt32 GetJointCount( void ) const;

    /** The DNA rotation sequence (0 xyz, 1 xzy, 2 yxz, 3 yzx, 4 zxy, 5 zyx) of the rotation order name; 0 for a name that is none of them */
    UInt32 GetRotationSequence( void ) const;

    /** Whether joint 'j' has the quaternion rotation representation */
    bool IsJointRotationQuaternion( UInt32 j ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Whether sizes and indices agree: tables of one size with indices inside their lists, PSD entries inside
     *  the PSD and raw control counts, joint groups of outputs x inputs values with outputs inside the rows and
     *  inputs inside the columns (jointColumns is at most the raw control count plus the PSD count plus the solver input
     *  count: the columns beyond jointColumns are inputs no joint reads), one neutral entry per joint, LOD lists of
     *  non-decreasing counts inside their lists, solvers that CRigLogicRbfSolver can evaluate with poses and controls inside their lists.
     *  The problem tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes the document form into 'node' (an object); false when an array does not fit the 32 bit size of base64 text. The definition is not checked, see IsValid() */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads the document form that Serialize() writes; the definition is checked with IsValid() and left unchanged when that or the reading fails, the reason in 'problem' */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    private:

    bool IsRbfValid( CORE::CString& problem ) const;

    private:

    SContent m_content;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */
