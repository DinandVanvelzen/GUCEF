/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestDRNCounterUser.h"
#include "TestDRNLeaderChange.h"
#include "TestDRNLeadershipUser.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )
#define ERRORHERE        GUCEF_TESTFW_ERRORHERE

/*-------------------------------------------------------------------------*/

namespace {

/** Members with a counter each. The counters outlive the sessions */
class CCounterGroup
{
    public:

    static const UInt32 MaxMembers = 5;

    CCounterGroup( DRN::TDRNTopology topology, const CORE::CString& name ) : counters(), g( topology, name ) {}

    bool Start( UInt32 count )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !g.Prepare() || !g.group[ i ].AddLeadershipUser( counters[ i ] ) || !( 0 == i ? g.Host() : g.Join( i ) ) )
                return false;
        }
        return g.WaitUntilSettled( count );
    }

    /** The place of the first member that was asked to take over, -1 for none */
    Int32 WaitForTaking( UInt32 timeoutInMs = 30000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( DRN::CDRNClock::NowInMilliseconds() < end )
        {
            for ( UInt32 i=0; i<g.group.GetSize(); ++i )
            {
                if ( counters[ i ].GetCallCount( "OnLeadershipTaken" ) > 0 )
                    return (Int32) i;
            }
            g.PumpOnce();
        }
        return -1;
    }

    CTestDRNCounterUser counters[ MaxMembers ];
    CTestDRNElectingGroup g;
};

/*-------------------------------------------------------------------------*/

/** Answers a question (opcode 1) of any member and counts the answers (opcode 2) */
class CAskingComponent : public DRN::CIDRNSessionComponent
{
    public:

    CAskingComponent( void ) : DRN::CIDRNSessionComponent(), questions( 0 ), answers( 0 ) {}
    virtual ~CAskingComponent() {}
    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE { return DRN::DRN_MSGCLASS_RPC; }
    virtual void OnSessionTick( DRN::CDRNSession& /* session */, UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}

    static bool Say( DRN::CDRNSession& session, UInt32 toPeerId, UInt32 opcode )
    {
        UInt8 payload = 1;
        return session.SendToMember( toPeerId, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RPC, opcode, &payload, 1 );
    }

    virtual void OnSessionMessage( DRN::CDRNSession& session, DRN::CDRNPeerLink& /* link */, UInt32 fromPeerId, const DRN::CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 2 == message.m_opcode )
            ++answers;
        else
        {
            ++questions;
            Say( session, fromPeerId, 2 );
        }
    }

    UInt32 questions;
    UInt32 answers;
};

/*-------------------------------------------------------------------------*/

/** The calls come in this order, each of them once; others can be in between */
bool
IsInOrder( const CTestDRNCounterUser& counter, const char* first, const char* second, const char* third = GUCEF_NULL, const char* fourth = GUCEF_NULL, const char* fifth = GUCEF_NULL, const char* sixth = GUCEF_NULL )
{GUCEF_TRACE;

    const char* calls[ 6 ] = { first, second, third, fourth, fifth, sixth };
    const CORE::CString log = "|" + counter.GetCalls() + "|";
    Int32 before = -1;
    for ( UInt32 i=0; i<6 && GUCEF_NULL != calls[ i ]; ++i )
    {
        Int32 place = log.HasSubstr( "|" + CORE::CString( calls[ i ] ) + "|" );
        if ( place <= before )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Expected " << calls[ i ] << " in its place, the calls were " << log );
            return false;
        }
        before = place;
    }
    return 1 == counter.GetCallCount( "OnLeadershipSuspended" ) && 1 == counter.GetCallCount( "OnLeadershipResumed" );
}

/*-------------------------------------------------------------------------*/

