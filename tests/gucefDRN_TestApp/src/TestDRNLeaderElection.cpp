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

#include <algorithm>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNAllocationCounter.h"

#include "TestDRNSimulatedRandom.h"

#include "TestDRNLeaderElection.h"

using namespace GUCEF;
using namespace DRNTEST;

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

static const char* SessionName = "simulated";
static const UInt32 GatherMs = 1000;
static const UInt32 VoteTimeoutMs = 1000;

/** What the members of a simulated session can do in one round at most: the steps, the aggregate, the checks, a witness */
static const UInt32 LongestRoundMs = 3 * GatherMs + 4 * VoteTimeoutMs;

typedef DRN::CDRNLeaderElection CElection;

/*-------------------------------------------------------------------------*/

template < class T >
static CORE::CDynamicBuffer
Encode( const T& message )
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoded;
    DRN::CDRNWireWriter writer( encoded );
    message.Write( writer );
    encoded.SetDataSize( writer.GetOffset() );
    return encoded;
}

/*-------------------------------------------------------------------------*/

template < class T >
static T
Decode( const CORE::CDynamicBuffer& encoded )
{GUCEF_TRACE;

    T message;
    DRN::CDRNWireReader reader( encoded );
    if ( !message.Read( reader ) )
        throw std::exception();
    return message;
}

/*-------------------------------------------------------------------------*/

static bool
Contains( const DRN::TDRNPeerIdVector& peerIds, UInt32 peerId )
{GUCEF_TRACE;

    return std::find( peerIds.begin(), peerIds.end(), peerId ) != peerIds.end();
}

/*-------------------------------------------------------------------------*/

/** A message on its way */
class CTransit
{
    public:

    UInt64 atMs;
    UInt32 fromNode;
    UInt32 toNode;
    UInt32 opcode;
    CORE::CDynamicBuffer payload;

    CTransit( void )
        : atMs( 0 )
        , fromNode( 0 )
        , toNode( 0 )
        , opcode( 0 )
        , payload()
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** Decides about every message to every member, before it is on its way */
class CInterference
{
    public:

    virtual ~CInterference() {}

    /** False: it does not arrive. The payload can be changed */
    virtual bool OnTransit( CTransit& /* transit */ ) { return true; }
};

/*-------------------------------------------------------------------------*/

/** A member, or a second program that says it is that member */
class CSimulatedMember
{
    public:

    UInt32 peerId;
    bool isAlive;
    CElection election;

    explicit CSimulatedMember( UInt32 id )
        : peerId( id )
        , isAlive( true )
        , election()
    {GUCEF_TRACE;

    }

    private:

    CSimulatedMember( const CSimulatedMember& src );
    CSimulatedMember& operator=( const CSimulatedMember& src );
};

/*-------------------------------------------------------------------------*/

/** The members of a session that lost its leader, member 1, with a simulated network and clock */
class CSimulatedElection
{
    public:

    DRN::CDRNLeaderRoster roster;
    DRN::CDRNLeaderElectionSettings settings;
    GUCEF::vector< CSimulatedMember* > nodes;
    CSimulatedRandom random;
    CInterference* interference;
    UInt64 nowMs;
    UInt32 term;
    UInt32 maxDelayMs;
    UInt32 maxStartDelayMs;
    UInt32 messageCount;
    UInt32 fetchCount;
    UInt32 refusedCount;
    GUCEF::map< UInt32, UInt32 > numbers;   /**< of a member, when it is not to be drawn */
    GUCEF::set< UInt64 > broken;            /**< pairs of nodes, in one direction */

    /** Members 1 to memberCount, of which the first one is gone */
    CSimulatedElection( UInt32 memberCount, UInt32 seed )
        : roster()
        , settings()
        , nodes()
        , random()
        , interference( GUCEF_NULL )
        , nowMs( 5000 )
        , term( 1 )
        , maxDelayMs( 40 )
        , maxStartDelayMs( 0 )
        , messageCount( 0 )
        , fetchCount( 0 )
        , refusedCount( 0 )
        , numbers()
        , broken()
        , m_transits()
        , m_views()
        , m_starts()
    {GUCEF_TRACE;

        random.Seed( seed );
        settings.m_gatherMs = GatherMs;
        settings.m_voteTimeoutMs = VoteTimeoutMs;
        roster.m_version = 7;
        roster.m_leaderPeerId = 1;
        for ( UInt32 i=1; i<=memberCount; ++i )
        {
            DRN::CDRNLeaderRosterMember member;
            member.m_peerId = i;
            member.m_isEligible = true;
            roster.m_members.push_back( member );
            if ( i > 1 )
                AddNode( i );
        }
        MakeFigures();
    }

