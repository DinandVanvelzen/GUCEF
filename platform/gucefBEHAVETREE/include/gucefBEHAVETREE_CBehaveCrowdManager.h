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

#ifndef GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H
#define GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H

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

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#include "gucefBEHAVETREE_CIBehaveAgent.h"
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */

#ifndef GUCEF_BEHAVETREE_CIPATHFINDER_H
#include "gucefBEHAVETREE_CIPathfinder.h"
#define GUCEF_BEHAVETREE_CIPATHFINDER_H
#endif /* GUCEF_BEHAVETREE_CIPATHFINDER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H
#include "gucefBEHAVETREE_CBehavePathFollower.h"
#define GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEPATHFOLLOWER_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: configuration parameters for a single ORCA crowd agent
struct SBehaveCrowdAgentConfig
{
    Float32 radius;
    Float32 height;
    Float32 maxSpeed;
    Float32 maxAcceleration;
    Float32 neighborDist;
    UInt32 maxNeighbors;
    Float32 timeHorizon;
    Float32 timeHorizonObst;
    Float32 avoidanceWeight;
    UInt32 avoidancePriority;
    UInt32 avoidanceGroup;
    UInt32 groupsToAvoid;
    UInt32 groupsToIgnore;
    bool autoRepath;
    Float32 repathIntervalSeconds;
    Float32 movingGoalRepathDistance;
    UInt32 maxRepathAttempts;
    bool autoBraking;
    bool autoTraverseOffMeshLinks;
    Float32 offMeshLinkSpeed;
    bool updateRotation;
    Float32 angularSpeedDegPerSec;
    bool clampToNavMesh;
    CString defaultFilterClass;

    SBehaveCrowdAgentConfig( void )
        : radius( 0.5f )
        , height( 2.0f )
        , maxSpeed( 4.0f )
        , maxAcceleration( 12.0f )
        , neighborDist( 6.0f )
        , maxNeighbors( 10U )
        , timeHorizon( 2.0f )
        , timeHorizonObst( 1.0f )
        , avoidanceWeight( 0.5f )
        , avoidancePriority( 50U )
        , avoidanceGroup( 1U )
        , groupsToAvoid( 0xFFFFFFFFU )
        , groupsToIgnore( 0U )
        , autoRepath( true )
        , repathIntervalSeconds( 0.5f )
        , movingGoalRepathDistance( 0.5f )
        , maxRepathAttempts( 4U )
        , autoBraking( true )
        , autoTraverseOffMeshLinks( true )
        , offMeshLinkSpeed( 4.0f )
        , updateRotation( true )
        , angularSpeedDegPerSec( 360.0f )
        , clampToNavMesh( true )
        , defaultFilterClass()
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: static circular obstacle registered with CBehaveCrowdManager
struct SBehaveCrowdCircleObstacle
{
    UInt32 obstacleId;
    MATH::TFloat32Vector3D center;
    Float32 radius;

