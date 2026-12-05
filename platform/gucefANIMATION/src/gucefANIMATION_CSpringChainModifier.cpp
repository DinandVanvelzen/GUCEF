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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#include "gucefANIMATION_CSpringChainModifier.h"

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

const char* const CSpringChainModifier::TypeName = "springChain";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpringChainModifier::CSpringChainModifier( void )
    : CIPoseModifier()
    , m_skeleton( GUCEF_NULL )
    , m_boneNames()
    , m_stiffnessCurve()
    , m_dampingCurve()
    , m_dampingRatio( 0.7f )
    , m_gravity()
    , m_maxAngle( 60.0f * DegreesToRadians )
    , m_subStep( 1.0f / 120.0f )
    , m_maxSubSteps( 16 )
    , m_velocityName()
    , m_velocityParameter( CAnimationParameterBlock::InvalidIndex )
    , m_bones()
    , m_stiffness()
    , m_damping()
    , m_tips()
    , m_velocities()
    , m_positions()
    , m_directions()
    , m_lengths()
    , m_deltas()
    , m_velocity()
    , m_pendingTime( 0.0 )
    , m_stepCount( 0 )
    , m_started( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpringChainModifier::~CSpringChainModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpringChainModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CProceduralSetup::ReadTextList( config, "bones", m_boneNames );
    m_velocityName = CProceduralSetup::ReadText( config, "velocityParam" );
    Float32 maxAngle = 60.0f;
    Float32 maxSubSteps = 16.0f;
    if ( !CProceduralSetup::ReadNumberList( config, "stiffness", m_stiffnessCurve ) ||
         !CProceduralSetup::ReadNumberList( config, "damping", m_dampingCurve ) ||
         !CProceduralSetup::ReadNumber( config, "dampingRatio", 0.7f, m_dampingRatio ) ||
         !CProceduralSetup::ReadVector3( config, "gravity", TVector(), m_gravity ) ||
         !CProceduralSetup::ReadNumber( config, "maxAngle", 60.0f, maxAngle ) ||
         !CProceduralSetup::ReadNumber( config, "subStep", 1.0f / 120.0f, m_subStep ) ||
         !CProceduralSetup::ReadNumber( config, "maxSubSteps", 16.0f, maxSubSteps ) )
        return false;
    if ( m_stiffnessCurve.empty() )
        m_stiffnessCurve.push_back( 80.0f );
    for ( size_t i=0; i<m_stiffnessCurve.size(); ++i )
        if ( !( m_stiffnessCurve[ i ] > 0.0f ) )
            return false;
    for ( size_t i=0; i<m_dampingCurve.size(); ++i )
        if ( m_dampingCurve[ i ] < 0.0f )
            return false;
    if ( m_boneNames.empty() || m_dampingRatio < 0.0f || !( m_subStep > 0.0f ) || maxAngle < 0.0f || !( maxSubSteps >= 1.0f ) )
        return false;
    m_maxAngle = maxAngle * DegreesToRadians;
    m_maxSubSteps = static_cast< UInt32 >( maxSubSteps );
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpringChainModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    return CProceduralSetup::ResolveParameter( parameters, m_velocityName, ANIMATIONPARAMETERTYPE_VECTOR3, m_velocityParameter, problem );
}

/*-------------------------------------------------------------------------*/

bool
CSpringChainModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    if ( !CProceduralSetup::ResolveBoneList( m_boneNames, skeleton, mapping, m_bones, problem ) )
        return false;
    if ( m_bones.size() < 2 || !CProceduralSetup::IsParentChain( skeleton, m_bones ) )
    {
        problem = "bones: at least two, each the parent of the next";
        return false;
    }
    const size_t joints = m_bones.size() - 1;
    m_stiffness.resize( joints );
    m_damping.resize( joints );
    const Float32 maxStiffness = ( 1.5f / m_subStep ) * ( 1.5f / m_subStep );
    const Float32 maxDamping = 1.5f / m_subStep;
    for ( size_t j=0; j<joints; ++j )
    {
        const Float32 s = joints > 1 ? static_cast< Float32 >( j ) / static_cast< Float32 >( joints - 1 ) : 0.0f;
        Float32 k = CProceduralSetup::SampleCurve( m_stiffnessCurve, s );
        k = k < maxStiffness ? k : maxStiffness;
        Float32 c = m_dampingCurve.empty() ? m_dampingRatio * 2.0f * sqrtf( k ) : CProceduralSetup::SampleCurve( m_dampingCurve, s );
        c = c < maxDamping ? c : maxDamping;
        m_stiffness[ j ] = k;
        m_damping[ j ] = c;
    }
    m_tips.assign( joints, TVector() );
    m_velocities.assign( joints, TVector() );
    m_positions.assign( m_bones.size(), TVector() );
    m_directions.assign( joints, TVector() );
    m_lengths.assign( joints, 0.0f );
    m_deltas.assign( joints, TQuaternion() );
    m_skeleton = &skeleton;
    Reset();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpringChainModifier::Reset( void )
{GUCEF_TRACE;

    m_pendingTime = 0.0;
    m_stepCount = 0;
    m_started = false;
    m_velocity = TVector();
}

