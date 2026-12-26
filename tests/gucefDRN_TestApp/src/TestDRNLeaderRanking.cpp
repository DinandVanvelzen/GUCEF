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

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNSimulatedRandom.h"

#include "TestDRNLeaderRanking.h"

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

/** Adds to a number that stands for everything that went in, to compare what different compilers make of it */
static void
AddToSum( UInt32& sum, UInt32 value )
{GUCEF_TRACE;

    sum = ( sum ^ value ) * 16777619U;
}

/*-------------------------------------------------------------------------*/

static void
Shuffle( CSimulatedRandom& random, DRN::TDRNLeaderFiguresVector& figures )
{GUCEF_TRACE;

    for ( UInt32 i=(UInt32) figures.size(); i>1; --i )
    {
        UInt32 other = random.GetBelow( i );
        DRN::CDRNLeaderFigures swapped( figures[ i-1 ] );
        figures[ i-1 ] = figures[ other ];
        figures[ other ] = swapped;
    }
}

/*-------------------------------------------------------------------------*/

/** A session whose members 1 to count are in the roster, with the figures of some of them */
class CRankingInput
{
    public:

    DRN::CDRNLeaderRoster roster;
    DRN::TDRNLeaderFiguresVector figures;
    DRN::TDRNLeaderScoreVector ranking;

    CRankingInput( UInt32 memberCount )
        : roster()
        , figures()
        , ranking()
    {GUCEF_TRACE;

        for ( UInt32 i=1; i<=memberCount; ++i )
        {
            DRN::CDRNLeaderRosterMember member;
            member.m_peerId = i;
            member.m_isEligible = true;
            roster.m_members.push_back( member );
        }
    }

    /** With these points for the machine: a figure of the application has all the weight */
    void AddNode( UInt32 peerId, UInt32 points )
    {GUCEF_TRACE;

        roster.m_ranking.m_figureWeights[ "points" ] = 100;
        DRN::CDRNLeaderFigures node;
        node.m_peerId = peerId;
        node.m_added[ "points" ] = points;
        figures.push_back( node );
    }

    void AddMachine( UInt32 peerId, UInt32 ramMiB, UInt32 cores, UInt32 slowMHz, UInt32 fastMHz )
    {GUCEF_TRACE;

        DRN::CDRNLeaderFigures node;
        node.m_peerId = peerId;
        node.m_ramMiB = ramMiB;
        node.m_cores = cores;
        node.m_slowMHz = slowMHz;
        node.m_fastMHz = fastMHz;
        figures.push_back( node );
    }