    SBehaveCrowdCircleObstacle( void )
        : obstacleId( 0U )
        , center( 0.0f, 0.0f, 0.0f )
        , radius( 0.5f )
    {
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: static line-segment wall obstacle registered with CBehaveCrowdManager
struct SBehaveCrowdSegmentObstacle
{
    UInt32 obstacleId;
    MATH::TFloat32Vector3D a;
    MATH::TFloat32Vector3D b;

    SBehaveCrowdSegmentObstacle( void )
        : obstacleId( 0U )
        , a( 0.0f, 0.0f, 0.0f )
        , b( 0.0f, 0.0f, 0.0f )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Optional resolver used by CBehaveCrowdManager / CBehaveCrowdAgentAdapter
 *  to resolve blackboard object IDs (location and optional bounding radius).
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIObjectLocationProvider
{
    public:

    CIObjectLocationProvider( void ) {}
    virtual ~CIObjectLocationProvider() {}

    virtual bool GetLocationOf( UInt64 objectId, MATH::TFloat32Vector3D& location ) const = 0;

    virtual bool GetRadiusOf( UInt64 objectId, Float32& outRadius ) const
    {
        (void) objectId;
        (void) outRadius;
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Multi-agent local collision avoidance & movement manager implementing:
 *  - Optimal Reciprocal Collision Avoidance (ORCA / RVO2) in XZ plane
 *  - Deterministic spatial-hash neighbor lookup
 *  - Asymmetric avoidance priorities (0..99), avoidance/ignore group masks, vertical height separation
 *  - Exact wall-segment sliding ORCA constraints & NavMesh boundary clamping
 *  - Moving-goal tracking, goal-radius reach testing, dynamic-obstacle/stuck auto-repathing
 *  - Off-mesh link traversal state machine & smooth facing-yaw rotation
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveCrowdManager
{
    public:

    CBehaveCrowdManager( void );
    ~CBehaveCrowdManager();

    void Clear( void );

    UInt32 AddAgent( const MATH::TFloat32Vector3D& position,
                     const SBehaveCrowdAgentConfig& config = SBehaveCrowdAgentConfig() );
    bool RemoveAgent( UInt32 agentId );
    bool HasAgent( UInt32 agentId ) const;
    UInt32 GetAgentCount( void ) const { return static_cast< UInt32 >( m_agents.size() ); }

    bool SetAgentPosition( UInt32 agentId, const MATH::TFloat32Vector3D& position );
    bool GetAgentPosition( UInt32 agentId, MATH::TFloat32Vector3D& outPosition ) const;
    bool SetAgentVelocity( UInt32 agentId, const MATH::TFloat32Vector3D& velocity );
    bool GetAgentVelocity( UInt32 agentId, MATH::TFloat32Vector3D& outVelocity ) const;
    bool SetAgentPreferredVelocity( UInt32 agentId, const MATH::TFloat32Vector3D& preferredVelocity );
    bool SetAgentConfig( UInt32 agentId, const SBehaveCrowdAgentConfig& config );
    bool GetAgentConfig( UInt32 agentId, SBehaveCrowdAgentConfig& outConfig ) const;
    bool GetAgentYawRadians( UInt32 agentId, Float32& outYaw ) const;
    bool SetAgentYawRadians( UInt32 agentId, Float32 yawRadians );
    UInt32 GetAgentRepathCount( UInt32 agentId ) const;

    bool IsAgentOnOffMeshLink( UInt32 agentId ) const;
    bool GetAgentActiveOffMeshLink( UInt32 agentId,
                                    MATH::TFloat32Vector3D& outStart,
                                    MATH::TFloat32Vector3D& outEnd,
                                    UInt32& outLinkId,
                                    UInt32& outUserTag ) const;
    bool CompleteAgentOffMeshLink( UInt32 agentId );

    UInt32 AddCircleObstacle( const MATH::TFloat32Vector3D& center, Float32 radius );
    bool UpdateCircleObstacle( UInt32 obstacleId, const MATH::TFloat32Vector3D& newCenter, Float32 newRadius );
    UInt32 AddSegmentObstacle( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b );
    bool RemoveObstacle( UInt32 obstacleId );
    void ClearObstacles( void );

    bool StartMove( UInt32 agentId,
                    const CBehaveMoveRequest& request,
                    const CIPathfinder* pathfinder,
                    CBehaveMoveHandle& outHandle );
    TBehaveMoveStatus GetMoveStatus( UInt32 agentId, const CBehaveMoveHandle& handle ) const;
    void AbortMove( UInt32 agentId, const CBehaveMoveHandle& handle );

    void SetObjectLocationProvider( const CIObjectLocationProvider* provider ) { m_objectProvider = provider; }

    /** Advances path followers, auto-repaths, solves ORCA half-plane LPs via spatial hash, integrates positions & yaw */
    void Step( Float32 deltaSeconds, const CIPathfinder* pathfinder = GUCEF_NULL );

    private:

    // GUCEF_STRUCT_JUSTIFIED: per-agent runtime state inside CBehaveCrowdManager
    struct SAgentEntry
    {
        UInt32 agentId;
        SBehaveCrowdAgentConfig config;
        MATH::TFloat32Vector3D position;
        MATH::TFloat32Vector3D velocity;
        MATH::TFloat32Vector3D preferredVelocity;
        MATH::TFloat32Vector3D computedNewVelocity;
        Float32 yawRadians;
        CBehavePathFollower follower;
        CBehaveMoveRequest activeRequest;
        MATH::TFloat32Vector3D lastGoalPos;
        Float32 resolvedAcceptRadius;
        Float32 repathTimer;
        UInt32 repathAttempts;
        UInt32 totalRepaths;
        UInt32 activeMoveId;
        TBehaveMoveStatus lastMoveStatus;
        bool hasManualPrefVelocity;
    };

    Int32 FindAgentIndex( UInt32 agentId ) const;
    bool ReplanAgentPath( SAgentEntry& agent, const MATH::TFloat32Vector3D& goal, const CIPathfinder* pathfinder );

    GUCEF::vector< SAgentEntry > m_agents;
    GUCEF::vector< SBehaveCrowdCircleObstacle > m_circleObstacles;
    GUCEF::vector< SBehaveCrowdSegmentObstacle > m_segmentObstacles;
    const CIObjectLocationProvider* m_objectProvider;
    UInt32 m_nextAgentId;
    UInt32 m_nextObstacleId;
    UInt32 m_nextMoveHandleId;
};

/*-------------------------------------------------------------------------*/

/**
 *  Adapter implementing CIBehaveAgent on top of a CBehaveCrowdManager agent slot
 *  so CBehaviorTreeInstance MoveTo tasks seamlessly drive crowd-avoiding agents.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveCrowdAgentAdapter : public CIBehaveAgent
{
    public:

    CBehaveCrowdAgentAdapter( CBehaveCrowdManager* manager,
                              UInt32 agentId,
                              const CIPathfinder* pathfinder = GUCEF_NULL,
                              const CIObjectLocationProvider* objectProvider = GUCEF_NULL );
    virtual ~CBehaveCrowdAgentAdapter() GUCEF_VIRTUAL_OVERRIDE;

    void SetPathfinder( const CIPathfinder* pathfinder ) { m_pathfinder = pathfinder; }
    void SetObjectLocationProvider( const CIObjectLocationProvider* provider ) { m_objectProvider = provider; }
    UInt32 GetAgentId( void ) const { return m_agentId; }

    virtual bool MoveTo( const CBehaveMoveRequest& request, CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TBehaveMoveStatus GetMoveStatus( const CBehaveMoveHandle& handle ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AbortMove( const CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetLocation( MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetLocationOf( const UInt64 objectId, MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBehaveCrowdManager* m_manager;
    UInt32 m_agentId;
    const CIPathfinder* m_pathfinder;
    const CIObjectLocationProvider* m_objectProvider;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H ? */
