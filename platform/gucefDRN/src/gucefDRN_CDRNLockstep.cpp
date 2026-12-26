/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_CRATELIMITER_H
#include "gucefCORE_CRateLimiter.h"
#define GUCEF_CORE_CRATELIMITER_H
#endif /* GUCEF_CORE_CRATELIMITER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefDRN_CDRNLockstep.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CDRNLockstep::MemberAcceptedEvent = "GUCEF::DRN::CDRNLockstep::MemberAcceptedEvent";
const CORE::CEvent CDRNLockstep::MemberRemovedEvent = "GUCEF::DRN::CDRNLockstep::MemberRemovedEvent";
const CORE::CEvent CDRNLockstep::StartedEvent = "GUCEF::DRN::CDRNLockstep::StartedEvent";
const CORE::CEvent CDRNLockstep::StalledEvent = "GUCEF::DRN::CDRNLockstep::StalledEvent";
const CORE::CEvent CDRNLockstep::ResumedEvent = "GUCEF::DRN::CDRNLockstep::ResumedEvent";
const CORE::CEvent CDRNLockstep::MemberDroppedEvent = "GUCEF::DRN::CDRNLockstep::MemberDroppedEvent";
const CORE::CEvent CDRNLockstep::MemberAddedEvent = "GUCEF::DRN::CDRNLockstep::MemberAddedEvent";
const CORE::CEvent CDRNLockstep::InputDelayChangedEvent = "GUCEF::DRN::CDRNLockstep::InputDelayChangedEvent";
const CORE::CEvent CDRNLockstep::DesyncEvent = "GUCEF::DRN::CDRNLockstep::DesyncEvent";
const CORE::CEvent CDRNLockstep::MemberLogEvent = "GUCEF::DRN::CDRNLockstep::MemberLogEvent";
const CORE::CEvent CDRNLockstep::EndedEvent = "GUCEF::DRN::CDRNLockstep::EndedEvent";

/** Commands that may wait to be sent, in turns */
static const UInt32 WaitingInputTurns = 4;

/** Turns a member may be behind its clock before the clock gives in, at least this long */
static const UInt64 MinClockSlackUs = 250000;

/** A blocked turn stream ends the run after this time when the settings name none */
static const UInt64 DefaultBlockedEndUs = 30000000;

/** How many of the oldest inputs may wait in a stream beyond what the input delay needs */
static const UInt32 StreamSlack = 64;

static const UInt8 StateBlobVersion = 1;

/** The state blob in a session that elects its leader: with what a new host needs */
static const UInt8 ElectionStateBlobVersion = 2;

/** A member that nothing is heard from for this long, or for three echoes, is not the one dropAfterMs is for */
static const UInt64 AbsentUs = 1000000;

/** The host says again whom the run waits for, so that nobody suspects it: at least this often */
static const UInt64 StallWordIntervalUs = 5000000;

/** Turns that go into one answer to a new host */
static const UInt32 MaxTurnsMessageBytes = 1024 * 1024;

/** What else than turns is in the contribution of a member */
static const UInt32 ContributionOverhead = 128;