    DRN::CDRNLeaderFigures& Node( UInt32 peerId )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<figures.size(); ++i )
        {
            if ( figures[ i ].m_peerId == peerId )
                return figures[ i ];
        }
        throw std::exception();
    }

    /** What one end reports */
    DRN::CDRNLeaderLinkFigures& Report( UInt32 peerId, UInt32 toPeerId, const char* type, bool isDirect, bool isIncoming, UInt32 rttUs, UInt32 varianceUs = 0, UInt32 lossPermille = 0 )
    {GUCEF_TRACE;

        DRN::CDRNLeaderLinkFigures link;
        link.m_peerId = toPeerId;
        link.m_channelType = type;
        link.m_isDirect = isDirect;
        link.m_isIncoming = isIncoming;
        link.m_hasSample = true;
        link.m_rttUs = rttUs;
        link.m_varianceUs = varianceUs;
        link.m_lossPermille = lossPermille;
        Node( peerId ).m_links.push_back( link );
        return Node( peerId ).m_links.back();
    }

    /** The same figures at both ends, accepted by one of them or, with 0, by none */
    void Link( UInt32 a, UInt32 b, bool isDirect, UInt32 acceptedBy, UInt32 rttUs, UInt32 varianceUs = 0, UInt32 lossPermille = 0 )
    {GUCEF_TRACE;

        Report( a, b, "udp", isDirect, acceptedBy == a, rttUs, varianceUs, lossPermille );
        Report( b, a, "udp", isDirect, acceptedBy == b, rttUs, varianceUs, lossPermille );
    }

    bool Compute( void )
    {GUCEF_TRACE;

        return DRN::CDRNLeaderRanking::Compute( roster, figures, ranking );
    }

    const DRN::CDRNLeaderScore& Score( UInt32 peerId ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<ranking.size(); ++i )
        {
            if ( ranking[ i ].m_peerId == peerId )
                return ranking[ i ];
        }
        throw std::exception();
    }

    /** Whether these are ranked, in this order, and no others; 0 = no more */
    bool IsOrder( UInt32 first, UInt32 second = 0, UInt32 third = 0, UInt32 fourth = 0 ) const
    {GUCEF_TRACE;

        UInt32 expected[] = { first, second, third, fourth };
        UInt32 count = 0;
        while ( count < 4 && 0 != expected[ count ] )
            ++count;
        if ( ranking.size() != count )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( ranking[ i ].m_peerId != expected[ i ] )
                return false;
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Three members that are left of four, with three kinds of links */
static void
SetUpThree( CRankingInput& input )
{GUCEF_TRACE;

    input.AddMachine( 2, 16384, 8, 3600, 4400 );
    input.AddMachine( 3, 32768, 16, 3800, 5400 );
    input.AddMachine( 4, 65536, 24, 4000, 5800 );
    input.Report( 2, 3, "udp", true, false, 20000, 2000 );
    input.Report( 3, 2, "udp", true, true, 21000, 2000 );
    input.Report( 2, 4, "tcp", true, true, 42000, 4000 );
    input.Report( 4, 2, "tcp", true, false, 40000, 4000 );
    input.Report( 3, 4, "udp", false, false, 70000, 5000, 10 );
    input.Report( 4, 3, "udp", false, false, 72000, 5000, 5 );
}

/*-------------------------------------------------------------------------*/

static void
TestFormula( void )
{GUCEF_TRACE;

    CRankingInput input( 4 );
    SetUpThree( input );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.IsOrder( 2, 3, 4 ) );
    ASSERT_TRUE( 714 == input.Score( 2 ).m_network && 649 == input.Score( 2 ).m_node && 14663 == input.Score( 2 ).m_score );
    ASSERT_TRUE( 519 == input.Score( 3 ).m_network && 960 == input.Score( 3 ).m_node && 10970 == input.Score( 3 ).m_score );
    ASSERT_TRUE( 475 == input.Score( 4 ).m_network && 989 == input.Score( 4 ).m_node && 9998 == input.Score( 4 ).m_score );
    ASSERT_TRUE( !input.Score( 2 ).m_isRelayOnly && 0 == input.Score( 2 ).m_relayOnlyDeduction );

    // alone there is no link that could be bad
    CRankingInput alone( 2 );
    alone.AddMachine( 2, 0, 0, 0, 0 );
    REQUIRE_TRUE( alone.Compute() );
    ASSERT_TRUE( alone.IsOrder( 2 ) && 1000 == alone.Score( 2 ).m_network && 20020 == alone.Score( 2 ).m_score );
}

/*-------------------------------------------------------------------------*/

static void
TestAllLinksCount( void )
{GUCEF_TRACE;

    // two pairs far from each other, and one in the middle that is nobody's nearest
    CRankingInput input( 6 );
    for ( UInt32 i=2; i<=6; ++i )
        input.AddNode( i, 500 );
    input.Link( 2, 3, true, 0, 10000 );
    input.Link( 5, 6, true, 0, 10000 );
    for ( UInt32 i=2; i<=6; ++i )
    {
        if ( 4 != i )
            input.Link( 4, i, true, 0, 40000 );
    }
    input.Link( 2, 5, true, 0, 90000 );
    input.Link( 2, 6, true, 0, 90000 );
    input.Link( 3, 5, true, 0, 90000 );
    input.Link( 3, 6, true, 0, 90000 );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 5 == input.ranking.size() && 4 == input.ranking[ 0 ].m_peerId );
    ASSERT_TRUE( 728 == input.Score( 4 ).m_network );
    ASSERT_TRUE( 643 == input.Score( 2 ).m_network && 643 == input.Score( 3 ).m_network && 643 == input.Score( 5 ).m_network && 643 == input.Score( 6 ).m_network );

    // between equals the lower peer id
    ASSERT_TRUE( 2 == input.ranking[ 1 ].m_peerId && 3 == input.ranking[ 2 ].m_peerId && 5 == input.ranking[ 3 ].m_peerId && 6 == input.ranking[ 4 ].m_peerId );
}

/*-------------------------------------------------------------------------*/

