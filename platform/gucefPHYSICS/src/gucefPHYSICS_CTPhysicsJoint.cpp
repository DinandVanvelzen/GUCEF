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

#include "gucefPHYSICS_CTPhysicsJoint.h"
#include "gucefPHYSICS_CTPhysicsWorld.h"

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
CTPhysicsJoint< T, TPosition >::CTPhysicsJoint( void )
    : m_world( GUCEF_NULL )
    , m_jointId( SPhysicsObjectId::Invalid() )
{
}

template < typename T, typename TPosition >
CTPhysicsJoint< T, TPosition >::CTPhysicsJoint( TWorld* world, const SPhysicsObjectId& jointId )
    : m_world( world )
    , m_jointId( jointId )
{
}

template < typename T, typename TPosition >
CTPhysicsJoint< T, TPosition >::CTPhysicsJoint( const CTPhysicsJoint& src )
    : m_world( src.m_world )
    , m_jointId( src.m_jointId )
{
}

template < typename T, typename TPosition >
CTPhysicsJoint< T, TPosition >::~CTPhysicsJoint()
{
}

template < typename T, typename TPosition >
CTPhysicsJoint< T, TPosition >&
CTPhysicsJoint< T, TPosition >::operator=( const CTPhysicsJoint& src )
{
    if ( this != &src )
    {
        m_world = src.m_world;
        m_jointId = src.m_jointId;
    }
    return *this;
}

template < typename T, typename TPosition >
bool
CTPhysicsJoint< T, TPosition >::IsValid( void ) const
{
    return ( GUCEF_NULL != m_world ) && ( GUCEF_NULL != m_world->GetJointSolver().FindJoint( m_jointId ) );
}

template < typename T, typename TPosition >
TPhysicsJointType
CTPhysicsJoint< T, TPosition >::GetType( void ) const
{
    if ( GUCEF_NULL == m_world ) return PHYSICSJOINT_UNKNOWN;
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? rec->type : PHYSICSJOINT_UNKNOWN;
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsJoint< T, TPosition >::GetBodyIdA( void ) const
{
    if ( GUCEF_NULL == m_world ) return SPhysicsObjectId::Invalid();
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? rec->bodyIdA : SPhysicsObjectId::Invalid();
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsJoint< T, TPosition >::GetBodyIdB( void ) const
{
    if ( GUCEF_NULL == m_world ) return SPhysicsObjectId::Invalid();
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? rec->bodyIdB : SPhysicsObjectId::Invalid();
}

template < typename T, typename TPosition >
bool
CTPhysicsJoint< T, TPosition >::IsBroken( void ) const
{
    if ( GUCEF_NULL == m_world ) return true;
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL == rec ) ? true : rec->broken;
}

template < typename T, typename TPosition >
bool
CTPhysicsJoint< T, TPosition >::IsEnabled( void ) const
{
    if ( GUCEF_NULL == m_world ) return false;
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? rec->enabled : false;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetEnabled( bool enabled )
{
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    rec->enabled = enabled;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetBreakThresholds( const T& breakForce, const T& breakTorque )
{
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    rec->breakForce = breakForce;
    rec->breakTorque = breakTorque;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
T
CTPhysicsJoint< T, TPosition >::GetReactionForce( const T& subStepDt ) const
{
    const T zero = MATH::CTNumericTraits< T >::Zero();
    if ( GUCEF_NULL == m_world || !( subStepDt > zero ) ) return zero;
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? ( rec->lastLinearImpulseMag / subStepDt ) : zero;
}

template < typename T, typename TPosition >
T
CTPhysicsJoint< T, TPosition >::GetReactionTorque( const T& subStepDt ) const
{
    const T zero = MATH::CTNumericTraits< T >::Zero();
    if ( GUCEF_NULL == m_world || !( subStepDt > zero ) ) return zero;
    const typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolver().FindJoint( m_jointId );
    return ( GUCEF_NULL != rec ) ? ( rec->lastAngularImpulseMag / subStepDt ) : zero;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetTargetPosition( const TVector3& targetPosition )
{
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    rec->targetPosition = targetPosition;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetMotorTargetVelocity( UInt32 axisIndex, const T& velocity, bool angular )
{
    if ( axisIndex >= 3U ) return PHYSICSRESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    if ( angular )
        rec->angularMotors[ axisIndex ].m_targetVelocity = velocity;
    else
        rec->linearMotors[ axisIndex ].m_targetVelocity = velocity;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetMotorTargetPosition( UInt32 axisIndex, const T& position, bool angular )
{
    if ( axisIndex >= 3U ) return PHYSICSRESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    if ( angular )
        rec->angularMotors[ axisIndex ].m_targetPosition = position;
    else
        rec->linearMotors[ axisIndex ].m_targetPosition = position;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetLimits( UInt32 axisIndex, const CTJointLimit< T >& limit, bool angular )
{
    if ( axisIndex >= 3U ) return PHYSICSRESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    if ( angular )
        rec->angularLimits[ axisIndex ] = limit;
    else
        rec->linearLimits[ axisIndex ] = limit;
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsJoint< T, TPosition >::SetSpring( UInt32 axisIndex, const CTJointSpring< T >& spring, bool angular )
{
    if ( axisIndex >= 3U ) return PHYSICSRESULT_INVALID_ARGUMENT;
    if ( GUCEF_NULL == m_world ) return PHYSICSRESULT_INVALID_STATE;
    if ( m_world->IsStepInProgress() ) return PHYSICSRESULT_STEP_IN_PROGRESS;
    typename CTJointSolver< T, TPosition >::SJointRecord* rec = m_world->GetJointSolverMutable().FindJointMutable( m_jointId );
    if ( GUCEF_NULL == rec ) return PHYSICSRESULT_NOT_FOUND;
    if ( angular )
        rec->angularSprings[ axisIndex ] = spring;
    else
        rec->linearSprings[ axisIndex ] = spring;
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
