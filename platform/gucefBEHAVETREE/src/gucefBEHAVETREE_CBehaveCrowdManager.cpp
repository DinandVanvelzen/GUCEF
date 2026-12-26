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
#include <algorithm>

#ifndef GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H
#include "gucefBEHAVETREE_CBehaveCrowdManager.h"
#define GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECROWDMANAGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ORCA 2D LINEAR PROGRAMMING HELPERS (XZ PLANE)                      //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OrcaInternal {

static const Float32 kOrcaEps = 1e-5f;
static const Float32 kPi = 3.14159265358979323846f;

struct SVec2
{
    Float32 x;
    Float32 z;

    SVec2( void ) : x( 0.0f ), z( 0.0f ) {}
    SVec2( Float32 px, Float32 pz ) : x( px ), z( pz ) {}

    SVec2 operator+( const SVec2& o ) const { return SVec2( x + o.x, z + o.z ); }
    SVec2 operator-( const SVec2& o ) const { return SVec2( x - o.x, z - o.z ); }
    SVec2 operator*( Float32 s ) const { return SVec2( x * s, z * s ); }
    SVec2 operator/( Float32 s ) const { return SVec2( x / s, z / s ); }
};

static Float32 Dot( const SVec2& a, const SVec2& b ) { return a.x * b.x + a.z * b.z; }
static Float32 Det( const SVec2& a, const SVec2& b ) { return a.x * b.z - a.z * b.x; }
static Float32 AbsSq( const SVec2& a ) { return a.x * a.x + a.z * a.z; }
static Float32 Abs( const SVec2& a ) { return static_cast< Float32 >( sqrt( AbsSq( a ) ) ); }

static SVec2
NormalizeSafe( const SVec2& a )
{
    const Float32 len = Abs( a );
    if ( len <= 1e-6f )
        return SVec2( 1.0f, 0.0f );
    return a / len;
}

static Float32
WrapAnglePi( Float32 a )
{
    while ( a > kPi ) a -= 2.0f * kPi;
    while ( a < -kPi ) a += 2.0f * kPi;
    return a;
}

static Float32
DistSqXZ( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dz = b.z - a.z;
    return dx * dx + dz * dz;
}

struct SOrcaLine
{
    SVec2 point;
    SVec2 dir;
};

static bool
LinearProgram1( const GUCEF::vector< SOrcaLine >& lines,
                size_t lineNo,
                Float32 radius,
                const SVec2& optVelocity,
                bool directionOpt,
                SVec2& result )
{
    const Float32 dotProduct = Dot( lines[ lineNo ].point, lines[ lineNo ].dir );
    const Float32 discriminant = dotProduct * dotProduct + radius * radius - AbsSq( lines[ lineNo ].point );
    if ( discriminant < 0.0f )
        return false;

    const Float32 sqrtDisc = static_cast< Float32 >( sqrt( discriminant ) );
    Float32 tLeft = -dotProduct - sqrtDisc;
    Float32 tRight = -dotProduct + sqrtDisc;

    for ( size_t i = 0U; i < lineNo; ++i )
    {
        const Float32 denominator = Det( lines[ lineNo ].dir, lines[ i ].dir );
        const Float32 numerator = Det( lines[ i ].dir, lines[ lineNo ].point - lines[ i ].point );

        if ( fabs( denominator ) <= kOrcaEps )
        {
            if ( numerator < 0.0f )
                return false;
            continue;
        }

        const Float32 t = numerator / denominator;
        if ( denominator >= 0.0f )
        {
            if ( t < tRight ) tRight = t;
        }
        else
        {
            if ( t > tLeft ) tLeft = t;
        }

        if ( tLeft > tRight )
            return false;
    }

    if ( directionOpt )
    {
        if ( Dot( optVelocity, lines[ lineNo ].dir ) > 0.0f )
            result = lines[ lineNo ].point + lines[ lineNo ].dir * tRight;
        else
            result = lines[ lineNo ].point + lines[ lineNo ].dir * tLeft;
    }
    else
    {
        const Float32 t = Dot( lines[ lineNo ].dir, optVelocity - lines[ lineNo ].point );
        if ( t < tLeft )
            result = lines[ lineNo ].point + lines[ lineNo ].dir * tLeft;
        else if ( t > tRight )
            result = lines[ lineNo ].point + lines[ lineNo ].dir * tRight;
        else
            result = lines[ lineNo ].point + lines[ lineNo ].dir * t;
    }
    return true;
}

static size_t
LinearProgram2( const GUCEF::vector< SOrcaLine >& lines,
                Float32 radius,
                const SVec2& optVelocity,
                bool directionOpt,
                SVec2& result )
{
    if ( directionOpt )
    {
        result = optVelocity * radius;
    }
    else if ( AbsSq( optVelocity ) > radius * radius )
    {
        result = NormalizeSafe( optVelocity ) * radius;
    }
    else
    {
        result = optVelocity;
    }

    for ( size_t i = 0U; i < lines.size(); ++i )
    {
        if ( Det( lines[ i ].dir, lines[ i ].point - result ) > 0.0f )
        {
            const SVec2 tempResult = result;
            if ( !LinearProgram1( lines, i, radius, optVelocity, directionOpt, result ) )
            {
                result = tempResult;
                return i;
            }
        }
    }
    return lines.size();
}

static void
LinearProgram3( const GUCEF::vector< SOrcaLine >& lines,
                size_t numObstLines,
                size_t beginLine,
                Float32 radius,
                SVec2& result )
{
    Float32 distance = 0.0f;

    for ( size_t i = beginLine; i < lines.size(); ++i )
    {
        if ( Det( lines[ i ].dir, lines[ i ].point - result ) > distance )
        {
            GUCEF::vector< SOrcaLine > projLines;
            for ( size_t k = 0U; k < numObstLines; ++k )
                projLines.push_back( lines[ k ] );

            for ( size_t j = numObstLines; j < i; ++j )
            {
                SOrcaLine line;
                const Float32 determinant = Det( lines[ i ].dir, lines[ j ].dir );
                if ( fabs( determinant ) <= kOrcaEps )
                {
                    if ( Dot( lines[ i ].dir, lines[ j ].dir ) > 0.0f )
                        continue;
                    line.point = ( lines[ i ].point + lines[ j ].point ) * 0.5f;
                }
                else
                {
                    line.point = lines[ i ].point + lines[ i ].dir * ( Det( lines[ j ].dir, lines[ i ].point - lines[ j ].point ) / determinant );
                }
                line.dir = NormalizeSafe( lines[ j ].dir - lines[ i ].dir );
                projLines.push_back( line );
            }

            const SVec2 tempResult = result;
            const SVec2 optDir( -lines[ i ].dir.z, lines[ i ].dir.x );
            if ( LinearProgram2( projLines, radius, optDir, true, result ) < projLines.size() )
                result = tempResult;

            distance = Det( lines[ i ].dir, lines[ i ].point - result );
        }
    }
}

struct SNeighborDist
{
    Float32 distSq;
    size_t index;

    bool operator<( const SNeighborDist& other ) const
    {
        return distSq < other.distSq;
    }
};

struct SSpatialEntry
{
    Int32 cx;
    Int32 cz;
    size_t agentIndex;

    bool operator<( const SSpatialEntry& other ) const
    {
        if ( cz != other.cz ) return cz < other.cz;
        if ( cx != other.cx ) return cx < other.cx;
        return agentIndex < other.agentIndex;
    }
};

struct SSpatialEntryKeyLess
{
    bool operator()( const SSpatialEntry& a, const SSpatialEntry& b ) const
    {
        if ( a.cz != b.cz ) return a.cz < b.cz;
        return a.cx < b.cx;
    }
};

static SVec2
ClosestPointOnSegment( const SVec2& p, const SVec2& a, const SVec2& b )
{
    const SVec2 ab = b - a;
    const Float32 lenSq = AbsSq( ab );
    if ( lenSq <= 1e-10f )
        return a;
    Float32 t = Dot( p - a, ab ) / lenSq;
    if ( t < 0.0f ) t = 0.0f;
    else if ( t > 1.0f ) t = 1.0f;
    return a + ab * t;
}

static void
AddCircleObstacleConstraint( const SVec2& agentPos,
                             const SVec2& agentVel,
                             Float32 agentRadius,
                             Float32 timeHorizonObst,
                             const SVec2& obsCenter,
                             Float32 obsRadius,
                             GUCEF::vector< SOrcaLine >& outLines )
{
    const SVec2 relPos = obsCenter - agentPos;
    const Float32 distSq = AbsSq( relPos );
    const Float32 combinedRadius = agentRadius + obsRadius;
    const Float32 combinedRadiusSq = combinedRadius * combinedRadius;
    const Float32 invTimeHorizon = 1.0f / ( timeHorizonObst > 0.05f ? timeHorizonObst : 0.05f );

    SVec2 u;
    SOrcaLine line;
    if ( distSq > combinedRadiusSq )
    {
        const SVec2 w = ( agentVel - relPos * invTimeHorizon );
        const Float32 wLenSq = AbsSq( w );
        const Float32 dotProd = Dot( w, relPos );
        if ( dotProd < 0.0f && dotProd * dotProd > combinedRadiusSq * wLenSq )
        {
            const Float32 wLen = static_cast< Float32 >( sqrt( wLenSq ) );
            const SVec2 unitW = w / ( wLen > 1e-6f ? wLen : 1.0f );
            line.dir = SVec2( unitW.z, -unitW.x );
            u = unitW * ( combinedRadius * invTimeHorizon - wLen );
        }
        else
        {
            const Float32 leg = static_cast< Float32 >( sqrt( distSq - combinedRadiusSq ) );
            if ( Det( relPos, w ) > 0.0f )
                line.dir = SVec2( relPos.x * leg - relPos.z * combinedRadius, relPos.x * combinedRadius + relPos.z * leg ) / distSq;
            else
                line.dir = SVec2( -( relPos.x * leg + relPos.z * combinedRadius ), -( -relPos.x * combinedRadius + relPos.z * leg ) ) / distSq;
            const Float32 dotProd2 = Dot( agentVel, line.dir );
            u = line.dir * dotProd2 - agentVel;
        }
    }
    else
    {
        const SVec2 normal = NormalizeSafe( relPos * -1.0f );
        line.dir = SVec2( normal.z, -normal.x );
        const Float32 pen = combinedRadius - static_cast< Float32 >( sqrt( distSq ) );
        const Float32 pushSpeed = ( pen + 0.05f ) * invTimeHorizon;
        u = normal * pushSpeed - agentVel;
    }

    line.point = agentVel + u;
    outLines.push_back( line );
}

/** Exact half-plane constraint allowing full tangential sliding along a static wall segment */
static void
AddSegmentWallConstraint( const SVec2& agentPos,
                          Float32 agentRadius,
                          Float32 timeHorizonObst,
                          const SVec2& segA,
                          const SVec2& segB,
                          GUCEF::vector< SOrcaLine >& outLines )
{
    const SVec2 cp = ClosestPointOnSegment( agentPos, segA, segB );
    const SVec2 diff = agentPos - cp;
    const Float32 dist = Abs( diff );
    const Float32 invHorizon = 1.0f / ( timeHorizonObst > 0.05f ? timeHorizonObst : 0.05f );

    SVec2 normal;
    if ( dist > 1e-5f )
    {
        normal = diff / dist;
    }
    else
    {
        const SVec2 ab = NormalizeSafe( segB - segA );
        normal = SVec2( -ab.z, ab.x );
    }

    /* Feasible velocities satisfy Det(dir, point - v) <= 0 => v lies on the +normal side of the wall plane */
    const Float32 minVelAlongNormal = ( agentRadius - dist ) * invHorizon;
    SOrcaLine line;
    line.dir = SVec2( normal.z, -normal.x );
    line.point = normal * minVelAlongNormal;
    outLines.push_back( line );
}

static Float32
ComputePriorityAvoidanceWeight( const SBehaveCrowdAgentConfig& a, const SBehaveCrowdAgentConfig& b )
{
    const UInt32 pA = a.avoidancePriority > 99U ? 99U : a.avoidancePriority;
    const UInt32 pB = b.avoidancePriority > 99U ? 99U : b.avoidancePriority;
    if ( pA == pB )
        return a.avoidanceWeight;
    if ( 0U == pA )
        return 0.0f;
    if ( 0U == pB )
        return 1.0f;
    return static_cast< Float32 >( pA + 1U ) / static_cast< Float32 >( pA + pB + 2U );
}

} /* namespace OrcaInternal */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CBehaveCrowdManager IMPLEMENTATION                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveCrowdManager::CBehaveCrowdManager( void )
    : m_agents()
    , m_circleObstacles()
    , m_segmentObstacles()
    , m_objectProvider( GUCEF_NULL )
    , m_nextAgentId( 1U )
    , m_nextObstacleId( 1U )
    , m_nextMoveHandleId( 1U )
{
}

CBehaveCrowdManager::~CBehaveCrowdManager()
{
}

void
CBehaveCrowdManager::Clear( void )
{
    m_agents.clear();
    m_circleObstacles.clear();
    m_segmentObstacles.clear();
}

Int32
CBehaveCrowdManager::FindAgentIndex( UInt32 agentId ) const
{
    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        if ( m_agents[ i ].agentId == agentId )
            return static_cast< Int32 >( i );
    }
    return -1;
}

UInt32
CBehaveCrowdManager::AddAgent( const MATH::TFloat32Vector3D& position, const SBehaveCrowdAgentConfig& config )
{
    SAgentEntry e;
    e.agentId = m_nextAgentId++;
    e.config = config;
    e.position = position;
    e.velocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    e.preferredVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    e.computedNewVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    e.yawRadians = 0.0f;
    e.lastGoalPos = position;
    e.resolvedAcceptRadius = 0.5f;
    e.repathTimer = 0.0f;
    e.repathAttempts = 0U;
    e.totalRepaths = 0U;
    e.activeMoveId = 0U;
    e.lastMoveStatus = BEHAVEMOVESTATUS_IDLE;
    e.hasManualPrefVelocity = false;
    m_agents.push_back( e );
    return e.agentId;
}

bool
CBehaveCrowdManager::RemoveAgent( UInt32 agentId )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 )
        return false;
    m_agents.erase( m_agents.begin() + idx );
    return true;
}

bool
CBehaveCrowdManager::HasAgent( UInt32 agentId ) const
{
    return FindAgentIndex( agentId ) >= 0;
}

bool
CBehaveCrowdManager::SetAgentPosition( UInt32 agentId, const MATH::TFloat32Vector3D& position )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    m_agents[ idx ].position = position;
    return true;
}

bool
CBehaveCrowdManager::GetAgentPosition( UInt32 agentId, MATH::TFloat32Vector3D& outPosition ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    outPosition = m_agents[ idx ].position;
    return true;
}

bool
CBehaveCrowdManager::SetAgentVelocity( UInt32 agentId, const MATH::TFloat32Vector3D& velocity )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    m_agents[ idx ].velocity = velocity;
    return true;
}

bool
CBehaveCrowdManager::GetAgentVelocity( UInt32 agentId, MATH::TFloat32Vector3D& outVelocity ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    outVelocity = m_agents[ idx ].velocity;
    return true;
}

bool
CBehaveCrowdManager::SetAgentPreferredVelocity( UInt32 agentId, const MATH::TFloat32Vector3D& preferredVelocity )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    m_agents[ idx ].preferredVelocity = preferredVelocity;
    m_agents[ idx ].hasManualPrefVelocity = true;
    return true;
}

bool
CBehaveCrowdManager::SetAgentConfig( UInt32 agentId, const SBehaveCrowdAgentConfig& config )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    m_agents[ idx ].config = config;
    return true;
}

bool
CBehaveCrowdManager::GetAgentConfig( UInt32 agentId, SBehaveCrowdAgentConfig& outConfig ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    outConfig = m_agents[ idx ].config;
    return true;
}

bool
CBehaveCrowdManager::GetAgentYawRadians( UInt32 agentId, Float32& outYaw ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    outYaw = m_agents[ idx ].yawRadians;
    return true;
}

bool
CBehaveCrowdManager::SetAgentYawRadians( UInt32 agentId, Float32 yawRadians )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    m_agents[ idx ].yawRadians = OrcaInternal::WrapAnglePi( yawRadians );
    return true;
}

UInt32
CBehaveCrowdManager::GetAgentRepathCount( UInt32 agentId ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return 0U;
    return m_agents[ idx ].totalRepaths;
}

bool
CBehaveCrowdManager::IsAgentOnOffMeshLink( UInt32 agentId ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    return m_agents[ idx ].follower.IsOnOffMeshLink();
}

bool
CBehaveCrowdManager::GetAgentActiveOffMeshLink( UInt32 agentId,
                                                 MATH::TFloat32Vector3D& outStart,
                                                 MATH::TFloat32Vector3D& outEnd,
                                                 UInt32& outLinkId,
                                                 UInt32& outUserTag ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    return m_agents[ idx ].follower.GetActiveOffMeshLink( outStart, outEnd, outLinkId, outUserTag );
}

bool
CBehaveCrowdManager::CompleteAgentOffMeshLink( UInt32 agentId )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 ) return false;
    return m_agents[ idx ].follower.CompleteOffMeshLink();
}

UInt32
CBehaveCrowdManager::AddCircleObstacle( const MATH::TFloat32Vector3D& center, Float32 radius )
{
    if ( !( radius > 0.0f ) )
        return 0U;
    SBehaveCrowdCircleObstacle obs;
    obs.obstacleId = m_nextObstacleId++;
    obs.center = center;
    obs.radius = radius;
    m_circleObstacles.push_back( obs );
    return obs.obstacleId;
}

bool
CBehaveCrowdManager::UpdateCircleObstacle( UInt32 obstacleId, const MATH::TFloat32Vector3D& newCenter, Float32 newRadius )
{
    if ( !( newRadius > 0.0f ) )
        return false;
    for ( size_t i = 0U; i < m_circleObstacles.size(); ++i )
    {
        if ( m_circleObstacles[ i ].obstacleId == obstacleId )
        {
            m_circleObstacles[ i ].center = newCenter;
            m_circleObstacles[ i ].radius = newRadius;
            return true;
        }
    }
    return false;
}

UInt32
CBehaveCrowdManager::AddSegmentObstacle( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b )
{
    SBehaveCrowdSegmentObstacle obs;
    obs.obstacleId = m_nextObstacleId++;
    obs.a = a;
    obs.b = b;
    m_segmentObstacles.push_back( obs );
    return obs.obstacleId;
}

bool
CBehaveCrowdManager::RemoveObstacle( UInt32 obstacleId )
{
    for ( size_t i = 0U; i < m_circleObstacles.size(); ++i )
    {
        if ( m_circleObstacles[ i ].obstacleId == obstacleId )
        {
            m_circleObstacles.erase( m_circleObstacles.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    for ( size_t i = 0U; i < m_segmentObstacles.size(); ++i )
    {
        if ( m_segmentObstacles[ i ].obstacleId == obstacleId )
        {
            m_segmentObstacles.erase( m_segmentObstacles.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

void
CBehaveCrowdManager::ClearObstacles( void )
{
    m_circleObstacles.clear();
    m_segmentObstacles.clear();
}

bool
CBehaveCrowdManager::ReplanAgentPath( SAgentEntry& agent, const MATH::TFloat32Vector3D& goalInput, const CIPathfinder* pathfinder )
{
    MATH::TFloat32Vector3D goal = goalInput;
    const CString& filter = agent.activeRequest.GetFilterClass().IsNULLOrEmpty()
                                ? agent.config.defaultFilterClass
                                : agent.activeRequest.GetFilterClass();

    if ( agent.activeRequest.IsGoalLocationProjected() && GUCEF_NULL != pathfinder )
    {
        MATH::TFloat32Vector3D projected;
        if ( pathfinder->ProjectPoint( goal, filter, projected ) )
            goal = projected;
    }

    GUCEF::vector< SBehavePathWaypoint > waypoints;
    if ( agent.activeRequest.IsPathfindingUsed() && GUCEF_NULL != pathfinder )
    {
        bool isPartial = false;
        if ( !pathfinder->FindDetailedPath( agent.position, goal, filter, agent.activeRequest.IsPartialPathAllowed(), waypoints, isPartial ) ||
             waypoints.empty() )
            return false;
    }
    else
    {
        waypoints.push_back( SBehavePathWaypoint( agent.position ) );
        waypoints.push_back( SBehavePathWaypoint( goal ) );
    }

    agent.follower.SetAutoBraking( agent.config.autoBraking );
    agent.follower.SetAutoTraverseOffMeshLinks( agent.config.autoTraverseOffMeshLinks );
    agent.follower.SetOffMeshLinkSpeed( agent.config.offMeshLinkSpeed );
    agent.follower.SetDetailedPath( waypoints, agent.resolvedAcceptRadius );
    agent.lastGoalPos = goal;
    agent.repathTimer = 0.0f;
    return true;
}

bool
CBehaveCrowdManager::StartMove( UInt32 agentId,
                                const CBehaveMoveRequest& request,
                                const CIPathfinder* pathfinder,
                                CBehaveMoveHandle& outHandle )
{
    outHandle.Clear();
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 )
        return false;

    SAgentEntry& agent = m_agents[ idx ];
    MATH::TFloat32Vector3D goal = request.GetGoalLocation();
    Float32 goalRadius = 0.0f;
    if ( request.HasGoalObject() && GUCEF_NULL != m_objectProvider )
    {
        if ( !m_objectProvider->GetLocationOf( request.GetGoalObjectId(), goal ) )
            return false;
        if ( request.IsGoalRadiusInReachTest() )
            m_objectProvider->GetRadiusOf( request.GetGoalObjectId(), goalRadius );
    }

    Float32 acceptRadius = request.GetAcceptableRadius();
    if ( request.IsAgentRadiusInReachTest() )
        acceptRadius += agent.config.radius;
    if ( request.IsGoalRadiusInReachTest() )
        acceptRadius += goalRadius;
    if ( acceptRadius < 0.1f )
        acceptRadius = 0.1f;

    agent.activeRequest = request;
    agent.resolvedAcceptRadius = acceptRadius;
    agent.repathAttempts = 0U;

    if ( !ReplanAgentPath( agent, goal, pathfinder ) )
    {
        agent.lastMoveStatus = BEHAVEMOVESTATUS_FAILED;
        return false;
    }

    agent.hasManualPrefVelocity = false;
    agent.activeMoveId = m_nextMoveHandleId++;
    agent.lastMoveStatus = BEHAVEMOVESTATUS_IN_PROGRESS;
    outHandle.SetId( agent.activeMoveId );
    return true;
}

TBehaveMoveStatus
CBehaveCrowdManager::GetMoveStatus( UInt32 agentId, const CBehaveMoveHandle& handle ) const
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 || !handle.IsValid() )
        return BEHAVEMOVESTATUS_FAILED;
    const SAgentEntry& agent = m_agents[ idx ];
    if ( agent.activeMoveId == handle.GetId() )
        return agent.lastMoveStatus;
    return BEHAVEMOVESTATUS_IDLE;
}

void
CBehaveCrowdManager::AbortMove( UInt32 agentId, const CBehaveMoveHandle& handle )
{
    const Int32 idx = FindAgentIndex( agentId );
    if ( idx < 0 )
        return;
    SAgentEntry& agent = m_agents[ idx ];
    if ( !handle.IsValid() || agent.activeMoveId == handle.GetId() )
    {
        agent.follower.Clear();
        agent.activeMoveId = 0U;
        agent.lastMoveStatus = BEHAVEMOVESTATUS_IDLE;
        agent.preferredVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    }
}

void
CBehaveCrowdManager::Step( Float32 deltaSeconds, const CIPathfinder* pathfinder )
{
    if ( deltaSeconds <= 0.0f || m_agents.empty() )
        return;

    /* Phase 1: Update moving-goal tracking, auto-repath checks, and path followers */
    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        SAgentEntry& a = m_agents[ i ];
        if ( a.activeMoveId != 0U && a.lastMoveStatus == BEHAVEMOVESTATUS_IN_PROGRESS )
        {
            a.repathTimer += deltaSeconds;
            const CString& filter = a.activeRequest.GetFilterClass().IsNULLOrEmpty()
                                        ? a.config.defaultFilterClass
                                        : a.activeRequest.GetFilterClass();

            if ( !a.follower.IsOnOffMeshLink() && a.repathTimer >= a.config.repathIntervalSeconds )
            {
                bool didRepath = false;

                /* Moving goal tracking */
                if ( a.activeRequest.IsMovingGoalTracked() && a.activeRequest.HasGoalObject() && GUCEF_NULL != m_objectProvider )
                {
                    MATH::TFloat32Vector3D curGoal;
                    if ( m_objectProvider->GetLocationOf( a.activeRequest.GetGoalObjectId(), curGoal ) )
                    {
                        const Float32 moveThr = a.config.movingGoalRepathDistance;
                        if ( OrcaInternal::DistSqXZ( curGoal, a.lastGoalPos ) >= moveThr * moveThr )
                        {
                            if ( ReplanAgentPath( a, curGoal, pathfinder ) )
                            {
                                ++a.totalRepaths;
                                didRepath = true;
                            }
                        }
                    }
                }

                /* Dynamic-obstacle LOS invalidation check */
                if ( !didRepath && a.config.autoRepath && a.activeRequest.IsPathfindingUsed() && GUCEF_NULL != pathfinder )
                {
                    const UInt32 wpIdx = a.follower.GetCurrentWaypointIndex();
                    const GUCEF::vector< SBehavePathWaypoint >& wps = a.follower.GetWaypoints();
                    if ( wpIdx < wps.size() && !wps[ wpIdx ].isOffMeshLinkStart && !wps[ wpIdx ].isOffMeshLinkEnd )
                    {
                        if ( !pathfinder->HasLineOfSight( a.position, wps[ wpIdx ].position, filter ) )
                        {
                            if ( ReplanAgentPath( a, a.lastGoalPos, pathfinder ) )
                            {
                                ++a.totalRepaths;
                                didRepath = true;
                            }
                        }
                    }
                    if ( !didRepath )
                        a.repathTimer = 0.0f;
                }
            }

            MATH::TFloat32Vector3D pref;
            a.lastMoveStatus = a.follower.Update( a.position, deltaSeconds, a.config.maxSpeed, pref );

            /* Stuck-triggered repath attempt before failing */
            if ( a.lastMoveStatus == BEHAVEMOVESTATUS_FAILED && a.follower.IsStuck() &&
                 a.config.autoRepath && GUCEF_NULL != pathfinder &&
                 a.repathAttempts < a.config.maxRepathAttempts )
            {
                ++a.repathAttempts;
                if ( ReplanAgentPath( a, a.lastGoalPos, pathfinder ) )
                {
                    ++a.totalRepaths;
                    a.lastMoveStatus = a.follower.Update( a.position, deltaSeconds, a.config.maxSpeed, pref );
                }
            }

            a.preferredVelocity = pref;
            if ( a.lastMoveStatus != BEHAVEMOVESTATUS_IN_PROGRESS )
                a.preferredVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
        }
        else if ( !a.hasManualPrefVelocity )
        {
            a.preferredVelocity = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
        }
    }

    /* Phase 2: Build deterministic 2D spatial hash grid for O(N) neighbor lookup */
    Float32 maxNeighborDist = 2.0f;
    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        if ( m_agents[ i ].config.neighborDist > maxNeighborDist )
            maxNeighborDist = m_agents[ i ].config.neighborDist;
    }
    const Float32 invCellSize = 1.0f / maxNeighborDist;

    GUCEF::vector< OrcaInternal::SSpatialEntry > spatialEntries;
    spatialEntries.reserve( m_agents.size() );
    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        OrcaInternal::SSpatialEntry se;
        se.cx = static_cast< Int32 >( floor( m_agents[ i ].position.x * invCellSize ) );
        se.cz = static_cast< Int32 >( floor( m_agents[ i ].position.z * invCellSize ) );
        se.agentIndex = i;
        spatialEntries.push_back( se );
    }
    std::sort( spatialEntries.begin(), spatialEntries.end() );

    /* Phase 3: Solve ORCA half-plane linear program per agent */
    const Float32 invTimeStep = 1.0f / deltaSeconds;
    GUCEF::vector< OrcaInternal::SOrcaLine > orcaLines;
    GUCEF::vector< OrcaInternal::SNeighborDist > neighbors;
    const OrcaInternal::SSpatialEntryKeyLess keyLess;

    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        const SAgentEntry& a = m_agents[ i ];
        if ( a.follower.IsOnOffMeshLink() )
        {
            m_agents[ i ].computedNewVelocity = a.preferredVelocity;
            continue;
        }

        const OrcaInternal::SVec2 posA( a.position.x, a.position.z );
        const OrcaInternal::SVec2 velA( a.velocity.x, a.velocity.z );
        const OrcaInternal::SVec2 prefA( a.preferredVelocity.x, a.preferredVelocity.z );

        orcaLines.clear();

        /* Static circle obstacles */
        const Float32 obstRange = a.config.timeHorizonObst * a.config.maxSpeed + a.config.radius;
        for ( size_t o = 0U; o < m_circleObstacles.size(); ++o )
        {
            const SBehaveCrowdCircleObstacle& obs = m_circleObstacles[ o ];
            const OrcaInternal::SVec2 oc( obs.center.x, obs.center.z );
            const Float32 maxD = obstRange + obs.radius;
            if ( OrcaInternal::AbsSq( oc - posA ) <= maxD * maxD )
            {
                OrcaInternal::AddCircleObstacleConstraint( posA, velA, a.config.radius, a.config.timeHorizonObst, oc, obs.radius, orcaLines );
            }
        }

        /* Static wall segment obstacles (exact sliding half-plane) */
        for ( size_t s = 0U; s < m_segmentObstacles.size(); ++s )
        {
            const SBehaveCrowdSegmentObstacle& seg = m_segmentObstacles[ s ];
            const OrcaInternal::SVec2 sa( seg.a.x, seg.a.z );
            const OrcaInternal::SVec2 sb( seg.b.x, seg.b.z );
            const OrcaInternal::SVec2 cp = OrcaInternal::ClosestPointOnSegment( posA, sa, sb );
            if ( OrcaInternal::AbsSq( cp - posA ) <= obstRange * obstRange )
            {
                OrcaInternal::AddSegmentWallConstraint( posA, a.config.radius, a.config.timeHorizonObst, sa, sb, orcaLines );
            }
        }

        const size_t numObstLines = orcaLines.size();

        /* Gather dynamic agent neighbors from 3x3 cells in spatial grid */
        neighbors.clear();
        const Float32 nDistSq = a.config.neighborDist * a.config.neighborDist;
        const Int32 cellX = static_cast< Int32 >( floor( a.position.x * invCellSize ) );
        const Int32 cellZ = static_cast< Int32 >( floor( a.position.z * invCellSize ) );

        for ( Int32 dz = -1; dz <= 1; ++dz )
        {
            for ( Int32 dx = -1; dx <= 1; ++dx )
            {
                OrcaInternal::SSpatialEntry queryKey;
                queryKey.cx = cellX + dx;
                queryKey.cz = cellZ + dz;
                queryKey.agentIndex = 0U;

                GUCEF::vector< OrcaInternal::SSpatialEntry >::const_iterator it =
                    std::lower_bound( spatialEntries.begin(), spatialEntries.end(), queryKey, keyLess );
                while ( it != spatialEntries.end() && it->cx == queryKey.cx && it->cz == queryKey.cz )
                {
                    const size_t j = it->agentIndex;
                    ++it;
                    if ( j == i )
                        continue;

                    const SAgentEntry& b = m_agents[ j ];
                    if ( b.follower.IsOnOffMeshLink() )
                        continue;

                    /* Avoidance group / ignore bitmasks */
                    if ( ( a.config.groupsToIgnore & b.config.avoidanceGroup ) != 0U ||
                         ( a.config.groupsToAvoid & b.config.avoidanceGroup ) == 0U )
                        continue;

                    /* Vertical floor separation check */
                    const Float32 maxH = a.config.height > b.config.height ? a.config.height : b.config.height;
                    if ( fabs( a.position.y - b.position.y ) > maxH )
                        continue;

                    const OrcaInternal::SVec2 posB( b.position.x, b.position.z );
                    const Float32 dSq = OrcaInternal::AbsSq( posB - posA );
                    if ( dSq <= nDistSq )
                    {
                        OrcaInternal::SNeighborDist nd;
                        nd.distSq = dSq;
                        nd.index = j;
                        neighbors.push_back( nd );
                    }
                }
            }
        }
        std::sort( neighbors.begin(), neighbors.end() );
        const size_t neighborLimit = neighbors.size() < a.config.maxNeighbors ? neighbors.size() : static_cast< size_t >( a.config.maxNeighbors );

        const Float32 invTimeHorizon = 1.0f / ( a.config.timeHorizon > 0.05f ? a.config.timeHorizon : 0.05f );
        for ( size_t k = 0U; k < neighborLimit; ++k )
        {
            const SAgentEntry& b = m_agents[ neighbors[ k ].index ];
            const OrcaInternal::SVec2 relPos = OrcaInternal::SVec2( b.position.x, b.position.z ) - posA;
            const OrcaInternal::SVec2 relVel = velA - OrcaInternal::SVec2( b.velocity.x, b.velocity.z );
            const Float32 distSq = OrcaInternal::AbsSq( relPos );
            const Float32 combinedRadius = a.config.radius + b.config.radius;
            const Float32 combinedRadiusSq = combinedRadius * combinedRadius;

            OrcaInternal::SOrcaLine line;
            OrcaInternal::SVec2 u;

            if ( distSq > combinedRadiusSq )
            {
                const OrcaInternal::SVec2 w = relVel - relPos * invTimeHorizon;
                const Float32 wLenSq = OrcaInternal::AbsSq( w );
                const Float32 dotProd = OrcaInternal::Dot( w, relPos );

                if ( dotProd < 0.0f && dotProd * dotProd > combinedRadiusSq * wLenSq )
                {
                    const Float32 wLen = static_cast< Float32 >( sqrt( wLenSq ) );
                    const OrcaInternal::SVec2 unitW = w / ( wLen > 1e-6f ? wLen : 1.0f );
                    line.dir = OrcaInternal::SVec2( unitW.z, -unitW.x );
                    u = unitW * ( combinedRadius * invTimeHorizon - wLen );
                }
                else
                {
                    const Float32 leg = static_cast< Float32 >( sqrt( distSq - combinedRadiusSq ) );
                    if ( OrcaInternal::Det( relPos, w ) > 0.0f )
                        line.dir = OrcaInternal::SVec2( relPos.x * leg - relPos.z * combinedRadius, relPos.x * combinedRadius + relPos.z * leg ) / distSq;
                    else
                        line.dir = OrcaInternal::SVec2( -( relPos.x * leg + relPos.z * combinedRadius ), -( -relPos.x * combinedRadius + relPos.z * leg ) ) / distSq;

                    const Float32 dotProd2 = OrcaInternal::Dot( relVel, line.dir );
                    u = line.dir * dotProd2 - relVel;
                }
            }
            else
            {
                const OrcaInternal::SVec2 w = relVel - relPos * invTimeStep;
                const Float32 wLen = OrcaInternal::Abs( w );
                const OrcaInternal::SVec2 unitW = wLen > 1e-6f ? ( w / wLen ) : OrcaInternal::NormalizeSafe( relPos * -1.0f );
                line.dir = OrcaInternal::SVec2( unitW.z, -unitW.x );
                u = unitW * ( combinedRadius * invTimeStep - wLen );
            }

            const Float32 weight = OrcaInternal::ComputePriorityAvoidanceWeight( a.config, b.config );
            line.point = velA + u * weight;
            orcaLines.push_back( line );
        }

        OrcaInternal::SVec2 newVel;
        const size_t lineFail = OrcaInternal::LinearProgram2( orcaLines, a.config.maxSpeed, prefA, false, newVel );
        if ( lineFail < orcaLines.size() )
            OrcaInternal::LinearProgram3( orcaLines, numObstLines, lineFail, a.config.maxSpeed, newVel );

        /* Clamp acceleration */
        if ( a.config.maxAcceleration > 0.0f )
        {
            const OrcaInternal::SVec2 dv = newVel - velA;
            const Float32 maxDv = a.config.maxAcceleration * deltaSeconds;
            const Float32 dvLen = OrcaInternal::Abs( dv );
            if ( dvLen > maxDv && dvLen > 1e-6f )
                newVel = velA + dv * ( maxDv / dvLen );
        }

        m_agents[ i ].computedNewVelocity = MATH::TFloat32Vector3D( newVel.x, 0.0f, newVel.z );
    }

    /* Phase 4: Commit velocities, integrate positions (with NavMesh clamping), and update facing yaw */
    for ( size_t i = 0U; i < m_agents.size(); ++i )
    {
        SAgentEntry& a = m_agents[ i ];
        const MATH::TFloat32Vector3D oldPos = a.position;
        a.velocity = a.computedNewVelocity;

        if ( a.follower.IsOnOffMeshLink() )
        {
            a.position.x += a.velocity.x * deltaSeconds;
            a.position.y += a.velocity.y * deltaSeconds;
            a.position.z += a.velocity.z * deltaSeconds;
        }
        else
        {
            MATH::TFloat32Vector3D candidate = oldPos;
            candidate.x += a.velocity.x * deltaSeconds;
            candidate.z += a.velocity.z * deltaSeconds;

            if ( GUCEF_NULL != pathfinder )
            {
                const CString& filter = a.activeRequest.GetFilterClass().IsNULLOrEmpty()
                                            ? a.config.defaultFilterClass
                                            : a.activeRequest.GetFilterClass();
                if ( a.config.clampToNavMesh && OrcaInternal::DistSqXZ( oldPos, candidate ) > 1e-8f )
                {
                    if ( !pathfinder->HasLineOfSight( oldPos, candidate, filter ) )
                    {
                        MATH::TFloat32Vector3D clamped;
                        if ( pathfinder->ProjectPoint( candidate, filter, clamped ) )
                        {
                            candidate.x = clamped.x;
                            candidate.z = clamped.z;
                            candidate.y = clamped.y;
                        }
                    }
                }
                MATH::TFloat32Vector3D snapped;
                if ( pathfinder->ProjectPoint( candidate, filter, snapped ) )
                    candidate.y = snapped.y;
            }
            a.position = candidate;
        }

        if ( a.config.updateRotation )
        {
            const Float32 speedSq = a.velocity.x * a.velocity.x + a.velocity.z * a.velocity.z;
            if ( speedSq > 1e-4f && !a.activeRequest.IsStrafeAllowed() )
            {
                const Float32 targetYaw = static_cast< Float32 >( atan2( a.velocity.x, a.velocity.z ) );
                const Float32 diff = OrcaInternal::WrapAnglePi( targetYaw - a.yawRadians );
                const Float32 maxTurn = a.config.angularSpeedDegPerSec * ( OrcaInternal::kPi / 180.0f ) * deltaSeconds;
                if ( fabs( diff ) <= maxTurn )
                    a.yawRadians = targetYaw;
                else
                    a.yawRadians = OrcaInternal::WrapAnglePi( a.yawRadians + ( diff > 0.0f ? maxTurn : -maxTurn ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CBehaveCrowdAgentAdapter IMPLEMENTATION                            //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveCrowdAgentAdapter::CBehaveCrowdAgentAdapter( CBehaveCrowdManager* manager,
                                                    UInt32 agentId,
                                                    const CIPathfinder* pathfinder,
                                                    const CIObjectLocationProvider* objectProvider )
    : CIBehaveAgent()
    , m_manager( manager )
    , m_agentId( agentId )
    , m_pathfinder( pathfinder )
    , m_objectProvider( objectProvider )
{
}

CBehaveCrowdAgentAdapter::~CBehaveCrowdAgentAdapter()
{
}

bool
CBehaveCrowdAgentAdapter::MoveTo( const CBehaveMoveRequest& request, CBehaveMoveHandle& handle )
{
    if ( GUCEF_NULL == m_manager )
        return false;
    return m_manager->StartMove( m_agentId, request, m_pathfinder, handle );
}

TBehaveMoveStatus
CBehaveCrowdAgentAdapter::GetMoveStatus( const CBehaveMoveHandle& handle ) const
{
    if ( GUCEF_NULL == m_manager )
        return BEHAVEMOVESTATUS_FAILED;
    return m_manager->GetMoveStatus( m_agentId, handle );
}

void
CBehaveCrowdAgentAdapter::AbortMove( const CBehaveMoveHandle& handle )
{
    if ( GUCEF_NULL != m_manager )
        m_manager->AbortMove( m_agentId, handle );
}

bool
CBehaveCrowdAgentAdapter::GetLocation( MATH::TFloat32Vector3D& location ) const
{
    if ( GUCEF_NULL == m_manager )
        return false;
    return m_manager->GetAgentPosition( m_agentId, location );
}

bool
CBehaveCrowdAgentAdapter::GetLocationOf( const UInt64 objectId, MATH::TFloat32Vector3D& location ) const
{
    if ( GUCEF_NULL == m_objectProvider )
        return false;
    return m_objectProvider->GetLocationOf( objectId, location );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace BEHAVETREE */
} /* namespace GUCEF */