/** How often the host looks for peers that are not part of the run */
static const UInt64 OutsideCheckIntervalUs = 250000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CDRNLockstep::RegisterEvents( void )
{GUCEF_TRACE;

    MemberAcceptedEvent.Initialize();
    MemberRemovedEvent.Initialize();
    StartedEvent.Initialize();
    StalledEvent.Initialize();
    ResumedEvent.Initialize();
    MemberDroppedEvent.Initialize();
    MemberAddedEvent.Initialize();
    InputDelayChangedEvent.Initialize();
    DesyncEvent.Initialize();
    MemberLogEvent.Initialize();
    EndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNLockstep::CDRNLockstep( CDRNSession& session )
    : CORE::CObservingNotifier()
    , CIDRNSessionComponent()
    , m_session( &session )
    , m_client( GUCEF_NULL )
    , m_busy( false )
    , m_ownSettings()
    , m_runInfo()
    , m_state( LOCKSTEPSTATE_CLOSED )
    , m_endReason( DRN_LOCKSTEP_END_NONE )
    , m_endText()
    , m_isHost( false )
    , m_name()
    , m_memberId( 0 )
    , m_token()
    , m_deadline( 0 )
    , m_helloItemId( 0 )
    , m_hostMemberId( CDRNLockstepProtocol::HostMemberId )
    , m_localPeerId( 0 )
    , m_sequencer()
    , m_outsideSince()
    , m_nextOutsideCheck( 0 )
    , m_takesMessages( false )
    , m_inbox()
    , m_drainInbox()
    , m_limiters()
    , m_elects( false )
    , m_takesTurns( false )
    , m_turnStream( GUCEF_NULL )
    , m_turnStreamName( CDRNLockstepProtocol::TurnStreamName )
    , m_inputStreamName( CDRNLockstepProtocol::InputStreamName )
    , m_arrived()
    , m_arrivedCount( 0 )
    , m_history()
    , m_suspended( false )
    , m_takeOver()
    , m_askedSince( 0 )
    , m_nextTurnStreamName()
    , m_resumePending( false )
    , m_resumeIsValid( false )
    , m_resume()
    , m_missingPeers()
    , m_goneMembers()
    , m_turns()
    , m_nextReceive( 0 )
    , m_turn( 0 )
    , m_tick( 0 )
    , m_inputDelay( 1 )
    , m_tickDue( 0 )
    , m_waiting( false )
    , m_waitingSince( 0 )
    , m_waitWasTold( false )
    , m_waitedUs( 0 )
    , m_turnWaitedUs( 0 )
    , m_turnSpare( 0 )
    , m_catchingUp( false )
    , m_windowStart( 0 )
    , m_windowMinSpare( GUCEF_UINT32MAX )
    , m_windowWaited( false )
    , m_epoch( 0 )
    , m_hasInput( false )
    , m_inputFrom( 0 )
    , m_nextInput( 0 )
    , m_joinedAgain( false )
    , m_toldProgress( 0 )
    , m_votesSent( 0 )
    , m_queuedBytes( 0 )
    , m_sent()
    , m_hashFrom( 0 )
    , m_resumedTurn( 0 )
    , m_hostWordTime( 0 )
    , m_leaderSuspected( false )
    , m_commands()
    , m_commandSizes()
    , m_outbox()
    , m_stall()
    , m_stalled( false )
    , m_blockedSince( 0 )
    , m_blockersClosed( false )
    , m_stallToldAt( 0 )
    , m_lastAbsent()
    , m_desyncKnown( false )
    , m_desyncToSend( false )
    , m_desync()
    , m_log()
    , m_memberLogs()
    , m_outgoing()
    , m_offeredLogs()
    , m_incomingLogs()
    , m_logSenders()
    , m_stateTransfer( GUCEF_NULL )
    , m_txBuffer()
    , m_rxBuffer()
    , m_entries()
    , m_commandBuffer()
{GUCEF_TRACE;

    RegisterEvents();
    m_commands.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    m_memberLogs.resize( CDRNLockstepProtocol::MaxMembers, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CDRNLockstep::~CDRNLockstep()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    CloseSessionObjects();
    StopTakingMessages();
    for ( size_t i=0; i<m_memberLogs.size(); ++i )
        GUCEF_DELETE m_memberLogs[ i ];
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ResetRun( void )
{GUCEF_TRACE;

    m_runInfo = CDRNLockstepRunInfo();
    m_endReason = DRN_LOCKSTEP_END_NONE;
    m_endText = CORE::CString::Empty;
    m_isHost = false;
    m_memberId = 0;
    m_deadline = 0;
    m_helloItemId = 0;
    m_hostMemberId = CDRNLockstepProtocol::HostMemberId;
    m_localPeerId = 0;
    m_elects = false;
    m_takesTurns = false;
    m_turnStream = GUCEF_NULL;
    SetStreamNames( CDRNLockstepProtocol::TurnStreamName, CDRNLockstepProtocol::InputStreamName );
    m_arrivedCount = 0;
    m_history.Clear();
    m_takeOver.Clear();
    m_askedSince = 0;
    m_nextTurnStreamName = CORE::CString::Empty;
    m_resumePending = false;
    m_goneMembers.clear();
    m_outsideSince.clear();
    m_nextOutsideCheck = 0;
    m_turns.Clear();
    m_nextReceive = 0;
    m_turn = 0;
    m_tick = 0;
    m_inputDelay = 1;
    m_tickDue = 0;
    m_waiting = false;
    m_waitingSince = 0;
    m_waitWasTold = false;
    m_waitedUs = 0;
    m_turnWaitedUs = 0;
    m_turnSpare = 0;
    m_catchingUp = false;
    m_windowStart = 0;
    m_windowMinSpare = GUCEF_UINT32MAX;
    m_windowWaited = false;
    m_epoch = 0;
    m_hasInput = false;
    m_inputFrom = 0;
    m_nextInput = 0;
    m_joinedAgain = false;
    m_toldProgress = 0;
    m_votesSent = 0;
    m_queuedBytes = 0;
    m_sent = CDRNLockstepSentInput();
    m_hashFrom = 0;
    m_resumedTurn = 0;
    m_hostWordTime = 0;
    m_leaderSuspected = false;
    m_commands.SetDataSize( 0 );
    m_commandSizes.clear();
    m_outbox.clear();
    m_stall = CDRNLockstepStallInfo();
    m_stalled = false;
    m_blockedSince = 0;
    m_blockersClosed = false;
    m_stallToldAt = 0;
    m_lastAbsent.clear();
    m_desyncKnown = false;
    m_desyncToSend = false;
    m_desync = CDRNLockstepDesyncInfo();
    m_log.Clear();
    for ( size_t i=0; i<m_memberLogs.size(); ++i )
    {
        GUCEF_DELETE m_memberLogs[ i ];
        m_memberLogs[ i ] = GUCEF_NULL;
    }
    m_logSenders.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::StopTakingMessages( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    m_takesMessages = false;
    m_inbox.clear();
    m_drainInbox.clear();
    ClearLimiters();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ClearLimiters( void )
{GUCEF_TRACE;

    for ( TLimiterMap::iterator i=m_limiters.begin(); i!=m_limiters.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_limiters.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CloseSessionObjects( void )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_CLOSED == m_state )
        return;

    for ( size_t i=0; i<m_outgoing.size(); ++i )
        ReleaseTransfer( m_outgoing[ i ] );
    for ( size_t i=0; i<m_offeredLogs.size(); ++i )
        ReleaseTransfer( m_offeredLogs[ i ] );
    for ( size_t i=0; i<m_incomingLogs.size(); ++i )
        ReleaseTransfer( m_incomingLogs[ i ] );
    ReleaseTransfer( m_stateTransfer );
    m_outgoing.clear();
    m_offeredLogs.clear();
    m_incomingLogs.clear();

    if ( m_isHost )
    {
        CDRNLockstepSequencer::TMemberIdVector ids;
        m_sequencer.GetMemberIds( ids );
        for ( size_t i=0; i<ids.size(); ++i )
            if ( m_hostMemberId != ids[ i ] )
                m_session->Unsubscribe( m_inputStreamName, m_sequencer.FindMember( ids[ i ] )->GetInfo().GetPeerId() );
    }
    else
        m_session->Unsubscribe( m_turnStreamName, m_session->GetSequencerPeerId() );

    DestroyOwnStream( m_isHost ? m_turnStreamName : m_inputStreamName );
    DestroyOwnStream( m_nextTurnStreamName );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::DestroyOwnStream( const CORE::CString& name )
{GUCEF_TRACE;

    CDRNDataStream* stream = name.IsNULLOrEmpty() || !m_session->IsActive() ? GUCEF_NULL : FindOwnStream( name );
    if ( GUCEF_NULL != stream )
        m_session->GetReplicator().DestroyItem( stream );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ReleaseTransfer( CDRNBulkTransfer*& transfer )
{GUCEF_TRACE;

    if ( GUCEF_NULL != transfer )
    {
        transfer->Cancel();
        m_session->GetBulkTransfers().Release( transfer );
    }
    transfer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Open( CIDRNLockstepClient& client, const CORE::CString& name, const CORE::CDynamicBuffer* rejoinToken )
{GUCEF_TRACE;

    return Open( client, m_session->GetSettings().m_lockstep, name, rejoinToken );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Open( CIDRNLockstepClient& client, const CDRNLockstepSettings& settings, const CORE::CString& name, const CORE::CDynamicBuffer* rejoinToken )
{GUCEF_TRACE;

    const CDRNSession::TSessionState sessionState = m_session->GetState();
    CORE::CString whyNot;
    if ( LOCKSTEPSTATE_CLOSED != m_state || m_busy )
        whyNot = "it is open";
    else
    if ( CDRNSession::SESSIONSTATE_IDLE == sessionState || CDRNSession::SESSIONSTATE_CLOSED == sessionState )
        whyNot = "the session is neither hosted nor joined";
    else
    if ( CDRNSession::SESSIONSTATE_HOSTING == sessionState && !m_session->GetSettings().m_lockstep.IsEnabled() )
        whyNot = "the session is not configured for lockstep";
    else
    if ( name.ByteSize() > CDRNLockstepProtocol::MaxNameLength + 1 )
        whyNot = "the name is too long";
    else
        settings.IsValid( &whyNot );
    if ( !whyNot.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Cannot open: " << whyNot );
        return false;
    }

    // the token given can be the one of this object
    CORE::CDynamicBuffer token;
    if ( GUCEF_NULL != rejoinToken )
        token.CopyFrom( 0, rejoinToken->GetDataSize(), rejoinToken->GetConstBufferPtr() );

    // nothing that is said to this member once its stream is announced gets lost
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    ResetRun();
    m_client = &client;
    m_ownSettings = settings;
    m_runInfo.SetSettings( settings );
    m_name = name;
    m_isHost = CDRNSession::SESSIONSTATE_HOSTING == sessionState;
    m_token.Clear();
    if ( m_isHost )
    {
        m_elects = m_session->GetSettings().m_leaderElection.m_enabled;
        UInt8 ownToken[ CDRNLockstepProtocol::TokenSize ];
        if ( m_elects && !CDRNCrypto::RandomBytes( ownToken, sizeof( ownToken ) ) )
            return false;
        CDRNDataStream* turns = CreateOwnStream( m_turnStreamName, true );
        if ( GUCEF_NULL == turns )
            return false;
        m_helloItemId = turns->GetItemId();
        m_sequencer.Reset( settings );
        CDRNLockstepSequencerMember* self = m_sequencer.AddMember( name, CORE::CString::Empty, m_session->GetLocalPeerId() );
        m_memberId = self->GetInfo().GetMemberId();
        if ( m_elects )
        {
            // another member can be the host when this one comes back
            self->SetToken( ownToken );
            m_token.CopyFrom( 0, sizeof( ownToken ), ownToken );
        }
        m_state = LOCKSTEPSTATE_READY;
    }
    else
    {
        m_token.CopyFrom( 0, token.GetDataSize(), token.GetConstBufferPtr() );
        m_deadline = CDRNClock::NowInMicroseconds() + (UInt64) settings.GetJoinTimeoutMs() * 1000;
        m_state = LOCKSTEPSTATE_OPENING;
    }
    SubscribeTo( m_session, CDRNSession::MemberLeftEvent );
    SubscribeTo( &m_session->GetBulkTransfers(), CDRNBulkTransferManager::IncomingTransferEvent );
    m_takesMessages = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Close( void )
{GUCEF_TRACE;

    if ( m_busy )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Cannot be closed from within its own Update() or Close()" );
        return false;
    }
    if ( IsSessionClosed() )
    {
        // a change of leader ended with the session
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_suspended = false;
        m_missingPeers.clear();
    }
    if ( LOCKSTEPSTATE_CLOSED == m_state )
        return true;

    m_busy = true;
    Leave();
    UnsubscribeAllFromObserver();
    CloseSessionObjects();
    StopTakingMessages();
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_turnStream = GUCEF_NULL;
        m_takesTurns = false;
        m_resumePending = false;
        m_history.Clear();
        m_takeOver.Clear();
        m_nextTurnStreamName = CORE::CString::Empty;
    }
    m_client = GUCEF_NULL;
    m_state = LOCKSTEPSTATE_CLOSED;
    m_busy = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Start( const CORE::CDynamicBuffer& runData )
{GUCEF_TRACE;

    if ( !m_isHost || LOCKSTEPSTATE_READY != m_state || IsPaused() || runData.GetDataSize() > m_runInfo.GetSettings().GetMaxRunDataBytes() )
        return false;
    TPeerIdVector outside;
    GetPeersOutside( outside );
    if ( m_ownSettings.IsEveryMemberNeeded() && !outside.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The run does not start, " << (UInt32) outside.size() << " member(s) of the session are not part of it, peer " << outside[ 0 ] << " is the first" );
        return false;
    }

    m_runInfo.GetSettings().SetInputDelayTurns( DeriveInputDelay() );
    m_runInfo.SetRunData( runData );
    m_sequencer.Start( m_runInfo.GetSettings().GetInputDelayTurns() );
    m_sequencer.GetRoster( m_runInfo.GetMembers() );

    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::TURN_START );
    m_runInfo.Write( writer );
    bool isSent = false;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        const UInt32 term = m_session->GetTerm();
        if ( m_elects )
            WriteRunExtras( writer, term );
        isSent = AppendToStream( m_turnStreamName, m_txBuffer, writer.GetOffset() );
        if ( m_elects && isSent )
        {
            UInt8 digest[ CORE::CSha256::DigestSize ];
            CORE::CSha256::Hash( m_txBuffer.GetConstBufferPtr(), writer.GetOffset(), digest );
            m_history.Begin( m_runInfo, m_memberId, m_hostMemberId, term, 0, digest, m_runInfo.GetSettings().GetInputDelayTurns() );
        }
    }
    if ( !isSent )
    {
        EndWith( DRN_LOCKSTEP_END_STREAM_BLOCKED, "the start could not be sent" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The run starts with " << m_sequencer.GetMemberCount() << " members and an input delay of " << m_runInfo.GetSettings().GetInputDelayTurns() << " turns" );
    m_epoch = 1;
    BeginRunning();
    return LOCKSTEPSTATE_RUNNING == m_state;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::GetPeersOutside( TPeerIdVector& peerIds ) const
{GUCEF_TRACE;

    peerIds.clear();
    if ( !m_isHost || LOCKSTEPSTATE_CLOSED == m_state )
        return;
    TDRNSessionMemberInfoVector peers;
    m_session->GetMembers( peers );
    for ( size_t i=0; i<peers.size(); ++i )
    {
        if ( peers[ i ].m_isLocal )
            continue;
        const CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peers[ i ].m_peerId );
        if ( GUCEF_NULL == member || ( m_sequencer.HasStarted() && !member->GetInfo().IsActive() && !member->IsJoining() ) )
            peerIds.push_back( peers[ i ].m_peerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CheckPeersOutside( UInt64 now )
{GUCEF_TRACE;

    if ( !m_ownSettings.IsEveryMemberNeeded() || now < m_nextOutsideCheck || LOCKSTEPSTATE_RUNNING != m_state )
        return;
    m_nextOutsideCheck = now + OutsideCheckIntervalUs;

    TPeerIdVector outside;
    GetPeersOutside( outside );
    TPeerTimeMap since;
    for ( size_t i=0; i<outside.size(); ++i )
    {
        TPeerTimeMap::const_iterator known = m_outsideSince.find( outside[ i ] );
        UInt64 start = known == m_outsideSince.end() ? now : (*known).second;
        since[ outside[ i ] ] = start;
        if ( now - start >= (UInt64) m_ownSettings.GetJoinTimeoutMs() * 1000 )
            ClosePeer( outside[ i ], "every member of the session has to be part of the run" );
    }
    m_outsideSince.swap( since );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::DeriveInputDelay( void ) const
{GUCEF_TRACE;

    const CDRNLockstepSettings& settings = m_runInfo.GetSettings();
    if ( 0 != settings.GetInputDelayTurns() )
        return settings.GetInputDelayTurns();

    // there and back, four times the jitter, and a turn at either end that is cut off by the turn boundaries
    UInt64 worstUs = 0;
    CDRNLockstepSequencer::TMemberIdVector ids;
    m_sequencer.GetMemberIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        CDRNPeerLinkPtr link = m_session->GetLinkToMember( m_sequencer.FindMember( ids[ i ] )->GetInfo().GetPeerId() );
        if ( link.IsNULL() )
            continue;
        CDRNLatencyInfo latency;
        link->GetLatencyInfo( latency );
        UInt64 us = (UInt64) latency.smoothedRtt + 4 * (UInt64) latency.rttVariance;
        if ( us > worstUs )
            worstUs = us;
    }
    // without a duration a turn takes what the simulation needs: assume little
    UInt64 turnUs = settings.GetTurnIntervalUs();
    if ( 0 == turnUs )
        turnUs = 10000;
    UInt64 turns = ( worstUs + turnUs - 1 ) / turnUs + 2;
    if ( turns < settings.GetMinInputDelayTurns() )
        turns = settings.GetMinInputDelayTurns();
    return turns > settings.GetMaxInputDelayTurns() ? settings.GetMaxInputDelayTurns() : (UInt32) turns;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::BeginRunning( void )
{GUCEF_TRACE;

    const CDRNLockstepMemberInfo* self = m_runInfo.FindMember( m_memberId );
    m_epoch = self->GetEpoch();
    m_inputDelay = m_runInfo.GetSettings().GetInputDelayTurns();
    m_hasInput = true;
    m_inputFrom = 0;
    m_nextInput = 0;
    m_sent.Reset( m_runInfo.GetSettings() );
    m_log.Begin( m_runInfo, m_ownSettings.GetMaxLogBytes() );
    if ( !m_client->BeginLockstepRun( m_runInfo ) )
    {
        EndWith( DRN_LOCKSTEP_END_CLIENT_FAILED, "the application cannot begin the run" );
        return;
    }
    m_state = LOCKSTEPSTATE_RUNNING;
    m_tickDue = CDRNClock::NowInMicroseconds();
    NotifyObservers( StartedEvent );
    SendInputs();
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNLockstep::FindOwnStream( const CORE::CString& name ) const
{GUCEF_TRACE;

    UInt32 peerId = m_session->GetLocalPeerId();
    return 0 == peerId ? GUCEF_NULL : m_session->FindStream( name, peerId );
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNLockstep::CreateOwnStream( const CORE::CString& name, bool isTurnStream )
{GUCEF_TRACE;

    CDRNDataStreamSettings settings;
    settings.name = name;
    settings.notify = DRN_NOTIFY_POLL;
    settings.backlogLimit = 2 * m_runInfo.GetSettings().GetMaxInputDelayTurns() + StreamSlack;
    // the host subscribes to the input of a member after it took it in; what the member sent by then is kept for it. The
    // members subscribe to the turns before the start, but to those of a later host after it began
    settings.retainedHistory = isTurnStream && name == CDRNLockstepProtocol::TurnStreamName ? 0 : settings.backlogLimit;
    CDRNDataStream* stream = m_session->CreateStream( settings );
    if ( GUCEF_NULL == stream )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Cannot publish the stream \"" << name << "\"" );
    return stream;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::CanAppendToStream( const CORE::CString& name ) const
{GUCEF_TRACE;

    const CDRNDataStream* stream = FindOwnStream( name );
    return GUCEF_NULL != stream && stream->CanAppend();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::AppendToStream( const CORE::CString& name, const CORE::CDynamicBuffer& entry, UInt32 size )
{GUCEF_TRACE;

    CDRNDataStream* stream = FindOwnStream( name );
    return GUCEF_NULL != stream && stream->AppendEntry( entry.GetConstBufferPtr(), size );
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNLockstep::GetMessageClass( void ) const
{GUCEF_TRACE;

    return DRN_MSGCLASS_LOCKSTEP;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnSessionMessage( CDRNSession& /* session */, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    // on the thread of the node, under its lock: the message waits for Update()
    if ( !m_takesMessages )
        return;
    const bool isForNewHost = m_elects && ( CDRNLockstepProtocol::MESSAGE_WANT_TURNS == message.m_opcode || CDRNLockstepProtocol::MESSAGE_TURNS == message.m_opcode );
    if ( isForNewHost && CDRNLockstepProtocol::MESSAGE_TURNS == message.m_opcode )
    {
        // only the answer that is waited for has a meaning, a late one is honest
        if ( 0 != m_askedSince && m_takeOver.GetHolder() == fromPeerId )
        {
            CDRNWireReader reader( message.m_payload );
            m_takeOver.OnTurns( fromPeerId, reader );
            AskForTurns();
        }
        return;
    }
    if ( !isForNewHost && !m_isHost && fromPeerId != m_session->GetSequencerPeerId() )
        return;

    TLimiterMap::iterator limiter = m_limiters.find( fromPeerId );
    if ( limiter == m_limiters.end() )
        limiter = m_limiters.insert( TLimiterMap::value_type( fromPeerId, GUCEF_NEW CORE::CRateLimiter( (Float64) CDRNLockstepProtocol::MaxMessagesPerSecond, CDRNLockstepProtocol::MaxMessagesPerSecond ) ) ).first;
    bool tooMuch = message.m_payload.GetDataSize() > CDRNLockstepProtocol::MaxMessageBytes || !(*limiter).second->TryAcquire();
    for ( size_t i=0; tooMuch && i<m_inbox.size(); ++i )
        if ( CDRNLockstepInboxItem::KIND_FLOOD == m_inbox[ i ].GetKind() && m_inbox[ i ].GetPeerId() == fromPeerId )
            return;
    if ( isForNewHost )
    {
        if ( !tooMuch )
            AnswerWithTurns( link, message );
        return;
    }

    m_inbox.push_back( CDRNLockstepInboxItem() );
    CDRNLockstepInboxItem& item = m_inbox.back();
    item.SetKind( tooMuch ? CDRNLockstepInboxItem::KIND_FLOOD : CDRNLockstepInboxItem::KIND_MESSAGE );
    item.SetPeerId( fromPeerId );
    item.SetId( message.m_opcode );
    if ( !tooMuch )
        item.GetMessage().CopyFrom( 0, message.m_payload.GetDataSize(), message.m_payload.GetConstBufferPtr() );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnSessionTick( CDRNSession& session, UInt64 /* nodeNow */ )
{GUCEF_TRACE;

    // the simulation belongs to the thread of the application: Update() does the work
    if ( 0 == m_askedSince )
        return;
    // the member that has more turns does not give them: go on with what the others have while there is time for it
    if ( CDRNClock::NowInMicroseconds() - m_askedSince >= (UInt64) session.GetSettings().m_leaderElection.m_takeOverTimeoutMs * 500 )
    {
        m_takeOver.SkipHolder();
        AskForTurns();
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNLockstep::GetLeadershipUserName( void ) const
{GUCEF_TRACE;

    return "drn.lockstep";
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnLeadershipSuspended( CDRNSession& /* session */ )
{GUCEF_TRACE;

    // a turn that is here was sealed for all; what comes later does not count
    TakeEntries();
    m_suspended = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::WriteContribution( CDRNSession& session, CDRNWireWriter& writer )
{GUCEF_TRACE;

    const UInt32 limit = session.GetSettings().m_leaderElection.m_maxContributionBytes;
    CDRNLockstepPosition position;
    position.Set( m_history, limit > ContributionOverhead ? limit - ContributionOverhead : 0 );
    position.Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnLeadershipTaken( CDRNSession& session, const TDRNContributionVector& contributions )
{GUCEF_TRACE;

    // of a round that failed after WriteResume()
    DestroyOwnStream( m_nextTurnStreamName );
    m_nextTurnStreamName = CORE::CString::Empty;

    CDRNLockstepTakeOver::TPositionVector positions;
    for ( size_t i=0; i<contributions.size(); ++i )
    {
        if ( contributions[ i ].m_peerId == session.GetLocalPeerId() )
            continue;
        CDRNLockstepPosition position;
        CDRNWireReader reader( contributions[ i ].m_block );
        if ( !position.Read( reader ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The contribution of peer " << contributions[ i ].m_peerId << " cannot be read" );
            continue;
        }
        position.SetPeerId( contributions[ i ].m_peerId );
        positions.push_back( position );
    }
    m_askedSince = 0;
    if ( !m_takeOver.Begin( m_history, positions, session.GetTerm() ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: This member cannot host the run" );
        return false;
    }
    AskForTurns();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::AskForTurns( void )
{GUCEF_TRACE;

    // a member that cannot be asked is like one that does not answer
    while ( 0 != m_takeOver.GetHolder() )
    {
        CORE::CDynamicBuffer buffer;
        CDRNWireWriter writer( buffer );
        writer.WriteVarUInt32( m_takeOver.GetWantedTurn() );
        if ( m_session->SendToMember( m_takeOver.GetHolder(), DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_LOCKSTEP, CDRNLockstepProtocol::MESSAGE_WANT_TURNS, buffer.GetConstBufferPtr(), writer.GetOffset() ) )
        {
            m_askedSince = CDRNClock::NowInMicroseconds();
            return;
        }
        m_takeOver.SkipHolder();
    }
    m_askedSince = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::AnswerWithTurns( CDRNPeerLink& link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.m_payload );
    UInt32 first = 0;
    if ( !m_suspended || !reader.ReadVarUInt32( first ) || 0 != reader.GetRemaining() )
        return;
    // as many as go into a message, at least one; none say that the turn is not here
    UInt32 count = 0;
    UInt32 bytes = 0;
    for ( const CORE::CDynamicBuffer* turn=m_history.GetTurn( first ); GUCEF_NULL != turn && ( 0 == count || bytes + turn->GetDataSize() <= MaxTurnsMessageBytes ); turn=m_history.GetTurn( first + count ) )
    {
        bytes += turn->GetDataSize();
        ++count;
    }
    CORE::CDynamicBuffer buffer;
    buffer.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( count );
    for ( UInt32 i=0; i<count; ++i )
        writer.WriteSizedBytes( m_history.GetTurn( first + i )->GetConstBufferPtr(), m_history.GetTurn( first + i )->GetDataSize() );
    link.Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_LOCKSTEP, CDRNLockstepProtocol::MESSAGE_TURNS, buffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsReadyToLead( const CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return m_takeOver.IsReady();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::WriteResume( CDRNSession& session, CDRNWireWriter& writer )
{GUCEF_TRACE;

    CDRNLockstepResume resume;
    if ( m_takeOver.IsReady() && m_history.IsInRun() )
    {
        // the turns this member lacked are sealed: it executes them like any other
        const CDRNLockstepTakeOver::TBufferVector& added = m_takeOver.GetAddedTurns();
        for ( size_t i=0; i<added.size(); ++i )
        {
            if ( m_arrivedCount == m_arrived.size() )
                m_arrived.push_back( CORE::CDynamicBuffer() );
            CDRNWireWriter entryWriter( m_arrived[ m_arrivedCount ] );
            entryWriter.WriteUInt8( CDRNLockstepProtocol::TURN_TURN );
            entryWriter.WriteBytes( added[ i ].GetConstBufferPtr(), added[ i ].GetDataSize() );
            m_arrived[ m_arrivedCount ].SetDataSize( entryWriter.GetOffset() );
            ++m_arrivedCount;
        }
        m_history = m_takeOver.GetHistory();
        m_takeOver.Clear();

        // the turns the others may lack are the first entries of the new stream
        const UInt32 term = session.GetTerm() > m_history.GetTerm() ? session.GetTerm() : m_history.GetTerm() + 1;
        m_nextTurnStreamName = NameInTerm( CDRNLockstepProtocol::TurnStreamName, term );
        CDRNDataStream* stream = CreateOwnStream( m_nextTurnStreamName, true );
        CORE::CDynamicBuffer entry;
        for ( UInt32 turn=m_history.GetFirstTurn(); GUCEF_NULL != stream && turn<m_history.GetNextTurn(); ++turn )
        {
            CDRNWireWriter entryWriter( entry );
            entryWriter.WriteUInt8( CDRNLockstepProtocol::TURN_TURN );
            entryWriter.WriteBytes( m_history.GetTurn( turn )->GetConstBufferPtr(), m_history.GetTurn( turn )->GetDataSize() );
            if ( !stream->AppendEntry( entry.GetConstBufferPtr(), entryWriter.GetOffset() ) )
                stream = GUCEF_NULL;
        }
        if ( GUCEF_NULL != stream )
            resume.Set( m_history, term );
        else
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: No stream for the turns: the run ends" );
    }
    resume.Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnLeadershipResumed( CDRNSession& /* session */, CDRNWireReader& reader )
{GUCEF_TRACE;

    // a member that was not told of the pause
    if ( !m_suspended )
        TakeEntries();
    m_suspended = false;
    m_askedSince = 0;
    if ( !m_takesMessages )
        return true;
    // the simulation belongs to the thread of the application: Update() goes on
    m_resumeIsValid = m_resume.Read( reader );
    m_resumePending = true;
    m_turnStream = GUCEF_NULL;
    if ( m_resumeIsValid && m_resume.HasRun() )
        m_history.Follow( m_resume.GetTerm(), m_resume.GetHostMemberId(), m_resume.GetNextTurn(), m_resume.GetDigest() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMemberMissing( CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    m_missingPeers[ peerId ] = CDRNClock::NowInMicroseconds();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMemberBack( CDRNSession& /* session */, UInt32 oldPeerId, UInt32 peerId )
{GUCEF_TRACE;

    m_missingPeers.erase( oldPeerId );
    m_missingPeers.erase( peerId );
    m_goneMembers.erase( oldPeerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMemberDropped( CDRNSession& /* session */, const CDRNDroppedMemberInfo& info )
{GUCEF_TRACE;

    const TDRNLockstepDropReason reason = CDRNDroppedMemberInfo::REASON_ALONE == info.m_reason ? DRN_LOCKSTEP_DROP_ALONE : DRN_LOCKSTEP_DROP_VOTED;
    m_goneMembers[ info.m_peerId ] = reason;
    m_missingPeers.erase( info.m_peerId );
    if ( !m_takesMessages )
        return;
    m_inbox.push_back( CDRNLockstepInboxItem() );
    CDRNLockstepInboxItem& item = m_inbox.back();
    item.SetKind( CDRNLockstepInboxItem::KIND_PEER_DROPPED );
    item.SetPeerId( info.m_peerId );
    item.SetId( (UInt32) reason );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLockstep::GetProgress( const CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return m_history.IsInRun() ? m_history.GetNextTurn() : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMemberLeft( CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    TLimiterMap::iterator limiter = m_limiters.find( peerId );
    if ( limiter != m_limiters.end() )
    {
        GUCEF_DELETE (*limiter).second;
        m_limiters.erase( limiter );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // whatever comes is only noted here: this can be in the middle of the node's work, or of a call of ours into it
    if ( GUCEF_NULL == eventData )
        return;
    CDRNLockstepInboxItem::TKind kind = CDRNLockstepInboxItem::KIND_MESSAGE;
    UInt32 peerId = 0;
    UInt32 id = 0;
    bool haveItem = false;
    if ( CDRNSession::MemberLeftEvent == eventId )
    {
        const CDRNSessionMemberInfo& info = static_cast< CDRNSessionMemberEventData* >( eventData )->GetData();
        kind = CDRNLockstepInboxItem::KIND_PEER_LEFT;
        peerId = info.m_peerId;
        id = info.m_reason;
        haveItem = true;
        if ( DRN_LEAVE_LEFT == info.m_reason )
        {
            MT::CScopeMutex lock( m_session->GetNode().GetLock() );
            m_goneMembers[ info.m_peerId ] = DRN_LOCKSTEP_DROP_LEFT;
        }
    }
    else
    if ( CDRNBulkTransferManager::IncomingTransferEvent == eventId )
    {
        const CDRNBulkTransferInfo& info = static_cast< CDRNBulkTransferEventData* >( eventData )->GetData();
        if ( 0 != info.m_name.HasSubstr( CDRNLockstepProtocol::NamePrefix, true ) )
            return;
        kind = CDRNLockstepInboxItem::KIND_TRANSFER;
        peerId = info.m_peerId;
        id = info.m_transferId;
        haveItem = true;
    }
    if ( !haveItem )
        return;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    m_inbox.push_back( CDRNLockstepInboxItem() );
    CDRNLockstepInboxItem& item = m_inbox.back();
    item.SetKind( kind );
    item.SetPeerId( peerId );
    item.SetId( id );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::Update( void )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_CLOSED == m_state || m_busy )
        return;
    m_busy = true;
    if ( LOCKSTEPSTATE_ENDED != m_state && IsSessionClosed() )
        EndWithSession();

    UInt64 now = CDRNClock::NowInMicroseconds();
    GoOnWithNewHost( now );
    ProcessInbox();
    if ( LOCKSTEPSTATE_OPENING == m_state )
        SayHello();
    if ( 0 != m_deadline && now > m_deadline && LOCKSTEPSTATE_ENDED != m_state && !IsPaused() )
        EndWith( LOCKSTEPSTATE_LOADING == m_state ? DRN_LOCKSTEP_END_STATE_FAILED : DRN_LOCKSTEP_END_REFUSED, "the host did not answer in time" );

    if ( !m_isHost )
        ReadTurns();
    else
    if ( !IsPaused() )
        ReadInputs();
    ProcessTransfers();

    // executing sends input, which can seal turns, which can be executed: with a tick interval that ends by the clock,
    // without one after the turns an update may execute
    UInt32 executed = m_turn;
    bool goOn = true;
    while ( goOn && LOCKSTEPSTATE_RUNNING == m_state )
    {
        now = CDRNClock::NowInMicroseconds();
        bool sealedTurns = m_isHost && SealTurns();
        goOn = ExecuteTurns( now ) || sealedTurns;
        if ( m_turn - executed >= m_ownSettings.GetCatchUpTurnsPerUpdate() )
            goOn = false;
    }

    if ( LOCKSTEPSTATE_RUNNING == m_state )
    {
        if ( m_isHost && !IsPaused() )
        {
            SealTurns();
            // read again: the stream can have become blocked after the time was taken above
            now = CDRNClock::NowInMicroseconds();
            CheckStall( now );
            CheckDesync();
            CheckPeersOutside( now );
        }
        else
        {
            CheckLeader( now );
            CheckSilence( now );
            SendProgress();
            FlushOutbox();
        }
    }
    m_busy = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsSessionClosed( void ) const
{GUCEF_TRACE;

    const CDRNSession::TSessionState sessionState = m_session->GetState();
    return CDRNSession::SESSIONSTATE_CLOSED == sessionState || CDRNSession::SESSIONSTATE_IDLE == sessionState;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ProcessInbox( void )
{GUCEF_TRACE;

    // what is done here can bring new items
    m_drainInbox.clear();
    {
        // what is for a new host waits until this member is the new host
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        if ( !m_resumePending )
            m_drainInbox.swap( m_inbox );
    }
    for ( size_t i=0; i<m_drainInbox.size(); ++i )
    {
        const CDRNLockstepInboxItem& item = m_drainInbox[ i ];
        switch ( item.GetKind() )
        {
            case CDRNLockstepInboxItem::KIND_MESSAGE:
            {
                OnMessage( item.GetPeerId(), item.GetId(), item.GetMessage() );
                break;
            }
            case CDRNLockstepInboxItem::KIND_FLOOD:
            {
                CDRNLockstepSequencerMember* member = m_isHost ? m_sequencer.FindMemberByPeer( item.GetPeerId() ) : GUCEF_NULL;
                if ( GUCEF_NULL != member )
                    ShutMember( member->GetInfo().GetMemberId(), "too many or too large messages" );
                else
                if ( m_isHost )
                    ClosePeer( item.GetPeerId(), "too many or too large messages" );
                else
                if ( LOCKSTEPSTATE_ENDED != m_state )
                    EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "too many or too large messages of the host" );
                break;
            }
            case CDRNLockstepInboxItem::KIND_PEER_LEFT:
            {
                OnPeerLeft( item.GetPeerId(), item.GetId() );
                break;
            }
            case CDRNLockstepInboxItem::KIND_PEER_DROPPED:
            {
                OnPeerDropped( item.GetPeerId(), (TDRNLockstepDropReason) item.GetId() );
                break;
            }
            case CDRNLockstepInboxItem::KIND_TRANSFER:
            {
                OnTransferOffered( item.GetPeerId(), item.GetId() );
                break;
            }
        }
    }
    m_drainInbox.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMessage( UInt32 peerId, UInt32 opcode, const CORE::CDynamicBuffer& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message );
    if ( m_isHost )
    {
        if ( DRN_LOCKSTEP_HELLO == opcode )
        {
            OnHello( peerId, reader );
            return;
        }
        CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peerId );
        if ( GUCEF_NULL != member )
            ShutMember( member->GetInfo().GetMemberId(), "an unknown message" );
        else
            ClosePeer( peerId, "an unknown lockstep message" );
        return;
    }
    if ( LOCKSTEPSTATE_ENDED == m_state || ( m_elects && peerId != m_session->GetSequencerPeerId() ) )
        return;
    if ( DRN_LOCKSTEP_WELCOME == opcode )
        OnWelcome( reader );
    else
    if ( DRN_LOCKSTEP_REFUSED == opcode )
        OnRefused( reader );
    else
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "an unknown message of the host" );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnPeerLeft( UInt32 peerId, UInt32 reason )
{GUCEF_TRACE;

    if ( !m_isHost )
        return;     // the host tells in a turn
    if ( m_session->HasMember( peerId ) )
        return;     // the news is of an earlier session, whose peer ids are given out again
    CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peerId );
    if ( GUCEF_NULL == member )
        return;
    UInt32 memberId = member->GetInfo().GetMemberId();
    if ( !m_sequencer.HasStarted() )
    {
        m_session->Unsubscribe( m_inputStreamName, peerId );
        m_sequencer.RemoveMember( memberId );
        NotifyUInt32( MemberRemovedEvent, memberId );
        return;
    }
    member->SetIsConnected( false );
    member->SetIsJoining( false );
    member->SetNeedsState( false );
    member->SetInputStream( GUCEF_NULL );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Member " << memberId << ( DRN_LEAVE_LEFT == reason ? " left" : " lost its link" ) );
    if ( DRN_LEAVE_LEFT == reason )
        m_sequencer.DropMember( memberId, DRN_LOCKSTEP_DROP_LEFT );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnPeerDropped( UInt32 peerId, TDRNLockstepDropReason reason )
{GUCEF_TRACE;

    if ( !m_isHost || !m_sequencer.HasStarted() )
        return;     // a new host knows them by m_goneMembers
    CDRNLockstepSequencer::TMemberIdVector ids;
    m_sequencer.GetMemberIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        // the link of the member is gone already
        CDRNLockstepSequencerMember* member = m_sequencer.FindMember( ids[ i ] );
        if ( member->GetInfo().GetPeerId() != peerId || m_hostMemberId == ids[ i ] )
            continue;
        if ( member->IsConnected() )
            m_session->Unsubscribe( m_inputStreamName, peerId );
        member->SetIsConnected( false );
        member->SetIsJoining( false );
        member->SetNeedsState( false );
        member->SetInputStream( GUCEF_NULL );
        m_sequencer.DropMember( ids[ i ], reason );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ClosePeer( UInt32 peerId, const CORE::CString& why )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Closing the link of peer " << peerId << ": " << why );
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNPeerLinkPtr link = m_session->GetLinkToMember( peerId );
    if ( !link.IsNULL() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, why );
}

/*--------------------------- the host -------------------------------------*/

void
CDRNLockstep::OnHello( UInt32 peerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 version = 0;
    if ( !reader.ReadVarUInt32( version ) )
    {
        ClosePeer( peerId, "a malformed hello" );
        return;
    }
    if ( version != (UInt32) ( m_elects ? CDRNLockstepProtocol::ElectionVersion : CDRNLockstepProtocol::Version ) )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_VERSION, "another version of the lockstep protocol" );
        return;
    }
    UInt32 turnItemId = 0;
    CORE::CString contentId;
    CORE::CString name;
    const UInt8* token = GUCEF_NULL;
    UInt32 tokenSize = 0;
    if ( !reader.ReadVarUInt32( turnItemId ) ||
         !CDRNLockstepProtocol::ReadBoundedString( reader, contentId, CDRNLockstepProtocol::MaxContentIdLength ) ||
         !CDRNLockstepProtocol::ReadBoundedString( reader, name, CDRNLockstepProtocol::MaxNameLength ) ||
         !reader.ReadSizedBytes( token, tokenSize ) || 0 != reader.GetRemaining() )
    {
        ClosePeer( peerId, "a malformed hello" );
        return;
    }
    // said to a run this host closed, or by a member that closed since: the member says it again when it finds this run
    CDRNDataStream* inputStream = m_session->FindStream( m_inputStreamName, peerId );
    if ( turnItemId != m_helloItemId || GUCEF_NULL == inputStream )
        return;
    if ( LOCKSTEPSTATE_ENDED == m_state )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_ENDED, "the run is over" );
        return;
    }
    if ( contentId != m_ownSettings.GetContentId() )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_CONTENT, "another version or other data" );
        return;
    }

    CORE::CString userId = m_session->GetMemberAuthResult( peerId ).userId;
    CDRNLockstepSequencerMember* known = tokenSize > 0 ? m_sequencer.FindMemberByToken( token, tokenSize ) : m_sequencer.FindMemberByUserId( userId );
    if ( GUCEF_NULL != known )
    {
        if ( tokenSize > 0 )
            known->SetToken( token );
        RejoinMember( *known, peerId, *inputStream );
        return;
    }
    if ( m_sequencer.HasStarted() )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_STARTED, "the run has started" );
        return;
    }
    if ( GUCEF_NULL != m_sequencer.FindMemberByPeer( peerId ) )
        return;     // it asks twice

    CDRNLockstepSequencerMember* member = m_sequencer.AddMember( name, userId, peerId );
    if ( GUCEF_NULL == member )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_FULL, "the run is full" );
        return;
    }
    UInt32 memberId = member->GetInfo().GetMemberId();
    UInt8 newToken[ CDRNLockstepProtocol::TokenSize ];
    bool isWelcome = CDRNCrypto::RandomBytes( newToken, sizeof( newToken ) );
    if ( isWelcome )
    {
        member->SetToken( newToken );
        isWelcome = SendWelcome( *member );
    }
    if ( !isWelcome )
    {
        m_sequencer.RemoveMember( memberId );
        ClosePeer( peerId, "no randomness or no way to answer" );
        return;
    }
    member->SetInputStream( inputStream );
    m_session->Subscribe( m_inputStreamName, peerId );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Peer " << peerId << " is member " << memberId << " \"" << name << "\"" );
    NotifyUInt32( MemberAcceptedEvent, memberId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::Refuse( UInt32 peerId, TDRNLockstepRefusal code, const CORE::CString& text )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Peer " << peerId << " is refused: " << text );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( m_helloItemId );
    writer.WriteUInt8( (UInt8) code );
    writer.WriteString( text );
    SendMessage( peerId, DRN_LOCKSTEP_REFUSED, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendMessage( UInt32 peerId, UInt32 opcode, UInt32 size )
{GUCEF_TRACE;

    return m_session->SendToMember( peerId, DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_LOCKSTEP, opcode, m_txBuffer.GetConstBufferPtr(), size );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendWelcome( const CDRNLockstepSequencerMember& member )
{GUCEF_TRACE;

    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( m_helloItemId );
    writer.WriteVarUInt32( member.GetInfo().GetMemberId() );
    // a host that took over knows only the hash of the token: the member keeps the one it has
    writer.WriteSizedBytes( member.GetToken(), member.HasToken() ? (UInt32) CDRNLockstepProtocol::TokenSize : 0 );
    m_runInfo.GetSettings().Write( writer );
    return SendMessage( member.GetInfo().GetPeerId(), DRN_LOCKSTEP_WELCOME, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::RejoinMember( CDRNLockstepSequencerMember& member, UInt32 peerId, CDRNDataStream& inputStream )
{GUCEF_TRACE;

    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( member.IsShut() )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_SHUT, "this member broke the protocol" );
        return;
    }
    if ( member.HasJoinedAgain() && now - member.GetLastJoinTime() < (UInt64) m_runInfo.GetSettings().GetRejoinIntervalMs() * 1000 )
    {
        Refuse( peerId, DRN_LOCKSTEP_REFUSED_TOO_SOON, "this member joined again a moment ago" );
        return;
    }

    UInt32 oldPeerId = member.GetInfo().GetPeerId();
    bool replaces = member.IsConnected() && oldPeerId != peerId;
    if ( oldPeerId != peerId )
        m_session->Unsubscribe( m_inputStreamName, oldPeerId );
    if ( m_sequencer.HasStarted() )
        m_sequencer.BeginRejoin( member.GetInfo().GetMemberId(), peerId, now );
    else
    {
        member.GetInfo().SetPeerId( peerId );
        member.SetIsConnected( true );
    }
    member.SetInputStream( &inputStream );
    if ( replaces )
        ClosePeer( oldPeerId, "the member joined again" );
    m_session->Subscribe( m_inputStreamName, peerId );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Member " << member.GetInfo().GetMemberId() << " joins again as peer " << peerId );
    if ( !SendWelcome( member ) )
        ClosePeer( peerId, "no way to answer" );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ServeStates( void )
{GUCEF_TRACE;

    for ( UInt32 memberId=1; memberId<=m_runInfo.GetSettings().GetMaxMembers(); ++memberId )
    {
        CDRNLockstepSequencerMember* member = m_sequencer.FindMember( memberId );
        if ( GUCEF_NULL == member || !member->NeedsState() )
            continue;
        if ( !OfferState( *member ) )
        {
            member->SetNeedsState( false );
            member->SetIsJoining( false );
            Refuse( member->GetInfo().GetPeerId(), DRN_LOCKSTEP_REFUSED_STATE, "the host cannot give the state" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OfferState( CDRNLockstepSequencerMember& member )
{GUCEF_TRACE;

    CORE::CDynamicBuffer state;
    state.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    if ( !m_client->SaveLockstepState( state ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The application cannot save the state for member " << member.GetInfo().GetMemberId() );
        return false;
    }
    UInt64 hash = m_client->GetLockstepStateHash();

    CORE::CDynamicBuffer blob;
    blob.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    CDRNWireWriter writer( blob );
    if ( m_elects )
    {
        // the roster of the sealed turns: what this host decided since counts for nobody when another one takes over
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        const UInt8* digest = m_history.GetDigestBefore( m_turn );
        if ( GUCEF_NULL == digest )
            return false;
        writer.WriteUInt8( ElectionStateBlobVersion );
        CDRNLockstepRunInfo runInfo( m_runInfo );
        runInfo.GetMembers() = m_history.GetMembers();
        runInfo.Write( writer );
        WriteRunExtras( writer, m_history.GetTerm() );
        writer.WriteVarUInt32( m_hostMemberId );
        writer.WriteBytes( digest, CORE::CSha256::DigestSize );
        writer.WriteVarUInt32( member.GetInfo().GetEpoch() );
        writer.WriteBool( member.GetInfo().IsActive() );
    }
    else
    {
        writer.WriteUInt8( StateBlobVersion );
        m_sequencer.GetRoster( m_runInfo.GetMembers() );
        m_runInfo.Write( writer );
    }
    writer.WriteVarUInt32( member.GetNextInputTurn() );
    writer.WriteVarUInt32( m_turn );
    writer.WriteUInt64( hash );
    writer.WriteVarUInt32( m_inputDelay );
    writer.WriteVarUInt32( m_turns.GetCount() );
    CORE::CDynamicBuffer encoded;
    for ( UInt32 i=0; i<m_turns.GetCount(); ++i )
    {
        CDRNWireWriter turnWriter( encoded );
        m_turns.Get( i ).Write( turnWriter );
        writer.WriteSizedBytes( encoded.GetConstBufferPtr(), turnWriter.GetOffset() );
    }
    writer.WriteSizedBytes( state.GetConstBufferPtr(), state.GetDataSize() );
    blob.SetDataSize( writer.GetOffset() );
    if ( blob.GetDataSize() > m_ownSettings.GetMaxStateBytes() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The state has " << blob.GetDataSize() << " bytes, more than maxStateBytes" );
        return false;
    }

    CDRNBulkTransfer* transfer = m_session->GetBulkTransfers().OfferData( member.GetInfo().GetPeerId(), CDRNLockstepProtocol::StateTransferName, blob );
    if ( GUCEF_NULL == transfer )
        return false;
    m_outgoing.push_back( transfer );
    m_sequencer.SetRejoinState( member.GetInfo().GetMemberId(), m_turn, hash );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Member " << member.GetInfo().GetMemberId() << " gets the state before turn " << m_turn << ", " << blob.GetDataSize() << " bytes" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ReadInputs( void )
{GUCEF_TRACE;

    for ( UInt32 memberId=1; memberId<=m_runInfo.GetSettings().GetMaxMembers(); ++memberId )
    {
        CDRNLockstepSequencerMember* member = m_sequencer.FindMember( memberId );
        if ( GUCEF_NULL == member || !member->IsConnected() || m_hostMemberId == memberId )
            continue;
        const UInt32 peerId = member->GetInfo().GetPeerId();
        if ( GUCEF_NULL == member->GetInputStream() && m_resumedTurn > 0 )
        {
            // a member that goes on with this host makes a new stream for it
            CDRNDataStream* found = m_session->FindStream( m_inputStreamName, peerId );
            if ( GUCEF_NULL != found )
            {
                member->SetInputStream( found );
                m_session->Subscribe( m_inputStreamName, peerId );
            }
        }
        CDRNDataStream* stream = member->GetInputStream();
        // asked first: what came before the stream went away is there to be read
        bool gone = GUCEF_NULL != stream && stream->IsRemoved();
        while ( GUCEF_NULL != stream && stream->ReadNextEntry( m_rxBuffer ) )
        {
            CORE::CString whyNot;
            // after the run entries are only taken off the stream
            if ( LOCKSTEPSTATE_ENDED != m_state && !OnInputEntry( memberId, m_rxBuffer, whyNot ) )
            {
                ShutMember( memberId, whyNot.IsNULLOrEmpty() ? CORE::CString( "a malformed entry" ) : whyNot );
                break;
            }
            // an entry can take the member out
            member = m_sequencer.FindMember( memberId );
            if ( GUCEF_NULL == member || !member->IsConnected() )
                break;
        }

        // a member that closed its end left, whether or not its word about that got here. When it lost its link the
        // stream goes away too: then it may come back
        member = m_sequencer.FindMember( memberId );
        if ( gone && LOCKSTEPSTATE_ENDED != m_state && GUCEF_NULL != member && member->IsConnected() && stream == member->GetInputStream() && m_session->HasMember( peerId ) &&
             !( m_elects && ( IsPeerMissing( peerId ) || m_session->GetLinkToMember( peerId ).IsNULL() || IsPaused() ) ) )
            OnMemberClosed( memberId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnInputEntry( UInt32 memberId, const CORE::CDynamicBuffer& entry, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNWireReader reader( entry );
    UInt8 type = 0;
    UInt32 epoch = 0;
    UInt32 turn = 0;
    UInt64 hash = 0;
    if ( !reader.ReadUInt8( type ) )
        return false;
    switch ( type )
    {
        case CDRNLockstepProtocol::INPUT_COMMANDS:
        {
            return reader.ReadVarUInt32( epoch ) && reader.ReadVarUInt32( turn ) &&
                   m_sequencer.OnInput( memberId, epoch, turn, reader.GetCurrentPtr(), reader.GetRemaining(), whyNot );
        }
        case CDRNLockstepProtocol::INPUT_HASH:
        case CDRNLockstepProtocol::INPUT_LOADED:
        {
            if ( !reader.ReadVarUInt32( epoch ) || !reader.ReadVarUInt32( turn ) || !reader.ReadUInt64( hash ) || 0 != reader.GetRemaining() )
                return false;
            return CDRNLockstepProtocol::INPUT_HASH == type ? m_sequencer.OnHash( memberId, epoch, turn, hash, whyNot ) :
                                                           m_sequencer.OnLoaded( memberId, epoch, turn, hash, whyNot );
        }
        case CDRNLockstepProtocol::INPUT_PROGRESS:
        {
            return reader.ReadVarUInt32( epoch ) && reader.ReadVarUInt32( turn ) && 0 == reader.GetRemaining() &&
                   m_sequencer.OnProgress( memberId, epoch, turn, whyNot );
        }
        case CDRNLockstepProtocol::INPUT_VOTE:
        {
            UInt32 aboutMemberId = 0;
            bool goOn = false;
            return reader.ReadVarUInt32( aboutMemberId ) && reader.ReadBool( goOn ) && 0 == reader.GetRemaining() &&
                   m_sequencer.OnVote( memberId, aboutMemberId, goOn, whyNot );
        }
        case CDRNLockstepProtocol::INPUT_RESUMED:
        {
            return m_elects && reader.ReadVarUInt32( epoch ) && reader.ReadVarUInt32( turn ) && 0 == reader.GetRemaining() &&
                   m_sequencer.OnResumed( memberId, epoch, turn, whyNot );
        }
        case CDRNLockstepProtocol::INPUT_LEAVE:
        {
            if ( 0 != reader.GetRemaining() )
                return false;
            OnMemberClosed( memberId );
            return true;
        }
        default:
        {
            whyNot = "an entry of an unknown type";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnMemberClosed( UInt32 memberId )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = m_sequencer.FindMember( memberId );
    m_session->Unsubscribe( m_inputStreamName, member->GetInfo().GetPeerId() );
    if ( !m_sequencer.HasStarted() )
    {
        m_sequencer.RemoveMember( memberId );
        NotifyUInt32( MemberRemovedEvent, memberId );
        return;
    }
    m_sequencer.DropMember( memberId, DRN_LOCKSTEP_DROP_LEFT );
    member->SetIsConnected( false );
    member->SetIsJoining( false );
    member->SetNeedsState( false );
    member->SetInputStream( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ShutMember( UInt32 memberId, const CORE::CString& why )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = m_sequencer.FindMember( memberId );
    if ( GUCEF_NULL == member )
        return;
    UInt32 peerId = member->GetInfo().GetPeerId();
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Member " << memberId << " broke the protocol: " << why );
    if ( m_sequencer.HasStarted() )
    {
        member->SetIsShut( true );
        member->SetIsConnected( false );
        member->SetIsJoining( false );
        member->SetNeedsState( false );
        member->SetInputStream( GUCEF_NULL );
        m_sequencer.DropMember( memberId, DRN_LOCKSTEP_DROP_PROTOCOL_ERROR );
        m_session->Unsubscribe( m_inputStreamName, peerId );
    }
    else
    {
        m_session->Unsubscribe( m_inputStreamName, peerId );
        m_sequencer.RemoveMember( memberId );
        NotifyUInt32( MemberRemovedEvent, memberId );
    }
    ClosePeer( peerId, "broke the lockstep protocol: " + why );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SealTurns( void )
{GUCEF_TRACE;

    bool sealedAny = false;
    while ( LOCKSTEPSTATE_RUNNING == m_state && m_sequencer.CanSeal() )
    {
        bool isSent = false;
        const CDRNLockstepTurn* added = GUCEF_NULL;
        {
            // a turn is sealed for all or not at all: a change of host comes before it or after it
            MT::CScopeMutex lock( m_session->GetNode().GetLock() );
            if ( m_elects && ( m_suspended || m_resumePending ) )
                break;
            if ( !CanAppendToStream( m_turnStreamName ) )
            {
                if ( 0 == m_blockedSince )
                    m_blockedSince = CDRNClock::NowInMicroseconds();
                break;
            }
            CDRNLockstepTurn& sealedTurn = m_turns.Push( m_sequencer.GetNextTurn() );
            added = &sealedTurn;
            m_sequencer.Seal( sealedTurn );
            m_nextReceive = m_sequencer.GetNextTurn();
            CDRNWireWriter writer( m_txBuffer );
            writer.WriteUInt8( CDRNLockstepProtocol::TURN_TURN );
            sealedTurn.Write( writer );
            isSent = AppendToStream( m_turnStreamName, m_txBuffer, writer.GetOffset() );
            if ( isSent && m_elects )
                m_history.Add( static_cast< const UInt8* >( m_txBuffer.GetConstBufferPtr() ) + 1, writer.GetOffset() - 1 );
        }
        if ( !isSent )
        {
            EndWith( DRN_LOCKSTEP_END_STREAM_BLOCKED, "a sealed turn could not be sent" );
            return true;
        }
        const CDRNLockstepTurn& turn = *added;
        m_blockedSince = 0;
        m_blockersClosed = false;
        sealedAny = true;
        TakeRosterChanges( turn );
        OnTurnArrived();
    }
    return sealedAny;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsCutOff( UInt64 now ) const
{GUCEF_TRACE;

    // whether nobody of the run was heard from in the second half of the wait, or the last second of a short one. The
    // links have echoes, so a member whose simulation hangs or is slow is heard
    UInt64 quietUs = (UInt64) m_runInfo.GetSettings().GetDropAfterMs() * 500;
    if ( quietUs < 1000000 )
        quietUs = 1000000;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNLockstepSequencer::TMemberIdVector ids;
    m_sequencer.GetMemberIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CDRNLockstepSequencerMember* member = m_sequencer.FindMember( ids[ i ] );
        if ( m_hostMemberId == ids[ i ] || ( !member->GetInfo().IsActive() && !member->IsJoining() ) )
            continue;
        CDRNPeerLinkPtr link = m_session->GetLinkToMember( member->GetInfo().GetPeerId() );
        if ( !link.IsNULL() && !link->IsClosed() && link->GetLastReceiveTime() + quietUs > now )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CheckStall( UInt64 now )
{GUCEF_TRACE;

    UInt64 stallUs = (UInt64) m_runInfo.GetSettings().GetStallEventMs() * 1000;
    UInt64 dropUs = (UInt64) m_runInfo.GetSettings().GetDropAfterMs() * 1000;
    if ( LOCKSTEPSTATE_RUNNING != m_state )
        return;

    if ( 0 != m_blockedSince )
    {
        // a subscriber of the turn stream takes nothing. Members that play are not it, or the run stalls on them soon
        if ( now - m_blockedSince >= stallUs && !m_blockersClosed )
        {
            m_blockersClosed = true;
            TDRNSessionMemberInfoVector peers;
            m_session->GetMembers( peers );
            for ( size_t i=0; i<peers.size(); ++i )
            {
                const CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peers[ i ].m_peerId );
                if ( !peers[ i ].m_isLocal && ( GUCEF_NULL == member || !member->GetInfo().IsActive() ) )
                    ClosePeer( peers[ i ].m_peerId, "it does not take the turns it subscribed to" );
            }
        }
        if ( now - m_blockedSince >= ( 0 == dropUs ? DefaultBlockedEndUs : dropUs ) )
        {
            EndWith( DRN_LOCKSTEP_END_STREAM_BLOCKED, "a member does not take the turns" );
            return;
        }
    }

    if ( !m_waiting || !m_turns.IsEmpty() || now - m_waitingSince < stallUs )
        return;
    CDRNLockstepStallInfo info;
    info.SetTurn( m_sequencer.GetNextTurn() );
    m_sequencer.GetWaitedFor( info.GetMemberIds() );
    if ( info.GetMemberIds().empty() )
        return;
    m_waitWasTold = true;
    const bool isNews = !m_stalled || m_stall.GetMemberIds() != info.GetMemberIds();
    UInt64 wordIntervalUs = (UInt64) m_ownSettings.GetLeaderStallMs() * 1000 / 3;
    if ( wordIntervalUs > StallWordIntervalUs || 0 == wordIntervalUs )
        wordIntervalUs = StallWordIntervalUs;
    const CDRNDataStream* turnStream = m_elects && now - m_stallToldAt >= wordIntervalUs ? FindOwnStream( m_turnStreamName ) : GUCEF_NULL;
    if ( isNews || ( GUCEF_NULL != turnStream && turnStream->GetBacklog() < StreamSlack / 2 ) )
    {
        CDRNWireWriter writer( m_txBuffer );
        writer.WriteUInt8( CDRNLockstepProtocol::TURN_STALL );
        writer.WriteVarUInt32( info.GetTurn() );
        writer.WriteVarUInt32( (UInt32) info.GetMemberIds().size() );
        for ( size_t i=0; i<info.GetMemberIds().size(); ++i )
            writer.WriteVarUInt32( info.GetMemberIds()[ i ] );
        if ( AppendToStream( m_turnStreamName, m_txBuffer, writer.GetOffset() ) )
        {
            m_stallToldAt = now;
            if ( isNews )
                SetStall( info );
        }
        if ( LOCKSTEPSTATE_RUNNING != m_state )
            return;
    }

    // the members of the session decide about one that is missing
    CDRNLockstepSequencer::TMemberIdVector absent;
    for ( size_t i=0; i<info.GetMemberIds().size() && m_elects; ++i )
    {
        if ( !IsAbsent( info.GetMemberIds()[ i ], now ) )
            continue;
        absent.push_back( info.GetMemberIds()[ i ] );
        m_lastAbsent[ info.GetMemberIds()[ i ] ] = now;
    }

    CDRNLockstepSequencer::TMemberIdVector dropped;
    if ( 0 != dropUs && now - m_waitingSince >= dropUs )
    {
        if ( !m_elects && !m_ownSettings.ContinuesAlone() && IsCutOff( now ) )
        {
            EndWith( DRN_LOCKSTEP_END_CUT_OFF, "no other member was heard from" );
            return;
        }
        CDRNLockstepSequencer::TMemberIdVector waitedFor;
        m_sequencer.GetWaitedFor( waitedFor );
        for ( size_t i=0; i<waitedFor.size(); ++i )
        {
            // one that was missing gets the time from when it was heard again
            TPeerTimeMap::const_iterator last = m_lastAbsent.find( waitedFor[ i ] );
            if ( last != m_lastAbsent.end() && now - (*last).second < dropUs )
                continue;
            m_sequencer.DropMember( waitedFor[ i ], DRN_LOCKSTEP_DROP_TIMEOUT );
            dropped.push_back( waitedFor[ i ] );
        }
    }
    if ( dropped.empty() )
        m_sequencer.ApplyVotes( dropped, absent );
    if ( !dropped.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The run goes on without " << (UInt32) dropped.size() << " member(s) from turn " << info.GetTurn() );
        SealTurns();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CheckDesync( void )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_RUNNING != m_state )
        return;
    if ( !m_desyncToSend )
        m_desyncToSend = m_sequencer.TakeDesync( m_desync );
    if ( !m_desyncToSend )
        return;
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::TURN_DESYNC );
    m_desync.Write( writer );
    if ( !AppendToStream( m_turnStreamName, m_txBuffer, writer.GetOffset() ) )
        return;
    m_desyncToSend = false;
    ReportDesync( m_desync );
    if ( m_runInfo.GetSettings().EndsOnDesync() && LOCKSTEPSTATE_RUNNING == m_state )
        EndWith( DRN_LOCKSTEP_END_DESYNC, "the states differ after turn " + CORE::ToString( m_desync.GetTurn() ) );
}

/*--------------------------- a change of host -----------------------------*/

bool
CDRNLockstep::IsPaused( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    return m_elects && ( m_suspended || m_resumePending );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNLockstep::NameInTerm( const CORE::CString& name, UInt32 term )
{GUCEF_TRACE;

    return name + "." + CORE::ToString( term );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::TakeStreamNamesOf( UInt32 hostPeerId )
{GUCEF_TRACE;

    SetStreamNames( CDRNLockstepProtocol::TurnStreamName, CDRNLockstepProtocol::InputStreamName );
    const CORE::CString prefix = CORE::CString( CDRNLockstepProtocol::TurnStreamName ) + ".";
    UInt32 lastTerm = 0;
    TDRNItemInfoVector items;
    m_session->GetReplicator().GetItems( items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CString& name = items[ i ].m_name;
        if ( items[ i ].m_ownerPeerId != hostPeerId || name.Length() <= prefix.Length() || 0 != name.HasSubstr( prefix, true ) )
            continue;
        const UInt32 term = CORE::StringToUInt32( name.CutChars( prefix.Length(), true ) );
        // only a name that is written the way NameInTerm() writes it
        if ( term > lastTerm && name == NameInTerm( CDRNLockstepProtocol::TurnStreamName, term ) )
        {
            lastTerm = term;
            SetStreamNames( name, NameInTerm( CDRNLockstepProtocol::InputStreamName, term ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::SetStreamNames( const CORE::CString& turnStreamName, const CORE::CString& inputStreamName )
{GUCEF_TRACE;

    m_turnStreamName = turnStreamName;
    m_inputStreamName = inputStreamName;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::WriteRunExtras( CDRNWireWriter& writer, UInt32 term ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteBool( m_ownSettings.IsEveryMemberNeeded() );
    // by member id, as in the run info
    for ( size_t i=0; i<m_runInfo.GetMembers().size(); ++i )
        m_runInfo.GetMembers()[ i ].WriteIdentity( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::ReadRunExtras( CDRNWireReader& reader, CDRNLockstepRunInfo& runInfo, UInt32& term, bool& everyMember )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) || !reader.ReadBool( everyMember ) )
        return false;
    for ( size_t i=0; i<runInfo.GetMembers().size(); ++i )
        if ( !runInfo.GetMembers()[ i ].ReadIdentity( reader ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::ReadStart( CDRNWireReader& reader, CDRNLockstepRunInfo& runInfo, UInt32& term, bool& everyMember ) const
{GUCEF_TRACE;

    return runInfo.Read( reader ) && ( !m_elects || ReadRunExtras( reader, runInfo, term, everyMember ) ) && 0 == reader.GetRemaining() &&
           0 != runInfo.GetSettings().GetInputDelayTurns();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsPeerMissing( UInt32 peerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    return m_missingPeers.end() != m_missingPeers.find( peerId ) || m_session->IsMemberMissing( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsAbsent( UInt32 memberId, UInt64 now ) const
{GUCEF_TRACE;

    const CDRNLockstepMemberInfo* member = m_runInfo.FindMember( memberId );
    if ( !m_elects || GUCEF_NULL == member )
        return false;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( !m_session->HasMember( member->GetPeerId() ) || IsPeerMissing( member->GetPeerId() ) )
        return true;
    CDRNPeerLinkPtr link = m_session->GetLinkToMember( member->GetPeerId() );
    const UInt64 echoesUs = (UInt64) m_session->GetNode().GetSettings().m_echoIntervalMs * 3000;
    return link.IsNULL() || link->IsClosed() || link->GetLastReceiveTime() + ( echoesUs > AbsentUs ? echoesUs : AbsentUs ) < now;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::GoOnWithNewHost( UInt64 now )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        if ( !m_resumePending )
            return;
    }
    // the turns that came before the change are sealed
    if ( !m_isHost )
        ReadTurns();

    TDRNLockstepEndReason endReason = DRN_LOCKSTEP_END_NONE;
    CORE::CString endText;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        if ( m_suspended )
            return;     // the new host is lost too
        const CDRNLockstepResume resume( m_resume );
        const bool isValid = m_resumeIsValid;
        m_resumePending = false;
        const CDRNLockstepMemberInfo* self = isValid && resume.HasRun() ? resume.FindMember( m_memberId ) : GUCEF_NULL;
        switch ( m_state )
        {
            case LOCKSTEPSTATE_ENDED:
            {
                if ( GUCEF_NULL != self && self->IsActive() && self->GetPeerId() == m_session->GetLocalPeerId() )
                    TellLeft( resume );
                return;
            }
            case LOCKSTEPSTATE_OPENING:
            {
                m_helloItemId = 0;
                m_deadline = now + (UInt64) m_ownSettings.GetJoinTimeoutMs() * 1000;
                return;
            }
            case LOCKSTEPSTATE_READY:
            case LOCKSTEPSTATE_LOADING:
            {
                if ( isValid && resume.HasRun() )
                {
                    JoinAgain( "another host leads the run" );
                    return;
                }
                break;
            }
            case LOCKSTEPSTATE_RUNNING:
            {
                if ( GUCEF_NULL == self )
                    break;
                if ( !self->IsActive() && !m_joinedAgain )
                {
                    endReason = DRN_LOCKSTEP_END_DROPPED;
                    endText = "the run goes on without this member";
                }
                else
                if ( !self->IsActive() || !m_history.IsInRun() || self->GetPeerId() != m_session->GetLocalPeerId() )
                {
                    JoinAgain( "this member cannot go on where the new host does" );
                    return;
                }
                else
                {
                    GoOnAsMember( resume, *self, now );
                    return;
                }
                break;
            }
            default:
                return;
        }
        if ( DRN_LOCKSTEP_END_NONE == endReason )
        {
            endReason = isValid && !resume.HasRun() ? DRN_LOCKSTEP_END_HOST_LOST : DRN_LOCKSTEP_END_PROTOCOL_ERROR;
            endText = isValid && !resume.HasRun() ? "the new leader of the session has no run" : "the new host says what cannot be";
        }
    }
    EndWith( endReason, endText );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::GoOnAsMember( const CDRNLockstepResume& resume, const CDRNLockstepMemberInfo& self, UInt64 now )
{GUCEF_TRACE;

    // under the lock of the node
    if ( m_isHost )
    {
        CDRNLockstepSequencer::TMemberIdVector ids;
        m_sequencer.GetMemberIds( ids );
        for ( size_t i=0; i<ids.size(); ++i )
            if ( m_hostMemberId != ids[ i ] )
                m_session->Unsubscribe( m_inputStreamName, m_sequencer.FindMember( ids[ i ] )->GetInfo().GetPeerId() );
        for ( size_t i=0; i<m_outgoing.size(); ++i )
            ReleaseTransfer( m_outgoing[ i ] );
        m_outgoing.clear();
    }
    DestroyOwnStream( m_isHost ? m_turnStreamName : m_inputStreamName );
    SetStreamNames( NameInTerm( CDRNLockstepProtocol::TurnStreamName, resume.GetTerm() ), NameInTerm( CDRNLockstepProtocol::InputStreamName, resume.GetTerm() ) );
    m_nextTurnStreamName = CORE::CString::Empty;

    m_hostMemberId = resume.GetHostMemberId();
    m_isHost = m_hostMemberId == m_memberId;
    m_localPeerId = m_session->GetLocalPeerId();
    m_takesTurns = !m_isHost;
    m_resumedTurn = resume.GetNextTurn();
    for ( size_t i=0; i<resume.GetMembers().size(); ++i )
    {
        const CDRNLockstepMemberInfo& info = resume.GetMembers()[ i ];
        CDRNLockstepMemberInfo* member = m_runInfo.FindMember( info.GetMemberId() );
        if ( GUCEF_NULL == member )
            continue;
        member->SetPeerId( info.GetPeerId() );
        member->SetIsActive( info.IsActive() );
        member->SetEpoch( info.GetEpoch() );
        member->SetActiveFromTurn( info.GetActiveFromTurn() );
    }
    m_epoch = self.GetEpoch();
    if ( !m_hasInput )
    {
        // the turn that takes this member in is among those still to come
        m_hasInput = true;
        m_inputFrom = self.GetActiveFromTurn();
        m_nextInput = m_inputFrom;
    }

    // the wait goes on, but the new host did not cause it
    if ( m_waiting )
    {
        m_waitedUs += now > m_waitingSince ? now - m_waitingSince : 0;
        m_waitingSince = now;
    }
    m_hostWordTime = now;
    m_leaderSuspected = false;
    m_votesSent = 0;
    m_outbox.clear();
    m_blockedSince = 0;
    m_blockersClosed = false;
    m_stallToldAt = 0;
    m_lastAbsent.clear();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Member " << m_hostMemberId << " hosts the run from turn " << m_resumedTurn << " on" );

    if ( m_isHost )
        GoOnAsHost( resume );
    else
        CreateOwnStream( m_inputStreamName, false );
    SendAgain( resume );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::GoOnAsHost( const CDRNLockstepResume& resume )
{GUCEF_TRACE;

    const CDRNDataStream* turns = FindOwnStream( m_turnStreamName );
    m_helloItemId = GUCEF_NULL == turns ? 0 : turns->GetItemId();
    m_stall = CDRNLockstepStallInfo();
    m_outsideSince.clear();
    m_nextOutsideCheck = 0;
    m_desyncToSend = false;
    m_sequencer.Resume( m_runInfo.GetSettings(), m_runInfo.GetMembers(), m_memberId, resume.GetNextTurn(), m_history.GetInputDelay(), m_desyncKnown );
    for ( size_t i=0; i<m_runInfo.GetMembers().size(); ++i )
    {
        const CDRNLockstepMemberInfo& info = m_runInfo.GetMembers()[ i ];
        CDRNLockstepSequencerMember* member = m_sequencer.FindMember( info.GetMemberId() );
        if ( GUCEF_NULL == member )
            continue;
        if ( info.GetMemberId() == m_memberId )
        {
            member->SetIsConnected( true );
            if ( CDRNLockstepProtocol::TokenSize == m_token.GetDataSize() )
                member->SetToken( static_cast< const UInt8* >( m_token.GetConstBufferPtr() ) );
            continue;
        }
        TPeerReasonMap::const_iterator gone = m_goneMembers.find( info.GetPeerId() );
        member->SetIsConnected( info.IsActive() && gone == m_goneMembers.end() && m_session->HasMember( info.GetPeerId() ) );
        if ( gone != m_goneMembers.end() )
            m_sequencer.DropMember( info.GetMemberId(), (TDRNLockstepDropReason) (*gone).second );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::SendAgain( const CDRNLockstepResume& resume )
{GUCEF_TRACE;

    // the oldest hash that is here without a gap after it
    const CDRNLockstepSettings& settings = m_runInfo.GetSettings();
    const UInt32 interval = settings.GetHashIntervalTurns();
    const UInt32 oldestRound = CDRNLockstepSequencer::GetResumeRound( settings, resume.GetNextTurn() );
    const UInt32 nextRound = 0 == interval ? 0 : m_turn / interval;
    UInt64 hash = 0;
    m_hashFrom = nextRound;
    while ( m_hashFrom > oldestRound && m_hashFrom * interval > m_inputFrom && m_sent.GetHash( m_hashFrom - 1, hash ) )
        --m_hashFrom;
    if ( 0 != interval && m_hashFrom < m_inputFrom / interval )
        m_hashFrom = m_inputFrom / interval;
    if ( m_hashFrom < oldestRound )
        m_hashFrom = oldestRound;

    if ( m_isHost )
    {
        CORE::CString whyNot;
        if ( !m_sequencer.OnResumed( m_memberId, m_epoch, m_hashFrom, whyNot ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNLockstep: The sequencer refuses the host: " << whyNot );
    }
    else
    {
        CDRNWireWriter writer( m_txBuffer );
        writer.WriteUInt8( CDRNLockstepProtocol::INPUT_RESUMED );
        writer.WriteVarUInt32( m_epoch );
        writer.WriteVarUInt32( m_hashFrom );
        SendEntry( m_txBuffer, writer.GetOffset() );
    }
    for ( UInt32 round=m_hashFrom; round<nextRound && m_sent.GetHash( round, hash ); ++round )
        SendHash( round, hash );

    // the same input for the same turns: nobody that goes on executed a turn from here on
    UInt32 turn = resume.GetNextTurn() > m_inputFrom ? resume.GetNextTurn() : m_inputFrom;
    if ( m_nextInput < turn )
        m_nextInput = turn;
    const UInt8 none = 0;
    for ( ; turn<m_nextInput; ++turn )
    {
        const CORE::CDynamicBuffer* sent = m_sent.GetInput( turn );
        if ( GUCEF_NULL == sent )
        {
            // given to the old host by this member before it lost its state: gone with that host
            m_sent.AddInput( turn, &none, sizeof( none ) );
            sent = m_sent.GetInput( turn );
        }
        if ( GUCEF_NULL != sent )
        {
            SendInput( turn, *sent, sent->GetDataSize() );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::TellLeft( const CDRNLockstepResume& resume )
{GUCEF_TRACE;

    // this member is out since before the change and the new host does not know it
    DestroyOwnStream( m_isHost ? m_turnStreamName : m_inputStreamName );
    m_isHost = false;
    SetStreamNames( NameInTerm( CDRNLockstepProtocol::TurnStreamName, resume.GetTerm() ), NameInTerm( CDRNLockstepProtocol::InputStreamName, resume.GetTerm() ) );
    if ( GUCEF_NULL == CreateOwnStream( m_inputStreamName, false ) )
        return;
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_LEAVE );
    AppendToStream( m_inputStreamName, m_txBuffer, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::JoinAgain( const CORE::CString& why )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Joining the run again at turn " << m_turn << ": " << why );
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    ReleaseTransfer( m_stateTransfer );
    for ( size_t i=0; i<m_outgoing.size(); ++i )
        ReleaseTransfer( m_outgoing[ i ] );
    m_outgoing.clear();
    if ( !m_isHost )
        m_session->Unsubscribe( m_turnStreamName, m_session->GetSequencerPeerId() );
    DestroyOwnStream( m_isHost ? m_turnStreamName : m_inputStreamName );
    DestroyOwnStream( m_nextTurnStreamName );
    m_nextTurnStreamName = CORE::CString::Empty;
    m_takesTurns = false;
    m_turnStream = GUCEF_NULL;
    m_arrivedCount = 0;
    m_history.Clear();
    m_isHost = false;

    m_state = LOCKSTEPSTATE_OPENING;
    m_helloItemId = 0;
    m_deadline = CDRNClock::NowInMicroseconds() + (UInt64) m_ownSettings.GetJoinTimeoutMs() * 1000;
    m_turns.Clear();
    m_queuedBytes = 0;
    m_nextReceive = 0;
    m_tick = 0;
    m_hasInput = false;
    m_joinedAgain = false;
    m_catchingUp = false;
    m_waiting = false;
    m_resumedTurn = 0;
    m_commands.SetDataSize( 0 );
    m_commandSizes.clear();
    m_outbox.clear();
    m_stalled = false;
    m_stall = CDRNLockstepStallInfo();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::EndWithSession( void )
{GUCEF_TRACE;

    if ( DRN_LEAVE_BY_VOTE == m_session->GetCloseReason() )
        EndWith( DRN_LOCKSTEP_END_BY_VOTE, m_session->GetCloseText() );
    else
        EndWith( DRN_LOCKSTEP_END_HOST_LOST, "the DRN session closed" );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CheckLeader( UInt64 now )
{GUCEF_TRACE;

    const UInt64 limitUs = (UInt64) m_ownSettings.GetLeaderStallMs() * 1000;
    if ( !m_elects || m_isHost || 0 == limitUs || m_leaderSuspected || !m_waiting || !m_turns.IsEmpty() || IsPaused() )
        return;
    const UInt64 since = m_hostWordTime > m_waitingSince ? m_hostWordTime : m_waitingSince;
    if ( now < since + limitUs )
        return;
    m_leaderSuspected = true;
    m_session->SuspectLeader( "no turn of the lockstep run, and no word whom it waits for" );
}

/*--------------------------- a member -------------------------------------*/

void
CDRNLockstep::SayHello( void )
{GUCEF_TRACE;

    if ( CDRNSession::SESSIONSTATE_MEMBER != m_session->GetState() || IsPaused() )
        return;
    if ( !m_session->GetSettings().m_lockstep.IsEnabled() )
    {
        EndWith( DRN_LOCKSTEP_END_REFUSED, "the session is not configured for lockstep" );
        return;
    }
    // the turns first: whatever is sealed after the host got the hello arrives
    UInt32 hostPeerId = m_session->GetSequencerPeerId();
    CDRNDataStream* turns = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_elects = m_session->GetSettings().m_leaderElection.m_enabled;
        if ( m_elects )
        {
            TakeStreamNamesOf( hostPeerId );
        }
        turns = m_session->FindStream( m_turnStreamName, hostPeerId );
    }
    if ( GUCEF_NULL == turns )
        return;     // the host has not opened the run
    if ( turns->GetItemId() == m_helloItemId )
        return;     // its answer is on its way
    m_session->Subscribe( m_turnStreamName, hostPeerId );
    if ( !turns->IsSnapshotComplete() )
        return;
    if ( GUCEF_NULL == FindOwnStream( m_inputStreamName ) && GUCEF_NULL == CreateOwnStream( m_inputStreamName, false ) )
    {
        EndWith( DRN_LOCKSTEP_END_REFUSED, "no stream for the input" );
        return;
    }

    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( m_elects ? CDRNLockstepProtocol::ElectionVersion : CDRNLockstepProtocol::Version );
    writer.WriteVarUInt32( turns->GetItemId() );
    writer.WriteString( m_ownSettings.GetContentId() );
    writer.WriteString( m_name );
    writer.WriteSizedBytes( m_token.GetConstBufferPtr(), m_token.GetDataSize() );
    if ( SendMessage( hostPeerId, DRN_LOCKSTEP_HELLO, writer.GetOffset() ) )
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_helloItemId = turns->GetItemId();
        m_localPeerId = m_session->GetLocalPeerId();
        m_turnStream = turns;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnWelcome( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 turnItemId = 0;
    const UInt8* token = GUCEF_NULL;
    UInt32 tokenSize = 0;
    if ( reader.ReadVarUInt32( turnItemId ) && turnItemId != m_helloItemId )
        return;     // the answer of a run the host closed since
    if ( LOCKSTEPSTATE_OPENING != m_state || GUCEF_NULL == m_turnStream || !reader.ReadVarUInt32( m_memberId ) || m_memberId < 1 ||
         ( !m_elects && CDRNLockstepProtocol::HostMemberId == m_memberId ) || m_memberId > CDRNLockstepProtocol::MaxMembers ||
         !reader.ReadSizedBytes( token, tokenSize ) || ( CDRNLockstepProtocol::TokenSize != tokenSize && ( !m_elects || tokenSize > 0 ) ) ||
         !m_runInfo.GetSettings().Read( reader ) || 0 != reader.GetRemaining() || m_memberId > m_runInfo.GetSettings().GetMaxMembers() )
    {
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a welcome of the host that cannot be" );
        return;
    }
    if ( tokenSize > 0 )
    {
        m_token.Clear();
        m_token.CopyFrom( 0, tokenSize, token );
    }
    m_deadline = 0;
    m_state = LOCKSTEPSTATE_READY;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    m_takesTurns = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnRefused( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 turnItemId = 0;
    UInt8 code = 0;
    CORE::CString text;
    if ( reader.ReadVarUInt32( turnItemId ) && turnItemId != m_helloItemId )
        return;     // the answer of a run the host closed since
    if ( !reader.ReadUInt8( code ) || !CDRNLockstepProtocol::ReadBoundedString( reader, text, CDRNLockstepProtocol::MaxMessageBytes ) )
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a refusal of the host that cannot be read" );
    else
        EndWith( DRN_LOCKSTEP_END_REFUSED, text );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ReadTurns( void )
{GUCEF_TRACE;

    // before the welcome nothing is taken off the stream: it holds the limits of what comes
    if ( LOCKSTEPSTATE_READY != m_state && LOCKSTEPSTATE_LOADING != m_state && LOCKSTEPSTATE_RUNNING != m_state )
        return;
    bool gone = false;
    UInt32 count = 0;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        gone = TakeEntries();
        m_entries.swap( m_arrived );
        count = m_arrivedCount;
        m_arrivedCount = 0;
    }
    if ( count > 0 )
    {
        m_hostWordTime = CDRNClock::NowInMicroseconds();
        m_leaderSuspected = false;
    }
    for ( UInt32 i=0; i<count && LOCKSTEPSTATE_ENDED != m_state; ++i )
    {
        if ( !OnTurnEntry( m_entries[ i ] ) && LOCKSTEPSTATE_ENDED != m_state )
            EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "an entry of the host that cannot be" );
    }
    if ( LOCKSTEPSTATE_ENDED == m_state )
        return;
    if ( gone )
    {
        if ( IsSessionClosed() )
            EndWithSession();
        else
            EndWith( DRN_LOCKSTEP_END_BY_HOST, "the host closed the run" );
        return;
    }
    if ( m_elects && !IsPaused() )
    {
        // the turns of the new host show whether this member went on apart
        bool isApart = false;
        {
            MT::CScopeMutex lock( m_session->GetNode().GetLock() );
            isApart = m_history.HasDiverged();
        }
        if ( isApart )
            JoinAgain( "this member has other turns than the host" );
        else
        if ( m_session->GetLocalPeerId() != m_localPeerId )
            JoinAgain( "this member came back into the session as another peer" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::TakeEntries( void )
{GUCEF_TRACE;

    // under the lock of the node. While the session has no leader the old host may go on: it does not count
    if ( !m_takesTurns || ( m_elects && ( m_suspended || m_resumePending ) ) )
        return false;
    const UInt32 hostPeerId = m_session->GetSequencerPeerId();
    if ( GUCEF_NULL == m_turnStream )
    {
        m_turnStream = m_session->FindStream( m_turnStreamName, hostPeerId );
        if ( GUCEF_NULL == m_turnStream )
            return false;
        m_session->Subscribe( m_turnStreamName, hostPeerId );
    }
    // asked first: what came before the stream went away is there to be read
    bool gone = m_turnStream->IsRemoved();
    for ( ;; )
    {
        if ( m_arrivedCount == m_arrived.size() )
            m_arrived.push_back( CORE::CDynamicBuffer() );
        if ( !m_turnStream->ReadNextEntry( m_arrived[ m_arrivedCount ] ) )
            break;
        if ( m_elects )
            NoteEntry( m_arrived[ m_arrivedCount ] );
        ++m_arrivedCount;
    }
    if ( gone && m_elects && !IsSessionClosed() && ( !m_session->HasMember( hostPeerId ) || IsPeerMissing( hostPeerId ) || m_session->GetLinkToMember( hostPeerId ).IsNULL() ) )
        gone = false;   // the host is lost, not the run
    return gone;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::NoteEntry( const CORE::CDynamicBuffer& entry )
{GUCEF_TRACE;

    // what a new host needs has to be known when the leader is lost, not at the next Update()
    CDRNWireReader reader( entry );
    UInt8 type = 0;
    if ( !reader.ReadUInt8( type ) )
        return;
    if ( CDRNLockstepProtocol::TURN_TURN == type )
        m_history.Add( reader.GetCurrentPtr(), reader.GetRemaining() );
    else
    if ( CDRNLockstepProtocol::TURN_END == type )
        m_history.Clear();
    else
    if ( CDRNLockstepProtocol::TURN_START == type )
    {
        CDRNLockstepRunInfo runInfo;
        UInt32 term = 0;
        bool everyMember = true;
        if ( !ReadStart( reader, runInfo, term, everyMember ) )
            return;
        UInt8 digest[ CORE::CSha256::DigestSize ];
        CORE::CSha256::Hash( entry.GetConstBufferPtr(), entry.GetDataSize(), digest );
        m_history.Begin( runInfo, m_memberId, m_hostMemberId, term, 0, digest, runInfo.GetSettings().GetInputDelayTurns() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnTurnEntry( const CORE::CDynamicBuffer& entry )
{GUCEF_TRACE;

    CDRNWireReader reader( entry );
    UInt8 type = 0;
    if ( !reader.ReadUInt8( type ) )
        return false;
    switch ( type )
    {
        case CDRNLockstepProtocol::TURN_START:
        {
            if ( LOCKSTEPSTATE_READY != m_state )
                return false;
            OnStart( reader );
            return true;
        }
        case CDRNLockstepProtocol::TURN_TURN:
        {
            // a member that joined again has the turns from before its state for nothing, up to when the state is offered
            bool loading = LOCKSTEPSTATE_RUNNING != m_state;
            if ( m_turns.GetCount() >= m_ownSettings.GetMaxCatchUpTurns() || m_queuedBytes > m_ownSettings.GetMaxStateBytes() )
            {
                EndWith( DRN_LOCKSTEP_END_STATE_FAILED, "too many turns wait" );
                return true;
            }
            CDRNLockstepTurn& turn = m_turns.Push( 0 );
            if ( !turn.Read( reader, m_runInfo.GetSettings() ) )
                return false;
            UInt32 number = turn.GetTurn();
            if ( loading && m_turns.GetCount() > 1 && number != m_nextReceive )
            {
                // what lay in the stream from an earlier membership over the same DRN session: only the later turns matter
                CDRNLockstepTurn first( turn );
                m_turns.Clear();
                m_queuedBytes = 0;
                m_turns.Push( 0 ) = first;
            }
            if ( !loading && number != m_nextReceive )
            {
                m_turns.PopBack();
                return number < m_nextReceive && ( m_joinedAgain || number < m_resumedTurn );
            }
            const CDRNLockstepTurn& taken = m_turns.Get( m_turns.GetCount() - 1 );
            m_queuedBytes += taken.GetCommandBytes();
            m_nextReceive = number + 1;
            if ( !loading )
            {
                TakeRosterChanges( taken );
                if ( LOCKSTEPSTATE_RUNNING == m_state && m_hasInput && number >= m_inputFrom && !m_sent.IsInTurn( taken, m_memberId ) )
                {
                    EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "turn " + CORE::ToString( number ) + " has not the commands this member gave for it" );
                    return true;
                }
                OnTurnArrived();
            }
            return true;
        }
        case CDRNLockstepProtocol::TURN_STALL:
        {
            CDRNLockstepStallInfo info;
            UInt32 turn = 0;
            UInt32 count = 0;
            if ( !reader.ReadVarUInt32( turn ) || !reader.ReadVarUInt32( count ) || count < 1 || count > m_runInfo.GetSettings().GetMaxMembers() )
                return false;
            info.SetTurn( turn );
            for ( UInt32 i=0; i<count; ++i )
            {
                UInt32 memberId = 0;
                if ( !reader.ReadVarUInt32( memberId ) || memberId < 1 || memberId > m_runInfo.GetSettings().GetMaxMembers() )
                    return false;
                info.GetMemberIds().push_back( memberId );
            }
            if ( 0 != reader.GetRemaining() )
                return false;
            if ( LOCKSTEPSTATE_RUNNING == m_state && info.GetTurn() == m_nextReceive )
            {
                m_waitWasTold = true;
                if ( !m_stalled || m_stall.GetMemberIds() != info.GetMemberIds() )
                    SetStall( info );
            }
            return true;
        }
        case CDRNLockstepProtocol::TURN_DESYNC:
        {
            CDRNLockstepDesyncInfo desync;
            if ( !desync.Read( reader ) )
                return false;
            if ( m_desyncKnown )
                return m_elects;    // a new host can find the difference that the old one told
            // a member that did not get its state yet has no part in it
            if ( LOCKSTEPSTATE_RUNNING == m_state )
                ReportDesync( desync );
            return true;
        }
        case CDRNLockstepProtocol::TURN_END:
        {
            UInt8 reason = 0;
            if ( !reader.ReadUInt8( reason ) )
                return false;
            if ( DRN_LOCKSTEP_END_DESYNC == reason )
                EndWith( DRN_LOCKSTEP_END_DESYNC, "the states differ" );
            else
                EndWith( DRN_LOCKSTEP_END_BY_HOST, "the host ended the run" );
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnStart( CDRNWireReader& reader )
{GUCEF_TRACE;

    const CDRNLockstepMemberInfo* self = GUCEF_NULL;
    UInt32 term = 0;
    bool everyMember = m_ownSettings.IsEveryMemberNeeded();
    if ( ReadStart( reader, m_runInfo, term, everyMember ) )
        self = m_runInfo.FindMember( m_memberId );
    if ( GUCEF_NULL == self || !self->IsActive() || self->GetPeerId() != m_session->GetLocalPeerId() || 0 == m_runInfo.GetSettings().GetInputDelayTurns() )
    {
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a start of the host that cannot be" );
        return;
    }
    m_ownSettings.SetIsEveryMemberNeeded( everyMember );
    m_nextReceive = 0;
    BeginRunning();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::LoadState( const CORE::CDynamicBuffer& blob )
{GUCEF_TRACE;

    m_deadline = 0;
    CDRNWireReader reader( blob );
    UInt8 version = 0;
    UInt32 inputFrom = 0;
    UInt32 turn = 0;
    UInt64 hostHash = 0;
    UInt32 inputDelay = 0;
    UInt32 count = 0;
    UInt32 term = 0;
    UInt32 epoch = 0;
    bool isActive = false;
    bool everyMember = m_ownSettings.IsEveryMemberNeeded();
    const UInt8* digest = GUCEF_NULL;
    bool ok = reader.ReadUInt8( version ) && ( m_elects ? ElectionStateBlobVersion : StateBlobVersion ) == version && m_runInfo.Read( reader );
    if ( m_elects )
    {
        ok = ok && ReadRunExtras( reader, m_runInfo, term, everyMember ) && reader.ReadVarUInt32( m_hostMemberId ) && m_hostMemberId != m_memberId &&
             GUCEF_NULL != m_runInfo.FindMember( m_hostMemberId ) && reader.GetRemaining() >= CORE::CSha256::DigestSize;
        digest = reader.GetCurrentPtr();
        ok = ok && reader.SkipBytes( CORE::CSha256::DigestSize ) && reader.ReadVarUInt32( epoch ) && reader.ReadBool( isActive );
    }
    ok = ok && reader.ReadVarUInt32( inputFrom ) &&
              reader.ReadVarUInt32( turn ) && reader.ReadUInt64( hostHash ) && reader.ReadVarUInt32( inputDelay ) && inputDelay >= 1 &&
              inputDelay <= m_runInfo.GetSettings().GetMaxInputDelayTurns() && reader.ReadVarUInt32( count ) && count <= m_runInfo.GetSettings().GetMaxInputDelayTurns() + 1;
    const CDRNLockstepMemberInfo* self = ok ? m_runInfo.FindMember( m_memberId ) : GUCEF_NULL;
    ok = ok && GUCEF_NULL != self;

    // the turns sealed since the state, then what the stream brought after those
    CDRNLockstepTurnQueue turns;
    UInt32 firstStreamed = m_turns.IsEmpty() ? GUCEF_UINT32MAX : m_turns.Get( 0 ).GetTurn();
    for ( UInt32 i=0; ok && i<count; ++i )
    {
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        ok = reader.ReadSizedBytes( data, size );
        CDRNWireReader turnReader( data, ok ? size : 0 );
        ok = ok && turns.Push( 0 ).Read( turnReader, m_runInfo.GetSettings() ) && turns.Get( i ).GetTurn() == turn + i;
    }
    UInt32 sealedTurns = turn + count;
    if ( GUCEF_UINT32MAX != firstStreamed && firstStreamed > sealedTurns )
        ok = false;
    CORE::CDynamicBuffer state;
    ok = ok && reader.ReadSizedBytes( state ) && 0 == reader.GetRemaining();
    if ( !ok )
    {
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a state of the host that cannot be" );
        return;
    }
    if ( m_elects )
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        if ( m_suspended || m_resumePending )
            return;     // the state of a host that is gone: this member joins again with the next one
        m_history.Begin( m_runInfo, m_memberId, m_hostMemberId, term, turn, digest, inputDelay );
        CORE::CDynamicBuffer encoded;
        for ( UInt32 i=0; i<turns.GetCount(); ++i )
        {
            CDRNWireWriter turnWriter( encoded );
            turns.Get( i ).Write( turnWriter );
            m_history.Add( static_cast< const UInt8* >( encoded.GetConstBufferPtr() ), turnWriter.GetOffset() );
        }
        for ( UInt32 i=0; i<m_turns.GetCount(); ++i )
        {
            CDRNWireWriter turnWriter( encoded );
            m_turns.Get( i ).Write( turnWriter );
            m_history.Add( static_cast< const UInt8* >( encoded.GetConstBufferPtr() ), turnWriter.GetOffset() );
        }
        // the ones Update() did not get to yet
        for ( UInt32 i=0; i<m_arrivedCount; ++i )
            if ( m_arrived[ i ].GetDataSize() > 1 && CDRNLockstepProtocol::TURN_TURN == static_cast< const UInt8* >( m_arrived[ i ].GetConstBufferPtr() )[ 0 ] )
                m_history.Add( static_cast< const UInt8* >( m_arrived[ i ].GetConstBufferPtr() ) + 1, m_arrived[ i ].GetDataSize() - 1 );
    }

    m_ownSettings.SetIsEveryMemberNeeded( everyMember );
    m_epoch = m_elects ? epoch : self->GetEpoch();
    m_hasInput = m_elects ? isActive : self->IsActive();
    m_hashFrom = 0;
    m_resumedTurn = 0;
    m_sent.Reset( m_runInfo.GetSettings() );
    m_inputFrom = inputFrom;
    m_nextInput = inputFrom;
    m_inputDelay = inputDelay;
    m_log.Begin( m_runInfo, m_ownSettings.GetMaxLogBytes() );
    m_log.SetStartState( turn, state );
    if ( !m_client->BeginLockstepRun( m_runInfo ) || !m_client->LoadLockstepState( state ) )
    {
        EndWith( DRN_LOCKSTEP_END_STATE_FAILED, "the application does not take the state" );
        return;
    }
    UInt64 hash = m_client->GetLockstepStateHash();
    if ( hash != hostHash )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The state before turn " << turn << " has another hash after loading it than it had on the host" );

    m_state = LOCKSTEPSTATE_RUNNING;
    m_turn = turn;
    m_tick = 0;
    m_joinedAgain = true;
    m_catchingUp = true;
    m_toldProgress = turn;
    m_tickDue = CDRNClock::NowInMicroseconds();

    // the roster of the state counts up to the turns that came with it, the changes in later ones follow
    CDRNLockstepTurnQueue streamed;
    for ( UInt32 i=0; i<m_turns.GetCount(); ++i )
        if ( m_turns.Get( i ).GetTurn() >= sealedTurns )
            streamed.Push( 0 ) = m_turns.Get( i );
    m_turns.Clear();
    m_queuedBytes = 0;
    for ( UInt32 i=0; i<turns.GetCount(); ++i )
        m_turns.Push( 0 ) = turns.Get( i );
    for ( UInt32 i=0; i<streamed.GetCount(); ++i )
    {
        m_turns.Push( 0 ) = streamed.Get( i );
        TakeRosterChanges( streamed.Get( i ) );
    }
    for ( UInt32 i=0; i<m_turns.GetCount(); ++i )
        m_queuedBytes += m_turns.Get( i ).GetCommandBytes();
    m_nextReceive = turn + m_turns.GetCount();

    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_LOADED );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( turn );
    writer.WriteUInt64( hash );
    SendEntry( m_txBuffer, writer.GetOffset() );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Back in the run at turn " << turn << ", " << m_turns.GetCount() << " turns to catch up" );
    NotifyObservers( StartedEvent );
    SendInputs();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::SendProgress( void )
{GUCEF_TRACE;

    if ( !m_joinedAgain || m_hasInput || m_turn <= m_toldProgress || !m_outbox.empty() || !CanAppendToStream( m_inputStreamName ) )
        return;
    m_toldProgress = m_turn;
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_PROGRESS );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( m_turn );
    SendEntry( m_txBuffer, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::FlushOutbox( void )
{GUCEF_TRACE;

    size_t sent = 0;
    while ( sent < m_outbox.size() && AppendToStream( m_inputStreamName, m_outbox[ sent ], m_outbox[ sent ].GetDataSize() ) )
        ++sent;
    if ( sent > 0 )
        m_outbox.erase( m_outbox.begin(), m_outbox.begin() + sent );
    return m_outbox.empty();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendEntry( const CORE::CDynamicBuffer& entry, UInt32 size )
{GUCEF_TRACE;

    if ( FlushOutbox() && AppendToStream( m_inputStreamName, entry, size ) )
        return true;
    m_outbox.push_back( CORE::CDynamicBuffer() );
    m_outbox.back().CopyFrom( 0, size, entry.GetConstBufferPtr() );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::CheckSilence( UInt64 now )
{GUCEF_TRACE;

    // a host that lives tells after stallEventMs whom it waits for: twice that leaves time for its word to get here
    if ( !m_waiting || !m_turns.IsEmpty() || m_stalled || now - m_waitingSince < (UInt64) m_runInfo.GetSettings().GetStallEventMs() * 2000 )
        return;
    CDRNLockstepStallInfo info;
    info.SetTurn( m_nextReceive );
    if ( IsPaused() )
    {
        // nobody orders the turns: the members the session misses are what the run waits for
        for ( size_t i=0; i<m_runInfo.GetMembers().size(); ++i )
        {
            const CDRNLockstepMemberInfo& member = m_runInfo.GetMembers()[ i ];
            if ( member.IsActive() && member.GetMemberId() != m_memberId && ( !m_session->HasMember( member.GetPeerId() ) || IsPeerMissing( member.GetPeerId() ) ) )
                info.GetMemberIds().push_back( member.GetMemberId() );
        }
    }
    if ( info.GetMemberIds().empty() )
        info.GetMemberIds().push_back( m_hostMemberId );
    m_waitWasTold = true;
    SetStall( info );
}

/*--------------------------- every member ---------------------------------*/

bool
CDRNLockstep::ExecuteTurns( UInt64 now )
{GUCEF_TRACE;

    const UInt64 tickUs = m_runInfo.GetSettings().GetTickIntervalUs();
    const UInt32 ticksPerTurn = m_runInfo.GetSettings().GetTicksPerTurn();
    UInt32 budget = m_ownSettings.GetCatchUpTurnsPerUpdate();
    bool executedAny = false;
    while ( LOCKSTEPSTATE_RUNNING == m_state && budget > 0 )
    {
        bool paced = tickUs > 0 && !m_catchingUp;
        if ( paced && now < m_tickDue )
            break;
        if ( 0 == m_tick )
        {
            if ( m_isHost )
                ServeStates();
            if ( m_turns.IsEmpty() )
            {
                if ( m_catchingUp )
                {
                    m_catchingUp = false;
                    m_tickDue = now;
                }
                if ( !m_waiting )
                {
                    m_waiting = true;
                    m_waitingSince = tickUs > 0 ? m_tickDue : now;
                    m_waitWasTold = false;
                }
                break;
            }
            BeginTurn( m_turns.Get( 0 ), now );
            if ( LOCKSTEPSTATE_RUNNING != m_state )
                break;
        }
        m_client->SimulateLockstepTick( m_turns.Get( 0 ), m_tick );
        ++m_tick;
        if ( paced )
            m_tickDue += tickUs;
        if ( m_tick >= ticksPerTurn )
        {
            FinishTurn( now );
            executedAny = true;
            --budget;
        }
    }

    if ( tickUs > 0 && !m_catchingUp && !m_waiting )
    {
        // a member that cannot keep up does not collect a debt it can never pay
        UInt64 slack = m_inputDelay * m_runInfo.GetSettings().GetTurnIntervalUs();
        if ( slack < MinClockSlackUs )
            slack = MinClockSlackUs;
        if ( now > m_tickDue + slack )
            m_tickDue = now - slack;
    }
    return executedAny;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::BeginTurn( const CDRNLockstepTurn& turn, UInt64 now )
{GUCEF_TRACE;

    m_turnWaitedUs = 0;
    m_turnSpare = m_turns.GetCount() - 1;
    if ( m_waiting )
    {
        UInt64 waited = now > m_waitingSince ? now - m_waitingSince : 0;
        m_waitedUs += waited;
        if ( !m_waitWasTold )
            m_turnWaitedUs = waited;
        m_waiting = false;
        m_windowWaited = true;
        // the clock of this member waited too
        m_tickDue = now;
    }

    const UInt64 turnUs = m_runInfo.GetSettings().GetTurnIntervalUs();
    if ( !m_isHost && turnUs > 0 && !m_catchingUp )
    {
        // the host's clock is that of the run: turns that always lie ready show that this member runs behind it
        if ( m_turnSpare < m_windowMinSpare )
            m_windowMinSpare = m_turnSpare;
        if ( 0 == m_windowStart )
            m_windowStart = now;
        if ( now - m_windowStart >= (UInt64) m_runInfo.GetSettings().GetAdaptWindowMs() * 1000 )
        {
            if ( !m_windowWaited && m_windowMinSpare >= 2 )
                m_tickDue -= ( m_windowMinSpare - 1 ) * turnUs;
            m_windowStart = now;
            m_windowMinSpare = GUCEF_UINT32MAX;
            m_windowWaited = false;
        }
    }

    for ( UInt32 i=0; i<turn.GetRosterChangeCount() && LOCKSTEPSTATE_RUNNING == m_state; ++i )
    {
        const CDRNLockstepRosterChange& change = turn.GetRosterChange( i );
        if ( CDRNLockstepRosterChange::KIND_DROPPED == change.GetKind() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Without member " << change.GetMemberId() << " from turn " << turn.GetTurn() << " on: " << CDRNLockstepProtocol::DropReasonToString( change.GetReason() ) );
            NotifyUInt32( MemberDroppedEvent, change.GetMemberId() );
        }
        else
        if ( CDRNLockstepRosterChange::KIND_ADDED == change.GetKind() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: With member " << change.GetMemberId() << " again from turn " << change.GetActiveFromTurn() << " on" );
            NotifyUInt32( MemberAddedEvent, change.GetMemberId() );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::FinishTurn( UInt64 now )
{GUCEF_TRACE;

    const CDRNLockstepTurn& turn = m_turns.Get( 0 );
    UInt32 number = turn.GetTurn();
    UInt32 newDelay = turn.GetNewInputDelay();
    UInt32 bytes = turn.GetCommandBytes();
    m_queuedBytes = m_queuedBytes > bytes ? m_queuedBytes - bytes : 0;
    m_log.AddTurn( turn );
    m_turns.Pop();
    m_tick = 0;
    m_turn = number + 1;
    if ( m_joinedAgain && m_hasInput && m_turn > m_inputFrom )
        m_joinedAgain = false;

    UInt32 interval = m_runInfo.GetSettings().GetHashIntervalTurns();
    if ( interval > 0 && 0 == m_turn % interval )
    {
        UInt64 hash = m_client->GetLockstepStateHash();
        m_log.AddHash( hash );
        const UInt32 round = m_turn / interval - 1;
        m_sent.AddHash( round, hash );
        if ( m_hasInput && number >= m_inputFrom && round >= m_hashFrom )
            SendHash( round, hash );
    }

    if ( 0 != newDelay && newDelay != m_inputDelay )
    {
        m_inputDelay = newDelay;
        NotifyUInt32( InputDelayChangedEvent, newDelay );
    }
    if ( LOCKSTEPSTATE_RUNNING != m_state )
        return;
    SendInputs();
    if ( m_isHost )
        m_sequencer.OnTurnExecuted( number, m_turnSpare, m_turnWaitedUs, now );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendHash( UInt32 round, UInt64 hash )
{GUCEF_TRACE;

    const UInt32 turn = ( round + 1 ) * m_runInfo.GetSettings().GetHashIntervalTurns() - 1;
    if ( m_isHost )
    {
        CORE::CString whyNot;
        if ( m_sequencer.OnHash( m_memberId, m_epoch, turn, hash, whyNot ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNLockstep: The sequencer refuses the hash of the host: " << whyNot );
        return false;
    }
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_HASH );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( turn );
    writer.WriteUInt64( hash );
    return SendEntry( m_txBuffer, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendInput( UInt32 turn, const CORE::CDynamicBuffer& body, UInt32 size )
{GUCEF_TRACE;

    if ( m_isHost )
    {
        CORE::CString whyNot;
        if ( m_sequencer.OnInput( m_memberId, m_epoch, turn, static_cast< const UInt8* >( body.GetConstBufferPtr() ), size, whyNot ) )
            return true;
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "the input of the host is refused: " + whyNot );
        return false;
    }
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_COMMANDS );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( turn );
    writer.WriteBytes( body.GetConstBufferPtr(), size );
    return AppendToStream( m_inputStreamName, m_txBuffer, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::SendInputs( void )
{GUCEF_TRACE;

    const CDRNLockstepSettings& settings = m_runInfo.GetSettings();
    while ( LOCKSTEPSTATE_RUNNING == m_state && m_hasInput && m_nextInput < m_turn + m_inputDelay )
    {
        if ( !m_isHost && ( !FlushOutbox() || !CanAppendToStream( m_inputStreamName ) ) )
            return;

        // as many of the commands that wait as fit
        UInt32 count = 0;
        UInt32 encodedSize = 5;
        UInt32 bytes = 0;
        while ( count < m_commandSizes.size() && count < settings.GetMaxCommandsPerTurn() )
        {
            UInt32 size = m_commandSizes[ count ];
            if ( encodedSize + size + 5 > settings.GetMaxInputBytes() )
                break;
            encodedSize += size + 5;
            bytes += size;
            ++count;
        }
        CDRNWireWriter body( m_commandBuffer );
        body.WriteVarUInt32( count );
        UInt32 offset = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            body.WriteSizedBytes( static_cast< const UInt8* >( m_commands.GetConstBufferPtr() ) + offset, m_commandSizes[ i ] );
            offset += m_commandSizes[ i ];
        }

        // kept first: the turn can be back before anything else is done here
        m_sent.AddInput( m_nextInput, static_cast< const UInt8* >( m_commandBuffer.GetConstBufferPtr() ), body.GetOffset() );
        if ( !SendInput( m_nextInput, m_commandBuffer, body.GetOffset() ) )
            return;
        ++m_nextInput;

        if ( count > 0 )
        {
            UInt32 left = m_commands.GetDataSize() - bytes;
            if ( left > 0 )
            {
                UInt8* data = static_cast< UInt8* >( m_commands.GetBufferPtr() );
                memmove( data, data + bytes, left );
            }
            m_commands.SetDataSize( left );
            m_commandSizes.erase( m_commandSizes.begin(), m_commandSizes.begin() + count );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IssueCommand( const void* data, UInt32 size )
{GUCEF_TRACE;

    const CDRNLockstepSettings& settings = m_runInfo.GetSettings();
    if ( LOCKSTEPSTATE_RUNNING != m_state || !m_hasInput || GUCEF_NULL == data || 0 == size || size > settings.GetMaxCommandBytes() ||
         m_commandSizes.size() >= (size_t) settings.GetMaxCommandsPerTurn() * WaitingInputTurns ||
         (UInt64) m_commands.GetDataSize() + size > (UInt64) settings.GetMaxInputBytes() * WaitingInputTurns )
        return false;
    m_commands.CopyFrom( m_commands.GetDataSize(), size, data );
    m_commandSizes.push_back( size );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::TakeRosterChanges( const CDRNLockstepTurn& turn )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<turn.GetRosterChangeCount(); ++i )
    {
        const CDRNLockstepRosterChange& change = turn.GetRosterChange( i );
        CDRNLockstepMemberInfo* member = m_runInfo.FindMember( change.GetMemberId() );
        if ( GUCEF_NULL == member )
            continue;
        change.ApplyTo( *member );

        // the new host said what is true for this member after the turns before its first
        if ( change.GetMemberId() != m_memberId || m_isHost || turn.GetTurn() < m_resumedTurn )
            continue;
        if ( CDRNLockstepRosterChange::KIND_ADDED == change.GetKind() && change.GetEpoch() > m_epoch )
        {
            m_epoch = change.GetEpoch();
            m_hasInput = true;
            m_inputFrom = change.GetActiveFromTurn();
            m_nextInput = change.GetActiveFromTurn();
        }
        else
        if ( CDRNLockstepRosterChange::KIND_DROPPED == change.GetKind() )
        {
            m_hasInput = false;
            // a member on its way back is told how to go on when it is close; any other is out
            if ( !m_joinedAgain )
            {
                EndWith( DRN_LOCKSTEP_END_DROPPED, CORE::CString( "the run goes on without this member: " ) + CDRNLockstepProtocol::DropReasonToString( change.GetReason() ) );
                return;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnTurnArrived( void )
{GUCEF_TRACE;

    m_votesSent = 0;
    if ( !m_stalled )
        return;
    m_stalled = false;
    m_stall = CDRNLockstepStallInfo();
    NotifyObservers( ResumedEvent );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::SetStall( const CDRNLockstepStallInfo& info )
{GUCEF_TRACE;

    m_stalled = true;
    m_stall = info;
    CORE::CString who;
    for ( size_t i=0; i<info.GetMemberIds().size(); ++i )
        who += ( 0 == i ? "" : ", " ) + CORE::ToString( info.GetMemberIds()[ i ] );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Turn " << info.GetTurn() << " waits for member " << who );
    CDRNLockstepStallEventData eventData( info );
    NotifyObservers( StalledEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Vote( UInt32 memberId, bool goOn )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_RUNNING != m_state || !m_stalled || !m_hasInput || memberId == m_memberId || m_hostMemberId == memberId ||
         !m_stall.Has( memberId ) || m_votesSent >= CDRNLockstepProtocol::MaxVotesPerStall / 2 )
        return false;
    const CDRNLockstepMemberInfo* about = m_runInfo.FindMember( memberId );
    if ( m_elects && GUCEF_NULL != about && ( IsPeerMissing( about->GetPeerId() ) || ( m_isHost && IsAbsent( memberId, CDRNClock::NowInMicroseconds() ) ) ) )
        return false;
    ++m_votesSent;
    if ( m_isHost )
    {
        CORE::CString whyNot;
        return m_sequencer.OnVote( m_memberId, memberId, goOn, whyNot );
    }
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteUInt8( CDRNLockstepProtocol::INPUT_VOTE );
    writer.WriteVarUInt32( memberId );
    writer.WriteBool( goOn );
    SendEntry( m_txBuffer, writer.GetOffset() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::DropMember( UInt32 memberId )
{GUCEF_TRACE;

    return m_isHost && LOCKSTEPSTATE_RUNNING == m_state && !IsPaused() && !IsAbsent( memberId, CDRNClock::NowInMicroseconds() ) && m_sequencer.DropMember( memberId, DRN_LOCKSTEP_DROP_BY_HOST );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::Leave( void )
{GUCEF_TRACE;

    if ( m_isHost )
    {
        End();
        return;
    }
    if ( LOCKSTEPSTATE_CLOSED != m_state && LOCKSTEPSTATE_ENDED != m_state )
        EndWith( DRN_LOCKSTEP_END_LEFT, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::End( void )
{GUCEF_TRACE;

    if ( m_isHost && LOCKSTEPSTATE_CLOSED != m_state && LOCKSTEPSTATE_ENDED != m_state )
        EndWith( DRN_LOCKSTEP_END_BY_HOST, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::EndWith( TDRNLockstepEndReason reason, const CORE::CString& text )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_ENDED == m_state )
        return;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Ended at turn " << m_turn << ": " << CDRNLockstepProtocol::EndReasonToString( reason ) << " " << text );
    bool wasIn = LOCKSTEPSTATE_OPENING != m_state;
    m_state = LOCKSTEPSTATE_ENDED;
    m_endReason = reason;
    m_endText = text;
    m_deadline = 0;
    m_stalled = false;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_takesTurns = false;
        m_history.Clear();
        m_takeOver.Clear();
        m_askedSince = 0;
    }
    if ( !IsSessionClosed() )
    {
        CDRNWireWriter writer( m_txBuffer );
        if ( m_isHost )
        {
            writer.WriteUInt8( CDRNLockstepProtocol::TURN_END );
            writer.WriteUInt8( (UInt8) reason );
            AppendToStream( m_turnStreamName, m_txBuffer, writer.GetOffset() );
        }
        else
        if ( wasIn && DRN_LOCKSTEP_END_BY_HOST != reason && DRN_LOCKSTEP_END_DESYNC != reason && DRN_LOCKSTEP_END_DROPPED != reason )
        {
            // the others need not wait for a member that knows it is out
            writer.WriteUInt8( CDRNLockstepProtocol::INPUT_LEAVE );
            FlushOutbox();
            AppendToStream( m_inputStreamName, m_txBuffer, writer.GetOffset() );
        }
        // a stream nobody reads would hold up the host
        if ( !m_isHost )
            m_session->Unsubscribe( m_turnStreamName, m_session->GetSequencerPeerId() );
    }
    NotifyUInt32( EndedEvent, (UInt32) reason );
}

/*--------------------------- desync and transfers --------------------------*/

void
CDRNLockstep::ReportDesync( const CDRNLockstepDesyncInfo& desync )
{GUCEF_TRACE;

    m_desyncKnown = true;
    CDRNLockstepDesyncInfo::TMemberIdVector differing;
    desync.GetDifferingMembers( differing );
    CORE::CString who;
    for ( size_t i=0; i<differing.size(); ++i )
        who += ( 0 == i ? "" : ", " ) + CORE::ToString( differing[ i ] );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The states differ after turn " << desync.GetTurn() << ", member " << who << " is not where most are" );
    OfferLogs();
    CDRNLockstepDesyncEventData eventData( desync );
    NotifyObservers( DesyncEvent, &eventData );
    NotifyUInt32( MemberLogEvent, m_memberId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OfferLogs( void )
{GUCEF_TRACE;

    CORE::CDynamicBuffer diagnostics;
    m_client->WriteLockstepDiagnostics( diagnostics );
    m_log.SetDiagnostics( diagnostics );
    CORE::CDynamicBuffer buffer;
    m_log.SaveToBuffer( buffer );
    for ( size_t i=0; i<m_runInfo.GetMembers().size(); ++i )
    {
        const CDRNLockstepMemberInfo& member = m_runInfo.GetMembers()[ i ];
        if ( member.GetMemberId() == m_memberId || !member.IsActive() || !m_session->HasMember( member.GetPeerId() ) )
            continue;
        CDRNBulkTransfer* transfer = m_session->GetBulkTransfers().OfferData( member.GetPeerId(), CDRNLockstepProtocol::LogTransferName, buffer );
        if ( GUCEF_NULL != transfer )
            m_outgoing.push_back( transfer );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnTransferOffered( UInt32 peerId, UInt32 transferId )
{GUCEF_TRACE;

    CDRNBulkTransfer* transfer = m_session->GetBulkTransfers().GetIncoming( peerId, transferId );
    if ( GUCEF_NULL == transfer )
        return;
    const CDRNBulkTransferInfo& info = transfer->GetInfo();
    if ( CDRNLockstepProtocol::StateTransferName == info.m_name && !m_isHost && peerId == m_session->GetSequencerPeerId() && LOCKSTEPSTATE_READY == m_state &&
         GUCEF_NULL == m_stateTransfer && info.m_size <= m_ownSettings.GetMaxStateBytes() )
    {
        // a member that joins again learns by this that the run has started
        if ( transfer->Accept() )
        {
            m_stateTransfer = transfer;
            m_state = LOCKSTEPSTATE_LOADING;
            m_deadline = CDRNClock::NowInMicroseconds() + (UInt64) m_ownSettings.GetJoinTimeoutMs() * 1000;
            return;
        }
    }
    if ( CDRNLockstepProtocol::LogTransferName == info.m_name && 0 != m_memberId && m_offeredLogs.size() < CDRNLockstepProtocol::MaxMembers &&
         info.m_size <= (UInt64) m_ownSettings.GetMaxLogBytes() + m_ownSettings.GetMaxStateBytes() + 4 * CDRNLockstepProtocol::MaxDiagnosticsBytes )
    {
        // the log of a member can be here before the host's word that the states differ
        const CDRNLockstepMemberInfo* sender = m_runInfo.FindMemberByPeer( peerId );
        bool first = GUCEF_NULL != sender && sender->GetMemberId() != m_memberId;
        for ( size_t i=0; first && i<m_logSenders.size(); ++i )
            first = m_logSenders[ i ] != sender->GetMemberId();
        if ( first )
        {
            m_logSenders.push_back( sender->GetMemberId() );
            m_offeredLogs.push_back( transfer );
            return;
        }
    }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Peer " << peerId << " offers \"" << info.m_name << "\" unasked, " << info.m_size << " bytes" );
    transfer->Reject( "not asked for" );
    ReleaseTransfer( transfer );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::ProcessTransfers( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_outgoing.size(); )
    {
        if ( m_outgoing[ i ]->IsFinished() )
        {
            ReleaseTransfer( m_outgoing[ i ] );
            m_outgoing.erase( m_outgoing.begin() + i );
        }
        else
            ++i;
    }

    if ( GUCEF_NULL != m_stateTransfer && m_stateTransfer->IsFinished() && !IsPaused() )
    {
        if ( LOCKSTEPSTATE_LOADING == m_state )
        {
            if ( CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == m_stateTransfer->GetState() )
                LoadState( m_stateTransfer->GetReceivedData() );
            else
                EndWith( DRN_LOCKSTEP_END_STATE_FAILED, m_stateTransfer->GetFailureReason() );
        }
        ReleaseTransfer( m_stateTransfer );
    }

    if ( m_desyncKnown )
    {
        for ( size_t i=0; i<m_offeredLogs.size(); ++i )
        {
            if ( m_offeredLogs[ i ]->Accept() )
                m_incomingLogs.push_back( m_offeredLogs[ i ] );
            else
                ReleaseTransfer( m_offeredLogs[ i ] );
        }
        m_offeredLogs.clear();
    }
    for ( size_t i=0; i<m_incomingLogs.size(); )
    {
        CDRNBulkTransfer* transfer = m_incomingLogs[ i ];
        if ( !transfer->IsFinished() )
        {
            ++i;
            continue;
        }
        m_incomingLogs.erase( m_incomingLogs.begin() + i );
        UInt32 memberId = 0;
        const CDRNLockstepMemberInfo* sender = m_runInfo.FindMemberByPeer( transfer->GetInfo().m_peerId );
        if ( GUCEF_NULL != sender && CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == transfer->GetState() )
        {
            CDRNLockstepLog* log = GUCEF_NEW CDRNLockstepLog();
            const CORE::CDynamicBuffer& data = transfer->GetReceivedData();
            if ( log->LoadFromBuffer( data.GetConstBufferPtr(), data.GetDataSize() ) )
            {
                memberId = sender->GetMemberId();
                GUCEF_DELETE m_memberLogs[ memberId - 1 ];
                m_memberLogs[ memberId - 1 ] = log;
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: The log of member " << sender->GetMemberId() << " cannot be read" );
                GUCEF_DELETE log;
            }
        }
        ReleaseTransfer( transfer );
        if ( 0 != memberId )
            NotifyUInt32( MemberLogEvent, memberId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::NotifyUInt32( const CORE::CEvent& eventId, UInt32 value )
{GUCEF_TRACE;

    CORE::TCloneableUInt32 eventData( value );
    NotifyObservers( eventId, &eventData );
}

/*--------------------------- what there is ---------------------------------*/

CDRNLockstep::TLockstepState
CDRNLockstep::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

TDRNLockstepEndReason
CDRNLockstep::GetEndReason( void ) const
{GUCEF_TRACE;

    return m_endReason;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNLockstep::GetEndText( void ) const
{GUCEF_TRACE;

    return m_endText;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsHost( void ) const
{GUCEF_TRACE;

    return m_isHost;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::GetMemberId( void ) const
{GUCEF_TRACE;

    return m_memberId;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::GetHostMemberId( void ) const
{GUCEF_TRACE;

    return m_hostMemberId;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CDRNLockstep::GetRejoinToken( void ) const
{GUCEF_TRACE;

    return m_token;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepSettings&
CDRNLockstep::GetSettings( void ) const
{GUCEF_TRACE;

    return m_runInfo.GetSettings();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::GetMembers( TMemberInfoVector& members ) const
{GUCEF_TRACE;

    if ( m_isHost )
        m_sequencer.GetRoster( members );
    else
        members = m_runInfo.GetMembers();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::GetTurn( void ) const
{GUCEF_TRACE;

    return m_turn;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::GetReadyTurnCount( void ) const
{GUCEF_TRACE;

    return m_turns.GetCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstep::GetInputDelay( void ) const
{GUCEF_TRACE;

    return m_inputDelay;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsStalled( void ) const
{GUCEF_TRACE;

    return m_stalled;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepStallInfo&
CDRNLockstep::GetStallInfo( void ) const
{GUCEF_TRACE;

    return m_stall;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsLeaderSuspected( void ) const
{GUCEF_TRACE;

    return m_leaderSuspected;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLockstep::GetWaitedUs( void ) const
{GUCEF_TRACE;

    return m_waitedUs;
}

/*-------------------------------------------------------------------------*/

Float32
CDRNLockstep::GetTickFraction( void ) const
{GUCEF_TRACE;

    UInt64 tickUs = m_runInfo.GetSettings().GetTickIntervalUs();
    if ( LOCKSTEPSTATE_RUNNING != m_state || 0 == tickUs )
        return 0.0f;
    // m_tickDue is when the next tick starts, the current one started an interval before
    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( now >= m_tickDue )
        return 1.0f;
    UInt64 left = m_tickDue - now;
    return left >= tickUs ? 0.0f : 1.0f - (Float32) left / (Float32) tickUs;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepLog&
CDRNLockstep::GetLog( void ) const
{GUCEF_TRACE;

    return m_log;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepLog*
CDRNLockstep::GetMemberLog( UInt32 memberId ) const
{GUCEF_TRACE;

    if ( !m_desyncKnown || memberId < 1 || memberId > m_memberLogs.size() )
        return GUCEF_NULL;
    return memberId == m_memberId ? &m_log : m_memberLogs[ memberId - 1 ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNLockstep::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNLockstep";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