/*-------------------------------------------------------------------------*/

void
CSpringChainModifier::Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( dt > 0.0f )
        m_pendingTime += static_cast< Float64 >( dt );
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    if ( CAnimationParameterBlock::InvalidIndex != m_velocityParameter && parameters.GetVector( m_velocityParameter, x, y, z ) )
        m_velocity = TVector( x, y, z );
}

/*-------------------------------------------------------------------------*/

void
CSpringChainModifier::Simulate( const CModelSpacePose& /*model*/, UInt32 steps ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t joints = m_tips.size();
    const Float32 h = m_subStep;
    const TVector carry = m_velocity * h;
    const TVector fall = m_gravity * h;
    for ( UInt32 step=0; step<steps; ++step )
    {
        TVector joint = m_positions[ 0 ];
        TQuaternion delta;
        for ( size_t j=0; j<joints; ++j )
        {
            const TVector targetDirection = delta.Rotate( m_directions[ j ] );
            const TVector target = joint + targetDirection * m_lengths[ j ];
            TVector& tip = m_tips[ j ];
            TVector& velocity = m_velocities[ j ];

            // the spring, gravity and the motion of the character, semi-implicit Euler
            velocity = velocity + fall - ( ( tip - target ) * m_stiffness[ j ] + velocity * m_damping[ j ] ) * h;
            tip = tip + velocity * h - carry;

            // back onto the bone length, within the largest deviation
            TVector direction = CProceduralSetup::Unit( tip - joint, targetDirection );
            const TQuaternion bend = CProceduralSetup::ClampAngle( CProceduralSetup::FromTo( targetDirection, direction ), m_maxAngle );
            direction = bend.Rotate( targetDirection );
            tip = joint + direction * m_lengths[ j ];
            velocity = velocity - direction * velocity.Dot( direction );

            delta = ( bend * delta ).Normalized();
            joint = tip;
        }
        ++m_stepCount;
    }
}

/*-------------------------------------------------------------------------*/

void
CSpringChainModifier::Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    const size_t joints = m_tips.size();

    // the animated chain
    for ( size_t b=0; b<m_bones.size(); ++b )
        m_positions[ b ] = model.GetTranslation( m_bones[ b ] );
    for ( size_t j=0; j<joints; ++j )
    {
        const TVector bone = m_positions[ j + 1 ] - m_positions[ j ];
        m_lengths[ j ] = bone.GetLength();
        m_directions[ j ] = CProceduralSetup::Unit( bone, TVector( 0.0f, 1.0f, 0.0f ) );
    }
    if ( !m_started )
    {
        for ( size_t j=0; j<joints; ++j )
        {
            m_tips[ j ] = m_positions[ j + 1 ];
            m_velocities[ j ] = TVector();
        }
        m_started = true;
    }

    // whole sub-steps of the collected time
    UInt32 steps = static_cast< UInt32 >( m_pendingTime / static_cast< Float64 >( m_subStep ) );
    if ( steps > m_maxSubSteps )
    {
        steps = m_maxSubSteps;
        m_pendingTime = 0.0;
    }
    else
    {
        m_pendingTime -= static_cast< Float64 >( steps ) * static_cast< Float64 >( m_subStep );
    }
    Simulate( model, steps );

    // the rotations that put the bones onto the simulated ends
    if ( !( weight > 0.0f ) )
        return;
    if ( weight > 1.0f )
        weight = 1.0f;
    TVector joint = m_positions[ 0 ];
    TQuaternion delta;
    for ( size_t j=0; j<joints; ++j )
    {
        const TVector current = delta.Rotate( m_directions[ j ] );
        const TVector wanted = CProceduralSetup::Unit( m_tips[ j ] - joint, current );
        delta = ( CProceduralSetup::FromTo( current, wanted ) * delta ).Normalized();
        const UInt32 bone = m_bones[ j ];
        const TQuaternion animatedLocal = local.GetRotation( bone );
        CProceduralSetup::SetModelRotation( *m_skeleton, bone, ( delta * model.GetRotation( bone ) ).Normalized(), local, model );
        if ( weight < 1.0f )
            local.SetRotation( bone, CProceduralSetup::Nlerp( animatedLocal, local.GetRotation( bone ), weight ) );
        local.SetFlags( bone, local.GetFlags( bone ) | CPose::POSEFLAG_WRITTEN );
        joint = m_tips[ j ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpringChainModifier::IsStateful( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpringChainModifier::GetStepCount( void ) const
{GUCEF_TRACE;

    return m_stepCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSpringChainModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CSpringChainModifier";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
