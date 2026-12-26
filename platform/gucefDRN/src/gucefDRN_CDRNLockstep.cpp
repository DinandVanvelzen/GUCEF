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
    , m_turnStream( GUCEF_NULL )
    , m_sequencer()
    , m_outsideSince()
    , m_nextOutsideCheck( 0 )
    , m_takesMessages( false )
    , m_inbox()
    , m_limiters()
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
    , m_commands()
    , m_commandSizes()
    , m_outbox()
    , m_stall()
    , m_stalled( false )
    , m_blockedSince( 0 )
    , m_blockersClosed( false )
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
    m_turnStream = GUCEF_NULL;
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
    m_commands.SetDataSize( 0 );
    m_commandSizes.clear();
    m_outbox.clear();
    m_stall = CDRNLockstepStallInfo();
    m_stalled = false;
    m_blockedSince = 0;
    m_blockersClosed = false;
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
    for ( size_t i=0; i<m_inbox.size(); ++i )
        GUCEF_DELETE m_inbox[ i ];
    m_inbox.clear();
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
            if ( CDRNLockstepProtocol::HostMemberId != ids[ i ] )
                m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, m_sequencer.FindMember( ids[ i ] )->GetInfo().GetPeerId() );
    }
    else
        m_session->Unsubscribe( CDRNLockstepProtocol::TurnStreamName, m_session->GetSequencerPeerId() );

    CDRNDataStream* stream = FindOwnStream( m_isHost ? CDRNLockstepProtocol::TurnStreamName : CDRNLockstepProtocol::InputStreamName );
    if ( GUCEF_NULL != stream && m_session->IsActive() )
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

    return Open( client, m_session->GetSettings().lockstep, name, rejoinToken );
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
    if ( CDRNSession::SESSIONSTATE_HOSTING == sessionState && !m_session->GetSettings().lockstep.IsEnabled() )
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
        CDRNDataStream* turns = CreateOwnStream( CDRNLockstepProtocol::TurnStreamName );
        if ( GUCEF_NULL == turns )
            return false;
        m_helloItemId = turns->GetItemId();
        m_sequencer.Reset( settings );
        m_memberId = m_sequencer.AddMember( name, CORE::CString::Empty, m_session->GetLocalPeerId() )->GetInfo().GetMemberId();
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
    if ( LOCKSTEPSTATE_CLOSED == m_state )
        return true;

    m_busy = true;
    Leave();
    UnsubscribeAllFromObserver();
    CloseSessionObjects();
    StopTakingMessages();
    m_turnStream = GUCEF_NULL;
    m_client = GUCEF_NULL;
    m_state = LOCKSTEPSTATE_CLOSED;
    m_busy = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::Start( const CORE::CDynamicBuffer& runData )
{GUCEF_TRACE;

    if ( !m_isHost || LOCKSTEPSTATE_READY != m_state || runData.GetDataSize() > m_runInfo.GetSettings().GetMaxRunDataBytes() )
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
    if ( !AppendToStream( CDRNLockstepProtocol::TurnStreamName, m_txBuffer, writer.GetOffset() ) )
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
        if ( peers[ i ].isLocal )
            continue;
        const CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peers[ i ].peerId );
        if ( GUCEF_NULL == member || ( m_sequencer.HasStarted() && !member->GetInfo().IsActive() && !member->IsJoining() ) )
            peerIds.push_back( peers[ i ].peerId );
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
CDRNLockstep::CreateOwnStream( const CORE::CString& name )
{GUCEF_TRACE;

    CDRNDataStreamSettings settings;
    settings.name = name;
    settings.notify = DRN_NOTIFY_POLL;
    settings.backlogLimit = 2 * m_runInfo.GetSettings().GetMaxInputDelayTurns() + StreamSlack;
    // the host subscribes to the input of a member after it took it in; what the member sent by then is kept for it
    settings.retainedHistory = m_isHost ? 0 : settings.backlogLimit;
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
CDRNLockstep::OnSessionMessage( CDRNSession& /* session */, CDRNPeerLink& /* link */, UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    // on the thread of the node, under its lock: the message waits for Update()
    if ( !m_takesMessages || ( !m_isHost && fromPeerId != m_session->GetSequencerPeerId() ) )
        return;

    TLimiterMap::iterator limiter = m_limiters.find( fromPeerId );
    if ( limiter == m_limiters.end() )
        limiter = m_limiters.insert( TLimiterMap::value_type( fromPeerId, GUCEF_NEW CORE::CRateLimiter( (Float64) CDRNLockstepProtocol::MaxMessagesPerSecond, CDRNLockstepProtocol::MaxMessagesPerSecond ) ) ).first;
    bool tooMuch = message.payload.GetDataSize() > CDRNLockstepProtocol::MaxMessageBytes || !(*limiter).second->TryAcquire();
    for ( size_t i=0; tooMuch && i<m_inbox.size(); ++i )
        if ( CDRNLockstepInboxItem::KIND_FLOOD == m_inbox[ i ]->GetKind() && m_inbox[ i ]->GetPeerId() == fromPeerId )
            return;

    CDRNLockstepInboxItem* item = GUCEF_NEW CDRNLockstepInboxItem();
    item->SetKind( tooMuch ? CDRNLockstepInboxItem::KIND_FLOOD : CDRNLockstepInboxItem::KIND_MESSAGE );
    item->SetPeerId( fromPeerId );
    item->SetId( message.opcode );
    if ( !tooMuch )
        item->GetMessage().CopyFrom( 0, message.payload.GetDataSize(), message.payload.GetConstBufferPtr() );
    m_inbox.push_back( item );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::OnSessionTick( CDRNSession& /* session */, UInt64 /* nodeNow */ )
{GUCEF_TRACE;

    // the simulation belongs to the thread of the application: Update() does the work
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

}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::WriteContribution( CDRNSession& /* session */, CDRNWireWriter& /* writer */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnLeadershipTaken( CDRNSession& /* session */, const TDRNContributionVector& /* contributions */ )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::IsReadyToLead( const CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::WriteResume( CDRNSession& /* session */, CDRNWireWriter& /* writer */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::OnLeadershipResumed( CDRNSession& /* session */, CDRNWireReader& /* reader */ )
{GUCEF_TRACE;

    return true;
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
    CDRNLockstepInboxItem* item = GUCEF_NULL;
    if ( CDRNSession::MemberLeftEvent == eventId )
    {
        const CDRNSessionMemberInfo& info = static_cast< CDRNSessionMemberEventData* >( eventData )->GetData();
        item = GUCEF_NEW CDRNLockstepInboxItem();
        item->SetKind( CDRNLockstepInboxItem::KIND_PEER_LEFT );
        item->SetPeerId( info.peerId );
        item->SetId( info.reason );
    }
    else
    if ( CDRNBulkTransferManager::IncomingTransferEvent == eventId )
    {
        const CDRNBulkTransferInfo& info = static_cast< CDRNBulkTransferEventData* >( eventData )->GetData();
        if ( 0 != info.name.HasSubstr( CDRNLockstepProtocol::NamePrefix, true ) )
            return;
        item = GUCEF_NEW CDRNLockstepInboxItem();
        item->SetKind( CDRNLockstepInboxItem::KIND_TRANSFER );
        item->SetPeerId( info.peerId );
        item->SetId( info.transferId );
    }
    if ( GUCEF_NULL == item )
        return;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    m_inbox.push_back( item );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstep::Update( void )
{GUCEF_TRACE;

    if ( LOCKSTEPSTATE_CLOSED == m_state || m_busy )
        return;
    m_busy = true;
    if ( LOCKSTEPSTATE_ENDED != m_state && IsSessionClosed() )
        EndWith( DRN_LOCKSTEP_END_HOST_LOST, "the DRN session closed" );

    UInt64 now = CDRNClock::NowInMicroseconds();
    ProcessInbox();
    if ( LOCKSTEPSTATE_OPENING == m_state )
        SayHello();
    if ( 0 != m_deadline && now > m_deadline && LOCKSTEPSTATE_ENDED != m_state )
        EndWith( LOCKSTEPSTATE_LOADING == m_state ? DRN_LOCKSTEP_END_STATE_FAILED : DRN_LOCKSTEP_END_REFUSED, "the host did not answer in time" );

    if ( m_isHost )
        ReadInputs();
    else
        ReadTurns();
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
        if ( m_isHost )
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
    TInboxVector items;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        items.swap( m_inbox );
    }
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CDRNLockstepInboxItem& item = *items[ i ];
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
            case CDRNLockstepInboxItem::KIND_TRANSFER:
            {
                OnTransferOffered( item.GetPeerId(), item.GetId() );
                break;
            }
        }
        GUCEF_DELETE items[ i ];
    }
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
    if ( LOCKSTEPSTATE_ENDED == m_state )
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
        m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, peerId );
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
    if ( CDRNLockstepProtocol::Version != version )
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
    CDRNDataStream* inputStream = m_session->FindStream( CDRNLockstepProtocol::InputStreamName, peerId );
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
    if ( !CDRNCrypto::RandomBytes( member->GetToken(), CDRNLockstepProtocol::TokenSize ) || !SendWelcome( *member ) )
    {
        m_sequencer.RemoveMember( memberId );
        ClosePeer( peerId, "no randomness or no way to answer" );
        return;
    }
    member->SetInputStream( inputStream );
    m_session->Subscribe( CDRNLockstepProtocol::InputStreamName, peerId );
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
    writer.WriteSizedBytes( member.GetToken(), CDRNLockstepProtocol::TokenSize );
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
        m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, oldPeerId );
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
    m_session->Subscribe( CDRNLockstepProtocol::InputStreamName, peerId );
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
    writer.WriteUInt8( StateBlobVersion );
    m_sequencer.GetRoster( m_runInfo.GetMembers() );
    m_runInfo.Write( writer );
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

    for ( UInt32 memberId=CDRNLockstepProtocol::HostMemberId+1; memberId<=m_runInfo.GetSettings().GetMaxMembers(); ++memberId )
    {
        const CDRNLockstepSequencerMember* member = m_sequencer.FindMember( memberId );
        if ( GUCEF_NULL == member || !member->IsConnected() )
            continue;
        const UInt32 peerId = member->GetInfo().GetPeerId();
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
        if ( gone && LOCKSTEPSTATE_ENDED != m_state && GUCEF_NULL != member && member->IsConnected() && stream == member->GetInputStream() && m_session->HasMember( peerId ) )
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
    m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, member->GetInfo().GetPeerId() );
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
        m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, peerId );
    }
    else
    {
        m_session->Unsubscribe( CDRNLockstepProtocol::InputStreamName, peerId );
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
        if ( !CanAppendToStream( CDRNLockstepProtocol::TurnStreamName ) )
        {
            if ( 0 == m_blockedSince )
                m_blockedSince = CDRNClock::NowInMicroseconds();
            break;
        }
        CDRNLockstepTurn& turn = m_turns.Push( m_sequencer.GetNextTurn() );
        m_sequencer.Seal( turn );
        m_nextReceive = m_sequencer.GetNextTurn();
        CDRNWireWriter writer( m_txBuffer );
        writer.WriteUInt8( CDRNLockstepProtocol::TURN_TURN );
        turn.Write( writer );
        if ( !AppendToStream( CDRNLockstepProtocol::TurnStreamName, m_txBuffer, writer.GetOffset() ) )
        {
            EndWith( DRN_LOCKSTEP_END_STREAM_BLOCKED, "a sealed turn could not be sent" );
            return true;
        }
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
        if ( CDRNLockstepProtocol::HostMemberId == ids[ i ] || ( !member->GetInfo().IsActive() && !member->IsJoining() ) )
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
                const CDRNLockstepSequencerMember* member = m_sequencer.FindMemberByPeer( peers[ i ].peerId );
                if ( !peers[ i ].isLocal && ( GUCEF_NULL == member || !member->GetInfo().IsActive() ) )
                    ClosePeer( peers[ i ].peerId, "it does not take the turns it subscribed to" );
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
    if ( !m_stalled || m_stall.GetMemberIds() != info.GetMemberIds() )
    {
        CDRNWireWriter writer( m_txBuffer );
        writer.WriteUInt8( CDRNLockstepProtocol::TURN_STALL );
        writer.WriteVarUInt32( info.GetTurn() );
        writer.WriteVarUInt32( (UInt32) info.GetMemberIds().size() );
        for ( size_t i=0; i<info.GetMemberIds().size(); ++i )
            writer.WriteVarUInt32( info.GetMemberIds()[ i ] );
        if ( AppendToStream( CDRNLockstepProtocol::TurnStreamName, m_txBuffer, writer.GetOffset() ) )
            SetStall( info );
        if ( LOCKSTEPSTATE_RUNNING != m_state )
            return;
    }

    CDRNLockstepSequencer::TMemberIdVector dropped;
    if ( 0 != dropUs && now - m_waitingSince >= dropUs )
    {
        if ( !m_ownSettings.ContinuesAlone() && IsCutOff( now ) )
        {
            EndWith( DRN_LOCKSTEP_END_CUT_OFF, "no other member was heard from" );
            return;
        }
        m_sequencer.GetWaitedFor( dropped );
        for ( size_t i=0; i<dropped.size(); ++i )
            m_sequencer.DropMember( dropped[ i ], DRN_LOCKSTEP_DROP_TIMEOUT );
    }
    else
        m_sequencer.ApplyVotes( dropped );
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
    if ( !AppendToStream( CDRNLockstepProtocol::TurnStreamName, m_txBuffer, writer.GetOffset() ) )
        return;
    m_desyncToSend = false;
    ReportDesync( m_desync );
    if ( m_runInfo.GetSettings().EndsOnDesync() && LOCKSTEPSTATE_RUNNING == m_state )
        EndWith( DRN_LOCKSTEP_END_DESYNC, "the states differ after turn " + CORE::ToString( m_desync.GetTurn() ) );
}

