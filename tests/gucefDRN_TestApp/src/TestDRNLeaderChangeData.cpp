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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_CDRNITEMSLOSTINFO_H
#include "gucefDRN_CDRNItemsLostInfo.h"
#define GUCEF_DRN_CDRNITEMSLOSTINFO_H
#endif /* GUCEF_DRN_CDRNITEMSLOSTINFO_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNGroup.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNLeaderChangeData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

/*-------------------------------------------------------------------------*/

const DRN::TDRNTopology Topologies[] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

/*-------------------------------------------------------------------------*/

CORE::CVariant
Number( UInt32 number )
{
    return CORE::CVariant( number );
}

/*-------------------------------------------------------------------------*/

/** Counts what sessions tell of items */
class CItemEvents : public CORE::CObserver
{
    public:

    UInt32 lostEvents;
    UInt32 announced;
    UInt32 removed;
    CORE::CString lostNames;

    CItemEvents( void ) : CORE::CObserver(), lostEvents( 0 ), announced( 0 ), removed( 0 ), lostNames() {}
    virtual ~CItemEvents() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::ItemsLostEvent == eventid )
        {
            ++lostEvents;
            const DRN::CDRNItemsLostInfo& info = static_cast< DRN::CDRNItemsLostInfoEventData* >( eventdata )->GetData();
            for ( UInt32 i=0; i<info.m_items.size(); ++i )
                lostNames += info.m_items[ i ].m_name + ";";
        }
        else
        if ( DRN::CDRNSession::ItemAnnouncedEvent == eventid )
            ++announced;
        else
        if ( DRN::CDRNSession::ItemRemovedEvent == eventid )
            ++removed;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts the gaps of streams */
class CGapCounter : public CORE::CObserver
{
    public:

    UInt32 gaps;

    CGapCounter( void ) : CORE::CObserver(), gaps( 0 ) {}
    virtual ~CGapCounter() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNDataStream::GapEvent == eventid )
            ++gaps;
    }
};

/*-------------------------------------------------------------------------*/

/** Takes the offers of bulk transfers into memory */
class CTransferTaker : public CORE::CObserver
{
    public:

    DRN::CDRNBulkTransfer* incoming;

    CTransferTaker( void ) : CORE::CObserver(), incoming( GUCEF_NULL ) {}
    virtual ~CTransferTaker() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNBulkTransferManager::IncomingTransferEvent != eventid )
            return;
        const DRN::CDRNBulkTransferInfo& info = static_cast< DRN::CDRNBulkTransferEventData* >( eventdata )->GetData();
        incoming = static_cast< DRN::CDRNBulkTransferManager* >( notifier )->GetIncoming( info.m_peerId, info.m_transferId );
        if ( GUCEF_NULL != incoming )
            incoming->Accept();
    }
};

/*-------------------------------------------------------------------------*/

/** Writes the entries of a stream one after the other, each is its number */
class CEntryWriter
{
    public:

    UInt32 next;

    CEntryWriter( void ) : next( 1 ) {}

    /** As many as the stream takes, up to the last one */
    void Append( DRN::CDRNDataStream& stream, UInt32 last )
    {
        while ( next <= last && stream.AppendEntry( &next, sizeof( next ) ) )
            ++next;
    }
};

/*-------------------------------------------------------------------------*/

/** Reads the entries of a stream and checks that they are the numbers 1, 2, 3, ... */
class CEntryReader
{
    public:

    UInt32 last;
    bool isInOrder;

    CEntryReader( void ) : last( 0 ), isInOrder( true ) {}

    void Read( DRN::CDRNSession& session, const CORE::CString& name )
    {
        DRN::CDRNDataStream* stream = session.FindStream( name );
        CORE::CDynamicBuffer entry;
        while ( GUCEF_NULL != stream && stream->ReadNextEntry( entry ) )
        {
            UInt32 number = 0;
            if ( sizeof( number ) == entry.GetDataSize() )
                memcpy( &number, entry.GetConstBufferPtr(), sizeof( number ) );
            if ( number != last + 1 )
            {
                if ( isInOrder )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Entry " << number << " came after entry " << last );
                isInOrder = false;
            }
            last = number;
        }
    }
};

