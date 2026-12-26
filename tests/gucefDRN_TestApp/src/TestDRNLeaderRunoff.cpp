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

#include "TestDRNSimulatedRandom.h"

#include "TestDRNLeaderRunoff.h"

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

static DRN::CDRNLeaderBallot
MakeBallot( UInt32 peerId, UInt32 first = 0, UInt32 second = 0, UInt32 third = 0, UInt32 fourth = 0 )
{GUCEF_TRACE;

    DRN::CDRNLeaderBallot ballot;
    ballot.m_peerId = peerId;
    UInt32 ranking[] = { first, second, third, fourth };
    for ( UInt32 i=0; i<4 && 0 != ranking[ i ]; ++i )
        ballot.m_ranking.push_back( ranking[ i ] );
    return ballot;
}

/*-------------------------------------------------------------------------*/

static DRN::TDRNPeerIdVector
MakeCandidates( UInt32 first, UInt32 last )
{GUCEF_TRACE;

    DRN::TDRNPeerIdVector candidates;
    for ( UInt32 i=first; i<=last; ++i )
        candidates.push_back( i );
    return candidates;
}

/*-------------------------------------------------------------------------*/

/** Whether a count has these votes, in ascending order of peer id of who is still in */
static bool
IsCount( const DRN::CDRNRunoffCount& count, UInt32 candidateCount, UInt32 first, UInt32 second, UInt32 third, UInt32 fourth, UInt32 exhausted, UInt32 outPeerId )
{GUCEF_TRACE;

    UInt32 votes[] = { first, second, third, fourth };
    if ( count.m_candidates.size() != candidateCount || count.m_votes.size() != candidateCount || count.m_exhausted != exhausted || count.m_outPeerId != outPeerId )
        return false;
    for ( UInt32 i=0; i<candidateCount; ++i )
    {
        if ( count.m_votes[ i ] != votes[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestRunoff( void )
{GUCEF_TRACE;

    DRN::TDRNLeaderBallotVector ballots;
    ballots.push_back( MakeBallot( 2, 3, 5, 4 ) );
    ballots.push_back( MakeBallot( 3, 2, 5, 4 ) );
    ballots.push_back( MakeBallot( 4, 5, 2, 3 ) );
    ballots.push_back( MakeBallot( 5, 4, 2, 3 ) );
    DRN::CDRNRunoffResult result;
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 2, 5 ), 7100000922ULL, result ) );
    REQUIRE_TRUE( 4 == result.m_counts.size() );
    ASSERT_TRUE( IsCount( result.m_counts[ 0 ], 4, 1, 1, 1, 1, 0, 4 ) );
    ASSERT_TRUE( IsCount( result.m_counts[ 1 ], 3, 2, 1, 1, 0, 0, 3 ) );
    ASSERT_TRUE( IsCount( result.m_counts[ 2 ], 2, 2, 2, 0, 0, 0, 2 ) );
    ASSERT_TRUE( IsCount( result.m_counts[ 3 ], 1, 3, 0, 0, 0, 1, 0 ) );
    ASSERT_TRUE( 5 == result.m_winnerPeerId );

    // the result is the same one after it was sent
    CORE::CDynamicBuffer encoded;
    DRN::CDRNWireWriter writer( encoded );
    result.Write( writer );
    encoded.SetDataSize( writer.GetOffset() );
    DRN::CDRNWireReader reader( encoded );
    DRN::CDRNRunoffResult copy;
    ASSERT_TRUE( copy != result );
    ASSERT_TRUE( copy.Read( reader ) && copy == result );
    ++copy.m_counts[ 2 ].m_votes[ 0 ];
    ASSERT_TRUE( copy != result );
}

/*-------------------------------------------------------------------------*/

static void
TestMajority( void )
{GUCEF_TRACE;

    // more than half at once
    DRN::TDRNLeaderBallotVector ballots;
    ballots.push_back( MakeBallot( 1, 3, 1, 2 ) );
    ballots.push_back( MakeBallot( 2, 3, 2, 1 ) );
    ballots.push_back( MakeBallot( 3, 1, 3, 2 ) );
    DRN::CDRNRunoffResult result;
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), 0, result ) );
    ASSERT_TRUE( 3 == result.m_winnerPeerId && 1 == result.m_counts.size() );

    // most first places are not enough: 1 leads with two of five and loses to the second choice of the others
    ballots.clear();
    ballots.push_back( MakeBallot( 1, 1, 2, 3 ) );
    ballots.push_back( MakeBallot( 2, 1, 2, 3 ) );
    ballots.push_back( MakeBallot( 3, 2, 3, 1 ) );
    ballots.push_back( MakeBallot( 4, 3, 2, 1 ) );
    ballots.push_back( MakeBallot( 5, 2, 3, 1 ) );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), 0, result ) );
    ASSERT_TRUE( 2 == result.m_winnerPeerId && 2 == result.m_counts.size() && 3 == result.m_counts[ 0 ].m_outPeerId );

    // it is no sum of ranks: 2 is second for everybody, which would win by ranks, and goes out first
    ballots.clear();
    ballots.push_back( MakeBallot( 1, 1, 2, 3 ) );
    ballots.push_back( MakeBallot( 2, 1, 2, 3 ) );
    ballots.push_back( MakeBallot( 3, 3, 2, 1 ) );
    ballots.push_back( MakeBallot( 4, 3, 2, 1 ) );
    ballots.push_back( MakeBallot( 5, 3, 2, 1 ) );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), 0, result ) );
    ASSERT_TRUE( 3 == result.m_winnerPeerId );
}

