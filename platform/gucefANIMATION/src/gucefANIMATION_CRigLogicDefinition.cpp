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

#ifndef GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H
#include "gucefANIMATION_CRigLogicRbfSolver.h"
#define GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICRBFSOLVER_H ? */

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_CDATANODEARRAYS_H
#include "gucefANIMATION_CDataNodeArrays.h"
#define GUCEF_ANIMATION_CDATANODEARRAYS_H
#endif /* GUCEF_ANIMATION_CDATANODEARRAYS_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#include "gucefANIMATION_CRigLogicRotation.h"
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H
#include "gucefANIMATION_CRigLogicMlEvaluator.h"
#define GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H
#endif /* GUCEF_ANIMATION_CRIGLOGICMLEVALUATOR_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H
#include "gucefANIMATION_CRigLogicMlJoints.h"
#define GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H
#endif /* GUCEF_ANIMATION_CRIGLOGICMLJOINTS_H ? */

#include "gucefANIMATION_CRigLogicDefinition.h"
#include "gucefANIMATION_CRigLogicRbfSolver.h"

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

const char* const CRigLogicDefinition::FileExtension = "guprig";
const UInt32 CRigLogicDefinition::OutputsPerJoint;
const UInt32 CRigLogicDefinition::InvalidIndex;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CRigLogicDefinition::SConditionalTable TTable;

/*-------------------------------------------------------------------------*/

/** Whether every value of the list is below the limit */
bool
AllBelow( const CRigLogicDefinition::TUInt16Vector& values, size_t limit )
{GUCEF_TRACE;
    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] >= limit )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const char* why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The format name and version of the data node form */
const char* const FormatName = "riglogic";
const UInt32 FormatVersion = 1;

/*-------------------------------------------------------------------------*/

void
PutTable( CORE::CDataNode& parent, const char* name, const TTable& table )
{GUCEF_TRACE;
    CORE::CDataNode* node = parent.AddChild( name, GUCEF_DATATYPE_OBJECT );
    CDataNodeArrays::PutUInt16s( *node, "inputs", table.inputs );
    CDataNodeArrays::PutUInt16s( *node, "outputs", table.outputs );
    CDataNodeArrays::PutFloats( *node, "from", table.from );
    CDataNodeArrays::PutFloats( *node, "to", table.to );
    CDataNodeArrays::PutFloats( *node, "slope", table.slope );
    CDataNodeArrays::PutFloats( *node, "cut", table.cut );
}

/*-------------------------------------------------------------------------*/

bool
GetTable( const CORE::CDataNode& parent, const char* name, TTable& table, CORE::CString& problem )
{GUCEF_TRACE;
    table = TTable();
    const CORE::CDataNode* node = parent.FindChild( name );
    if ( GUCEF_NULL == node )
        return true;                                                    // an absent table is an empty one
    return CDataNodeArrays::GetUInt16s( *node, "inputs", table.inputs, problem ) && CDataNodeArrays::GetUInt16s( *node, "outputs", table.outputs, problem ) &&
           CDataNodeArrays::GetFloats( *node, "from", table.from, problem ) && CDataNodeArrays::GetFloats( *node, "to", table.to, problem ) &&
           CDataNodeArrays::GetFloats( *node, "slope", table.slope, problem ) && CDataNodeArrays::GetFloats( *node, "cut", table.cut, problem );
}

/*-------------------------------------------------------------------------*/

void
PutSetups( CORE::CDataNode& parent, const char* name, const CRigLogicDefinition::SRotationSetup::TVector& setups )
{GUCEF_TRACE;
    CORE::CDataNode* list = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<setups.size(); ++s )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "twistAxis", (UInt32) setups[ s ].twistAxis );
        CDataNodeArrays::PutFloats( *node, "blendWeights", setups[ s ].blendWeights );
        CDataNodeArrays::PutUInt16s( *node, "outputJoints", setups[ s ].outputJoints );
        CDataNodeArrays::PutUInt16s( *node, "inputControls", setups[ s ].inputControls );
    }
}

/*-------------------------------------------------------------------------*/