/*-------------------------------------------------------------------------*/

DRN::CDRNDataGrid*
CreateHostGrid( DRN::CDRNSession& session, const CORE::CString& name, bool keepOnHostLoss = true, DRN::TDRNAuthority authority = DRN::DRN_AUTHORITY_HOST )
{
    DRN::CDRNDataGridSettings settings;
    settings.m_name = name;
    settings.m_authority = authority;
    settings.m_keepOnHostLoss = keepOnHostLoss;
    settings.m_sendRateHz = 0;
    settings.m_votePolicy.timeoutMs = 60000;
    return session.CreateGrid( settings );
}

/*-------------------------------------------------------------------------*/

/** Waits until a member has a value, whether its application subscribed or not */
bool
WaitForValue( DRN::CDRNSession& session, const CORE::CString& name, UInt32 key, UInt32 value, UInt32 timeoutInMs = 10000 )
{
    CGridCondition condition;
    condition.Expect( session, name, 0, Number( key ), Number( value ) );
    return PumpUntil( condition, timeoutInMs );
}

/*-------------------------------------------------------------------------*/

/**
 *  A stream of member 'publisher' that all others read, while the leader goes away and another one takes over, twice.
 *  isHeldUp: one reader gets nothing from the first leader for a while before that one goes, so that the others are ahead.
 *  Returns the step that failed, empty when every reader read every entry once.
 */