static void
TestIncoming( void )
{GUCEF_TRACE;

    CRankingInput input( 3 );
    input.AddNode( 2, 237 );
    input.AddNode( 3, 1000 );
    input.Link( 2, 3, true, 2, 20000, 2000 );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 868 == input.Score( 2 ).m_network && 17254 == input.Score( 2 ).m_score );
    ASSERT_TRUE( 768 == input.Score( 3 ).m_network && 16015 == input.Score( 3 ).m_score );
    ASSERT_TRUE( input.IsOrder( 2, 3 ) );

    // both have to agree: a claim of the end that did not accept the link gives it nothing
    input.Node( 3 ).m_links[ 0 ].m_isIncoming = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 768 == input.Score( 3 ).m_network && 768 == input.Score( 2 ).m_network );
    input.Node( 2 ).m_links[ 0 ].m_isIncoming = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 868 == input.Score( 3 ).m_network );

    // nothing is incoming that is not direct for both
    input.Node( 2 ).m_links[ 0 ].m_isDirect = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 618 == input.Score( 3 ).m_network && 618 == input.Score( 2 ).m_network );
}

/*-------------------------------------------------------------------------*/

static void
TestReachableBothWays( void )
{GUCEF_TRACE;

    // the one that joined last has the better machine, and accepted no link
    CRankingInput input( 3 );
    input.AddNode( 2, 237 );
    input.AddNode( 3, 1000 );
    input.Link( 2, 3, true, 2, 20000, 2000 );
    DRN::CDRNLeaderLinkFigures& accepting = input.Node( 2 ).m_links[ 0 ];
    DRN::CDRNLeaderLinkFigures& connecting = input.Node( 3 ).m_links[ 0 ];
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 868 == input.Score( 2 ).m_network && 768 == input.Score( 3 ).m_network && input.IsOrder( 2, 3 ) );

    // the accepting end reached the other one: it counts for both, and the machine decides
    accepting.m_isOtherReachable = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 868 == input.Score( 2 ).m_network && 17254 == input.Score( 2 ).m_score );
    ASSERT_TRUE( 868 == input.Score( 3 ).m_network && 18017 == input.Score( 3 ).m_score );
    ASSERT_TRUE( input.IsOrder( 3, 2 ) );

    // the word of the one that would gain gives it nothing
    accepting.m_isOtherReachable = false;
    connecting.m_isOtherReachable = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 868 == input.Score( 2 ).m_network && 768 == input.Score( 3 ).m_network );

    // nor does the word of an end that accepted nothing give the other one something
    accepting.m_isIncoming = false;
    connecting.m_isOtherReachable = false;
    accepting.m_isOtherReachable = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 768 == input.Score( 2 ).m_network && 768 == input.Score( 3 ).m_network );

    // both ends say that they accepted it: only who the other one reached has the points
    accepting.m_isIncoming = true;
    connecting.m_isIncoming = true;
    for ( UInt32 i=0; i<4; ++i )
    {
        accepting.m_isOtherReachable = 0 != ( i & 1 );
        connecting.m_isOtherReachable = 0 != ( i & 2 );
        REQUIRE_TRUE( input.Compute() );
        ASSERT_TRUE( ( 0 != ( i & 2 ) ? 868U : 768U ) == input.Score( 2 ).m_network );
        ASSERT_TRUE( ( 0 != ( i & 1 ) ? 868U : 768U ) == input.Score( 3 ).m_network );
    }

    // nothing is incoming that is not direct for both
    connecting.m_isDirect = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 618 == input.Score( 2 ).m_network && 618 == input.Score( 3 ).m_network );
}

/*-------------------------------------------------------------------------*/