    ~CSimulatedElection()
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<nodes.size(); ++i )
            GUCEF_DELETE nodes[ i ];
    }

    void AddNode( UInt32 peerId )
    {GUCEF_TRACE;

        nodes.push_back( GUCEF_NEW CSimulatedMember( peerId ) );
        m_starts.push_back( 0 );
    }

    void MakeFigures( void )
    {GUCEF_TRACE;

        m_views.clear();
        for ( UInt32 i=1; i<=roster.m_members.size(); ++i )
        {
            DRN::CDRNLeaderView view;
            view.m_peerId = i;
            view.m_figures.m_peerId = i;
            view.m_figures.m_ramMiB = random.GetBelow( 65536 );
            view.m_figures.m_cores = random.GetBelow( 32 );
            view.m_figures.m_slowMHz = random.GetBelow( 5000 );
            view.m_figures.m_fastMHz = random.GetBelow( 6000 );
            for ( UInt32 n=2; n<=roster.m_members.size(); ++n )
            {
                if ( n == i )
                    continue;
                DRN::CDRNLeaderLinkFigures link;
                link.m_peerId = n;
                link.m_channelType = 0 == random.GetBelow( 3 ) ? "tcp" : "udp";
                link.m_isDirect = 0 != random.GetBelow( 5 );
                link.m_isIncoming = i < n;
                link.m_hasSample = true;
                link.m_rttUs = random.GetBelow( 100000 );
                link.m_varianceUs = random.GetBelow( 5000 );
                view.m_figures.m_links.push_back( link );
                view.m_heard.push_back( n );
            }
            m_views.push_back( view );
        }
    }

    DRN::CDRNLeaderView& View( UInt32 peerId ) { return m_views[ peerId - 1 ]; }

    CElection& Of( UInt32 peerId )
    {GUCEF_TRACE;

        return Node( peerId ).election;
    }

    CSimulatedMember& Node( UInt32 peerId )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            if ( nodes[ i ]->peerId == peerId )
                return *nodes[ i ];
        }
        throw std::exception();
    }

    void Break( UInt32 fromPeerId, UInt32 toPeerId )
    {GUCEF_TRACE;

        broken.insert( ( (UInt64) fromPeerId << 32 ) + toPeerId );
    }

    bool IsBroken( UInt32 fromPeerId, UInt32 toPeerId ) const
    {GUCEF_TRACE;

        return broken.end() != broken.find( ( (UInt64) fromPeerId << 32 ) + toPeerId );
    }

    /** Begins a round on all that are alive */
    void Begin( void )
    {GUCEF_TRACE;

        ++term;
        m_transits.clear();
        for ( UInt32 i=0; i<nodes.size(); ++i )
            m_starts[ i ] = nowMs + random.GetBelow( maxStartDelayMs + 1 );
        GUCEF::map< UInt32, UInt32 > drawn;
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            if ( drawn.end() == drawn.find( nodes[ i ]->peerId ) )
                drawn[ nodes[ i ]->peerId ] = numbers.end() != numbers.find( nodes[ i ]->peerId ) ? numbers[ nodes[ i ]->peerId ] : 1 + random.GetBelow( GUCEF_UINT32MAX );
        }
        m_drawn = drawn;
        StartDue();
    }

    void Take( UInt32 nodeIndex )
    {GUCEF_TRACE;

        CSimulatedMember& node = *nodes[ nodeIndex ];
        DRN::CDRNElectionOutput output;
        while ( node.election.TakeOutput( output ) )
        {
            if ( DRN::DRN_SESSION_FETCH == output.m_opcode )
                ++fetchCount;
            for ( UInt32 i=0; i<nodes.size() && node.isAlive; ++i )
            {
                if ( nodes[ i ]->peerId == node.peerId || ( 0 != output.m_toPeerId && nodes[ i ]->peerId != output.m_toPeerId ) )
                    continue;
                CTransit transit;
                transit.fromNode = nodeIndex;
                transit.toNode = i;
                transit.opcode = output.m_opcode;
                transit.payload = output.m_payload;
                transit.atMs = nowMs + GetDelay( node.peerId, nodes[ i ]->peerId );
                ++messageCount;
                bool isSent = !IsBroken( node.peerId, nodes[ i ]->peerId );
                if ( GUCEF_NULL != interference && !interference->OnTransit( transit ) )
                    isSent = false;
                if ( isSent )
                    m_transits.push_back( transit );
            }
        }
    }

    /** Up to that many ms, or until nobody has anything to do any more */
    void Run( UInt32 durationMs )
    {GUCEF_TRACE;

        UInt64 endMs = nowMs + durationMs;
        while ( nowMs < endMs )
        {
            // the messages of a pair arrive in the order they were sent in
            for ( UInt32 i=0; i<m_transits.size(); )
            {
                if ( m_transits[ i ].atMs > nowMs || m_starts[ m_transits[ i ].toNode ] > nowMs )
                {
                    ++i;
                    continue;
                }
                CTransit transit( m_transits[ i ] );
                m_transits.erase( m_transits.begin() + i );
                if ( nodes[ transit.toNode ]->isAlive )
                {
                    DRN::CDRNWireReader reader( transit.payload );
                    if ( !nodes[ transit.toNode ]->election.OnMessage( nodes[ transit.fromNode ]->peerId, transit.opcode, reader, nowMs ) )
                        ++refusedCount;
                    Take( transit.toNode );
                }
            }
            nowMs += 5;
            StartDue();
            for ( UInt32 i=0; i<nodes.size(); ++i )
            {
                if ( nodes[ i ]->isAlive && m_starts[ i ] <= nowMs )
                {
                    nodes[ i ]->election.OnTime( nowMs );
                    Take( i );
                }
            }
            if ( IsOver() && m_transits.empty() )
                return;
        }
    }

    bool IsOver( void ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            if ( nodes[ i ]->isAlive && ( m_starts[ i ] > nowMs || nodes[ i ]->election.GetPhase() < CElection::PHASE_DONE ) )
                return false;
        }
        return true;
    }

    UInt32 CountPhase( CElection::TPhase phase ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            if ( nodes[ i ]->isAlive && phase == nodes[ i ]->election.GetPhase() )
                ++count;
        }
        return count;
    }

    /** The one winner of this round, 0 without a result; 0xFFFFFFFF when two members have another winner or aggregate */
    UInt32 GetWinner( void ) const
    {GUCEF_TRACE;

        UInt32 winner = 0;
        UInt8 digest[ DRN::DRN_LEADER_DIGEST_SIZE ];
        memset( digest, 0, sizeof( digest ) );
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            UInt32 own = nodes[ i ]->election.GetWinner();
            if ( !nodes[ i ]->isAlive || 0 == own )
                continue;
            UInt8 ownDigest[ DRN::DRN_LEADER_DIGEST_SIZE ];
            nodes[ i ]->election.GetAggregate().GetDigest( ownDigest );
            if ( 0 != winner && ( winner != own || 0 != memcmp( digest, ownDigest, sizeof( digest ) ) ) )
                return GUCEF_UINT32MAX;
            winner = own;
            memcpy( digest, ownDigest, sizeof( digest ) );
        }
        return winner;
    }

    /** Everybody that is alive has the same winner */
    bool IsElected( void ) const
    {GUCEF_TRACE;

        UInt32 winner = GetWinner();
        return 0 != winner && GUCEF_UINT32MAX != winner && CountPhase( CElection::PHASE_DONE ) == CountAlive();
    }

    UInt32 CountAlive( void ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( UInt32 i=0; i<nodes.size(); ++i )
            count += nodes[ i ]->isAlive ? 1 : 0;
        return count;
    }

    /** One round to its end */
    void Round( void )
    {GUCEF_TRACE;

        Begin();
        Run( LongestRoundMs + maxStartDelayMs );
    }

    /** What the members leave out in the next round follows from this one */
    void CarryOver( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            DRN::TDRNPeerIdVector caught;
            DRN::TDRNPeerIdVector notElectable;
            nodes[ i ]->election.GetNextExclusions( caught, notElectable );
            nodes[ i ]->election.SetExclusions( caught, notElectable );
        }
    }

    /** Rounds until at least one has a result, as a leader takes over then. Returns the winner, 0 after maxRounds */
    UInt32 Elect( UInt32& rounds )
    {GUCEF_TRACE;

        for ( rounds=1; rounds<=settings.m_maxRounds; ++rounds )
        {
            Round();
            if ( !IsOver() )
                return GUCEF_UINT32MAX;
            UInt32 winner = GetWinner();
            if ( 0 != winner )
                return winner;
            CarryOver();
        }
        return 0;
    }

    /** By the formula, over the members that are alive */
    UInt32 GetBest( void ) const
    {GUCEF_TRACE;

        DRN::TDRNLeaderFiguresVector figures;
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            if ( nodes[ i ]->isAlive )
                figures.push_back( m_views[ nodes[ i ]->peerId - 1 ].m_figures );
        }
        DRN::TDRNLeaderScoreVector ranking;
        return DRN::CDRNLeaderRanking::Compute( roster, figures, ranking ) ? ranking[ 0 ].m_peerId : 0;
    }

    /** The code this member gave in its CHECK, for the aggregate it accepted */
    DRN::CDRNLeaderCheck GetCheckOf( UInt32 peerId )
    {GUCEF_TRACE;

        const DRN::TDRNLeaderCheckVector& checks = Of( peerId ).GetChecks();
        for ( UInt32 i=0; i<checks.size(); ++i )
        {
            if ( checks[ i ].m_peerId == peerId )
                return checks[ i ];
        }
        throw std::exception();
    }

    private:

    UInt32 GetDelay( UInt32 fromPeerId, UInt32 toPeerId ) const
    {GUCEF_TRACE;

        // fixed for a pair, so that its messages keep their order
        UInt32 mixed = ( fromPeerId * 7919 + toPeerId * 104729 + 13 ) * 2654435761U;
        return maxDelayMs > 0 ? 1 + ( mixed >> 8 ) % maxDelayMs : 0;
    }

    void StartDue( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            CSimulatedMember& node = *nodes[ i ];
            if ( !node.isAlive || m_starts[ i ] > nowMs || node.election.GetTerm() == term )
                continue;
            UInt8 salt[ DRN::DRN_LEADER_SALT_SIZE ];
            for ( UInt32 n=0; n<sizeof( salt ); ++n )
                salt[ n ] = (UInt8) ( node.peerId * 31 + term * 7 + n );
            node.election.Begin( SessionName, settings, node.peerId, roster, term, m_views[ node.peerId - 1 ], m_drawn[ node.peerId ], salt, nowMs );
            Take( i );
        }
    }

    CSimulatedElection( const CSimulatedElection& src );
    CSimulatedElection& operator=( const CSimulatedElection& src );

    GUCEF::vector< CTransit > m_transits;
    DRN::TDRNLeaderViewVector m_views;
    GUCEF::vector< UInt64 > m_starts;
    GUCEF::map< UInt32, UInt32 > m_drawn;
};

/*-------------------------------------------------------------------------*/

static void
TestUndisturbed( void )
{GUCEF_TRACE;

    GUCEF::set< UInt32 > aggregators;
    for ( UInt32 memberCount=2; memberCount<=33; ++memberCount )
    {
        CSimulatedElection session( memberCount, memberCount );
        session.maxStartDelayMs = 20;
        UInt64 beginMs = session.nowMs;
        session.Round();
        if ( 2 == memberCount )
        {
            // one of two is no quorum
            ASSERT_TRUE( 0 == session.GetWinner() && 1 == session.CountPhase( CElection::PHASE_FAILED ) );
            continue;
        }
        ASSERT_TRUE( session.IsElected() );
        ASSERT_TRUE( session.GetBest() == session.GetWinner() );
        ASSERT_TRUE( 0 == session.fetchCount && 0 == session.refusedCount );
        ASSERT_TRUE( session.nowMs - beginMs < 400 );

        // VIEW, BALLOT, NUMBER and CHECK of all to all, and one AGGREGATE
        UInt32 aliveCount = memberCount - 1;
        ASSERT_TRUE( session.messageCount == ( 4 * aliveCount + 1 ) * ( aliveCount - 1 ) );

        const CElection& first = session.nodes[ 0 ]->election;
        aggregators.insert( first.GetAggregate().m_peerId );
        ASSERT_TRUE( aliveCount == first.GetAggregate().m_participants.size() && aliveCount == first.GetAggregate().m_views.size() );
        for ( UInt32 i=0; i<session.nodes.size(); ++i )
        {
            const CElection& election = session.nodes[ i ]->election;
            ASSERT_TRUE( Encode( election.GetAggregate() ) == Encode( first.GetAggregate() ) );
            REQUIRE_TRUE( aliveCount == election.GetChecks().size() );
            for ( UInt32 n=0; n<aliveCount; ++n )
                ASSERT_TRUE( n + 2 == election.GetChecks()[ n ].m_peerId && DRN::DRN_LEADERCHECK_AGREES == election.GetChecks()[ n ].m_code );
        }

        // nobody is left out of a next round
        DRN::TDRNPeerIdVector caught;
        DRN::TDRNPeerIdVector notElectable;
        first.GetNextExclusions( caught, notElectable );
        ASSERT_TRUE( caught.empty() && notElectable.empty() );
    }
    ASSERT_TRUE( aggregators.size() > 5 );
}

/*-------------------------------------------------------------------------*/

