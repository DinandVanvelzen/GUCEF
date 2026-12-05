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

#include "gucefANIMATION_CLookAtModifier.h"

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

const char* const CLookAtModifier::TypeName = "lookAt";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLookAtModifier::CLookAtModifier( void )
    : CIPoseModifier()
    , m_skeleton( GUCEF_NULL )
    , m_targetName()
    , m_chainNames()
    , m_weightSettings()
    , m_forward( 0.0f, 0.0f, 1.0f )
    , m_maxAngle( 100.0f * DegreesToRadians )
    , m_fadeAngle( 30.0f * DegreesToRadians )
    , m_maxBoneAngle( 60.0f * DegreesToRadians )
    , m_smoothTime( 0.0f )
    , m_chain()
    , m_weights()
    , m_path()
    , m_pathIndex()
    , m_aimLocal( 0.0f, 0.0f, 1.0f )
    , m_targetParameter( CAnimationParameterBlock::InvalidIndex )
    , m_target()
    , m_smoothed()
    , m_smoothVelocity()
    , m_hasSmoothed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLookAtModifier::~CLookAtModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLookAtModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_targetName = CProceduralSetup::ReadText( config, "target" );
    CProceduralSetup::ReadTextList( config, "chain", m_chainNames );
    Float32 maxAngle = 100.0f, fadeAngle = 30.0f, maxBoneAngle = 60.0f;
    if ( !CProceduralSetup::ReadNumberList( config, "weights", m_weightSettings ) ||
         !CProceduralSetup::ReadVector3( config, "forward", TVector( 0.0f, 0.0f, 1.0f ), m_forward ) ||
         !CProceduralSetup::ReadNumber( config, "maxAngle", 100.0f, maxAngle ) ||
         !CProceduralSetup::ReadNumber( config, "fadeAngle", 30.0f, fadeAngle ) ||
         !CProceduralSetup::ReadNumber( config, "maxBoneAngle", 60.0f, maxBoneAngle ) ||
         !CProceduralSetup::ReadNumber( config, "smoothTime", 0.0f, m_smoothTime ) )
        return false;
    if ( m_targetName.IsNULLOrEmpty() || m_chainNames.empty() || m_forward.GetSquaredLength() < 1.0e-12f ||
         maxAngle < 0.0f || fadeAngle < 0.0f || maxBoneAngle < 0.0f || m_smoothTime < 0.0f )
        return false;
    for ( size_t w=0; w<m_weightSettings.size(); ++w )
    {
        if ( m_weightSettings[ w ] < 0.0f )
            return false;
    }
    m_forward = m_forward.Normalized();
    m_maxAngle = maxAngle * DegreesToRadians;
    m_fadeAngle = fadeAngle * DegreesToRadians;
    m_maxBoneAngle = maxBoneAngle * DegreesToRadians;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookAtModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    return CProceduralSetup::ResolveParameter( parameters, m_targetName, ANIMATIONPARAMETERTYPE_VECTOR3, m_targetParameter, problem );
}

/*-------------------------------------------------------------------------*/

bool
CLookAtModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    if ( !CProceduralSetup::ResolveBoneList( m_chainNames, skeleton, mapping, m_chain, problem ) || m_chain.empty() )
        return false;
    if ( !m_weightSettings.empty() && m_weightSettings.size() != m_chain.size() )
    {
        problem = "weights: one per bone of the chain";
        return false;
    }
    m_weights = m_weightSettings;
    if ( m_weights.empty() )
        m_weights.assign( m_chain.size(), 1.0f );

    // the path from the base to the head
    m_path.clear();
    Int32 bone = (Int32) m_chain.back();
    while ( bone >= 0 )
    {
        m_path.insert( m_path.begin(), (UInt32) bone );
        if ( bone == (Int32) m_chain.front() )
            break;
        bone = skeleton.GetBone( (UInt32) bone ).parent;
    }
    if ( m_path.empty() || m_path.front() != m_chain.front() )
    {
        problem = "chain: the last bone is not below the first";
        return false;
    }
    m_pathIndex.assign( m_chain.size(), 0 );
    size_t p = 0;
    for ( size_t c=0; c<m_chain.size(); ++c )
    {
        while ( p < m_path.size() && m_path[ p ] != m_chain[ c ] )
            ++p;
        if ( p == m_path.size() )
        {
            problem = "chain: every bone must be below the one before it";
            return false;
        }
        m_pathIndex[ c ] = (UInt32) p;
    }

    // the facing in the frame of the head
    CModelSpacePose bind;
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
        return false;
    m_aimLocal = bind.GetRotation( m_chain.back() ).Conjugate().Rotate( m_forward ).Normalized();
    m_skeleton = &skeleton;
    m_hasSmoothed = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLookAtModifier::Reset( void )
{GUCEF_TRACE;

    m_hasSmoothed = false;
    m_smoothVelocity = TVector();
}