/*-------------------------------------------------------------------------*/

static void
TestExhausted( void )
{GUCEF_TRACE;

    // lists without a candidate that is still in are no part of the half
    DRN::TDRNLeaderBallotVector ballots;
    ballots.push_back( MakeBallot( 1, 1 ) );
    ballots.push_back( MakeBallot( 2, 1 ) );
    ballots.push_back( MakeBallot( 3, 2 ) );
    ballots.push_back( MakeBallot( 4 ) );
    ballots.push_back( MakeBallot( 5, 9, 8 ) );
    DRN::CDRNRunoffResult result;
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 2 ), 0, result ) );
    ASSERT_TRUE( 1 == result.m_winnerPeerId && 1 == result.m_counts.size() && 2 == result.m_counts[ 0 ].m_exhausted );

    // others in a list are passed over, also twice the same
    ballots.clear();
    ballots.push_back( MakeBallot( 1, 9, 9, 2, 2 ) );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 2 ), 0, result ) );
    ASSERT_TRUE( 2 == result.m_winnerPeerId && 1 == result.m_counts[ 0 ].m_votes[ 1 ] );

    // the last one left wins without a vote
    ballots.clear();
    ballots.push_back( MakeBallot( 1 ) );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 7, 7 ), 5, result ) );
    ASSERT_TRUE( 7 == result.m_winnerPeerId && 1 == result.m_counts.size() && 1 == result.m_counts[ 0 ].m_exhausted );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), 5, result ) );
    ASSERT_TRUE( 3 == result.m_counts.size() && 3 == result.m_counts[ 0 ].m_outPeerId && 2 == result.m_counts[ 1 ].m_outPeerId && 1 == result.m_winnerPeerId );
}

/*-------------------------------------------------------------------------*/

static void
TestNoResult( void )
{GUCEF_TRACE;

    DRN::TDRNLeaderBallotVector ballots;
    DRN::CDRNRunoffResult result;
    result.m_winnerPeerId = 12;
    result.m_counts.resize( 3 );
    ASSERT_FALSE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), 0, result ) );
    ASSERT_TRUE( 0 == result.m_winnerPeerId && result.m_counts.empty() );
    ballots.push_back( MakeBallot( 1, 1, 2, 3 ) );
    ASSERT_FALSE( DRN::CDRNInstantRunoff::Count( ballots, DRN::TDRNPeerIdVector(), 0, result ) );
    ASSERT_TRUE( 0 == result.m_winnerPeerId && result.m_counts.empty() );
}

/*-------------------------------------------------------------------------*/

