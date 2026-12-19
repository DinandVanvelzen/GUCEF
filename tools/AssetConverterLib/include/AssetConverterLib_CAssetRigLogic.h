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
 *  columns (inputs: the PSD values and raw controls) in groups: group g holds the rows named by 'outputs' and
 *  the columns named by 'inputs' as a dense row-major block (one row per output) in 'values', for the joints in 'joints'.
 *  'lods' holds per level of detail the number of rows (the first ones) that are in use; an empty list uses all.
 *
 *  The neutral pose (the rig's joints at rest) is 3 translation floats per joint and the rotation of every joint:
 *  3 floats (Euler angles in degrees, applied about the fixed axes in the order of 'rotationOrder', "XYZ" applies X first)
 *  or, after the coordinate system conversion, 4 floats (a quaternion xyzw) with 'neutralRotationsAreQuaternions' set.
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
    struct ASSETCONVERTERLIB_PUBLIC_CPP SConditionalTable
    {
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
    struct ASSETCONVERTERLIB_PUBLIC_CPP SJointGroup
    {
        typedef GUCEF::vector< SJointGroup > TVector;

        TUInt16Vector lods;
        TUInt16Vector inputs;
        TUInt16Vector outputs;
        TFloatVector values;                                /**< outputs.size() rows of inputs.size() values */
        TUInt16Vector joints;

        SJointGroup( void );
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

    /** The rotation of joint 'joint' of the rig at rest as a quaternion xyzw; false for a joint beyond the neutral pose */
    bool GetNeutralRotation( UInt32 joint, Float32 rotation[ 4 ] ) const;

    /**
     *  Whether the sizes and indices agree: the conditional tables of one size with indices inside the control lists,
     *  the PSD lists of one size, the joint groups holding a block of outputs x inputs values with outputs inside the
     *  rows, inputs inside the columns and joints inside the rig, the neutral pose of one entry per joint and the
     *  blend shape lists of one size with outputs inside the blend shapes. 'problem' tells the first rule that fails.
     */
    bool IsValid( CORE::CString& problem ) const;

    /** Everything but the arrays: names, scalars, the group count, the solver data */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; the arrays are left alone, the joint groups are made empty (one per written group) */
    bool Deserialize( const CORE::CDataNode& node );

    /**
     *  Converts to another coordinate system: the neutral translations and the translation outputs of the joint matrix
     *  as v' = scale * P v, the rotations as the rotation P R P^-1 (the vector part times the determinant), the scale
     *  outputs by the absolute axis mapping. Euler neutral rotations become quaternions. The three rows of an
     *  output triple that is split over groups cannot be recombined when P moves axes: those rows stay, the function
     *  returns false and the rig is marked in 'extras' ("spaceConversionIncomplete"). P is column-major.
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
