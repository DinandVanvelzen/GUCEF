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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsSimulation.h"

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

enum ESimulationOp
{
    SOP_DELTATIME = 0, SOP_ALPHAINTERP, SOP_SPRING, SOP_SPRINGVECTOR, SOP_SPRINGQUATERNION
};

static const char* const SimulationUnitNames[] = { "GetDeltaTime", "AlphaInterp", "SpringInterpV2", "SpringInterpVectorV2", "SpringInterpQuaternionV2" };
static const UInt32 SimulationUnitCount = sizeof( SimulationUnitNames ) / sizeof( SimulationUnitNames[ 0 ] );

static const Float32 MaxSpringStep = 1.0f / 120.0f;
static const UInt32 MaxSpringSteps = 32;

/*-------------------------------------------------------------------------*/

/** The number of steps of at most MaxSpringStep that cover 'deltaTime' and the size of each */
static UInt32
GetSpringSteps( Float32 deltaTime, Float32& step ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 steps = static_cast< UInt32 >( MATH::CTNumericTraits< Float32 >::Ceil( deltaTime / MaxSpringStep ) );
    steps = steps < 1 ? 1 : ( steps > MaxSpringSteps ? MaxSpringSteps : steps );
    step = deltaTime / static_cast< Float32 >( steps );
    return steps;
}

/*-------------------------------------------------------------------------*/