static void
TestLinkFiguresData( void )
{GUCEF_TRACE;

    DRN::CDRNLeaderLinkFigures link;
    ASSERT_FALSE( link.m_isOtherReachable );
    link.m_peerId = 3;
    link.m_channelType = "udp";
    link.m_isDirect = true;
    link.m_hasSample = true;
    link.m_rttUs = 20000;
    for ( UInt32 i=0; i<4; ++i )
    {
        link.m_isIncoming = 0 != ( i & 1 );
        link.m_isOtherReachable = 0 != ( i & 2 );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        link.Write( writer );
        buffer.SetDataSize( writer.GetOffset() );
        DRN::CDRNLeaderLinkFigures read;
        DRN::CDRNWireReader reader( buffer );
        REQUIRE_TRUE( read.Read( reader ) );
        ASSERT_TRUE( 0 == reader.GetRemaining() && read == link && !( read != link ) );
        DRN::CDRNLeaderLinkFigures copy( link );
        ASSERT_TRUE( copy == link );
        copy.m_isOtherReachable = !copy.m_isOtherReachable;
        ASSERT_TRUE( copy != link );
        copy = link;
        ASSERT_TRUE( copy == link );

        // cut off anywhere it is refused
        for ( UInt32 size=0; size<buffer.GetDataSize(); ++size )
        {
            DRN::CDRNLeaderLinkFigures cut;
            DRN::CDRNWireReader cutReader( buffer.GetConstBufferPtr(), size );
            ASSERT_FALSE( cut.Read( cutReader ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
TestMissingValues( void )
{GUCEF_TRACE;

    // an end that does not report the link, or did not measure it
    for ( UInt32 way=0; way<3; ++way )
    {
        CRankingInput input( 4 );
        SetUpThree( input );
        if ( 0 == way )
            input.Node( 3 ).m_links.erase( input.Node( 3 ).m_links.begin() );
        else
        if ( 1 == way )
            input.Node( 3 ).m_links[ 0 ].m_hasSample = false;
        else
        {
            input.Node( 3 ).m_links.erase( input.Node( 3 ).m_links.begin() );
            input.Node( 2 ).m_links.erase( input.Node( 2 ).m_links.begin() );
        }
        REQUIRE_TRUE( input.Compute() );
        ASSERT_TRUE( 704 / 6 == input.Score( 2 ).m_network );
        ASSERT_TRUE( 450 / 6 == input.Score( 3 ).m_network );
        ASSERT_TRUE( 475 == input.Score( 4 ).m_network );
    }

    // figures of the machine
    CRankingInput input( 3 );
    input.AddMachine( 2, 32768, 16, 4000, 6000 );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 1000 == input.Score( 2 ).m_node );
    input.figures[ 0 ].m_ramMiB = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 750 == input.Score( 2 ).m_node );
    input.figures[ 0 ].m_cores = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 500 == input.Score( 2 ).m_node );
    input.figures[ 0 ].m_slowMHz = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 300 == input.Score( 2 ).m_node );

    // a node without figures is no candidate and no part of the network of the others
    CRankingInput three( 4 );
    SetUpThree( three );
    three.figures.erase( three.figures.begin() + 2 );
    REQUIRE_TRUE( three.Compute() );
    ASSERT_TRUE( three.IsOrder( 3, 2 ) && 865 == three.Score( 3 ).m_network && 765 == three.Score( 2 ).m_network );

    // nobody
    CRankingInput nobody( 3 );
    ASSERT_FALSE( nobody.Compute() );
    ASSERT_TRUE( nobody.ranking.empty() );
}

/*-------------------------------------------------------------------------*/

static void
TestWhoIsRanked( void )
{GUCEF_TRACE;

    CRankingInput input( 4 );
    SetUpThree( input );
    REQUIRE_TRUE( input.Compute() );
    DRN::CDRNLeaderScore third = input.Score( 3 );

    // who is not eligible is not ranked, but its links count for the others
    input.Node( 2 ).m_isEligible = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.IsOrder( 3, 4 ) && third.m_score == input.Score( 3 ).m_score );
    input.Node( 2 ).m_isEligible = true;
    input.roster.FindMember( 2 )->m_isEligible = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.IsOrder( 3, 4 ) && third.m_score == input.Score( 3 ).m_score );
    input.roster.FindMember( 2 )->m_isEligible = true;

    // who is not in the roster does not exist, neither do its links
    input.AddMachine( 9, 65536, 64, 6000, 6000 );
    input.Link( 9, 3, true, 9, 1000 );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.IsOrder( 2, 3, 4 ) && third.m_score == input.Score( 3 ).m_score );

    // of two entries for a member none counts, in whatever order they are
    input.AddMachine( 4, 1, 1, 1, 1 );
    for ( UInt32 i=0; i<20; ++i )
    {
        CSimulatedRandom random;
        random.Seed( i );
        Shuffle( random, input.figures );
        REQUIRE_TRUE( input.Compute() );
        ASSERT_TRUE( input.IsOrder( 3, 2 ) );
    }

    // everybody not eligible
    for ( UInt32 i=0; i<input.figures.size(); ++i )
        input.figures[ i ].m_isEligible = false;
    ASSERT_FALSE( input.Compute() );
    ASSERT_TRUE( input.ranking.empty() );

    // of two reports of one link the first counts, a link with itself never
    CRankingInput twice( 4 );
    SetUpThree( twice );
    twice.Report( 3, 2, "udp", true, true, 0 );
    twice.Report( 3, 3, "udp", true, true, 0 );
    REQUIRE_TRUE( twice.Compute() );
    ASSERT_TRUE( third.m_score == twice.Score( 3 ).m_score );
}