bool
GetSetups( const CORE::CDataNode& parent, const char* name, CRigLogicDefinition::SRotationSetup::TVector& setups, CORE::CString& problem )
{GUCEF_TRACE;
    setups.clear();
    const CORE::CDataNode* list = parent.FindChild( name );
    if ( GUCEF_NULL == list )
        return true;
    for ( const CORE::CDataNode* node = list->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
    {
        CRigLogicDefinition::SRotationSetup setup;
        const UInt32 axis = node->GetAttributeValueOrChildValueByName( "twistAxis" ).AsUInt32( 0 );
        if ( axis > 0xFFFF )
        {
            problem = "twistAxis of a twist or swing is not a 16 bit value";
            return false;
        }
        setup.twistAxis = (UInt16) axis;
        if ( !CDataNodeArrays::GetFloats( *node, "blendWeights", setup.blendWeights, problem ) || !CDataNodeArrays::GetUInt16s( *node, "outputJoints", setup.outputJoints, problem ) ||
             !CDataNodeArrays::GetUInt16s( *node, "inputControls", setup.inputControls, problem ) )
            return false;
        setups.push_back( setup );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
PutLodLists( CORE::CDataNode& parent, const char* name, const GUCEF::vector< CRigLogicDefinition::TUInt16Vector >& lists )
{GUCEF_TRACE;
    // an array entry per LOD, an empty text for a LOD without entries: the entry count is the LOD count of the list
    CORE::CDataNode* node = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<lists.size(); ++l )
        node->AddValueAsChild( CDataNodeArrays::EncodeUInt16s( lists[ l ] ) );
}

/*-------------------------------------------------------------------------*/

bool
GetLodLists( const CORE::CDataNode& parent, const char* name, GUCEF::vector< CRigLogicDefinition::TUInt16Vector >& lists, CORE::CString& problem )
{GUCEF_TRACE;
    lists.clear();
    const CORE::CDataNode* node = parent.FindChild( name );
    if ( GUCEF_NULL == node )
        return true;
    for ( const CORE::CDataNode* entry = node->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CRigLogicDefinition::TUInt16Vector list;
        if ( !CDataNodeArrays::DecodeUInt16s( entry->GetValue().AsString(), list ) )
        {
            problem = CORE::CString( "an entry of \"" ) + name + "\" is not base64 of little-endian UInt16 values";
            return false;
        }
        lists.push_back( list );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the attribute 'name' as a 16 bit value */
bool
GetUInt16Attribute( const CORE::CDataNode& node, const char* name, UInt16& value, CORE::CString& problem )
{GUCEF_TRACE;
    const UInt32 read = node.GetAttributeValueOrChildValueByName( name ).AsUInt32( value );
    if ( read > 0xFFFF )
    {
        problem = CORE::CString( "the attribute \"" ) + name + "\" is not a 16 bit value";
        return false;
    }
    value = (UInt16) read;
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicDefinition::SConditionalTable::SConditionalTable( void )
    : inputs()
    , outputs()
    , from()
    , to()
    , slope()
    , cut()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::SConditionalTable::HasConsistentSizes( void ) const
{GUCEF_TRACE;
    return outputs.size() == inputs.size() && from.size() == inputs.size() && to.size() == inputs.size() &&
           slope.size() == inputs.size() && cut.size() == inputs.size();
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SJointGroup::SJointGroup( void )
    : lods()
    , inputs()
    , outputs()
    , values()
    , joints()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SRbfSolver::SRbfSolver( void )
    : name()
    , rawControlIndices()
    , poseIndices()
    , targetValues()
    , radius( 1.0f )
    , automaticRadius( false )
    , weightThreshold( 0.0f )
    , solverType( RBFSOLVER_ADDITIVE )
    , distanceMethod( RBFDISTANCE_EUCLIDEAN )
    , normalizeMethod( RBFNORMALIZE_ONLYABOVEONE )
    , functionType( RBFFUNCTION_GAUSSIAN )
    , twistAxis( RBFTWISTAXIS_X )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SRbfPose::SRbfPose( void )
    : scale( 1.0f )
    , inputControlIndices()
    , outputControlIndices()
    , outputControlWeights()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SRotationSetup::SRotationSetup( void )
    : twistAxis( 0 )
    , blendWeights()
    , outputJoints()
    , inputControls()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlLayer::SMlLayer( void )
    : weights()
    , biases()
    , activation( MLACTIVATION_LINEAR )
    , activationParameters()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlNetwork::SMlNetwork( void )
    : layers()
    , maskIndex( InvalidIndex )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlOperation::SMlOperation( void )
    : type( MLOPERATION_UNSPECIFIED )
    , parameters()
    , dependencySets()
    , dependencyOperations()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlOperationSet::SMlOperationSet( void )
    : operations()
    , lodOperations()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlType::SMlType( void )
    : sets()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SMlBehavior::SMlBehavior( void )
    : regionNames()
    , networks()
    , types()
    , jointInputs()
    , jointOutputs()
    , jointParameterKeys()
    , jointParameterValues()
    , coordinateSystem()
    , lodJoints()
    , rotationsInRadians( false )
    , outputSpace()
    , outputTranslationScale( 1.0f )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::SMlBehavior::IsEmpty( void ) const
{GUCEF_TRACE;
    return regionNames.empty() && networks.empty() && types.empty() && jointInputs.empty() && jointOutputs.empty() && jointParameterKeys.empty() && jointParameterValues.empty() && coordinateSystem.empty() && lodJoints.empty() && outputSpace.empty();
}

/*-------------------------------------------------------------------------*/

size_t
CRigLogicDefinition::SMlBehavior::GetLargestArray( void ) const
{GUCEF_TRACE;
    size_t largest = 0;
    for ( size_t n=0; n<networks.size(); ++n )
        for ( size_t l=0; l<networks[ n ].layers.size(); ++l )
            largest = largest < networks[ n ].layers[ l ].weights.size() ? networks[ n ].layers[ l ].weights.size() : largest;
    for ( size_t t=0; t<types.size(); ++t )
        for ( size_t s=0; s<types[ t ].sets.size(); ++s )
            for ( size_t o=0; o<types[ t ].sets[ s ].operations.size(); ++o )
                largest = largest < types[ t ].sets[ s ].operations[ o ].parameters.size() ? types[ t ].sets[ s ].operations[ o ].parameters.size() : largest;
    return largest;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicDefinition::SMlBehavior::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    const SMlBehavior& c = *this;
    node.DelChild( "mlRegionNames" );
    node.DelChild( "mlNetworks" );
    node.DelChild( "mlTypes" );
    node.DelChild( "mlLodJoints" );
    CDataNodeArrays::PutStrings( node, "mlRegionNames", c.regionNames );
    CORE::CDataNode* networks = node.AddChild( "mlNetworks", GUCEF_DATATYPE_ARRAY );
    for ( size_t n=0; n<c.networks.size(); ++n )
    {
        const CRigLogicDefinition::SMlNetwork& network = c.networks[ n ];
        CORE::CDataNode* networkNode = networks->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        networkNode->SetAttribute( "maskIndex", network.maskIndex );
        CORE::CDataNode* layers = networkNode->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
        for ( size_t l=0; l<network.layers.size(); ++l )
        {
            const CRigLogicDefinition::SMlLayer& layer = network.layers[ l ];
            CORE::CDataNode* layerNode = layers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            layerNode->SetAttribute( "activation", (UInt32) layer.activation );
            CDataNodeArrays::PutFloats( *layerNode, "weights", layer.weights );
            CDataNodeArrays::PutFloats( *layerNode, "biases", layer.biases );
            CDataNodeArrays::PutFloats( *layerNode, "activationParameters", layer.activationParameters );
        }
    }
    CORE::CDataNode* types = node.AddChild( "mlTypes", GUCEF_DATATYPE_ARRAY );
    for ( size_t t=0; t<c.types.size(); ++t )
    {
        CORE::CDataNode* typeNode = types->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* sets = typeNode->AddChild( "sets", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<c.types[ t ].sets.size(); ++s )
        {
            const CRigLogicDefinition::SMlOperationSet& set = c.types[ t ].sets[ s ];
            CORE::CDataNode* setNode = sets->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* operations = setNode->AddChild( "operations", GUCEF_DATATYPE_ARRAY );
            for ( size_t o=0; o<set.operations.size(); ++o )
            {
                const CRigLogicDefinition::SMlOperation& operation = set.operations[ o ];
                CORE::CDataNode* operationNode = operations->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                operationNode->SetAttribute( "type", (UInt32) operation.type );
                CDataNodeArrays::PutUInt32s( *operationNode, "parameters", operation.parameters );
                CDataNodeArrays::PutUInt16s( *operationNode, "dependencySets", operation.dependencySets );
                CDataNodeArrays::PutUInt16s( *operationNode, "dependencyOperations", operation.dependencyOperations );
            }
            PutLodLists( *setNode, "lodOperations", set.lodOperations );
        }
    }
    CDataNodeArrays::PutUInt16s( node, "mlJointInputs", c.jointInputs );
    CDataNodeArrays::PutUInt16s( node, "mlJointOutputs", c.jointOutputs );
    CDataNodeArrays::PutUInt16s( node, "mlJointParameterKeys", c.jointParameterKeys );
    CDataNodeArrays::PutUInt16s( node, "mlJointParameterValues", c.jointParameterValues );
    CDataNodeArrays::PutUInt16s( node, "mlCoordinateSystem", c.coordinateSystem );
    PutLodLists( node, "mlLodJoints", c.lodJoints );
    node.SetAttribute( "mlRotationsInRadians", (UInt32) ( c.rotationsInRadians ? 1 : 0 ) );
    CDataNodeArrays::PutFloats( node, "mlOutputSpace", c.outputSpace );
    CDataNodeArrays::PutFloat( node, "mlOutputTranslationScale", c.outputTranslationScale );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::SMlBehavior::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;
    SMlBehavior c;
    CDataNodeArrays::GetStrings( node, "mlRegionNames", c.regionNames );
    const CORE::CDataNode* networks = node.FindChild( "mlNetworks" );
    if ( GUCEF_NULL != networks )
        for ( const CORE::CDataNode* networkNode = networks->GetFirstChild(); GUCEF_NULL != networkNode; networkNode = networkNode->GetNext() )
        {
            CRigLogicDefinition::SMlNetwork network;
            network.maskIndex = networkNode->GetAttributeValueOrChildValueByName( "maskIndex" ).AsUInt32( CRigLogicDefinition::InvalidIndex );
            const CORE::CDataNode* layers = networkNode->FindChild( "layers" );
            if ( GUCEF_NULL != layers )
                for ( const CORE::CDataNode* layerNode = layers->GetFirstChild(); GUCEF_NULL != layerNode; layerNode = layerNode->GetNext() )
                {
                    CRigLogicDefinition::SMlLayer layer;
                    if ( !GetUInt16Attribute( *layerNode, "activation", layer.activation, problem ) || !CDataNodeArrays::GetFloats( *layerNode, "weights", layer.weights, problem ) ||
                         !CDataNodeArrays::GetFloats( *layerNode, "biases", layer.biases, problem ) || !CDataNodeArrays::GetFloats( *layerNode, "activationParameters", layer.activationParameters, problem ) )
                        return false;
                    network.layers.push_back( layer );
                }
            c.networks.push_back( network );
        }
    const CORE::CDataNode* types = node.FindChild( "mlTypes" );
    if ( GUCEF_NULL != types )
        for ( const CORE::CDataNode* typeNode = types->GetFirstChild(); GUCEF_NULL != typeNode; typeNode = typeNode->GetNext() )
        {
            CRigLogicDefinition::SMlType type;
            const CORE::CDataNode* sets = typeNode->FindChild( "sets" );
            if ( GUCEF_NULL != sets )
                for ( const CORE::CDataNode* setNode = sets->GetFirstChild(); GUCEF_NULL != setNode; setNode = setNode->GetNext() )
                {
                    CRigLogicDefinition::SMlOperationSet set;
                    const CORE::CDataNode* operations = setNode->FindChild( "operations" );
                    if ( GUCEF_NULL != operations )
                        for ( const CORE::CDataNode* operationNode = operations->GetFirstChild(); GUCEF_NULL != operationNode; operationNode = operationNode->GetNext() )
                        {
                            CRigLogicDefinition::SMlOperation operation;
                            if ( !GetUInt16Attribute( *operationNode, "type", operation.type, problem ) || !CDataNodeArrays::GetUInt32s( *operationNode, "parameters", operation.parameters, problem ) ||
                                 !CDataNodeArrays::GetUInt16s( *operationNode, "dependencySets", operation.dependencySets, problem ) ||
                                 !CDataNodeArrays::GetUInt16s( *operationNode, "dependencyOperations", operation.dependencyOperations, problem ) )
                                return false;
                            set.operations.push_back( operation );
                        }
                    if ( !GetLodLists( *setNode, "lodOperations", set.lodOperations, problem ) )
                        return false;
                    type.sets.push_back( set );
                }
            c.types.push_back( type );
        }
    if ( !CDataNodeArrays::GetUInt16s( node, "mlJointInputs", c.jointInputs, problem ) || !CDataNodeArrays::GetUInt16s( node, "mlJointOutputs", c.jointOutputs, problem ) ||
         !CDataNodeArrays::GetUInt16s( node, "mlJointParameterKeys", c.jointParameterKeys, problem ) || !CDataNodeArrays::GetUInt16s( node, "mlJointParameterValues", c.jointParameterValues, problem ) ||
         !CDataNodeArrays::GetUInt16s( node, "mlCoordinateSystem", c.coordinateSystem, problem ) || !GetLodLists( node, "mlLodJoints", c.lodJoints, problem ) ||
         !CDataNodeArrays::GetFloats( node, "mlOutputSpace", c.outputSpace, problem ) || !CDataNodeArrays::GetFloat( node, "mlOutputTranslationScale", c.outputTranslationScale, problem ) )
        return false;
    c.rotationsInRadians = 0 != node.GetAttributeValueOrChildValueByName( "mlRotationsInRadians" ).AsUInt32( 0 );
    *this = c;
    return true;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::SContent::SContent( void )
    : name()
    , lodCount( 1 )
    , clampRawControls( true )
    , guiControls()
    , rawControls()
    , blendShapes()
    , animatedMaps()
    , jointNames()
    , jointRotationRepresentations()
    , rotationSigns()
    , quaternionSpace()
    , quaternionSpaceDeterminant( 1.0f )
    , neutralTranslations()
    , neutralRotations()
    , neutralRotationsAreQuaternions( false )
    , rotationOrder( "XYZ" )
    , guiToRaw()
    , rawToAnimatedMaps()
    , animatedMapLods()
    , psdCount( 0 )
    , psdRows()
    , psdColumns()
    , psdValues()
    , jointRows( 0 )
    , solverInputCount( 0 )
    , jointColumns( 0 )
    , jointGroups()
    , blendShapeLods()
    , blendShapeInputs()
    , blendShapeOutputs()
    , rbfSolvers()
    , rbfPoses()
    , rbfLodSolvers()
    , twists()
    , swings()
    , mlControlNames()
    , ml()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigLogicDefinition::CRigLogicDefinition( void )
    : m_content()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CRigLogicDefinition::SContent&
CRigLogicDefinition::GetContent( void ) const
{GUCEF_TRACE;
    return m_content;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicDefinition::SetContent( const SContent& content )
{GUCEF_TRACE;
    m_content = content;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicDefinition::GetJointCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_content.jointNames.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigLogicDefinition::GetRotationSequence( void ) const
{GUCEF_TRACE;

    UInt32 sequence = 0;
    return CRigLogicRotation::SequenceFromName( m_content.rotationOrder.C_String(), sequence ) ? sequence : 0;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::IsJointRotationQuaternion( UInt32 j ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return j < m_content.jointRotationRepresentations.size() && ROTATION_QUATERNION == m_content.jointRotationRepresentations[ j ];
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;
    const SContent& c = m_content;
    const size_t rawCount = c.rawControls.size();
    const size_t inputCount = rawCount + c.psdCount + c.solverInputCount;
    const size_t jointCount = c.jointNames.size();

    if ( !c.guiToRaw.HasConsistentSizes() || !c.rawToAnimatedMaps.HasConsistentSizes() )
        return Fail( problem, "a conditional table has lists of different sizes" );
    if ( !AllBelow( c.guiToRaw.inputs, c.guiControls.size() ) || !AllBelow( c.guiToRaw.outputs, rawCount ) )
        return Fail( problem, "guiToRaw refers to a control beyond its list" );
    if ( !AllBelow( c.rawToAnimatedMaps.inputs, inputCount ) || !AllBelow( c.rawToAnimatedMaps.outputs, c.animatedMaps.size() ) )
        return Fail( problem, "rawToAnimatedMaps refers beyond the controls or the animated maps" );
    if ( c.psdRows.size() != c.psdColumns.size() || c.psdRows.size() != c.psdValues.size() )
        return Fail( problem, "the PSD lists have different sizes" );
    if ( !AllBelow( c.psdRows, c.psdCount ) )
        return Fail( problem, "a PSD entry refers beyond the PSD values" );
    for ( size_t e=0; e<c.psdColumns.size(); ++e )
        if ( c.psdColumns[ e ] >= inputCount || ( c.psdColumns[ e ] >= rawCount && c.psdColumns[ e ] < rawCount + c.psdCount ) )
            return Fail( problem, "a PSD entry reads an input that is neither a raw control nor a solver input" );
    if ( c.jointRows != jointCount * OutputsPerJoint )
        return Fail( problem, "jointRows is not OutputsPerJoint times the joint count" );
    if ( c.jointColumns > inputCount )
        return Fail( problem, "jointColumns is above the raw control count plus the PSD count plus the solver input count" );
    if ( c.neutralTranslations.size() != jointCount * 3 )
        return Fail( problem, "neutralTranslations needs 3 values per joint" );
    if ( c.neutralRotations.size() != jointCount * ( c.neutralRotationsAreQuaternions ? 4 : 3 ) )
        return Fail( problem, "neutralRotations needs 3 (Euler) or 4 (quaternion) values per joint" );
    MATH::TEulerOrder order = MATH::EULERORDER_XYZ;
    if ( !MATH::TFloat32EulerAngles::OrderFromName( c.rotationOrder, order ) )
        return Fail( problem, "rotationOrder is not an Euler order" );

    for ( size_t g=0; g<c.jointGroups.size(); ++g )
    {
        const SJointGroup& group = c.jointGroups[ g ];
        if ( group.values.size() != group.outputs.size() * group.inputs.size() )
            return Fail( problem, "a joint group does not hold outputs x inputs values" );
        if ( !AllBelow( group.outputs, c.jointRows ) || !AllBelow( group.inputs, c.jointColumns ) || !AllBelow( group.joints, jointCount ) )
            return Fail( problem, "a joint group refers to an output, input or joint beyond its list" );
        for ( size_t l=0; l<group.lods.size(); ++l )
            if ( group.lods[ l ] > group.outputs.size() )
                return Fail( problem, "a joint group LOD count is above its row count" );
    }

    if ( c.blendShapeInputs.size() != c.blendShapeOutputs.size() )
        return Fail( problem, "the blend shape lists have different sizes" );
    if ( !AllBelow( c.blendShapeInputs, inputCount ) || !AllBelow( c.blendShapeOutputs, c.blendShapes.size() ) )
        return Fail( problem, "a blend shape entry refers beyond the controls or the blend shapes" );
    for ( size_t l=0; l<c.blendShapeLods.size(); ++l )
        if ( c.blendShapeLods[ l ] > c.blendShapeInputs.size() )
            return Fail( problem, "a blend shape LOD count is above the entry count" );
    for ( size_t l=0; l<c.animatedMapLods.size(); ++l )
        if ( c.animatedMapLods[ l ] > c.rawToAnimatedMaps.inputs.size() )
            return Fail( problem, "an animated map LOD count is above the entry count" );
    if ( !c.jointRotationRepresentations.empty() )
    {
        if ( c.jointRotationRepresentations.size() != jointCount )
            return Fail( problem, "jointRotationRepresentations needs one entry per joint" );
        for ( size_t j=0; j<jointCount; ++j )
            if ( c.jointRotationRepresentations[ j ] > ROTATION_QUATERNION )
                return Fail( problem, "a joint has a rotation representation that is neither Euler angles nor a quaternion" );
    }
    if ( !c.rotationSigns.empty() )
    {
        if ( c.rotationSigns.size() != 3 )
            return Fail( problem, "rotationSigns needs 3 values" );
        for ( size_t s=0; s<3; ++s )
            if ( c.rotationSigns[ s ] != 1.0f && c.rotationSigns[ s ] != -1.0f )
                return Fail( problem, "a rotation sign is neither +1 nor -1" );
    }
    if ( !c.quaternionSpace.empty() && c.quaternionSpace.size() != 9 )
        return Fail( problem, "quaternionSpace needs 9 values" );
    for ( int pass=0; pass<2; ++pass )
    {
        const SRotationSetup::TVector& setups = 0 == pass ? c.twists : c.swings;
        for ( size_t s=0; s<setups.size(); ++s )
        {
            const SRotationSetup& setup = setups[ s ];
            if ( setup.twistAxis > 2 )
                return Fail( problem, "a twist or swing setup has a twist axis beyond z" );
            if ( setup.inputControls.size() != 4 || !AllBelow( setup.inputControls, inputCount ) )
                return Fail( problem, "a twist or swing setup needs 4 input controls inside the controls" );
            if ( setup.blendWeights.size() != setup.outputJoints.size() )
                return Fail( problem, "a twist or swing setup has blend weights and output joints of different counts" );
            for ( size_t o=0; o<setup.outputJoints.size(); ++o )
                if ( setup.outputJoints[ o ] >= jointCount || !IsJointRotationQuaternion( setup.outputJoints[ o ] ) )
                    return Fail( problem, "a twist or swing setup writes a joint that is beyond the joints or has no quaternion rotation representation (the conversion of the quaternion to Euler angles is not carried)" );
        }
    }
    return IsRbfValid( problem ) && IsMlValid( problem );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::IsRbfValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    const SContent& c = m_content;
    const size_t rawCount = c.rawControls.size();
    const size_t inputCount = rawCount + c.psdCount + c.solverInputCount;
    for ( size_t p=0; p<c.rbfPoses.size(); ++p )
    {
        const SRbfPose& pose = c.rbfPoses[ p ];
        if ( pose.outputControlIndices.size() != pose.outputControlWeights.size() )
            return Fail( problem, "an RBF pose has output control indices and weights of different sizes" );
        if ( !AllBelow( pose.inputControlIndices, rawCount ) )
            return Fail( problem, "an RBF pose multiplies a control beyond the raw controls" );
        for ( size_t i=0; i<pose.outputControlIndices.size(); ++i )
            if ( pose.outputControlIndices[ i ] < rawCount + c.psdCount || pose.outputControlIndices[ i ] >= inputCount )
                return Fail( problem, "an RBF pose writes a control that is not a solver input" );
    }
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
    {
        const SRbfSolver& solver = c.rbfSolvers[ s ];
        if ( !AllBelow( solver.rawControlIndices, rawCount ) )
            return Fail( problem, "an RBF solver reads a control beyond the raw controls" );
        if ( !AllBelow( solver.poseIndices, c.rbfPoses.size() ) )
            return Fail( problem, "an RBF solver names a pose beyond the poses" );
        CRigLogicRbfSolver::TFloat32Vector scales;
        for ( size_t i=0; i<solver.poseIndices.size() && solver.poseIndices[ i ] < c.rbfPoses.size(); ++i )
            scales.push_back( c.rbfPoses[ solver.poseIndices[ i ] ].scale );
        CRigLogicRbfSolver evaluator;
        CORE::CString why;
        if ( !evaluator.Setup( solver, scales, why ) )
        {
            problem = why;
            return false;
        }
    }
    for ( size_t l=0; l<c.rbfLodSolvers.size(); ++l )
        if ( !AllBelow( c.rbfLodSolvers[ l ], c.rbfSolvers.size() ) )
            return Fail( problem, "an RBF LOD list names a solver beyond the solvers" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::IsMlValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    const SContent& c = m_content;
    const size_t inputCount = c.rawControls.size() + c.psdCount + c.solverInputCount;
    if ( c.mlControlNames.size() > c.solverInputCount )
        return Fail( problem, "there are more machine learned controls than solver inputs" );
    for ( size_t n=0; n<c.ml.networks.size(); ++n )
    {
        const SMlNetwork& network = c.ml.networks[ n ];
        if ( InvalidIndex != network.maskIndex && network.maskIndex >= c.ml.regionNames.size() )
            return Fail( problem, "a neural network has a mask beyond the mesh regions" );
        for ( size_t l=0; l<network.layers.size(); ++l )
        {
            const SMlLayer& layer = network.layers[ l ];
            if ( layer.biases.empty() ? !layer.weights.empty() : 0 != layer.weights.size() % layer.biases.size() )
                return Fail( problem, "a neural network layer does not hold rows x cols weights for its biases" );
            if ( l > 0 && !layer.biases.empty() && layer.weights.size() / layer.biases.size() > network.layers[ l - 1 ].biases.size() )
                return Fail( problem, "a neural network layer reads more columns than the layer before it has rows" );
            if ( layer.activation > MLACTIVATION_SIGMOID )
                return Fail( problem, "a neural network layer has an activation function that is not known" );
            if ( MLACTIVATION_LEAKYRELU == layer.activation && layer.activationParameters.empty() )
                return Fail( problem, "a leaky ReLU neural network layer has no parameter" );
        }
    }
    for ( size_t t=0; t<c.ml.types.size(); ++t )
    {
        const SMlOperationSet::TVector& sets = c.ml.types[ t ].sets;
        for ( size_t s=0; s<sets.size(); ++s )
        {
            const SMlOperationSet& set = sets[ s ];
            for ( size_t o=0; o<set.operations.size(); ++o )
            {
                const SMlOperation& operation = set.operations[ o ];
                if ( operation.type > MLOPERATION_WEIGHTEDSUM )
                    return Fail( problem, "a machine learned operation has a type that is not known" );
                if ( operation.dependencySets.size() != operation.dependencyOperations.size() )
                    return Fail( problem, "a machine learned operation has dependency set and operation lists of different sizes" );
                for ( size_t d=0; d<operation.dependencySets.size(); ++d )
                    if ( operation.dependencySets[ d ] >= s || operation.dependencyOperations[ d ] >= sets[ operation.dependencySets[ d ] ].operations.size() )
                        return Fail( problem, "a machine learned operation depends on an operation that is not in an earlier set of its type" );
                if ( MLOPERATION_GATHER == operation.type || MLOPERATION_SCATTER == operation.type )
                {
                    for ( size_t i=0; i<operation.parameters.size(); ++i )
                        if ( operation.parameters[ i ] >= inputCount )
                            return Fail( problem, "a gather or scatter operation refers to an input beyond the inputs" );
                }
                else if ( MLOPERATION_MLP == operation.type && !operation.parameters.empty() )
                {
                    if ( operation.parameters[ 0 ] >= c.ml.networks.size() )
                        return Fail( problem, "an MLP operation names a neural network beyond the networks" );
                    const SMlNetwork& network = c.ml.networks[ operation.parameters[ 0 ] ];
                    const size_t lodCount = c.lodCount;
                    if ( operation.parameters.size() - 1 >= network.layers.size() * lodCount )
                        for ( size_t l=0; l<network.layers.size(); ++l )
                            for ( size_t lod=0; lod<lodCount; ++lod )
                                if ( operation.parameters[ 1 + l * lodCount + lod ] > network.layers[ l ].biases.size() )
                                    return Fail( problem, "an MLP operation states more rows for a LOD than its layer has" );
                }
                else if ( MLOPERATION_WEIGHTEDSUM == operation.type && !operation.parameters.empty() && operation.parameters.size() - 1 < operation.dependencySets.size() )
                    return Fail( problem, "a weighted sum operation has fewer weights than dependencies" );
            }
            for ( size_t l=0; l<set.lodOperations.size(); ++l )
                if ( !AllBelow( set.lodOperations[ l ], set.operations.size() ) )
                    return Fail( problem, "a machine learned LOD list names an operation beyond its set" );
        }
    }
    if ( c.ml.jointInputs.size() != c.ml.jointOutputs.size() || c.ml.jointParameterKeys.size() != c.ml.jointParameterValues.size() )
        return Fail( problem, "the machine learned joint lists have different sizes" );
    if ( !AllBelow( c.ml.jointInputs, inputCount ) )
        return Fail( problem, "a machine learned joint attribute reads an input beyond the inputs" );
    CRigLogicMlEvaluator evaluator;
    if ( !evaluator.Setup( c, problem ) )
        return false;
    CRigLogicMlJoints joints;
    return joints.Setup( *this, problem );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const SContent& c = m_content;
    size_t largest = c.neutralTranslations.size();
    largest = largest < c.neutralRotations.size() ? c.neutralRotations.size() : largest;
    largest = largest < c.psdValues.size() ? c.psdValues.size() : largest;
    for ( size_t g=0; g<c.jointGroups.size(); ++g )
        largest = largest < c.jointGroups[ g ].values.size() ? c.jointGroups[ g ].values.size() : largest;
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
        largest = largest < c.rbfSolvers[ s ].targetValues.size() ? c.rbfSolvers[ s ].targetValues.size() : largest;
    largest = largest < c.ml.GetLargestArray() ? c.ml.GetLargestArray() : largest;
    if ( !CDataNodeArrays::IsEncodable( largest, 4 ) )
        return false;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", CORE::CString( FormatName ) );
    node.SetAttribute( "version", FormatVersion );
    node.SetAttribute( "encoding", CORE::CString( CDataNodeArrays::Encoding ) );
    node.SetAttribute( "name", c.name );
    node.SetAttribute( "lodCount", c.lodCount );
    node.SetAttribute( "clampRawControls", (UInt32) ( c.clampRawControls ? 1 : 0 ) );
    node.SetAttribute( "neutralRotationsAreQuaternions", (UInt32) ( c.neutralRotationsAreQuaternions ? 1 : 0 ) );
    node.SetAttribute( "rotationOrder", c.rotationOrder );
    node.SetAttribute( "jointRows", c.jointRows );
    node.SetAttribute( "jointColumns", c.jointColumns );
    node.SetAttribute( "psdCount", c.psdCount );
    node.SetAttribute( "solverInputCount", c.solverInputCount );
    CDataNodeArrays::PutFloat( node, "quaternionSpaceDeterminant", c.quaternionSpaceDeterminant );

    node.DelChild( "guiControls" );
    node.DelChild( "rawControls" );
    node.DelChild( "blendShapes" );
    node.DelChild( "animatedMaps" );
    node.DelChild( "jointNames" );
    CDataNodeArrays::PutStrings( node, "guiControls", c.guiControls );
    CDataNodeArrays::PutStrings( node, "rawControls", c.rawControls );
    CDataNodeArrays::PutStrings( node, "blendShapes", c.blendShapes );
    CDataNodeArrays::PutStrings( node, "animatedMaps", c.animatedMaps );
    CDataNodeArrays::PutStrings( node, "jointNames", c.jointNames );

    CDataNodeArrays::PutUInt16s( node, "jointRotationRepresentations", c.jointRotationRepresentations );
    CDataNodeArrays::PutFloats( node, "rotationSigns", c.rotationSigns );
    CDataNodeArrays::PutFloats( node, "quaternionSpace", c.quaternionSpace );
    CDataNodeArrays::PutFloats( node, "neutralTranslations", c.neutralTranslations );
    CDataNodeArrays::PutFloats( node, "neutralRotations", c.neutralRotations );
    CDataNodeArrays::PutUInt16s( node, "animatedMapLods", c.animatedMapLods );
    CDataNodeArrays::PutUInt16s( node, "psdRows", c.psdRows );
    CDataNodeArrays::PutUInt16s( node, "psdColumns", c.psdColumns );
    CDataNodeArrays::PutFloats( node, "psdValues", c.psdValues );
    CDataNodeArrays::PutUInt16s( node, "blendShapeLods", c.blendShapeLods );
    CDataNodeArrays::PutUInt16s( node, "blendShapeInputs", c.blendShapeInputs );
    CDataNodeArrays::PutUInt16s( node, "blendShapeOutputs", c.blendShapeOutputs );

    node.DelChild( "guiToRaw" );
    node.DelChild( "rawToAnimatedMaps" );
    PutTable( node, "guiToRaw", c.guiToRaw );
    PutTable( node, "rawToAnimatedMaps", c.rawToAnimatedMaps );

    node.DelChild( "jointGroups" );
    CORE::CDataNode* groups = node.AddChild( "jointGroups", GUCEF_DATATYPE_ARRAY );
    for ( size_t g=0; g<c.jointGroups.size(); ++g )
    {
        const SJointGroup& group = c.jointGroups[ g ];
        CORE::CDataNode* groupNode = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CDataNodeArrays::PutUInt16s( *groupNode, "lods", group.lods );
        CDataNodeArrays::PutUInt16s( *groupNode, "inputs", group.inputs );
        CDataNodeArrays::PutUInt16s( *groupNode, "outputs", group.outputs );
        CDataNodeArrays::PutFloats( *groupNode, "values", group.values );
        CDataNodeArrays::PutUInt16s( *groupNode, "joints", group.joints );
    }

    node.DelChild( "rbfPoses" );
    CORE::CDataNode* poses = node.AddChild( "rbfPoses", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<c.rbfPoses.size(); ++p )
    {
        const SRbfPose& pose = c.rbfPoses[ p ];
        CORE::CDataNode* poseNode = poses->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CDataNodeArrays::PutFloat( *poseNode, "scale", pose.scale );
        CDataNodeArrays::PutUInt16s( *poseNode, "inputControlIndices", pose.inputControlIndices );
        CDataNodeArrays::PutUInt16s( *poseNode, "outputControlIndices", pose.outputControlIndices );
        CDataNodeArrays::PutFloats( *poseNode, "outputControlWeights", pose.outputControlWeights );
    }

    node.DelChild( "rbfSolvers" );
    CORE::CDataNode* solvers = node.AddChild( "rbfSolvers", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
    {
        const SRbfSolver& solver = c.rbfSolvers[ s ];
        CORE::CDataNode* solverNode = solvers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        solverNode->SetAttribute( "name", solver.name );
        CDataNodeArrays::PutUInt16s( *solverNode, "rawControlIndices", solver.rawControlIndices );
        CDataNodeArrays::PutUInt16s( *solverNode, "poseIndices", solver.poseIndices );
        CDataNodeArrays::PutFloats( *solverNode, "targetValues", solver.targetValues );
        CDataNodeArrays::PutFloat( *solverNode, "radius", solver.radius );
        CDataNodeArrays::PutFloat( *solverNode, "weightThreshold", solver.weightThreshold );
        solverNode->SetAttribute( "automaticRadius", (UInt32) ( solver.automaticRadius ? 1 : 0 ) );
        solverNode->SetAttribute( "solverType", (UInt32) solver.solverType );
        solverNode->SetAttribute( "distanceMethod", (UInt32) solver.distanceMethod );
        solverNode->SetAttribute( "normalizeMethod", (UInt32) solver.normalizeMethod );
        solverNode->SetAttribute( "functionType", (UInt32) solver.functionType );
        solverNode->SetAttribute( "twistAxis", (UInt32) solver.twistAxis );
    }

    // an array entry per LOD, an empty text for a LOD without solvers: the entry count is the LOD count of the list
    node.DelChild( "rbfLodSolvers" );
    CORE::CDataNode* lodSolvers = node.AddChild( "rbfLodSolvers", GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<c.rbfLodSolvers.size(); ++l )
        lodSolvers->AddValueAsChild( CDataNodeArrays::EncodeUInt16s( c.rbfLodSolvers[ l ] ) );

    node.DelChild( "twists" );
    node.DelChild( "swings" );
    PutSetups( node, "twists", c.twists );
    PutSetups( node, "swings", c.swings );
    node.DelChild( "mlControlNames" );
    CDataNodeArrays::PutStrings( node, "mlControlNames", c.mlControlNames );
    c.ml.Serialize( node );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( node, FormatName, FormatVersion ) )
        return Fail( problem, "the data is not a rig logic document (format \"riglogic\")" );
    if ( !CDataNodeArrays::CheckEncoding( node, problem ) )
        return false;

    SContent c;
    c.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    c.lodCount = node.GetAttributeValueOrChildValueByName( "lodCount" ).AsUInt32( c.lodCount );
    c.clampRawControls = 0 != node.GetAttributeValueOrChildValueByName( "clampRawControls" ).AsUInt32( c.clampRawControls ? 1 : 0 );
    c.neutralRotationsAreQuaternions = 0 != node.GetAttributeValueOrChildValueByName( "neutralRotationsAreQuaternions" ).AsUInt32( 0 );
    c.rotationOrder = node.GetAttributeValueOrChildValueByName( "rotationOrder" ).AsString( c.rotationOrder );
    c.jointRows = node.GetAttributeValueOrChildValueByName( "jointRows" ).AsUInt32( 0 );
    c.jointColumns = node.GetAttributeValueOrChildValueByName( "jointColumns" ).AsUInt32( 0 );
    c.psdCount = node.GetAttributeValueOrChildValueByName( "psdCount" ).AsUInt32( 0 );
    c.solverInputCount = node.GetAttributeValueOrChildValueByName( "solverInputCount" ).AsUInt32( 0 );
    if ( !CDataNodeArrays::GetFloat( node, "quaternionSpaceDeterminant", c.quaternionSpaceDeterminant, problem ) )
        return false;

    CDataNodeArrays::GetStrings( node, "guiControls", c.guiControls );
    CDataNodeArrays::GetStrings( node, "rawControls", c.rawControls );
    CDataNodeArrays::GetStrings( node, "blendShapes", c.blendShapes );
    CDataNodeArrays::GetStrings( node, "animatedMaps", c.animatedMaps );
    CDataNodeArrays::GetStrings( node, "jointNames", c.jointNames );

    if ( !CDataNodeArrays::GetUInt16s( node, "jointRotationRepresentations", c.jointRotationRepresentations, problem ) || !CDataNodeArrays::GetFloats( node, "rotationSigns", c.rotationSigns, problem ) ||
         !CDataNodeArrays::GetFloats( node, "quaternionSpace", c.quaternionSpace, problem ) || !CDataNodeArrays::GetFloats( node, "neutralTranslations", c.neutralTranslations, problem ) ||
         !CDataNodeArrays::GetFloats( node, "neutralRotations", c.neutralRotations, problem ) || !CDataNodeArrays::GetUInt16s( node, "animatedMapLods", c.animatedMapLods, problem ) ||
         !CDataNodeArrays::GetUInt16s( node, "psdRows", c.psdRows, problem ) || !CDataNodeArrays::GetUInt16s( node, "psdColumns", c.psdColumns, problem ) ||
         !CDataNodeArrays::GetFloats( node, "psdValues", c.psdValues, problem ) || !CDataNodeArrays::GetUInt16s( node, "blendShapeLods", c.blendShapeLods, problem ) ||
         !CDataNodeArrays::GetUInt16s( node, "blendShapeInputs", c.blendShapeInputs, problem ) || !CDataNodeArrays::GetUInt16s( node, "blendShapeOutputs", c.blendShapeOutputs, problem ) ||
         !GetTable( node, "guiToRaw", c.guiToRaw, problem ) || !GetTable( node, "rawToAnimatedMaps", c.rawToAnimatedMaps, problem ) )
        return false;

    const CORE::CDataNode* groups = node.FindChild( "jointGroups" );
    if ( GUCEF_NULL != groups )
    {
        for ( const CORE::CDataNode* groupNode = groups->GetFirstChild(); GUCEF_NULL != groupNode; groupNode = groupNode->GetNext() )
        {
            SJointGroup group;
            if ( !CDataNodeArrays::GetUInt16s( *groupNode, "lods", group.lods, problem ) || !CDataNodeArrays::GetUInt16s( *groupNode, "inputs", group.inputs, problem ) ||
                 !CDataNodeArrays::GetUInt16s( *groupNode, "outputs", group.outputs, problem ) || !CDataNodeArrays::GetFloats( *groupNode, "values", group.values, problem ) ||
                 !CDataNodeArrays::GetUInt16s( *groupNode, "joints", group.joints, problem ) )
                return false;
            c.jointGroups.push_back( group );
        }
    }

    const CORE::CDataNode* poses = node.FindChild( "rbfPoses" );
    if ( GUCEF_NULL != poses )
    {
        for ( const CORE::CDataNode* poseNode = poses->GetFirstChild(); GUCEF_NULL != poseNode; poseNode = poseNode->GetNext() )
        {
            SRbfPose pose;
            if ( !CDataNodeArrays::GetFloat( *poseNode, "scale", pose.scale, problem ) || !CDataNodeArrays::GetUInt16s( *poseNode, "inputControlIndices", pose.inputControlIndices, problem ) ||
                 !CDataNodeArrays::GetUInt16s( *poseNode, "outputControlIndices", pose.outputControlIndices, problem ) || !CDataNodeArrays::GetFloats( *poseNode, "outputControlWeights", pose.outputControlWeights, problem ) )
                return false;
            c.rbfPoses.push_back( pose );
        }
    }

    const CORE::CDataNode* solvers = node.FindChild( "rbfSolvers" );
    if ( GUCEF_NULL != solvers )
    {
        for ( const CORE::CDataNode* solverNode = solvers->GetFirstChild(); GUCEF_NULL != solverNode; solverNode = solverNode->GetNext() )
        {
            SRbfSolver solver;
            solver.name = solverNode->GetAttributeValueOrChildValueByName( "name" ).AsString();
            const UInt32 solverType = solverNode->GetAttributeValueOrChildValueByName( "solverType" ).AsUInt32( 0 );
            const UInt32 distance = solverNode->GetAttributeValueOrChildValueByName( "distanceMethod" ).AsUInt32( 0 );
            const UInt32 normalize = solverNode->GetAttributeValueOrChildValueByName( "normalizeMethod" ).AsUInt32( 0 );
            const UInt32 function = solverNode->GetAttributeValueOrChildValueByName( "functionType" ).AsUInt32( 0 );
            const UInt32 axis = solverNode->GetAttributeValueOrChildValueByName( "twistAxis" ).AsUInt32( 0 );
            if ( solverType > 0xFFFF || distance > 0xFFFF || normalize > 0xFFFF || function > 0xFFFF || axis > 0xFFFF )
                return Fail( problem, "a solver states a type, method or axis beyond 16 bits" );
            solver.solverType = (UInt16) solverType;
            solver.distanceMethod = (UInt16) distance;
            solver.normalizeMethod = (UInt16) normalize;
            solver.functionType = (UInt16) function;
            solver.twistAxis = (UInt16) axis;
            solver.automaticRadius = 0 != solverNode->GetAttributeValueOrChildValueByName( "automaticRadius" ).AsUInt32( 0 );
            if ( !CDataNodeArrays::GetUInt16s( *solverNode, "rawControlIndices", solver.rawControlIndices, problem ) || !CDataNodeArrays::GetUInt16s( *solverNode, "poseIndices", solver.poseIndices, problem ) ||
                 !CDataNodeArrays::GetFloats( *solverNode, "targetValues", solver.targetValues, problem ) || !CDataNodeArrays::GetFloat( *solverNode, "radius", solver.radius, problem ) ||
                 !CDataNodeArrays::GetFloat( *solverNode, "weightThreshold", solver.weightThreshold, problem ) )
                return false;
            c.rbfSolvers.push_back( solver );
        }
    }

    const CORE::CDataNode* lodSolvers = node.FindChild( "rbfLodSolvers" );
    if ( GUCEF_NULL != lodSolvers )
    {
        for ( const CORE::CDataNode* entry = lodSolvers->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            TUInt16Vector list;
            if ( !CDataNodeArrays::DecodeUInt16s( entry->GetValue().AsString(), list ) )
                return Fail( problem, "an entry of \"rbfLodSolvers\" is not base64 of little-endian UInt16 values" );
            c.rbfLodSolvers.push_back( list );
        }
    }

    if ( !GetSetups( node, "twists", c.twists, problem ) || !GetSetups( node, "swings", c.swings, problem ) )
        return false;
    CDataNodeArrays::GetStrings( node, "mlControlNames", c.mlControlNames );
    if ( !c.ml.Deserialize( node, problem ) )
        return false;

    CRigLogicDefinition candidate;
    candidate.SetContent( c );
    if ( !candidate.IsValid( problem ) )
        return false;
    m_content = c;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
