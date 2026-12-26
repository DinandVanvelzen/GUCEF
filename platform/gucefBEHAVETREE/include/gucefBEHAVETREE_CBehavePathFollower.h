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

#ifndef GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H
#define GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_CIPATHFINDER_H
#include "gucefBEHAVETREE_CIPathfinder.h"
#define GUCEF_BEHAVETREE_CIPATHFINDER_H
#endif /* GUCEF_BEHAVETREE_CIPATHFINDER_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tracks traversal along a polyline of waypoints in XZ (with 3D off-mesh link traversal),
 *  generating smooth desired velocities with auto-braking, physical deceleration distance,
 *  forward segment advancement, off-mesh link state machine, and stuck detection.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehavePathFollower
{
    public:

    CBehavePathFollower( void );
    ~CBehavePathFollower();

    void SetPath( const GUCEF::vector< MATH::TFloat32Vector3D >& waypoints, Float32 acceptanceRadius = 0.5f );
    void SetDetailedPath( const GUCEF::vector< SBehavePathWaypoint >& waypoints, Float32 acceptanceRadius = 0.5f );
    void Clear( void );

    void SetWaypointRadius( Float32 radius ) { m_waypointRadius = radius > 0.05f ? radius : 0.05f; }
    Float32 GetWaypointRadius( void ) const { return m_waypointRadius; }

    void SetSlowingRadius( Float32 radius ) { m_slowingRadius = radius >= 0.0f ? radius : 0.0f; }
    Float32 GetSlowingRadius( void ) const { return m_slowingRadius; }

    void SetAutoBraking( bool enabled ) { m_autoBraking = enabled; }
    bool GetAutoBraking( void ) const { return m_autoBraking; }

    void SetMaxDeceleration( Float32 decel ) { m_maxDeceleration = decel >= 0.0f ? decel : 0.0f; }
    Float32 GetMaxDeceleration( void ) const { return m_maxDeceleration; }

    void SetAutoTraverseOffMeshLinks( bool enabled ) { m_autoTraverseOffMeshLinks = enabled; }
    bool GetAutoTraverseOffMeshLinks( void ) const { return m_autoTraverseOffMeshLinks; }

    void SetOffMeshLinkSpeed( Float32 speed ) { m_offMeshLinkSpeed = speed > 0.05f ? speed : 0.05f; }
    Float32 GetOffMeshLinkSpeed( void ) const { return m_offMeshLinkSpeed; }

    void SetStuckTimeoutSeconds( Float32 seconds ) { m_stuckTimeoutSeconds = seconds >= 0.0f ? seconds : 0.0f; }
    Float32 GetStuckTimeoutSeconds( void ) const { return m_stuckTimeoutSeconds; }

    void SetStuckDistanceEpsilon( Float32 eps ) { m_stuckDistanceEpsilon = eps > 0.001f ? eps : 0.001f; }
    Float32 GetStuckDistanceEpsilon( void ) const { return m_stuckDistanceEpsilon; }

    TBehaveMoveStatus Update( const MATH::TFloat32Vector3D& currentPos,
                              Float32 dt,
                              Float32 maxSpeed,
                              MATH::TFloat32Vector3D& outDesiredVelocity );

    bool IsOnOffMeshLink( void ) const { return m_onOffMeshLink; }
    bool GetActiveOffMeshLink( MATH::TFloat32Vector3D& outStart,
                               MATH::TFloat32Vector3D& outEnd,
                               UInt32& outLinkId,
                               UInt32& outUserTag ) const;
    bool CompleteOffMeshLink( void );

    bool GetCurrentWaypointTarget( MATH::TFloat32Vector3D& outTarget ) const;
    const GUCEF::vector< SBehavePathWaypoint >& GetWaypoints( void ) const { return m_waypoints; }

    TBehaveMoveStatus GetStatus( void ) const { return m_status; }
    UInt32 GetCurrentWaypointIndex( void ) const { return m_currentIndex; }
    UInt32 GetWaypointCount( void ) const { return static_cast< UInt32 >( m_waypoints.size() ); }
    Float32 GetRemainingDistance( const MATH::TFloat32Vector3D& currentPos ) const;
    bool IsStuck( void ) const { return m_isStuck; }

    private:

    GUCEF::vector< SBehavePathWaypoint > m_waypoints;
    UInt32 m_currentIndex;
    Float32 m_waypointRadius;
    Float32 m_acceptanceRadius;
    Float32 m_slowingRadius;
    Float32 m_maxDeceleration;
    bool m_autoBraking;
    bool m_autoTraverseOffMeshLinks;
    Float32 m_offMeshLinkSpeed;
    bool m_onOffMeshLink;
    MATH::TFloat32Vector3D m_activeLinkStart;
    MATH::TFloat32Vector3D m_activeLinkEnd;
    UInt32 m_activeLinkId;
    UInt32 m_activeLinkUserTag;
    Float32 m_stuckTimeoutSeconds;
    Float32 m_stuckDistanceEpsilon;
    Float32 m_stuckAccumulator;
    MATH::TFloat32Vector3D m_progressAnchor;
    bool m_hasProgressAnchor;
    bool m_isStuck;
    TBehaveMoveStatus m_status;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H ? */
