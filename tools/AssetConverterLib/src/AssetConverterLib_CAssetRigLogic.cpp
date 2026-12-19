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

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#include "gucefANIMATION_CRigLogicRotation.h"
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */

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


/** Whether the columns of the column-major 3x3 matrix are orthonormal: a change of axes that keeps rotations rotations */
bool
IsOrthogonal( const Float32 p[ 9 ] )
{
    for ( UInt32 a=0; a<3; ++a )
        for ( UInt32 b=a; b<3; ++b )
        {
            const Float32 dot = p[ a * 3 ] * p[ b * 3 ] + p[ a * 3 + 1 ] * p[ b * 3 + 1 ] + p[ a * 3 + 2 ] * p[ b * 3 + 2 ];
            if ( fabsf( dot - ( a == b ? 1.0f : 0.0f ) ) > 1.0e-4f )
                return false;
        }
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

CAssetRigLogic::SRbfSolver::SRbfSolver( void )
    : name()
    , rawControls()
    , poses()
    , targetValues()
    , radius( 0.0f )
    , automaticRadius( false )
    , weightThreshold( 0.0f )
    , solverType( 0 )
    , distanceMethod( 0 )
    , normalizeMethod( 0 )
    , functionType( 0 )
    , twistAxis( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRigLogic::SRbfPose::SRbfPose( void )
    : name()
    , scale( 1.0f )
    , inputControls()
    , outputControls()
    , outputWeights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRigLogic::SRotationSetup::SRotationSetup( void )
    : twistAxis( 0 )
    , blendWeights()
    , outputJoints()
    , inputControls()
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
    , solverInputCount( 0 )
    , mlControls()
    , ml()
    , rbfPoseControls()
    , rbfSolvers()
    , rbfPoses()
    , rbfLodSolvers()
    , jointRotationRepresentations()
    , rotationSigns()
    , twists()
    , swings()
    , quaternionSpace()
    , quaternionSpaceDeterminant( 1.0f )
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

    // the Euler angles of the DNA in its sequence and with its signs, then into the axes of the scene
    static const Float32 plain[ 3 ] = { 1.0f, 1.0f, 1.0f };
    UInt32 sequence = 0;
    ANIMATION::CRigLogicRotation::SequenceFromName( rotationOrder.C_String(), sequence );
    const Float32* degrees = &neutralRotations[ (size_t) joint * 3 ];
    const Float32 radians[ 3 ] = { degrees[ 0 ] * 0.017453292519943295f, degrees[ 1 ] * 0.017453292519943295f, degrees[ 2 ] * 0.017453292519943295f };
    ANIMATION::CRigLogicRotation::FromEuler( radians, sequence, rotationSigns.size() == 3 ? &rotationSigns[ 0 ] : plain, rotation );
    if ( quaternionSpace.size() == 9 )
        ANIMATION::CRigLogicRotation::ConvertSpace( rotation, &quaternionSpace[ 0 ], quaternionSpaceDeterminant, rotation );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::SetNeutralRotation( UInt32 joint, const Float32 rotation[ 4 ] )
{GUCEF_TRACE;

    if ( neutralRotationsAreQuaternions )
    {
        if ( (size_t) joint * 4 + 3 >= neutralRotations.size() )
            return false;
        for ( UInt32 k=0; k<4; ++k )
            neutralRotations[ (size_t) joint * 4 + k ] = rotation[ k ];
        return true;
    }
    if ( (size_t) joint * 3 + 2 >= neutralRotations.size() )
        return false;

    // back into the axes of the DNA: the space is orthogonal, so its inverse is the transpose
    Float32 inDna[ 4 ] = { rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], rotation[ 3 ] };
    if ( quaternionSpace.size() == 9 )
    {
        Float32 transposed[ 9 ];
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<3; ++c )
                transposed[ r + 3 * c ] = quaternionSpace[ c + 3 * r ];
        ANIMATION::CRigLogicRotation::ConvertSpace( rotation, transposed, quaternionSpaceDeterminant, inDna );
    }
    static const Float32 plain[ 3 ] = { 1.0f, 1.0f, 1.0f };
    UInt32 sequence = 0;
    ANIMATION::CRigLogicRotation::SequenceFromName( rotationOrder.C_String(), sequence );
    Float32 radians[ 3 ];
    ANIMATION::CRigLogicRotation::ToEuler( inDna, sequence, rotationSigns.size() == 3 ? &rotationSigns[ 0 ] : plain, radians );
    for ( UInt32 a=0; a<3; ++a )
        neutralRotations[ (size_t) joint * 3 + a ] = radians[ a ] * 57.295779513082321f;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigLogic::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    const UInt32 jointCount = GetJointCount();

    if ( !jointRotationRepresentations.empty() && jointRotationRepresentations.size() != jointCount )
    {
        problem = "jointRotationRepresentations: " + CORE::UInt32ToString( (UInt32) jointRotationRepresentations.size() ) + " entries for " + CORE::UInt32ToString( jointCount ) + " joints";
        return false;
    }
    if ( !rotationSigns.empty() && rotationSigns.size() != 3 )
    {
        problem = "rotationSigns: 3 values are needed";
        return false;
    }
    if ( !quaternionSpace.empty() && quaternionSpace.size() != 9 )
    {
        problem = "quaternionSpace: 9 values are needed";
        return false;
    }

    if ( !guiToRaw.HasConsistentSizes() || !rawToAnimatedMaps.HasConsistentSizes() )
    {
        problem = "conditional table: inputs, outputs, from, to, slope and cut have different sizes";
        return false;
    }
    const UInt32 inputCount = (UInt32) rawControls.size() + psdCount + solverInputCount;
    for ( size_t i=0; i<guiToRaw.inputs.size(); ++i )
        if ( ( !guiControls.empty() && guiToRaw.inputs[ i ] >= guiControls.size() ) || ( !rawControls.empty() && guiToRaw.outputs[ i ] >= rawControls.size() ) )
        {
            problem = "guiToRaw: entry " + CORE::UInt32ToString( (UInt32) i ) + " refers beyond the " + CORE::UInt32ToString( (UInt32) guiControls.size() ) + " gui or " + CORE::UInt32ToString( (UInt32) rawControls.size() ) + " raw controls";
            return false;
        }
    for ( size_t i=0; i<rawToAnimatedMaps.inputs.size(); ++i )
        if ( ( !rawControls.empty() && rawToAnimatedMaps.inputs[ i ] >= inputCount ) || ( !animatedMaps.empty() && rawToAnimatedMaps.outputs[ i ] >= animatedMaps.size() ) )
        {
            problem = "rawToAnimatedMaps: entry " + CORE::UInt32ToString( (UInt32) i ) + " refers beyond the " + CORE::UInt32ToString( inputCount ) + " inputs (raw controls, PSDs, solver inputs) or " + CORE::UInt32ToString( (UInt32) animatedMaps.size() ) + " animated maps";
            return false;
        }
    if ( psdColumns.size() != psdRows.size() || psdValues.size() != psdRows.size() )
    {
        problem = "psd: " + CORE::UInt32ToString( (UInt32) psdRows.size() ) + " rows, " + CORE::UInt32ToString( (UInt32) psdColumns.size() ) + " columns and " + CORE::UInt32ToString( (UInt32) psdValues.size() ) + " values are not one size";
        return false;
    }
    // a row of the PSD matrix is the index of a PSD (its input index in the behaviour is the raw control count plus that index); a column is any input
    for ( size_t i=0; i<psdRows.size(); ++i )
    {
        if ( psdRows[ i ] >= psdCount )
        {
            problem = "psd: row " + CORE::UInt32ToString( psdRows[ i ] ) + " beyond the " + CORE::UInt32ToString( psdCount ) + " pose space deformers";
            return false;
        }
        if ( !rawControls.empty() && psdColumns[ i ] >= inputCount )
        {
            problem = "psd: column " + CORE::UInt32ToString( psdColumns[ i ] ) + " beyond the " + CORE::UInt32ToString( inputCount ) + " inputs";
            return false;
        }
        if ( !rawControls.empty() && psdColumns[ i ] >= rawControls.size() && psdColumns[ i ] < rawControls.size() + psdCount )
        {
            problem = "psd: column " + CORE::UInt32ToString( psdColumns[ i ] ) + " is a PSD value, a column reads a raw control or a solver input";
            return false;
        }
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
            if ( group.inputs[ i ] >= jointColumns && ( rawControls.empty() || group.inputs[ i ] >= inputCount ) )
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
    if ( ( !mlControls.empty() || !rbfPoseControls.empty() ) && mlControls.size() + rbfPoseControls.size() != solverInputCount )
    {
        problem = "solver inputs: " + CORE::UInt32ToString( (UInt32) mlControls.size() ) + " machine learned controls and " + CORE::UInt32ToString( (UInt32) rbfPoseControls.size() ) + " pose controls for " + CORE::UInt32ToString( solverInputCount ) + " solver inputs";
        return false;
    }
    for ( size_t s=0; s<rbfSolvers.size(); ++s )
    {
        const SRbfSolver& solver = rbfSolvers[ s ];
        const CORE::CString at = "RBF solver " + CORE::UInt32ToString( (UInt32) s ) + ": ";
        if ( solver.targetValues.size() != solver.poses.size() * solver.rawControls.size() )
        {
            problem = at + CORE::UInt32ToString( (UInt32) solver.targetValues.size() ) + " target values for " + CORE::UInt32ToString( (UInt32) solver.poses.size() ) + " poses x " + CORE::UInt32ToString( (UInt32) solver.rawControls.size() ) + " controls";
            return false;
        }
        if ( solver.solverType > 1 || solver.distanceMethod > 3 || solver.normalizeMethod > 1 || solver.functionType > 4 || solver.twistAxis > 2 )
        {
            problem = at + "a method, function or axis number that is not defined";
            return false;
        }
        for ( size_t i=0; i<solver.rawControls.size(); ++i )
            if ( !rawControls.empty() && solver.rawControls[ i ] >= rawControls.size() )
            {
                problem = at + "raw control " + CORE::UInt32ToString( solver.rawControls[ i ] ) + " beyond the " + CORE::UInt32ToString( (UInt32) rawControls.size() ) + " raw controls";
                return false;
            }
        for ( size_t i=0; i<solver.poses.size(); ++i )
            if ( solver.poses[ i ] >= rbfPoses.size() )
            {
                problem = at + "pose " + CORE::UInt32ToString( solver.poses[ i ] ) + " beyond the " + CORE::UInt32ToString( (UInt32) rbfPoses.size() ) + " poses";
                return false;
            }
    }
    for ( size_t p=0; p<rbfPoses.size(); ++p )
    {
        const SRbfPose& pose = rbfPoses[ p ];
        const CORE::CString at = "RBF pose " + CORE::UInt32ToString( (UInt32) p ) + ": ";
        if ( pose.outputControls.size() != pose.outputWeights.size() )
        {
            problem = at + CORE::UInt32ToString( (UInt32) pose.outputControls.size() ) + " output controls for " + CORE::UInt32ToString( (UInt32) pose.outputWeights.size() ) + " output weights";
            return false;
        }
        for ( size_t i=0; i<pose.inputControls.size(); ++i )
            if ( !rawControls.empty() && pose.inputControls[ i ] >= rawControls.size() )
            {
                problem = at + "input control " + CORE::UInt32ToString( pose.inputControls[ i ] ) + " beyond the " + CORE::UInt32ToString( (UInt32) rawControls.size() ) + " raw controls";
                return false;
            }
        for ( size_t i=0; i<pose.outputControls.size(); ++i )
            if ( !rawControls.empty() && ( pose.outputControls[ i ] < rawControls.size() + psdCount || pose.outputControls[ i ] >= inputCount ) )
            {
                problem = at + "output control " + CORE::UInt32ToString( pose.outputControls[ i ] ) + " is no solver input (" + CORE::UInt32ToString( (UInt32) rawControls.size() + psdCount ) + " to " + CORE::UInt32ToString( inputCount ) + ")";
                return false;
            }
    }
    for ( size_t l=0; l<rbfLodSolvers.size(); ++l )
        for ( size_t i=0; i<rbfLodSolvers[ l ].size(); ++i )
            if ( rbfLodSolvers[ l ][ i ] >= rbfSolvers.size() )
            {
                problem = "RBF solvers of level " + CORE::UInt32ToString( (UInt32) l ) + ": solver " + CORE::UInt32ToString( rbfLodSolvers[ l ][ i ] ) + " beyond the " + CORE::UInt32ToString( (UInt32) rbfSolvers.size() ) + " solvers";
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
    C::WriteUInt32( node, "solverInputCount", solverInputCount, 0 );
    C::WriteUInt32( node, "jointRows", jointRows, 0 );
    C::WriteUInt32( node, "jointColumns", jointColumns, 0 );
    C::WriteInt32s( node, "blendShapeToMorph", blendShapeToMorph );
    C::WriteStrings( node, "mlControls", mlControls );
    ml.Serialize( node );
    C::WriteStrings( node, "rbfPoseControls", rbfPoseControls );
    if ( !rbfSolvers.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "rbfSolvers", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<rbfSolvers.size(); ++s )
        {
            const SRbfSolver& solver = rbfSolvers[ s ];
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            C::WriteString( *entry, "name", solver.name, CORE::CString::Empty );
            C::WriteUInt32( *entry, "rawControlCount", (UInt32) solver.rawControls.size(), 0 );
            C::WriteUInt32( *entry, "poseCount", (UInt32) solver.poses.size(), 0 );
            C::WriteFloat( *entry, "radius", solver.radius, 0.0f );
            C::WriteBool( *entry, "automaticRadius", solver.automaticRadius, false );
            C::WriteFloat( *entry, "weightThreshold", solver.weightThreshold, 0.0f );
            C::WriteUInt32( *entry, "solverType", solver.solverType, 0 );
            C::WriteUInt32( *entry, "distanceMethod", solver.distanceMethod, 0 );
            C::WriteUInt32( *entry, "normalizeMethod", solver.normalizeMethod, 0 );
            C::WriteUInt32( *entry, "functionType", solver.functionType, 0 );
            C::WriteUInt32( *entry, "twistAxis", solver.twistAxis, 0 );
        }
    }
    if ( !rbfPoses.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "rbfPoses", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<rbfPoses.size(); ++p )
        {
            const SRbfPose& pose = rbfPoses[ p ];
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            C::WriteString( *entry, "name", pose.name, CORE::CString::Empty );
            C::WriteFloat( *entry, "scale", pose.scale, 1.0f );
            C::WriteUInt32( *entry, "inputControlCount", (UInt32) pose.inputControls.size(), 0 );
            C::WriteUInt32( *entry, "outputControlCount", (UInt32) pose.outputControls.size(), 0 );
        }
    }
    if ( !rbfLodSolvers.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "rbfLodSolvers", GUCEF_DATATYPE_ARRAY );
        for ( size_t l=0; l<rbfLodSolvers.size(); ++l )
        {
            GUCEF::vector< UInt32 > wide( rbfLodSolvers[ l ].begin(), rbfLodSolvers[ l ].end() );
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            C::WriteUInt32s( *entry, "solvers", wide );
        }
    }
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
    solverInputCount = C::ReadUInt32( node, "solverInputCount", 0 );
    jointRows = C::ReadUInt32( node, "jointRows", 0 );
    jointColumns = C::ReadUInt32( node, "jointColumns", 0 );
    C::ReadInt32s( node, "blendShapeToMorph", blendShapeToMorph );
    C::ReadStrings( node, "mlControls", mlControls );
    CORE::CString mlProblem;
    if ( !ml.Deserialize( node, mlProblem ) )
        return false;
    C::ReadStrings( node, "rbfPoseControls", rbfPoseControls );
    rbfSolvers.clear();
    rbfPoses.clear();
    rbfLodSolvers.clear();
    const CORE::CDataNode* solverList = node.FindChild( "rbfSolvers" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL == solverList ? GUCEF_NULL : solverList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        SRbfSolver solver;
        solver.name = C::ReadString( *entry, "name", CORE::CString::Empty );
        solver.rawControls.resize( C::ReadUInt32( *entry, "rawControlCount", 0 ) );
        solver.poses.resize( C::ReadUInt32( *entry, "poseCount", 0 ) );
        solver.radius = C::ReadFloat( *entry, "radius", 0.0f );
        solver.automaticRadius = C::ReadBool( *entry, "automaticRadius", false );
        solver.weightThreshold = C::ReadFloat( *entry, "weightThreshold", 0.0f );
        solver.solverType = (UInt16) C::ReadUInt32( *entry, "solverType", 0 );
        solver.distanceMethod = (UInt16) C::ReadUInt32( *entry, "distanceMethod", 0 );
        solver.normalizeMethod = (UInt16) C::ReadUInt32( *entry, "normalizeMethod", 0 );
        solver.functionType = (UInt16) C::ReadUInt32( *entry, "functionType", 0 );
        solver.twistAxis = (UInt16) C::ReadUInt32( *entry, "twistAxis", 0 );
        rbfSolvers.push_back( solver );
    }
    const CORE::CDataNode* poseList = node.FindChild( "rbfPoses" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL == poseList ? GUCEF_NULL : poseList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        SRbfPose pose;
        pose.name = C::ReadString( *entry, "name", CORE::CString::Empty );
        pose.scale = C::ReadFloat( *entry, "scale", 1.0f );
        pose.inputControls.resize( C::ReadUInt32( *entry, "inputControlCount", 0 ) );
        pose.outputControls.resize( C::ReadUInt32( *entry, "outputControlCount", 0 ) );
        pose.outputWeights.resize( pose.outputControls.size() );
        rbfPoses.push_back( pose );
    }
    const CORE::CDataNode* lodList = node.FindChild( "rbfLodSolvers" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL == lodList ? GUCEF_NULL : lodList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        GUCEF::vector< UInt32 > wide;
        C::ReadUInt32s( *entry, "solvers", wide );
        rbfLodSolvers.push_back( TUInt16Vector( wide.begin(), wide.end() ) );
    }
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
CAssetRigLogic::TakeArrays( const CAssetRigLogic& source )
{GUCEF_TRACE;

    if ( source.jointGroups.size() != jointGroups.size() || source.rbfSolvers.size() != rbfSolvers.size() || source.rbfPoses.size() != rbfPoses.size() )
        return false;
    neutralTranslations = source.neutralTranslations;
    neutralRotations = source.neutralRotations;
    guiToRaw = source.guiToRaw;
    rawToAnimatedMaps = source.rawToAnimatedMaps;
    psdRows = source.psdRows;
    psdColumns = source.psdColumns;
    psdValues = source.psdValues;
    blendShapeLods = source.blendShapeLods;
    blendShapeInputs = source.blendShapeInputs;
    blendShapeOutputs = source.blendShapeOutputs;
    animatedMapLods = source.animatedMapLods;
    jointGroups = source.jointGroups;
    jointRotationRepresentations = source.jointRotationRepresentations;
    rotationSigns = source.rotationSigns;
    twists = source.twists;
    swings = source.swings;
    quaternionSpace = source.quaternionSpace;
    quaternionSpaceDeterminant = source.quaternionSpaceDeterminant;
    for ( size_t s=0; s<rbfSolvers.size(); ++s )
    {
        rbfSolvers[ s ].rawControls = source.rbfSolvers[ s ].rawControls;
        rbfSolvers[ s ].poses = source.rbfSolvers[ s ].poses;
        rbfSolvers[ s ].targetValues = source.rbfSolvers[ s ].targetValues;
    }
    for ( size_t p=0; p<rbfPoses.size(); ++p )
    {
        rbfPoses[ p ].inputControls = source.rbfPoses[ p ].inputControls;
        rbfPoses[ p ].outputControls = source.rbfPoses[ p ].outputControls;
        rbfPoses[ p ].outputWeights = source.rbfPoses[ p ].outputWeights;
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
    // the ML joints add translation and scale values in the axes of the DNA: they go through the same conversion as the joint matrix rows,
    // composed with an earlier one
    if ( !ml.jointInputs.empty() )
    {
        Float32 previous[ 9 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1 };
        if ( ml.outputSpace.size() == 9 )
            for ( UInt32 i=0; i<9; ++i )
                previous[ i ] = ml.outputSpace[ i ];
        ml.outputSpace.resize( 9 );
        for ( UInt32 col=0; col<3; ++col )
            for ( UInt32 row=0; row<3; ++row )
                ml.outputSpace[ col * 3 + row ] = p[ 0 * 3 + row ] * previous[ col * 3 + 0 ] + p[ 1 * 3 + row ] * previous[ col * 3 + 1 ] + p[ 2 * 3 + row ] * previous[ col * 3 + 2 ];
        ml.outputTranslationScale *= scale;
    }

    // rotations only convert through an orthogonal P; another P (a shear or a scale of one axis) has no rotation form: the rotations stay as they are
    const bool orthogonal = IsOrthogonal( p );

    // the neutral rotations: Euler angles stay in the axes of the DNA (the rotation they make is converted through quaternionSpace),
    // quaternions are converted here
    if ( orthogonal && neutralRotationsAreQuaternions )
        for ( size_t i=0; i+3<neutralRotations.size(); i+=4 )
            ANIMATION::CRigLogicRotation::ConvertSpace( &neutralRotations[ i ], p, determinant, &neutralRotations[ i ] );

    // the rotations of all joints: the rotation that the Euler angles or the quaternion make in the axes of the DNA has the vector part
    // determinant * P * vector part in the axes of the scene, composed with an earlier conversion. Euler angles of different axes do not
    // add in another set of axes, so the rotation rows of the joint matrix and the Euler neutral rotations stay as they are
    if ( orthogonal )
    {
        Float32 previous[ 9 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1 };
        if ( quaternionSpace.size() == 9 )
            for ( UInt32 i=0; i<9; ++i )
                previous[ i ] = quaternionSpace[ i ] * quaternionSpaceDeterminant;
        quaternionSpace.resize( 9 );
        for ( UInt32 col=0; col<3; ++col )
            for ( UInt32 row=0; row<3; ++row )
                quaternionSpace[ col * 3 + row ] = p[ 0 * 3 + row ] * previous[ col * 3 + 0 ] + p[ 1 * 3 + row ] * previous[ col * 3 + 1 ] + p[ 2 * 3 + row ] * previous[ col * 3 + 2 ];
        quaternionSpaceDeterminant = determinant;
    }

    // the joint matrix: the rows of the three outputs of a triple are recombined
    const bool diagonal = IsDiagonal( p );
    bool complete = orthogonal;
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
            if ( 1 == attribute )
                continue;   // the rotation rows stay in the axes of the DNA, the rotation that they make is converted through quaternionSpace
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