/*-------------------------------------------------------------------------*/

static void
TestFalseFigures( void )
{GUCEF_TRACE;

    // praising the own links changes nothing for the one that does it, as long as the other ends tell the truth
    CRankingInput input( 4 );
    SetUpThree( input );
    REQUIRE_TRUE( input.Compute() );
    DRN::CDRNLeaderScore before = input.Score( 4 );
    DRN::CDRNLeaderFigures& liar = input.Node( 4 );
    for ( UInt32 i=0; i<liar.m_links.size(); ++i )
    {
        liar.m_links[ i ].m_channelType = "udp";
        liar.m_links[ i ].m_isDirect = true;
        liar.m_links[ i ].m_isIncoming = true;
        liar.m_links[ i ].m_rttUs = 0;
        liar.m_links[ i ].m_varianceUs = 0;
        liar.m_links[ i ].m_lossPermille = 0;
    }
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.Score( 4 ).m_network <= before.m_network + 5 );    // the measurements of the two ends differ a little
    ASSERT_TRUE( input.IsOrder( 2, 3, 4 ) );

    // a false machine never makes up for a step of the network
    liar.m_ramMiB = GUCEF_UINT32MAX;
    liar.m_cores = GUCEF_UINT32MAX;
    liar.m_slowMHz = GUCEF_UINT32MAX;
    liar.m_fastMHz = GUCEF_UINT32MAX;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 1000 == input.Score( 4 ).m_node && input.IsOrder( 2, 3, 4 ) );

    // a bad report about a link lowers both ends
    CRankingInput slander( 4 );
    SetUpThree( slander );
    slander.Node( 3 ).m_links[ 0 ].m_lossPermille = 1000;
    REQUIRE_TRUE( slander.Compute() );
    ASSERT_TRUE( slander.Score( 2 ).m_network < 714 && slander.Score( 3 ).m_network < 519 );
    ASSERT_TRUE( 475 == slander.Score( 4 ).m_network );
}

/*-------------------------------------------------------------------------*/

static void
TestRelayOnly( void )
{GUCEF_TRACE;

    CRankingInput input( 4 );
    input.AddNode( 2, 649 );
    input.AddNode( 3, 630 );
    input.AddNode( 4, 979 );
    input.Link( 2, 3, true, 2, 20000, 1000 );
    input.Link( 2, 4, false, 0, 29000, 1000 );
    input.Link( 3, 4, false, 0, 29000, 1000 );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 12991 == input.Score( 4 ).m_score && input.IsOrder( 4, 2, 3 ) );

    input.roster.FindMember( 4 )->m_isRelayOnly = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 12661 == input.Score( 2 ).m_score && 647 == input.Score( 2 ).m_network );
    ASSERT_TRUE( 12642 == input.Score( 3 ).m_score );
    ASSERT_TRUE( 10989 == input.Score( 4 ).m_score && 500 == input.Score( 4 ).m_network );
    ASSERT_TRUE( input.Score( 4 ).m_isRelayOnly && 100 == input.Score( 4 ).m_relayOnlyDeduction );
    ASSERT_TRUE( input.IsOrder( 2, 3, 4 ) );

    // member 2 reached member 3 as well, so that their link is incoming for both
    ASSERT_TRUE( 630 == input.Score( 3 ).m_network );
    input.Node( 2 ).m_links[ 0 ].m_isOtherReachable = true;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 12661 == input.Score( 2 ).m_score && 647 == input.Score( 2 ).m_network );
    ASSERT_TRUE( 12642 == input.Score( 3 ).m_score && 647 == input.Score( 3 ).m_network );
    ASSERT_TRUE( 10989 == input.Score( 4 ).m_score && 500 == input.Score( 4 ).m_network );
    ASSERT_TRUE( input.IsOrder( 2, 3, 4 ) );

    // lower, not excluded
    input.Node( 2 ).m_isEligible = false;
    input.Node( 3 ).m_isEligible = false;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( input.IsOrder( 4 ) );

    // no deduction, and one that is larger than what there is
    input.roster.m_ranking.m_relayOnlyDeduction = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 12991 == input.Score( 4 ).m_score && 0 == input.Score( 4 ).m_relayOnlyDeduction && input.Score( 4 ).m_isRelayOnly );
    input.roster.m_ranking.m_relayOnlyDeduction = 1000;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 979 == input.Score( 4 ).m_score && 0 == input.Score( 4 ).m_network && 600 == input.Score( 4 ).m_relayOnlyDeduction );
}

