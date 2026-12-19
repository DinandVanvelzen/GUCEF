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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <string.h>

#include "gucefANIMATION_CRigLogicMlEvaluator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CRigLogicDefinition D;

/*-------------------------------------------------------------------------*/

UInt32
RoundUp( UInt32 value, UInt32 multiple )
{GUCEF_TRACE;
    return ( ( value + multiple - 1 ) / multiple ) * multiple;
}

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const char* why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The value of the parameter 'key' of the ML joints, 'fallback' when it is absent (the first pair with the key counts) */
UInt16
FindJointParameter( const D::SContent& c, UInt16 key, UInt16 fallback )
{GUCEF_TRACE;
    const size_t count = c.ml.jointParameterKeys.size() < c.ml.jointParameterValues.size() ? c.ml.jointParameterKeys.size() : c.ml.jointParameterValues.size();
    for ( size_t i=0; i<count; ++i )
        if ( c.ml.jointParameterKeys[ i ] == key )
            return c.ml.jointParameterValues[ i ];
    return fallback;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicMlEvaluator::SOperation::SOperation( void )
    : kind( KIND_INERT )
    , network( GUCEF_NULL )
    , inputControls()
    , dependencies()
    , dependencyCounts()
    , outputIndices()
    , outputCountsPerLod()
    , rowsPerLod()
    , defaults()
    , weights()
    , outputCount( 0 )
    , tailZeroCount( 0 )
    , bufferOffset( 0 )
    , bufferSize( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicMlEvaluator::SOperationSet::SOperationSet( void )
    : firstOperation( 0 )
    , operationCount( 0 )
    , lodOperations( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicMlEvaluator::CRigLogicMlEvaluator( void )
    : m_operations()
    , m_sets()
    , m_buffer()
    , m_lodCount( 1 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicMlEvaluator::GetComputedRowCount( UInt32 rowsInUse, UInt32 paddedRows ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // the row view of RigLogic (PaddedBlockView with blocks of 8 rows padded to 4) and the loops of its layer evaluation:
    // blocks of 8 up to the last full block of the padded view, then blocks of 4 until the rows in use are covered
    const bool endsWithBlockOf4 = 4 == paddedRows % 8;
    const bool insideLastBlockOf4 = paddedRows - rowsInUse < 4;
    const UInt32 multiple = ( endsWithBlockOf4 && insideLastBlockOf4 ) ? 4 : 8;
    const UInt32 paddedView = ( ( rowsInUse + multiple - 1 ) / multiple ) * multiple;
    UInt32 computed = paddedView - paddedView % 8;
    while ( computed < rowsInUse )
        computed += 4;
    return computed;
}

/*-------------------------------------------------------------------------*/

Float32
CRigLogicMlEvaluator::Activate( UInt16 activation, Float32 sum, const Float32* parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( activation )
    {
        case D::MLACTIVATION_RELU: return sum < 0.0f ? 0.0f : sum;
        case D::MLACTIVATION_LEAKYRELU: return sum < 0.0f ? sum * parameters[ 0 ] : sum;
        case D::MLACTIVATION_TANH: return tanhf( sum );
        case D::MLACTIVATION_SIGMOID: return 1.0f / ( 1.0f + expf( -sum ) );
        default: return sum;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicMlEvaluator::Setup( const CRigLogicDefinition::SContent& c, CORE::CString& problem )
{GUCEF_TRACE;

    m_operations.clear();
    m_sets.clear();
    m_buffer.clear();
    m_lodCount = c.lodCount > 0 ? c.lodCount : 1;
    const UInt32 lodCount = m_lodCount;

    // the ML joint attribute layout, for the default values (1 for the w of a quaternion)
    const UInt16 rotationType = FindJointParameter( c, D::MLJOINTPARAMETER_ROTATIONTYPE, D::ROTATION_EULER );
    const UInt32 attributeCount = 3 + ( D::ROTATION_QUATERNION == rotationType ? 4 : 3 ) + 3;
    const UInt32 wAttribute = 3 + 4 - 1;

    for ( size_t t=0; t<c.ml.types.size(); ++t )
    {
        const D::SMlOperationSet::TVector& sets = c.ml.types[ t ].sets;
        GUCEF::vector< size_t > setFirst( sets.size(), 0 );
        GUCEF::vector< UInt16 > setKind( sets.size(), (UInt16) KIND_INERT );
        const size_t typeFirst = m_operations.size();
        GUCEF::vector< size_t > operationSet;                   // per operation of the type its set

        for ( size_t s=0; s<sets.size(); ++s )
        {
            const D::SMlOperation::TVector& operations = sets[ s ].operations;
            setFirst[ s ] = m_operations.size();
            for ( size_t o=0; o<operations.size() && KIND_INERT == setKind[ s ]; ++o )
                if ( D::MLOPERATION_MLP == operations[ o ].type )
                    setKind[ s ] = KIND_MLP;
                else if ( D::MLOPERATION_WEIGHTEDSUM == operations[ o ].type )
                    setKind[ s ] = KIND_WEIGHTEDSUM;

            for ( size_t o=0; o<operations.size(); ++o )
            {
                const D::SMlOperation& source = operations[ o ];
                SOperation op;
                for ( size_t d=0; d<source.dependencySets.size(); ++d )
                    op.dependencies.push_back( (UInt32) ( setFirst[ source.dependencySets[ d ] ] + source.dependencyOperations[ d ] ) );

                if ( KIND_WEIGHTEDSUM == setKind[ s ] && !source.parameters.empty() )
                {
                    op.kind = KIND_WEIGHTEDSUM;
                    op.outputCount = source.parameters[ 0 ];
                    for ( size_t w=1; w<source.parameters.size(); ++w )
                    {
                        Float32 weight = 0.0f;
                        memcpy( &weight, &source.parameters[ w ], sizeof( weight ) );
                        op.weights.push_back( weight );
                    }
                    op.bufferSize = op.outputCount;
                }
                else if ( KIND_MLP == setKind[ s ] && D::MLOPERATION_MLP == source.type && !source.parameters.empty() &&
                          source.parameters[ 0 ] < c.ml.networks.size() && !c.ml.networks[ source.parameters[ 0 ] ].layers.empty() )
                {
                    const D::SMlNetwork& network = c.ml.networks[ source.parameters[ 0 ] ];
                    const size_t layerCount = network.layers.size();
                    op.kind = KIND_MLP;
                    op.network = &network;

                    // the inputs: the parameters of the Gather dependencies
                    for ( size_t d=0; d<source.dependencySets.size(); ++d )
                    {
                        const D::SMlOperation& dependency = sets[ source.dependencySets[ d ] ].operations[ source.dependencyOperations[ d ] ];
                        if ( D::MLOPERATION_GATHER == dependency.type )
                            for ( size_t p=0; p<dependency.parameters.size(); ++p )
                                op.inputControls.push_back( (UInt16) dependency.parameters[ p ] );
                    }
                    // the outputs: the parameters of the Scatter operations of later sets that depend on this one
                    for ( size_t later=s+1; later<sets.size(); ++later )
                        for ( size_t lo=0; lo<sets[ later ].operations.size(); ++lo )
                        {
                            const D::SMlOperation& scatter = sets[ later ].operations[ lo ];
                            if ( D::MLOPERATION_SCATTER != scatter.type )
                                continue;
                            for ( size_t d=0; d<scatter.dependencySets.size(); ++d )
                                if ( scatter.dependencySets[ d ] == s && scatter.dependencyOperations[ d ] == o )
                                    for ( size_t p=0; p<scatter.parameters.size(); ++p )
                                        op.outputIndices.push_back( (UInt16) scatter.parameters[ p ] );
                        }

                    const bool perLodRows = source.parameters.size() > 1 && source.parameters.size() - 1 >= layerCount * lodCount;
                    UInt32 maxSize = network.layers[ 0 ].biases.empty() ? 0 : (UInt32) ( network.layers[ 0 ].weights.size() / network.layers[ 0 ].biases.size() );
                    op.rowsPerLod.resize( layerCount * lodCount );
                    for ( size_t l=0; l<layerCount; ++l )
                    {
                        const UInt32 rows = (UInt32) network.layers[ l ].biases.size();
                        const UInt32 paddedRows = RoundUp( rows, 4 );
                        maxSize = paddedRows > maxSize ? paddedRows : maxSize;
                        for ( UInt32 lod=0; lod<lodCount; ++lod )
                        {
                            const UInt32 inUse = perLodRows ? source.parameters[ 1 + l * lodCount + lod ] : rows;
                            op.rowsPerLod[ l * lodCount + lod ] = GetComputedRowCount( inUse, paddedRows );
                        }
                    }
                    op.outputCount = (UInt32) network.layers[ layerCount - 1 ].biases.size();
                    op.outputCountsPerLod.resize( lodCount );
                    for ( UInt32 lod=0; lod<lodCount; ++lod )
                        op.outputCountsPerLod[ lod ] = (UInt16) ( ( op.outputIndices.empty() || !perLodRows ) ? op.outputCount : source.parameters[ 1 + ( layerCount - 1 ) * lodCount + lod ] );
                    op.bufferSize = maxSize * 2;
                    for ( size_t d=0; d<op.dependencies.size(); ++d )
                        op.dependencyCounts.push_back( (UInt16) m_operations[ op.dependencies[ d ] ].outputCount );

                    // the default values: 1 for an output that is the w of a quaternion ML joint
                    op.defaults.assign( op.outputCount, 0.0f );
                    if ( D::ROTATION_QUATERNION == rotationType )
                    {
                        const size_t jointAttributes = c.ml.jointInputs.size() < c.ml.jointOutputs.size() ? c.ml.jointInputs.size() : c.ml.jointOutputs.size();
                        const size_t scatterCount = op.outputIndices.size() < op.outputCount ? op.outputIndices.size() : op.outputCount;
                        for ( size_t i=0; i<scatterCount; ++i )
                            for ( size_t a=0; a<jointAttributes; ++a )
                                if ( op.outputIndices[ i ] == c.ml.jointInputs[ a ] )
                                {
                                    if ( c.ml.jointOutputs[ a ] % attributeCount == wAttribute )
                                        op.defaults[ i ] = 1.0f;
                                    break;
                                }
                    }
                }
                m_operations.push_back( op );
                operationSet.push_back( s );
            }
        }

        // a weighted sum that reads more values than an operation outputs widens the buffer of that operation, and an MLP without
        // scatter outputs zeroes the values past its outputs
        for ( size_t i=typeFirst; i<m_operations.size(); ++i )
        {
            const SOperation& sum = m_operations[ i ];
            if ( KIND_WEIGHTEDSUM != sum.kind )
                continue;
            for ( size_t d=0; d<sum.dependencies.size(); ++d )
            {
                SOperation& dependency = m_operations[ sum.dependencies[ d ] ];
                if ( sum.outputCount <= dependency.outputCount )
                    continue;
                const UInt32 widened = ( sum.outputCount + 1 ) & ~1u;
                dependency.bufferSize = widened > dependency.bufferSize ? widened : dependency.bufferSize;
                if ( KIND_MLP == dependency.kind && dependency.outputIndices.empty() && sum.outputCount - dependency.outputCount > dependency.tailZeroCount )
                    dependency.tailZeroCount = sum.outputCount - dependency.outputCount;
            }
        }

        // the sets without MLP or WeightedSum work are dropped, with the dependencies on them
        GUCEF::vector< bool > dropped( sets.size(), false );
        for ( size_t s=0; s<sets.size(); ++s )
        {
            bool empty = KIND_WEIGHTEDSUM != setKind[ s ] || sets[ s ].operations.empty();
            for ( size_t o=0; o<sets[ s ].operations.size() && empty; ++o )
                empty = KIND_MLP != m_operations[ setFirst[ s ] + o ].kind;
            dropped[ s ] = empty;
        }
        for ( size_t i=typeFirst; i<m_operations.size(); ++i )
        {
            TUInt32Vector kept;
            for ( size_t d=0; d<m_operations[ i ].dependencies.size(); ++d )
            {
                const UInt32 dependency = m_operations[ i ].dependencies[ d ];
                if ( !dropped[ operationSet[ dependency - typeFirst ] ] )
                    kept.push_back( dependency );
            }
            m_operations[ i ].dependencies = kept;
        }
        for ( size_t s=0; s<sets.size(); ++s )
        {
            if ( dropped[ s ] )
            {
                for ( size_t o=0; o<sets[ s ].operations.size(); ++o )
                    m_operations[ setFirst[ s ] + o ].kind = KIND_INERT;
                continue;
            }
            SOperationSet set;
            set.firstOperation = setFirst[ s ];
            set.operationCount = sets[ s ].operations.size();
            set.lodOperations = &sets[ s ].lodOperations;
            m_sets.push_back( set );
        }
    }

    // the buffers and the bounds the RigLogic validator checks
    size_t total = 0;
    for ( size_t i=0; i<m_operations.size(); ++i )
    {
        m_operations[ i ].bufferOffset = total;
        total += m_operations[ i ].bufferSize;
    }
    for ( size_t i=0; i<m_operations.size(); ++i )
    {
        const SOperation& op = m_operations[ i ];
        if ( KIND_WEIGHTEDSUM == op.kind && op.weights.size() < op.dependencies.size() )
            return Fail( problem, "a weighted sum operation has fewer weights than dependencies" );
        if ( KIND_MLP != op.kind )
            continue;
        const size_t half = op.bufferSize / 2;
        if ( !op.inputControls.empty() )
        {
            if ( op.inputControls.size() > half )
                return Fail( problem, "an MLP operation gathers more inputs than its buffer holds" );
        }
        else
        {
            size_t gathered = 0;
            for ( size_t d=0; d<op.dependencies.size(); ++d )
            {
                if ( d >= op.dependencyCounts.size() || op.dependencyCounts[ d ] > m_operations[ op.dependencies[ d ] ].bufferSize )
                    return Fail( problem, "an MLP operation reads more outputs of a dependency than its buffer holds" );
                gathered += op.dependencyCounts[ d ];
            }
            if ( gathered > half )
                return Fail( problem, "an MLP operation reads more dependency outputs than its buffer holds" );
        }
        if ( op.outputCount + op.tailZeroCount > op.bufferSize )
            return Fail( problem, "an MLP operation writes more outputs than its buffer holds" );
        for ( size_t l=0; l<op.outputCountsPerLod.size(); ++l )
            if ( op.outputCountsPerLod[ l ] > half )
                return Fail( problem, "an MLP operation writes more outputs than its buffer holds" );
    }
    m_buffer.assign( total, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlEvaluator::Reset( void )
{GUCEF_TRACE;
    m_buffer.assign( m_buffer.size(), 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicMlEvaluator::IsEmpty( void ) const
{GUCEF_TRACE;
    return m_sets.empty();
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlEvaluator::Evaluate( Float32* inputs, UInt32 lod, const Float32* masks ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 at = lod < m_lodCount ? lod : m_lodCount - 1;
    for ( size_t s=0; s<m_sets.size(); ++s )
    {
        const SOperationSet& set = m_sets[ s ];
        const TUInt16Vector* active = GUCEF_NULL;
        if ( !set.lodOperations->empty() )
            active = &(*set.lodOperations)[ lod < set.lodOperations->size() ? lod : set.lodOperations->size() - 1 ];
        const size_t count = GUCEF_NULL == active ? set.operationCount : active->size();
        for ( size_t k=0; k<count; ++k )
        {
            const SOperation& op = m_operations[ set.firstOperation + ( GUCEF_NULL == active ? k : (*active)[ k ] ) ];
            Float32* buffer = m_buffer.empty() ? GUCEF_NULL : &m_buffer[ op.bufferOffset ];

            if ( KIND_WEIGHTEDSUM == op.kind )
            {
                if ( op.dependencies.empty() )
                    continue;
                for ( UInt32 e=0; e<op.outputCount; ++e )
                    buffer[ e ] = 0.0f;
                for ( size_t d=0; d<op.dependencies.size(); ++d )
                {
                    const Float32* source = &m_buffer[ m_operations[ op.dependencies[ d ] ].bufferOffset ];
                    const Float32 weight = op.weights[ d ];
                    for ( UInt32 e=0; e<op.outputCount; ++e )
                        buffer[ e ] += weight * source[ e ];
                }
                continue;
            }
            if ( KIND_MLP != op.kind )
                continue;

            const UInt32 outputCount = op.outputCountsPerLod[ at ];
            const size_t scatterCount = outputCount < op.outputIndices.size() ? outputCount : op.outputIndices.size();
            const UInt32 maskIndex = op.network->maskIndex;
            const Float32 weight = D::InvalidIndex == maskIndex ? 1.0f : masks[ maskIndex ];
            if ( 0.0f == weight )
            {
                if ( op.outputIndices.empty() )
                    for ( size_t i=0; i<op.defaults.size(); ++i )
                        buffer[ i ] = op.defaults[ i ];
                else
                    for ( size_t i=0; i<scatterCount; ++i )
                        inputs[ op.outputIndices[ i ] ] = op.defaults[ i ];
                continue;
            }

            if ( !op.inputControls.empty() )
            {
                for ( size_t i=0; i<op.inputControls.size(); ++i )
                    buffer[ i ] = inputs[ op.inputControls[ i ] ];
            }
            else
            {
                size_t offset = 0;
                for ( size_t d=0; d<op.dependencies.size(); ++d )
                {
                    const Float32* source = &m_buffer[ m_operations[ op.dependencies[ d ] ].bufferOffset ];
                    for ( UInt16 i=0; i<op.dependencyCounts[ d ]; ++i )
                        buffer[ offset + i ] = source[ i ];
                    offset += op.dependencyCounts[ d ];
                }
            }

            // the layers alternate between the two halves of the buffer
            const size_t half = op.bufferSize / 2;
            Float32* in = buffer;
            Float32* out = buffer + half;
            const D::SMlLayer::TVector& layers = op.network->layers;
            for ( size_t l=0; l<layers.size(); ++l )
            {
                const D::SMlLayer& layer = layers[ l ];
                const size_t rows = layer.biases.size();
                const size_t columns = 0 == rows ? 0 : layer.weights.size() / rows;
                const UInt32 computed = op.rowsPerLod[ l * m_lodCount + at ];
                const Float32* parameters = layer.activationParameters.empty() ? GUCEF_NULL : &layer.activationParameters[ 0 ];
                for ( UInt32 r=0; r<computed; ++r )
                {
                    Float32 sum = 0.0f;
                    if ( r < rows )
                    {
                        const Float32* row = &layer.weights[ r * columns ];
                        for ( size_t col=0; col<columns; ++col )
                            sum += row[ col ] * in[ col ];
                        sum += layer.biases[ r ];
                    }
                    out[ r ] = Activate( layer.activation, sum, parameters );
                }
                Float32* swap = in;
                in = out;
                out = swap;
            }
            const Float32* result = in;

            // the mask weighs the outputs
            if ( !op.outputIndices.empty() )
            {
                for ( size_t i=0; i<scatterCount; ++i )
                    inputs[ op.outputIndices[ i ] ] = result[ i ] * weight;
            }
            else if ( 1.0f != weight )
            {
                for ( UInt32 i=0; i<outputCount; ++i )
                    buffer[ i ] = result[ i ] * weight;
            }
            else if ( result != buffer )
            {
                for ( UInt32 i=0; i<outputCount; ++i )
                    buffer[ i ] = result[ i ];
            }
            for ( UInt32 i=0; i<op.tailZeroCount; ++i )
                buffer[ outputCount + i ] = 0.0f;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