static void
TestAggregatorOfTheLot( void )
{GUCEF_TRACE;

    // the highest ( number + sum ) modulo 2^32: the sum turns the numbers, so the highest number is no way to do it always
    static const UInt32 drawn[][ 3 ] = { { 10, 20, 30 }, { GUCEF_UINT32MAX, 1, 1 }, { GUCEF_UINT32MAX, GUCEF_UINT32MAX, GUCEF_UINT32MAX }, { 5, 5, 4 }, { GUCEF_UINT32MAX, 2000000000, 2100000000 } };
    for ( UInt32 i=0; i<5; ++i )
    {
        CSimulatedElection session( 4, 1 );
        UInt32 expected = 0;
        UInt64 highest = 0;
        UInt64 sum = (UInt64) drawn[ i ][ 0 ] + drawn[ i ][ 1 ] + drawn[ i ][ 2 ];
        for ( UInt32 n=0; n<3; ++n )
        {
            session.numbers[ n + 2 ] = drawn[ i ][ n ];
            UInt64 lot = ( drawn[ i ][ n ] + sum ) % 4294967296ULL;
            if ( 0 == expected || lot > highest )
            {
                expected = n + 2;
                highest = lot;
            }
        }
        session.Round();
        ASSERT_TRUE( session.IsElected() );
        ASSERT_TRUE( expected == session.Of( 2 ).GetAggregate().m_peerId && sum == session.Of( 2 ).GetAggregate().GetSumOfNumbers() );
        if ( 0 == i )
            ASSERT_TRUE( 4 == expected );
        if ( 1 == i )
            ASSERT_TRUE( 2 != expected );
    }

    // the numbers do not touch the result when the ballots agree
    CSimulatedElection session( 6, 77 );
    UInt32 best = session.GetBest();
    for ( UInt32 i=0; i<20; ++i )
    {
        session.Round();
        ASSERT_TRUE( session.IsElected() && best == session.GetWinner() );
    }
}

/*-------------------------------------------------------------------------*/

/** Loses the message with this place in the order in which all are sent */
class CLoseOne : public CInterference
{
    public:

    UInt32 place;
    UInt32 count;

    explicit CLoseOne( UInt32 which ) : place( which ), count( 0 ) {}

    virtual bool OnTransit( CTransit& /* transit */ ) GUCEF_VIRTUAL_OVERRIDE { return count++ != place; }
};

/*-------------------------------------------------------------------------*/

static void
TestEveryMessageLost( void )
{GUCEF_TRACE;

    for ( UInt32 memberCount=3; memberCount<=6; ++memberCount )
    {
        UInt32 maxRounds = 0;
        for ( UInt32 place=0; ; ++place )
        {
            CSimulatedElection session( memberCount, 100 + memberCount );
            CLoseOne loss( place );
            session.interference = &loss;
            session.Round();
            UInt32 sent = loss.count;
            ASSERT_TRUE( session.IsOver() && GUCEF_UINT32MAX != session.GetWinner() );
            UInt32 rounds = 1;
            if ( 0 == session.GetWinner() )
            {
                session.CarryOver();
                UInt32 winner = session.Elect( rounds );
                ++rounds;
                ASSERT_TRUE( 0 != winner && GUCEF_UINT32MAX != winner );
            }
            else
            if ( memberCount > 4 )
                ASSERT_TRUE( session.IsElected() );
            maxRounds = rounds > maxRounds ? rounds : maxRounds;
            if ( place >= sent )
                break;
        }
        ASSERT_TRUE( maxRounds <= 2 );
    }
}

/*-------------------------------------------------------------------------*/

/** A member is gone after this many of its messages, in the middle of telling the others */
class CVanish : public CInterference
{
    public:

    CSimulatedElection* session;
    UInt32 peerId;
    UInt32 left;

    CVanish( CSimulatedElection& simulated, UInt32 who, UInt32 messages ) : session( &simulated ), peerId( who ), left( messages ) {}

    virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( session->nodes[ transit.fromNode ]->peerId != peerId )
            return true;
        if ( 0 == left )
        {
            session->nodes[ transit.fromNode ]->isAlive = false;
            return false;
        }
        --left;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static void
TestMemberVanishes( void )
{GUCEF_TRACE;

    // five to seven members, the leader is lost: with one more gone there is still a quorum
    for ( UInt32 memberCount=5; memberCount<=7; ++memberCount )
    {
        for ( UInt32 peerId=2; peerId<=memberCount; ++peerId )
        {
            // four messages and an aggregate to all others is the most it sends in a round without questions
            UInt32 most = 5 * ( memberCount - 2 );
            for ( UInt32 messages=0; messages<=most; ++messages )
            {
                CSimulatedElection session( memberCount, 200 + memberCount * 10 + peerId );
                CVanish vanish( session, peerId, messages );
                session.interference = &vanish;
                UInt32 rounds = 0;
                UInt32 winner = session.Elect( rounds );
                ASSERT_TRUE( 0 != winner && GUCEF_UINT32MAX != winner );
                ASSERT_TRUE( rounds <= 2 );
                if ( session.Node( peerId ).isAlive )
                    continue;

                // elected is who is gone only when it took part to the end; the next round is without it
                if ( winner == peerId )
                {
                    for ( UInt32 i=2; i<=memberCount; ++i )
                    {
                        DRN::TDRNPeerIdVector& heard = session.View( i ).m_heard;
                        heard.erase( std::remove( heard.begin(), heard.end(), peerId ), heard.end() );
                    }
                    session.Round();
                    ASSERT_TRUE( session.IsElected() && peerId != session.GetWinner() );
                    ASSERT_TRUE( session.GetBest() == session.GetWinner() );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
TestFetchFromOthers( void )
{GUCEF_TRACE;

    UInt32 fetchCount = 0;

    // one link broken in one direction, or in both: what is missing comes from the others, in the first round
    for ( UInt32 seed=0; seed<10; ++seed )
    {
        for ( UInt32 from=2; from<=6; ++from )
        {
            for ( UInt32 to=2; to<=6; ++to )
            {
                if ( from == to )
                    continue;
                CSimulatedElection session( 6, 300 + seed );
                session.Break( from, to );
                if ( 0 == seed % 2 )
                    session.Break( to, from );
                session.Round();
                ASSERT_TRUE( 0 != session.GetWinner() && GUCEF_UINT32MAX != session.GetWinner() );
                fetchCount += session.fetchCount;
                const CElection& other = session.nodes[ 0 ]->election;
                ASSERT_TRUE( 5 == other.GetAggregate().m_participants.size() );
                for ( UInt32 i=0; i<other.GetChecks().size(); ++i )
                    ASSERT_TRUE( DRN::DRN_LEADERCHECK_AGREES == other.GetChecks()[ i ].m_code );
            }
        }
    }
    ASSERT_TRUE( fetchCount > 0 );
}

/*-------------------------------------------------------------------------*/

/** Loses a part of all messages */
class CLoseSome : public CInterference
{
    public:

    CSimulatedRandom random;
    UInt32 permille;

    CLoseSome( UInt32 seed, UInt32 part ) : random(), permille( part ) { random.Seed( seed ); }

    virtual bool OnTransit( CTransit& /* transit */ ) GUCEF_VIRTUAL_OVERRIDE { return random.GetBelow( 1000 ) >= permille; }
};

/*-------------------------------------------------------------------------*/

static void
TestRandomPatterns( void )
{GUCEF_TRACE;

    UInt32 electedCount = 0;
    UInt32 roundCount = 0;
    UInt32 possibleCount = 0;
    static const UInt32 PatternCount = 400;
    for ( UInt32 seed=0; seed<PatternCount; ++seed )
    {
        CSimulatedRandom random;
        random.Seed( 9000 + seed );
        UInt32 memberCount = 3 + random.GetBelow( 0 == seed % 10 ? 30 : 8 );
        CSimulatedElection session( memberCount, seed );
        session.maxDelayMs = 1 + random.GetBelow( 250 );
        session.maxStartDelayMs = random.GetBelow( 300 );
        CLoseSome loss( seed, 0 == seed % 3 ? 0 : random.GetBelow( 80 ) );
        session.interference = &loss;

        // some are gone as well, and links are broken in one direction
        UInt32 goneCount = random.GetBelow( memberCount / 2 );
        for ( UInt32 i=0; i<goneCount; ++i )
            session.nodes[ random.GetBelow( (UInt32) session.nodes.size() ) ]->isAlive = false;
        UInt32 brokenCount = random.GetBelow( memberCount );
        for ( UInt32 i=0; i<brokenCount; ++i )
        {
            UInt32 from = 2 + random.GetBelow( memberCount - 1 );
            UInt32 to = 2 + random.GetBelow( memberCount - 1 );
            session.Break( from, to );
        }

        UInt32 rounds = 0;
        UInt32 winner = session.Elect( rounds );
        ASSERT_TRUE( GUCEF_UINT32MAX != winner );
        if ( session.CountAlive() < session.roster.GetQuorum() )
            ASSERT_TRUE( 0 == winner );
        else
        {
            ++possibleCount;
            if ( session.CountAlive() > session.roster.GetQuorum() )
                ASSERT_TRUE( 0 != winner );

            // when only members are gone the others need one round
            if ( 0 == loss.permille && 0 == brokenCount )
                ASSERT_TRUE( 1 == rounds && session.IsElected() && ( goneCount > 0 || winner == session.GetBest() ) );
        }
        if ( 0 != winner )
        {
            ++electedCount;
            roundCount += rounds;
        }
    }

    // when no member is to spare all of them have to reach each other
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, electedCount << " of " << possibleCount << " random patterns with a quorum elect a leader, in " << roundCount << " rounds" );
    ASSERT_TRUE( electedCount * 100 > possibleCount * 85 );
}

/*-------------------------------------------------------------------------*/

static void
TestOrderOfArrival( void )
{GUCEF_TRACE;

    // ballots that differ since VIEWs were lost: the same losses with other delays give the same set and the same result
    UInt32 severalCounts = 0;
    for ( UInt32 seed=0; seed<30; ++seed )
    {
        CORE::CDynamicBuffer first;
        for ( UInt32 order=0; order<4; ++order )
        {
            class CLoseViews : public CInterference
            {
                public:
                CSimulatedElection* session;
                UInt32 seed;
                virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
                {
                    UInt32 from = session->nodes[ transit.fromNode ]->peerId;
                    UInt32 to = session->nodes[ transit.toNode ]->peerId;
                    return DRN::DRN_SESSION_VIEW != transit.opcode || 0 != ( from * 31 + to * 17 + seed ) % 3 || GUCEF_NULL == session->interference;
                }
            };
            CSimulatedElection session( 8, 400 + seed );
            CLoseViews loss;
            loss.session = &session;
            loss.seed = seed;
            session.interference = &loss;
            session.maxDelayMs = 5 + order * 30;
            session.Round();
            REQUIRE_TRUE( session.IsElected() );
            const DRN::CDRNLeaderAggregate& aggregate = session.nodes[ 0 ]->election.GetAggregate();
            ASSERT_TRUE( 7 == aggregate.m_participants.size() );
            if ( 0 == order )
            {
                first = Encode( aggregate );
                if ( aggregate.m_result.m_counts.size() > 1 )
                    ++severalCounts;
            }
            else
                ASSERT_TRUE( Encode( aggregate ) == first );
        }
    }
    ASSERT_TRUE( severalCounts > 0 );
}

/*-------------------------------------------------------------------------*/

/** Changes what one member sends */
class CLiar : public CInterference
{
    public:

    enum TLie
    {
        LIE_BALLOT = 0          ,   /**< a list that does not follow from the VIEWs */
        LIE_NUMBER              ,   /**< another number than it committed to */
        LIE_NO_NUMBER           ,
        LIE_VIEW_TO_SOME        ,   /**< another VIEW to member 2 */
        LIE_VIEW_TO_HALF        ,   /**< another VIEW to the members with an even peer id */
        LIE_WINNER              ,   /**< another winner in its aggregate */
        LIE_OTHERS_BALLOT       ,   /**< another list of a member in its aggregate */
        LIE_OTHERS_NUMBER       ,
        LIE_NO_AGGREGATE        ,
        LIE_REPORT              ,   /**< a mismatch that is none */
        LIE_OTHER_DIGEST            /**< a CHECK of an aggregate that nobody has */
    };

    CSimulatedElection* session;
    UInt32 peerId;
    UInt32 friendPeerId;                    /**< does the same */
    TLie lie;
    UInt32 lieCount;

    CLiar( CSimulatedElection& simulated, UInt32 who, TLie what ) : session( &simulated ), peerId( who ), friendPeerId( 0 ), lie( what ), lieCount( 0 )
    {GUCEF_TRACE;

        simulated.interference = this;
    }

    virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        UInt32 from = session->nodes[ transit.fromNode ]->peerId;
        UInt32 to = session->nodes[ transit.toNode ]->peerId;
        if ( from != peerId && from != friendPeerId )
            return true;
        bool isLie = false;
        bool isSent = true;
        if ( DRN::DRN_SESSION_BALLOT == transit.opcode && LIE_BALLOT == lie )
        {
            DRN::CDRNLeaderBallot ballot = Decode< DRN::CDRNLeaderBallot >( transit.payload );
            if ( from == ballot.m_peerId )
            {
                isLie = true;
                ballot.m_ranking.erase( std::remove( ballot.m_ranking.begin(), ballot.m_ranking.end(), from ), ballot.m_ranking.end() );
                ballot.m_ranking.insert( ballot.m_ranking.begin(), from );
                std::reverse( ballot.m_ranking.begin() + 1, ballot.m_ranking.end() );
                transit.payload = Encode( ballot );
            }
        }
        else
        if ( DRN::DRN_SESSION_NUMBER == transit.opcode && ( LIE_NUMBER == lie || LIE_NO_NUMBER == lie ) )
        {
            DRN::CDRNLeaderNumber number = Decode< DRN::CDRNLeaderNumber >( transit.payload );
            if ( from == number.m_peerId )
            {
                isLie = true;
                isSent = LIE_NO_NUMBER != lie;
                number.m_number = number.m_number > 1 ? number.m_number - 1 : 2;
                transit.payload = Encode( number );
            }
        }
        else
        if ( DRN::DRN_SESSION_VIEW == transit.opcode && ( ( LIE_VIEW_TO_SOME == lie && 2 == to ) || ( LIE_VIEW_TO_HALF == lie && 0 == to % 2 ) ) )
        {
            DRN::CDRNLeaderView view = Decode< DRN::CDRNLeaderView >( transit.payload );
            if ( from == view.m_peerId )
            {
                isLie = true;
                view.m_figures.m_ramMiB += 1000;
                transit.payload = Encode( view );
            }
        }
        else
        if ( DRN::DRN_SESSION_AGGREGATE == transit.opcode )
        {
            DRN::CDRNLeaderAggregate aggregate = Decode< DRN::CDRNLeaderAggregate >( transit.payload );
            if ( from == aggregate.m_peerId )
            {
                isLie = LIE_WINNER == lie || LIE_OTHERS_BALLOT == lie || LIE_OTHERS_NUMBER == lie || LIE_NO_AGGREGATE == lie;
                isSent = LIE_NO_AGGREGATE != lie;
                UInt32 other = aggregate.m_participants[ 0 ].GetPeerId() == from ? 1 : 0;
                if ( LIE_WINNER == lie )
                    aggregate.m_result.m_winnerPeerId = aggregate.m_result.m_winnerPeerId == from ? aggregate.m_participants[ other ].GetPeerId() : from;
                if ( LIE_OTHERS_BALLOT == lie )
                    std::reverse( aggregate.m_participants[ other ].m_ballot.m_ranking.begin(), aggregate.m_participants[ other ].m_ballot.m_ranking.end() );
                if ( LIE_OTHERS_NUMBER == lie )
                    aggregate.m_participants[ other ].m_number.m_salt[ 0 ] ^= 1;
                transit.payload = Encode( aggregate );
            }
        }
        else
        if ( DRN::DRN_SESSION_CHECK == transit.opcode && ( LIE_REPORT == lie || LIE_OTHER_DIGEST == lie ) )
        {
            isLie = true;
            DRN::CDRNLeaderCheck check = Decode< DRN::CDRNLeaderCheck >( transit.payload );
            if ( LIE_REPORT == lie )
            {
                check.m_code = DRN::DRN_LEADERCHECK_OTHER_CHANGED;
                check.m_concernsPeerId = 2;
            }
            else
                check.m_digest[ 0 ] ^= 1;
            transit.payload = Encode( check );
        }
        if ( isLie )
            ++lieCount;
        return isSent;
    }
};

/*-------------------------------------------------------------------------*/

static void
TestLyingMembers( void )
{GUCEF_TRACE;

    for ( UInt32 seed=0; seed<20; ++seed )
    {
        UInt32 liar = 2 + seed % 5;

        // a list that does not follow from the VIEWs is not counted: the best one wins, and all agree
        {
            CSimulatedElection session( 6, 500 + seed );
            CLiar lie( session, liar, CLiar::LIE_BALLOT );
            session.Round();
            ASSERT_TRUE( lie.lieCount > 0 );
            const DRN::CDRNLeaderAggregate& aggregate = session.Of( 2 ).GetAggregate();
            if ( aggregate.m_peerId != liar )
            {
                ASSERT_TRUE( session.IsElected() && session.GetBest() == session.GetWinner() );
                ASSERT_TRUE( 5 == aggregate.m_participants.size() );
                UInt32 votes = aggregate.m_result.m_counts[ 0 ].m_exhausted;
                for ( UInt32 i=0; i<aggregate.m_result.m_counts[ 0 ].m_votes.size(); ++i )
                    votes += aggregate.m_result.m_counts[ 0 ].m_votes[ i ];
                ASSERT_TRUE( 4 == votes );
            }
        }

        // another number than it committed to: it is no participant, and all leave it out from then on
        {
            CSimulatedElection session( 6, 500 + seed );
            CLiar lie( session, liar, CLiar::LIE_NUMBER );
            UInt32 rounds = 0;
            UInt32 winner = session.Elect( rounds );
            ASSERT_TRUE( 0 != winner && GUCEF_UINT32MAX != winner && liar != winner );
            for ( UInt32 i=2; i<=6; ++i )
            {
                DRN::TDRNPeerIdVector caught;
                DRN::TDRNPeerIdVector notElectable;
                session.Of( i ).GetNextExclusions( caught, notElectable );
                ASSERT_TRUE( i == liar || Contains( caught, liar ) );
                ASSERT_TRUE( i == liar || 1 == caught.size() );
            }
        }

        // it saw the numbers of the others and says nothing: it cannot be elected, in this round and the next one
        {
            CSimulatedElection session( 6, 500 + seed );
            CLiar lie( session, liar, CLiar::LIE_NO_NUMBER );
            UInt32 rounds = 0;
            UInt32 winner = session.Elect( rounds );
            ASSERT_TRUE( 0 != winner && GUCEF_UINT32MAX != winner && liar != winner );
            for ( UInt32 i=2; i<=6; ++i )
            {
                DRN::TDRNPeerIdVector caught;
                DRN::TDRNPeerIdVector notElectable;
                session.Of( i ).GetNextExclusions( caught, notElectable );
                ASSERT_TRUE( i == liar || ( caught.empty() && Contains( notElectable, liar ) && 1 == notElectable.size() ) );
            }
            session.interference = GUCEF_NULL;
            session.CarryOver();
            session.Round();
            ASSERT_TRUE( session.IsElected() && liar != session.GetWinner() );
            ASSERT_TRUE( 5 == session.Of( 2 ).GetAggregate().m_participants.size() );
        }

        // another VIEW to one member: that one reports alone, the round stands
        {
            CSimulatedElection session( 6, 500 + seed );
            CLiar lie( session, 3 + seed % 4, CLiar::LIE_VIEW_TO_SOME );
            session.Round();
            ASSERT_TRUE( session.IsElected() );
        }

        // ... to half of them: they cannot agree, but there are never two leaders
        {
            CSimulatedElection session( 7, 500 + seed );
            CLiar lie( session, liar, CLiar::LIE_VIEW_TO_HALF );
            UInt32 rounds = 0;
            ASSERT_TRUE( GUCEF_UINT32MAX != session.Elect( rounds ) );
        }

        // a report or a CHECK that is wrong does not stop the others, two that belong together do
        for ( UInt32 i=0; i<2; ++i )
        {
            CSimulatedElection session( 6, 500 + seed );
            CLiar lie( session, liar, 0 == i ? CLiar::LIE_REPORT : CLiar::LIE_OTHER_DIGEST );
            session.Round();
            ASSERT_TRUE( lie.lieCount > 0 && session.GetBest() == session.GetWinner() );
            ASSERT_TRUE( 5 == session.CountPhase( CElection::PHASE_DONE ) );
            lie.friendPeerId = 2 + ( liar - 1 ) % 5;
            session.Round();
            if ( 0 == i )
            {
                // the two themselves do not know what they said
                session.Node( liar ).isAlive = false;
                session.Node( lie.friendPeerId ).isAlive = false;
                ASSERT_TRUE( 0 == session.GetWinner() );
            }
            else
                ASSERT_TRUE( GUCEF_UINT32MAX != session.GetWinner() );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Repeats the round of a session with other seeds until this member aggregates */
static bool
AggregatesWithSeed( UInt32 memberCount, UInt32 peerId, UInt32 seed )
{GUCEF_TRACE;

    CSimulatedElection session( memberCount, seed );
    session.Round();
    return peerId == session.nodes[ 0 ]->election.GetAggregate().m_peerId;
}

/*-------------------------------------------------------------------------*/

static void
TestLyingAggregator( void )
{GUCEF_TRACE;

    static const CLiar::TLie lies[] = { CLiar::LIE_WINNER, CLiar::LIE_OTHERS_BALLOT, CLiar::LIE_OTHERS_NUMBER, CLiar::LIE_NO_AGGREGATE };
    UInt32 tried = 0;
    for ( UInt32 seed=600; seed<680; ++seed )
    {
        UInt32 liar = 2 + seed % 5;
        if ( !AggregatesWithSeed( 6, liar, seed ) )
            continue;
        ++tried;
        for ( UInt32 i=0; i<4; ++i )
        {
            CSimulatedElection session( 6, seed );
            CLiar lie( session, liar, lies[ i ] );
            session.Round();
            ASSERT_TRUE( lie.lieCount > 0 && 0 == session.GetWinner() );
            bool isCaught = CLiar::LIE_WINNER == lies[ i ] || CLiar::LIE_OTHERS_NUMBER == lies[ i ] || CLiar::LIE_OTHERS_BALLOT == lies[ i ];
            for ( UInt32 n=2; n<=6; ++n )
            {
                if ( n == liar )
                    continue;
                if ( CLiar::LIE_NO_AGGREGATE != lies[ i ] )
                {
                    DRN::TDRNLeaderCheckCode code = session.GetCheckOf( n ).m_code;
                    ASSERT_TRUE( ( CLiar::LIE_OTHERS_NUMBER == lies[ i ] ? DRN::DRN_LEADERCHECK_BAD_COMMITMENT : DRN::DRN_LEADERCHECK_WRONG_RESULT ) == code );
                }
                DRN::TDRNPeerIdVector caught;
                DRN::TDRNPeerIdVector notElectable;
                session.Of( n ).GetNextExclusions( caught, notElectable );
                ASSERT_TRUE( isCaught == Contains( caught, liar ) && caught.size() <= 1 && notElectable.empty() );
            }

            // it does not aggregate again and does not win, but it can still be one of the quorum
            session.CarryOver();
            UInt32 rounds = 0;
            UInt32 winner = session.Elect( rounds );
            ASSERT_TRUE( 0 != winner && GUCEF_UINT32MAX != winner );
            if ( isCaught )
            {
                ASSERT_TRUE( 1 == rounds && liar != winner );
                const DRN::CDRNLeaderAggregate& aggregate = session.Of( 2 == liar ? 3 : 2 ).GetAggregate();
                ASSERT_TRUE( liar != aggregate.m_peerId && 4 == aggregate.m_participants.size() );
            }
        }
    }
    ASSERT_TRUE( tried > 5 );
}

/*-------------------------------------------------------------------------*/

/** The aggregator hears nothing of a member and nobody tells it, but the others know that it could know */
class CKeepFrom : public CInterference
{
    public:

    CSimulatedElection* session;
    UInt32 ofPeerId;
    UInt32 toPeerId;

    CKeepFrom( CSimulatedElection& simulated, UInt32 of, UInt32 to ) : session( &simulated ), ofPeerId( of ), toPeerId( to )
    {GUCEF_TRACE;

        simulated.interference = this;
    }

    virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( session->nodes[ transit.toNode ]->peerId != toPeerId )
            return true;
        if ( DRN::DRN_SESSION_VIEW == transit.opcode )
            return ofPeerId != Decode< DRN::CDRNLeaderView >( transit.payload ).m_peerId;
        if ( DRN::DRN_SESSION_BALLOT == transit.opcode )
            return ofPeerId != Decode< DRN::CDRNLeaderBallot >( transit.payload ).m_peerId;
        if ( DRN::DRN_SESSION_NUMBER == transit.opcode )
            return ofPeerId != Decode< DRN::CDRNLeaderNumber >( transit.payload ).m_peerId;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static void
TestLeftOut( void )
{GUCEF_TRACE;

    UInt32 reported = 0;
    for ( UInt32 seed=700; seed<760; ++seed )
    {
        CSimulatedElection session( 6, seed );
        CKeepFrom keep( session, 4, 2 );
        session.Round();
        ASSERT_TRUE( GUCEF_UINT32MAX != session.GetWinner() );
        const DRN::CDRNLeaderAggregate& aggregate = session.Of( 3 ).GetAggregate();
        if ( 2 != aggregate.m_peerId )
            continue;
        ++reported;
        ASSERT_TRUE( 4 == aggregate.m_participants.size() );
        ASSERT_TRUE( 0 == session.GetWinner() );
        for ( UInt32 i=3; i<=6; ++i )
        {
            DRN::CDRNLeaderCheck check = session.GetCheckOf( i );
            ASSERT_TRUE( DRN::DRN_LEADERCHECK_LEFT_OUT == check.m_code && 4 == check.m_concernsPeerId );
        }

        // nobody can prove it, so nobody is left out for it
        DRN::TDRNPeerIdVector caught;
        DRN::TDRNPeerIdVector notElectable;
        session.Of( 3 ).GetNextExclusions( caught, notElectable );
        ASSERT_TRUE( caught.empty() && notElectable.empty() );
    }
    ASSERT_TRUE( reported > 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  Two programs with the same peer id, which tell the two halves of the others another thing about what they hold. Nobody can see that alone: each half gets an aggregate that adds up, and a CHECK for it.
 */
class CTwoFaces : public CInterference
{
    public:

    CSimulatedElection* session;
    UInt32 peerId;
    UInt32 aggregateCount[ 2 ];
    CORE::CDynamicBuffer otherDigest;

    CTwoFaces( CSimulatedElection& simulated, UInt32 who ) : session( &simulated ), peerId( who ), otherDigest()
    {GUCEF_TRACE;

        aggregateCount[ 0 ] = aggregateCount[ 1 ] = 0;
        simulated.interference = this;
        simulated.AddNode( who );
    }

    virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( session->nodes[ transit.fromNode ]->peerId != peerId )
            return true;
        UInt32 face = transit.fromNode == peerId - 2 ? 0 : 1;
        UInt32 lastOfHalf = ( (UInt32) session->roster.m_members.size() - 1 ) / 2 + 1;
        if ( ( 0 == face ) != ( session->nodes[ transit.toNode ]->peerId <= lastOfHalf ) )
            return false;
        if ( DRN::DRN_SESSION_AGGREGATE == transit.opcode )
            ++aggregateCount[ face ];
        if ( 0 == face )
            return true;
        if ( DRN::DRN_SESSION_NUMBER == transit.opcode )
        {
            DRN::CDRNLeaderNumber number = Decode< DRN::CDRNLeaderNumber >( transit.payload );
            if ( peerId == number.m_peerId )
                std::reverse( number.m_held.begin(), number.m_held.end() );
            transit.payload = Encode( number );
        }
        else
        if ( DRN::DRN_SESSION_AGGREGATE == transit.opcode )
        {
            DRN::CDRNLeaderAggregate aggregate = Decode< DRN::CDRNLeaderAggregate >( transit.payload );
            for ( UInt32 i=0; i<aggregate.m_participants.size(); ++i )
            {
                if ( peerId == aggregate.m_participants[ i ].GetPeerId() )
                    std::reverse( aggregate.m_participants[ i ].m_number.m_held.begin(), aggregate.m_participants[ i ].m_number.m_held.end() );
            }
            transit.payload = Encode( aggregate );
            UInt8 digest[ DRN::DRN_LEADER_DIGEST_SIZE ];
            aggregate.GetDigest( digest );
            otherDigest.CopyFrom( 0, sizeof( digest ), digest );
        }
        else
        if ( DRN::DRN_SESSION_CHECK == transit.opcode && otherDigest.GetDataSize() > 0 )
        {
            DRN::CDRNLeaderCheck check = Decode< DRN::CDRNLeaderCheck >( transit.payload );
            memcpy( check.m_digest, otherDigest.GetConstBufferPtr(), sizeof( check.m_digest ) );
            transit.payload = Encode( check );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static void
TestTwoAggregates( void )
{GUCEF_TRACE;

    // an aggregator that gives one half another set than the other, and its vote to both
    UInt32 twoFaced = 0;
    for ( UInt32 memberCount=4; memberCount<=9; ++memberCount )
    {
        for ( UInt32 seed=0; seed<60; ++seed )
        {
            CSimulatedElection session( memberCount, 800 + seed );
            CTwoFaces faces( session, 2 );

            // the leader hands over and takes part, so that each half and the two-faced one are a quorum
            session.AddNode( 1 );
            session.Round();
            if ( faces.aggregateCount[ 0 ] > 0 && faces.aggregateCount[ 1 ] > 0 )
                ++twoFaced;

            // what the two faces think themselves does not count
            session.nodes[ 0 ]->isAlive = false;
            session.nodes[ memberCount - 1 ]->isAlive = false;
            ASSERT_TRUE( GUCEF_UINT32MAX != session.GetWinner() );
        }
    }
    ASSERT_TRUE( twoFaced > 10 );
}

/*-------------------------------------------------------------------------*/

static void
TestOneChecker( void )
{GUCEF_TRACE;

    // of three members two are left: the one that checks the other is enough to start over
    for ( UInt32 seed=0; seed<20; ++seed )
    {
        CSimulatedElection session( 3, 850 + seed );
        session.Round();
        REQUIRE_TRUE( session.IsElected() );
        UInt32 aggregator = session.Of( 2 ).GetAggregate().m_peerId;
        CSimulatedElection again( 3, 850 + seed );
        CLiar lie( again, 5 - aggregator, CLiar::LIE_REPORT );
        again.Round();
        ASSERT_TRUE( 0 == again.Of( aggregator ).GetWinner() && CElection::PHASE_FAILED == again.Of( aggregator ).GetPhase() );

        CSimulatedElection wrong( 3, 850 + seed );
        CLiar cheat( wrong, aggregator, CLiar::LIE_WINNER );
        wrong.Round();
        ASSERT_TRUE( CElection::PHASE_FAILED == wrong.Of( 5 - aggregator ).GetPhase() );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestQuorum( void )
{GUCEF_TRACE;

    // less than a quorum ends without a result, in time
    for ( UInt32 memberCount=2; memberCount<=9; ++memberCount )
    {
        for ( UInt32 aliveCount=1; aliveCount<memberCount; ++aliveCount )
        {
            CSimulatedElection session( memberCount, 900 + memberCount );
            for ( UInt32 i=aliveCount; i<session.nodes.size(); ++i )
                session.nodes[ i ]->isAlive = false;
            session.Round();
            ASSERT_TRUE( session.IsOver() );
            ASSERT_TRUE( ( aliveCount > memberCount / 2 ) == session.IsElected() );
            ASSERT_TRUE( ( aliveCount > memberCount / 2 ) == ( 0 != session.GetWinner() ) );
        }
    }

    // a split: only the larger side of seven has a leader, and none of six
    for ( UInt32 memberCount=6; memberCount<=8; ++memberCount )
    {
        CSimulatedElection session( memberCount, 950 );
        for ( UInt32 a=2; a<=memberCount; ++a )
        {
            for ( UInt32 b=2; b<=memberCount; ++b )
            {
                if ( ( a <= 4 ) != ( b <= 4 ) )
                    session.Break( a, b );
            }
        }
        UInt32 rounds = 0;
        ASSERT_TRUE( 0 == session.Elect( rounds ) );
    }
    CSimulatedElection session( 7, 951 );
    for ( UInt32 a=2; a<=5; ++a )
    {
        for ( UInt32 b=6; b<=7; ++b )
        {
            session.Break( a, b );
            session.Break( b, a );
        }
    }
    session.Round();
    ASSERT_TRUE( session.GetWinner() >= 2 && session.GetWinner() <= 5 );
    ASSERT_TRUE( 4 == session.CountPhase( CElection::PHASE_DONE ) && 2 == session.CountPhase( CElection::PHASE_FAILED ) );

    // nobody hears the best one but one member: it is no candidate
    CSimulatedElection deaf( 6, 952 );
    UInt32 best = deaf.GetBest();
    for ( UInt32 i=2; i<=6; ++i )
    {
        DRN::TDRNPeerIdVector& heard = deaf.View( i ).m_heard;
        if ( i != ( 2 == best ? 3u : 2u ) )
            heard.erase( std::remove( heard.begin(), heard.end(), best ), heard.end() );
    }
    deaf.Round();
    ASSERT_TRUE( deaf.IsElected() && best != deaf.GetWinner() );

    // nobody can be elected
    CSimulatedElection nobody( 4, 953 );
    for ( UInt32 i=2; i<=4; ++i )
        nobody.View( i ).m_figures.m_isEligible = false;
    nobody.Round();
    ASSERT_TRUE( 0 == nobody.GetWinner() && 3 == nobody.CountPhase( CElection::PHASE_FAILED ) );
}

/*-------------------------------------------------------------------------*/

/** Runs a round of which the witness gives its vote to the first that asks, once */
static void
RunWithWitness( CSimulatedElection& session, bool isGiven, bool isAnswering )
{GUCEF_TRACE;

    session.Begin();
    CORE::CDynamicBuffer votedFor;
    for ( UInt32 i=0; i<LongestRoundMs / 5 && !session.IsOver(); ++i )
    {
        session.Run( 5 );
        for ( UInt32 n=0; n<session.nodes.size(); ++n )
        {
            CElection& election = session.nodes[ n ]->election;
            if ( !isAnswering || !session.nodes[ n ]->isAlive || !election.NeedsWitness() )
                continue;
            UInt8 digest[ DRN::DRN_LEADER_DIGEST_SIZE ];
            election.GetAggregate().GetDigest( digest );
            if ( 0 == votedFor.GetDataSize() )
                votedFor.CopyFrom( 0, sizeof( digest ), digest );
            bool isSame = 0 == memcmp( votedFor.GetConstBufferPtr(), digest, sizeof( digest ) );

            // what does not belong to the result makes no difference
            UInt8 other[ DRN::DRN_LEADER_DIGEST_SIZE ];
            memcpy( other, digest, sizeof( other ) );
            other[ 31 ] ^= 1;
            election.OnWitnessVote( session.term + 1, digest, true, session.nowMs );
            election.OnWitnessVote( session.term, other, true, session.nowMs );
            election.OnWitnessVote( session.term, GUCEF_NULL, true, session.nowMs );
            ASSERT_TRUE( election.NeedsWitness() );
            election.OnWitnessVote( session.term, digest, isGiven && isSame, session.nowMs );
            ASSERT_FALSE( election.NeedsWitness() );
        }
    }
    ASSERT_TRUE( session.IsOver() );
}

/*-------------------------------------------------------------------------*/

static void
TestWitness( void )
{GUCEF_TRACE;

    // of four the leader and one more are gone
    for ( UInt32 way=0; way<4; ++way )
    {
        CSimulatedElection session( 4, 1000 + way );
        session.roster.m_hasWitness = 3 != way;
        session.Node( 3 ).isAlive = false;
        RunWithWitness( session, 0 == way, 2 != way );
        ASSERT_TRUE( ( 0 == way ) == session.IsElected() );
        ASSERT_TRUE( ( 0 == way ) == ( 0 != session.GetWinner() ) );
    }

    // it is not asked when it is not needed, nor with an odd number of members
    CSimulatedElection enough( 4, 1010 );
    enough.roster.m_hasWitness = true;
    RunWithWitness( enough, false, true );
    ASSERT_TRUE( enough.IsElected() );
    CSimulatedElection odd( 5, 1011 );
    odd.roster.m_hasWitness = true;
    odd.Node( 2 ).isAlive = false;
    odd.Node( 3 ).isAlive = false;
    RunWithWitness( odd, true, true );
    ASSERT_TRUE( 0 == odd.GetWinner() );

    // six members in a planned change, three on each side: the side that asks first
    for ( UInt32 seed=0; seed<10; ++seed )
    {
        CSimulatedElection split( 6, 1020 + seed );
        split.roster.m_hasWitness = true;
        split.AddNode( 1 );
        for ( UInt32 a=1; a<=6; ++a )
        {
            for ( UInt32 b=1; b<=6; ++b )
            {
                if ( ( a <= 3 ) != ( b <= 3 ) )
                    split.Break( a, b );
            }
        }
        RunWithWitness( split, true, true );
        ASSERT_TRUE( 0 != split.GetWinner() && GUCEF_UINT32MAX != split.GetWinner() );
        ASSERT_TRUE( 3 == split.CountPhase( CElection::PHASE_DONE ) && 3 == split.CountPhase( CElection::PHASE_FAILED ) );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestExclusions( void )
{GUCEF_TRACE;

    CSimulatedElection session( 6, 1100 );
    UInt32 best = session.GetBest();

    // not all members have to know of it: the result follows from the aggregate alone
    for ( UInt32 i=2; i<=6; ++i )
    {
        DRN::TDRNPeerIdVector caught;
        DRN::TDRNPeerIdVector notElectable;
        if ( i <= 4 + ( best <= 4 ? 1 : 0 ) )
        {
            notElectable.push_back( best );
            notElectable.push_back( best );
        }
        session.Of( i ).SetExclusions( caught, notElectable );
        session.Of( i ).GetNextExclusions( caught, notElectable );
        ASSERT_TRUE( notElectable.size() <= 1 );
    }
    for ( UInt32 i=0; i<10; ++i )
    {
        session.Round();
        ASSERT_TRUE( session.IsElected() && best != session.GetWinner() );
        ASSERT_TRUE( 5 == session.Of( 2 ).GetAggregate().m_participants.size() );
        session.CarryOver();
    }

    // caught: neither aggregator nor participant, but its CHECK is one of the quorum
    CSimulatedElection small( 5, 1101 );
    small.Node( 5 ).isAlive = false;
    for ( UInt32 i=2; i<=3; ++i )
    {
        DRN::TDRNPeerIdVector caught( 1, 4 );
        small.Of( i ).SetExclusions( caught, DRN::TDRNPeerIdVector() );
    }
    UInt32 electedCount = 0;
    for ( UInt32 i=0; i<20; ++i )
    {
        small.Round();
        ASSERT_TRUE( GUCEF_UINT32MAX != small.GetWinner() && 4 != small.GetWinner() );
        if ( 0 == small.GetWinner() )
            continue;
        ++electedCount;
        const DRN::CDRNLeaderAggregate& aggregate = small.Of( 2 ).GetAggregate();
        ASSERT_TRUE( 4 != aggregate.m_peerId && 2 == aggregate.m_participants.size() );
        ASSERT_TRUE( 3 == small.Of( 2 ).GetChecks().size() );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, electedCount << " of 20 rounds have a result with a caught member in the quorum" );
    ASSERT_TRUE( electedCount > 0 );

    // cleared again
    session.Of( 2 ).SetExclusions( DRN::TDRNPeerIdVector(), DRN::TDRNPeerIdVector() );
    DRN::TDRNPeerIdVector caught( 1, 1 );
    DRN::TDRNPeerIdVector notElectable( 1, 1 );
    session.Of( 2 ).GetNextExclusions( caught, notElectable );
    ASSERT_TRUE( caught.empty() && notElectable.empty() );
}

/*-------------------------------------------------------------------------*/

template < class T >
static bool
Give( CElection& election, UInt32 fromPeerId, UInt32 opcode, const T& message, UInt64 nowMs )
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoded = Encode( message );
    DRN::CDRNWireReader reader( encoded );
    return election.OnMessage( fromPeerId, opcode, reader, nowMs );
}

/*-------------------------------------------------------------------------*/

static UInt32
CountOutputs( CElection& election, UInt32 opcode )
{GUCEF_TRACE;

    UInt32 count = 0;
    DRN::CDRNElectionOutput output;
    while ( election.TakeOutput( output ) )
        count += output.m_opcode == opcode ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

static void
TestMessagesThatCannotBe( void )
{GUCEF_TRACE;

    CSimulatedElection session( 5, 1200 );
    CElection election;
    UInt8 salt[ DRN::DRN_LEADER_SALT_SIZE ];
    memset( salt, 7, sizeof( salt ) );

    DRN::CDRNLeaderView view = session.View( 3 );
    view.m_term = 9;
    view.m_rosterVersion = 7;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, view, 0 ) );
    ASSERT_TRUE( CElection::PHASE_IDLE == election.GetPhase() );
    election.OnTime( 1000000 );
    DRN::CDRNElectionOutput output;
    ASSERT_FALSE( election.TakeOutput( output ) );

    election.Begin( SessionName, session.settings, 2, session.roster, 9, session.View( 2 ), 5, salt, 0 );
    ASSERT_TRUE( CElection::PHASE_VIEWS == election.GetPhase() && 9 == election.GetTerm() && 0 == election.GetWinner() );
    REQUIRE_TRUE( election.TakeOutput( output ) );
    ASSERT_TRUE( 0 == output.m_toPeerId && DRN::DRN_SESSION_VIEW == output.m_opcode );
    ASSERT_FALSE( election.TakeOutput( output ) );

    // of another round, roster or sender
    DRN::CDRNLeaderView bad = view;
    bad.m_term = 8;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, bad, 0 ) );
    bad.m_term = 10;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, bad, 0 ) );
    bad = view;
    bad.m_rosterVersion = 6;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, bad, 0 ) );
    ASSERT_FALSE( Give( election, 4, DRN::DRN_SESSION_VIEW, view, 0 ) );
    ASSERT_FALSE( Give( election, 2, DRN::DRN_SESSION_VIEW, view, 0 ) );
    ASSERT_FALSE( Give( election, 99, DRN::DRN_SESSION_VIEW, view, 0 ) );
    bad = view;
    bad.m_figures.m_peerId = 4;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, bad, 0 ) );
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_ROSTER, view, 0 ) );
    DRN::CDRNWireReader empty( "", 0 );
    ASSERT_FALSE( election.OnMessage( 3, DRN::DRN_SESSION_AGGREGATE, empty, 0 ) );

    // twice the same is no harm, something else the second time is refused
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_VIEW, view, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_VIEW, view, 0 ) );
    bad = view;
    ++bad.m_figures.m_cores;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_VIEW, bad, 0 ) );
    DRN::CDRNLeaderBallot ballot;
    ballot.m_term = 9;
    ballot.m_rosterVersion = 7;
    ballot.m_peerId = 3;
    ballot.m_ranking.push_back( 3 );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_BALLOT, ballot, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_BALLOT, ballot, 0 ) );
    ballot.m_ranking.push_back( 2 );
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_BALLOT, ballot, 0 ) );
    DRN::CDRNLeaderNumber number;
    number.m_term = 9;
    number.m_rosterVersion = 7;
    number.m_peerId = 3;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_NUMBER, number, 0 ) );
    number.m_number = 12;
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_NUMBER, number, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_NUMBER, number, 0 ) );
    ++number.m_number;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_NUMBER, number, 0 ) );
    DRN::CDRNLeaderCheck check;
    check.m_term = 9;
    check.m_rosterVersion = 7;
    check.m_peerId = 3;
    ASSERT_FALSE( Give( election, 4, DRN::DRN_SESSION_CHECK, check, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_CHECK, check, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_CHECK, check, 0 ) );
    check.m_digest[ 3 ] = 1;
    ASSERT_FALSE( Give( election, 3, DRN::DRN_SESSION_CHECK, check, 0 ) );

    // the own number is a secret until the ballots are out
    DRN::CDRNLeaderFetch fetch;
    fetch.m_term = 9;
    fetch.m_rosterVersion = 7;
    fetch.m_peerId = 3;
    fetch.m_what = DRN::CDRNLeaderFetch::FETCH_MEMBER;
    fetch.m_ofPeerId = 2;
    ASSERT_FALSE( Give( election, 4, DRN::DRN_SESSION_FETCH, fetch, 0 ) );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_FETCH, fetch, 0 ) );
    ASSERT_TRUE( 0 == CountOutputs( election, DRN::DRN_SESSION_NUMBER ) );
    election.OnTime( GatherMs );
    ASSERT_TRUE( election.GetPhase() > CElection::PHASE_VIEWS );
    election.OnTime( 2 * GatherMs );
    CountOutputs( election, 0 );
    ASSERT_TRUE( Give( election, 3, DRN::DRN_SESSION_FETCH, fetch, 2 * GatherMs ) );
    ASSERT_TRUE( 1 == CountOutputs( election, DRN::DRN_SESSION_NUMBER ) );

    // a member does not get answers without end
    UInt32 answered = 0;
    while ( answered < 1000 && Give( election, 3, DRN::DRN_SESSION_FETCH, fetch, 2 * GatherMs ) )
        ++answered;
    ASSERT_TRUE( answered >= 5 && answered < 50 );
    fetch.m_peerId = 4;
    ASSERT_TRUE( Give( election, 4, DRN::DRN_SESSION_FETCH, fetch, 2 * GatherMs ) );
    fetch.m_ofPeerId = 77;
    ASSERT_FALSE( Give( election, 4, DRN::DRN_SESSION_FETCH, fetch, 2 * GatherMs ) );
    fetch.m_what = DRN::CDRNLeaderFetch::FETCH_AGGREGATE;
    CountOutputs( election, 0 );
    ASSERT_TRUE( Give( election, 4, DRN::DRN_SESSION_FETCH, fetch, 2 * GatherMs ) );
    ASSERT_TRUE( 0 == CountOutputs( election, DRN::DRN_SESSION_AGGREGATE ) );

    // a round that cannot begin
    election.Begin( SessionName, session.settings, 88, session.roster, 10, session.View( 2 ), 5, salt, 0 );
    ASSERT_TRUE( CElection::PHASE_FAILED == election.GetPhase() );
    election.Begin( SessionName, session.settings, 2, session.roster, 11, session.View( 2 ), 0, salt, 0 );
    ASSERT_TRUE( CElection::PHASE_FAILED == election.GetPhase() && !election.TakeOutput( output ) );
}

