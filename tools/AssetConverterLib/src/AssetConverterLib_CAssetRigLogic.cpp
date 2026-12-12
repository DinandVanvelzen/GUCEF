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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include <math.h>

#include "AssetConverterLib_CAssetRigLogic.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The quaternion xyzw of a rotation about one axis (0 x, 1 y, 2 z) */
void
AxisRotation( UInt32 axis, Float32 degrees, Float32 q[ 4 ] )
{
    const Float32 half = degrees * 0.5f * 3.14159265358979f / 180.0f;
    q[ 0 ] = q[ 1 ] = q[ 2 ] = 0.0f;
    q[ axis ] = (Float32) sin( half );
    q[ 3 ] = (Float32) cos( half );
}

/** out = a * b: b is applied first */
void
Multiply( const Float32 a[ 4 ], const Float32 b[ 4 ], Float32 out[ 4 ] )
{
    out[ 0 ] = a[ 3 ] * b[ 0 ] + a[ 0 ] * b[ 3 ] + a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
    out[ 1 ] = a[ 3 ] * b[ 1 ] - a[ 0 ] * b[ 2 ] + a[ 1 ] * b[ 3 ] + a[ 2 ] * b[ 0 ];
    out[ 2 ] = a[ 3 ] * b[ 2 ] + a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ] + a[ 2 ] * b[ 3 ];
    out[ 3 ] = a[ 3 ] * b[ 3 ] - a[ 0 ] * b[ 0 ] - a[ 1 ] * b[ 1 ] - a[ 2 ] * b[ 2 ];
}

/** Euler angles in degrees applied about the fixed axes in the order of the three letters (the first letter is applied first) */
void
EulerToQuaternion( const Float32* degrees, const CORE::CString& order, Float32 q[ 4 ] )
{
    q[ 0 ] = q[ 1 ] = q[ 2 ] = 0.0f;
    q[ 3 ] = 1.0f;
    for ( UInt32 i=0; i<3; ++i )
    {
        const char letter = i < order.Length() ? order[ i ] : "XYZ"[ i ];
        const UInt32 axis = ( 'Y' == letter || 'y' == letter ) ? 1 : ( ( 'Z' == letter || 'z' == letter ) ? 2 : 0 );
        Float32 step[ 4 ], result[ 4 ];
        AxisRotation( axis, degrees[ axis ], step );
        Multiply( step, q, result );
        for ( UInt32 k=0; k<4; ++k )
            q[ k ] = result[ k ];
    }
}

/** The 3x3 coefficients c( r, k ) that turn the old component k of an output triple into the new component r */
void
GetCoefficients( UInt32 attribute, const Float32 p[ 9 ], Float32 scale, Float32 determinant, Float32 c[ 9 ] )
{
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 k=0; k<3; ++k )
        {
            const Float32 entry = p[ r + 3 * k ];
            switch ( attribute )
            {
                case 0: c[ r * 3 + k ] = scale * entry; break;
                case 1: c[ r * 3 + k ] = determinant * entry; break;
                default: c[ r * 3 + k ] = entry != 0.0f ? 1.0f : 0.0f; break;
            }
        }
}

bool
IsDiagonal( const Float32 p[ 9 ] )
{
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 k=0; k<3; ++k )
            if ( r != k && p[ r + 3 * k ] != 0.0f )
                return false;
    return true;
}

}

/*-------------------------------------------------------------------------*/

const UInt32 CAssetRigLogic::OutputsPerJoint;
const UInt32 CAssetRigLogic::NoJoint;

/*-------------------------------------------------------------------------*/

CAssetRigLogic::SConditionalTable::SConditionalTable( void )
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
CAssetRigLogic::SConditionalTable::HasConsistentSizes( void ) const
{GUCEF_TRACE;

    const size_t count = inputs.size();
    return outputs.size() == count && from.size() == count && to.size() == count && slope.size() == count && cut.size() == count;
}

/*-------------------------------------------------------------------------*/

