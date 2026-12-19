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

#ifndef GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H
#define GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H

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
 *  Evaluates the machine learned behaviour of a CRigLogicDefinition (the operation sets of SMlBehavior::types) the way the RigLogic
 *  CPU evaluator does. Setup() turns the operations of the DNA into evaluable operations:
 *
 *  - a set whose first MLP or WeightedSum operation is an MLP is an MLP set: its MLP operations with a network that has layers are
 *    evaluated, its other operations are inert; a set whose first such operation is a WeightedSum is a WeightedSum set: each of its
 *    operations with parameters sums its dependencies (parameters[ 0 ] outputs, parameters[ 1 + d ] the Float32 bits of the weight of
 *    dependency d); a set without MLP and WeightedSum operations is dropped, with the dependencies on it.
 *  - an MLP operation reads the inputs that the parameters of its Gather dependencies name (concatenated) or, when there are none,
 *    the outputs of its dependencies (concatenated, each the output count of that operation); it writes its outputs to the inputs that
 *    the parameters of the Scatter operations of later sets that depend on it name, else to its own buffer for its dependants.
 *  - the rows of a layer in use at a LOD are parameters[ 1 + layer * lodCount + lod ] when the parameters hold a count per layer and
 *    LOD, else all rows. The rows are computed in the blocks of RigLogic (blocks of 8 rows, then of 4; the rows of a layer are padded
 *    to a multiple of 4 with zero weights and biases), so the rows of the last block past the rows in use are computed as well.
 *  - the mask of the network (SMlNetwork::maskIndex) weighs the outputs; a mask of 0 writes the default values instead (0, but 1 for
 *    an output that feeds the w of a quaternion ML joint) and skips the network.
 *
 *  Each operation keeps its buffer from one evaluation to the next (two halves the layers alternate in), as RigLogic does; the
 *  arithmetic is in Float32. Evaluate() runs per type, per set in order, the operations of the LOD. The values feed the inputs of
 *  the rig, so a LOD that leaves an operation out leaves its outputs as they were.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicMlEvaluator
{
    public:

    typedef CRigLogicDefinition::TFloat32Vector TFloat32Vector;
    typedef CRigLogicDefinition::TUInt16Vector TUInt16Vector;
    typedef CRigLogicDefinition::TUInt32Vector TUInt32Vector;

    CRigLogicMlEvaluator( void );

    /**
     *  Builds the evaluable operations of the content; false when an operation would read or write outside its buffers (the checks
     *  of the RigLogic validator), the reason in 'problem'. Expects content that passes the other checks of CRigLogicDefinition::IsValid().
     */
    bool Setup( const CRigLogicDefinition::SContent& content, CORE::CString& problem );

    /** Every buffer to 0 */
    void Reset( void );

    /** Whether there is an operation to evaluate */
    bool IsEmpty( void ) const;

    /** Runs the operations of the LOD on the input vector 'inputs' with one mask per mesh region; a LOD beyond the last uses the last */
    void Evaluate( Float32* inputs, UInt32 lod, const Float32* masks ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The activation function 'activation' (CRigLogicDefinition::EMlActivation) of a sum; 'parameters' is read by the leaky ReLU */
    static Float32 Activate( UInt16 activation, Float32 sum, const Float32* parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The rows that RigLogic computes when 'rowsInUse' rows of a layer with 'paddedRows' rows (a multiple of 4) are in use */
    static UInt32 GetComputedRowCount( UInt32 rowsInUse, UInt32 paddedRows ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    enum EKind { KIND_INERT = 0, KIND_MLP = 1, KIND_WEIGHTEDSUM = 2 };

    struct SOperation
    {
        UInt16 kind;
        const CRigLogicDefinition::SMlNetwork* network;
        TUInt16Vector inputControls;
        TUInt32Vector dependencies;                 /**< the operations (indices into m_operations) the operation reads */
        TUInt16Vector dependencyCounts;             /**< per dependency of the DNA the outputs that are read */
        TUInt16Vector outputIndices;
        TUInt16Vector outputCountsPerLod;
        TUInt32Vector rowsPerLod;                   /**< per layer and LOD the rows computed */
        TFloat32Vector defaults;
        TFloat32Vector weights;                     /**< per dependency the weight of a weighted sum */
        UInt32 outputCount;
        UInt32 tailZeroCount;
        size_t bufferOffset;
        UInt32 bufferSize;

        SOperation( void );
    };

    struct SOperationSet
    {
        size_t firstOperation;
        size_t operationCount;
        const GUCEF::vector< TUInt16Vector >* lodOperations;

        SOperationSet( void );
    };

    GUCEF::vector< SOperation > m_operations;
    GUCEF::vector< SOperationSet > m_sets;
    TFloat32Vector m_buffer;
    UInt32 m_lodCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H ? */
