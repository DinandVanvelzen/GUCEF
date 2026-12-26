/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsActiveRagdoll.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsActiveRagdoll< T, TPosition >::CTPhysicsActiveRagdoll( void )
    : m_articulation( GUCEF_NULL )
    , m_world( GUCEF_NULL )
    , m_globalBlendWeight( TMathTraits::One() )
    , m_bones()
{
}

template < typename T, typename TPosition >
CTPhysicsActiveRagdoll< T, TPosition >::~CTPhysicsActiveRagdoll()
{
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::Clear( void )
{
    m_bones.clear();
    m_articulation = GUCEF_NULL;
    m_world = GUCEF_NULL;
    m_globalBlendWeight = TMathTraits::One();
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::BindArticulation( TArticulation* articulation )
{
    m_articulation = articulation;
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::BindWorld( TWorld* world )
{
    m_world = world;
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::AddArticulationBone( UInt32 boneIndex, UInt32 linkIndex, const TDriveParams& drive )
{
    SBoneBinding b;
    b.boneIndex = boneIndex;
    b.linkIndex = linkIndex;
    b.drive = drive;
    b.isArticulationLink = true;
    m_bones.push_back( b );
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::AddWorldBonePair( UInt32 boneIndex,
                                                          const SPhysicsObjectId& parentBodyId,
                                                          const SPhysicsObjectId& childBodyId,
                                                          const TDriveParams& drive )
{
    SBoneBinding b;
    b.boneIndex = boneIndex;
    b.parentBodyId = parentBodyId;
    b.childBodyId = childBodyId;
    b.drive = drive;
    b.isArticulationLink = false;
    m_bones.push_back( b );
}

template < typename T, typename TPosition >
T
CTPhysicsActiveRagdoll< T, TPosition >::ClampScalar( const T& v, const T& lo, const T& hi )
{
    if ( v < lo ) return lo;
    if ( v > hi ) return hi;
    return v;
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::SetGlobalBlendWeight( const T& weight )
{
    m_globalBlendWeight = ClampScalar( weight, TMathTraits::Zero(), TMathTraits::One() );
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::ApplyHitReaction( UInt32 boneIndex, const T& weakenFactor, const T& weakenDuration )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T factor = ClampScalar( weakenFactor, zero, one );
    const T dur = ( weakenDuration > zero ) ? weakenDuration : zero;
    for ( size_t i = 0; i < m_bones.size(); ++i )
    {
        if ( m_bones[ i ].boneIndex == boneIndex )
        {
            m_bones[ i ].hitWeakenFactor = factor;
            m_bones[ i ].hitDuration = dur;
            m_bones[ i ].hitTimerRemaining = dur;
        }
    }
}

template < typename T, typename TPosition >
T
CTPhysicsActiveRagdoll< T, TPosition >::GetBoneStiffnessScale( UInt32 boneIndex ) const
{
    const T one = TMathTraits::One();
    const T zero = TMathTraits::Zero();
    for ( size_t i = 0; i < m_bones.size(); ++i )
    {
        if ( m_bones[ i ].boneIndex == boneIndex )
        {
            const SBoneBinding& b = m_bones[ i ];
            if ( b.hitTimerRemaining <= zero || b.hitDuration <= zero )
                return one;
            const T t = one - ( b.hitTimerRemaining / b.hitDuration );
            return ClampScalar( b.hitWeakenFactor + ( one - b.hitWeakenFactor ) * t, zero, one );
        }
    }
    return one;
}

template < typename T, typename TPosition >
typename CTPhysicsActiveRagdoll< T, TPosition >::TVector3
CTPhysicsActiveRagdoll< T, TPosition >::QuatErrorLog( const TQuat& qTarget, const TQuat& qCurrent )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T two = TMathTraits::FromInt32( 2 );
    TQuat qErr = qTarget * qCurrent.Conjugate();
    if ( qErr.w < zero )
    {
        qErr = TQuat::FromXYZW( -qErr.x, -qErr.y, -qErr.z, -qErr.w );
    }
    const TVector3 v( qErr.x, qErr.y, qErr.z );
    const T vLen = v.GetLength();
    if ( vLen <= CTPhysicsKindTraits< T >::FromFloat64( 1e-7 ) )
        return TVector3();
    const T angle = two * TMathTraits::Atan2( vLen, qErr.w );
    return v * ( angle / vLen );
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::MatchPose( const TPoseAdapter& pose, const T& )
{
    const T zero = TMathTraits::Zero();
    for ( size_t i = 0; i < m_bones.size(); ++i )
    {
        const SBoneBinding& b = m_bones[ i ];
        if ( b.boneIndex >= pose.GetBoneCount() )
            continue;

        const TQuat& qTarget = pose.GetTargetRotation( b.boneIndex );
        const TVector3& wTarget = pose.GetTargetAngularVelocity( b.boneIndex );

        if ( b.isArticulationLink && GUCEF_NULL != m_articulation )
        {
            const UInt32 dofCount = m_articulation->GetLinkDofCount( b.linkIndex );
            if ( dofCount == 1U )
            {
                const T errAngle = QuatErrorLog( qTarget, TQuat::Identity() ).z;
                m_articulation->SetJointPosition( b.linkIndex, errAngle, 0U );
                m_articulation->SetJointVelocity( b.linkIndex, wTarget.z, 0U );
            }
            else if ( dofCount == 3U )
            {
                const TVector3 e = QuatErrorLog( qTarget, TQuat::Identity() );
                m_articulation->SetJointPosition( b.linkIndex, e.x, 0U );
                m_articulation->SetJointPosition( b.linkIndex, e.y, 1U );
                m_articulation->SetJointPosition( b.linkIndex, e.z, 2U );
                m_articulation->SetJointVelocity( b.linkIndex, wTarget.x, 0U );
                m_articulation->SetJointVelocity( b.linkIndex, wTarget.y, 1U );
                m_articulation->SetJointVelocity( b.linkIndex, wTarget.z, 2U );
            }
            (void) zero;
        }
        else if ( !b.isArticulationLink && GUCEF_NULL != m_world )
        {
            MATH::CTTransform3D< T, TPosition > xf = m_world->GetBodyTransform( b.childBodyId );
            xf.rotation = qTarget;
            m_world->SetBodyTransform( b.childBodyId, xf );
            m_world->SetBodyAngularVelocity( b.childBodyId, wTarget );
        }
    }
}

template < typename T, typename TPosition >
void
CTPhysicsActiveRagdoll< T, TPosition >::Update( const TPoseAdapter& pose, const T& dt, const TVector3& )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    for ( size_t i = 0; i < m_bones.size(); ++i )
    {
        SBoneBinding& b = m_bones[ i ];
        if ( b.hitTimerRemaining > zero )
        {
            b.hitTimerRemaining -= dt;
            if ( b.hitTimerRemaining < zero )
                b.hitTimerRemaining = zero;
        }

        if ( b.boneIndex >= pose.GetBoneCount() )
            continue;

        const T weight = ClampScalar( m_globalBlendWeight * pose.GetBlendWeight( b.boneIndex ), zero, one );
        const T hitScale = GetBoneStiffnessScale( b.boneIndex );
        const T kp = b.drive.m_angularStiffness * b.drive.m_positionStrength * weight * hitScale;
        const T kd = b.drive.m_angularDamping * b.drive.m_velocityStrength * weight * hitScale;
        const T maxTau = b.drive.m_maxTorque;

        const TQuat& qTarget = pose.GetTargetRotation( b.boneIndex );
        const TVector3& wTarget = pose.GetTargetAngularVelocity( b.boneIndex );

        if ( b.isArticulationLink && GUCEF_NULL != m_articulation )
        {
            const UInt32 dofCount = m_articulation->GetLinkDofCount( b.linkIndex );
            const TQuat qCurr = m_articulation->GetLinkLocalRotation( b.linkIndex );
            const TVector3 err = QuatErrorLog( qTarget, qCurr );

            if ( dofCount == 1U )
            {
                const T wCurr = m_articulation->GetJointVelocity( b.linkIndex, 0U );
                T tau = kp * err.z + kd * ( wTarget.z - wCurr );
                tau = ClampScalar( tau, -maxTau, maxTau );
                m_articulation->SetJointTorque( b.linkIndex, tau, 0U );
            }
            else if ( dofCount == 3U )
            {
                const TVector3 wCurr( m_articulation->GetJointVelocity( b.linkIndex, 0U ),
                                      m_articulation->GetJointVelocity( b.linkIndex, 1U ),
                                      m_articulation->GetJointVelocity( b.linkIndex, 2U ) );
                TVector3 tauVec = err * kp + ( wTarget - wCurr ) * kd;
                const T len = tauVec.GetLength();
                if ( len > maxTau && len > zero )
                    tauVec = tauVec * ( maxTau / len );
                m_articulation->SetJointTorque( b.linkIndex, tauVec.x, 0U );
                m_articulation->SetJointTorque( b.linkIndex, tauVec.y, 1U );
                m_articulation->SetJointTorque( b.linkIndex, tauVec.z, 2U );
            }
        }
        else if ( !b.isArticulationLink && GUCEF_NULL != m_world )
        {
            const MATH::CTTransform3D< T, TPosition > xfParent = m_world->GetBodyTransform( b.parentBodyId );
            const MATH::CTTransform3D< T, TPosition > xfChild = m_world->GetBodyTransform( b.childBodyId );
            const TQuat qWorldTarget = ( xfParent.rotation * qTarget ).Normalized();
            const TVector3 err = QuatErrorLog( qWorldTarget, xfChild.rotation );
            const TVector3 wParent = m_world->GetBodyAngularVelocity( b.parentBodyId );
            const TVector3 wChild = m_world->GetBodyAngularVelocity( b.childBodyId );
            const TVector3 wRelTarget = xfParent.rotation.Rotate( wTarget );
            TVector3 tauVec = err * kp + ( ( wParent + wRelTarget ) - wChild ) * kd;
            const T len = tauVec.GetLength();
            if ( len > maxTau && len > zero )
                tauVec = tauVec * ( maxTau / len );
            if ( dt > zero )
            {
                m_world->AddBodyTorque( b.childBodyId, tauVec );
                m_world->AddBodyTorque( b.parentBodyId, -tauVec );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsActiveRagdoll< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
