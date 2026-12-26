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

#include "TestDRNLeaderData.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

/*-------------------------------------------------------------------------*/

#define ERRORHERE        GUCEF_TESTFW_ERRORHERE
/*-------------------------------------------------------------------------*/
/** Fills the bytes of a digest, salt or hash */
static void
Fill( UInt8* bytes, UInt32 size, UInt8 first )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<size; ++i )
        bytes[ i ] = (UInt8) ( first + i );
}
/*-------------------------------------------------------------------------*/
template < class T >
static CORE::CDynamicBuffer
Encode( const T& data )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    data.Write( writer );
    buffer.SetDataSize( writer.GetOffset() );
    return buffer;
}
/*-------------------------------------------------------------------------*/
/** What is read is what was written, no more and no less, and data that is cut off anywhere is refused */
template < class T >
static bool
IsRoundTripGood( const T& data )
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoded = Encode( data );
    T copy;
    DRN::CDRNWireReader reader( encoded );
    if ( !copy.Read( reader ) || 0 != reader.GetRemaining() || !( Encode( copy ) == encoded ) )
        return false;
    for ( UInt32 size=0; size<encoded.GetDataSize(); ++size )
    {
        // in a buffer of exactly that size, so that reading past it is found by the tools for that
        CORE::CDynamicBuffer part;
        part.CopyFrom( 0, size, encoded.GetConstBufferPtr() );
        T cut;
        DRN::CDRNWireReader cutReader( part.GetConstBufferPtr(), size );
        if ( cut.Read( cutReader ) )
            return false;
    }
    return true;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderFigures
