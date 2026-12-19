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
#include <algorithm>

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#include "gucefANIMATION_CRigLogicRotation.h"
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */

#include "gucefANIMATION_CRigLogicMlJoints.h"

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

const Float32 DegreesPerRadian = 57.29577951308232f;
const Float32 RadiansPerDegree = 0.017453292519943295f;

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const CORE::CString& why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The unit vector of a DNA Direction number (0 left, 1 right, 2 up, 3 down, 4 front, 5 back) as tdm::impl::axis_vector gives it */
void
AxisVector( UInt16 direction, Float32* v )
{GUCEF_TRACE;
    v[ 0 ] = v[ 1 ] = v[ 2 ] = 0.0f;
    if ( direction < 6 )
        v[ direction / 2 ] = ( 0 == direction || 3 == direction || 5 == direction ) ? -1.0f : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
SortUnique( D::TUInt16Vector& values )
{GUCEF_TRACE;
    std::sort( values.begin(), values.end() );
    values.erase( std::unique( values.begin(), values.end() ), values.end() );
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigLogicMlJoints::CRigLogicMlJoints( void )
    : m_lods()
    , m_sourceSequence( 0 )
    , m_destinationSequence( 0 )
    , m_toRadians( RadiansPerDegree )
    , m_quaternionValues( false )
    , m_converted( false )
{GUCEF_TRACE;
    for ( UInt32 i=0; i<9; ++i )
        m_changeOfBasis[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
    for ( UInt32 i=0; i<3; ++i )
        m_sourceSigns[ i ] = m_destinationSigns[ i ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlJoints::GetChangeOfBasis( const UInt16* source, const UInt16* destination, Float32* c )
{GUCEF_TRACE;
    // C = B_src * B_dst^T with the axes as the rows of B
    for ( UInt32 r=0; r<3; ++r )
    {
        Float32 s[ 3 ];
        AxisVector( source[ r ], s );
        for ( UInt32 k=0; k<3; ++k )
        {
            Float32 d[ 3 ];
            AxisVector( destination[ k ], d );
            c[ r * 3 + k ] = s[ 0 ] * d[ 0 ] + s[ 1 ] * d[ 1 ] + s[ 2 ] * d[ 2 ];
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlJoints::ConvertRotation( const Float32* euler, const Float32* c, UInt32 sourceSequence, const Float32* sourceSigns,
                                    UInt32 destinationSequence, const Float32* destinationSigns, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // R' = C^T R C (row vectors) is the rotation whose quaternion has the vector part det( C ) * C^T * v; the row-major array of C is
    // the column-major array of C^T
    const Float32 determinant = c[ 0 ] * ( c[ 4 ] * c[ 8 ] - c[ 5 ] * c[ 7 ] ) - c[ 1 ] * ( c[ 3 ] * c[ 8 ] - c[ 5 ] * c[ 6 ] ) + c[ 2 ] * ( c[ 3 ] * c[ 7 ] - c[ 4 ] * c[ 6 ] );
    Float32 q[ 4 ];
    CRigLogicRotation::FromEuler( euler, sourceSequence, sourceSigns, q );
    CRigLogicRotation::ConvertSpace( q, c, determinant < 0.0f ? -1.0f : 1.0f, q );
    CRigLogicRotation::ToEuler( q, destinationSequence, destinationSigns, out );
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicMlJoints::Setup( const CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;
    m_lods.clear();
    const D::SContent& c = definition.GetContent();
    const D::SMlBehavior& ml = c.ml;
    const size_t inputCount = c.rawControls.size() + c.psdCount + c.solverInputCount;
    const UInt32 jointCount = definition.GetJointCount();

    // the parameters: the rotation type of the first pair that names a known one, the axes and signs of the last pair, the sequence of the first
    const size_t pairs = ml.jointParameterKeys.size() < ml.jointParameterValues.size() ? ml.jointParameterKeys.size() : ml.jointParameterValues.size();
    bool typeFound = false, sequenceFound = false;
    bool present[ 10 ] = { false, false, false, false, false, false, false, false, false, false };
    UInt16 axes[ 3 ] = { 0, 2, 4 };
    m_quaternionValues = false;
    m_sourceSequence = 0;
    for ( UInt32 i=0; i<3; ++i )
        m_sourceSigns[ i ] = 1.0f;
    for ( size_t i=0; i<pairs; ++i )
    {
        const UInt16 key = ml.jointParameterKeys[ i ];
        const UInt16 value = ml.jointParameterValues[ i ];
        if ( key < 10 )
            present[ key ] = true;
        if ( D::MLJOINTPARAMETER_ROTATIONTYPE == key && !typeFound && value <= D::ROTATION_QUATERNION )
        {
            m_quaternionValues = D::ROTATION_QUATERNION == value;
            typeFound = true;
        }
        else if ( key >= D::MLJOINTPARAMETER_AXISX && key <= D::MLJOINTPARAMETER_AXISZ )
        {
            if ( value > 5 )
                return Fail( problem, "a machine learned joint parameter names the axis direction " + CORE::UInt32ToString( value ) + ", which is not a DNA direction" );
            axes[ key - D::MLJOINTPARAMETER_AXISX ] = value;
        }
        else if ( key >= D::MLJOINTPARAMETER_ROTATIONSIGNX && key <= D::MLJOINTPARAMETER_ROTATIONSIGNZ )
            m_sourceSigns[ key - D::MLJOINTPARAMETER_ROTATIONSIGNX ] = 1 == value ? 1.0f : -1.0f;
        else if ( D::MLJOINTPARAMETER_ROTATIONSEQUENCE == key && !sequenceFound )
        {
            if ( value >= CRigLogicRotation::SequenceCount )
                return Fail( problem, "a machine learned joint parameter names the rotation sequence " + CORE::UInt32ToString( value ) + ", which is not a DNA rotation sequence" );
            m_sourceSequence = value;
            sequenceFound = true;
        }
    }
    const bool specified = present[ 3 ] && present[ 4 ] && present[ 5 ] && present[ 6 ] && present[ 7 ] && present[ 8 ] && present[ 9 ];

    if ( !ml.outputSpace.empty() && 9 != ml.outputSpace.size() )
        return Fail( problem, "the output space of the machine learned joints is not a 3x3 matrix" );
    if ( !ml.coordinateSystem.empty() && 3 != ml.coordinateSystem.size() )
        return Fail( problem, "the coordinate system of the machine learned joints does not hold 3 directions" );
    for ( size_t i=0; i<ml.coordinateSystem.size(); ++i )
        if ( ml.coordinateSystem[ i ] > 5 )
            return Fail( problem, "the coordinate system of the machine learned joints names a direction that is not a DNA direction" );
    const UInt16 rigAxes[ 3 ] = { ml.coordinateSystem.empty() ? (UInt16) 0 : ml.coordinateSystem[ 0 ], ml.coordinateSystem.empty() ? (UInt16) 2 : ml.coordinateSystem[ 1 ], ml.coordinateSystem.empty() ? (UInt16) 4 : ml.coordinateSystem[ 2 ] };
    m_destinationSequence = definition.GetRotationSequence();
    for ( UInt32 i=0; i<3; ++i )
        m_destinationSigns[ i ] = c.rotationSigns.size() == 3 ? c.rotationSigns[ i ] : 1.0f;
    if ( specified )
        GetChangeOfBasis( axes, rigAxes, m_changeOfBasis );
    else
    {
        for ( UInt32 i=0; i<9; ++i )
            m_changeOfBasis[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
        m_sourceSequence = m_destinationSequence;
        for ( UInt32 i=0; i<3; ++i )
            m_sourceSigns[ i ] = m_destinationSigns[ i ];
    }
    m_converted = false;
    for ( UInt32 i=0; i<9; ++i )
        m_converted = m_converted || m_changeOfBasis[ i ] != ( 0 == i % 4 ? 1.0f : 0.0f );
    m_converted = m_converted || m_sourceSequence != m_destinationSequence;
    for ( UInt32 i=0; i<3; ++i )
        m_converted = m_converted || m_sourceSigns[ i ] != m_destinationSigns[ i ];
    m_toRadians = ml.rotationsInRadians ? 1.0f : RadiansPerDegree;

    const UInt32 rotationSpan = m_quaternionValues ? 4 : 3;
    const UInt32 attributeCount = 3 + rotationSpan + 3;
    const size_t count = ml.jointInputs.size() < ml.jointOutputs.size() ? ml.jointInputs.size() : ml.jointOutputs.size();
    for ( size_t i=0; i<count; ++i )
    {
        const UInt32 joint = ml.jointOutputs[ i ] / attributeCount;
        if ( joint >= jointCount || ( joint + 1 ) * D::OutputsPerJoint > c.jointRows )
            return Fail( problem, "a machine learned joint attribute names joint " + CORE::UInt32ToString( joint ) + ", beyond the joints" );
        if ( ml.jointInputs[ i ] >= inputCount )
            return Fail( problem, "a machine learned joint attribute reads an input beyond the inputs" );
    }
    for ( size_t l=0; l<ml.lodJoints.size(); ++l )
        for ( size_t j=0; j<ml.lodJoints[ l ].size(); ++j )
            if ( ml.lodJoints[ l ][ j ] >= jointCount )
                return Fail( problem, "a machine learned LOD joint list names a joint beyond the joints" );
    if ( 0 == count )
        return true;

    const UInt32 lodCount = c.lodCount > 0 ? c.lodCount : 1;
    m_lods.resize( lodCount );
    for ( UInt32 lod=0; lod<lodCount; ++lod )
    {
        SLod& out = m_lods[ lod ];
        const TUInt16Vector* joints = ml.lodJoints.empty() ? GUCEF_NULL : &ml.lodJoints[ lod < ml.lodJoints.size() ? lod : ml.lodJoints.size() - 1 ];
        for ( size_t i=0; i<count; ++i )
        {
            const UInt16 input = ml.jointInputs[ i ];
            const UInt32 joint = ml.jointOutputs[ i ] / attributeCount;
            const UInt32 attribute = ml.jointOutputs[ i ] % attributeCount;
            if ( GUCEF_NULL != joints && joints->end() == std::find( joints->begin(), joints->end(), (UInt16) joint ) )
                continue;
            if ( attribute >= 3 && attribute < 3 + rotationSpan )
            {
                // one rotation per joint: the first attribute the list names gives the first input
                size_t r = 0;
                while ( r < out.rotations.size() && out.rotations[ r ].joint != joint )
                    ++r;
                if ( r < out.rotations.size() )
                    continue;
                SRotation rotation;
                rotation.input = input;
                rotation.joint = joint;
                const bool quaternionJoint = definition.IsJointRotationQuaternion( joint );
                if ( quaternionJoint )
                    rotation.adapter = (UInt16) ( m_quaternionValues ? ADAPTER_QUATERNION_TO_QUATERNION : ADAPTER_EULER_TO_QUATERNION );
                else if ( m_quaternionValues )
                    rotation.adapter = (UInt16) ADAPTER_QUATERNION_TO_EULER;
                else
                    return Fail( problem, "the machine learned rotation of joint " + CORE::UInt32ToString( joint ) + " is Euler angles into a joint with Euler angles, which "
                                          "the public RigLogic source does not define (its quaternion adapter reads 4 values of a 3 value attribute)" );
                if ( (size_t) input + rotationSpan > inputCount )
                    return Fail( problem, "the machine learned rotation of joint " + CORE::UInt32ToString( joint ) + " reads inputs beyond the inputs" );
                out.rotations.push_back( rotation );
            }
            else
            {
                // the translation or scale value adds to the outputs of the joint in the axes of the scene: P column 'axis'
                const bool translation = attribute < 3;
                const UInt32 axis = translation ? attribute : attribute - ( 3 + rotationSpan );
                const UInt32 base = joint * D::OutputsPerJoint + ( translation ? 0 : 6 );
                for ( UInt32 k=0; k<3; ++k )
                {
                    const Float32 entry = 9 == ml.outputSpace.size() ? ml.outputSpace[ axis * 3 + k ] : ( k == axis ? 1.0f : 0.0f );
                    if ( 0.0f == entry )
                        continue;
                    out.inputs.push_back( input );
                    out.outputs.push_back( base + k );
                    out.factors.push_back( translation ? ml.outputTranslationScale * entry : 1.0f );
                }
                if ( specified && ( 0 == attribute || 3 + rotationSpan == attribute ) )
                {
                    if ( (size_t) input + 3 > inputCount )
                        return Fail( problem, "a machine learned joint translation or scale reads inputs beyond the inputs" );
                    ( 0 == attribute ? out.translationBases : out.scaleBases ).push_back( input );
                }
            }
        }
        if ( specified )
        {
            for ( size_t r=0; r<out.rotations.size(); ++r )
                out.rotationBases.push_back( out.rotations[ r ].input );
            SortUnique( out.translationBases );
            SortUnique( out.rotationBases );
            SortUnique( out.scaleBases );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicMlJoints::IsEmpty( void ) const
{GUCEF_TRACE;
    return m_lods.empty();
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlJoints::ConvertInputs( Float32* inputs, const SLod& lod ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32* c = m_changeOfBasis;
    for ( size_t i=0; i<lod.translationBases.size(); ++i )
    {
        Float32* v = &inputs[ lod.translationBases[ i ] ];
        const Float32 x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];
        for ( UInt32 k=0; k<3; ++k )
            v[ k ] = x * c[ k ] + y * c[ 3 + k ] + z * c[ 6 + k ];
    }
    for ( size_t i=0; i<lod.rotationBases.size(); ++i )
    {
        Float32* v = &inputs[ lod.rotationBases[ i ] ];
        if ( m_quaternionValues )
        {
            Float32 q[ 4 ], euler[ 3 ];
            CRigLogicRotation::Normalize( v, q );
            CRigLogicRotation::ToEuler( q, m_sourceSequence, m_sourceSigns, euler );
            ConvertRotation( euler, c, m_sourceSequence, m_sourceSigns, m_destinationSequence, m_destinationSigns, euler );
            CRigLogicRotation::FromEuler( euler, m_destinationSequence, m_destinationSigns, v );
        }
        else
        {
            Float32 euler[ 3 ] = { v[ 0 ] * m_toRadians, v[ 1 ] * m_toRadians, v[ 2 ] * m_toRadians };
            ConvertRotation( euler, c, m_sourceSequence, m_sourceSigns, m_destinationSequence, m_destinationSigns, euler );
            for ( UInt32 k=0; k<3; ++k )
                v[ k ] = euler[ k ] / m_toRadians;
        }
    }
    for ( size_t i=0; i<lod.scaleBases.size(); ++i )
    {
        // the scale values are signed deltas: the axes are permuted by |C|, each component keeps its sign
        Float32* v = &inputs[ lod.scaleBases[ i ] ];
        const Float32 x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];
        for ( UInt32 k=0; k<3; ++k )
            v[ k ] = x * fabsf( c[ k ] ) + y * fabsf( c[ 3 + k ] ) + z * fabsf( c[ 6 + k ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigLogicMlJoints::Evaluate( Float32* inputs, Float32* jointDeltas, Float32* jointRotations, UInt32 lod ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_lods.empty() )
        return;
    const SLod& at = m_lods[ lod < m_lods.size() ? lod : m_lods.size() - 1 ];
    if ( m_converted )
        ConvertInputs( inputs, at );

    for ( size_t i=0; i<at.inputs.size(); ++i )
        jointDeltas[ at.outputs[ i ] ] += at.factors[ i ] * inputs[ at.inputs[ i ] ];

    for ( size_t r=0; r<at.rotations.size(); ++r )
    {
        const SRotation& rotation = at.rotations[ r ];
        const Float32* v = &inputs[ rotation.input ];
        if ( ADAPTER_QUATERNION_TO_EULER == rotation.adapter )
        {
            Float32 q[ 4 ], euler[ 3 ];
            CRigLogicRotation::Normalize( v, q );
            CRigLogicRotation::ToEuler( q, m_destinationSequence, m_destinationSigns, euler );
            Float32* out = &jointDeltas[ rotation.joint * D::OutputsPerJoint + 3 ];
            for ( UInt32 k=0; k<3; ++k )
                out[ k ] += euler[ k ] * DegreesPerRadian;
            continue;
        }
        Float32 q[ 4 ];
        if ( ADAPTER_QUATERNION_TO_QUATERNION == rotation.adapter )
            CRigLogicRotation::Normalize( v, q );
        else
        {
            const Float32 euler[ 3 ] = { v[ 0 ] * m_toRadians, v[ 1 ] * m_toRadians, v[ 2 ] * m_toRadians };
            CRigLogicRotation::FromEuler( euler, m_destinationSequence, m_destinationSigns, q );
        }
        Float32* out = &jointRotations[ (size_t) rotation.joint * 4 ];
        CRigLogicRotation::Multiply( q, out, out );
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