/** The rotation as axis * angle, with the angle in [0, pi] */
static TVector
ToRotationVector( const TQuaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TQuaternion q = rotation;
    if ( q.w < 0.0f )
        q = TQuaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
    const Float32 s = MATH::CTNumericTraits< Float32 >::Sqrt( q.x * q.x + q.y * q.y + q.z * q.z );
    if ( s < 1.0e-9f )
        return TVector( 0.0f, 0.0f, 0.0f );
    const Float32 angle = 2.0f * MATH::CTNumericTraits< Float32 >::Atan2( s, q.w );
    return TVector( q.x, q.y, q.z ) * ( angle / s );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
FromRotationVector( const TVector& v ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 angle = v.GetLength();
    if ( angle < 1.0e-9f )
        return TQuaternion::Identity();
    return CProceduralSetup::AxisAngle( v * ( 1.0f / angle ), angle );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsSimulation::CRigUnitsSimulation( void )
    : CIRigUnit()
    , m_pins()
    , m_op( -1 )
    , m_hasState( false )
    , m_last( 0.0f )
    , m_scalarSpring()
    , m_vectorSpring()
    , m_current()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsSimulation::~CRigUnitsSimulation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsSimulation::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SimulationUnitCount; ++i )
        names.push_back( SimulationUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsSimulation::Reset( void )
{GUCEF_TRACE;

    m_hasState = false;
    m_last = 0.0f;
    m_scalarSpring = MATH::SSpringState< Float32 >();
    m_vectorSpring = MATH::SSpringState< TVector >();
    m_current = TQuaternion::Identity();
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsSimulation::IsStateful( void ) const
{GUCEF_TRACE;

    return SOP_DELTATIME != m_op;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsSimulation::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = -1;
    for ( UInt32 i=0; i<SimulationUnitCount; ++i )
    {
        if ( name.Equals( SimulationUnitNames[ i ], false ) )
            m_op = static_cast< Int32 >( i );
    }
    Reset();
    const char* inputs = "";
    const char* outputs = "Result:float";
    switch ( m_op )
    {
        case SOP_DELTATIME: break;
        case SOP_ALPHAINTERP:
            inputs = "Value:float=;bMapRange:bool=false;InRange.Min:float=0;InRange.Max:float=1;OutRange.Min:float=0;OutRange.Max:float=1;Scale:float=1;Bias:float=0;"
                     "bClampResult:bool=false;ClampMin:float=0;ClampMax:float=1;bInterpResult:bool=true;InterpSpeedIncreasing:float=15;InterpSpeedDecreasing:float=15";
            break;
        case SOP_SPRING: inputs = "Target:float=;Strength:float=10;CriticalDamping:float=1;bInitializeFromTarget:bool=true"; break;
        case SOP_SPRINGVECTOR: inputs = "Target:vector:len=;Strength:float=10;CriticalDamping:float=1;bInitializeFromTarget:bool=true"; outputs = "Result:vector"; break;
        case SOP_SPRINGQUATERNION: inputs = "Target:quat=;Strength:float=10;CriticalDamping:float=1;bInitializeFromTarget:bool=true"; outputs = "Result:quat"; break;
        default:
            problem = "\"" + node.unit + "\" is not a simulation unit";
            return false;
    }
    return m_pins.BindInputs( program, node, inputs, problem ) && m_pins.BindOutputs( program, node, outputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsSimulation::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 deltaTime = program.GetDeltaTime();
    switch ( m_op )
    {
        case SOP_DELTATIME:
            m_pins.Out( 0 ).SetNumber( deltaTime );
            return;
        case SOP_ALPHAINTERP:
        {
            Float32 value = static_cast< Float32 >( m_pins.In( 0 ).GetNumber() );
            if ( m_pins.In( 1 ).GetBool() )
            {
                const Float32 outMin = static_cast< Float32 >( m_pins.In( 4 ).GetNumber() );
                const Float32 outMax = static_cast< Float32 >( m_pins.In( 5 ).GetNumber() );
                value = MATH::Remap( value, static_cast< Float32 >( m_pins.In( 2 ).GetNumber() ), static_cast< Float32 >( m_pins.In( 3 ).GetNumber() ), outMin, outMax );
                value = MATH::Clamp( value, outMin < outMax ? outMin : outMax, outMin < outMax ? outMax : outMin );
            }
            value = value * static_cast< Float32 >( m_pins.In( 6 ).GetNumber() ) + static_cast< Float32 >( m_pins.In( 7 ).GetNumber() );
            if ( m_pins.In( 8 ).GetBool() )
                value = MATH::Clamp( value, static_cast< Float32 >( m_pins.In( 9 ).GetNumber() ), static_cast< Float32 >( m_pins.In( 10 ).GetNumber() ) );
            if ( m_pins.In( 11 ).GetBool() )
            {
                if ( !m_hasState )
                    m_last = value;
                const Float32 speed = static_cast< Float32 >( m_pins.In( value > m_last ? 12 : 13 ).GetNumber() );
                if ( speed <= 0.0f )
                    m_last = value;
                else
                    m_last = MATH::Lerp( m_last, value, MATH::Clamp01( deltaTime * speed ) );
            }
            else
                m_last = value;
            m_hasState = true;
            m_pins.Out( 0 ).SetNumber( m_last );
            return;
        }
        case SOP_SPRING:
        case SOP_SPRINGVECTOR:
        case SOP_SPRINGQUATERNION:
        {
            const Float32 strength = static_cast< Float32 >( m_pins.In( 1 ).GetNumber() );
            const Float32 stiffness = strength * strength;
            const Float32 damping = static_cast< Float32 >( m_pins.In( 2 ).GetNumber() ) * MATH::GetCriticalDamping( stiffness );
            Float32 step = 0.0f;
            const UInt32 steps = deltaTime > 0.0f ? GetSpringSteps( deltaTime, step ) : 0;
            if ( SOP_SPRING == m_op )
            {
                const Float32 target = static_cast< Float32 >( m_pins.In( 0 ).GetNumber() );
                if ( !m_hasState && m_pins.In( 3 ).GetBool() )
                    m_scalarSpring.position = target;
                for ( UInt32 i=0; i<steps; ++i )
                    MATH::SpringStep( m_scalarSpring, target, stiffness, damping, step );
                m_pins.Out( 0 ).SetNumber( m_scalarSpring.position );
            }
            else
            if ( SOP_SPRINGVECTOR == m_op )
            {
                const TVector target = m_pins.In( 0 ).GetVector();
                if ( !m_hasState && m_pins.In( 3 ).GetBool() )
                    m_vectorSpring.position = target;
                for ( UInt32 i=0; i<steps; ++i )
                    MATH::SpringStep( m_vectorSpring, target, stiffness, damping, step );
                m_pins.Out( 0 ).SetVector( m_vectorSpring.position );
            }
            else
            {
                const TQuaternion target = m_pins.In( 0 ).GetQuaternion();
                if ( !m_hasState )
                    m_current = m_pins.In( 3 ).GetBool() ? target : TQuaternion::Identity();
                const TVector zero( 0.0f, 0.0f, 0.0f );
                for ( UInt32 i=0; i<steps; ++i )
                {
                    m_vectorSpring.position = ToRotationVector( m_current * target.Inverse() );
                    MATH::SpringStep( m_vectorSpring, zero, stiffness, damping, step );
                    m_current = ( FromRotationVector( m_vectorSpring.position ) * target ).Normalized();
                }
                m_pins.Out( 0 ).SetQuaternion( m_current );
            }
            m_hasState = true;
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