/** What one member knows and the leader told nobody else goes on: the new leader has it from the contributions, the others from RESUME */
void
TestStateGoesOn( DRN::TDRNTopology topology, bool isHandedOver )
{GUCEF_TRACE;

    CCounterGroup c( topology, "user-state" );
    REQUIRE_TRUE( c.Start( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
        c.counters[ i ].count = 100 + i;
    if ( isHandedOver )
    {
        // of the leader itself, which nobody else has
        c.counters[ 0 ].count = 500;
        REQUIRE_TRUE( c.g.group[ 0 ].HandOverLeadership() );
    }
    else
    {
        c.counters[ 2 ].count = 500;
        REQUIRE_TRUE( c.g.TakeAway( 0 ) );
    }
    const UInt32 here = isHandedOver ? 0xF : 0xE;
    REQUIRE_TRUE( c.g.WaitForLeader( here, 1 ) );
    const UInt32 leader = (UInt32) c.g.GetLeader( here );
    ASSERT_TRUE( c.counters[ leader ].contributionCount >= 3 );
    ASSERT_TRUE( IsInOrder( c.counters[ leader ], "OnLeadershipSuspended", "WriteContribution", "OnLeadershipTaken", "IsReadyToLead", "WriteResume", "OnLeadershipResumed" ) );
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( 0 == ( here & ( 1u << i ) ) )
            continue;
        ASSERT_TRUE( 500 == c.counters[ i ].count );
        if ( i != leader )
        {
            ASSERT_TRUE( IsInOrder( c.counters[ i ], "OnLeadershipSuspended", "WriteContribution", "OnLeadershipResumed" ) );
            ASSERT_TRUE( 0 == c.counters[ i ].GetCallCount( "OnLeadershipTaken" ) && 0 == c.counters[ i ].GetCallCount( "WriteResume" ) );
        }
    }
    ASSERT_FALSE( c.g.hadTwoLeaders );
}

/*-------------------------------------------------------------------------*/

/** The member that is elected cannot take over, or is not ready in time: another one leads */
void
TestElectedMemberCannot( DRN::TDRNTopology topology, bool isRefused )
{GUCEF_TRACE;

    CCounterGroup c( topology, "user-cannot" );
    c.g.group.sessionSettings.m_leaderElection.m_takeOverTimeoutMs = 1500;
    REQUIRE_TRUE( c.Start( 5 ) );
    for ( UInt32 i=0; i<5; ++i )
    {
        c.counters[ i ].takes = !isRefused;
        c.counters[ i ].readyAfterCalls = isRefused ? 0 : 0x7FFFFFFF;
    }
    REQUIRE_TRUE( c.g.TakeAway( 0 ) );
    const Int32 first = c.WaitForTaking();
    REQUIRE_TRUE( first > 0 );
    for ( UInt32 i=1; i<5; ++i )
    {
        if ( (UInt32) first != i )
        {
            c.counters[ i ].takes = true;
            c.counters[ i ].readyAfterCalls = 0;
        }
    }
    REQUIRE_TRUE( c.g.WaitForLeader( 0x1E, 1, 60000 ) );
    ASSERT_TRUE( first != c.g.GetLeader( 0x1E ) );
    ASSERT_TRUE( 0 == c.counters[ first ].GetCallCount( "WriteResume" ) );
    ASSERT_TRUE( c.g.group.IsDataFlowing() );
    ASSERT_FALSE( c.g.hadTwoLeaders );
}

/*-------------------------------------------------------------------------*/

/** Before it leads a new leader can ask the members for more, and gets their answers, also where they have only standby links */
void
TestNewLeaderAsksMembers( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CAskingComponent components[ 4 ];
    CCounterGroup c( topology, "user-asks" );
    REQUIRE_TRUE( c.Start( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
    {
        REQUIRE_TRUE( c.g.group[ i ].RegisterComponent( &components[ i ] ) );
        c.counters[ i ].readyAfterCalls = 0x7FFFFFFF;
    }
    const bool hasStandbyLinks = DRN::DRN_TOPOLOGY_CLIENT_SERVER == topology;
    ASSERT_TRUE( hasStandbyLinks != CAskingComponent::Say( c.g.group[ 1 ], c.g.group[ 2 ].GetLocalPeerId(), 2 ) );
    c.g.PumpFor( 50 );
    ASSERT_TRUE( ( hasStandbyLinks ? 0u : 1u ) == components[ 2 ].answers );

    REQUIRE_TRUE( c.g.TakeAway( 0 ) );
    const Int32 first = c.WaitForTaking();
    REQUIRE_TRUE( first > 0 );
    components[ first ].answers = 0;
    for ( UInt32 i=1; i<4; ++i )
    {
        if ( (UInt32) first != i )
            ASSERT_TRUE( CAskingComponent::Say( c.g.group[ first ], c.g.group[ i ].GetLocalPeerId(), 1 ) );
    }
    ASSERT_TRUE( DRNTEST::PumpUntil( components[ first ].answers, 2, 3000 ) );
    for ( UInt32 i=1; i<4; ++i )
        c.counters[ i ].readyAfterCalls = 0;
    REQUIRE_TRUE( c.g.WaitForLeader( 0xE, 1 ) );
    ASSERT_TRUE( first == c.g.GetLeader( 0xE ) );
    ASSERT_FALSE( c.g.hadTwoLeaders );
    for ( UInt32 i=0; i<4; ++i )
        c.g.group[ i ].UnregisterComponent( &components[ i ] );
}

/*-------------------------------------------------------------------------*/

/** A member whose user cannot go on with what the new leader says leaves, and the others stay */
void
TestMemberCannotGoOn( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CCounterGroup c( topology, "user-leaves" );
    REQUIRE_TRUE( c.Start( 5 ) );
    c.counters[ 4 ].goesOn = false;
    c.counters[ 4 ].takes = false;
    REQUIRE_TRUE( c.g.TakeAway( 0 ) );
    REQUIRE_TRUE( c.g.WaitForLeader( 0xE, 1, 60000 ) );
    REQUIRE_TRUE( DRNTEST::PumpUntil( c.g.recorders[ 4 ]->closed, 1 ) );
    ASSERT_FALSE( c.g.group[ 4 ].IsActive() );
    ASSERT_TRUE( c.g.WaitUntilSettled( 4 ) );       // with the leader before, which is missing
    ASSERT_TRUE( c.g.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A block of the largest size goes through; a member with a larger one takes no part, and does not become the leader */
void
TestSizeOfBlocks( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CCounterGroup c( topology, "user-size" );
    const UInt32 largest = DRN::DRN_MAX_CONTRIBUTION_BYTES;
    c.g.group.sessionSettings.m_leaderElection.m_maxContributionBytes = largest;
    REQUIRE_TRUE( c.Start( 5 ) );
    for ( UInt32 i=0; i<5; ++i )
    {
        c.counters[ i ].count = 10 + i;             // one byte
        c.counters[ i ].paddingBytes = 4 == i ? largest : largest - 1;
    }
    REQUIRE_TRUE( c.g.TakeAway( 0 ) );
    REQUIRE_TRUE( c.g.WaitForLeader( 0x1E, 1, 90000 ) );
    const Int32 leader = c.g.GetLeader( 0x1E );
    ASSERT_TRUE( 4 != leader && 3 == c.counters[ leader ].contributionCount );
    for ( UInt32 i=1; i<5; ++i )
        ASSERT_TRUE( 13 == c.counters[ i ].count );
    ASSERT_FALSE( c.g.hadTwoLeaders );
}

}; /* namespace */

/*-------------------------------------------------------------------------*/

#define LEADERSHIPUSER_TESTCASE( name, call )           \
    GUCEF_TESTFW_TESTCASE( name )                       \
    try                                                 \
    {                                                   \
        call;                                           \
    }                                                   \
    catch ( ... )                                       \
    {                                                   \
        ERRORHERE;                                      \
    }                                                   \
    GUCEF_TESTFW_TESTCASE_END

/** The same for a case that only the long run has */
#define LEADERSHIPUSER_LONG_TESTCASE( name, call )      \
    GUCEF_TESTFW_LONG_TESTCASE( name )                  \
    try                                                 \
    {                                                   \
        call;                                           \
    }                                                   \
    catch ( ... )                                       \
    {                                                   \
        ERRORHERE;                                      \
    }                                                   \
    GUCEF_TESTFW_TESTCASE_END

void
PerformDRNLeadershipUserTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeadershipUser" );

    const DRN::TDRNTopology topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };
    for ( UInt32 t=0; t<2; ++t )
    {
        LEADERSHIPUSER_TESTCASE( "Leadership user: The state of the members goes on when the leader is lost", TestStateGoesOn( topologies[ t ], false ) )
        LEADERSHIPUSER_TESTCASE( "Leadership user: The state of the leader goes on when it hands over", TestStateGoesOn( topologies[ t ], true ) )
        LEADERSHIPUSER_LONG_TESTCASE( "Leadership user: One that is not ready in time does not lead", TestElectedMemberCannot( topologies[ t ], false ) )
        LEADERSHIPUSER_LONG_TESTCASE( "Leadership user: One that cannot take over does not lead", TestElectedMemberCannot( topologies[ t ], true ) )
        LEADERSHIPUSER_TESTCASE( "Leadership user: The new leader asks the members before it leads", TestNewLeaderAsksMembers( topologies[ t ] ) )
        LEADERSHIPUSER_LONG_TESTCASE( "Leadership user: One that cannot go on leaves the session", TestMemberCannotGoOn( topologies[ t ] ) )
        LEADERSHIPUSER_LONG_TESTCASE( "Leadership user: The size of a block is limited", TestSizeOfBlocks( topologies[ t ] ) )
    }
}