CORE::CString
RunStreamThroughLeaderChanges( DRN::TDRNTopology topology, UInt32 publisher, UInt32 firstLeader, UInt32 secondLeader, bool isHeldUp, bool isHandedOver )
{
    CTestDRNLeadershipGroup group( topology, "streams", isHeldUp ? "lossy-udp" : "mem" );
    if ( !group.Start( 4 ) )
        return "start";
    DRN::CDRNDataStreamSettings settings;
    settings.name = "feed";
    settings.backlogLimit = 64;
    settings.retainedHistory = 4;
    DRN::CDRNDataStream* feed = group[ publisher ].CreateStream( settings );
    if ( GUCEF_NULL == feed )
        return "create";
    CEntryReader readers[ 4 ];
    CGapCounter gaps;
    for ( UInt32 i=0; i<4; ++i )
        if ( i != publisher )
            group[ i ].Subscribe( "feed" );
    for ( UInt32 p=0; p<100; ++p )
        PumpFor( 1 );
    for ( UInt32 i=0; i<4; ++i )
    {
        DRN::CDRNDataStream* replica = group[ i ].FindStream( "feed" );
        if ( GUCEF_NULL == replica )
            return "announce";
        if ( i != publisher )
            gaps.SubscribeTo( replica );
    }

    CEntryWriter writer;
    const UInt32 count = 3000;
    const UInt32 behind = 3 == publisher ? 2 : 3;
    UInt32 changes = 0;
    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 40000;
    UInt64 changeTime = 0;
    UInt32 writtenBefore = 0;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        // the publisher does not wait for a time to pass when every member told what it needs
        if ( 0 != changeTime && writer.next > writtenBefore + 2 * settings.backlogLimit )
            changeTime = 0;
        if ( 0 != changeTime && DRN::CDRNClock::NowInMilliseconds() - changeTime > 8000 )
            return "the publisher is held up after change " + CORE::UInt32ToString( changes );
        writer.Append( *feed, writer.next + 7 < count ? writer.next + 7 : count );
        PumpFor( 1 );
        bool isDone = writer.next > count && 2 == changes;
        for ( UInt32 i=0; i<4; ++i )
        {
            if ( i == publisher || group.IsAway( i ) )
                continue;
            readers[ i ].Read( group[ i ], "feed" );
            if ( !readers[ i ].isInOrder )
                return "order at " + CORE::UInt32ToString( i ) + " after change " + CORE::UInt32ToString( changes );
            isDone = isDone && readers[ i ].last == count;
        }
        if ( isDone )
            return 0 == gaps.gaps ? CORE::CString() : CORE::CString( "gaps" );
        if ( 0 == changes && writer.next > 800 )
        {
            if ( isHeldUp )
            {
                group.Block( 0, behind, true );
                for ( UInt32 p=0; p<30; ++p )
                {
                    writer.Append( *feed, count );
                    PumpFor( 1 );
                }
            }
            if ( !isHandedOver && !group.TakeAway( 0 ) )
                return "take away";
            if ( isHeldUp )
                group.Block( 0, behind, false );
            if ( !group.driver.ChangeLeader( group[ firstLeader ] ) )
                return "first change";
            ++changes;
            changeTime = DRN::CDRNClock::NowInMilliseconds();
            writtenBefore = writer.next;
        }
        else
        if ( 1 == changes && writer.next > 1800 )
        {
            if ( !group.driver.ChangeLeader( group[ secondLeader ] ) )
                return "second change";
            ++changes;
            changeTime = DRN::CDRNClock::NowInMilliseconds();
            writtenBefore = writer.next;
        }
    }
    CORE::CString text = "time, written " + CORE::UInt32ToString( writer.next - 1 ) + ", changes " + CORE::UInt32ToString( changes );
    for ( UInt32 i=0; i<4; ++i )
        text += ", " + CORE::UInt32ToString( i ) + " read " + CORE::UInt32ToString( readers[ i ].last );
    return text;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderChangeDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderChangeData" );

    GUCEF_TESTFW_TESTCASE( "A grid of the host goes on at a new host and at the one after it, as the same item" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( Topologies[ t ], "hostgrid" );
            REQUIRE_TRUE( group.Start( 4 ) );
            DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
            REQUIRE_TRUE( GUCEF_NULL != world );
            const UInt32 itemId = world->GetItemId();
            for ( UInt32 i=0; i<300; ++i )
                world->SetValue( Number( i ), Number( i ) );
            world->SetValue( Number( 1000 ), Number( 1 ) );
            world->RemoveKey( Number( 1000 ) );
            group[ 3 ].Subscribe( "world" );
            for ( UInt32 i=1; i<4; ++i )
                REQUIRE_TRUE( WaitForValue( group[ i ], "world", 299, 299 ) );
            PumpFor( 50 );
            DRN::CDRNDataGrid* at1 = group[ 1 ].FindGrid( "world" );
            DRN::CDRNDataGrid* at3 = group[ 3 ].FindGrid( "world" );
            CItemRecorder recorder;
            recorder.SubscribeTo( at3 );
            CItemEvents events;
            for ( UInt32 i=1; i<4; ++i )
                events.SubscribeTo( &group[ i ] );
            const UInt32 revision = at1->GetRevision( at1->GetKeyIndex( Number( 5 ) ) );

            REQUIRE_TRUE( group.TakeAway( 0 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
            ASSERT_TRUE( at1 == group[ 1 ].FindGrid( "world" ) && at3 == group[ 3 ].FindGrid( "world" ) );
            ASSERT_TRUE( itemId == at1->GetItemId() && 1 == at1->GetOwnerPeerId() );
            ASSERT_TRUE( at1->IsOrigin() && !at3->IsOrigin() );
            ASSERT_TRUE( 2 == at1->GetAuthorityPeerId() && 2 == at3->GetAuthorityPeerId() );
            ASSERT_TRUE( at1->GetRevision( at1->GetKeyIndex( Number( 5 ) ) ) == revision );
            CORE::CVariant value;
            ASSERT_TRUE( at1->GetValue( Number( 299 ), value ) && 299 == value.AsUInt32() );
            ASSERT_TRUE( at3->GetValue( Number( 299 ), value ) && 299 == value.AsUInt32() );
            ASSERT_FALSE( at1->HasKey( Number( 1000 ) ) );

            // the new host writes, the others propose to it
            ASSERT_TRUE( at1->SetValue( Number( 7 ), Number( 70 ) ) );
            ASSERT_TRUE( at1->SetValue( Number( 2000 ), Number( 1 ) ) );
            ASSERT_TRUE( WaitForValue( group[ 3 ], "world", 7, 70 ) );
            ASSERT_TRUE( WaitForValue( group[ 3 ], "world", 2000, 1 ) );
            ASSERT_TRUE( at3->SetValue( Number( 8 ), Number( 80 ) ) );
            ASSERT_TRUE( PumpUntil( recorder.proposeAccepted, 1 ) );
            ASSERT_TRUE( WaitForValue( group[ 1 ], "world", 8, 80 ) );
            ASSERT_TRUE( GUCEF_NULL == CreateHostGrid( group[ 1 ], "world" ) );

            // the next one has what this one wrote, without an application that subscribed there
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 8, 80 ) );
            REQUIRE_TRUE( group.TakeAway( 1 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 2 ] ) );
            DRN::CDRNDataGrid* at2 = group[ 2 ].FindGrid( "world" );
            REQUIRE_TRUE( GUCEF_NULL != at2 );
            ASSERT_TRUE( at2->IsOrigin() );
            ASSERT_TRUE( at2->SetValue( Number( 9 ), Number( 90 ) ) );
            ASSERT_TRUE( WaitForValue( group[ 3 ], "world", 9, 90 ) );
            ASSERT_TRUE( at3 == group[ 3 ].FindGrid( "world" ) && at3->GetValue( Number( 2000 ), value ) );

            // a member that joins gets it as well
            REQUIRE_TRUE( group.Prepare() );
            REQUIRE_TRUE( group.Join( 4, 2 ) );
            group[ 4 ].Subscribe( "world" );
            ASSERT_TRUE( WaitForValue( group[ 4 ], "world", 9, 90 ) );
            ASSERT_TRUE( WaitForValue( group[ 4 ], "world", 298, 298 ) );
            ASSERT_TRUE( 0 == events.lostEvents && 0 == events.removed && 0 == recorder.removed );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "What only one member heard of the old host is in the grid of the new one" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            // the member that hears nothing of the host notices that it is gone after the default time, or sooner
            CTestDRNLeadershipGroup group( Topologies[ t ], "newest", "lossy-udp" );
            if ( 1 == t )
                group.nodeSettings.m_linkTimeoutMs = 3000;
            REQUIRE_TRUE( group.Start( 3 ) );
            DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
            REQUIRE_TRUE( GUCEF_NULL != world );
            for ( UInt32 i=0; i<10; ++i )
                world->SetValue( Number( i ), Number( 1 ) );
            for ( UInt32 i=1; i<3; ++i )
                REQUIRE_TRUE( WaitForValue( group[ i ], "world", 9, 1 ) );
            PumpFor( 50 );
            group.Block( 0, 1, true );
            world->SetValue( Number( 3 ), Number( 2 ) );
            world->SetValue( Number( 77 ), Number( 7 ) );
            world->RemoveKey( Number( 4 ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 77, 7 ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 3, 2 ) );
            PumpFor( 20 );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            PumpFor( 1000 );
            DRN::CDRNDataGrid* at1 = group[ 1 ].FindGrid( "world" );
            REQUIRE_TRUE( GUCEF_NULL != at1 );
            ASSERT_FALSE( at1->HasKey( Number( 77 ) ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
            CORE::CVariant value;
            ASSERT_TRUE( at1->GetValue( Number( 3 ), value ) && 2 == value.AsUInt32() );
            ASSERT_TRUE( at1->GetValue( Number( 77 ), value ) && 7 == value.AsUInt32() );
            ASSERT_FALSE( at1->HasKey( Number( 4 ) ) );
            ASSERT_TRUE( at1->GetValue( Number( 5 ), value ) && 1 == value.AsUInt32() );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 77, 7 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Grids that no member keeps are lost and named, those of the members stay" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( Topologies[ t ], "lost" );
            group.sessionSettings.m_publishLatency = true;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( GUCEF_NULL != CreateHostGrid( group[ 0 ], "scratch", false ) );
            REQUIRE_TRUE( GUCEF_NULL != CreateHostGrid( group[ 0 ], "world" ) );
            DRN::CDRNDataGridSettings settings;
            settings.m_name = "mine";
            settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
            settings.m_sendRateHz = 0;
            DRN::CDRNDataGrid* mine = group[ 1 ].CreateGrid( settings );
            REQUIRE_TRUE( GUCEF_NULL != mine );
            mine->SetValue( Number( 1 ), Number( 1 ) );
            group[ 2 ].Subscribe( "mine" );
            group[ 2 ].Subscribe( "scratch" );
            REQUIRE_TRUE( WaitForValue( group[ 2 ], "mine", 1, 1 ) );
            PumpFor( 100 );
            DRN::CDRNDataGrid* at2 = group[ 2 ].FindGrid( "mine" );
            CItemEvents events[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
                events[ i ].SubscribeTo( &group[ 1 + i ] );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 2 ] ) );
            PumpFor( 50 );
            for ( UInt32 i=0; i<2; ++i )
            {
                ASSERT_TRUE( 1 == events[ i ].lostEvents );
                ASSERT_TRUE( events[ i ].lostNames == "scratch;" );
                ASSERT_TRUE( GUCEF_NULL == group[ 1 + i ].FindGrid( "scratch" ) );
                ASSERT_TRUE( GUCEF_NULL != group[ 1 + i ].FindGrid( "world" ) );
            }
            ASSERT_TRUE( at2 == group[ 2 ].FindGrid( "mine" ) && !at2->IsOrigin() );
            mine->SetValue( Number( 1 ), Number( 2 ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "mine", 1, 2 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "While there is no host its grids take no writes, votes and open proposals end as cancelled" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( Topologies[ t ], "votes" );
            REQUIRE_TRUE( group.Start( 3 ) );
            DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
            DRN::CDRNDataGrid* rules = CreateHostGrid( group[ 0 ], "rules", true, DRN::DRN_AUTHORITY_PROPOSAL_VOTE );
            REQUIRE_TRUE( GUCEF_NULL != world && GUCEF_NULL != rules );
            for ( UInt32 i=1; i<3; ++i )
            {
                group[ i ].Subscribe( "rules" );
                group[ i ].Subscribe( "world" );
            }
            PumpFor( 100 );
            CItemRecorder recorders[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                REQUIRE_TRUE( GUCEF_NULL != group[ 1 + i ].FindGrid( "rules" ) );
                recorders[ i ].SubscribeTo( group[ 1 + i ].FindGrid( "rules" ) );
            }
            ASSERT_TRUE( group[ 2 ].FindGrid( "rules" )->SetValue( Number( 1 ), Number( 1 ) ) );
            // the member that proposes votes for it by that
            ASSERT_TRUE( PumpUntil( recorders[ 0 ].votesStarted, 1 ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            REQUIRE_TRUE( group.driver.Suspend( group[ 1 ] ) );
            ASSERT_FALSE( group[ 2 ].FindGrid( "world" )->SetValue( Number( 1 ), Number( 1 ) ) );
            REQUIRE_TRUE( group.driver.Take() );
            ASSERT_FALSE( group[ 1 ].FindGrid( "world" )->SetValue( Number( 1 ), Number( 1 ) ) );
            ASSERT_TRUE( GUCEF_NULL == CreateHostGrid( group[ 1 ], "early" ) );
            REQUIRE_TRUE( group.driver.Resume() );
            ASSERT_TRUE( PumpUntil( recorders[ 0 ].votesEnded, 1 ) );
            ASSERT_TRUE( PumpUntil( recorders[ 1 ].proposeRefused, 1 ) );
            ASSERT_TRUE( DRN::CDRNVotePolicy::VOTEOUTCOME_CANCELLED == recorders[ 0 ].lastVoteOutcome );
            ASSERT_TRUE( DRN::CDRNVotePolicy::VOTEOUTCOME_CANCELLED == recorders[ 1 ].lastProposeOutcome );
            ASSERT_TRUE( group[ 1 ].FindGrid( "world" )->SetValue( Number( 1 ), Number( 1 ) ) );

            // a vote at the new host works
            recorders[ 0 ].autoVote = CItemRecorder::VOTE_YES;
            recorders[ 1 ].autoVote = CItemRecorder::VOTE_YES;
            ASSERT_TRUE( group[ 2 ].FindGrid( "rules" )->SetValue( Number( 2 ), Number( 2 ) ) );
            ASSERT_TRUE( PumpUntil( recorders[ 1 ].proposeAccepted, 1 ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "rules", 2, 2 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A host that hands over goes on as a member that reads its former grid" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( Topologies[ t ], "handover" );
            REQUIRE_TRUE( group.Start( 3 ) );
            DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
            REQUIRE_TRUE( GUCEF_NULL != world );
            world->SetValue( Number( 1 ), Number( 1 ) );
            for ( UInt32 i=1; i<3; ++i )
                REQUIRE_TRUE( WaitForValue( group[ i ], "world", 1, 1 ) );
            DRN::CDRNDataGrid* rules = CreateHostGrid( group[ 0 ], "rules", true, DRN::DRN_AUTHORITY_PROPOSAL_VOTE );
            REQUIRE_TRUE( GUCEF_NULL != rules );
            for ( UInt32 i=1; i<3; ++i )
                group[ i ].Subscribe( "rules" );
            PumpFor( 100 );
            CItemRecorder atHost;
            atHost.SubscribeTo( rules );
            REQUIRE_TRUE( GUCEF_NULL != group[ 2 ].FindGrid( "rules" ) );
            ASSERT_TRUE( group[ 2 ].FindGrid( "rules" )->SetValue( Number( 1 ), Number( 1 ) ) );
            ASSERT_TRUE( PumpUntil( atHost.votesStarted, 1 ) );
            // what it writes last is not sent yet
            world->SetValue( Number( 1 ), Number( 5 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
            ASSERT_TRUE( 1 == atHost.votesEnded && DRN::CDRNVotePolicy::VOTEOUTCOME_CANCELLED == atHost.lastVoteOutcome );
            ASSERT_FALSE( world->IsOrigin() );
            CORE::CVariant value;
            ASSERT_TRUE( world->GetValue( Number( 1 ), value ) && 5 == value.AsUInt32() );
            DRN::CDRNDataGrid* at1 = group[ 1 ].FindGrid( "world" );
            REQUIRE_TRUE( GUCEF_NULL != at1 );
            ASSERT_TRUE( at1->GetValue( Number( 1 ), value ) && 5 == value.AsUInt32() );
            at1->SetValue( Number( 2 ), Number( 6 ) );
            ASSERT_TRUE( WaitForValue( group[ 0 ], "world", 2, 6 ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 1, 5 ) );
            ASSERT_TRUE( world->SetValue( Number( 3 ), Number( 7 ) ) );
            ASSERT_TRUE( WaitForValue( group[ 2 ], "world", 3, 7 ) );
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 0 ] ) );
            ASSERT_TRUE( world->IsOrigin() );
            ASSERT_TRUE( world->SetValue( Number( 4 ), Number( 8 ) ) );
            ASSERT_TRUE( WaitForValue( group[ 1 ], "world", 4, 8 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What a member publishes or removes while there is no host reaches the others" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( Topologies[ t ], "meanwhile" );
            REQUIRE_TRUE( group.Start( 4 ) );
            DRN::CDRNDataStreamSettings settings;
            settings.name = "old";
            DRN::CDRNDataStream* old = group[ 2 ].CreateStream( settings );
            REQUIRE_TRUE( GUCEF_NULL != old );
            PumpFor( 50 );
            REQUIRE_TRUE( GUCEF_NULL != group[ 1 ].FindStream( "old" ) && GUCEF_NULL != group[ 3 ].FindStream( "old" ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            REQUIRE_TRUE( group.driver.Suspend( group[ 1 ] ) );
            ASSERT_TRUE( group[ 2 ].GetReplicator().DestroyItem( old ) );
            settings.name = "new";
            ASSERT_TRUE( GUCEF_NULL != group[ 2 ].CreateStream( settings ) );
            REQUIRE_TRUE( group.driver.Take() );
            REQUIRE_TRUE( group.driver.Resume() );
            PumpFor( 200 );
            ASSERT_TRUE( GUCEF_NULL != group[ 1 ].FindStream( "new" ) && GUCEF_NULL != group[ 3 ].FindStream( "new" ) );
            ASSERT_TRUE( GUCEF_NULL == group[ 1 ].FindStream( "old" ) && GUCEF_NULL == group[ 3 ].FindStream( "old" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Streams lose no entry and repeat none when the host changes twice, whoever publishes and whoever takes over" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            for ( UInt32 way=0; way<8; ++way )
            {
                const UInt32 publisher = 0 == ( way & 1 ) ? 1 : 3;
                const UInt32 firstLeader = 0 == ( way & 2 ) ? 1 : 2;
                const UInt32 secondLeader = 1 == firstLeader ? 2 : 1;
                const CORE::CString failed = RunStreamThroughLeaderChanges( Topologies[ t ], publisher, firstLeader, secondLeader, 0 != ( way & 4 ), false );
                if ( !failed.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Topology " << t << " way " << way << ": " << failed );
                ASSERT_TRUE( failed.IsNULLOrEmpty() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Streams go on when the host hands over, also those of the host itself" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            for ( UInt32 p=0; p<6; ++p )
            {
                // with a reader that the first host has not served up to the end, or without
                const UInt32 publisher = 2 == p % 3 ? 3 : p % 3;
                const CORE::CString failed = RunStreamThroughLeaderChanges( Topologies[ t ], publisher, 1, 2, p >= 3, true );
                if ( !failed.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Topology " << t << " way " << p << " publisher " << publisher << ": " << failed );
                ASSERT_TRUE( failed.IsNULLOrEmpty() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Bulk transfers through the host go on at another host" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "bulk" );
            REQUIRE_TRUE( group.Start( 4 ) );
            CORE::CDynamicBuffer blob( 8 * 1024 * 1024, true );
            blob.SetDataSize( blob.GetBufferSize() );
            for ( UInt32 i=0; i<blob.GetDataSize(); ++i )
                static_cast< UInt8* >( blob.GetBufferPtr() )[ i ] = (UInt8) ( i * 7 + ( i >> 9 ) );
            CTransferTaker taker;
            taker.SubscribeTo( &group[ 2 ].GetBulkTransfers() );
            DRN::CDRNBulkTransfer* out = group[ 1 ].GetBulkTransfers().OfferData( 3, "blob", blob );
            REQUIRE_TRUE( GUCEF_NULL != out );
            const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
            while ( ( GUCEF_NULL == taker.incoming || taker.incoming->GetBytesDone() < 1024 * 1024 ) && DRN::CDRNClock::NowInMilliseconds() < end )
                group.PumpNodes();
            REQUIRE_TRUE( GUCEF_NULL != taker.incoming );
            ASSERT_FALSE( taker.incoming->IsFinished() );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            // the new host is another member, or the sender itself
            REQUIRE_TRUE( group.driver.ChangeLeader( group[ 0 == t ? 3 : 1 ] ) );
            while ( !( taker.incoming->IsFinished() && out->IsFinished() ) && DRN::CDRNClock::NowInMilliseconds() < end )
                PumpFor( 1 );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == taker.incoming->GetState() );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == out->GetState() );
            ASSERT_TRUE( blob.GetDataSize() == taker.incoming->GetReceivedData().GetDataSize() &&
                         0 == memcmp( blob.GetConstBufferPtr(), taker.incoming->GetReceivedData().GetConstBufferPtr(), blob.GetDataSize() ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A contribution that cannot be read is left out, and a member does not go on with a resume that cannot be read" )
    try
    {
        CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "malformed" );
        REQUIRE_TRUE( group.Start( 2 ) );
        DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
        REQUIRE_TRUE( GUCEF_NULL != world );
        world->SetValue( Number( 1 ), Number( 1 ) );
        REQUIRE_TRUE( WaitForValue( group[ 1 ], "world", 1, 1 ) );
        DRN::CDRNReplicator& replicator = group[ 1 ].GetReplicator();
        MT::CScopeMutex lock( group[ 1 ].GetNode().GetLock() );
        CORE::CDynamicBuffer whole;
        DRN::CDRNWireWriter writer( whole );
        replicator.WriteContribution( group[ 1 ], writer );
        const UInt32 size = writer.GetOffset();
        ASSERT_TRUE( size > 4 );
        for ( UInt32 length=0; length<size; ++length )
        {
            DRN::TDRNContributionVector contributions( 1 );
            contributions[ 0 ].m_peerId = 1;
            contributions[ 0 ].m_block.CopyFrom( length, whole.GetConstBufferPtr() );
            ASSERT_TRUE( replicator.OnLeadershipTaken( group[ 1 ], contributions ) );
        }
        CORE::CVariant value;
        ASSERT_TRUE( group[ 1 ].FindGrid( "world" )->GetValue( Number( 1 ), value ) && 1 == value.AsUInt32() );
        CORE::CDynamicBuffer resume;
        DRN::CDRNWireWriter resumeWriter( resume );
        replicator.WriteResume( group[ 1 ], resumeWriter );
        for ( UInt32 length=0; length<resumeWriter.GetOffset(); ++length )
        {
            CORE::CDynamicBuffer part;
            part.CopyFrom( length, resume.GetConstBufferPtr() );
            DRN::CDRNWireReader reader( part );
            ASSERT_FALSE( replicator.OnLeadershipResumed( group[ 1 ], reader ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without a leader election nothing of it goes over the links" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            CGroup group( Topologies[ t ], "plain", "mem" );
            REQUIRE_TRUE( group.Start( 2 ) );
            CLinkRecorder recorders[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
                recorders[ i ].WatchNode( *group.nodes[ i ] );
            REQUIRE_TRUE( group.AddMember() );
            DRN::CDRNDataGrid* world = CreateHostGrid( group[ 0 ], "world" );
            DRN::CDRNDataStreamSettings settings;
            settings.name = "feed";
            settings.epoch = 1;
            DRN::CDRNDataStream* feed = group[ 0 ].CreateStream( settings );
            REQUIRE_TRUE( GUCEF_NULL != world && GUCEF_NULL != feed );
            PumpFor( 50 );
            group[ 2 ].Subscribe( "feed" );
            PumpFor( 50 );
            CEntryWriter writer;
            writer.Append( *feed, 5 );
            PumpFor( 50 );
            ASSERT_FALSE( group[ 2 ].FindGrid( "world" )->IsSnapshotComplete() );       // nobody subscribed
            UInt32 credits = 0;
            for ( UInt32 i=0; i<2; ++i )
            {
                for ( UInt32 n=0; n<recorders[ i ].messages.size(); ++n )
                {
                    const CRecordedMessage& message = recorders[ i ].messages[ n ];
                    ASSERT_FALSE( DRN::DRN_MSGCLASS_REPL == message.msgClass && message.opcode > DRN::DRN_REPL_VOTE_END );
                    if ( DRN::DRN_MSGCLASS_STREAM != message.msgClass || DRN::DRN_STREAM_CREDIT != message.opcode )
                        continue;
                    ++credits;
                    DRN::CDRNWireReader reader( message.payload );
                    UInt32 number = 0;
                    UInt64 seq = 0;
                    ASSERT_TRUE( reader.ReadVarUInt32( number ) && reader.ReadVarUInt32( number ) && reader.ReadVarUInt64( seq ) );
                    ASSERT_TRUE( 0 == reader.GetRemaining() );
                }
            }
            ASSERT_TRUE( credits > 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
