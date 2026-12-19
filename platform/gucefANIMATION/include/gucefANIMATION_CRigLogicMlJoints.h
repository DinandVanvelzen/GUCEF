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

#ifndef GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H
#define GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H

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
 *  Evaluates the machine learned joints of a CRigLogicDefinition (SMlBehavior::jointInputs and jointOutputs) the way the RigLogic CPU
 *  ML joints evaluator does (src/riglogic/joints/cpu/ml of the public OpenRigLogic source). Each ML joint attribute reads one input
 *  and names joint * attributes + attribute, the attributes per joint being 3 translation, 3 Euler angle or 4 quaternion (xyzw)
 *  rotation values (the rotation type parameter, Euler angles when it is absent) and 3 scale values.
 *
 *  Setup() takes per LOD the attributes of the joints of the LOD (SMlBehavior::lodJoints):
 *  - a translation or scale attribute adds its input to the joint output (CRigLogicDefinition::OutputsPerJoint layout), through the
 *    output space of SMlBehavior (the conversion that the translation and scale rows of the joint matrix went through).
 *  - the rotation attributes of a joint form one rotation, read from the input of the first of them that the list names and the
 *    inputs after it (later rotation attributes of the same joint are dropped). Its adapter follows the rotation representation of
 *    the joint: into a quaternion joint the normalized quaternion (or the quaternion of the Euler angles, in the rotation sequence
 *    and signs of the rig) is multiplied in front of the rotation of the joint; into an Euler angle joint the Euler angles (degrees)
 *    of the normalized quaternion are added to its rotation outputs. Euler angles into an Euler angle joint are refused: RigLogic
 *    runs them through its quaternion adapter, which reads 4 values of a 3 value attribute.
 *  - when the parameters state the full coordinate system of the values (the x, y and z axis directions, the 3 rotation signs and
 *    the rotation sequence) and it differs from that of the rig (SMlBehavior::coordinateSystem, the rotation sequence and signs of
 *    the rig), the inputs are converted in place before they are added, once per distinct base input: translation v * C, scale
 *    v * |C| (the signs of the deltas kept), rotation R' = C^T R C, where C is the change of basis of tdm (rows: the source axes in
 *    the destination axes).
 *
 *  The joint outputs are in the axes of the DNA, before CRigLogicInstance applies quaternionSpace.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicMlJoints
{
    public:

    typedef CRigLogicDefinition::TFloat32Vector TFloat32Vector;
    typedef CRigLogicDefinition::TUInt16Vector TUInt16Vector;
    typedef CRigLogicDefinition::TUInt32Vector TUInt32Vector;

    CRigLogicMlJoints( void );

    /**
     *  Builds the per LOD attribute lists of the definition; false when an attribute names a joint beyond the joints, a parameter is
     *  not a known direction or rotation sequence, a rotation reads inputs beyond the inputs or is Euler angles into an Euler angle
     *  joint, the reason in 'problem'. Expects content that passes the other checks of CRigLogicDefinition::IsValid().
     */
    bool Setup( const CRigLogicDefinition& definition, CORE::CString& problem );

    /** Whether there is an attribute to evaluate */
    bool IsEmpty( void ) const;

    /**
     *  Adds the attributes of the LOD (a LOD beyond the last uses the last) to 'jointDeltas' (OutputsPerJoint per joint, rotations in
     *  degrees) and 'jointRotations' (a quaternion xyzw per joint); converts the inputs it reads in place when the coordinate system differs
     */
    void Evaluate( Float32* inputs, Float32* jointDeltas, Float32* jointRotations, UInt32 lod ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The change of basis of tdm from the coordinate system 'source' to 'destination' (3 DNA Direction numbers each): row-major C, v' = v * C */
    static void GetChangeOfBasis( const UInt16* source, const UInt16* destination, Float32* c );

    /**
     *  The Euler angles (radians, indexed by axis) of the rotation 'euler' (sourceSequence, sourceSigns) seen through the change of
     *  basis 'c' (row-major, determinant +1 or -1) in destinationSequence and destinationSigns; 'out' may alias 'euler'
     */
    static void ConvertRotation( const Float32* euler, const Float32* c, UInt32 sourceSequence, const Float32* sourceSigns,
                                 UInt32 destinationSequence, const Float32* destinationSigns, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    enum EAdapter
    {
        ADAPTER_QUATERNION_TO_QUATERNION = 0,
        ADAPTER_EULER_TO_QUATERNION = 1,
        ADAPTER_QUATERNION_TO_EULER = 2
    };

    struct SRotation
    {
        UInt16 input;           /**< the first input of the rotation */
        UInt16 adapter;         /**< EAdapter */
        UInt32 joint;
    };

    struct SLod
    {
        TUInt16Vector inputs;                   /**< the translation and scale attributes: the input */
        TUInt32Vector outputs;                  /**< the translation and scale attributes: the joint output */
        TFloat32Vector factors;                 /**< the translation and scale attributes: the factor of the output space */
        GUCEF::vector< SRotation > rotations;
        TUInt16Vector translationBases;         /**< the distinct inputs of the x translation attributes, converted when the axes differ */
        TUInt16Vector rotationBases;            /**< the distinct first inputs of the rotations, converted when the axes differ */
        TUInt16Vector scaleBases;               /**< the distinct inputs of the x scale attributes, converted when the axes differ */
    };

    void ConvertInputs( Float32* inputs, const SLod& lod ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    GUCEF::vector< SLod > m_lods;
    Float32 m_changeOfBasis[ 9 ];
    Float32 m_sourceSigns[ 3 ];
    Float32 m_destinationSigns[ 3 ];
    UInt32 m_sourceSequence;
    UInt32 m_destinationSequence;
    Float32 m_toRadians;                        /**< the factor from the unit of the Euler angle values to radians */
    bool m_quaternionValues;                    /**< the rotation values are quaternions, else Euler angles */
    bool m_converted;                           /**< the coordinate system of the values differs from that of the rig */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H ? */