/*-------------------------------------------------------------------------*/

static void
TestApplicationFigures( void )
{GUCEF_TRACE;

    CRankingInput input( 3 );
    input.AddMachine( 2, 32768, 16, 4000, 6000 );
    input.AddMachine( 3, 0, 0, 0, 0 );
    input.Link( 2, 3, true, 0, 0 );
    input.Node( 3 ).m_added[ "load" ] = 1000;
    input.Node( 3 ).m_added[ "other" ] = 1000;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 1000 == input.Score( 2 ).m_node && 0 == input.Score( 3 ).m_node );

    // a name without a weight does not count, a figure that was not sent is 0
    input.roster.m_ranking.m_figureWeights[ "load" ] = 60;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 400 == input.Score( 2 ).m_node && 600 == input.Score( 3 ).m_node && input.IsOrder( 3, 2 ) );
    input.roster.m_ranking.m_figureWeights[ "none" ] = 40;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 0 == input.Score( 2 ).m_node && 600 == input.Score( 3 ).m_node );

    // more than there can be counts as the most there can be
    input.Node( 3 ).m_added[ "load" ] = GUCEF_UINT32MAX;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 600 == input.Score( 3 ).m_node );

    // with the largest step the machine and the figures decide alone, with the smallest one the network
    CRankingInput steps( 3 );
    steps.AddNode( 2, 0 );
    steps.AddNode( 3, 1 );
    steps.Link( 2, 3, true, 2, 1000 );
    REQUIRE_TRUE( steps.Compute() );
    ASSERT_TRUE( steps.IsOrder( 2, 3 ) );
    steps.roster.m_ranking.m_networkStep = 1001;
    REQUIRE_TRUE( steps.Compute() );
    ASSERT_TRUE( steps.IsOrder( 3, 2 ) );
    steps.Node( 2 ).m_added[ "points" ] = 1;
    REQUIRE_TRUE( steps.Compute() );
    ASSERT_TRUE( steps.IsOrder( 2, 3 ) );
    steps.Node( 3 ).m_added[ "points" ] = 1000;
    steps.roster.m_ranking.m_networkStep = 1;
    REQUIRE_TRUE( steps.Compute() );
    ASSERT_TRUE( steps.IsOrder( 2, 3 ) );
}

/*-------------------------------------------------------------------------*/