MakeFigures( UInt32 peerId )
{GUCEF_TRACE;

    DRN::CDRNLeaderFigures figures;
    figures.peerId = peerId;
    figures.isEligible = true;
    figures.ramMiB = 32768;
    figures.cores = 16;
    figures.slowMHz = 3200;
    figures.fastMHz = 5100;
    figures.added[ "load" ] = 250;
    figures.added[ "build" ] = 1000;
    DRN::CDRNLeaderLinkFigures link;
    link.peerId = peerId + 1;
    link.channelType = "udp";
    link.isDirect = true;
    link.isIncoming = true;
    link.hasSample = true;
    link.rttUs = 23456;
    link.varianceUs = 789;
    link.lossPermille = 12;
    figures.links.push_back( link );
    link.peerId = peerId + 2;
    link.channelType = "relay";
    link.isDirect = false;
    figures.links.push_back( link );
    return figures;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderView
MakeView( UInt32 peerId )
{GUCEF_TRACE;

    DRN::CDRNLeaderView view;
    view.term = 3;
    view.rosterVersion = 400;
    view.peerId = peerId;
    view.heard.push_back( peerId + 1 );
    view.heard.push_back( peerId + 2 );
    view.figures = MakeFigures( peerId );
    Fill( view.commitment, sizeof( view.commitment ), (UInt8) peerId );
    return view;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderBallot
MakeBallot( UInt32 peerId )
{GUCEF_TRACE;

    DRN::CDRNLeaderBallot ballot;
    ballot.term = 3;
    ballot.rosterVersion = 400;
    ballot.peerId = peerId;
    ballot.ranking.push_back( 3 );
    ballot.ranking.push_back( 2 );
    ballot.views.push_back( MakeView( 2 ).GetReference() );
    ballot.views.push_back( MakeView( 3 ).GetReference() );
    return ballot;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderNumber
MakeNumber( UInt32 peerId )
{GUCEF_TRACE;

    DRN::CDRNLeaderNumber number;
    number.term = 3;
    number.rosterVersion = 400;
    number.peerId = peerId;
    number.number = 4000000000u + peerId;
    Fill( number.salt, sizeof( number.salt ), 7 );
    number.held.push_back( 2 );
    number.held.push_back( 3 );
    return number;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderAggregate
MakeAggregate( void )
{GUCEF_TRACE;

    DRN::CDRNLeaderAggregate aggregate;
    aggregate.term = 3;
    aggregate.rosterVersion = 400;
    aggregate.peerId = 2;
    for ( UInt32 peerId=2; peerId<4; ++peerId )
    {
        aggregate.views.push_back( MakeView( peerId ) );
        DRN::CDRNLeaderParticipant participant;
        participant.ballot = MakeBallot( peerId );
        participant.number = MakeNumber( peerId );
        aggregate.participants.push_back( participant );
    }
    aggregate.result.winnerPeerId = 3;
    DRN::CDRNRunoffCount count;
    count.candidates.push_back( 2 );
    count.candidates.push_back( 3 );
    count.votes.push_back( 0 );
    count.votes.push_back( 2 );
    aggregate.result.counts.push_back( count );
    return aggregate;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderCheck
MakeCheck( void )
{GUCEF_TRACE;

    DRN::CDRNLeaderCheck check;
    check.term = 3;
    check.rosterVersion = 400;
    check.peerId = 2;
    MakeAggregate().GetDigest( check.digest );
    check.code = DRN::DRN_LEADERCHECK_LEFT_OUT;
    check.concernsPeerId = 4;
    return check;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNDroppedMemberInfo
MakeDropped( void )
{GUCEF_TRACE;

    DRN::CDRNDroppedMemberInfo dropped;
    dropped.peerId = 5;
    dropped.nodeId = "node-5";
    dropped.userId = "user five";
    dropped.term = 2;
    dropped.reason = DRN::CDRNDroppedMemberInfo::REASON_ALONE;
    Fill( dropped.ticketHash, sizeof( dropped.ticketHash ), 90 );
    return dropped;
}
/*-------------------------------------------------------------------------*/
static DRN::CDRNLeaderRoster
MakeRoster( UInt32 memberCount )
{GUCEF_TRACE;

    DRN::CDRNLeaderRoster roster;
    roster.version = 400;
    roster.term = 3;
    roster.leaderPeerId = 1;
    roster.nextPeerId = memberCount + 1;
    roster.maxMembers = 16;
    roster.progress = 123456789012ull;
    roster.userNames.push_back( "drn.lockstep" );
    roster.userNames.push_back( "drn.replicator" );
    DRN::CDRNLeaderElectionSettings settings;
    settings.undecidedChoice = "end";
    settings.twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    roster.SetSettings( settings );
    for ( UInt32 i=1; i<=memberCount; ++i )
    {
        DRN::CDRNLeaderRosterMember member;
        member.peerId = i;
        member.nodeId = "node-" + CORE::UInt32ToString( i );
        member.isEligible = 2 != i;
        member.hasVote = 3 != i;
        member.isMissing = 4 == i;
        roster.members.push_back( member );
    }
    roster.dropped.push_back( MakeDropped() );
    return roster;
}
/*-------------------------------------------------------------------------*/
static DRN::TDRNLeadershipBlockVector
MakeBlocks( void )
{GUCEF_TRACE;

    DRN::TDRNLeadershipBlockVector blocks( 2 );
    blocks[ 0 ].userName = "drn.replicator";
    blocks[ 0 ].block = "some state";
    blocks[ 1 ].userName = "test.empty";
    return blocks;
}
/*-------------------------------------------------------------------------*/
static void
TestNumbers( void )
{GUCEF_TRACE;

    ASSERT_TRUE( 6 == DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION && DRN::DRN_PROTOCOL_VERSION_MINOR >= 6 );
    ASSERT_TRUE( 9 == DRN::DRN_LINK_PROBE && 12 == DRN::DRN_LINK_RELAY_ROUTE );
    ASSERT_TRUE( 8 == DRN::DRN_SESSION_ROSTER && 21 == DRN::DRN_SESSION_FORWARDED && 25 == DRN::DRN_SESSION_FIGURES );
    ASSERT_TRUE( 0x04 == DRN::DRN_JOIN_FLAG_LEADER_ELECTION && 0x10 == DRN::DRN_JOIN_FLAG_RELAY_ONLY );
    ASSERT_TRUE( 0x20 == DRN::DRN_JOIN_FLAG_NOT_ELIGIBLE && 0x40 == DRN::DRN_JOIN_FLAG_NO_VOTE );

    // no two flags of JOIN share a bit
    const UInt32 flags[] = { DRN::DRN_JOIN_FLAG_MESH, DRN::DRN_JOIN_FLAG_LOCKSTEP, DRN::DRN_JOIN_FLAG_LEADER_ELECTION, DRN::DRN_JOIN_FLAG_MESH_PROOF,
                             DRN::DRN_JOIN_FLAG_RELAY_ONLY, DRN::DRN_JOIN_FLAG_NOT_ELIGIBLE, DRN::DRN_JOIN_FLAG_NO_VOTE };
    UInt32 used = 0;
    for ( UInt32 i=0; i<sizeof( flags ) / sizeof( flags[ 0 ] ); ++i )
    {
        ASSERT_TRUE( 0 == ( used & flags[ i ] ) );
        used |= flags[ i ];
    }

    for ( UInt32 opcode=0; opcode<40; ++opcode )
    {
        ASSERT_TRUE( DRN::CDRNLeadershipProtocol::IsLeadershipOpcode( opcode ) == ( opcode >= 8 && opcode <= 25 ) );
        ASSERT_TRUE( !DRN::CDRNLeadershipProtocol::IsForwardable( opcode ) || DRN::CDRNLeadershipProtocol::IsLeadershipOpcode( opcode ) );
    }
    ASSERT_FALSE( DRN::CDRNLeadershipProtocol::IsForwardable( DRN::DRN_SESSION_FORWARDED ) );
}
/*-------------------------------------------------------------------------*/
static void
TestRoundTrips( void )
{GUCEF_TRACE;

    ASSERT_TRUE( IsRoundTripGood( MakeRoster( 5 ) ) );
    ASSERT_TRUE( IsRoundTripGood( MakeFigures( 2 ) ) );
    ASSERT_TRUE( IsRoundTripGood( MakeView( 2 ) ) );
    ASSERT_TRUE( IsRoundTripGood( MakeBallot( 2 ) ) );
    ASSERT_TRUE( IsRoundTripGood( MakeNumber( 2 ) ) );
    ASSERT_TRUE( IsRoundTripGood( MakeAggregate() ) );
    ASSERT_TRUE( IsRoundTripGood( MakeCheck() ) );
    ASSERT_TRUE( IsRoundTripGood( MakeDropped() ) );

    DRN::CDRNLeaderSuspicion suspicion;
    suspicion.term = 3;
    suspicion.peerId = 2;
    suspicion.leaderPeerId = 1;
    suspicion.state = DRN::CDRNLeaderSuspicion::STATE_WITHDRAWN;
    suspicion.reason = "it stands still";
    suspicion.silenceMs = 4000;
    ASSERT_TRUE( IsRoundTripGood( suspicion ) );

    DRN::CDRNLeaderFetch fetch;
    fetch.term = 3;
    fetch.peerId = 2;
    fetch.what = DRN::CDRNLeaderFetch::FETCH_AGGREGATE;
    fetch.ofPeerId = 4;
    ASSERT_TRUE( IsRoundTripGood( fetch ) );

    DRN::CDRNLeaderTakeOver takeOver;
    takeOver.term = 3;
    takeOver.peerId = 3;
    takeOver.sessionTime = 9876543210ull;
    takeOver.checks.push_back( MakeCheck() );
    ASSERT_TRUE( IsRoundTripGood( takeOver ) );

    DRN::CDRNLeaderTakeOverAck answer;
    answer.term = 3;
    answer.peerId = 2;
    answer.isAccepted = true;
    answer.highestTerm = 3;
    answer.blocks = MakeBlocks();
    ASSERT_TRUE( IsRoundTripGood( answer ) );

    DRN::CDRNMemberContact contact;
    contact.peerId = 4;
    contact.endpoints = "udp://127.0.0.1:30001";
    contact.passesOn = true;
    ASSERT_TRUE( IsRoundTripGood( contact ) );

    DRN::CDRNMemberVoteInfo question;
    question.voteId = 8;
    question.missing.resize( 1 );
    question.missing[ 0 ].peerId = 4;
    question.choices = DRN::CDRNLeaderElectionSettings().missingChoices;
    question.votesNeeded = 3;
    question.votesPossible = 4;
    ASSERT_TRUE( IsRoundTripGood( question ) );

    DRN::CDRNMemberVoteResult result;
    result.voteId = 8;
    result.isDecided = true;
    result.choice = question.choices[ 0 ];
    result.votes.resize( 2 );
    result.votes[ 1 ].peerId = 3;
    result.votes[ 1 ].choice = 1;
    result.votesNeeded = 3;
    ASSERT_TRUE( IsRoundTripGood( result ) );
    ASSERT_TRUE( IsRoundTripGood( result.votes[ 1 ] ) );

    DRN::CDRNRelayPathInfo path;
    path.relayKey = "00ff";
    path.relayEndpoint = "udp://127.0.0.1:30002";
    path.realm = "realm";
    path.ownPeerId = 3;
    path.pingUs = 15000;
    path.isUsable = true;
    ASSERT_TRUE( IsRoundTripGood( path ) );
}
/*-------------------------------------------------------------------------*/
static void
TestLimitsOfData( void )
{GUCEF_TRACE;

    // a name of exactly the limit passes, one more does not
    CORE::CString longName;
    for ( UInt32 i=0; i<DRN::DRN_MAX_LEADERSHIP_NAME; ++i )
        longName += "a";
    DRN::CDRNLeadershipBlock block;
    block.userName = longName;
    ASSERT_TRUE( IsRoundTripGood( block ) );
    block.userName = longName + "a";
    ASSERT_FALSE( IsRoundTripGood( block ) );

    DRN::CDRNMemberVoteInfo question;
    question.choices.resize( DRN::DRN_MAX_VOTE_CHOICES );
    ASSERT_TRUE( IsRoundTripGood( question ) );
    question.choices.resize( DRN::DRN_MAX_VOTE_CHOICES + 1 );
    ASSERT_FALSE( IsRoundTripGood( question ) );

    // a count that is larger than what follows allocates nothing
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( 1000 );
    DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
    DRN::TDRNPeerIdVector numbers;
    ASSERT_FALSE( DRN::CDRNLeadershipProtocol::ReadNumbers( reader, numbers, DRN::DRN_MAX_ROSTER_MEMBERS ) );
    ASSERT_TRUE( numbers.empty() );
}
/*-------------------------------------------------------------------------*/
static void
TestDigests( void )
{GUCEF_TRACE;

    DRN::CDRNLeaderView view = MakeView( 2 );
    ASSERT_TRUE( view.IsNamedBy( view.GetReference() ) );
    ASSERT_FALSE( view.IsNamedBy( MakeView( 3 ).GetReference() ) );
    DRN::CDRNLeaderViewReference reference = view.GetReference();
    ++view.figures.cores;
    ASSERT_FALSE( view.IsNamedBy( reference ) );

    DRN::CDRNLeaderAggregate aggregate = MakeAggregate();
    ASSERT_TRUE( 8000000005ull == aggregate.GetSumOfNumbers() );
    UInt8 first[ DRN::DRN_LEADER_DIGEST_SIZE ];
    UInt8 second[ DRN::DRN_LEADER_DIGEST_SIZE ];
    aggregate.GetDigest( first );
    MakeAggregate().GetDigest( second );
    ASSERT_TRUE( 0 == memcmp( first, second, sizeof( first ) ) );
    ++aggregate.participants[ 1 ].number.number;
    aggregate.GetDigest( second );
    ASSERT_FALSE( 0 == memcmp( first, second, sizeof( first ) ) );

    // the commitment holds the session, the term, the member, the number and the salt
    UInt8 salt[ DRN::DRN_LEADER_SALT_SIZE ];
    Fill( salt, sizeof( salt ), 1 );
    DRN::CDRNLeaderView::MakeCommitment( "session", 3, 2, 77, salt, first );
    for ( UInt32 i=0; i<5; ++i )
    {
        salt[ 0 ] = 4 == i ? 2 : 1;
        DRN::CDRNLeaderView::MakeCommitment( 0 == i ? "other" : "session", 1 == i ? 4 : 3, 2 == i ? 3 : 2, 3 == i ? 78 : 77, salt, second );
        ASSERT_FALSE( 0 == memcmp( first, second, sizeof( first ) ) );
    }
}
/*-------------------------------------------------------------------------*/
static void
TestQuorum( void )
{GUCEF_TRACE;

    for ( UInt32 count=1; count<=9; ++count )
    {
        DRN::CDRNLeaderRoster roster = MakeRoster( count );
        ASSERT_FALSE( roster.IsWitnessCounted() );
        ASSERT_TRUE( count / 2 + 1 == roster.GetQuorum() );
        ASSERT_TRUE( ( count + 1 ) / 2 == roster.GetLeaderMinimum() );
        // two leaders cannot both be elected
        ASSERT_TRUE( 2 * roster.GetQuorum() > count );
        roster.hasWitness = true;
        ASSERT_TRUE( ( 0 == count % 2 ) == roster.IsWitnessCounted() );
        UInt32 votes = count + ( roster.IsWitnessCounted() ? 1 : 0 );
        ASSERT_TRUE( votes / 2 + 1 == roster.GetQuorum() );
        UInt32 voters = count >= 3 ? count - 1 : count;
        ASSERT_TRUE( voters == roster.GetVoterCount() );
        ASSERT_TRUE( voters / 2 + 1 == roster.GetVoterMajority() );
    }
}
/*-------------------------------------------------------------------------*/
static void
TestSettings( void )
{GUCEF_TRACE;

    DRN::CDRNSessionSettings settings;
    CORE::CString whyNot;
    ASSERT_FALSE( settings.leaderElection.enabled || settings.relayOnly );
    ASSERT_TRUE( settings.allowRelayOnlyMembers );
    ASSERT_TRUE( settings.leaderElection.IsValid( &whyNot ) );
    ASSERT_TRUE( whyNot.IsNULLOrEmpty() );

    settings.sessionName = "settings";
    settings.relayOnly = true;
    settings.allowRelayOnlyMembers = false;
    DRN::CDRNLeaderElectionSettings& election = settings.leaderElection;
    election.enabled = true;
    election.eligible = false;
    election.suspectAfterMs += 7;
    election.maxRounds += 1;
    election.rebalance = !election.rebalance;
    election.allowSharedSecretTokens = !election.allowSharedSecretTokens;
    election.twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    election.missingChoices.clear();
    election.missingChoices.push_back( DRN::CDRNMemberVoteChoice( "go on", DRN::CDRNMemberVoteChoice::EFFECT_DROP_MISSING ) );
    election.missingChoices.push_back( DRN::CDRNMemberVoteChoice( "stop", DRN::CDRNMemberVoteChoice::EFFECT_END_SESSION ) );
    election.undecidedChoice = "stop";
    election.ranking.figureWeights[ "load" ] = 30;
    ASSERT_TRUE( election.IsValid( &whyNot ) );

    CORE::CDataNode node( "settings" );
    ASSERT_TRUE( settings.SaveConfig( node ) );
    DRN::CDRNSessionSettings loaded;
    ASSERT_TRUE( loaded.LoadConfig( node ) );
    CORE::CDataNode again( "settings" );
    ASSERT_TRUE( loaded.SaveConfig( again ) );
    ASSERT_TRUE( node == again );
    ASSERT_TRUE( loaded.relayOnly && !loaded.allowRelayOnlyMembers && loaded.leaderElection.enabled && !loaded.leaderElection.eligible );
    ASSERT_TRUE( loaded.leaderElection.suspectAfterMs == election.suspectAfterMs && loaded.leaderElection.maxRounds == election.maxRounds );
    ASSERT_TRUE( loaded.leaderElection.rebalance == election.rebalance && loaded.leaderElection.allowSharedSecretTokens == election.allowSharedSecretTokens );
    ASSERT_TRUE( loaded.leaderElection.twoMembers == election.twoMembers && loaded.leaderElection.undecidedChoice == "stop" );
    REQUIRE_TRUE( 2 == loaded.leaderElection.missingChoices.size() );
    ASSERT_TRUE( loaded.leaderElection.missingChoices[ 0 ].name == "go on" );
    ASSERT_TRUE( DRN::CDRNMemberVoteChoice::EFFECT_DROP_MISSING == loaded.leaderElection.missingChoices[ 0 ].effect );
    ASSERT_TRUE( 1 == loaded.leaderElection.ranking.figureWeights.size() );

    // what does not go together is refused, with a reason
    DRN::CDRNLeaderElectionSettings bad;
    bad.undecidedChoice = "no such choice";
    ASSERT_FALSE( bad.IsValid( &whyNot ) );
    ASSERT_FALSE( whyNot.IsNULLOrEmpty() );
    bad = DRN::CDRNLeaderElectionSettings();
    bad.maxContributionBytes = DRN::DRN_MAX_CONTRIBUTION_BYTES + 1;
    ASSERT_FALSE( bad.IsValid( &whyNot ) );

    DRN::CDRNNodeSettings nodeSettings;
    nodeSettings.relayRoute.minGainMs += 3;
    nodeSettings.relayRoute.maxRelays = 5;
    CORE::CDataNode nodeNode( "node" );
    ASSERT_TRUE( nodeSettings.SaveConfig( nodeNode ) );
    DRN::CDRNNodeSettings loadedNode;
    ASSERT_TRUE( loadedNode.LoadConfig( nodeNode ) );
    ASSERT_TRUE( loadedNode.relayRoute.minGainMs == nodeSettings.relayRoute.minGainMs && 5 == loadedNode.relayRoute.maxRelays );
    ASSERT_TRUE( loadedNode.relayRoute.IsValid() );
    loadedNode.relayRoute.returnAfterMaxMs = loadedNode.relayRoute.returnAfterMs - 1;
    ASSERT_FALSE( loadedNode.relayRoute.IsValid( &whyNot ) );
}
/*-------------------------------------------------------------------------*/
static void
TestPolicyLimits( void )
{GUCEF_TRACE;

    DRN::CDRNSecurityPolicy policy;
    ASSERT_TRUE( 65536 == policy.limits.maxGridKeys && 1024 == policy.limits.maxRelayRealms );

    // the canonical encoding with default limits has no part for them: nodes of protocol 2.5 have the same hash
    CORE::CDynamicBuffer encoded;
    policy.GetCanonicalEncoding( encoded );
    policy.limits.maxGridKeys = 200000;
    CORE::CDynamicBuffer larger;
    policy.GetCanonicalEncoding( larger );
    REQUIRE_TRUE( larger.GetDataSize() > encoded.GetDataSize() );
    ASSERT_TRUE( 0 == memcmp( larger.GetConstBufferPtr(), encoded.GetConstBufferPtr(), encoded.GetDataSize() ) );

    // the size of what waits to be sent is of the node itself: the hash is without it
    DRN::CDRNSecurityPolicy backlog;
    ASSERT_TRUE( 64 * 1024 * 1024 == backlog.limits.maxSendBacklogBytes );
    backlog.limits.maxSendBacklogBytes = 5000000;
    CORE::CDynamicBuffer same;
    backlog.GetCanonicalEncoding( same );
    ASSERT_TRUE( same.GetDataSize() == encoded.GetDataSize() && 0 == memcmp( same.GetConstBufferPtr(), encoded.GetConstBufferPtr(), encoded.GetDataSize() ) );
    CORE::CDataNode backlogNode( "policy" );
    ASSERT_TRUE( backlog.SaveConfig( backlogNode ) );
    DRN::CDRNSecurityPolicy loadedBacklog;
    ASSERT_TRUE( loadedBacklog.LoadConfig( backlogNode ) );
    ASSERT_TRUE( 5000000 == loadedBacklog.limits.maxSendBacklogBytes );
    // without a limit is the weakest
    CORE::CString whyWeaker;
    loadedBacklog.limits.maxSendBacklogBytes = 0;
    ASSERT_TRUE( loadedBacklog.IsWeakerThan( backlog, whyWeaker ) );
    ASSERT_TRUE( whyWeaker.HasSubstr( "maxSendBacklogBytes", true ) >= 0 );
    ASSERT_FALSE( backlog.IsWeakerThan( loadedBacklog, whyWeaker ) );

    // the links of the node get it, 0 as well
    DRN::CDRNNode drnNode;
    DRN::CDRNNodeSettings settings;
    ASSERT_TRUE( 64 * 1024 * 1024 == drnNode.GetLinkSettings().maxSendBacklogBytes );
    settings.securityPolicy.limits.maxSendBacklogBytes = 5000000;
    REQUIRE_TRUE( drnNode.SetSettings( settings ) );
    ASSERT_TRUE( 5000000 == drnNode.GetLinkSettings().maxSendBacklogBytes );
    settings.securityPolicy.limits.maxSendBacklogBytes = 0;
    REQUIRE_TRUE( drnNode.SetSettings( settings ) );
    ASSERT_TRUE( 0 == drnNode.GetLinkSettings().maxSendBacklogBytes );

    // a higher limit is weaker
    DRN::CDRNSecurityPolicy minimum;
    CORE::CString why;
    ASSERT_TRUE( policy.IsWeakerThan( minimum, why ) );
    ASSERT_TRUE( why.HasSubstr( "maxGridKeys", true ) >= 0 );
    ASSERT_FALSE( minimum.IsWeakerThan( policy, why ) );

    CORE::CDataNode node( "policy" );
    policy.limits.maxRelayRealms = 12;
    ASSERT_TRUE( policy.SaveConfig( node ) );
    DRN::CDRNSecurityPolicy loaded;
    ASSERT_TRUE( loaded.LoadConfig( node ) );
    ASSERT_TRUE( 200000 == loaded.limits.maxGridKeys && 12 == loaded.limits.maxRelayRealms );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderData" );

    GUCEF_TESTFW_TESTCASE( "Leader data: The numbers of the protocol" )
    try
    {
        TestNumbers();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: Every message is read as it was written, and refused when it is cut off" )
    try
    {
        TestRoundTrips();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: Limits of names, lists and counts" )
    try
    {
        TestLimitsOfData();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: Digests and commitments" )
    try
    {
        TestDigests();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: Quorum, votes and witness of a roster" )
    try
    {
        TestQuorum();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: Settings are saved, loaded and checked" )
    try
    {
        TestSettings();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leader data: The limits of the security policy for grid keys and relay realms" )
    try
    {
        TestPolicyLimits();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
