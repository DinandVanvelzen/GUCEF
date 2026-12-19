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

/** The arrays of the data node form are base64 text of little-endian values */
const char* const ArrayEncoding = "base64-le";

/*-------------------------------------------------------------------------*/

bool
IsEncodable( size_t count, size_t bytesPerValue )
{GUCEF_TRACE;
    return count <= (size_t) ( 0xFFFFFFFFu / bytesPerValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
EncodeUInt32s( const GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;
    if ( values.empty() )
        return CORE::CString::Empty;
    GUCEF::vector< UInt8 > bytes( values.size() * 4 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        const UInt32 v = values[ i ];
        bytes[ i*4 ]   = (UInt8) ( v & 0xFF );
        bytes[ i*4+1 ] = (UInt8) ( ( v >> 8 ) & 0xFF );
        bytes[ i*4+2 ] = (UInt8) ( ( v >> 16 ) & 0xFF );
        bytes[ i*4+3 ] = (UInt8) ( ( v >> 24 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
EncodeUInt16s( const CRigLogicDefinition::TUInt16Vector& values )
{GUCEF_TRACE;
    if ( values.empty() )
        return CORE::CString::Empty;
    GUCEF::vector< UInt8 > bytes( values.size() * 2 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        bytes[ i*2 ]   = (UInt8) ( values[ i ] & 0xFF );
        bytes[ i*2+1 ] = (UInt8) ( ( values[ i ] >> 8 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
EncodeFloats( const CRigLogicDefinition::TFloat32Vector& values )
{GUCEF_TRACE;
    GUCEF::vector< UInt32 > bits( values.size() );
    for ( size_t i=0; i<values.size(); ++i )
        memcpy( &bits[ i ], &values[ i ], 4 );
    return EncodeUInt32s( bits );
}

/*-------------------------------------------------------------------------*/

CORE::CString
EncodeFloat( Float32 value )
{GUCEF_TRACE;
    CRigLogicDefinition::TFloat32Vector one( 1, value );
    return EncodeFloats( one );
}

/*-------------------------------------------------------------------------*/

/** Decodes base64 text into 'bytes'; false for text that is not base64 */
bool
DecodeBytes( const CORE::CString& text, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;
    if ( text.IsNULLOrEmpty() )
    {
        bytes.SetDataSize( 0 );
        return true;
    }
    bytes.SetBufferSize( text.ByteSize(), false );
    UInt32 used = 0;
    if ( !CORE::Base64Decode( text, bytes.GetBufferPtr(), bytes.GetBufferSize(), used ) )
        return false;
    bytes.SetDataSize( used );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
DecodeUInt32s( const CORE::CString& text, GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 4 ) )
        return false;
    const UInt8* b = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    const UInt32 count = bytes.GetDataSize() / 4;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt32) b[ i*4 ] | ( (UInt32) b[ i*4+1 ] << 8 ) | ( (UInt32) b[ i*4+2 ] << 16 ) | ( (UInt32) b[ i*4+3 ] << 24 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
DecodeUInt16s( const CORE::CString& text, CRigLogicDefinition::TUInt16Vector& values )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 2 ) )
        return false;
    const UInt8* b = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    const UInt32 count = bytes.GetDataSize() / 2;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt16) ( (UInt32) b[ i*2 ] | ( (UInt32) b[ i*2+1 ] << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
DecodeFloats( const CORE::CString& text, CRigLogicDefinition::TFloat32Vector& values )
{GUCEF_TRACE;
    GUCEF::vector< UInt32 > bits;
    values.clear();
    if ( !DecodeUInt32s( text, bits ) )
        return false;
    values.resize( bits.size() );
    for ( size_t i=0; i<bits.size(); ++i )
        memcpy( &values[ i ], &bits[ i ], 4 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** An array member is an attribute that is absent when the array is empty */
void
PutUInt16s( CORE::CDataNode& node, const char* name, const CRigLogicDefinition::TUInt16Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeUInt16s( values ) );
}

/*-------------------------------------------------------------------------*/

void
PutFloats( CORE::CDataNode& node, const char* name, const CRigLogicDefinition::TFloat32Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeFloats( values ) );
}

/*-------------------------------------------------------------------------*/

void
PutFloat( CORE::CDataNode& node, const char* name, Float32 value )
{GUCEF_TRACE;
    node.SetAttribute( name, EncodeFloat( value ) );
}

/*-------------------------------------------------------------------------*/

void
PutStrings( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
GetUInt16s( const CORE::CDataNode& node, const char* name, CRigLogicDefinition::TUInt16Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeUInt16s( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian UInt16 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetFloats( const CORE::CDataNode& node, const char* name, CRigLogicDefinition::TFloat32Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeFloats( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian Float32 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetFloat( const CORE::CDataNode& node, const char* name, Float32& value, CORE::CString& problem )
{GUCEF_TRACE;
    CRigLogicDefinition::TFloat32Vector one;
    const CORE::CVariant text = node.GetAttributeValueOrChildValueByName( name );
    if ( text.IsNULLOrEmpty() )
        return true;                                                    // absent: the default stays
    if ( !DecodeFloats( text.AsString(), one ) || 1 != one.size() )
    {
        problem = CORE::CString( "\"" ) + name + "\" is not base64 of one little-endian Float32 value";
        return false;
    }
    value = one[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
GetStrings( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;
    values.clear();
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        values.push_back( entry->GetValue().AsString() );
}

/*-------------------------------------------------------------------------*/

void
PutTable( CORE::CDataNode& parent, const char* name, const TTable& table )
{GUCEF_TRACE;
    CORE::CDataNode* node = parent.AddChild( name, GUCEF_DATATYPE_OBJECT );
    PutUInt16s( *node, "inputs", table.inputs );
    PutUInt16s( *node, "outputs", table.outputs );
    PutFloats( *node, "from", table.from );
    PutFloats( *node, "to", table.to );
    PutFloats( *node, "slope", table.slope );
    PutFloats( *node, "cut", table.cut );
}

/*-------------------------------------------------------------------------*/

bool
GetTable( const CORE::CDataNode& parent, const char* name, TTable& table, CORE::CString& problem )
{GUCEF_TRACE;
    table = TTable();
    const CORE::CDataNode* node = parent.FindChild( name );
    if ( GUCEF_NULL == node )
        return true;                                                    // an absent table is an empty one
    return GetUInt16s( *node, "inputs", table.inputs, problem ) && GetUInt16s( *node, "outputs", table.outputs, problem ) &&
           GetFloats( *node, "from", table.from, problem ) && GetFloats( *node, "to", table.to, problem ) &&
           GetFloats( *node, "slope", table.slope, problem ) && GetFloats( *node, "cut", table.cut, problem );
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
        PutFloats( *node, "blendWeights", setups[ s ].blendWeights );
        PutUInt16s( *node, "outputJoints", setups[ s ].outputJoints );
        PutUInt16s( *node, "inputControls", setups[ s ].inputControls );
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
        if ( !GetFloats( *node, "blendWeights", setup.blendWeights, problem ) || !GetUInt16s( *node, "outputJoints", setup.outputJoints, problem ) ||
             !GetUInt16s( *node, "inputControls", setup.inputControls, problem ) )
            return false;
        setups.push_back( setup );
    }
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
    return IsRbfValid( problem );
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
    if ( !IsEncodable( largest, 4 ) )
        return false;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", CORE::CString( FormatName ) );
    node.SetAttribute( "version", FormatVersion );
    node.SetAttribute( "encoding", CORE::CString( ArrayEncoding ) );
    node.SetAttribute( "name", c.name );
    node.SetAttribute( "lodCount", c.lodCount );
    node.SetAttribute( "clampRawControls", (UInt32) ( c.clampRawControls ? 1 : 0 ) );
    node.SetAttribute( "neutralRotationsAreQuaternions", (UInt32) ( c.neutralRotationsAreQuaternions ? 1 : 0 ) );
    node.SetAttribute( "rotationOrder", c.rotationOrder );
    node.SetAttribute( "jointRows", c.jointRows );
    node.SetAttribute( "jointColumns", c.jointColumns );
    node.SetAttribute( "psdCount", c.psdCount );
    node.SetAttribute( "solverInputCount", c.solverInputCount );
    PutFloat( node, "quaternionSpaceDeterminant", c.quaternionSpaceDeterminant );

    node.DelChild( "guiControls" );
    node.DelChild( "rawControls" );
    node.DelChild( "blendShapes" );
    node.DelChild( "animatedMaps" );
    node.DelChild( "jointNames" );
    PutStrings( node, "guiControls", c.guiControls );
    PutStrings( node, "rawControls", c.rawControls );
    PutStrings( node, "blendShapes", c.blendShapes );
    PutStrings( node, "animatedMaps", c.animatedMaps );
    PutStrings( node, "jointNames", c.jointNames );

    PutUInt16s( node, "jointRotationRepresentations", c.jointRotationRepresentations );
    PutFloats( node, "rotationSigns", c.rotationSigns );
    PutFloats( node, "quaternionSpace", c.quaternionSpace );
    PutFloats( node, "neutralTranslations", c.neutralTranslations );
    PutFloats( node, "neutralRotations", c.neutralRotations );
    PutUInt16s( node, "animatedMapLods", c.animatedMapLods );
    PutUInt16s( node, "psdRows", c.psdRows );
    PutUInt16s( node, "psdColumns", c.psdColumns );
    PutFloats( node, "psdValues", c.psdValues );
    PutUInt16s( node, "blendShapeLods", c.blendShapeLods );
    PutUInt16s( node, "blendShapeInputs", c.blendShapeInputs );
    PutUInt16s( node, "blendShapeOutputs", c.blendShapeOutputs );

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
        PutUInt16s( *groupNode, "lods", group.lods );
        PutUInt16s( *groupNode, "inputs", group.inputs );
        PutUInt16s( *groupNode, "outputs", group.outputs );
        PutFloats( *groupNode, "values", group.values );
        PutUInt16s( *groupNode, "joints", group.joints );
    }

    node.DelChild( "rbfPoses" );
    CORE::CDataNode* poses = node.AddChild( "rbfPoses", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<c.rbfPoses.size(); ++p )
    {
        const SRbfPose& pose = c.rbfPoses[ p ];
        CORE::CDataNode* poseNode = poses->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        PutFloat( *poseNode, "scale", pose.scale );
        PutUInt16s( *poseNode, "inputControlIndices", pose.inputControlIndices );
        PutUInt16s( *poseNode, "outputControlIndices", pose.outputControlIndices );
        PutFloats( *poseNode, "outputControlWeights", pose.outputControlWeights );
    }

    node.DelChild( "rbfSolvers" );
    CORE::CDataNode* solvers = node.AddChild( "rbfSolvers", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=0; s<c.rbfSolvers.size(); ++s )
    {
        const SRbfSolver& solver = c.rbfSolvers[ s ];
        CORE::CDataNode* solverNode = solvers->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        solverNode->SetAttribute( "name", solver.name );
        PutUInt16s( *solverNode, "rawControlIndices", solver.rawControlIndices );
        PutUInt16s( *solverNode, "poseIndices", solver.poseIndices );
        PutFloats( *solverNode, "targetValues", solver.targetValues );
        PutFloat( *solverNode, "radius", solver.radius );
        PutFloat( *solverNode, "weightThreshold", solver.weightThreshold );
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
        lodSolvers->AddValueAsChild( EncodeUInt16s( c.rbfLodSolvers[ l ] ) );

    node.DelChild( "twists" );
    node.DelChild( "swings" );
    PutSetups( node, "twists", c.twists );
    PutSetups( node, "swings", c.swings );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicDefinition::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( node, FormatName, FormatVersion ) )
        return Fail( problem, "the data is not a rig logic document (format \"riglogic\")" );
    const CORE::CString encoding = node.GetAttributeValueOrChildValueByName( "encoding" ).AsString( CORE::CString( ArrayEncoding ) );
    if ( encoding != CORE::CString( ArrayEncoding ) )
    {
        problem = "unknown encoding \"" + encoding + "\"";
        return false;
    }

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
    if ( !GetFloat( node, "quaternionSpaceDeterminant", c.quaternionSpaceDeterminant, problem ) )
        return false;

    GetStrings( node, "guiControls", c.guiControls );
    GetStrings( node, "rawControls", c.rawControls );
    GetStrings( node, "blendShapes", c.blendShapes );
    GetStrings( node, "animatedMaps", c.animatedMaps );
    GetStrings( node, "jointNames", c.jointNames );

    if ( !GetUInt16s( node, "jointRotationRepresentations", c.jointRotationRepresentations, problem ) || !GetFloats( node, "rotationSigns", c.rotationSigns, problem ) ||
         !GetFloats( node, "quaternionSpace", c.quaternionSpace, problem ) || !GetFloats( node, "neutralTranslations", c.neutralTranslations, problem ) ||
         !GetFloats( node, "neutralRotations", c.neutralRotations, problem ) || !GetUInt16s( node, "animatedMapLods", c.animatedMapLods, problem ) ||
         !GetUInt16s( node, "psdRows", c.psdRows, problem ) || !GetUInt16s( node, "psdColumns", c.psdColumns, problem ) ||
         !GetFloats( node, "psdValues", c.psdValues, problem ) || !GetUInt16s( node, "blendShapeLods", c.blendShapeLods, problem ) ||
         !GetUInt16s( node, "blendShapeInputs", c.blendShapeInputs, problem ) || !GetUInt16s( node, "blendShapeOutputs", c.blendShapeOutputs, problem ) ||
         !GetTable( node, "guiToRaw", c.guiToRaw, problem ) || !GetTable( node, "rawToAnimatedMaps", c.rawToAnimatedMaps, problem ) )
        return false;

    const CORE::CDataNode* groups = node.FindChild( "jointGroups" );
    if ( GUCEF_NULL != groups )
    {
        for ( const CORE::CDataNode* groupNode = groups->GetFirstChild(); GUCEF_NULL != groupNode; groupNode = groupNode->GetNext() )
        {
            SJointGroup group;
            if ( !GetUInt16s( *groupNode, "lods", group.lods, problem ) || !GetUInt16s( *groupNode, "inputs", group.inputs, problem ) ||
                 !GetUInt16s( *groupNode, "outputs", group.outputs, problem ) || !GetFloats( *groupNode, "values", group.values, problem ) ||
                 !GetUInt16s( *groupNode, "joints", group.joints, problem ) )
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
            if ( !GetFloat( *poseNode, "scale", pose.scale, problem ) || !GetUInt16s( *poseNode, "inputControlIndices", pose.inputControlIndices, problem ) ||
                 !GetUInt16s( *poseNode, "outputControlIndices", pose.outputControlIndices, problem ) || !GetFloats( *poseNode, "outputControlWeights", pose.outputControlWeights, problem ) )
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
            if ( !GetUInt16s( *solverNode, "rawControlIndices", solver.rawControlIndices, problem ) || !GetUInt16s( *solverNode, "poseIndices", solver.poseIndices, problem ) ||
                 !GetFloats( *solverNode, "targetValues", solver.targetValues, problem ) || !GetFloat( *solverNode, "radius", solver.radius, problem ) ||
                 !GetFloat( *solverNode, "weightThreshold", solver.weightThreshold, problem ) )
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
            if ( !DecodeUInt16s( entry->GetValue().AsString(), list ) )
                return Fail( problem, "an entry of \"rbfLodSolvers\" is not base64 of little-endian UInt16 values" );
            c.rbfLodSolvers.push_back( list );
        }
    }

    if ( !GetSetups( node, "twists", c.twists, problem ) || !GetSetups( node, "swings", c.swings, problem ) )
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
