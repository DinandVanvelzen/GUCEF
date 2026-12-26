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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDRNSessionTestAccess.h"
#include "TestDRNLockstepGroup.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLockstepGroup::CTestDRNLockstepGroup( void )
    : CTestDRNLeadershipDriver::CPump()
    , settings()
    , nodeSettings()
    , topology( DRN::DRN_TOPOLOGY_CLIENT_SERVER )
    , channelType( "udp" )
    , channelParams()
    , runData()
    , endpoint()
    , peers()
    , elects( false )
    , electsItself( false )
    , notEligible( 0 )
    , teams( 0 )
    , maxContributionBytes( 0 )
    , driver( *this )
    , pumpedAlong( GUCEF_NULL )
{GUCEF_TRACE;

    settings.SetContentId( "test 1" );
    settings.SetTicksPerTurn( 2 );
    settings.SetTickIntervalUs( 2500 );
    nodeSettings.m_pulseIntervalMs = 1;
    nodeSettings.m_echoIntervalMs = 100;
    runData = "seed 5";
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepGroup::~CTestDRNLockstepGroup()
{GUCEF_TRACE;

    for ( size_t i=peers.size(); i>0; --i )
        GUCEF_DELETE peers[ i-1 ];
}

/*-------------------------------------------------------------------------*/

UInt16
CTestDRNLockstepGroup::NextPort( void )
{GUCEF_TRACE;

    const UInt32 first = 17000;
    const UInt32 count = 2700;
    static UInt32 next = TESTFW::TestProcessId() * 61;
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt16 port = (UInt16) ( first + next % count );
        ++next;
        if ( port == TESTFW::TryBindTestPort( true, port ) && port == TESTFW::TryBindTestPort( false, port ) )
            return port;
    }
    return TESTFW::FindFreeTcpAndUdpPort( (UInt16) first );
}

/*-------------------------------------------------------------------------*/

