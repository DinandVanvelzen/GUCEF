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

#ifndef GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H
#include "gucefANIMATION_CIAnimationGroundProbe.h"
#define GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H ? */

#include "gucefANIMATION_CTwoBoneIkModifier.h"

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

const char* const CTwoBoneIkModifier::TypeName = "twoBoneIk";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTwoBoneIkModifier::CTwoBoneIkModifier( void )
    : CIPoseModifier()
    , m_skeleton( GUCEF_NULL )
    , m_upperName()
    , m_lowerName()
    , m_endName()
    , m_targetName()
    , m_poleName()
    , m_poleBoneName()
    , m_hipsName()
    , m_poleOffset()
    , m_hasPoleOffset( false )
    , m_softness( 0.0f )
    , m_matchEndRotation( true )
    , m_foot( false )
    , m_groundHeight( 0.0f )
    , m_probeUp( 0.5f )
    , m_probeDown( 1.0f )
    , m_alignToNormal( true )
    , m_maxHipDrop( 0.3f )
    , m_upper( -1 )
    , m_lower( -1 )
    , m_end( -1 )
    , m_poleBone( -1 )
    , m_hips( -1 )
    , m_targetParameter( CAnimationParameterBlock::InvalidIndex )
    , m_poleParameter( CAnimationParameterBlock::InvalidIndex )
    , m_target()
    , m_pole()
    , m_probe( GUCEF_NULL )
    , m_result()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTwoBoneIkModifier::~CTwoBoneIkModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTwoBoneIkModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_upperName = CProceduralSetup::ReadText( config, "upper" );
    m_lowerName = CProceduralSetup::ReadText( config, "lower" );
    m_endName = CProceduralSetup::ReadText( config, "end" );
    m_targetName = CProceduralSetup::ReadText( config, "target" );
    m_poleName = CProceduralSetup::ReadText( config, "pole" );
    m_poleBoneName = CProceduralSetup::ReadText( config, "poleBone" );
    m_hipsName = CProceduralSetup::ReadText( config, "hips" );
    m_hasPoleOffset = GUCEF_NULL != config.FindChild( "poleOffset" );
    m_matchEndRotation = CProceduralSetup::ReadBool( config, "matchEndRotation", true );
    m_foot = CProceduralSetup::ReadBool( config, "foot", false );
    m_alignToNormal = CProceduralSetup::ReadBool( config, "alignToNormal", true );
    if ( !CProceduralSetup::ReadVector3( config, "poleOffset", TVector(), m_poleOffset ) ||
         !CProceduralSetup::ReadNumber( config, "softness", 0.0f, m_softness ) ||
         !CProceduralSetup::ReadNumber( config, "groundHeight", 0.0f, m_groundHeight ) ||
         !CProceduralSetup::ReadNumber( config, "probeUp", 0.5f, m_probeUp ) ||
         !CProceduralSetup::ReadNumber( config, "probeDown", 1.0f, m_probeDown ) ||
         !CProceduralSetup::ReadNumber( config, "maxHipDrop", 0.3f, m_maxHipDrop ) )
        return false;
    if ( m_upperName.IsNULLOrEmpty() || m_lowerName.IsNULLOrEmpty() || m_endName.IsNULLOrEmpty() )
        return false;
    if ( !m_foot && m_targetName.IsNULLOrEmpty() )
        return false;
    if ( m_softness < 0.0f || m_softness > 0.5f || m_probeUp < 0.0f || m_probeDown < 0.0f || m_maxHipDrop < 0.0f )
        return false;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTwoBoneIkModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    return CProceduralSetup::ResolveParameter( parameters, m_targetName, ANIMATIONPARAMETERTYPE_VECTOR3, m_targetParameter, problem ) &&
           CProceduralSetup::ResolveParameter( parameters, m_poleName, ANIMATIONPARAMETERTYPE_VECTOR3, m_poleParameter, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTwoBoneIkModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    m_upper = CProceduralSetup::ResolveBone( m_upperName, skeleton, mapping );
    m_lower = CProceduralSetup::ResolveBone( m_lowerName, skeleton, mapping );
    m_end = CProceduralSetup::ResolveBone( m_endName, skeleton, mapping );
    if ( m_upper < 0 || m_lower < 0 || m_end < 0 )
    {
        problem = "the bones \"" + m_upperName + "\", \"" + m_lowerName + "\" and \"" + m_endName + "\" do not all resolve";
        return false;
    }
    if ( skeleton.GetBone( (UInt32) m_lower ).parent != m_upper || skeleton.GetBone( (UInt32) m_end ).parent != m_lower )
    {
        problem = "the bones \"" + m_upperName + "\", \"" + m_lowerName + "\" and \"" + m_endName + "\" are not a parent chain";
        return false;
    }
    m_poleBone = -1;
    if ( !m_poleBoneName.IsNULLOrEmpty() )
    {
        m_poleBone = CProceduralSetup::ResolveBone( m_poleBoneName, skeleton, mapping );
        if ( m_poleBone < 0 )
        {
            problem = "the pole bone \"" + m_poleBoneName + "\" does not resolve";
            return false;
        }
    }
    m_hips = -1;
    if ( !m_hipsName.IsNULLOrEmpty() )
    {
        m_hips = CProceduralSetup::ResolveBone( m_hipsName, skeleton, mapping );
        Int32 above = skeleton.GetBone( (UInt32) m_upper ).parent;
        while ( above >= 0 && above != m_hips )
            above = skeleton.GetBone( (UInt32) above ).parent;
        if ( m_hips < 0 || above != m_hips )
        {
            problem = "the hips \"" + m_hipsName + "\" do not resolve to a bone above the chain";
            return false;
        }
    }
    m_skeleton = &skeleton;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTwoBoneIkModifier::Reset( void )
{GUCEF_TRACE;

    m_result = CTwoBoneIkSolver::SResult();
}

/*-------------------------------------------------------------------------*/

void
CTwoBoneIkModifier::SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_probe = probe;
}

