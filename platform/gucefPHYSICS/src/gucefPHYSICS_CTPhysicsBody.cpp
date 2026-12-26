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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#include "gucefPHYSICS_CTPhysicsBody.h"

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
CTPhysicsBody< T, TPosition >::CTPhysicsBody( void )
    : TSpace()
    , m_world( GUCEF_NULL )
    , m_id( SPhysicsObjectId::Invalid() )
    , m_bodyType( PHYSICSBODYTYPE_STATIC )
    , m_userId( 0 )
    , m_hasInlineCollider( false )
    , m_inlineCollider()
    , m_overflowColliderIndices()
    , m_kinematicTarget()
    , m_kinematicTargetLinearVelocity()
    , m_kinematicTargetAngularVelocity()
    , m_hasKinematicTarget( false )
    , m_lastKinematicNodeTransform()
    , m_hasLastKinematicNodeTransform( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBody< T, TPosition >::CTPhysicsBody( const typename TSpace::TTransform& localTransform )
    : TSpace( localTransform )
    , m_world( GUCEF_NULL )
    , m_id( SPhysicsObjectId::Invalid() )
    , m_bodyType( PHYSICSBODYTYPE_STATIC )
    , m_userId( 0 )
    , m_hasInlineCollider( false )
    , m_inlineCollider()
    , m_overflowColliderIndices()
    , m_kinematicTarget()
    , m_kinematicTargetLinearVelocity()
    , m_kinematicTargetAngularVelocity()
    , m_hasKinematicTarget( false )
    , m_lastKinematicNodeTransform()
    , m_hasLastKinematicNodeTransform( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBody< T, TPosition >::~CTPhysicsBody()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_world )
        m_world->RemoveBody( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsBody< T, TPosition >::AttachToWorld( TWorld* world,
                                              const SPhysicsObjectId& id,
                                              TPhysicsBodyType bodyType,
                                              UInt64 userId )
{GUCEF_TRACE;

    m_world = world;
    m_id = id;
    m_bodyType = bodyType;
    m_userId = userId;
    m_hasKinematicTarget = false;
    m_hasLastKinematicNodeTransform = false;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsBody< T, TPosition >::DetachFromWorld( void )
{GUCEF_TRACE;

    m_world = GUCEF_NULL;
    m_id = SPhysicsObjectId::Invalid();
    m_hasInlineCollider = false;
    m_inlineCollider.Reset();
    m_overflowColliderIndices.clear();
    m_hasKinematicTarget = false;
    m_hasLastKinematicNodeTransform = false;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsBody< T, TPosition >::OnWorldPlacementInvalidated( void )
{GUCEF_TRACE;

    TSpace::OnWorldPlacementInvalidated();
    if ( GUCEF_NULL != m_world && m_id.IsValid() && !m_world->IsSyncingOut() )
        m_world->NotifyBodyNodeInvalidated( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsBody< T, TPosition >::GetSolverSetIndex( void ) const
{
    if ( GUCEF_NULL == m_world || !m_id.IsValid() )
        return InvalidSolverSet;
    return m_world->GetBodySolverSetIndex( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::AddCollider( const TColliderDesc& desc, SPhysicsObjectId* outColliderId )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->AddColliderToBody( *this, desc, outColliderId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::RemoveCollider( const SPhysicsObjectId& colliderId )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->RemoveColliderFromBody( *this, colliderId );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsBody< T, TPosition >::GetColliderCount( void ) const
{
    return ( m_hasInlineCollider ? 1U : 0U ) + static_cast< UInt32 >( m_overflowColliderIndices.size() );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const typename CTPhysicsBody< T, TPosition >::TCollider*
CTPhysicsBody< T, TPosition >::GetCollider( UInt32 index ) const
{
    if ( m_hasInlineCollider )
    {
        if ( 0 == index )
            return &m_inlineCollider;
        --index;
    }
    if ( GUCEF_NULL != m_world && index < static_cast< UInt32 >( m_overflowColliderIndices.size() ) )
        return m_world->GetOverflowCollider( m_overflowColliderIndices[ index ] );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetTransform( const TTransform& simSpaceTransform )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyTransform( m_id, simSpaceTransform );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsBody< T, TPosition >::TTransform
CTPhysicsBody< T, TPosition >::GetTransform( void ) const
{
    if ( GUCEF_NULL == m_world )
        return TTransform::Identity();
    return m_world->GetBodyTransform( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetLinearVelocity( const TVector3& velocity )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyLinearVelocity( m_id, velocity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsBody< T, TPosition >::TVector3
CTPhysicsBody< T, TPosition >::GetLinearVelocity( void ) const
{
    if ( GUCEF_NULL == m_world )
        return TVector3();
    return m_world->GetBodyLinearVelocity( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetAngularVelocity( const TVector3& angularVelocity )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyAngularVelocity( m_id, angularVelocity );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsBody< T, TPosition >::TVector3
CTPhysicsBody< T, TPosition >::GetAngularVelocity( void ) const
{
    if ( GUCEF_NULL == m_world )
        return TVector3();
    return m_world->GetBodyAngularVelocity( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::AddForce( const TVector3& force )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->AddBodyForce( m_id, force );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::AddTorque( const TVector3& torque )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->AddBodyTorque( m_id, torque );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::AddImpulse( const TVector3& impulse )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->AddBodyImpulse( m_id, impulse );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::AddImpulseAtPoint( const TVector3& impulse, const TPosPoint3& simSpacePoint )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->AddBodyImpulseAtPoint( m_id, impulse, simSpacePoint );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetKinematicTarget( const TTransform& targetTransform, const T& timeStep )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyKinematicTarget( m_id, targetTransform, timeStep );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetMassProperties( const TMassProps& massProperties )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyMassProperties( m_id, massProperties );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTPhysicsBody< T, TPosition >::TMassProps
CTPhysicsBody< T, TPosition >::GetMassProperties( void ) const
{
    if ( GUCEF_NULL == m_world )
        return TMassProps();
    return m_world->GetBodyMassProperties( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetDofMask( UInt32 dofMask )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyDofMask( m_id, dofMask );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsBody< T, TPosition >::GetDofMask( void ) const
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSDOF_ALL;
    return m_world->GetBodyDofMask( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetGravityScale( const T& gravityScale )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyGravityScale( m_id, gravityScale );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsBody< T, TPosition >::GetGravityScale( void ) const
{
    if ( GUCEF_NULL == m_world )
        return MATH::CTNumericTraits< T >::One();
    return m_world->GetBodyGravityScale( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetLinearDamping( const T& damping )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyLinearDamping( m_id, damping );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsBody< T, TPosition >::GetLinearDamping( void ) const
{
    if ( GUCEF_NULL == m_world )
        return MATH::CTNumericTraits< T >::Zero();
    return m_world->GetBodyLinearDamping( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetAngularDamping( const T& damping )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyAngularDamping( m_id, damping );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
T
CTPhysicsBody< T, TPosition >::GetAngularDamping( void ) const
{
    if ( GUCEF_NULL == m_world )
        return MATH::CTNumericTraits< T >::Zero();
    return m_world->GetBodyAngularDamping( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetFlags( UInt32 flags )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyFlags( m_id, flags );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsBody< T, TPosition >::GetFlags( void ) const
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSBODY_NONE;
    return m_world->GetBodyFlags( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetMotionQuality( TPhysicsMotionQuality motionQuality )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyMotionQuality( m_id, motionQuality );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsMotionQuality
CTPhysicsBody< T, TPosition >::GetMotionQuality( void ) const
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSMOTION_DISCRETE;
    return m_world->GetBodyMotionQuality( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetEnabled( bool enabled )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyEnabled( m_id, enabled );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBody< T, TPosition >::IsEnabled( void ) const
{
    if ( GUCEF_NULL == m_world )
        return false;
    return m_world->IsBodyEnabled( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::WakeUp( void )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->WakeBody( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::PutToSleep( void )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->PutBodyToSleep( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBody< T, TPosition >::IsSleeping( void ) const
{
    if ( GUCEF_NULL == m_world )
        return false;
    return m_world->IsBodySleeping( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::SetAuthority( TPhysicsAuthority authority )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->SetBodyAuthority( m_id, authority );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsAuthority
CTPhysicsBody< T, TPosition >::GetAuthority( void ) const
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSAUTHORITY_LOCAL_SIMULATED;
    return m_world->GetBodyAuthority( m_id );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::GetReplicationState( CTPhysicsBodyReplicationState< T, TPosition >& outState ) const
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->GetBodyReplicationState( m_id, outState );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsBody< T, TPosition >::ApplyReplicationState( const CTPhysicsBodyReplicationState< T, TPosition >& state,
                                                      TPhysicsReplicationApplyMode mode,
                                                      const T& correctionAlpha )
{
    if ( GUCEF_NULL == m_world )
        return PHYSICSRESULT_INVALID_STATE;
    return m_world->ApplyBodyReplicationState( m_id, state, mode, correctionAlpha );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBody< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBody< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