static void
TestSettings( void )
{GUCEF_TRACE;

    // other weights
    CRankingInput input( 4 );
    SetUpThree( input );
    input.roster.m_ranking.m_worstLinkWeight = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( ( 765 + 704 ) / 2 == input.Score( 2 ).m_network && ( 865 + 450 ) / 2 == input.Score( 3 ).m_network );
    input.roster.m_ranking.m_worstLinkWeight = 1000;
    input.roster.m_ranking.m_averageLinkWeight = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 704 == input.Score( 2 ).m_network && 450 == input.Score( 3 ).m_network );
    input.roster.m_ranking.m_qualityWeight = 0;
    input.roster.m_ranking.m_typeWeight = 100;
    input.roster.m_ranking.m_directWeight = 0;
    input.roster.m_ranking.m_incomingWeight = 0;
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 500 == input.Score( 2 ).m_network && 1000 == input.Score( 3 ).m_network && 500 == input.Score( 4 ).m_network );

    // the points of a type that is not named, with and without an entry for those
    input.Node( 2 ).m_links[ 1 ].m_channelType = "carrier";
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 300 == input.Score( 2 ).m_network && 300 == input.Score( 4 ).m_network );
    input.roster.m_ranking.m_channelTypePoints.erase( "*" );
    REQUIRE_TRUE( input.Compute() );
    ASSERT_TRUE( 0 == input.Score( 2 ).m_network );

    // numbers that do not go together rank nobody
    for ( UInt32 i=0; i<8; ++i )
    {
        CRankingInput bad( 4 );
        SetUpThree( bad );
        DRN::CDRNLeaderRankingSettings& settings = bad.roster.m_ranking;
        switch ( i )
        {
            case 0: settings.m_networkStep = 0; break;
            case 1: settings.m_ramLimitMiB = 0; break;
            case 2: settings.m_coresLimit = 0; break;
            case 3: settings.m_slowClockLimitMHz = 0; break;
            case 4: settings.m_fastClockLimitMHz = 0; break;
            case 5: settings.m_worstLinkWeight = 0; settings.m_averageLinkWeight = 0; break;
            case 6: settings.m_qualityWeight = 61; break;
            default: settings.m_figureWeights[ "a" ] = 101; break;
        }
        ASSERT_FALSE( bad.Compute() );
        ASSERT_TRUE( bad.ranking.empty() );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestLargestValues( void )
{GUCEF_TRACE;

    static const UInt32 NodeCount = 64;
    CRankingInput input( NodeCount );
    for ( UInt32 i=1; i<=NodeCount; ++i )
    {
        input.AddMachine( i, GUCEF_UINT32MAX, GUCEF_UINT32MAX, GUCEF_UINT32MAX, GUCEF_UINT32MAX );
        input.Node( i ).m_added[ "a" ] = GUCEF_UINT32MAX;
    }
    for ( UInt32 i=1; i<=NodeCount; ++i )
    {
        for ( UInt32 n=i+1; n<=NodeCount; ++n )
            input.Link( i, n, true, 0, GUCEF_UINT32MAX, GUCEF_UINT32MAX, GUCEF_UINT32MAX );
    }
    input.roster.m_ranking.m_worstLinkWeight = 1000;
    input.roster.m_ranking.m_averageLinkWeight = 1000;
    input.roster.m_ranking.m_figureWeights[ "a" ] = 50;
    input.roster.m_ranking.m_ramLimitMiB = 0x7FFFFFFF;
    input.roster.m_ranking.m_coresLimit = 65536;
    input.roster.m_ranking.m_slowClockLimitMHz = 1000000;
    input.roster.m_ranking.m_fastClockLimitMHz = 1000000;
    input.roster.m_ranking.m_networkStep = 1;
    REQUIRE_TRUE( input.Compute() );
    REQUIRE_TRUE( NodeCount == input.ranking.size() );
    for ( UInt32 i=0; i<NodeCount; ++i )
    {
        // the largest cost is 10000, which leaves 9 of 1000 for the quality
        ASSERT_TRUE( i + 1 == input.ranking[ i ].m_peerId );
        ASSERT_TRUE( 305 == input.ranking[ i ].m_network && 1000 == input.ranking[ i ].m_node && 305 * 1001 + 1000 == input.ranking[ i ].m_score );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestSameOnEveryNode( void )
{GUCEF_TRACE;

    static const char* types[] = { "udp", "tcp", "websocket", "eos-p2p", "mem", "lossy-udp" };
    CSimulatedRandom random;
    random.Seed( 4711 );
    CSimulatedRandom reachable;
    reachable.Seed( 4712 );
    UInt32 sum = 2166136261U;
    UInt32 reachableSum = 2166136261U;
    for ( UInt32 round=0; round<200; ++round )
    {
        UInt32 nodeCount = 1 + random.GetBelow( 0 == round % 20 ? 64 : 12 );
        CRankingInput input( nodeCount );
        for ( UInt32 i=1; i<=nodeCount; ++i )
        {
            // one draw per statement: the order of evaluation within one is up to the compiler
            input.AddMachine( i, 0, 0, 0, 0 );
            input.Node( i ).m_ramMiB = random.GetBelow( 70000 );
            input.Node( i ).m_cores = random.GetBelow( 40 );
            input.Node( i ).m_slowMHz = random.GetBelow( 5000 );
            input.Node( i ).m_fastMHz = random.GetBelow( 7000 );
            input.Node( i ).m_isEligible = 0 != random.GetBelow( 8 );
            input.Node( i ).m_added[ "a" ] = random.GetBelow( 1001 );
            input.roster.m_members[ i-1 ].m_isRelayOnly = 0 == random.GetBelow( 6 );
        }
        input.roster.m_ranking.m_figureWeights[ "a" ] = random.GetBelow( 101 );
        input.roster.m_ranking.m_networkStep = 1 + random.GetBelow( 200 );
        for ( UInt32 i=1; i<=nodeCount; ++i )
        {
            for ( UInt32 n=1; n<=nodeCount; ++n )
            {
                if ( n == i || 0 == random.GetBelow( 30 ) )
                    continue;
                DRN::CDRNLeaderLinkFigures& link = input.Report( i, n, types[ random.GetBelow( 6 ) ], false, false, 0 );
                link.m_isDirect = 0 != random.GetBelow( 4 );
                link.m_isIncoming = 0 == random.GetBelow( 2 );
                link.m_rttUs = random.GetBelow( 200000 );
                link.m_varianceUs = random.GetBelow( 20000 );
                link.m_lossPermille = random.GetBelow( 60 );
                link.m_hasSample = 0 != random.GetBelow( 30 );
            }
        }
        input.Compute();
        for ( UInt32 i=0; i<input.ranking.size(); ++i )
        {
            AddToSum( sum, input.ranking[ i ].m_peerId );
            AddToSum( sum, input.ranking[ i ].m_score );
            AddToSum( sum, input.ranking[ i ].m_network );
            ASSERT_TRUE( 0 == i || input.ranking[ i-1 ].m_score >= input.ranking[ i ].m_score );
        }

        // the order in which the figures came makes no difference
        DRN::TDRNLeaderScoreVector first( input.ranking );
        for ( UInt32 n=0; n<5; ++n )
        {
            Shuffle( random, input.figures );
            input.Compute();
            REQUIRE_TRUE( first.size() == input.ranking.size() );
            for ( UInt32 i=0; i<first.size(); ++i )
                ASSERT_TRUE( first[ i ].m_peerId == input.ranking[ i ].m_peerId && first[ i ].m_score == input.ranking[ i ].m_score );
        }

        // the same with ends that were reached in the other direction, which lowers nobody
        for ( UInt32 i=0; i<input.figures.size(); ++i )
        {
            for ( UInt32 n=0; n<input.figures[ i ].m_links.size(); ++n )
                input.figures[ i ].m_links[ n ].m_isOtherReachable = 0 == reachable.GetBelow( 2 );
        }
        input.Compute();
        REQUIRE_TRUE( first.size() == input.ranking.size() );
        for ( UInt32 i=0; i<first.size(); ++i )
            ASSERT_TRUE( input.Score( first[ i ].m_peerId ).m_network >= first[ i ].m_network );
        first = input.ranking;
        for ( UInt32 i=0; i<first.size(); ++i )
        {
            AddToSum( reachableSum, first[ i ].m_peerId );
            AddToSum( reachableSum, first[ i ].m_score );
        }
        Shuffle( reachable, input.figures );
        input.Compute();
        REQUIRE_TRUE( first.size() == input.ranking.size() );
        for ( UInt32 i=0; i<first.size(); ++i )
            ASSERT_TRUE( first[ i ].m_peerId == input.ranking[ i ].m_peerId && first[ i ].m_score == input.ranking[ i ].m_score );
    }

    // what every compiler and platform has to make of it
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The sum over all scores is " << sum );
    ASSERT_TRUE( 2649516626U == sum );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The sum over all scores with ends reached both ways is " << reachableSum );
    ASSERT_TRUE( 904320219U == reachableSum );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderRankingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderRanking" );

    GUCEF_TESTFW_TESTCASE( "Leader ranking: The formula over links and machines" )
    try
    {
        TestFormula();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: All links of a node count, not only the best one" )
    try
    {
        TestAllLinksCount();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: A link counts as incoming when both ends say so" )
    try
    {
        TestIncoming();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: A link counts as incoming for both when the accepting end reached the other one" )
    try
    {
        TestReachableBothWays();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: The figures of a link are written, read and compared" )
    try
    {
        TestLinkFiguresData();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: Values that are missing" )
    try
    {
        TestMissingValues();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: Who is ranked" )
    try
    {
        TestWhoIsRanked();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: How far false figures get" )
    try
    {
        TestFalseFigures();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: Relay-only members" )
    try
    {
        TestRelayOnly();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: Figures of the application and the step of the network" )
    try
    {
        TestApplicationFigures();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: Other numbers for the formula, and those that are refused" )
    try
    {
        TestSettings();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: The largest values" )
    try
    {
        TestLargestValues();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader ranking: The same ranking on every node, whatever the order of the figures" )
    try
    {
        TestSameOnEveryNode();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
