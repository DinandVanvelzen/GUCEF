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

#include "gucefANIMATION_CBreathingModifier.h"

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

const char* const CBreathingModifier::TypeName = "breathing";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
static const Float64 TwoPi = 6.283185307179586;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBreathingModifier::CBreathingModifier( void )
    : CIPoseModifier()
    , m_skeleton( GUCEF_NULL )
    , m_boneNames()
    , m_weightSettings()
    , m_rateName()
    , m_depthName()
    , m_rate( 14.0f )
    , m_depth( 2.0f * DegreesToRadians )
    , m_axis( 1.0f, 0.0f, 0.0f )
    , m_scaleDepth( 0.0f )
    , m_scaleAxes( 1.0f, 0.5f, 1.0f )
    , m_phase( 0.0f )
    , m_phaseDelay( 0.05f )
    , m_bones()
    , m_weights()
    , m_axes()
    , m_rateParameter( CAnimationParameterBlock::InvalidIndex )
    , m_depthParameter( CAnimationParameterBlock::InvalidIndex )
    , m_depthFactor( 1.0f )
    , m_cycles( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBreathingModifier::~CBreathingModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBreathingModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CProceduralSetup::ReadTextList( config, "bones", m_boneNames );
    m_rateName = CProceduralSetup::ReadText( config, "rateParam" );
    m_depthName = CProceduralSetup::ReadText( config, "depthParam" );
    Float32 depth = 2.0f;
    if ( !CProceduralSetup::ReadNumberList( config, "weights", m_weightSettings ) ||
         !CProceduralSetup::ReadNumber( config, "rate", 14.0f, m_rate ) ||
         !CProceduralSetup::ReadNumber( config, "depth", 2.0f, depth ) ||
         !CProceduralSetup::ReadVector3( config, "axis", TVector( 1.0f, 0.0f, 0.0f ), m_axis ) ||
         !CProceduralSetup::ReadNumber( config, "scaleDepth", 0.0f, m_scaleDepth ) ||
         !CProceduralSetup::ReadVector3( config, "scaleAxes", TVector( 1.0f, 0.5f, 1.0f ), m_scaleAxes ) ||
         !CProceduralSetup::ReadNumber( config, "phase", 0.0f, m_phase ) ||
         !CProceduralSetup::ReadNumber( config, "phaseDelay", 0.05f, m_phaseDelay ) )
        return false;
    if ( m_boneNames.empty() || m_rate < 0.0f || m_axis.GetSquaredLength() < 1.0e-12f )
        return false;
    m_axis = m_axis.Normalized();
    m_depth = depth * DegreesToRadians;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBreathingModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    return CProceduralSetup::ResolveParameter( parameters, m_rateName, ANIMATIONPARAMETERTYPE_FLOAT, m_rateParameter, problem ) &&
           CProceduralSetup::ResolveParameter( parameters, m_depthName, ANIMATIONPARAMETERTYPE_FLOAT, m_depthParameter, problem );
}

/*-------------------------------------------------------------------------*/

bool
CBreathingModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    if ( !CProceduralSetup::ResolveBoneList( m_boneNames, skeleton, mapping, m_bones, problem ) )
        return false;
    if ( !m_weightSettings.empty() && m_weightSettings.size() != m_bones.size() )
    {
        problem = "weights: one per bone";
        return false;
    }
    m_weights = m_weightSettings;
    if ( m_weights.empty() )
        m_weights.assign( m_bones.size(), 1.0f );
    CModelSpacePose bind;
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
        return false;
    m_axes.resize( m_bones.size() );
    for ( size_t b=0; b<m_bones.size(); ++b )
        m_axes[ b ] = bind.GetRotation( m_bones[ b ] ).Conjugate().Rotate( m_axis ).Normalized();
    m_skeleton = &skeleton;
    m_cycles = 0.0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBreathingModifier::Reset( void )
{GUCEF_TRACE;

    m_cycles = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CBreathingModifier::Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 rate = CAnimationParameterBlock::InvalidIndex != m_rateParameter ? parameters.GetFloat( m_rateParameter ) : m_rate;
    m_depthFactor = CAnimationParameterBlock::InvalidIndex != m_depthParameter ? parameters.GetFloat( m_depthParameter ) : 1.0f;
    if ( dt > 0.0f && rate > 0.0f )
        m_cycles += static_cast< Float64 >( dt ) * static_cast< Float64 >( rate ) / 60.0;
}

/*-------------------------------------------------------------------------*/

void
CBreathingModifier::Apply( CPose& local, CModelSpacePose& /*model*/, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || !( weight > 0.0f ) || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    const Float64 base = m_cycles + static_cast< Float64 >( m_phase );
    for ( size_t b=0; b<m_bones.size(); ++b )
    {
        const UInt32 bone = m_bones[ b ];
        const Float32 wave = static_cast< Float32 >( sin( TwoPi * ( base - static_cast< Float64 >( m_phaseDelay ) * static_cast< Float64 >( b ) ) ) );
        const Float32 amount = weight * m_weights[ b ];
        const Float32 angle = m_depth * m_depthFactor * amount * wave;
        local.SetRotation( bone, ( local.GetRotation( bone ) * CProceduralSetup::AxisAngle( m_axes[ b ], angle ) ).Normalized() );
        if ( 0.0f != m_scaleDepth )
        {
            const Float32 grow = m_scaleDepth * amount * ( 0.5f + 0.5f * wave );
            const TVector scale = local.GetScale( bone );
            local.SetScale( bone, TVector( scale.x * ( 1.0f + grow * m_scaleAxes.x ), scale.y * ( 1.0f + grow * m_scaleAxes.y ), scale.z * ( 1.0f + grow * m_scaleAxes.z ) ) );
        }
        local.SetFlags( bone, local.GetFlags( bone ) | CPose::POSEFLAG_WRITTEN );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBreathingModifier::IsStateful( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

Float64
CBreathingModifier::GetCycles( void ) const
{GUCEF_TRACE;

    return m_cycles;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBreathingModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CBreathingModifier";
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