DRN::CDRNEndpoint
CTestDRNLockstepGroup::MakeEndpoint( const CORE::CString& channelType, UInt16 port, const CORE::CString& params )
{GUCEF_TRACE;

    return DRN::CDRNEndpoint( DRN::CDRNEndpoint::SchemeForChannelType( channelType ) + "://127.0.0.1:" + CORE::ToString( port ) + params );
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepPeer*
CTestDRNLockstepGroup::AddIdlePeer( void )
{GUCEF_TRACE;

    CTestDRNLockstepPeer* peer = GUCEF_NEW CTestDRNLockstepPeer();
    peer->nodeSettings = nodeSettings;
    peer->nodeSettings.m_nodeId = DRN::CDRNNodeSettings::GenerateNodeId();
    peer->elects = elects;
    peer->electsItself = electsItself;
    peer->isEligible = 0 == ( notEligible & ( 1u << peers.size() ) );
    peer->maxContributionBytes = maxContributionBytes;
    peer->model.teams = teams;
    peer->noise = 1000 + (UInt32) peers.size() * 7919;
    peers.push_back( peer );
    return peer;
}

/*-------------------------------------------------------------------------*/

CTestDRNLockstepPeer*
CTestDRNLockstepGroup::AddPeer( const CORE::CDynamicBuffer* rejoinToken )
{GUCEF_TRACE;

    CTestDRNLockstepPeer* peer = AddIdlePeer();
    bool ok = false;
    // members that can lead are linked with each other in either topology
    if ( DRN::DRN_TOPOLOGY_PEER_TO_PEER == topology || elects )
    {
        DRN::CDRNEndpoint own = MakeEndpoint( channelType, CTestDRNLockstepGroup::NextPort(), channelParams );
        ok = peer->Join( endpoint, settings, rejoinToken, &own );
    }
    else
        ok = peer->Join( endpoint, settings, rejoinToken );
    if ( ok && elects && !electsItself )
        driver.AddSession( *peer->session );
    return ok ? peer : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepGroup::PumpNodes( void )
{GUCEF_TRACE;

    PumpOnce();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::TakeAway( UInt32 index )
{GUCEF_TRACE;

    peers[ index ]->frozen = true;
    bool ok = true;
    if ( electsItself )
        DRN::CDRNSessionTestAccess::CutLinks( *peers[ index ]->session );
    else
        ok = driver.TakeAway( *peers[ index ]->session );
    peers[ index ]->Stop( true );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::ChangeHost( UInt32 index, UInt32 withoutIndex )
{GUCEF_TRACE;

    CTestDRNLeadershipDriver::TSessionVector contributors;
    for ( UInt32 i=0; i<peers.size(); ++i )
        if ( i != withoutIndex && GUCEF_NULL != peers[ i ]->session )
            contributors.push_back( peers[ i ]->session );
    return driver.ChangeLeader( *peers[ index ]->session, &contributors );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::PumpUntilQuiet( UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt32 turn = 0;
    for ( size_t i=0; i<peers.size(); ++i )
    {
        peers[ i ]->commandsPerMille = 0;
        if ( peers[ i ]->IsRunning() && peers[ i ]->lockstep->GetTurn() + peers[ i ]->lockstep->GetInputDelay() > turn )
            turn = peers[ i ]->lockstep->GetTurn() + peers[ i ]->lockstep->GetInputDelay();
    }
    // commands beyond the limits of a turn wait for the next one
    return PumpUntilTurn( turn + 10, timeoutInMs );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::AreInStep( UInt32 minHashes ) const
{GUCEF_TRACE;

    const CTestDRNLockstepPeer* first = GUCEF_NULL;
    for ( size_t i=0; i<peers.size(); ++i )
    {
        if ( !peers[ i ]->IsRunning() )
            continue;
        if ( peers[ i ]->desyncCount > 0 || !ReplaysToSameHashes( peers[ i ]->lockstep->GetLog(), GUCEF_UINT32MAX, 0, teams ) )
            return false;
        if ( GUCEF_NULL == first )
            first = peers[ i ];
        else
        if ( !HaveSameHashes( first->lockstep->GetLog(), peers[ i ]->lockstep->GetLog(), minHashes ) )
            return false;
    }
    return GUCEF_NULL != first;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::Open( UInt32 count )
{GUCEF_TRACE;

    endpoint = MakeEndpoint( channelType, CTestDRNLockstepGroup::NextPort(), channelParams );
    CTestDRNLockstepPeer* host = AddIdlePeer();
    if ( !host->Host( endpoint, settings, topology ) )
        return false;
    if ( elects && !electsItself )
        driver.AddSession( *host->session );
    // one after the other, so that their member ids follow the order of the peers
    for ( UInt32 i=1; i<count; ++i )
        if ( GUCEF_NULL == AddPeer() || !PumpUntilState( *peers[ i ], DRN::CDRNLockstep::LOCKSTEPSTATE_READY, 20000 ) )
            return false;
    // a change of leader needs the links between the members
    for ( UInt32 tries=0; elects && tries<10000; ++tries )
    {
        bool linked = true;
        for ( UInt32 i=0; i<count && linked; ++i )
            for ( UInt32 n=0; n<count && linked; ++n )
                linked = i == n || DRN::CDRNSessionTestAccess::IsLinked( *peers[ i ]->session, peers[ n ]->session->GetLocalPeerId() );
        if ( linked )
            break;
        PumpFor( 1 );
    }
    return host->acceptedCount == count-1;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::StartOpen( void )
{GUCEF_TRACE;

    if ( !peers[ 0 ]->lockstep->Start( runData ) )
        return false;
    for ( size_t i=0; i<peers.size(); ++i )
        if ( !PumpUntilState( *peers[ i ], DRN::CDRNLockstep::LOCKSTEPSTATE_RUNNING, 10000 ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::Start( UInt32 count )
{GUCEF_TRACE;

    return Open( count ) && StartOpen();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepGroup::PumpOnce( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<peers.size(); ++i )
        peers[ i ]->Pump();
    if ( GUCEF_NULL != pumpedAlong )
        pumpedAlong->PumpOnce();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLockstepGroup::PumpFor( UInt32 milliseconds )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + milliseconds;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpOnce();
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::PumpUntilTurn( UInt32 turn, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    for ( ;; )
    {
        bool all = true;
        for ( size_t i=0; i<peers.size() && all; ++i )
            all = peers[ i ]->frozen || !peers[ i ]->IsRunning() || peers[ i ]->lockstep->GetTurn() >= turn;
        if ( all || DRN::CDRNClock::NowInMilliseconds() >= end )
            return all;
        PumpOnce();
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::PumpUntilState( CTestDRNLockstepPeer& peer, DRN::CDRNLockstep::TLockstepState state, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( peer.lockstep->GetState() != state && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpOnce();
        MT::ThreadDelay( 1 );
    }
    return peer.lockstep->GetState() == state;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::PumpUntilCount( const UInt32& counter, UInt32 value, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( counter < value && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpOnce();
        MT::ThreadDelay( 1 );
    }
    return counter >= value;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::PumpUntilSize( const CTestDRNLockstepPeer::TUInt32Vector& items, UInt32 count, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( items.size() < count && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpOnce();
        MT::ThreadDelay( 1 );
    }
    return items.size() >= count;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::HaveSameHashes( const DRN::CDRNLockstepLog& a, const DRN::CDRNLockstepLog& b, UInt32 minHashes )
{GUCEF_TRACE;

    // turn by turn from the later start, up to the earlier end
    UInt32 first = a.GetFirstTurn() > b.GetFirstTurn() ? a.GetFirstTurn() : b.GetFirstTurn();
    UInt32 indexA = first - a.GetFirstTurn();
    UInt32 indexB = first - b.GetFirstTurn();
    DRN::CDRNLockstepTurn turn;
    bool hasHash = false;
    UInt64 hash = 0;
    UInt32 interval = a.GetRunInfo().GetSettings().GetHashIntervalTurns();
    if ( 0 == interval )
        return 0 == minHashes;
    UInt32 compared = 0;
    for ( UInt32 i=interval-1-first%interval; indexA+i<a.GetTurnCount() && indexB+i<b.GetTurnCount(); i+=interval )
    {
        if ( !a.GetTurn( indexA+i, turn, hasHash, hash ) || !hasHash || turn.GetTurn() != first+i )
            break;
        UInt64 other = 0;
        if ( !b.GetTurn( indexB+i, turn, hasHash, other ) || !hasHash || turn.GetTurn() != first+i )
            break;
        if ( hash != other )
            return false;
        ++compared;
    }
    return compared >= minHashes;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::ReplaysToSameHashes( const DRN::CDRNLockstepLog& log, UInt32 captureAtTurn, UInt64 hash, UInt32 teams )
{GUCEF_TRACE;

    CTestDRNLockstepModel model;
    model.teams = teams;
    model.captureAtTurn = captureAtTurn;
    bool differs = true;
    UInt32 differentTurn = 0;
    if ( !log.Replay( model, differs, differentTurn ) || differs || model.turnErrors > 0 )
        return false;
    return GUCEF_UINT32MAX == captureAtTurn || ( model.captured && model.capturedHash == hash );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLockstepGroup::AreModelsClean( bool withOrder ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<peers.size(); ++i )
        if ( peers[ i ]->model.turnErrors > 0 || ( withOrder && peers[ i ]->model.orderErrors > 0 ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/
