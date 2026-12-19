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

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefMATH_CTMathConstants.h"
#include "gucefANIMATION_CRigUnitsSpline.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

enum ESplineOp
{
    SOP_NONE = -1, SOP_FROMPOINTS = 0, SOP_LENGTH, SOP_PARAMETER, SOP_POSITION, SOP_TRANSFORM, SOP_COUNT
};

static const char* const SplineUnitNames[ SOP_COUNT ] =
{
    "ControlRigSplineFromPoints", "GetLengthControlRigSpline", "ParameterAtPercentage", "PositionFromControlRigSpline", "TransformFromControlRigSpline"
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsSpline::CRigUnitsSpline( void )
    : CIRigUnit()
    , m_op( SOP_NONE )
    , m_pins()
    , m_points()
    , m_pointArray( GUCEF_NULL )
    , m_isBSpline( true )
    , m_buffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsSpline::~CRigUnitsSpline()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsSpline::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( Int32 i=0; i<SOP_COUNT; ++i )
        names.push_back( SplineUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsSpline::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = SOP_NONE;
    for ( Int32 i=0; i<SOP_COUNT; ++i )
    {
        if ( name.Equals( SplineUnitNames[ i ], false ) )
            m_op = i;
    }
    m_points.clear();
    m_pointArray = GUCEF_NULL;
    switch ( m_op )
    {
        case SOP_FROMPOINTS:
        {
            m_isBSpline = !CRigProgramInstance::GetLiteral( node, "SplineMode", "BSpline" ).Lowercase().StartsWith( "herm" );
            for ( UInt32 n=0; CRigProgramInstance::HasInput( node, "Points." + CORE::UInt32ToString( n ) ); ++n )
            {
                const CRigValue* value = GUCEF_NULL;
                if ( !program.ResolveInput( node, ( "Points." + CORE::UInt32ToString( n ) ).C_String(), RIGVALUE_VECTOR, CRigProgramInstance::LITERALKIND_LENGTH, "", value, problem ) )
                    return false;
                m_points.push_back( value );
            }
            if ( m_points.empty() )
            {
                m_pointArray = program.ResolveArrayInput( node, "Points", RIGVALUE_VECTOR, problem );
                if ( GUCEF_NULL == m_pointArray )
                    return false;
            }
            m_buffer.reserve( m_points.empty() ? program.GetSkeleton().GetBoneCount() : m_points.size() );
            m_pins.BindOutputs( program, node, "Spline:spline", problem );
            return true;
        }
        case SOP_LENGTH:
            return m_pins.BindInputs( program, node, "Spline:spline=", problem ) && m_pins.BindOutputs( program, node, "Length:float", problem );
        case SOP_PARAMETER:
            return m_pins.BindInputs( program, node, "Spline:spline=;Percentage:float=0", problem ) && m_pins.BindOutputs( program, node, "U:float", problem );
        case SOP_POSITION:
            return m_pins.BindInputs( program, node, "Spline:spline=;U:float=0", problem ) && m_pins.BindOutputs( program, node, "Position:vector", problem );
        case SOP_TRANSFORM:
            return m_pins.BindInputs( program, node, "Spline:spline=;U:float=0;Roll:float=0;UpVector:vector:dir=(X=0,Y=0,Z=1)", problem ) && m_pins.BindOutputs( program, node, "Transform:transform", problem );
        default:
            problem = "\"" + node.unit + "\" is not a spline unit";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsSpline::Execute( CRigProgramInstance& /* program */ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case SOP_FROMPOINTS:
        {
            m_buffer.clear();
            if ( m_points.empty() )
            {
                CRigValue point( RIGVALUE_VECTOR );
                for ( UInt32 i=0; i<m_pointArray->GetElementCount(); ++i )
                {
                    m_pointArray->GetElement( i, point );
                    m_buffer.push_back( point.GetVector() );
                }
            }
            else
            {
                for ( size_t i=0; i<m_points.size(); ++i )
                    m_buffer.push_back( m_points[ i ]->GetVector() );
            }
            if ( m_buffer.empty() )
                m_pins.Out( 0 ).AccessSpline() = CRigSpline();
            else
                m_pins.Out( 0 ).AccessSpline().Build( &m_buffer[ 0 ], static_cast< UInt32 >( m_buffer.size() ), m_isBSpline );
            return;
        }
        case SOP_LENGTH:
            m_pins.Out( 0 ).SetNumber( m_pins.In( 0 ).GetSpline().GetLength() );
            return;
        case SOP_PARAMETER:
            m_pins.Out( 0 ).SetNumber( m_pins.In( 0 ).GetSpline().GetParameterAtLengthFraction( static_cast< Float32 >( m_pins.In( 1 ).GetNumber() ) ) );
            return;
        case SOP_POSITION:
            m_pins.Out( 0 ).SetVector( m_pins.In( 0 ).GetSpline().GetPositionAt( static_cast< Float32 >( m_pins.In( 1 ).GetNumber() ) ) );
            return;
        case SOP_TRANSFORM:
        {
            const CRigSpline& spline = m_pins.In( 0 ).GetSpline();
            const Float32 u = static_cast< Float32 >( m_pins.In( 1 ).GetNumber() );
            const TVector tangent = spline.GetTangentAt( u );
            const TVector up = CProceduralSetup::Unit( m_pins.In( 3 ).GetVector(), TVector( 0.0f, 0.0f, 1.0f ) );
            CRigValue::TTransform result;
            result.position = spline.GetPositionAt( u );
            if ( tangent.GetLength() > 0.5f )
            {
                const TVector alongX( 1.0f, 0.0f, 0.0f );
                const TQuaternion first = CProceduralSetup::FromTo( alongX, tangent );
                const TVector turnedZ = first.Rotate( TVector( 0.0f, 0.0f, 1.0f ) );
                const TVector from = CProceduralSetup::Unit( turnedZ - tangent * turnedZ.Dot( tangent ), TVector( 0.0f, 0.0f, 0.0f ) );
                const TVector to = CProceduralSetup::Unit( up - tangent * up.Dot( tangent ), TVector( 0.0f, 0.0f, 0.0f ) );
                TQuaternion frame = first;
                if ( from.GetLength() > 0.5f && to.GetLength() > 0.5f )
                    frame = CProceduralSetup::FromTo( from, to ) * first;
                const Float32 roll = MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( static_cast< Float32 >( m_pins.In( 2 ).GetNumber() ) );
                if ( 0.0f != roll )
                    frame = TQuaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >( tangent ), MATH::CTRadian< Float32 >( roll ) ) * frame;
                result.rotation = frame;
            }
            m_pins.Out( 0 ).SetTransform( result );
            return;
        }
        default:
            return;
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