CAssetRigLogic::SJointGroup::SJointGroup( void )
    : lods()
    , inputs()
    , outputs()
    , values()
    , joints()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRigLogic::CAssetRigLogic( void )
    : name()
    , skin( -1 )
    , lodCount( 0 )
    , guiControls()
    , rawControls()
    , blendShapes()
    , animatedMaps()
    , jointOfOutput()
    , neutralTranslations()
    , neutralRotations()
    , neutralRotationsAreQuaternions( false )
    , rotationOrder( "XYZ" )
    , guiToRaw()
    , rawToAnimatedMaps()
    , psdCount( 0 )
    , psdRows()
    , psdColumns()
    , psdValues()
    , jointRows( 0 )
    , jointColumns( 0 )
    , jointGroups()
    , blendShapeLods()
    , blendShapeInputs()
    , blendShapeOutputs()
    , animatedMapLods()
    , solvers( "solvers", GUCEF_DATATYPE_OBJECT )
    , blendShapeToMorph()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetRigLogic::GetJointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) jointOfOutput.size();
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::GetNeutralRotation( UInt32 joint, Float32 rotation[ 4 ] ) const
{GUCEF_TRACE;

    if ( neutralRotationsAreQuaternions )
    {
        if ( (size_t) joint * 4 + 3 >= neutralRotations.size() )
            return false;
        for ( UInt32 k=0; k<4; ++k )
            rotation[ k ] = neutralRotations[ (size_t) joint * 4 + k ];
        return true;
    }
    if ( (size_t) joint * 3 + 2 >= neutralRotations.size() )
        return false;
    EulerToQuaternion( &neutralRotations[ (size_t) joint * 3 ], rotationOrder, rotation );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    const UInt32 jointCount = GetJointCount();

    if ( !guiToRaw.HasConsistentSizes() || !rawToAnimatedMaps.HasConsistentSizes() )
    {
        problem = "conditional table: inputs, outputs, from, to, slope and cut have different sizes";
        return false;
    }
    for ( size_t i=0; i<guiToRaw.inputs.size(); ++i )
        if ( ( !guiControls.empty() && guiToRaw.inputs[ i ] >= guiControls.size() ) || ( !rawControls.empty() && guiToRaw.outputs[ i ] >= rawControls.size() ) )
        {
            problem = "guiToRaw: entry " + CORE::UInt32ToString( (UInt32) i ) + " refers beyond the " + CORE::UInt32ToString( (UInt32) guiControls.size() ) + " gui or " + CORE::UInt32ToString( (UInt32) rawControls.size() ) + " raw controls";
            return false;
        }
    for ( size_t i=0; i<rawToAnimatedMaps.inputs.size(); ++i )
        if ( ( !rawControls.empty() && rawToAnimatedMaps.inputs[ i ] >= rawControls.size() ) || ( !animatedMaps.empty() && rawToAnimatedMaps.outputs[ i ] >= animatedMaps.size() ) )
        {
            problem = "rawToAnimatedMaps: entry " + CORE::UInt32ToString( (UInt32) i ) + " refers beyond the " + CORE::UInt32ToString( (UInt32) rawControls.size() ) + " raw controls or " + CORE::UInt32ToString( (UInt32) animatedMaps.size() ) + " animated maps";
            return false;
        }
    if ( psdColumns.size() != psdRows.size() || psdValues.size() != psdRows.size() )
    {
        problem = "psd: " + CORE::UInt32ToString( (UInt32) psdRows.size() ) + " rows, " + CORE::UInt32ToString( (UInt32) psdColumns.size() ) + " columns and " + CORE::UInt32ToString( (UInt32) psdValues.size() ) + " values are not one size";
        return false;
    }
    for ( size_t i=0; i<psdRows.size(); ++i )
        if ( psdRows[ i ] >= psdCount )
        {
            problem = "psd: row " + CORE::UInt32ToString( psdRows[ i ] ) + " beyond the " + CORE::UInt32ToString( psdCount ) + " pose space deformers";
            return false;
        }

    if ( !neutralTranslations.empty() && neutralTranslations.size() != (size_t) jointCount * 3 )
    {
        problem = "neutralTranslations: " + CORE::UInt32ToString( (UInt32) neutralTranslations.size() ) + " values for " + CORE::UInt32ToString( jointCount ) + " joints, 3 each expected";
        return false;
    }
    const size_t rotationStride = neutralRotationsAreQuaternions ? 4 : 3;
    if ( !neutralRotations.empty() && neutralRotations.size() != (size_t) jointCount * rotationStride )
    {
        problem = "neutralRotations: " + CORE::UInt32ToString( (UInt32) neutralRotations.size() ) + " values for " + CORE::UInt32ToString( jointCount ) + " joints, " + CORE::UInt32ToString( (UInt32) rotationStride ) + " each expected";
        return false;
    }
    if ( !jointGroups.empty() && jointRows != (UInt32) ( (UInt64) jointCount * OutputsPerJoint ) )
    {
        problem = "jointRows: " + CORE::UInt32ToString( jointRows ) + " rows for " + CORE::UInt32ToString( jointCount ) + " joints, " + CORE::UInt32ToString( OutputsPerJoint ) + " each expected";
        return false;
    }
    for ( size_t g=0; g<jointGroups.size(); ++g )
    {
        const SJointGroup& group = jointGroups[ g ];
        const CORE::CString at = "joint group " + CORE::UInt32ToString( (UInt32) g ) + ": ";
        if ( group.values.size() != group.outputs.size() * group.inputs.size() )
        {
            problem = at + CORE::UInt32ToString( (UInt32) group.values.size() ) + " values for " + CORE::UInt32ToString( (UInt32) group.outputs.size() ) + " outputs x " + CORE::UInt32ToString( (UInt32) group.inputs.size() ) + " inputs";
            return false;
        }
        for ( size_t i=0; i<group.outputs.size(); ++i )
            if ( group.outputs[ i ] >= jointRows )
            {
                problem = at + "output " + CORE::UInt32ToString( group.outputs[ i ] ) + " beyond the " + CORE::UInt32ToString( jointRows ) + " rows";
                return false;
            }
        for ( size_t i=0; i<group.inputs.size(); ++i )
            if ( group.inputs[ i ] >= jointColumns )
            {
                problem = at + "input " + CORE::UInt32ToString( group.inputs[ i ] ) + " beyond the " + CORE::UInt32ToString( jointColumns ) + " columns";
                return false;
            }
        for ( size_t i=0; i<group.joints.size(); ++i )
            if ( group.joints[ i ] >= jointCount )
            {
                problem = at + "joint " + CORE::UInt32ToString( group.joints[ i ] ) + " beyond the " + CORE::UInt32ToString( jointCount ) + " joints";
                return false;
            }
    }
    if ( blendShapeInputs.size() != blendShapeOutputs.size() )
    {
        problem = "blend shapes: " + CORE::UInt32ToString( (UInt32) blendShapeInputs.size() ) + " inputs for " + CORE::UInt32ToString( (UInt32) blendShapeOutputs.size() ) + " outputs";
        return false;
    }
    for ( size_t i=0; i<blendShapeOutputs.size(); ++i )
        if ( !blendShapes.empty() && blendShapeOutputs[ i ] >= blendShapes.size() )
        {
            problem = "blend shapes: output " + CORE::UInt32ToString( blendShapeOutputs[ i ] ) + " beyond the " + CORE::UInt32ToString( (UInt32) blendShapes.size() ) + " blend shapes";
            return false;
        }
    if ( !blendShapeToMorph.empty() && blendShapeToMorph.size() != blendShapes.size() )
    {
        problem = "blendShapeToMorph: " + CORE::UInt32ToString( (UInt32) blendShapeToMorph.size() ) + " entries for " + CORE::UInt32ToString( (UInt32) blendShapes.size() ) + " blend shapes";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "name", name );
    node.SetAttribute( "skin", skin );
    C::WriteUInt32( node, "lodCount", lodCount, 0 );
    C::WriteStrings( node, "guiControls", guiControls );
    C::WriteStrings( node, "rawControls", rawControls );
    C::WriteStrings( node, "blendShapes", blendShapes );
    C::WriteStrings( node, "animatedMaps", animatedMaps );
    C::WriteUInt32s( node, "jointOfOutput", jointOfOutput );
    C::WriteBool( node, "neutralRotationsAreQuaternions", neutralRotationsAreQuaternions, false );
    C::WriteString( node, "rotationOrder", rotationOrder, "XYZ" );
    C::WriteUInt32( node, "psdCount", psdCount, 0 );
    C::WriteUInt32( node, "jointRows", jointRows, 0 );
    C::WriteUInt32( node, "jointColumns", jointColumns, 0 );
    C::WriteInt32s( node, "blendShapeToMorph", blendShapeToMorph );
    node.SetAttribute( "jointGroupCount", (UInt32) jointGroups.size() );
    node.SetAttribute( "psdEntryCount", (UInt32) psdRows.size() );
    node.SetAttribute( "guiToRawCount", (UInt32) guiToRaw.inputs.size() );
    node.SetAttribute( "rawToAnimatedMapCount", (UInt32) rawToAnimatedMaps.inputs.size() );
    node.SetAttribute( "blendShapeEntryCount", (UInt32) blendShapeInputs.size() );
    if ( !C::IsEmptyNode( solvers ) )
    {
        CORE::CDataNode* solversNode = node.AddChild( solvers );
        if ( GUCEF_NULL == solversNode )
            return false;
        solversNode->SetName( "solvers" );
    }
    if ( !C::IsEmptyNode( extras ) )
    {
        CORE::CDataNode* extrasNode = node.AddChild( extras );
        if ( GUCEF_NULL == extrasNode )
            return false;
        extrasNode->SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    name = C::ReadString( node, "name", CORE::CString::Empty );
    skin = C::ReadInt32( node, "skin", -1 );
    lodCount = C::ReadUInt32( node, "lodCount", 0 );
    C::ReadStrings( node, "guiControls", guiControls );
    C::ReadStrings( node, "rawControls", rawControls );
    C::ReadStrings( node, "blendShapes", blendShapes );
    C::ReadStrings( node, "animatedMaps", animatedMaps );
    C::ReadUInt32s( node, "jointOfOutput", jointOfOutput );
    neutralRotationsAreQuaternions = C::ReadBool( node, "neutralRotationsAreQuaternions", false );
    rotationOrder = C::ReadString( node, "rotationOrder", "XYZ" );
    psdCount = C::ReadUInt32( node, "psdCount", 0 );
    jointRows = C::ReadUInt32( node, "jointRows", 0 );
    jointColumns = C::ReadUInt32( node, "jointColumns", 0 );
    C::ReadInt32s( node, "blendShapeToMorph", blendShapeToMorph );
    jointGroups.assign( C::ReadUInt32( node, "jointGroupCount", 0 ), SJointGroup() );
    solvers = CORE::CDataNode( "solvers", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNode* solversNode = node.FindChild( "solvers" );
    if ( GUCEF_NULL != solversNode )
    {
        solvers = *solversNode;
        solvers.SetName( "solvers" );
    }
    extras = CORE::CDataNode( "extras", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        extras = *extrasNode;
        extras.SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant )
{GUCEF_TRACE;

    // the neutral pose
    for ( size_t i=0; i+2<neutralTranslations.size(); i+=3 )
    {
        const Float32 x = neutralTranslations[ i ], y = neutralTranslations[ i + 1 ], z = neutralTranslations[ i + 2 ];
        for ( UInt32 r=0; r<3; ++r )
            neutralTranslations[ i + r ] = scale * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z );
    }
    {
        const UInt32 jointCount = GetJointCount();
        TFloatVector converted;
        converted.reserve( (size_t) jointCount * 4 );
        for ( UInt32 j=0; j<jointCount; ++j )
        {
            Float32 q[ 4 ];
            if ( !GetNeutralRotation( j, q ) )
                break;
            const Float32 x = q[ 0 ], y = q[ 1 ], z = q[ 2 ];
            for ( UInt32 r=0; r<3; ++r )
                converted.push_back( determinant * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z ) );
            converted.push_back( q[ 3 ] );
        }
        if ( converted.size() == (size_t) jointCount * 4 && jointCount > 0 )
        {
            neutralRotations = converted;
            neutralRotationsAreQuaternions = true;
        }
    }

    // the joint matrix: the rows of the three outputs of a triple are recombined
    const bool diagonal = IsDiagonal( p );
    bool complete = true;
    for ( size_t g=0; g<jointGroups.size(); ++g )
    {
        SJointGroup& group = jointGroups[ g ];
        const size_t columns = group.inputs.size();
        if ( group.values.size() != group.outputs.size() * columns )
            continue;
        TFloatVector converted = group.values;
        GUCEF::map< UInt32, size_t > rowOfOutput;
        for ( size_t r=0; r<group.outputs.size(); ++r )
            rowOfOutput[ group.outputs[ r ] ] = r;
        for ( size_t r=0; r<group.outputs.size(); ++r )
        {
            const UInt32 output = group.outputs[ r ];
            const UInt32 joint = output / OutputsPerJoint;
            const UInt32 attribute = ( output % OutputsPerJoint ) / 3;
            const UInt32 component = output % 3;
            const UInt32 base = joint * OutputsPerJoint + attribute * 3;
            Float32 c[ 9 ];
            GetCoefficients( attribute, p, scale, determinant, c );

            size_t rows[ 3 ];
            bool present = true;
            for ( UInt32 k=0; k<3; ++k )
            {
                GUCEF::map< UInt32, size_t >::const_iterator found = rowOfOutput.find( base + k );
                if ( found == rowOfOutput.end() )
                    present = false;
                else
                    rows[ k ] = found->second;
            }
            if ( !present && !diagonal )
            {
                complete = false;
                continue;
            }
            for ( size_t column=0; column<columns; ++column )
            {
                Float32 value = 0.0f;
                for ( UInt32 k=0; k<3; ++k )
                {
                    const Float32 coefficient = c[ component * 3 + k ];
                    if ( 0.0f == coefficient )
                        continue;
                    if ( present )
                        value += coefficient * group.values[ rows[ k ] * columns + column ];
                    else if ( k == component )
                        value += coefficient * group.values[ r * columns + column ];
                }
                converted[ r * columns + column ] = value;
            }
        }
        group.values = converted;
    }
    if ( !complete )
        extras.SetAttribute( "spaceConversionIncomplete", true );
    return complete;
}

/*-------------------------------------------------------------------------*/

void
CAssetRigLogic::RemapJoints( const GUCEF::vector< Int32 >& jointMap )
{GUCEF_TRACE;

    for ( size_t j=0; j<jointOfOutput.size(); ++j )
    {
        if ( NoJoint == jointOfOutput[ j ] )
            continue;
        const Int32 joint = jointOfOutput[ j ] < jointMap.size() ? jointMap[ jointOfOutput[ j ] ] : -1;
        jointOfOutput[ j ] = joint < 0 ? NoJoint : (UInt32) joint;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