/*-------------------------------------------------------------------------*/

void
CLookAtModifier::Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    if ( parameters.GetVector( m_targetParameter, x, y, z ) )
        m_target = TVector( x, y, z );
    if ( !( m_smoothTime > 0.0f ) || !m_hasSmoothed )
    {
        m_smoothed = m_target;
        m_smoothVelocity = TVector();
        m_hasSmoothed = true;
        return;
    }
    if ( !( dt > 0.0f ) )
        return;

    // critically damped following (Game Programming Gems 4, 1.10)
    const Float32 omega = 2.0f / m_smoothTime;
    const Float32 ox = omega * dt;
    const Float32 decay = 1.0f / ( 1.0f + ox + 0.48f * ox * ox + 0.235f * ox * ox * ox );
    const TVector change = m_smoothed - m_target;
    const TVector temp = ( m_smoothVelocity + change * omega ) * dt;
    m_smoothVelocity = ( m_smoothVelocity - temp * omega ) * decay;
    m_smoothed = m_target + ( change + temp ) * decay;
}

/*-------------------------------------------------------------------------*/

void
CLookAtModifier::Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || !( weight > 0.0f ) || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    if ( weight > 1.0f )
        weight = 1.0f;
    const UInt32 head = m_chain.back();

    // fade out beyond the largest angle
    const TVector aim = model.GetRotation( head ).Rotate( m_aimLocal );
    const TVector desired = CProceduralSetup::Unit( m_smoothed - model.GetTranslation( head ), aim );
    const Float32 dot = aim.Dot( desired );
    const Float32 angle = acosf( dot > 1.0f ? 1.0f : ( dot < -1.0f ? -1.0f : dot ) );
    if ( angle > m_maxAngle )
    {
        const Float32 fade = m_fadeAngle > 0.0f ? 1.0f - ( angle - m_maxAngle ) / m_fadeAngle : 0.0f;
        if ( !( fade > 0.0f ) )
            return;
        weight *= fade;
    }

    Float32 remaining = 0.0f;
    for ( size_t c=0; c<m_weights.size(); ++c )
        remaining += m_weights[ c ];
    if ( !( remaining > 0.0f ) )
        return;
    const UInt32 pathCount = (UInt32) m_path.size();
    for ( size_t c=0; c<m_chain.size(); ++c )
    {
        const UInt32 bone = m_chain[ c ];
        const Float32 share = m_weights[ c ] / remaining;
        remaining -= m_weights[ c ];
        if ( !( share > 0.0f ) )
            continue;
        const TVector aimNow = model.GetRotation( head ).Rotate( m_aimLocal );
        const TVector wanted = CProceduralSetup::Unit( m_smoothed - model.GetTranslation( head ), aimNow );
        const TQuaternion turn = CProceduralSetup::ClampAngle( CProceduralSetup::Scale( CProceduralSetup::FromTo( aimNow, wanted ), share * weight ), m_maxBoneAngle );
        CProceduralSetup::SetModelRotation( *m_skeleton, bone, ( turn * model.GetRotation( bone ) ).Normalized(), local, model );
        local.SetFlags( bone, local.GetFlags( bone ) | CPose::POSEFLAG_WRITTEN );
        const UInt32 next = m_pathIndex[ c ] + 1;
        if ( next < pathCount )
            CProceduralSetup::UpdateModel( *m_skeleton, &m_path[ next ], pathCount - next, local, model );
        if ( !( remaining > 0.0f ) )
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLookAtModifier::IsStateful( void ) const
{GUCEF_TRACE;

    return m_smoothTime > 0.0f;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLookAtModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CLookAtModifier";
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
