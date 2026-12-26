/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H
#include "gucefBEHAVETREE_CBehavePathFollower.h"
#define GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
DistanceXZ( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dz = b.z - a.z;
    return static_cast< Float32 >( sqrt( dx * dx + dz * dz ) );
}

static Float32
Distance3D( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dy = b.y - a.y;
    const Float32 dz = b.z - a.z;
    return static_cast< Float32 >( sqrt( dx * dx + dy * dy + dz * dz ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehavePathFollower::CBehavePathFollower( void )
    : m_waypoints()
    , m_currentIndex( 0U )
    , m_waypointRadius( 0.6f )
    , m_acceptanceRadius( 0.5f )
    , m_slowingRadius( 1.5f )
    , m_maxDeceleration( 0.0f )
    , m_autoBraking( true )
    , m_autoTraverseOffMeshLinks( true )
    , m_offMeshLinkSpeed( 4.0f )
    , m_onOffMeshLink( false )
    , m_activeLinkStart( 0.0f, 0.0f, 0.0f )
    , m_activeLinkEnd( 0.0f, 0.0f, 0.0f )
    , m_activeLinkId( SBehavePathWaypoint::InvalidLinkId )
    , m_activeLinkUserTag( 0U )
    , m_stuckTimeoutSeconds( 3.0f )
    , m_stuckDistanceEpsilon( 0.08f )
    , m_stuckAccumulator( 0.0f )
    , m_progressAnchor( 0.0f, 0.0f, 0.0f )
    , m_hasProgressAnchor( false )
    , m_isStuck( false )
    , m_status( BEHAVEMOVESTATUS_IDLE )
{
}

CBehavePathFollower::~CBehavePathFollower()
{
}

void
CBehavePathFollower::SetPath( const GUCEF::vector< MATH::TFloat32Vector3D >& waypoints, Float32 acceptanceRadius )
{
    GUCEF::vector< SBehavePathWaypoint > detailed;
    detailed.reserve( waypoints.size() );
    for ( size_t i = 0U; i < waypoints.size(); ++i )
        detailed.push_back( SBehavePathWaypoint( waypoints[ i ] ) );
    SetDetailedPath( detailed, acceptanceRadius );
}

void
CBehavePathFollower::SetDetailedPath( const GUCEF::vector< SBehavePathWaypoint >& waypoints, Float32 acceptanceRadius )
{
    m_waypoints = waypoints;
    m_currentIndex = 0U;
    m_acceptanceRadius = acceptanceRadius > 0.05f ? acceptanceRadius : 0.05f;
    m_onOffMeshLink = false;
    m_activeLinkId = SBehavePathWaypoint::InvalidLinkId;
    m_activeLinkUserTag = 0U;
    m_stuckAccumulator = 0.0f;
    m_hasProgressAnchor = false;
    m_isStuck = false;
    m_status = m_waypoints.empty() ? BEHAVEMOVESTATUS_FAILED : BEHAVEMOVESTATUS_IN_PROGRESS;
}

void
CBehavePathFollower::Clear( void )
{
    m_waypoints.clear();
    m_currentIndex = 0U;
    m_onOffMeshLink = false;
    m_activeLinkId = SBehavePathWaypoint::InvalidLinkId;
    m_activeLinkUserTag = 0U;
    m_stuckAccumulator = 0.0f;
    m_hasProgressAnchor = false;
    m_isStuck = false;
    m_status = BEHAVEMOVESTATUS_IDLE;
}

bool
CBehavePathFollower::GetActiveOffMeshLink( MATH::TFloat32Vector3D& outStart,
                                           MATH::TFloat32Vector3D& outEnd,
                                           UInt32& outLinkId,
                                           UInt32& outUserTag ) const
{
    if ( !m_onOffMeshLink )
        return false;
    outStart = m_activeLinkStart;
    outEnd = m_activeLinkEnd;
    outLinkId = m_activeLinkId;
    outUserTag = m_activeLinkUserTag;
    return true;
}

bool
CBehavePathFollower::CompleteOffMeshLink( void )
{
    if ( !m_onOffMeshLink )
        return false;
    m_onOffMeshLink = false;
    m_activeLinkId = SBehavePathWaypoint::InvalidLinkId;
    m_activeLinkUserTag = 0U;
    if ( m_currentIndex + 1U < m_waypoints.size() )
        ++m_currentIndex;
    m_hasProgressAnchor = false;
    m_stuckAccumulator = 0.0f;
    return true;
}

bool
CBehavePathFollower::GetCurrentWaypointTarget( MATH::TFloat32Vector3D& outTarget ) const
{
    if ( m_waypoints.empty() || m_currentIndex >= m_waypoints.size() )
        return false;
    outTarget = m_waypoints[ m_currentIndex ].position;
    return true;
}

Float32
CBehavePathFollower::GetRemainingDistance( const MATH::TFloat32Vector3D& currentPos ) const
{
    if ( m_waypoints.empty() || m_currentIndex >= m_waypoints.size() )
        return 0.0f;
    Float32 dist = DistanceXZ( currentPos, m_waypoints[ m_currentIndex ].position );
    for ( size_t i = m_currentIndex + 1U; i < m_waypoints.size(); ++i )
        dist += DistanceXZ( m_waypoints[ i - 1U ].position, m_waypoints[ i ].position );
    return dist;
}

TBehaveMoveStatus
CBehavePathFollower::Update( const MATH::TFloat32Vector3D& currentPos,
                             Float32 dt,
                             Float32 maxSpeed,
                             MATH::TFloat32Vector3D& outDesiredVelocity )
{
    outDesiredVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );

    if ( m_status != BEHAVEMOVESTATUS_IN_PROGRESS )
        return m_status;

    if ( m_waypoints.empty() )
    {
        m_status = BEHAVEMOVESTATUS_FAILED;
        return m_status;
    }

    /* Active off-mesh link traversal state machine */
    if ( m_onOffMeshLink )
    {
        if ( !m_autoTraverseOffMeshLinks )
        {
            /* Wait for game-side CompleteOffMeshLink() without triggering stuck timeout */
            m_stuckAccumulator = 0.0f;
            return m_status;
        }
        const Float32 dist3 = Distance3D( currentPos, m_activeLinkEnd );
        if ( dist3 <= m_waypointRadius * 0.75f )
        {
            CompleteOffMeshLink();
        }
        else if ( dist3 > 1e-5f )
        {
            const Float32 speed = m_offMeshLinkSpeed > 0.05f ? m_offMeshLinkSpeed : maxSpeed;
            const Float32 inv = speed / dist3;
            outDesiredVelocity = MATH::TFloat32Vector3D(
                ( m_activeLinkEnd.x - currentPos.x ) * inv,
                ( m_activeLinkEnd.y - currentPos.y ) * inv,
                ( m_activeLinkEnd.z - currentPos.z ) * inv );
            return m_status;
        }
    }

    /* Advance past intermediate waypoints within waypointRadius or projected past along segment */
    while ( m_currentIndex + 1U < m_waypoints.size() )
    {
        const SBehavePathWaypoint& curWp = m_waypoints[ m_currentIndex ];
        const SBehavePathWaypoint& nextWp = m_waypoints[ m_currentIndex + 1U ];
        const Float32 distToCur = DistanceXZ( currentPos, curWp.position );

        if ( curWp.isOffMeshLinkStart && nextWp.isOffMeshLinkEnd )
        {
            if ( distToCur <= m_waypointRadius )
            {
                m_onOffMeshLink = true;
                m_activeLinkStart = curWp.position;
                m_activeLinkEnd = nextWp.position;
                m_activeLinkId = curWp.offMeshLinkId;
                m_activeLinkUserTag = curWp.offMeshUserTag;
                m_currentIndex = m_currentIndex + 1U;
                m_hasProgressAnchor = false;
                m_stuckAccumulator = 0.0f;
                if ( !m_autoTraverseOffMeshLinks )
                    return m_status;
                const Float32 dist3 = Distance3D( currentPos, m_activeLinkEnd );
                if ( dist3 > 1e-5f )
                {
                    const Float32 speed = m_offMeshLinkSpeed > 0.05f ? m_offMeshLinkSpeed : maxSpeed;
                    const Float32 inv = speed / dist3;
                    outDesiredVelocity = MATH::TFloat32Vector3D(
                        ( m_activeLinkEnd.x - currentPos.x ) * inv,
                        ( m_activeLinkEnd.y - currentPos.y ) * inv,
                        ( m_activeLinkEnd.z - currentPos.z ) * inv );
                }
                return m_status;
            }
            break;
        }

        if ( distToCur <= m_waypointRadius )
        {
            ++m_currentIndex;
            continue;
        }

        /* Forward segment progress check: avoid backtracking when crowd pushes agent slightly past a corner or onto next waypoint */
        const Float32 distToNext = DistanceXZ( currentPos, nextWp.position );
        if ( distToCur <= m_waypointRadius * 2.5f || distToNext <= m_waypointRadius )
        {
            const Float32 sx = nextWp.position.x - curWp.position.x;
            const Float32 sz = nextWp.position.z - curWp.position.z;
            const Float32 segLenSq = sx * sx + sz * sz;
            if ( segLenSq > 1e-5f )
            {
                const Float32 proj = ( ( currentPos.x - curWp.position.x ) * sx + ( currentPos.z - curWp.position.z ) * sz ) / segLenSq;
                if ( proj > 0.0f && distToNext < DistanceXZ( curWp.position, nextWp.position ) )
                {
                    ++m_currentIndex;
                    continue;
                }
            }
        }
        break;
    }

    const MATH::TFloat32Vector3D& target = m_waypoints[ m_currentIndex ].position;
    const bool isFinal = ( m_currentIndex + 1U == m_waypoints.size() );
    const Float32 dx = target.x - currentPos.x;
    const Float32 dz = target.z - currentPos.z;
    const Float32 dist = static_cast< Float32 >( sqrt( dx * dx + dz * dz ) );

    if ( isFinal && dist <= m_acceptanceRadius )
    {
        m_status = BEHAVEMOVESTATUS_SUCCEEDED;
        m_stuckAccumulator = 0.0f;
        m_isStuck = false;
        return m_status;
    }

    /* Stuck detection */
    if ( m_stuckTimeoutSeconds > 0.0f && dt > 0.0f )
    {
        if ( !m_hasProgressAnchor )
        {
            m_progressAnchor = currentPos;
            m_hasProgressAnchor = true;
            m_stuckAccumulator = 0.0f;
        }
        else if ( DistanceXZ( currentPos, m_progressAnchor ) >= m_stuckDistanceEpsilon )
        {
            m_progressAnchor = currentPos;
            m_stuckAccumulator = 0.0f;
        }
        else
        {
            m_stuckAccumulator += dt;
            if ( m_stuckAccumulator >= m_stuckTimeoutSeconds )
            {
                m_isStuck = true;
                m_status = BEHAVEMOVESTATUS_FAILED;
                return m_status;
            }
        }
    }

    if ( dist > 1e-5f && maxSpeed > 0.0f )
    {
        Float32 speed = maxSpeed;
        if ( isFinal && m_autoBraking )
        {
            Float32 brakeRadius = m_slowingRadius;
            if ( m_maxDeceleration > 0.01f )
            {
                const Float32 physBrake = ( maxSpeed * maxSpeed ) / ( 2.0f * m_maxDeceleration );
                if ( physBrake > brakeRadius )
                    brakeRadius = physBrake;
            }
            if ( brakeRadius > 0.0f && dist < brakeRadius )
                speed = maxSpeed * ( dist / brakeRadius );
        }
        const Float32 inv = speed / dist;
        outDesiredVelocity = MATH::TFloat32Vector3D( dx * inv, 0.0f, dz * inv );
    }

    return m_status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */
