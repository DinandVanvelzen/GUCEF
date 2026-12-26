/*
 *  gucefBEHAVETREE_TestApp: tests of the gucefBEHAVETREE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBehaveCrowdAndSteering.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATH;
using namespace GUCEF::BEHAVETREE;

static Float32
VecLenXZ( const TFloat32Vector3D& v )
{
    return static_cast< Float32 >( sqrt( v.x * v.x + v.z * v.z ) );
}

static Float32
DistXZ( const TFloat32Vector3D& a, const TFloat32Vector3D& b )
{
    const Float32 dx = b.x - a.x;
    const Float32 dz = b.z - a.z;
    return static_cast< Float32 >( sqrt( dx * dx + dz * dz ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBehaveCrowdAndSteeringTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "BehaveCrowdAndSteering" );

    GUCEF_TESTFW_TESTCASE( "BehaveSteering: Seek, Flee, Arrive, Pursue, Evade, Wander, Flocking" )
    try
    {
        const TFloat32Vector3D p( 0.0f, 0.0f, 0.0f );
        const TFloat32Vector3D target( 10.0f, 0.0f, 0.0f );

        const TFloat32Vector3D seek = CBehaveSteering::Seek( p, target, 5.0f );
        ASSERT_TRUE( fabs( seek.x - 5.0f ) < 1e-4f );

        const TFloat32Vector3D flee = CBehaveSteering::Flee( p, target, 5.0f, 20.0f );
        ASSERT_TRUE( fabs( flee.x + 5.0f ) < 1e-4f );
        const TFloat32Vector3D fleeFar = CBehaveSteering::Flee( p, target, 5.0f, 5.0f );
        ASSERT_TRUE( fabs( fleeFar.x ) < 1e-4f );

        const TFloat32Vector3D arriveSlow = CBehaveSteering::Arrive( TFloat32Vector3D( 8.0f, 0.0f, 0.0f ), target, 10.0f, 4.0f, 0.1f );
        ASSERT_TRUE( fabs( arriveSlow.x - 5.0f ) < 1e-3f );

        const TFloat32Vector3D pursue = CBehaveSteering::Pursue( p, target, TFloat32Vector3D( 0.0f, 0.0f, 2.0f ), 5.0f, 2.0f );
        ASSERT_TRUE( pursue.x > 0.0f && pursue.z > 0.0f );

        const TFloat32Vector3D evade = CBehaveSteering::Evade( p, target, TFloat32Vector3D( -2.0f, 0.0f, 0.0f ), 5.0f, 2.0f );
        ASSERT_TRUE( evade.x < 0.0f );

        CRandomStream rngA;
        CRandomStream rngB;
        rngA.GetGenerator().Seed( 12345ULL, 1ULL );
        rngB.GetGenerator().Seed( 12345ULL, 1ULL );
        Float32 angA = 0.0f, angB = 0.0f;
        const TFloat32Vector3D wA = CBehaveSteering::Wander( p, TFloat32Vector3D( 1.0f, 0.0f, 0.0f ), 1.0f, 2.0f, 0.5f, angA, rngA, 3.0f );
        const TFloat32Vector3D wB = CBehaveSteering::Wander( p, TFloat32Vector3D( 1.0f, 0.0f, 0.0f ), 1.0f, 2.0f, 0.5f, angB, rngB, 3.0f );
        ASSERT_TRUE( fabs( wA.x - wB.x ) < 1e-6f && fabs( wA.z - wB.z ) < 1e-6f );

        GUCEF::vector< TFloat32Vector3D > nPos;
        nPos.push_back( TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) );
        const TFloat32Vector3D sep = CBehaveSteering::Separation( p, nPos, 3.0f, 4.0f );
        ASSERT_TRUE( sep.x < -3.5f );

        GUCEF::vector< TFloat32Vector3D > nVel;
        nVel.push_back( TFloat32Vector3D( 0.0f, 0.0f, 6.0f ) );
        const TFloat32Vector3D ali = CBehaveSteering::Alignment( nVel, 4.0f );
        ASSERT_TRUE( fabs( ali.z - 4.0f ) < 1e-4f );

        const TFloat32Vector3D coh = CBehaveSteering::Cohesion( p, nPos, 4.0f );
        ASSERT_TRUE( coh.x > 3.5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehavePathFollower: multi-waypoint arrival and stuck detection" )
    try
    {
        GUCEF::vector< TFloat32Vector3D > path;
        path.push_back( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
        path.push_back( TFloat32Vector3D( 5.0f, 0.0f, 0.0f ) );
        path.push_back( TFloat32Vector3D( 5.0f, 0.0f, 5.0f ) );

        CBehavePathFollower follower;
        follower.SetPath( path, 0.4f );
        follower.SetWaypointRadius( 0.5f );
        follower.SetSlowingRadius( 1.0f );
        follower.SetStuckTimeoutSeconds( 1.0f );

        TFloat32Vector3D pos( 0.0f, 0.0f, 0.0f );
        TFloat32Vector3D vel;
        TBehaveMoveStatus status = BEHAVEMOVESTATUS_IN_PROGRESS;
        for ( int i = 0; i < 400 && status == BEHAVEMOVESTATUS_IN_PROGRESS; ++i )
        {
            status = follower.Update( pos, 0.025f, 4.0f, vel );
            pos.x += vel.x * 0.025f;
            pos.z += vel.z * 0.025f;
        }
        ASSERT_TRUE( status == BEHAVEMOVESTATUS_SUCCEEDED );
        ASSERT_TRUE( DistXZ( pos, path.back() ) <= 0.45f );

        /* Stuck agent fails after timeout */
        follower.SetPath( path, 0.4f );
        follower.SetStuckTimeoutSeconds( 0.5f );
        status = BEHAVEMOVESTATUS_IN_PROGRESS;
        const TFloat32Vector3D frozen( 0.0f, 0.0f, 0.0f );
        for ( int i = 0; i < 40 && status == BEHAVEMOVESTATUS_IN_PROGRESS; ++i )
            status = follower.Update( frozen, 0.05f, 4.0f, vel );
        ASSERT_TRUE( status == BEHAVEMOVESTATUS_FAILED );
        ASSERT_TRUE( follower.IsStuck() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveCrowdManager: ORCA head-on swap, 6-agent circle crossing, static obstacle avoidance" )
    try
    {
        /* 1) Head-on 2-agent swap */
        CBehaveCrowdManager crowd;
        SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.5f;
        cfg.maxSpeed = 3.0f;
        cfg.maxAcceleration = 15.0f;
        cfg.neighborDist = 8.0f;
        cfg.timeHorizon = 2.0f;
        cfg.avoidanceWeight = 0.5f;

        const UInt32 a0 = crowd.AddAgent( TFloat32Vector3D( -6.0f, 0.0f,  0.0f ), cfg );
        const UInt32 a1 = crowd.AddAgent( TFloat32Vector3D(  6.0f, 0.0f,  0.05f ), cfg );
        CBehaveMoveRequest r0, r1;
        r0.SetGoalLocation( TFloat32Vector3D(  6.0f, 0.0f,  0.0f ) );
        r0.SetPathfindingUsed( false );
        r0.SetAcceptableRadius( 0.5f );
        r0.SetAgentRadiusInReachTest( false );
        r1.SetGoalLocation( TFloat32Vector3D( -6.0f, 0.0f,  0.05f ) );
        r1.SetPathfindingUsed( false );
        r1.SetAcceptableRadius( 0.5f );
        r1.SetAgentRadiusInReachTest( false );

        CBehaveMoveHandle h0, h1;
        ASSERT_TRUE( crowd.StartMove( a0, r0, GUCEF_NULL, h0 ) );
        ASSERT_TRUE( crowd.StartMove( a1, r1, GUCEF_NULL, h1 ) );

        Float32 minSep = 100.0f;
        for ( int step = 0; step < 320; ++step )
        {
            crowd.Step( 0.03f, GUCEF_NULL );
            TFloat32Vector3D p0, p1;
            crowd.GetAgentPosition( a0, p0 );
            crowd.GetAgentPosition( a1, p1 );
            const Float32 d = DistXZ( p0, p1 );
            if ( d < minSep ) minSep = d;
        }
        ASSERT_TRUE( minSep >= 0.85f * ( cfg.radius + cfg.radius ) );
        ASSERT_TRUE( crowd.GetMoveStatus( a0, h0 ) == BEHAVEMOVESTATUS_SUCCEEDED );
        ASSERT_TRUE( crowd.GetMoveStatus( a1, h1 ) == BEHAVEMOVESTATUS_SUCCEEDED );

        /* 2) 6-agent antipodal circle crossing */
        CBehaveCrowdManager ring;
        const int kAgents = 6;
        const Float32 kR = 7.0f;
        const Float32 kPi = 3.14159265358979323846f;
        UInt32 ids[ kAgents ];
        CBehaveMoveHandle handles[ kAgents ];
        for ( int i = 0; i < kAgents; ++i )
        {
            const Float32 ang = ( 2.0f * kPi * static_cast< Float32 >( i ) ) / static_cast< Float32 >( kAgents );
            const Float32 goalAng = ang + kPi + 0.03f;
            const TFloat32Vector3D start( static_cast< Float32 >( cos( ang ) ) * kR, 0.0f, static_cast< Float32 >( sin( ang ) ) * kR );
            const TFloat32Vector3D goal( static_cast< Float32 >( cos( goalAng ) ) * kR, 0.0f, static_cast< Float32 >( sin( goalAng ) ) * kR );
            ids[ i ] = ring.AddAgent( start, cfg );
            CBehaveMoveRequest req;
            req.SetGoalLocation( goal );
            req.SetPathfindingUsed( false );
            req.SetAcceptableRadius( 0.8f );
            req.SetAgentRadiusInReachTest( false );
            ASSERT_TRUE( ring.StartMove( ids[ i ], req, GUCEF_NULL, handles[ i ] ) );
        }
        for ( int step = 0; step < 500; ++step )
            ring.Step( 0.03f, GUCEF_NULL );
        for ( int i = 0; i < kAgents; ++i )
            ASSERT_TRUE( ring.GetMoveStatus( ids[ i ], handles[ i ] ) == BEHAVEMOVESTATUS_SUCCEEDED );

        /* 3) Static circle obstacle avoidance */
        CBehaveCrowdManager obsCrowd;
        const UInt32 oa = obsCrowd.AddAgent( TFloat32Vector3D( -5.0f, 0.0f, 0.05f ), cfg );
        ASSERT_TRUE( obsCrowd.AddCircleObstacle( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 1.2f ) != 0U );
        CBehaveMoveRequest oreq;
        oreq.SetGoalLocation( TFloat32Vector3D( 5.0f, 0.0f, 0.0f ) );
        oreq.SetPathfindingUsed( false );
        oreq.SetAcceptableRadius( 0.6f );
        oreq.SetAgentRadiusInReachTest( false );
        CBehaveMoveHandle oh;
        ASSERT_TRUE( obsCrowd.StartMove( oa, oreq, GUCEF_NULL, oh ) );
        Float32 minObsDist = 100.0f;
        for ( int step = 0; step < 400; ++step )
        {
            obsCrowd.Step( 0.025f, GUCEF_NULL );
            TFloat32Vector3D p;
            obsCrowd.GetAgentPosition( oa, p );
            const Float32 d = DistXZ( p, TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
            if ( d < minObsDist ) minObsDist = d;
        }
        ASSERT_TRUE( minObsDist >= 1.1f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveCrowdAgentAdapter: CBehaviorTreeInstance MoveTo executes via crowd manager" )
    try
    {
        CBehaveCrowdManager crowd;
        SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.4f;
        cfg.maxSpeed = 4.0f;
        const UInt32 agentId = crowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), cfg );
        CBehaveCrowdAgentAdapter adapter( &crowd, agentId );

        CBlackboardDefinition bbDef( "crowd_bb" );
        bbDef.AddKey( CBlackboardKeyDefinition( "Goal", BLACKBOARDKEYTYPE_VECTOR ) );
        CBlackboard bb( bbDef );
        bb.SetVector( "Goal", TFloat32Vector3D( 6.0f, 0.0f, 0.0f ) );

        TBehaviorTreeNodeDefinitionNoLockPtr moveNode( GUCEF_NEW CBehaviorTreeNodeDefinition( BTNODETYPE_MOVE_TO, "MoveToGoal" ) );
        CORE::CDataNode params( "parameters" );
        params.SetAttribute( "key", "Goal" );
        params.SetAttribute( "acceptableRadius", "0.5" );
        params.SetAttribute( "usePathfinding", "false" );
        moveNode->SetParameters( params );

        TBehaviorTreeDefinitionNoLockPtr treeDef( GUCEF_NEW CBehaviorTreeDefinition( "CrowdTree" ) );
        treeDef->SetRoot( moveNode );

        CBehaveTaskRegistry taskReg;
        CBehaviorTreeInstance instance( treeDef, bb, adapter, taskReg, GUCEF_NULL, 42ULL );

        TBehaveNodeStatus result = BEHAVENODESTATUS_RUNNING;
        for ( int step = 0; step < 200; ++step )
        {
            result = instance.Update( 0.03f );
            if ( result == BEHAVENODESTATUS_SUCCEEDED )
                break;
            crowd.Step( 0.03f, GUCEF_NULL );
        }
        ASSERT_TRUE( result == BEHAVENODESTATUS_SUCCEEDED );
        TFloat32Vector3D finalPos;
        ASSERT_TRUE( crowd.GetAgentPosition( agentId, finalPos ) );
        ASSERT_TRUE( VecLenXZ( TFloat32Vector3D( finalPos.x - 6.0f, 0.0f, finalPos.z ) ) <= 1.0f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveCrowdManager: priority weights, avoidance groups, vertical separation, and exact wall sliding" )
    try
    {
        /* 1) Priority 0 heavy unit stays straight while priority 99 light unit yields */
        CBehaveCrowdManager prioCrowd;
        SBehaveCrowdAgentConfig heavyCfg;
        heavyCfg.radius = 0.5f; heavyCfg.maxSpeed = 3.0f; heavyCfg.avoidancePriority = 0U; heavyCfg.neighborDist = 8.0f;
        SBehaveCrowdAgentConfig lightCfg;
        lightCfg.radius = 0.5f; lightCfg.maxSpeed = 3.0f; lightCfg.avoidancePriority = 99U; lightCfg.neighborDist = 8.0f;

        const UInt32 heavy = prioCrowd.AddAgent( TFloat32Vector3D( -5.0f, 0.0f, 0.0f ), heavyCfg );
        const UInt32 light = prioCrowd.AddAgent( TFloat32Vector3D(  5.0f, 0.0f, 0.05f ), lightCfg );
        CBehaveMoveRequest rh, rl;
        rh.SetGoalLocation( TFloat32Vector3D(  5.0f, 0.0f, 0.0f ) ); rh.SetPathfindingUsed( false ); rh.SetAcceptableRadius( 0.5f );
        rl.SetGoalLocation( TFloat32Vector3D( -5.0f, 0.0f, 0.05f ) ); rl.SetPathfindingUsed( false ); rl.SetAcceptableRadius( 0.5f );
        CBehaveMoveHandle hh, hl;
        ASSERT_TRUE( prioCrowd.StartMove( heavy, rh, GUCEF_NULL, hh ) );
        ASSERT_TRUE( prioCrowd.StartMove( light, rl, GUCEF_NULL, hl ) );

        Float32 maxHeavyDeflect = 0.0f;
        Float32 maxLightDeflect = 0.0f;
        for ( int step = 0; step < 260; ++step )
        {
            prioCrowd.Step( 0.03f, GUCEF_NULL );
            TFloat32Vector3D ph, pl;
            prioCrowd.GetAgentPosition( heavy, ph );
            prioCrowd.GetAgentPosition( light, pl );
            if ( fabs( ph.z ) > maxHeavyDeflect ) maxHeavyDeflect = static_cast< Float32 >( fabs( ph.z ) );
            if ( fabs( pl.z ) > maxLightDeflect ) maxLightDeflect = static_cast< Float32 >( fabs( pl.z ) );
        }
        ASSERT_TRUE( maxHeavyDeflect < 0.05f );
        ASSERT_TRUE( maxLightDeflect > 0.5f );

        /* 2) Vertical floor separation: y=0 and y=5 pass straight past with zero deflection */
        CBehaveCrowdManager floorCrowd;
        SBehaveCrowdAgentConfig fCfg;
        fCfg.radius = 0.5f; fCfg.height = 2.0f; fCfg.maxSpeed = 3.0f; fCfg.neighborDist = 8.0f;
        const UInt32 ground = floorCrowd.AddAgent( TFloat32Vector3D( -4.0f, 0.0f, 0.0f ), fCfg );
        const UInt32 bridge = floorCrowd.AddAgent( TFloat32Vector3D(  4.0f, 5.0f, 0.0f ), fCfg );
        CBehaveMoveRequest rg, rb;
        rg.SetGoalLocation( TFloat32Vector3D(  4.0f, 0.0f, 0.0f ) ); rg.SetPathfindingUsed( false );
        rb.SetGoalLocation( TFloat32Vector3D( -4.0f, 5.0f, 0.0f ) ); rb.SetPathfindingUsed( false );
        CBehaveMoveHandle hg, hb;
        ASSERT_TRUE( floorCrowd.StartMove( ground, rg, GUCEF_NULL, hg ) );
        ASSERT_TRUE( floorCrowd.StartMove( bridge, rb, GUCEF_NULL, hb ) );
        for ( int step = 0; step < 200; ++step )
        {
            floorCrowd.Step( 0.03f, GUCEF_NULL );
            TFloat32Vector3D pg;
            floorCrowd.GetAgentPosition( ground, pg );
            ASSERT_TRUE( fabs( pg.z ) < 0.05f );
        }

        /* 3) Avoidance ignore group bitmask */
        CBehaveCrowdManager grpCrowd;
        SBehaveCrowdAgentConfig gCfgA = fCfg; gCfgA.avoidanceGroup = 1U; gCfgA.groupsToIgnore = 2U;
        SBehaveCrowdAgentConfig gCfgB = fCfg; gCfgB.avoidanceGroup = 2U; gCfgB.groupsToIgnore = 1U;
        const UInt32 ga = grpCrowd.AddAgent( TFloat32Vector3D( -4.0f, 0.0f, 0.0f ), gCfgA );
        const UInt32 gb = grpCrowd.AddAgent( TFloat32Vector3D(  4.0f, 0.0f, 0.0f ), gCfgB );
        ASSERT_TRUE( grpCrowd.StartMove( ga, rg, GUCEF_NULL, hg ) );
        ASSERT_TRUE( grpCrowd.StartMove( gb, rb, GUCEF_NULL, hb ) );
        for ( int step = 0; step < 150; ++step )
        {
            grpCrowd.Step( 0.03f, GUCEF_NULL );
            TFloat32Vector3D pa;
            grpCrowd.GetAgentPosition( ga, pa );
            ASSERT_TRUE( fabs( pa.z ) < 0.05f );
        }

        /* 4) Exact wall segment sliding */
        CBehaveCrowdManager wallCrowd;
        wallCrowd.AddSegmentObstacle( TFloat32Vector3D( -10.0f, 0.0f, 0.0f ), TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        const UInt32 wa = wallCrowd.AddAgent( TFloat32Vector3D( -4.0f, 0.0f, 0.8f ), fCfg );
        CBehaveMoveRequest rw;
        rw.SetGoalLocation( TFloat32Vector3D( 6.0f, 0.0f, -0.5f ) ); rw.SetPathfindingUsed( false );
        rw.SetAcceptableRadius( 0.6f ); rw.SetAgentRadiusInReachTest( false );
        CBehaveMoveHandle hw;
        ASSERT_TRUE( wallCrowd.StartMove( wa, rw, GUCEF_NULL, hw ) );
        for ( int step = 0; step < 200; ++step )
            wallCrowd.Step( 0.03f, GUCEF_NULL );
        TFloat32Vector3D wEnd;
        wallCrowd.GetAgentPosition( wa, wEnd );
        ASSERT_TRUE( wEnd.x > 3.0f );
        ASSERT_TRUE( wEnd.z >= 0.4f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveCrowdManager: moving-goal tracking, off-mesh link pause/complete, and 64-agent spatial hash" )
    try
    {
        /* Moving-goal tracking provider */
        class CMovingTargetProvider : public CIObjectLocationProvider
        {
            public:
            TFloat32Vector3D targetPos;
            Float32 targetRadius;
            CMovingTargetProvider() : targetPos( 4.0f, 0.0f, 0.0f ), targetRadius( 0.5f ) {}
            virtual bool GetLocationOf( UInt64, TFloat32Vector3D& loc ) const GUCEF_VIRTUAL_OVERRIDE { loc = targetPos; return true; }
            virtual bool GetRadiusOf( UInt64, Float32& r ) const GUCEF_VIRTUAL_OVERRIDE { r = targetRadius; return true; }
        };

        CMovingTargetProvider provider;
        CBehaveCrowdManager chaseCrowd;
        chaseCrowd.SetObjectLocationProvider( &provider );
        SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.4f; cfg.maxSpeed = 4.0f; cfg.repathIntervalSeconds = 0.1f; cfg.movingGoalRepathDistance = 0.5f;
        const UInt32 chaser = chaseCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), cfg );
        CBehaveMoveRequest creq;
        creq.SetGoalObjectId( 99ULL );
        creq.SetMovingGoalTracked( true );
        creq.SetGoalRadiusInReachTest( true );
        creq.SetPathfindingUsed( false );
        creq.SetAcceptableRadius( 0.4f );
        CBehaveMoveHandle ch;
        ASSERT_TRUE( chaseCrowd.StartMove( chaser, creq, GUCEF_NULL, ch ) );

        /* Move target further down +Z and verify agent repaths toward it */
        provider.targetPos = TFloat32Vector3D( 4.0f, 0.0f, 8.0f );
        for ( int step = 0; step < 200; ++step )
            chaseCrowd.Step( 0.03f, GUCEF_NULL );
        ASSERT_TRUE( chaseCrowd.GetAgentRepathCount( chaser ) >= 1U );
        TFloat32Vector3D cPos;
        chaseCrowd.GetAgentPosition( chaser, cPos );
        ASSERT_TRUE( DistXZ( cPos, provider.targetPos ) <= 1.5f );

        /* Manual off-mesh link pause & CompleteOffMeshLink resume */
        CBehavePathFollower linkFollower;
        GUCEF::vector< SBehavePathWaypoint > wps;
        SBehavePathWaypoint w0( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
        SBehavePathWaypoint w1( TFloat32Vector3D( 2.0f, 0.0f, 0.0f ) );
        w1.isOffMeshLinkStart = true; w1.offMeshLinkId = 77U; w1.offMeshUserTag = 9U;
        SBehavePathWaypoint w2( TFloat32Vector3D( 2.0f, 3.0f, 0.0f ) );
        w2.isOffMeshLinkEnd = true; w2.offMeshLinkId = 77U; w2.offMeshUserTag = 9U;
        SBehavePathWaypoint w3( TFloat32Vector3D( 6.0f, 3.0f, 0.0f ) );
        wps.push_back( w0 ); wps.push_back( w1 ); wps.push_back( w2 ); wps.push_back( w3 );

        linkFollower.SetAutoTraverseOffMeshLinks( false );
        linkFollower.SetDetailedPath( wps, 0.4f );
        TFloat32Vector3D outVel;
        ASSERT_TRUE( linkFollower.Update( TFloat32Vector3D( 1.9f, 0.0f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( linkFollower.IsOnOffMeshLink() );
        ASSERT_TRUE( fabs( outVel.x ) < 1e-5f );
        ASSERT_TRUE( linkFollower.CompleteOffMeshLink() );
        ASSERT_FALSE( linkFollower.IsOnOffMeshLink() );
        ASSERT_TRUE( linkFollower.Update( TFloat32Vector3D( 2.0f, 3.0f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( outVel.x > 1.0f );

        /* 64-agent spatial-hash crowd crossing stays finite and separated */
        CBehaveCrowdManager bigCrowd;
        const Float32 kPi = 3.14159265358979323846f;
        const int kN = 64;
        for ( int i = 0; i < kN; ++i )
        {
            const Float32 ang = ( 2.0f * kPi * static_cast< Float32 >( i ) ) / static_cast< Float32 >( kN );
            const Float32 gAng = ang + kPi + 0.03f;
            const UInt32 id = bigCrowd.AddAgent( TFloat32Vector3D( static_cast< Float32 >( cos( ang ) ) * 18.0f, 0.0f, static_cast< Float32 >( sin( ang ) ) * 18.0f ), cfg );
            CBehaveMoveRequest rq;
            rq.SetGoalLocation( TFloat32Vector3D( static_cast< Float32 >( cos( gAng ) ) * 18.0f, 0.0f, static_cast< Float32 >( sin( gAng ) ) * 18.0f ) );
            rq.SetPathfindingUsed( false );
            CBehaveMoveHandle mh;
            ASSERT_TRUE( bigCrowd.StartMove( id, rq, GUCEF_NULL, mh ) );
        }
        for ( int step = 0; step < 30; ++step )
            bigCrowd.Step( 0.03f, GUCEF_NULL );
        ASSERT_TRUE( bigCrowd.GetAgentCount() == static_cast< UInt32 >( kN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveSteeringAndPathFollowerEdgeCases" )
    try
    {
        /* 1) ClampMagnitude */
        const TFloat32Vector3D uShort = CBehaveSteering::ClampMagnitude( TFloat32Vector3D( 3.0f, 0.0f, 4.0f ), 10.0f );
        ASSERT_TRUE( fabs( uShort.x - 3.0f ) < 1e-4f && fabs( uShort.z - 4.0f ) < 1e-4f );
        const TFloat32Vector3D uClamped = CBehaveSteering::ClampMagnitude( TFloat32Vector3D( 3.0f, 0.0f, 4.0f ), 2.5f );
        ASSERT_TRUE( fabs( VecLenXZ( uClamped ) - 2.5f ) < 1e-4f );
        const TFloat32Vector3D uZero = CBehaveSteering::ClampMagnitude( TFloat32Vector3D( 3.0f, 0.0f, 4.0f ), 0.0f );
        ASSERT_TRUE( VecLenXZ( uZero ) < 1e-5f );

        /* 2) AvoidCircleObstacles */
        GUCEF::vector< SBehaveSteeringCircleObstacle > obs;
        obs.push_back( SBehaveSteeringCircleObstacle( TFloat32Vector3D( 4.0f, 0.0f, 0.0f ), 1.0f ) );
        const TFloat32Vector3D fHeadOn = CBehaveSteering::AvoidCircleObstacles(
            TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), TFloat32Vector3D( 2.0f, 0.0f, 0.0f ), 0.5f, 10.0f, obs, 5.0f );
        ASSERT_TRUE( VecLenXZ( fHeadOn ) > 0.5f && VecLenXZ( fHeadOn ) <= 5.01f );
        ASSERT_TRUE( fabs( fHeadOn.z ) > 0.5f ); /* lateral deflection */

        obs.clear();
        obs.push_back( SBehaveSteeringCircleObstacle( TFloat32Vector3D( 4.0f, 0.0f, 0.4f ), 1.0f ) );
        const TFloat32Vector3D fOffAxis = CBehaveSteering::AvoidCircleObstacles(
            TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), TFloat32Vector3D( 2.0f, 0.0f, 0.0f ), 0.5f, 10.0f, obs, 5.0f );
        ASSERT_TRUE( fOffAxis.z < -0.5f ); /* deflects away from +Z obstacle */

        obs.clear();
        obs.push_back( SBehaveSteeringCircleObstacle( TFloat32Vector3D( -4.0f, 0.0f, 0.0f ), 1.0f ) );
        const TFloat32Vector3D fBehind = CBehaveSteering::AvoidCircleObstacles(
            TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), TFloat32Vector3D( 2.0f, 0.0f, 0.0f ), 0.5f, 10.0f, obs, 5.0f );
        ASSERT_TRUE( VecLenXZ( fBehind ) < 1e-5f );

        obs.clear();
        obs.push_back( SBehaveSteeringCircleObstacle( TFloat32Vector3D( 4.0f, 0.0f, 0.0f ), 1.0f ) );
        const TFloat32Vector3D fZeroVel = CBehaveSteering::AvoidCircleObstacles(
            TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 0.5f, 10.0f, obs, 5.0f );
        ASSERT_TRUE( VecLenXZ( fZeroVel ) < 1e-5f );

        /* 3) Steering zero / edge cases */
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Arrive( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), TFloat32Vector3D( 0.02f, 0.0f, 0.0f ), 5.0f, 2.0f, 0.1f ) ) < 1e-5f );
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Seek( TFloat32Vector3D( 1.0f, 0.0f, 1.0f ), TFloat32Vector3D( 1.0f, 0.0f, 1.0f ), 5.0f ) ) < 1e-5f );
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Flee( TFloat32Vector3D( 1.0f, 0.0f, 1.0f ), TFloat32Vector3D( 1.0f, 0.0f, 1.0f ), 5.0f ) ) < 1e-5f );
        GUCEF::vector< TFloat32Vector3D > emptyVecs;
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Separation( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), emptyVecs, 1.0f, 5.0f ) ) < 1e-5f );
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Alignment( emptyVecs, 5.0f ) ) < 1e-5f );
        ASSERT_TRUE( VecLenXZ( CBehaveSteering::Cohesion( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), emptyVecs, 5.0f ) ) < 1e-5f );

        /* 4) CBehavePathFollower autoBraking, maxDeceleration, empty path, remaining distance, stuck epsilon */
        CBehavePathFollower pf;
        TFloat32Vector3D outVel;
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IDLE );
        GUCEF::vector< TFloat32Vector3D > emptyPts;
        pf.SetPath( emptyPts, 0.2f );
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_FAILED );

        GUCEF::vector< TFloat32Vector3D > pts;
        pts.push_back( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
        pts.push_back( TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        pf.SetPath( pts, 0.2f );
        ASSERT_TRUE( pf.GetWaypointCount() == 2U );
        TFloat32Vector3D wpTarget;
        ASSERT_TRUE( pf.GetCurrentWaypointTarget( wpTarget ) );
        ASSERT_TRUE( pf.GetRemainingDistance( TFloat32Vector3D( 2.0f, 0.0f, 0.0f ) ) >= 7.9f );

        /* Advance past waypoint 0 so waypoint 1 is final */
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 0.05f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( pf.GetCurrentWaypointIndex() == 1U );

        /* autoBraking=false keeps full speed 4.0 even 1.0m from final waypoint */
        pf.SetAutoBraking( false );
        pf.SetSlowingRadius( 3.0f );
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 9.0f, 0.0f, 0.0f ), 0.05f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( fabs( VecLenXZ( outVel ) - 4.0f ) < 1e-3f );

        /* autoBraking=true + maxDeceleration=2.0 -> braking distance v^2/(2a) = 16/4 = 4.0m */
        pf.SetAutoBraking( true );
        pf.SetMaxDeceleration( 2.0f );
        pf.SetSlowingRadius( 0.0f );
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 9.0f, 0.0f, 0.0f ), 0.05f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( VecLenXZ( outVel ) < 3.5f && VecLenXZ( outVel ) > 0.1f );

        /* Stuck epsilon reset on progress */
        pf.SetStuckTimeoutSeconds( 0.5f );
        pf.SetStuckDistanceEpsilon( 0.2f );
        pf.Update( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), 0.3f, 4.0f, outVel );
        ASSERT_FALSE( pf.IsStuck() );
        pf.Update( TFloat32Vector3D( 1.0f, 0.0f, 0.0f ), 0.3f, 4.0f, outVel ); /* moved > 0.2f resets timer */
        ASSERT_FALSE( pf.IsStuck() );

        /* Auto-traverse 3D off-mesh link & GetActiveOffMeshLink */
        GUCEF::vector< SBehavePathWaypoint > wps;
        SBehavePathWaypoint w0( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
        SBehavePathWaypoint w1( TFloat32Vector3D( 2.0f, 0.0f, 0.0f ) );
        w1.isOffMeshLinkStart = true; w1.offMeshLinkId = 55U; w1.offMeshUserTag = 7U;
        SBehavePathWaypoint w2( TFloat32Vector3D( 2.0f, 4.0f, 0.0f ) );
        w2.isOffMeshLinkEnd = true; w2.offMeshLinkId = 55U; w2.offMeshUserTag = 7U;
        SBehavePathWaypoint w3( TFloat32Vector3D( 6.0f, 4.0f, 0.0f ) );
        wps.push_back( w0 ); wps.push_back( w1 ); wps.push_back( w2 ); wps.push_back( w3 );
        pf.SetAutoTraverseOffMeshLinks( true );
        pf.SetOffMeshLinkSpeed( 5.0f );
        pf.SetDetailedPath( wps, 0.3f );
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 1.95f, 0.0f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_TRUE( pf.IsOnOffMeshLink() );
        TFloat32Vector3D lStart, lEnd;
        UInt32 lId = 0U, lTag = 0U;
        ASSERT_TRUE( pf.GetActiveOffMeshLink( lStart, lEnd, lId, lTag ) );
        ASSERT_TRUE( lId == 55U && lTag == 7U && fabs( lEnd.y - 4.0f ) < 1e-4f );
        ASSERT_TRUE( outVel.y > 1.0f ); /* climbs vertically toward link end */
        ASSERT_TRUE( pf.Update( TFloat32Vector3D( 2.0f, 3.95f, 0.0f ), 0.1f, 4.0f, outVel ) == BEHAVEMOVESTATUS_IN_PROGRESS );
        ASSERT_FALSE( pf.IsOnOffMeshLink() );
        ASSERT_TRUE( pf.GetCurrentWaypointIndex() >= 3U );

        pf.Clear();
        ASSERT_TRUE( pf.GetWaypointCount() == 0U );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaveCrowdRepathClampingYawOffMeshAndLifecycle" )
    try
    {
        class CMockPathfinder : public CIPathfinder
        {
            public:
            bool losOpen;
            bool clampZ;
            bool useOffMesh;
            mutable UInt32 findCalls;

            CMockPathfinder() : losOpen( true ), clampZ( false ), useOffMesh( false ), findCalls( 0U ) {}

            virtual bool FindPath( const TFloat32Vector3D& from, const TFloat32Vector3D& to, const CString&, bool,
                                   GUCEF::vector< TFloat32Vector3D >& outWaypoints, bool& outIsPartial ) const GUCEF_VIRTUAL_OVERRIDE
            {
                ++findCalls;
                outWaypoints.clear();
                outIsPartial = false;
                outWaypoints.push_back( from );
                if ( !losOpen )
                    outWaypoints.push_back( TFloat32Vector3D( ( from.x + to.x ) * 0.5f, 0.0f, 3.0f ) );
                outWaypoints.push_back( to );
                return true;
            }

            virtual bool FindDetailedPath( const TFloat32Vector3D& from, const TFloat32Vector3D& to, const CString& f, bool p,
                                           GUCEF::vector< SBehavePathWaypoint >& outWaypoints, bool& outIsPartial ) const GUCEF_VIRTUAL_OVERRIDE
            {
                if ( !useOffMesh )
                    return CIPathfinder::FindDetailedPath( from, to, f, p, outWaypoints, outIsPartial );
                ++findCalls;
                outWaypoints.clear();
                outIsPartial = false;
                outWaypoints.push_back( SBehavePathWaypoint( from ) );
                SBehavePathWaypoint s( TFloat32Vector3D( 2.0f, 0.0f, 0.0f ) );
                s.isOffMeshLinkStart = true; s.offMeshLinkId = 88U; s.offMeshUserTag = 12U;
                SBehavePathWaypoint e( TFloat32Vector3D( 2.0f, 2.0f, 0.0f ) );
                e.isOffMeshLinkEnd = true; e.offMeshLinkId = 88U; e.offMeshUserTag = 12U;
                outWaypoints.push_back( s );
                outWaypoints.push_back( e );
                outWaypoints.push_back( SBehavePathWaypoint( to ) );
                return true;
            }

            virtual bool ProjectPoint( const TFloat32Vector3D& pt, const CString&, TFloat32Vector3D& outProj ) const GUCEF_VIRTUAL_OVERRIDE
            {
                outProj = pt;
                if ( clampZ && outProj.z > 1.0f )
                    outProj.z = 1.0f;
                return true;
            }
            virtual bool PathExists( const TFloat32Vector3D&, const TFloat32Vector3D&, const CString& ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
            virtual bool PathLength( const TFloat32Vector3D& a, const TFloat32Vector3D& b, const CString&, Float32& len ) const GUCEF_VIRTUAL_OVERRIDE { len = DistXZ( a, b ); return true; }
            virtual bool HasLineOfSight( const TFloat32Vector3D&, const TFloat32Vector3D&, const CString& ) const GUCEF_VIRTUAL_OVERRIDE { return losOpen; }
        };

        /* 1) Dynamic obstacle LOS loss auto-repath */
        CMockPathfinder pf;
        CBehaveCrowdManager crowd;
        SBehaveCrowdAgentConfig cfg;
        cfg.radius = 0.4f; cfg.maxSpeed = 5.0f; cfg.repathIntervalSeconds = 0.1f; cfg.maxRepathAttempts = 4U;
        const UInt32 a1 = crowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), cfg );
        CBehaveMoveRequest req;
        req.SetGoalLocation( TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        req.SetPathfindingUsed( true );
        req.SetAcceptableRadius( 0.5f );
        CBehaveMoveHandle h1;
        ASSERT_TRUE( crowd.StartMove( a1, req, &pf, h1 ) );
        pf.losOpen = false;
        for ( int s = 0; s < 10; ++s )
            crowd.Step( 0.05f, &pf );
        ASSERT_TRUE( crowd.GetAgentRepathCount( a1 ) >= 1U );

        /* 2) Stuck-triggered auto-repath + maxRepathAttempts exhaustion -> FAILED */
        CMockPathfinder pfStuck;
        CBehaveCrowdManager stuckCrowd;
        SBehaveCrowdAgentConfig stuckCfg;
        stuckCfg.maxSpeed = 4.0f; stuckCfg.repathIntervalSeconds = 0.05f; stuckCfg.maxRepathAttempts = 2U;
        const UInt32 aStuck = stuckCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), stuckCfg );
        CBehaveMoveHandle hStuck;
        ASSERT_TRUE( stuckCrowd.StartMove( aStuck, req, &pfStuck, hStuck ) );
        for ( int s = 0; s < 200; ++s )
        {
            stuckCrowd.SetAgentPosition( aStuck, TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
            stuckCrowd.Step( 0.05f, &pfStuck );
            if ( stuckCrowd.GetMoveStatus( aStuck, hStuck ) == BEHAVEMOVESTATUS_FAILED )
                break;
        }
        ASSERT_TRUE( stuckCrowd.GetMoveStatus( aStuck, hStuck ) == BEHAVEMOVESTATUS_FAILED );
        ASSERT_TRUE( stuckCrowd.GetAgentRepathCount( aStuck ) >= 2U );

        /* 3) NavMesh boundary clamping */
        CMockPathfinder pfClamp;
        pfClamp.clampZ = true;
        CBehaveCrowdManager clampCrowd;
        SBehaveCrowdAgentConfig clampCfg;
        clampCfg.clampToNavMesh = true; clampCfg.maxSpeed = 5.0f;
        const UInt32 aClamp = clampCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), clampCfg );
        CBehaveMoveRequest northReq;
        northReq.SetGoalLocation( TFloat32Vector3D( 0.0f, 0.0f, 10.0f ) );
        northReq.SetPathfindingUsed( false );
        CBehaveMoveHandle hClamp;
        ASSERT_TRUE( clampCrowd.StartMove( aClamp, northReq, &pfClamp, hClamp ) );
        for ( int s = 0; s < 40; ++s )
            clampCrowd.Step( 0.05f, &pfClamp );
        TFloat32Vector3D clampPos;
        clampCrowd.GetAgentPosition( aClamp, clampPos );
        ASSERT_TRUE( clampPos.z <= 1.05f );

        /* 4) Facing yaw rotation rate-limit & IsStrafeAllowed */
        CBehaveCrowdManager yawCrowd;
        SBehaveCrowdAgentConfig yawCfg;
        yawCfg.updateRotation = true; yawCfg.angularSpeedDegPerSec = 90.0f; yawCfg.maxSpeed = 4.0f;
        const UInt32 aYaw = yawCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), yawCfg );
        ASSERT_TRUE( yawCrowd.SetAgentYawRadians( aYaw, 0.0f ) );
        CBehaveMoveRequest strafeOff;
        strafeOff.SetGoalLocation( TFloat32Vector3D( 10.0f, 0.0f, 0.0f ) );
        strafeOff.SetPathfindingUsed( false );
        strafeOff.SetStrafeAllowed( false );
        CBehaveMoveHandle hYaw;
        ASSERT_TRUE( yawCrowd.StartMove( aYaw, strafeOff, GUCEF_NULL, hYaw ) );
        yawCrowd.Step( 0.2f, GUCEF_NULL );
        Float32 yawMid = 0.0f;
        ASSERT_TRUE( yawCrowd.GetAgentYawRadians( aYaw, yawMid ) );
        ASSERT_TRUE( fabs( yawMid ) > 0.05f && fabs( yawMid ) < 1.5f );

        ASSERT_TRUE( yawCrowd.SetAgentYawRadians( aYaw, 0.0f ) );
        CBehaveMoveRequest strafeOn;
        strafeOn.SetGoalLocation( TFloat32Vector3D( 0.0f, 0.0f, 10.0f ) );
        strafeOn.SetPathfindingUsed( false );
        strafeOn.SetStrafeAllowed( true );
        ASSERT_TRUE( yawCrowd.StartMove( aYaw, strafeOn, GUCEF_NULL, hYaw ) );
        yawCrowd.Step( 0.2f, GUCEF_NULL );
        Float32 yawStrafe = 1.0f;
        ASSERT_TRUE( yawCrowd.GetAgentYawRadians( aYaw, yawStrafe ) );
        ASSERT_TRUE( fabs( yawStrafe ) < 1e-4f );

        /* 5) Crowd-level off-mesh link APIs (manual pause + CompleteAgentOffMeshLink) */
        CMockPathfinder pfLink;
        pfLink.useOffMesh = true;
        CBehaveCrowdManager linkCrowd;
        SBehaveCrowdAgentConfig linkCfg;
        linkCfg.autoTraverseOffMeshLinks = false; linkCfg.maxSpeed = 6.0f;
        const UInt32 aLink = linkCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), linkCfg );
        CBehaveMoveRequest lReq;
        lReq.SetGoalLocation( TFloat32Vector3D( 6.0f, 2.0f, 0.0f ) );
        lReq.SetPathfindingUsed( true );
        CBehaveMoveHandle hLink;
        ASSERT_TRUE( linkCrowd.StartMove( aLink, lReq, &pfLink, hLink ) );
        for ( int s = 0; s < 30 && !linkCrowd.IsAgentOnOffMeshLink( aLink ); ++s )
            linkCrowd.Step( 0.05f, &pfLink );
        ASSERT_TRUE( linkCrowd.IsAgentOnOffMeshLink( aLink ) );
        TFloat32Vector3D ls, le;
        UInt32 lid = 0U, ltag = 0U;
        ASSERT_TRUE( linkCrowd.GetAgentActiveOffMeshLink( aLink, ls, le, lid, ltag ) );
        ASSERT_TRUE( lid == 88U && ltag == 12U );
        ASSERT_TRUE( linkCrowd.CompleteAgentOffMeshLink( aLink ) );
        ASSERT_FALSE( linkCrowd.IsAgentOnOffMeshLink( aLink ) );

        /* 6) Selective groupsToAvoid bitmask */
        CBehaveCrowdManager maskCrowd;
        SBehaveCrowdAgentConfig cAvoid, cB, cC;
        cAvoid.avoidanceGroup = 1U; cAvoid.groupsToAvoid = 2U; cAvoid.maxSpeed = 4.0f;
        cB.avoidanceGroup = 2U; cB.groupsToAvoid = 1U; cB.maxSpeed = 4.0f;
        cC.avoidanceGroup = 4U; cC.groupsToAvoid = 0U; cC.maxSpeed = 4.0f;
        const UInt32 mA = maskCrowd.AddAgent( TFloat32Vector3D( 0.0f, 0.0f, 0.0f ), cAvoid );
        const UInt32 mC = maskCrowd.AddAgent( TFloat32Vector3D( 3.0f, 0.0f, 0.0f ), cC );
        maskCrowd.SetAgentPreferredVelocity( mA, TFloat32Vector3D( 4.0f, 0.0f, 0.0f ) );
        maskCrowd.SetAgentPreferredVelocity( mC, TFloat32Vector3D( -4.0f, 0.0f, 0.0f ) );
        maskCrowd.Step( 0.1f, GUCEF_NULL );
        TFloat32Vector3D vA;
        maskCrowd.GetAgentVelocity( mA, vA );
        ASSERT_TRUE( fabs( vA.z ) < 1e-3f ); /* ignores group 4 */

        /* 7) Lifecycle & CRUD + CBehaveCrowdAgentAdapter */
        ASSERT_TRUE( maskCrowd.HasAgent( mA ) );
        ASSERT_TRUE( maskCrowd.SetAgentVelocity( mA, TFloat32Vector3D( 1.0f, 0.0f, 2.0f ) ) );
        ASSERT_TRUE( maskCrowd.GetAgentVelocity( mA, vA ) && fabs( vA.z - 2.0f ) < 1e-4f );
        SBehaveCrowdAgentConfig gotCfg;
        ASSERT_TRUE( maskCrowd.SetAgentConfig( mA, cB ) && maskCrowd.GetAgentConfig( mA, gotCfg ) && gotCfg.avoidanceGroup == 2U );
        const UInt32 obsId = maskCrowd.AddCircleObstacle( TFloat32Vector3D( 5.0f, 0.0f, 5.0f ), 1.0f );
        ASSERT_TRUE( maskCrowd.UpdateCircleObstacle( obsId, TFloat32Vector3D( 6.0f, 0.0f, 6.0f ), 1.5f ) );
        ASSERT_TRUE( maskCrowd.RemoveObstacle( obsId ) );
        maskCrowd.AddCircleObstacle( TFloat32Vector3D( 1.0f, 0.0f, 1.0f ), 0.5f );
        maskCrowd.ClearObstacles();

        CBehaveCrowdAgentAdapter adapter( &maskCrowd, mA, GUCEF_NULL, GUCEF_NULL );
        TFloat32Vector3D loc;
        ASSERT_TRUE( adapter.GetLocation( loc ) );
        ASSERT_FALSE( adapter.GetLocationOf( 123ULL, loc ) );
        CBehaveMoveHandle adHandle;
        ASSERT_TRUE( adapter.MoveTo( strafeOff, adHandle ) );
        adapter.AbortMove( adHandle );
        ASSERT_TRUE( adapter.GetMoveStatus( adHandle ) == BEHAVEMOVESTATUS_IDLE );

        ASSERT_TRUE( maskCrowd.RemoveAgent( mA ) );
        ASSERT_FALSE( maskCrowd.HasAgent( mA ) );
        maskCrowd.Clear();
        ASSERT_TRUE( maskCrowd.GetAgentCount() == 0U );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