/*--------------------------- a member -------------------------------------*/

void
CDRNLockstep::SayHello( void )
{GUCEF_TRACE;

    if ( CDRNSession::SESSIONSTATE_MEMBER != m_session->GetState() )
        return;
    if ( !m_session->GetSettings().lockstep.IsEnabled() )
    {
        EndWith( DRN_LOCKSTEP_END_REFUSED, "the session is not configured for lockstep" );
        return;
    }
    // the turns first: whatever is sealed after the host got the hello arrives
    UInt32 hostPeerId = m_session->GetSequencerPeerId();
    CDRNDataStream* turns = m_session->FindStream( CDRNLockstepProtocol::TurnStreamName, hostPeerId );
    if ( GUCEF_NULL == turns )
        return;     // the host has not opened the run
    if ( turns->GetItemId() == m_helloItemId )
        return;     // its answer is on its way
    m_session->Subscribe( CDRNLockstepProtocol::TurnStreamName, hostPeerId );
    if ( !turns->IsSnapshotComplete() )
        return;
    if ( GUCEF_NULL == FindOwnStream( CDRNLockstepProtocol::InputStreamName ) && GUCEF_NULL == CreateOwnStream( CDRNLockstepProtocol::InputStreamName ) )
    {
        EndWith( DRN_LOCKSTEP_END_REFUSED, "no stream for the input" );
        return;
    }

    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( CDRNLockstepProtocol::Version );
    writer.WriteVarUInt32( turns->GetItemId() );
    writer.WriteString( m_ownSettings.GetContentId() );
    writer.WriteString( m_name );
    writer.WriteSizedBytes( m_token.GetConstBufferPtr(), m_token.GetDataSize() );
    if ( SendMessage( hostPeerId, DRN_LOCKSTEP_HELLO, writer.GetOffset() ) )
    {
        m_helloItemId = turns->GetItemId();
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
    if ( LOCKSTEPSTATE_OPENING != m_state || GUCEF_NULL == m_turnStream || !reader.ReadVarUInt32( m_memberId ) || m_memberId <= CDRNLockstepProtocol::HostMemberId ||
         m_memberId > CDRNLockstepProtocol::MaxMembers || !reader.ReadSizedBytes( token, tokenSize ) || CDRNLockstepProtocol::TokenSize != tokenSize ||
         !m_runInfo.GetSettings().Read( reader ) || 0 != reader.GetRemaining() || m_memberId > m_runInfo.GetSettings().GetMaxMembers() )
    {
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a welcome of the host that cannot be" );
        return;
    }
    m_token.Clear();
    m_token.CopyFrom( 0, tokenSize, token );
    m_deadline = 0;
    m_state = LOCKSTEPSTATE_READY;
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
    // asked first: what came before the stream went away is there to be read
    bool gone = m_turnStream->IsRemoved();
    while ( LOCKSTEPSTATE_ENDED != m_state && m_turnStream->ReadNextEntry( m_rxBuffer ) )
    {
        if ( !OnTurnEntry( m_rxBuffer ) && LOCKSTEPSTATE_ENDED != m_state )
            EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "an entry of the host that cannot be" );
    }
    if ( gone && LOCKSTEPSTATE_ENDED != m_state )
    {
        if ( IsSessionClosed() )
            EndWith( DRN_LOCKSTEP_END_HOST_LOST, "the DRN session closed" );
        else
            EndWith( DRN_LOCKSTEP_END_BY_HOST, "the host closed the run" );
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
                return m_joinedAgain && number < m_nextReceive;
            }
            const CDRNLockstepTurn& taken = m_turns.Get( m_turns.GetCount() - 1 );
            m_queuedBytes += taken.GetCommandBytes();
            m_nextReceive = number + 1;
            if ( !loading )
            {
                TakeRosterChanges( taken );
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
                SetStall( info );
            }
            return true;
        }
        case CDRNLockstepProtocol::TURN_DESYNC:
        {
            CDRNLockstepDesyncInfo desync;
            if ( !desync.Read( reader ) || m_desyncKnown )
                return false;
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
    if ( m_runInfo.Read( reader ) && 0 == reader.GetRemaining() )
        self = m_runInfo.FindMember( m_memberId );
    if ( GUCEF_NULL == self || !self->IsActive() || self->GetPeerId() != m_session->GetLocalPeerId() || 0 == m_runInfo.GetSettings().GetInputDelayTurns() )
    {
        EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "a start of the host that cannot be" );
        return;
    }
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
    bool ok = reader.ReadUInt8( version ) && StateBlobVersion == version && m_runInfo.Read( reader ) && reader.ReadVarUInt32( inputFrom ) &&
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

    m_epoch = self->GetEpoch();
    m_hasInput = self->IsActive();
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
    writer.WriteVarUInt32( self->GetEpoch() );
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

    if ( !m_joinedAgain || m_hasInput || m_turn <= m_toldProgress || !m_outbox.empty() || !CanAppendToStream( CDRNLockstepProtocol::InputStreamName ) )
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
    while ( sent < m_outbox.size() && AppendToStream( CDRNLockstepProtocol::InputStreamName, m_outbox[ sent ], m_outbox[ sent ].GetDataSize() ) )
        ++sent;
    if ( sent > 0 )
        m_outbox.erase( m_outbox.begin(), m_outbox.begin() + sent );
    return m_outbox.empty();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstep::SendEntry( const CORE::CDynamicBuffer& entry, UInt32 size )
{GUCEF_TRACE;

    if ( FlushOutbox() && AppendToStream( CDRNLockstepProtocol::InputStreamName, entry, size ) )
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
    info.GetMemberIds().push_back( CDRNLockstepProtocol::HostMemberId );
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
        if ( m_hasInput && number >= m_inputFrom )
        {
            if ( m_isHost )
            {
                CORE::CString whyNot;
                if ( !m_sequencer.OnHash( m_memberId, m_epoch, number, hash, whyNot ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNLockstep: The sequencer refuses the hash of the host: " << whyNot );
            }
            else
            {
                CDRNWireWriter writer( m_txBuffer );
                writer.WriteUInt8( CDRNLockstepProtocol::INPUT_HASH );
                writer.WriteVarUInt32( m_epoch );
                writer.WriteVarUInt32( number );
                writer.WriteUInt64( hash );
                SendEntry( m_txBuffer, writer.GetOffset() );
            }
        }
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

void
CDRNLockstep::SendInputs( void )
{GUCEF_TRACE;

    const CDRNLockstepSettings& settings = m_runInfo.GetSettings();
    while ( LOCKSTEPSTATE_RUNNING == m_state && m_hasInput && m_nextInput < m_turn + m_inputDelay )
    {
        if ( !m_isHost && ( !FlushOutbox() || !CanAppendToStream( CDRNLockstepProtocol::InputStreamName ) ) )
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

        if ( m_isHost )
        {
            CORE::CString whyNot;
            if ( !m_sequencer.OnInput( m_memberId, m_epoch, m_nextInput, static_cast< const UInt8* >( m_commandBuffer.GetConstBufferPtr() ), body.GetOffset(), whyNot ) )
            {
                EndWith( DRN_LOCKSTEP_END_PROTOCOL_ERROR, "the input of the host is refused: " + whyNot );
                return;
            }
        }
        else
        {
            CDRNWireWriter writer( m_txBuffer );
            writer.WriteUInt8( CDRNLockstepProtocol::INPUT_COMMANDS );
            writer.WriteVarUInt32( m_epoch );
            writer.WriteVarUInt32( m_nextInput );
            writer.WriteBytes( m_commandBuffer.GetConstBufferPtr(), body.GetOffset() );
            if ( !AppendToStream( CDRNLockstepProtocol::InputStreamName, m_txBuffer, writer.GetOffset() ) )
                return;
        }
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
        if ( CDRNLockstepRosterChange::KIND_DROPPED != change.GetKind() )
        {
            member->SetPeerId( change.GetPeerId() );
            member->SetEpoch( change.GetEpoch() );
        }
        if ( CDRNLockstepRosterChange::KIND_CONNECTED != change.GetKind() )
            member->SetIsActive( CDRNLockstepRosterChange::KIND_ADDED == change.GetKind() );
        if ( CDRNLockstepRosterChange::KIND_ADDED == change.GetKind() )
            member->SetActiveFromTurn( change.GetActiveFromTurn() );

        if ( change.GetMemberId() != m_memberId || m_isHost )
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

    if ( LOCKSTEPSTATE_RUNNING != m_state || !m_stalled || !m_hasInput || memberId == m_memberId || CDRNLockstepProtocol::HostMemberId == memberId ||
         !m_stall.Has( memberId ) || m_votesSent >= CDRNLockstepProtocol::MaxVotesPerStall / 2 )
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

    return m_isHost && LOCKSTEPSTATE_RUNNING == m_state && m_sequencer.DropMember( memberId, DRN_LOCKSTEP_DROP_BY_HOST );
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
    if ( !IsSessionClosed() )
    {
        CDRNWireWriter writer( m_txBuffer );
        if ( m_isHost )
        {
            writer.WriteUInt8( CDRNLockstepProtocol::TURN_END );
            writer.WriteUInt8( (UInt8) reason );
            AppendToStream( CDRNLockstepProtocol::TurnStreamName, m_txBuffer, writer.GetOffset() );
        }
        else
        if ( wasIn && DRN_LOCKSTEP_END_BY_HOST != reason && DRN_LOCKSTEP_END_DESYNC != reason && DRN_LOCKSTEP_END_DROPPED != reason )
        {
            // the others need not wait for a member that knows it is out
            writer.WriteUInt8( CDRNLockstepProtocol::INPUT_LEAVE );
            FlushOutbox();
            AppendToStream( CDRNLockstepProtocol::InputStreamName, m_txBuffer, writer.GetOffset() );
        }
        // a stream nobody reads would hold up the host
        if ( !m_isHost )
            m_session->Unsubscribe( CDRNLockstepProtocol::TurnStreamName, m_session->GetSequencerPeerId() );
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
    if ( CDRNLockstepProtocol::StateTransferName == info.name && !m_isHost && peerId == m_session->GetSequencerPeerId() && LOCKSTEPSTATE_READY == m_state &&
         GUCEF_NULL == m_stateTransfer && info.size <= m_ownSettings.GetMaxStateBytes() )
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
    if ( CDRNLockstepProtocol::LogTransferName == info.name && 0 != m_memberId && m_offeredLogs.size() < CDRNLockstepProtocol::MaxMembers &&
         info.size <= (UInt64) m_ownSettings.GetMaxLogBytes() + m_ownSettings.GetMaxStateBytes() + 4 * CDRNLockstepProtocol::MaxDiagnosticsBytes )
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
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstep: Peer " << peerId << " offers \"" << info.name << "\" unasked, " << info.size << " bytes" );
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

    if ( GUCEF_NULL != m_stateTransfer && m_stateTransfer->IsFinished() )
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
        const CDRNLockstepMemberInfo* sender = m_runInfo.FindMemberByPeer( transfer->GetInfo().peerId );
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