static void
TestTies( void )
{GUCEF_TRACE;

    // everybody votes for itself: who goes out is the one at the place that the sum gives, in ascending order of peer id
    for ( UInt32 tied=2; tied<=32; ++tied )
    {
        DRN::TDRNLeaderBallotVector ballots;
        for ( UInt32 i=1; i<=tied; ++i )
            ballots.push_back( MakeBallot( i * 10, i * 10 ) );
        DRN::TDRNPeerIdVector candidates;
        for ( UInt32 i=1; i<=tied; ++i )
            candidates.push_back( i * 10 );
        GUCEF::set< UInt32 > winners;
        for ( UInt64 sum=0; sum<3*(UInt64)tied; ++sum )
        {
            DRN::CDRNRunoffResult result;
            REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, candidates, sum + 5000000000ULL, result ) );
            REQUIRE_TRUE( tied == result.m_counts.size() );
            for ( UInt32 i=0; i+1<result.m_counts.size(); ++i )
            {
                const DRN::CDRNRunoffCount& count = result.m_counts[ i ];
                ASSERT_TRUE( tied - i == count.m_candidates.size() && i == count.m_exhausted );
                ASSERT_TRUE( count.m_outPeerId == count.m_candidates[ (UInt32) ( ( sum + 5000000000ULL ) % count.m_candidates.size() ) ] );
            }
            winners.insert( result.m_winnerPeerId );
        }
        ASSERT_TRUE( winners.size() > 1 );
    }

    // two with half each
    DRN::TDRNLeaderBallotVector ballots;
    ballots.push_back( MakeBallot( 1, 1, 2 ) );
    ballots.push_back( MakeBallot( 2, 2, 1 ) );
    DRN::CDRNRunoffResult result;
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 2 ), 4, result ) );
    ASSERT_TRUE( 2 == result.m_winnerPeerId );
    REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 2 ), 5, result ) );
    ASSERT_TRUE( 1 == result.m_winnerPeerId );

    // a tie for the most is none: only the fewest are drawn among
    ballots.push_back( MakeBallot( 3, 3, 1, 2 ) );
    ballots.push_back( MakeBallot( 4, 1 ) );
    ballots.push_back( MakeBallot( 5, 2 ) );
    for ( UInt64 sum=0; sum<6; ++sum )
    {
        REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, MakeCandidates( 1, 3 ), sum, result ) );
        ASSERT_TRUE( 3 == result.m_counts[ 0 ].m_outPeerId && 1 == result.m_winnerPeerId );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestRandomSets( void )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( 815 );
    UInt32 sum = 2166136261U;
    UInt32 longest = 0;
    for ( UInt32 round=0; round<2000; ++round )
    {
        UInt32 candidateCount = 1 + random.GetBelow( 0 == round % 50 ? 200 : 10 );
        UInt32 ballotCount = 1 + random.GetBelow( 0 == round % 50 ? 200 : 12 );
        DRN::TDRNPeerIdVector candidates = MakeCandidates( 3, 2 + candidateCount );
        DRN::TDRNLeaderBallotVector ballots;
        for ( UInt32 i=0; i<ballotCount; ++i )
        {
            DRN::CDRNLeaderBallot ballot = MakeBallot( i + 1 );
            UInt32 length = random.GetBelow( candidateCount + 3 );
            for ( UInt32 n=0; n<length; ++n )
                ballot.m_ranking.push_back( 1 + random.GetBelow( candidateCount + 4 ) );
            ballots.push_back( ballot );
        }
        UInt64 numbers = random.GetBelow( 100 );
        numbers = ( numbers << 32 ) + random.GetNext();

        DRN::CDRNRunoffResult result;
        REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, candidates, numbers, result ) );
        for ( UInt32 i=0; i<result.m_counts.size(); ++i )
        {
            // each count: every list has one vote or is exhausted, one goes out and it has the fewest
            const DRN::CDRNRunoffCount& count = result.m_counts[ i ];
            UInt32 votes = count.m_exhausted;
            UInt32 fewest = GUCEF_UINT32MAX;
            UInt32 most = 0;
            UInt32 votesOfOut = 0;
            for ( UInt32 n=0; n<count.m_votes.size(); ++n )
            {
                votes += count.m_votes[ n ];
                fewest = count.m_votes[ n ] < fewest ? count.m_votes[ n ] : fewest;
                most = count.m_votes[ n ] > most ? count.m_votes[ n ] : most;
                if ( count.m_candidates[ n ] == count.m_outPeerId )
                    votesOfOut = count.m_votes[ n ];
            }
            ASSERT_TRUE( ballotCount == votes && candidateCount - i == count.m_candidates.size() );
            bool isLast = i + 1 == result.m_counts.size();
            ASSERT_TRUE( isLast == ( 0 == count.m_outPeerId ) && ( isLast || votesOfOut == fewest ) );
            ASSERT_TRUE( isLast == ( 1 == count.m_candidates.size() || most * 2 > ballotCount - count.m_exhausted ) );
        }
        sum = ( sum ^ result.m_winnerPeerId ) * 16777619U;
        sum = ( sum ^ (UInt32) result.m_counts.size() ) * 16777619U;
        longest = result.m_counts.size() > longest ? (UInt32) result.m_counts.size() : longest;

        // the order of the ballots and of the candidates makes no difference
        for ( UInt32 n=0; n<3; ++n )
        {
            for ( UInt32 i=ballotCount; i>1; --i )
                std::swap( ballots[ i-1 ], ballots[ random.GetBelow( i ) ] );
            for ( UInt32 i=candidateCount; i>1; --i )
                std::swap( candidates[ i-1 ], candidates[ random.GetBelow( i ) ] );
            DRN::CDRNRunoffResult again;
            REQUIRE_TRUE( DRN::CDRNInstantRunoff::Count( ballots, candidates, numbers, again ) );
            ASSERT_TRUE( again == result );
        }
    }
    ASSERT_TRUE( longest > 20 );

    // what every compiler and platform has to make of it
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The sum over all winners is " << sum );
    ASSERT_TRUE( 3916850873U == sum );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderRunoffTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderRunoff" );

    GUCEF_TESTFW_TESTCASE( "Leader runoff: Ties and lists that run out until one has more than half" )
    try
    {
        TestRunoff();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader runoff: First places decide, not the sum of ranks" )
    try
    {
        TestMajority();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader runoff: Lists that are empty or run out" )
    try
    {
        TestExhausted();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader runoff: No candidate or no ballot" )
    try
    {
        TestNoResult();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader runoff: Ties are drawn by the sum of the numbers" )
    try
    {
        TestTies();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader runoff: Random ballots: one goes out per count, whatever the order" )
    try
    {
        TestRandomSets();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
