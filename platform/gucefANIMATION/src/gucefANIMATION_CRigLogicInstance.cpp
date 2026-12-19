/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include <string.h>

#include "gucefANIMATION_CRigLogicInstance.h"
#include "gucefANIMATION_CRigLogicRotation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CRigLogicInstance::InvalidIndex;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number of entries of a list of 'total' that are in use at a LOD: the LOD count, the last one past the list, all for an empty list */
size_t
CountAtLod( const CRigLogicDefinition::TUInt16Vector& lods, size_t total, UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( lods.empty() )
        return total;
    const size_t count = lods[ lod < lods.size() ? lod : lods.size() - 1 ];
    return count < total ? count : total;
}

/*-------------------------------------------------------------------------*/

Float32
ClampUnit( Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

/** Whether a control name ends in ".w" or ".qw", the w of a quaternion that RigLogic starts at 1 */
bool
IsQuaternionW( const CORE::CString& name )
{GUCEF_TRACE;
    const UInt32 length = name.Length();
    const char* text = name.C_String();
    return ( length >= 2 && 0 == strcmp( text + length - 2, ".w" ) ) || ( length >= 3 && 0 == strcmp( text + length - 3, ".qw" ) );
}

/*-------------------------------------------------------------------------*/

void
MarkQuaternionRawControls( const CRigLogicDefinition::SContent& c, const CRigLogicDefinition::TUInt16Vector& indices, CRigLogicInstance::TFloat32Vector& initial )
{GUCEF_TRACE;
    for ( size_t i=0; i<indices.size(); ++i )
        if ( indices[ i ] < c.rawControls.size() && IsQuaternionW( c.rawControls[ indices[ i ] ] ) )
            initial[ indices[ i ] ] = 1.0f;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicInstance::CRigLogicInstance( void )
    : m_definition( GUCEF_NULL )
    , m_guiNames()
    , m_rawNames()
    , m_guiValues()
    , m_inputs()
    , m_initialInputs()
    , m_mlEvaluator()
    , m_mlJoints()
    , m_mlMasks()
    , m_rbfSolvers()
    , m_rbfInput()
    , m_rbfScratch()
    , m_rbfWeights()
    , m_psdSeed()
    , m_jointDeltas()
    , m_quaternionGroups()
    , m_quaternionValues()
    , m_rotationPairs()
    , m_jointRotations()
    , m_hasQuaternionJoints( false )
    , m_blendShapeWeights()
    , m_animatedMapWeights()
    , m_rawFromGui( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::Bind( const CRigLogicDefinition& definition )
{GUCEF_TRACE;
    CORE::CString problem;
    m_definition = GUCEF_NULL;
    if ( !definition.IsValid( problem ) )
        return false;

    const CRigLogicDefinition::SContent& c = definition.GetContent();
    m_guiNames.clear();
    m_rawNames.clear();
    for ( size_t i=0; i<c.guiControls.size(); ++i )
        m_guiNames[ c.guiControls[ i ] ] = static_cast< UInt32 >( i );
    for ( size_t i=0; i<c.rawControls.size(); ++i )
        m_rawNames[ c.rawControls[ i ] ] = static_cast< UInt32 >( i );

    m_guiValues.assign( c.guiControls.size(), 0.0f );
    m_inputs.assign( c.rawControls.size() + c.psdCount + c.solverInputCount, 0.0f );
    // the initial values of RigLogic: 1 for the w of a quaternion that ML controls or raw controls that solvers, twists and swings read hold
    m_initialInputs.assign( m_inputs.size(), 0.0f );
    for ( size_t k=0; k<c.mlControlNames.size(); ++k )
        if ( IsQuaternionW( c.mlControlNames[ k ] ) )
            m_initialInputs[ c.rawControls.size() + c.psdCount + k ] = 1.0f;
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
        MarkQuaternionRawControls( c, c.rbfSolvers[ s ].rawControlIndices, m_initialInputs );
    for ( size_t t=0; t<c.twists.size(); ++t )
        MarkQuaternionRawControls( c, c.twists[ t ].inputControls, m_initialInputs );
    for ( size_t t=0; t<c.swings.size(); ++t )
        MarkQuaternionRawControls( c, c.swings[ t ].inputControls, m_initialInputs );
    m_inputs = m_initialInputs;
    if ( !m_mlEvaluator.Setup( c, problem ) || !m_mlJoints.Setup( definition, problem ) )
        return false;
    m_mlMasks.assign( c.ml.regionNames.size(), 1.0f );
    m_psdSeed.assign( c.psdCount, 0.0f );
    for ( size_t e=0; e<c.psdRows.size(); ++e )
        m_psdSeed[ c.psdRows[ e ] ] = 1.0f;
    m_jointDeltas.assign( c.jointRows, 0.0f );
    m_blendShapeWeights.assign( c.blendShapes.size(), 0.0f );
    m_animatedMapWeights.assign( c.animatedMaps.size(), 0.0f );
    m_rawFromGui = false;

    // the RBF solvers, with scratch buffers the size of the largest one
    m_rbfSolvers.assign( c.rbfSolvers.size(), CRigLogicRbfSolver() );
    size_t maxInputs = 0, maxTargets = 0;
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
    {
        const CRigLogicDefinition::SRbfSolver& solver = c.rbfSolvers[ s ];
        CRigLogicRbfSolver::TFloat32Vector scales;
        for ( size_t p=0; p<solver.poseIndices.size(); ++p )
            scales.push_back( c.rbfPoses[ solver.poseIndices[ p ] ].scale );
        if ( !m_rbfSolvers[ s ].Setup( solver, scales, problem ) )
            return false;
        maxInputs = solver.rawControlIndices.size() > maxInputs ? solver.rawControlIndices.size() : maxInputs;
        maxTargets = solver.poseIndices.size() > maxTargets ? solver.poseIndices.size() : maxTargets;
    }
    // the joints with a quaternion rotation: per group and joint one quaternion per column, from the Euler angle rows of the DNA
    m_quaternionGroups.clear();
    m_quaternionValues.clear();
    m_rotationPairs.clear();
    m_hasQuaternionJoints = false;
    const UInt32 sequence = definition.GetRotationSequence();
    const Float32 plain[ 3 ] = { 1.0f, 1.0f, 1.0f };
    const Float32* signs = c.rotationSigns.empty() ? plain : &c.rotationSigns[ 0 ];
    for ( size_t j=0; j<c.jointRotationRepresentations.size(); ++j )
        if ( definition.IsJointRotationQuaternion( (UInt32) j ) )
            m_hasQuaternionJoints = true;
    if ( m_hasQuaternionJoints )
        for ( size_t g=0; g<c.jointGroups.size(); ++g )
        {
            const CRigLogicDefinition::SJointGroup& group = c.jointGroups[ g ];
            const size_t columns = group.inputs.size();
            SQuaternionGroup quaternionGroup;
            quaternionGroup.group = (UInt32) g;
            GUCEF::vector< UInt32 > joints;
            GUCEF::vector< size_t > rowsOfJoint;    // per joint of the group 3 rows, -1 when the row is not in the group
            for ( size_t r=0; r<group.outputs.size(); ++r )
            {
                const UInt32 joint = group.outputs[ r ] / CRigLogicDefinition::OutputsPerJoint;
                const UInt32 attribute = group.outputs[ r ] % CRigLogicDefinition::OutputsPerJoint;
                if ( attribute < 3 || attribute > 5 || !definition.IsJointRotationQuaternion( joint ) )
                    continue;
                size_t e = 0;
                while ( e < joints.size() && joints[ e ] != joint )
                    ++e;
                if ( e == joints.size() )
                {
                    joints.push_back( joint );
                    rowsOfJoint.push_back( (size_t) -1 );
                    rowsOfJoint.push_back( (size_t) -1 );
                    rowsOfJoint.push_back( (size_t) -1 );
                    SQuaternionEntry entry;
                    entry.joint = joint;
                    entry.firstRow = (UInt32) r;
                    entry.offset = 0;
                    quaternionGroup.entries.push_back( entry );
                }
                rowsOfJoint[ e * 3 + ( attribute - 3 ) ] = r;
            }
            for ( size_t e=0; e<quaternionGroup.entries.size(); ++e )
            {
                quaternionGroup.entries[ e ].offset = m_quaternionValues.size();
                m_quaternionValues.resize( m_quaternionValues.size() + columns * 4 );
                for ( size_t k=0; k<columns; ++k )
                {
                    Float32 euler[ 3 ];
                    for ( size_t a=0; a<3; ++a )
                        euler[ a ] = rowsOfJoint[ e * 3 + a ] == (size_t) -1 ? 0.0f : group.values[ rowsOfJoint[ e * 3 + a ] * columns + k ] * 0.017453292519943295f;
                    CRigLogicRotation::FromEuler( euler, sequence, signs, &m_quaternionValues[ quaternionGroup.entries[ e ].offset + k * 4 ] );
                }
            }
            if ( !quaternionGroup.entries.empty() )
                m_quaternionGroups.push_back( quaternionGroup );
        }
    m_jointRotations.assign( (size_t) definition.GetJointCount() * 4, 0.0f );
    for ( size_t j=0; j<m_jointRotations.size(); j+=4 )
        m_jointRotations[ j + 3 ] = 1.0f;
    // twist and swing setups that read the same controls are evaluated together, the swing first
    for ( size_t s=0; s<c.swings.size(); ++s )
    {
        SRotationPair pair;
        pair.swing = &c.swings[ s ];
        pair.twist = GUCEF_NULL;
        m_rotationPairs.push_back( pair );
    }
    for ( size_t t=0; t<c.twists.size(); ++t )
    {
        size_t p = 0;
        while ( p < m_rotationPairs.size() && ( GUCEF_NULL == m_rotationPairs[ p ].swing || m_rotationPairs[ p ].swing->inputControls != c.twists[ t ].inputControls ) )
            ++p;
        if ( p < m_rotationPairs.size() )
            m_rotationPairs[ p ].twist = &c.twists[ t ];
        else
        {
            SRotationPair pair;
            pair.swing = GUCEF_NULL;
            pair.twist = &c.twists[ t ];
            m_rotationPairs.push_back( pair );
        }
    }

    m_rbfInput.assign( maxInputs, 0.0f );
    m_rbfScratch.assign( maxTargets, 0.0f );
    m_rbfWeights.assign( maxTargets, 0.0f );
    m_definition = &definition;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::Reset( void )
{GUCEF_TRACE;
    m_guiValues.assign( m_guiValues.size(), 0.0f );
    m_inputs = m_initialInputs;
    m_mlEvaluator.Reset();
    m_jointDeltas.assign( m_jointDeltas.size(), 0.0f );
    m_blendShapeWeights.assign( m_blendShapeWeights.size(), 0.0f );
    m_animatedMapWeights.assign( m_animatedMapWeights.size(), 0.0f );
    m_rawFromGui = false;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetMlRegionMask( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_mlMasks.size() )
        return false;
    m_mlMasks[ index ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetMlRegionCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_mlMasks.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::FindGuiControl( const CORE::CString& name ) const
{GUCEF_TRACE;
    TNameMap::const_iterator i = m_guiNames.find( name );
    return i == m_guiNames.end() ? InvalidIndex : i->second;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::FindRawControl( const CORE::CString& name ) const
{GUCEF_TRACE;
    TNameMap::const_iterator i = m_rawNames.find( name );
    return i == m_rawNames.end() ? InvalidIndex : i->second;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetGuiControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= m_guiValues.size() )
        return false;
    m_guiValues[ index ] = value;
    m_rawFromGui = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetRawControl( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition || index >= m_definition->GetContent().rawControls.size() )
        return false;
    m_inputs[ index ] = value;
    m_rawFromGui = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetSolverInput( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition || index >= m_definition->GetContent().solverInputCount )
        return false;
    m_inputs[ m_definition->GetContent().rawControls.size() + m_psdSeed.size() + index ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetGuiControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;
    const UInt32 index = FindGuiControl( name );
    return InvalidIndex != index && SetGuiControl( index, value );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicInstance::SetRawControl( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;
    const UInt32 index = FindRawControl( name );
    return InvalidIndex != index && SetRawControl( index, value );
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::MapGuiToRaw( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition )
        return;
    const CRigLogicDefinition::SContent& c = m_definition->GetContent();
    const size_t rawCount = c.rawControls.size();
    for ( size_t r=0; r<rawCount; ++r )
        m_inputs[ r ] = 0.0f;

    const CRigLogicDefinition::SConditionalTable& table = c.guiToRaw;
    for ( size_t i=0; i<table.inputs.size(); ++i )
    {
        if ( table.inputs[ i ] >= m_guiValues.size() || table.outputs[ i ] >= rawCount )
            continue;
        const Float32 value = m_guiValues[ table.inputs[ i ] ];
        if ( value >= table.from[ i ] && value <= table.to[ i ] )
            m_inputs[ table.outputs[ i ] ] += value * table.slope[ i ] + table.cut[ i ];
    }

    if ( c.clampRawControls )
        for ( size_t r=0; r<rawCount; ++r )
            m_inputs[ r ] = ClampUnit( m_inputs[ r ] );
}

/*-------------------------------------------------------------------------*/

void
CRigLogicInstance::Evaluate( UInt32 lod ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_definition )
        return;
    const CRigLogicDefinition::SContent& c = m_definition->GetContent();
    if ( m_rawFromGui )
        MapGuiToRaw();

    const size_t rawCount = c.rawControls.size();

    // the machine learned behaviour first: its operations read and write the inputs
    if ( !m_mlEvaluator.IsEmpty() && !m_inputs.empty() )
        m_mlEvaluator.Evaluate( &m_inputs[ 0 ], lod, m_mlMasks.empty() ? GUCEF_NULL : &m_mlMasks[ 0 ] );

    // RBF solvers: the weights of the poses of the solvers of the LOD, added to the solver inputs the poses name
    if ( !c.rbfSolvers.empty() )
    {
        const CRigLogicDefinition::TUInt16Vector* lodList = c.rbfLodSolvers.empty() ? GUCEF_NULL : &c.rbfLodSolvers[ lod < c.rbfLodSolvers.size() ? lod : c.rbfLodSolvers.size() - 1 ];
        const size_t solverCount = GUCEF_NULL == lodList ? c.rbfSolvers.size() : lodList->size();
        for ( size_t l=0; l<solverCount; ++l )
        {
            const size_t index = GUCEF_NULL == lodList ? l : (*lodList)[ l ];
            const CRigLogicDefinition::SRbfSolver& solver = c.rbfSolvers[ index ];
            for ( size_t p=0; p<solver.poseIndices.size(); ++p )
            {
                const CRigLogicDefinition::TUInt16Vector& outputs = c.rbfPoses[ solver.poseIndices[ p ] ].outputControlIndices;
                for ( size_t o=0; o<outputs.size(); ++o )
                    m_inputs[ outputs[ o ] ] = 0.0f;
            }
            for ( size_t i=0; i<solver.rawControlIndices.size(); ++i )
                m_rbfInput[ i ] = m_inputs[ solver.rawControlIndices[ i ] ];
            m_rbfSolvers[ index ].Solve( &m_rbfInput[ 0 ], &m_rbfScratch[ 0 ], &m_rbfWeights[ 0 ] );
            for ( size_t p=0; p<solver.poseIndices.size(); ++p )
            {
                const CRigLogicDefinition::SRbfPose& pose = c.rbfPoses[ solver.poseIndices[ p ] ];
                Float32 inputWeight = 1.0f;
                for ( size_t i=0; i<pose.inputControlIndices.size(); ++i )
                    inputWeight *= m_inputs[ pose.inputControlIndices[ i ] ];
                for ( size_t o=0; o<pose.outputControlIndices.size(); ++o )
                    m_inputs[ pose.outputControlIndices[ o ] ] += pose.outputControlWeights[ o ] * m_rbfWeights[ p ] * inputWeight;
            }
        }
    }

    // PSD values: per PSD row the product of raw control times factor over its entries
    for ( size_t k=0; k<c.psdCount; ++k )
        m_inputs[ rawCount + k ] = m_psdSeed[ k ];
    const size_t inputCount = m_inputs.size();
    for ( size_t e=0; e<c.psdRows.size(); ++e )
    {
        const size_t row = rawCount + c.psdRows[ e ];
        const size_t column = c.psdColumns[ e ];    // a raw control, or a solver input that the solvers above have written
        if ( row < inputCount && column < inputCount && ( column < rawCount || column >= rawCount + c.psdCount ) )
            m_inputs[ row ] *= m_inputs[ column ] * c.psdValues[ e ];
    }

    // joints: the rows in use of every group
    for ( size_t o=0; o<m_jointDeltas.size(); ++o )
        m_jointDeltas[ o ] = 0.0f;
    for ( size_t g=0; g<c.jointGroups.size(); ++g )
    {
        const CRigLogicDefinition::SJointGroup& group = c.jointGroups[ g ];
        const size_t columns = group.inputs.size();
        const size_t rows = CountAtLod( group.lods, group.outputs.size(), lod );
        for ( size_t r=0; r<rows; ++r )
        {
            const Float32* row = columns > 0 ? &group.values[ r * columns ] : GUCEF_NULL;
            Float32 sum = 0.0f;
            for ( size_t k=0; k<columns; ++k )
                if ( group.inputs[ k ] < inputCount )
                    sum += row[ k ] * m_inputs[ group.inputs[ k ] ];
            if ( group.outputs[ r ] < m_jointDeltas.size() )
            {
                const UInt32 attribute = group.outputs[ r ] % CRigLogicDefinition::OutputsPerJoint;
                if ( m_hasQuaternionJoints && attribute >= 3 && attribute < 6 && m_definition->IsJointRotationQuaternion( group.outputs[ r ] / CRigLogicDefinition::OutputsPerJoint ) )
                    continue;   // the rotation of a quaternion joint is made below
                m_jointDeltas[ group.outputs[ r ] ] += sum;
            }
        }
    }

    // joints with a quaternion rotation: per joint the product of the rotations of its columns blended with the identity by the input value
    if ( m_hasQuaternionJoints )
    {
        for ( size_t j=0; j<m_jointRotations.size(); j+=4 )
        {
            m_jointRotations[ j ] = m_jointRotations[ j + 1 ] = m_jointRotations[ j + 2 ] = 0.0f;
            m_jointRotations[ j + 3 ] = 1.0f;
        }
        for ( size_t q=0; q<m_quaternionGroups.size(); ++q )
        {
            const SQuaternionGroup& quaternionGroup = m_quaternionGroups[ q ];
            const CRigLogicDefinition::SJointGroup& group = c.jointGroups[ quaternionGroup.group ];
            const size_t columns = group.inputs.size();
            const size_t rows = CountAtLod( group.lods, group.outputs.size(), lod );
            for ( size_t e=0; e<quaternionGroup.entries.size(); ++e )
            {
                const SQuaternionEntry& entry = quaternionGroup.entries[ e ];
                if ( entry.firstRow >= rows )
                    continue;
                Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
                for ( size_t k=0; k<columns; ++k )
                {
                    Float32 blended[ 4 ];
                    CRigLogicRotation::BlendWithIdentity( &m_quaternionValues[ entry.offset + k * 4 ], group.inputs[ k ] < inputCount ? m_inputs[ group.inputs[ k ] ] : 0.0f, blended );
                    CRigLogicRotation::Multiply( blended, rotation, rotation );
                }
                for ( int i=0; i<4; ++i )
                    m_jointRotations[ entry.joint * 4 + i ] = rotation[ i ];
            }
        }

        // twist and swing: the twist component of the input rotation, the swing is what remains; each output joint gets a blend of it with the identity
        static const Float32 identity[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        for ( size_t p=0; p<m_rotationPairs.size(); ++p )
        {
            const CRigLogicDefinition::SRotationSetup* twist = m_rotationPairs[ p ].twist;
            const CRigLogicDefinition::SRotationSetup* swing = m_rotationPairs[ p ].swing;
            Float32 inverseTwist[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            if ( GUCEF_NULL != swing )
            {
                const Float32 input[ 4 ] = { m_inputs[ swing->inputControls[ 0 ] ], m_inputs[ swing->inputControls[ 1 ] ], m_inputs[ swing->inputControls[ 2 ] ], m_inputs[ swing->inputControls[ 3 ] ] };
                Float32 separated[ 4 ], swingRotation[ 4 ];
                CRigLogicRotation::SeparateTwist( input, swing->twistAxis, separated );
                CRigLogicRotation::Inverse( separated, inverseTwist );
                CRigLogicRotation::Multiply( input, inverseTwist, swingRotation );
                CRigLogicRotation::Inverse( swingRotation, swingRotation );
                for ( size_t o=0; o<swing->outputJoints.size(); ++o )
                {
                    Float32 fraction[ 4 ];
                    CRigLogicRotation::Slerp( swingRotation, identity, swing->blendWeights[ o ], fraction );
                    CRigLogicRotation::Multiply( inverseTwist, fraction, &m_jointRotations[ (size_t) swing->outputJoints[ o ] * 4 ] );
                }
            }
            else if ( GUCEF_NULL != twist )
            {
                const Float32 input[ 4 ] = { m_inputs[ twist->inputControls[ 0 ] ], m_inputs[ twist->inputControls[ 1 ] ], m_inputs[ twist->inputControls[ 2 ] ], m_inputs[ twist->inputControls[ 3 ] ] };
                CRigLogicRotation::SeparateTwist( input, twist->twistAxis, inverseTwist );
            }
            if ( GUCEF_NULL != twist )
                for ( size_t o=0; o<twist->outputJoints.size(); ++o )
                    CRigLogicRotation::Slerp( inverseTwist, identity, twist->blendWeights[ o ], &m_jointRotations[ (size_t) twist->outputJoints[ o ] * 4 ] );
        }
    }

    // the ML joints after the joint groups, twists and swings, in the axes of the DNA
    if ( !m_mlJoints.IsEmpty() && !m_jointDeltas.empty() && !m_jointRotations.empty() )
        m_mlJoints.Evaluate( &m_inputs[ 0 ], &m_jointDeltas[ 0 ], &m_jointRotations[ 0 ], lod );

    if ( m_hasQuaternionJoints )
    {
        // the axes of the DNA to those of the scene
        if ( c.quaternionSpace.size() == 9 )
            for ( size_t j=0; j<m_jointRotations.size(); j+=4 )
            {
                if ( !m_definition->IsJointRotationQuaternion( (UInt32) ( j / 4 ) ) )
                    continue;
                const Float32 x = m_jointRotations[ j ], y = m_jointRotations[ j + 1 ], z = m_jointRotations[ j + 2 ];
                for ( UInt32 r=0; r<3; ++r )
                    m_jointRotations[ j + r ] = c.quaternionSpaceDeterminant * ( c.quaternionSpace[ r ] * x + c.quaternionSpace[ 3 + r ] * y + c.quaternionSpace[ 6 + r ] * z );
            }
    }

    // blend shapes: the control value of the entry
    for ( size_t b=0; b<m_blendShapeWeights.size(); ++b )
        m_blendShapeWeights[ b ] = 0.0f;
    const size_t shapeEntries = CountAtLod( c.blendShapeLods, c.blendShapeInputs.size(), lod );
    for ( size_t e=0; e<shapeEntries; ++e )
        if ( c.blendShapeInputs[ e ] < inputCount && c.blendShapeOutputs[ e ] < m_blendShapeWeights.size() )
            m_blendShapeWeights[ c.blendShapeOutputs[ e ] ] = m_inputs[ c.blendShapeInputs[ e ] ];

    // animated maps: the conditional table over the inputs, limited to [ 0, 1 ]
    for ( size_t a=0; a<m_animatedMapWeights.size(); ++a )
        m_animatedMapWeights[ a ] = 0.0f;
    const CRigLogicDefinition::SConditionalTable& maps = c.rawToAnimatedMaps;
    const size_t mapEntries = CountAtLod( c.animatedMapLods, maps.inputs.size(), lod );
    for ( size_t e=0; e<mapEntries; ++e )
    {
        if ( maps.inputs[ e ] >= inputCount || maps.outputs[ e ] >= m_animatedMapWeights.size() )
            continue;
        const Float32 value = m_inputs[ maps.inputs[ e ] ];
        if ( value >= maps.from[ e ] && value <= maps.to[ e ] )
            m_animatedMapWeights[ maps.outputs[ e ] ] += value * maps.slope[ e ] + maps.cut[ e ];
    }
    for ( size_t a=0; a<m_animatedMapWeights.size(); ++a )
        m_animatedMapWeights[ a ] = ClampUnit( m_animatedMapWeights[ a ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetGuiControlCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_guiValues.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetRawControlCount( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL == m_definition ? 0 : static_cast< UInt32 >( m_definition->GetContent().rawControls.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetPsdCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_psdSeed.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetSolverInputCount( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL == m_definition ? 0 : m_definition->GetContent().solverInputCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetJointCount( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL == m_definition ? 0 : m_definition->GetJointCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetBlendShapeCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_blendShapeWeights.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicInstance::GetAnimatedMapCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_animatedMapWeights.size() );
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetInputs( void ) const
{GUCEF_TRACE;
    return m_inputs.empty() ? GUCEF_NULL : &m_inputs[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetJointDeltas( void ) const
{GUCEF_TRACE;
    return m_jointDeltas.empty() ? GUCEF_NULL : &m_jointDeltas[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetJointRotationDeltas( void ) const
{GUCEF_TRACE;
    return m_jointRotations.empty() ? GUCEF_NULL : &m_jointRotations[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetBlendShapeWeights( void ) const
{GUCEF_TRACE;
    return m_blendShapeWeights.empty() ? GUCEF_NULL : &m_blendShapeWeights[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CRigLogicInstance::GetAnimatedMapWeights( void ) const
{GUCEF_TRACE;
    return m_animatedMapWeights.empty() ? GUCEF_NULL : &m_animatedMapWeights[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CRigLogicDefinition*
CRigLogicInstance::GetDefinition( void ) const
{GUCEF_TRACE;
    return m_definition;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