/*-------------------------------------------------------------------------*/

static void
TestLateCheck( void )
{GUCEF_TRACE;

    // reports that come after the vote timeout still stop a result
    class CLateReports : public CInterference
    {
        public:
        CSimulatedElection* session;
        virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
        {
            UInt32 from = session->nodes[ transit.fromNode ]->peerId;
            if ( DRN::DRN_SESSION_CHECK == transit.opcode && from >= 6 )
            {
                DRN::CDRNLeaderCheck check = Decode< DRN::CDRNLeaderCheck >( transit.payload );
                check.m_code = DRN::DRN_LEADERCHECK_OTHER_CHANGED;
                transit.payload = Encode( check );
                transit.atMs += 7 == from ? 2 * VoteTimeoutMs : VoteTimeoutMs + VoteTimeoutMs / 2;
            }
            return true;
        }
    };
    CSimulatedElection session( 7, 1300 );
    CLateReports late;
    late.session = &session;
    session.interference = &late;
    session.Begin();
    session.Run( VoteTimeoutMs + 400 );
    ASSERT_TRUE( CElection::PHASE_DONE == session.Of( 2 ).GetPhase() && 4 == session.Of( 2 ).GetChecks().size() );
    UInt32 winner = session.Of( 2 ).GetWinner();
    session.Run( VoteTimeoutMs / 2 );
    ASSERT_TRUE( winner == session.Of( 2 ).GetWinner() && 5 == session.Of( 2 ).GetChecks().size() );
    session.Run( LongestRoundMs );
    ASSERT_TRUE( CElection::PHASE_FAILED == session.Of( 2 ).GetPhase() && 0 == session.Of( 2 ).GetWinner() );
    ASSERT_TRUE( 6 == session.Of( 2 ).GetChecks().size() );
}