/*-------------------------------------------------------------------------*/

void
CTwoBoneIkModifier::Update( Float32 /*dt*/, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    if ( CAnimationParameterBlock::InvalidIndex != m_targetParameter && parameters.GetVector( m_targetParameter, x, y, z ) )
        m_target = TVector( x, y, z );
    if ( CAnimationParameterBlock::InvalidIndex != m_poleParameter && parameters.GetVector( m_poleParameter, x, y, z ) )
        m_pole = TVector( x, y, z );
}

/*-------------------------------------------------------------------------*/

void
CTwoBoneIkModifier::Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || !( weight > 0.0f ) || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    if ( weight > 1.0f )
        weight = 1.0f;
    const UInt32 upper = (UInt32) m_upper;
    const UInt32 lower = (UInt32) m_lower;
    const UInt32 end = (UInt32) m_end;

    TVector a = model.GetTranslation( upper );
    TVector b = model.GetTranslation( lower );
    TVector c = model.GetTranslation( end );
    TQuaternion endModel = model.GetRotation( end );

    // the target
    TVector target = m_target;
    if ( m_foot )
    {
        TVector point, normal;
        const TVector origin( c.x, c.y + m_probeUp, c.z );
        if ( GUCEF_NULL == m_probe || !m_probe->ProbeGround( origin, m_probeUp + m_probeDown, point, normal ) )
            return;
        target = TVector( c.x, c.y + ( point.y - m_groundHeight ), c.z );
        if ( m_alignToNormal )
            endModel = ( CProceduralSetup::FromTo( TVector( 0.0f, 1.0f, 0.0f ), CProceduralSetup::Unit( normal, TVector( 0.0f, 1.0f, 0.0f ) ) ) * endModel ).Normalized();

        // the hips down when the ground is out of reach
        if ( m_hips >= 0 )
        {
            const Float32 reach = ( ( b - a ).GetLength() + ( c - b ).GetLength() ) * 0.999f;
            const TVector d = target - a;
            const Float32 planar = d.x * d.x + d.z * d.z;
            Float32 drop = 0.0f;
            if ( planar < reach * reach )
                drop = -d.y - sqrtf( reach * reach - planar );
            drop = drop < 0.0f ? 0.0f : ( drop > m_maxHipDrop ? m_maxHipDrop : drop );
            drop *= weight;
            if ( drop > 0.0f )
            {
                const UInt32 hips = (UInt32) m_hips;
                const Int32 parent = m_skeleton->GetParentArray()[ hips ];
                const TVector down( 0.0f, -drop, 0.0f );
                TVector localDown = down;
                if ( parent >= 0 )
                {
                    const TVector scale = model.GetScale( (UInt32) parent );
                    localDown = model.GetRotation( (UInt32) parent ).Conjugate().Rotate( down );
                    localDown = TVector( localDown.x / ( scale.x != 0.0f ? scale.x : 1.0f ), localDown.y / ( scale.y != 0.0f ? scale.y : 1.0f ), localDown.z / ( scale.z != 0.0f ? scale.z : 1.0f ) );
                }
                local.SetTranslation( hips, local.GetTranslation( hips ) + localDown );
                model.SetTranslation( hips, model.GetTranslation( hips ) + down );
                a = a + down;
                b = b + down;
                c = c + down;
                model.SetTranslation( upper, a );
                model.SetTranslation( lower, b );
                model.SetTranslation( end, c );
            }
        }
    }

    // the pole
    TVector pole;
    const TVector* polePointer = GUCEF_NULL;
    if ( CAnimationParameterBlock::InvalidIndex != m_poleParameter )
    {
        pole = m_pole;
        polePointer = &pole;
    }
    else
    if ( m_poleBone >= 0 )
    {
        pole = model.GetTranslation( (UInt32) m_poleBone );
        polePointer = &pole;
    }
    else
    if ( m_hasPoleOffset )
    {
        pole = b + m_poleOffset;
        polePointer = &pole;
    }

    if ( !CTwoBoneIkSolver::Solve( a, b, c, target, polePointer, m_softness, m_result ) )
        return;

    // the new rotations, blended with the weight
    const TQuaternion upperModel = ( m_result.upperDelta * model.GetRotation( upper ) ).Normalized();
    const TQuaternion lowerModel = ( m_result.midDelta * model.GetRotation( lower ) ).Normalized();
    const TQuaternion newEndModel = m_matchEndRotation ? endModel : ( m_result.midDelta * endModel ).Normalized();
    const TQuaternion oldUpperLocal = local.GetRotation( upper );
    const TQuaternion oldLowerLocal = local.GetRotation( lower );
    const TQuaternion oldEndLocal = local.GetRotation( end );
    CProceduralSetup::SetModelRotation( *m_skeleton, upper, upperModel, local, model );
    CProceduralSetup::SetModelRotation( *m_skeleton, lower, lowerModel, local, model );
    CProceduralSetup::SetModelRotation( *m_skeleton, end, newEndModel, local, model );
    if ( weight < 1.0f )
    {
        local.SetRotation( upper, CProceduralSetup::Nlerp( oldUpperLocal, local.GetRotation( upper ), weight ) );
        local.SetRotation( lower, CProceduralSetup::Nlerp( oldLowerLocal, local.GetRotation( lower ), weight ) );
        local.SetRotation( end, CProceduralSetup::Nlerp( oldEndLocal, local.GetRotation( end ), weight ) );
    }
    const UInt32 chain[ 3 ] = { upper, lower, end };
    CProceduralSetup::UpdateModel( *m_skeleton, chain, 3, local, model );
    for ( UInt32 i=0; i<3; ++i )
        local.SetFlags( chain[ i ], local.GetFlags( chain[ i ] ) | CPose::POSEFLAG_WRITTEN );
}

/*-------------------------------------------------------------------------*/

bool
CTwoBoneIkModifier::IsStateful( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const CTwoBoneIkSolver::SResult&
CTwoBoneIkModifier::GetLastResult( void ) const
{GUCEF_TRACE;

    return m_result;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTwoBoneIkModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CTwoBoneIkModifier";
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