/*-------------------------------------------------------------------------*/

/** Changes bytes of some messages, and sends others twice */
class CGarbage : public CInterference
{
    public:

    CSimulatedRandom random;

    explicit CGarbage( UInt32 seed ) : random() { random.Seed( seed ); }

    virtual bool OnTransit( CTransit& transit ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 == random.GetBelow( 6 ) && transit.payload.GetDataSize() > 0 )
        {
            UInt32 changes = 1 + random.GetBelow( 3 );
            for ( UInt32 i=0; i<changes; ++i )
            {
                UInt32 place = random.GetBelow( transit.payload.GetDataSize() );
                transit.payload[ place ] = (UInt8) random.GetBelow( 256 );
            }
            if ( 0 == random.GetBelow( 4 ) )
                transit.payload.SetDataSize( random.GetBelow( transit.payload.GetDataSize() ) );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static void
TestGarbage( void )
{GUCEF_TRACE;

    UInt32 refused = 0;
    for ( UInt32 seed=0; seed<300; ++seed )
    {
        CSimulatedElection session( 3 + seed % 6, 1400 + seed );
        CGarbage garbage( seed );
        session.interference = &garbage;
        UInt32 rounds = 0;
        ASSERT_TRUE( GUCEF_UINT32MAX != session.Elect( rounds ) );
        ASSERT_TRUE( session.IsOver() );
        refused += session.refusedCount;
    }
    ASSERT_TRUE( refused > 100 );
}

/*-------------------------------------------------------------------------*/

static void
TestNoAllocationsWhileWaiting( void )
{GUCEF_TRACE;

    if ( !IsAllocationCountingAvailable() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Allocations are not counted: " << GetAllocationCountingUnavailableReason() );
        return;
    }

    // the time is given all the time, also when there is nothing to do: in each step, without an aggregate, and after it
    for ( UInt32 way=0; way<3; ++way )
    {
        CSimulatedElection session( 6, 1500 );
        if ( 1 == way )
            session.nodes[ 4 ]->isAlive = false;
        CLiar lie( session, session.nodes[ 0 ]->peerId, CLiar::LIE_NO_AGGREGATE );
        if ( 2 == way )
            lie.friendPeerId = 3;
        session.Begin();
        UInt32 allocations = 0;
        for ( UInt32 i=0; i<LongestRoundMs/5; ++i )
        {
            session.Run( 5 );
            for ( UInt32 n=0; n<4; ++n )
            {
                CElection& election = session.nodes[ n ]->election;
                election.OnTime( session.nowMs );
                session.Take( n );
                StartAllocationCounting();
                election.OnTime( session.nowMs );
                allocations += StopAllocationCounting();
            }
        }
        ASSERT_TRUE( session.IsOver() );
        ASSERT_TRUE( 0 == allocations );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderElectionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderElection" );

    GUCEF_TESTFW_TESTCASE( "Leader election: All members elect the best one, in one round" )
    try
    {
        TestUndisturbed();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: The numbers decide who aggregates, and nothing else" )
    try
    {
        TestAggregatorOfTheLot();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Each message lost in turn" )
    try
    {
        TestEveryMessageLost();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: A member vanishes after each of its messages" )
    try
    {
        TestMemberVanishes();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: What a member lacks comes from another one" )
    try
    {
        TestFetchFromOthers();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Random losses, broken links and members that are gone never make two leaders" )
    try
    {
        TestRandomPatterns();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: The order of arrival makes no difference" )
    try
    {
        TestOrderOfArrival();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Members that lie" )
    try
    {
        TestLyingMembers();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: An aggregator that lies" )
    try
    {
        TestLyingAggregator();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: An aggregator that leaves a member out" )
    try
    {
        TestLeftOut();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: An aggregator with two aggregates" )
    try
    {
        TestTwoAggregates();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: One report is enough when there is one to check" )
    try
    {
        TestOneChecker();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: No leader without a quorum, or one that is not heard" )
    try
    {
        TestQuorum();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: The vote of a witness" )
    try
    {
        TestWitness();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Who is left out of the next rounds" )
    try
    {
        TestExclusions();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Messages that cannot be, twice or at the wrong time" )
    try
    {
        TestMessagesThatCannotBe();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: A CHECK that comes late" )
    try
    {
        TestLateCheck();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: Garbage" )
    try
    {
        TestGarbage();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader election: No allocations while a member waits" )
    try
    {
        TestNoAllocationsWhileWaiting();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
