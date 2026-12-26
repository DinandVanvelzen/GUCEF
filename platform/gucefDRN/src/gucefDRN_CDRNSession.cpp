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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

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

#ifndef GUCEF_DRN_CDRNFIGURESERVICE_H
#include "gucefDRN_CDRNFigureService.h"
#define GUCEF_DRN_CDRNFIGURESERVICE_H
#endif /* GUCEF_DRN_CDRNFIGURESERVICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERRANKING_H
#include "gucefDRN_CDRNLeaderRanking.h"
#define GUCEF_DRN_CDRNLEADERRANKING_H
#endif /* GUCEF_DRN_CDRNLEADERRANKING_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSERVICE_H
#include "gucefDRN_CDRNLeaderService.h"
#define GUCEF_DRN_CDRNLEADERSERVICE_H
#endif /* GUCEF_DRN_CDRNLEADERSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#include "gucefDRN_CDRNLeadershipUsers.h"
#define GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPUSERS_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTESERVICE_H
#include "gucefDRN_CDRNMemberVoteService.h"
#define GUCEF_DRN_CDRNMEMBERVOTESERVICE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTESERVICE_H ? */

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#include "gucefDRN_CDRNReconnector.h"
#define GUCEF_DRN_CDRNRECONNECTOR_H
#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#include "gucefDRN_CDRNRosterService.h"
#define GUCEF_DRN_CDRNROSTERSERVICE_H
#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */

#ifndef GUCEF_DRN_CIDRNACCESSPOLICY_H
#include "gucefDRN_CIDRNAccessPolicy.h"
#define GUCEF_DRN_CIDRNACCESSPOLICY_H
#endif /* GUCEF_DRN_CIDRNACCESSPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#include "gucefDRN_CDRNBulkTransfer.h"
#define GUCEF_DRN_CDRNBULKTRANSFER_H
#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEP_H
#include "gucefDRN_CDRNLockstep.h"
#define GUCEF_DRN_CDRNLOCKSTEP_H
#endif /* GUCEF_DRN_CDRNLOCKSTEP_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCESESSIONCOMPONENT_H
#include "gucefDRN_CDRNResourceSessionComponent.h"
#define GUCEF_DRN_CDRNRESOURCESESSIONCOMPONENT_H
#endif /* GUCEF_DRN_CDRNRESOURCESESSIONCOMPONENT_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONRECORDER_H
#include "gucefDRN_CDRNSessionRecorder.h"
#define GUCEF_DRN_CDRNSESSIONRECORDER_H
#endif /* GUCEF_DRN_CDRNSESSIONRECORDER_H ? */

#include "gucefDRN_CDRNSession.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The members are a table by peer id, so one id of the network decides how large it is */
static const UInt32 MaxMemberPeerId = 0xFFFF;

/** Peer ids left out after a change of leader when the session has no limit of members, and the most in any case */
static const UInt32 PeerIdGap = 64;

/** A member for which more than this waits gets no further messages that are passed on: reliable ones, and others */
static const UInt32 MaxForwardKeptBytes = 8 * 1024 * 1024;
static const UInt32 MaxForwardBacklogBytes = 1024 * 1024;

/** Application messages that wait for a leader */
static const UInt32 MaxHeldAppMessages = 1024;
static const UInt32 MaxHeldAppBytes = 4 * 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CDRNSession::JoinedEvent = "GUCEF::DRN::CDRNSession::JoinedEvent";
const CORE::CEvent CDRNSession::JoinFailedEvent = "GUCEF::DRN::CDRNSession::JoinFailedEvent";
const CORE::CEvent CDRNSession::MemberJoinedEvent = "GUCEF::DRN::CDRNSession::MemberJoinedEvent";
const CORE::CEvent CDRNSession::MemberLeftEvent = "GUCEF::DRN::CDRNSession::MemberLeftEvent";
const CORE::CEvent CDRNSession::ItemAnnouncedEvent = "GUCEF::DRN::CDRNSession::ItemAnnouncedEvent";
const CORE::CEvent CDRNSession::ItemRemovedEvent = "GUCEF::DRN::CDRNSession::ItemRemovedEvent";
const CORE::CEvent CDRNSession::SessionClosedEvent = "GUCEF::DRN::CDRNSession::SessionClosedEvent";
const CORE::CEvent CDRNSession::AppMessageEvent = "GUCEF::DRN::CDRNSession::AppMessageEvent";
const CORE::CEvent CDRNSession::LeaderSuspectedEvent = "GUCEF::DRN::CDRNSession::LeaderSuspectedEvent";
const CORE::CEvent CDRNSession::LeaderElectionStartedEvent = "GUCEF::DRN::CDRNSession::LeaderElectionStartedEvent";
const CORE::CEvent CDRNSession::LeaderChangedEvent = "GUCEF::DRN::CDRNSession::LeaderChangedEvent";
const CORE::CEvent CDRNSession::LeaderElectionFailedEvent = "GUCEF::DRN::CDRNSession::LeaderElectionFailedEvent";
const CORE::CEvent CDRNSession::MemberMissingEvent = "GUCEF::DRN::CDRNSession::MemberMissingEvent";
const CORE::CEvent CDRNSession::MemberBackEvent = "GUCEF::DRN::CDRNSession::MemberBackEvent";
const CORE::CEvent CDRNSession::MemberVoteEvent = "GUCEF::DRN::CDRNSession::MemberVoteEvent";
const CORE::CEvent CDRNSession::MemberVoteProgressEvent = "GUCEF::DRN::CDRNSession::MemberVoteProgressEvent";
const CORE::CEvent CDRNSession::MemberVoteEndedEvent = "GUCEF::DRN::CDRNSession::MemberVoteEndedEvent";
const CORE::CEvent CDRNSession::MemberDroppedEvent = "GUCEF::DRN::CDRNSession::MemberDroppedEvent";
const CORE::CEvent CDRNSession::MemberReturnedEvent = "GUCEF::DRN::CDRNSession::MemberReturnedEvent";
const CORE::CEvent CDRNSession::OtherSideStaysEvent = "GUCEF::DRN::CDRNSession::OtherSideStaysEvent";
const CORE::CEvent CDRNSession::ItemsLostEvent = "GUCEF::DRN::CDRNSession::ItemsLostEvent";

const CORE::CString CDRNSession::LatencyGridName = "drn.latency";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNSessionMemberInfo::CDRNSessionMemberInfo( void )
    : m_peerId( 0 )
    , m_nodeId()
    , m_endpoints()
    , m_isLocal( false )
    , m_isSequencer( false )
    , m_hasDirectLink( false )
    , m_reason( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNAppMessage::CDRNAppMessage( void )
    : m_fromPeer( 0 )
    , m_toPeer( 0 )
    , m_lane( 0 )
    , m_payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSession::CMember::CMember( void )
    : peerId( 0 )
    , nodeId()
    , endpoints()
    , link()
    , standbyLink()
    , joinFlags( 0 )
    , forwardRun( 0 )
    , forwardHighest( 0 )
    , forwardSeen( 0 )
    , joinedTime( 0 )
    , heardTime( 0 )
    , known( false )
    , isLocal( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSession::CHeldAppMessage::CHeldAppMessage( void )
    : toPeer( 0 )
    , flags( 0 )
    , lane( 0 )
    , data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNSession::CInternalObserver::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_session )
        m_session->OnInternalNotify( notifier, eventid, eventdata );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::RegisterEvents( void )
{GUCEF_TRACE;

    JoinedEvent.Initialize();
    JoinFailedEvent.Initialize();
    MemberJoinedEvent.Initialize();
    MemberLeftEvent.Initialize();
    ItemAnnouncedEvent.Initialize();
    ItemRemovedEvent.Initialize();
    SessionClosedEvent.Initialize();
    AppMessageEvent.Initialize();
    LeaderSuspectedEvent.Initialize();
    LeaderElectionStartedEvent.Initialize();
    LeaderChangedEvent.Initialize();
    LeaderElectionFailedEvent.Initialize();
    MemberMissingEvent.Initialize();
    MemberBackEvent.Initialize();
    MemberVoteEvent.Initialize();
    MemberVoteProgressEvent.Initialize();
    MemberVoteEndedEvent.Initialize();
    MemberDroppedEvent.Initialize();
    MemberReturnedEvent.Initialize();
    OtherSideStaysEvent.Initialize();
    ItemsLostEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNSession::CDRNSession( CDRNNode& node )
    : CDRNApplicationNotifier( node )
    , m_node( &node )
    , m_observer()
    , m_settings()
    , m_state( SESSIONSTATE_IDLE )
    , m_topology( DRN_TOPOLOGY_CLIENT_SERVER )
    , m_localPeerId( 0 )
    , m_sequencerPeerId( 0 )
    , m_nextPeerId( 2 )
    , m_sessionEpoch( 0 )
    , m_joinDeadline( 0 )
    , m_joinConnector()
    , m_sequencerLink()
    , m_members()
    , m_memberCount( 0 )
    , m_meshLinks( GUCEF_NULL )
    , m_leadershipUsers( GUCEF_NULL )
    , m_rosterService( GUCEF_NULL )
    , m_figureService( GUCEF_NULL )
    , m_reconnector( GUCEF_NULL )
    , m_memberVoteService( GUCEF_NULL )
    , m_leaderService( GUCEF_NULL )
    , m_forwardRun( 0 )
    , m_forwardNumber( 0 )
    , m_heldSessionTime( 0 )
    , m_heldSessionTimeSince( 0 )
    , m_sessionTimeFloor( 0 )
    , m_epochPeerId( 0 )
    , m_hasMemberList( false )
    , m_heldAppMessages()
    , m_heldAppBytes( 0 )
    , m_closeReason( DRN_LEAVE_LEFT )
    , m_closeText()
    , m_replicator( GUCEF_NULL )
    , m_bulkTransfers( GUCEF_NULL )
    , m_resources( GUCEF_NULL )
    , m_lockstep( GUCEF_NULL )
    , m_latencyGrid( GUCEF_NULL )
    , m_nextLatencyPublish( 0 )
    , m_txBuffer()
    , m_appMessageEvent()
    , m_recorder( GUCEF_NULL )
    , m_lifetime( GUCEF_NEW CDRNSessionLifetime( *this ) )
{GUCEF_TRACE;

    RegisterEvents();
    m_observer.m_session = this;
    for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT; ++i )
        m_components[ i ] = GUCEF_NULL;

    m_meshLinks = GUCEF_NEW CDRNMeshLinks( *this );
    m_leadershipUsers = GUCEF_NEW CDRNLeadershipUsers( *this );
    m_rosterService = GUCEF_NEW CDRNRosterService( *this );
    m_figureService = GUCEF_NEW CDRNFigureService( *this );
    m_reconnector = GUCEF_NEW CDRNReconnector( *this );
    m_memberVoteService = GUCEF_NEW CDRNMemberVoteService( *this );
    m_leaderService = GUCEF_NEW CDRNLeaderService( *this );
    m_parts[ PART_ROSTER ] = m_rosterService;
    m_parts[ PART_FIGURES ] = m_figureService;
    m_parts[ PART_RECONNECTOR ] = m_reconnector;
    m_parts[ PART_MEMBER_VOTES ] = m_memberVoteService;
    m_parts[ PART_LEADER ] = m_leaderService;

    // the grids and streams are built in
    m_replicator = GUCEF_NEW CDRNReplicator( *this );
    m_components[ DRN_MSGCLASS_REPL ] = m_replicator;
    m_components[ DRN_MSGCLASS_STREAM ] = m_replicator->GetStreamComponent();
    m_bulkTransfers = GUCEF_NEW CDRNBulkTransferManager( *this );
    m_components[ DRN_MSGCLASS_BULK ] = m_bulkTransfers;
    m_resources = GUCEF_NEW CDRNResourceSessionComponent( *this );
    m_components[ DRN_MSGCLASS_RESOURCE ] = m_resources;
    m_lockstep = GUCEF_NEW CDRNLockstep( *this );
    m_components[ DRN_MSGCLASS_LOCKSTEP ] = m_lockstep;

    // the grids and streams first: a run goes over streams
    m_leadershipUsers->Add( *m_replicator );
    m_leadershipUsers->Add( *m_lockstep );
}

/*-------------------------------------------------------------------------*/

CDRNSession::~CDRNSession()
{GUCEF_TRACE;

    m_observer.m_session = GUCEF_NULL;
    m_observer.UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_recorder )
    {
        m_recorder->OnSessionGone();
        m_recorder = GUCEF_NULL;
    }
    {
        // under the node lock: calls on other threads read what closing takes apart
        MT::CScopeMutex nodeLock( m_node->GetLock() );
        CloseSession( DRN_LEAVE_SESSION_CLOSED, false );
    }

    // without the node lock: closing failed what calls on other threads wait for, they need the lock to leave
    m_lifetime->End();

    m_components[ DRN_MSGCLASS_REPL ] = GUCEF_NULL;
    m_components[ DRN_MSGCLASS_STREAM ] = GUCEF_NULL;
    m_components[ DRN_MSGCLASS_BULK ] = GUCEF_NULL;
    m_components[ DRN_MSGCLASS_RESOURCE ] = GUCEF_NULL;
    if ( m_components[ DRN_MSGCLASS_LOCKSTEP ] == m_lockstep )
        m_components[ DRN_MSGCLASS_LOCKSTEP ] = GUCEF_NULL;

    // the components plugged in by others hear of it last; each is forgotten before it is told. Under the node lock:
    // the session is destroyed without it (CDRNNode::DestroySession()), and a component works on the node's objects
    // (the RPC session lets go of its transports and listeners, which other threads reach under the node lock). A
    // component waits for no other thread in OnSessionDestroyed()
    {
        MT::CScopeMutex nodeLock( m_node->GetLock() );
        for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT; ++i )
        {
            CIDRNSessionComponent* component = m_components[ i ];
            m_components[ i ] = GUCEF_NULL;
            if ( GUCEF_NULL != component )
                component->OnSessionDestroyed( *this );
        }
    }
    for ( UInt32 i=0; i<PartCount; ++i )
        m_parts[ i ] = GUCEF_NULL;
    GUCEF_DELETE m_leaderService;
    m_leaderService = GUCEF_NULL;
    GUCEF_DELETE m_memberVoteService;
    m_memberVoteService = GUCEF_NULL;
    GUCEF_DELETE m_reconnector;
    m_reconnector = GUCEF_NULL;
    GUCEF_DELETE m_figureService;
    m_figureService = GUCEF_NULL;
    GUCEF_DELETE m_rosterService;
    m_rosterService = GUCEF_NULL;
    GUCEF_DELETE m_leadershipUsers;
    m_leadershipUsers = GUCEF_NULL;
    // its streams and transfers are those of the replicator and the transfer manager
    GUCEF_DELETE m_lockstep;
    m_lockstep = GUCEF_NULL;
    GUCEF_DELETE m_resources;
    m_resources = GUCEF_NULL;
    GUCEF_DELETE m_bulkTransfers;
    m_bulkTransfers = GUCEF_NULL;
    GUCEF_DELETE m_replicator;
    m_replicator = GUCEF_NULL;
    GUCEF_DELETE m_meshLinks;
    m_meshLinks = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    EmitToApplication( eventid, eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::EmitMemberEvent( const CORE::CEvent& eventid, const CMember& member, UInt32 reason )
{GUCEF_TRACE;

    CDRNSessionMemberEventData eventData;
    CDRNSessionMemberInfo& info = eventData.GetData();
    info.m_peerId = member.peerId;
    info.m_nodeId = member.nodeId;
    info.m_endpoints.FromString( member.endpoints );
    info.m_isLocal = member.isLocal;
    info.m_isSequencer = member.peerId == m_sequencerPeerId;
    info.m_hasDirectLink = !member.link.IsNULL();
    info.m_reason = reason;
    Emit( eventid, &eventData );
}

/*-------------------------------------------------------------------------*/

CDRNSession::CMember*
CDRNSession::GetMember( UInt32 peerId ) const
{GUCEF_TRACE;
    if ( 0 == peerId || peerId >= m_members.size() )
        return GUCEF_NULL;
    return m_members[ peerId ];
}

/*-------------------------------------------------------------------------*/

CDRNSession::CMember*
CDRNSession::GetOrAddMember( UInt32 peerId )
{GUCEF_TRACE;

    if ( 0 == peerId || peerId > MaxMemberPeerId )
        return GUCEF_NULL;
    if ( peerId >= m_members.size() )
        m_members.resize( peerId + 1, GUCEF_NULL );
    CMember* member = m_members[ peerId ];
    if ( GUCEF_NULL == member )
    {
        member = GUCEF_NEW CMember();
        member->peerId = peerId;
        m_members[ peerId ] = member;
        ++m_memberCount;
    }
    return member;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::BindLink( CDRNPeerLink* link, CMember* member )
{GUCEF_TRACE;

    link->SetSessionBinding( this, member->peerId );
    if ( m_meshLinks->IsStandbyPair( member->peerId ) )
        member->standbyLink = link->GetSharedPtr();
    else
    {
        member->link = link->GetSharedPtr();
        if ( !IsSequencer() && member->peerId == m_sequencerPeerId )
        {
            CDRNPeerLinkPtr oldLink = m_sequencerLink;
            UInt64 now = CDRNClock::NowInMicroseconds();
            UInt64 heldTime = m_heldSessionTime + ( now - m_heldSessionTimeSince );
            const bool isHeld = 0 != m_heldSessionTimeSince;
            // each link has its own estimate of the clock at the other end: the time of the session does not go back with another one
            if ( isHeld || ( !oldLink.IsNULL() && oldLink != member->link ) )
                m_sessionTimeFloor = GetSessionTime();
            m_sequencerLink = member->link;
            m_heldSessionTimeSince = 0;
            if ( isHeld && m_epochPeerId != m_sequencerPeerId )
            {
                m_sessionEpoch = link->GetEstimatedRemoteTime( now ) - heldTime;
                m_epochPeerId = m_sequencerPeerId;
            }
        }
    }
    m_meshLinks->OnLinkBound( member->peerId );
    OnMemberLinkUp( member->peerId );
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink*
CDRNSession::GetSequencerLink( void ) const
{GUCEF_TRACE;
    return m_sequencerLink.IsNULL() ? GUCEF_NULL : const_cast< CDRNPeerLink* >( m_sequencerLink.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::Host( const CDRNSessionSettings& settings )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );

    if ( SESSIONSTATE_IDLE != m_state && SESSIONSTATE_CLOSED != m_state )
        return false;
    if ( settings.m_sessionName.IsNULLOrEmpty() || GUCEF_NULL != m_node->FindSession( settings.m_sessionName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host a session without a name or with the name of another session: \"" << settings.m_sessionName << "\"" );
        return false;
    }
    CORE::CString whyNot;
    if ( !settings.m_securityPolicy.CanBeHonoured( whyNot ) || !m_node->GetSettings().m_securityPolicy.CanBeHonoured( whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host \"" << settings.m_sessionName << "\": " << whyNot );
        return false;
    }
    if ( settings.m_lockstep.IsEnabled() && !settings.m_lockstep.IsValid( &whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host \"" << settings.m_sessionName << "\" as a lockstep session: " << whyNot );
        return false;
    }
    if ( settings.m_leaderElection.m_enabled && !settings.m_leaderElection.IsValid( &whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host \"" << settings.m_sessionName << "\" with a leader election: " << whyNot );
        return false;
    }
    if ( settings.m_securityPolicy.m_relayOnly && !settings.m_allowRelayOnlyMembers )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host \"" << settings.m_sessionName << "\": the security policy is relay only for all members and allowRelayOnlyMembers is false" );
        return false;
    }
    if ( !m_meshLinks->CanHonourSettings( settings, whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot host \"" << settings.m_sessionName << "\": " << whyNot );
        return false;
    }
    if ( !m_lockstep->Close() )
        return false;

    m_replicator->Reset();
    m_bulkTransfers->Reset();
    m_resources->Reset();
    m_latencyGrid = GUCEF_NULL;
    m_nextLatencyPublish = 0;
    ResetParts();
    m_settings = settings;
    m_topology = settings.m_topology;
    m_localPeerId = 1;
    m_sequencerPeerId = 1;
    m_nextPeerId = 2;
    m_sessionEpoch = CDRNClock::NowInMicroseconds();

    CMember* self = GetOrAddMember( m_localPeerId );
    self->nodeId = m_node->GetSettings().m_nodeId;
    self->endpoints = m_meshLinks->GetAdvertisedEndpoints();
    self->known = true;
    self->isLocal = true;
    m_state = SESSIONSTATE_HOSTING;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Hosting \"" << m_settings.m_sessionName << "\" as " << CDRNSessionSettings::TopologyToString( m_topology ) );
    if ( IsElectionOn() )
    {
        CDRNLeaderRoster roster;
        m_rosterService->BuildRoster( roster );
        roster.m_hasWitness = GUCEF_NULL != m_leaderService->GetWitness();
        m_rosterService->AdoptRoster( roster );
        for ( UInt32 i=0; i<PartCount; ++i )
            m_parts[ i ]->OnHosting();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::Join( const CDRNEndpointList& host, const CDRNSessionSettings& settings, const CDRNAuthSettings* credentials )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );

    if ( SESSIONSTATE_IDLE != m_state && SESSIONSTATE_CLOSED != m_state )
        return false;
    if ( settings.m_sessionName.IsNULLOrEmpty() || host.IsEmpty() )
        return false;

    CORE::CString whyNot;
    if ( !settings.m_securityPolicy.CanBeHonoured( whyNot ) || !m_node->GetSettings().m_securityPolicy.CanBeHonoured( whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot join \"" << settings.m_sessionName << "\": " << whyNot );
        return false;
    }
    const CORE::CString& authenticatorType = GUCEF_NULL != credentials ? credentials->authenticatorType : m_node->GetSettings().m_auth.authenticatorType;
    if ( !settings.m_securityPolicy.IsAuthenticatorAllowed( authenticatorType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot join \"" << settings.m_sessionName << "\": the security policy does not allow the authenticator \"" << authenticatorType << "\"" );
        return false;
    }
    if ( !m_meshLinks->CanHonourSettings( settings, whyNot ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot join \"" << settings.m_sessionName << "\": " << whyNot );
        return false;
    }
    CDRNEndpointList allowedHost;
    for ( UInt32 i=0; i<host.GetCount(); ++i )
    {
        if ( CDRNMeshLinks::IsEndpointAllowed( settings, host.Get( i ) ) )
            allowedHost.Add( host.Get( i ) );
    }
    if ( allowedHost.IsEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Cannot join \"" << settings.m_sessionName << "\": the security policy allows none of the host's endpoints" );
        return false;
    }
    if ( !StartJoining( settings ) )
        return false;

    m_joinConnector = m_node->Connect( allowedHost, credentials );
    m_observer.SubscribeTo( m_joinConnector.GetPointerAlways() );
    if ( m_joinConnector->IsDone() )
    {
        OnConnectorDone( m_joinConnector.GetPointerAlways(), m_joinConnector->HasSucceeded() );
        return SESSIONSTATE_JOINING == m_state;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::StartJoining( const CDRNSessionSettings& settings )
{GUCEF_TRACE;

    if ( !m_lockstep->Close() )
        return false;

    m_replicator->Reset();
    m_bulkTransfers->Reset();
    m_resources->Reset();
    m_latencyGrid = GUCEF_NULL;
    m_nextLatencyPublish = 0;
    ResetParts();
    m_settings = settings;
    m_topology = settings.m_topology;
    m_localPeerId = 0;
    m_sequencerPeerId = 0;
    m_state = SESSIONSTATE_JOINING;
    m_joinDeadline = CDRNClock::NowInMicroseconds() + (UInt64) m_settings.m_joinTimeoutMs * 1000;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::NotifyOtherSideStays( UInt32 otherPeerId )
{GUCEF_TRACE;

    CORE::TCloneableUInt32 eventData( otherPeerId );
    Emit( OtherSideStaysEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::JoinOtherSide( const CDRNPeerLinkPtr& otherLink, UInt32 otherPeerId, const CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    // what is given here can belong to what ends
    CDRNPeerLinkPtr link = otherLink;
    const CORE::CDynamicBuffer ownTicket( ticket );
    const UInt32 ownPeerId = m_localPeerId;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: The side of member " << otherPeerId << " of \"" << m_settings.m_sessionName << "\" stays, this one ends and joins it" );
    SendLeave();
    CloseSession( DRN_LEAVE_FOR_OTHER_SIDE, true );
    if ( SESSIONSTATE_CLOSED != m_state || DRN_LEAVE_FOR_OTHER_SIDE != m_closeReason )
    {
        // the application began something else
        if ( !link->IsClosed() )
            link->Close( DRN_LINKREASON_CLOSED_BY_APP, "not joined" );
        return;
    }
    const CDRNSessionSettings settings( m_settings );
    if ( link->IsClosed() || !StartJoining( settings ) )
    {
        if ( !link->IsClosed() )
            link->Close( DRN_LINKREASON_CLOSED_BY_APP, "not joined" );
        FailJoin( "could not join the side that stays" );
        return;
    }
    m_sequencerLink = link;
    link->SetSessionBinding( this, 0 );
    m_meshLinks->SendJoin( link.GetPointerAlways(), ownPeerId, GetJoinFlags( *link.GetPointerAlways() ), ownTicket );
    link->Flush();
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::Leave( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );

    if ( IsElectionOn() && IsSequencer() && m_leaderService->HandOverAndLeave() )
        return;
    SendLeave();
    if ( SESSIONSTATE_CLOSED != m_state && SESSIONSTATE_IDLE != m_state )
        CloseSession( DRN_LEAVE_LEFT, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SendLeave( void )
{GUCEF_TRACE;

    if ( !IsActive() )
        return;
    UInt8 payload[ 16 ];
    UInt32 size = CDRNWireWriter::EncodeVarUInt64( m_localPeerId, payload );
    size += CDRNWireWriter::EncodeVarUInt64( IsSequencer() ? DRN_LEAVE_SESSION_CLOSED : DRN_LEAVE_LEFT, payload + size );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        // over standby links as well: without a leader nobody passes it on
        CDRNPeerLink* link = GUCEF_NULL == m_members[ i ] ? GUCEF_NULL : GetAnyLink( *m_members[ i ] );
        if ( GUCEF_NULL != link )
            link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_LEAVE, payload, size );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::Shutdown( void )
{GUCEF_TRACE;

    SendLeave();
    CloseSession( DRN_LEAVE_SESSION_CLOSED, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::CloseSession( UInt32 reason, bool notify, const CORE::CString& text )
{GUCEF_TRACE;

    m_closeReason = reason;
    m_closeText = text;
    bool wasActive = SESSIONSTATE_CLOSED != m_state && SESSIONSTATE_IDLE != m_state;
    m_state = SESSIONSTATE_CLOSED;

    if ( !m_joinConnector.IsNULL() )
    {
        m_observer.UnsubscribeFrom( *m_joinConnector.GetPointerAlways() );
        m_joinConnector->Cancel();
        m_joinConnector.Unlink();
    }

    m_meshLinks->Reset();
    ResetParts();
    TMemberVector members;
    members.swap( m_members );
    m_memberCount = 0;
    for ( UInt32 i=0; i<members.size(); ++i )
    {
        CMember* member = members[ i ];
        if ( GUCEF_NULL == member )
            continue;
        if ( !member->link.IsNULL() )
        {
            member->link->SetSessionBinding( GUCEF_NULL, 0 );
            member->link->Close( DRN_LINKREASON_CLOSED_BY_APP, "session closed" );
        }
        if ( !member->standbyLink.IsNULL() )
        {
            member->standbyLink->SetSessionBinding( GUCEF_NULL, 0 );
            member->standbyLink->Close( DRN_LINKREASON_CLOSED_BY_APP, "session closed" );
        }
        GUCEF_DELETE member;
    }
    members.clear();

    if ( !m_sequencerLink.IsNULL() )
    {
        m_sequencerLink->SetSessionBinding( GUCEF_NULL, 0 );
        if ( !m_sequencerLink->IsClosed() )
            m_sequencerLink->Close( DRN_LINKREASON_CLOSED_BY_APP, "session closed" );
        m_sequencerLink.Unlink();
    }

    if ( wasActive )
    {
        for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT; ++i )
        {
            if ( GUCEF_NULL != m_components[ i ] )
                m_components[ i ]->OnSessionClosed( *this );
        }
        if ( notify )
        {
            CORE::TCloneableUInt32 eventData( reason );
            Emit( SessionClosedEvent, &eventData );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::FailJoin( const CORE::CString& reason )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Joining \"" << m_settings.m_sessionName << "\" failed: " << reason );
    CloseSession( DRN_LEAVE_LINK_LOST, false );
    CORE::TCloneableString eventData( reason );
    Emit( JoinFailedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnInternalNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ )
{GUCEF_TRACE;

    if ( CDRNConnector::ConnectedEvent == eventid )
        OnConnectorDone( static_cast< CDRNConnector* >( notifier ), true );
    else
    if ( CDRNConnector::ConnectFailedEvent == eventid )
        OnConnectorDone( static_cast< CDRNConnector* >( notifier ), false );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnConnectorDone( CDRNConnector* connector, bool succeeded )
{GUCEF_TRACE;

    m_observer.UnsubscribeFrom( *connector );

    if ( !m_joinConnector.IsNULL() && connector == m_joinConnector.GetPointerAlways() )
    {
        CDRNConnectorPtr joinConnector = m_joinConnector;
        m_joinConnector.Unlink();
        if ( SESSIONSTATE_JOINING != m_state )
            return;
        if ( !succeeded )
        {
            FailJoin( "could not link with the host" );
            return;
        }
        m_sequencerLink = joinConnector->GetLink();
        m_sequencerLink->SetSessionBinding( this, 0 );
        m_meshLinks->SendJoin( m_sequencerLink.GetPointerAlways(), 0, GetJoinFlags( *m_sequencerLink.GetPointerAlways() ), CORE::CDynamicBuffer() );
        m_sequencerLink->Flush();
        return;
    }

    // a link with another member
    m_meshLinks->OnConnectorDone( connector, succeeded );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SendMemberList( CDRNPeerLink* link )
{GUCEF_TRACE;

    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && m_members[ i ]->known )
            ++count;
    writer.WriteVarUInt32( count );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        CMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || !member->known )
            continue;
        writer.WriteVarUInt32( member->peerId );
        writer.WriteString( member->nodeId );
        writer.WriteString( m_meshLinks->GetEndpointsOf( member->peerId ) );
    }
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_MEMBER_LIST, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SendMemberRemoved( CDRNPeerLink* link, UInt32 peerId, UInt32 reason )
{GUCEF_TRACE;

    UInt8 payload[ 16 ];
    UInt32 size = CDRNWireWriter::EncodeVarUInt64( peerId, payload );
    size += CDRNWireWriter::EncodeVarUInt64( reason, payload + size );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_MEMBER_REMOVED, payload, size );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnJoinRequest( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.m_payload );
    CORE::CString sessionName;
    UInt32 peerId = 0;
    UInt32 flags = 0;
    CORE::CString nodeId;
    CORE::CString endpoints;
    if ( !reader.ReadString( sessionName ) || !reader.ReadVarUInt32( peerId ) || !reader.ReadVarUInt32( flags ) ||
         !reader.ReadString( nodeId ) || !reader.ReadString( endpoints ) )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "malformed JOIN", 0, 0 );
        return;
    }
    CDRNMeshLinks::LimitTexts( nodeId, endpoints );
    if ( GUCEF_NULL != link->GetSession() )
    {
        // the link of a member stays with that member
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "this link has joined", 0, flags & DRN_JOIN_FLAG_MESH );
        return;
    }
    if ( link->IsInitiator() )
    {
        // only the side that makes a link authenticates itself, and it is the one that joins
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "this node made the link", 0, flags & DRN_JOIN_FLAG_MESH );
        return;
    }
    if ( !m_meshLinks->IsLinkAllowed( *link ) )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "the security policy of the session does not allow this channel", 0, flags & DRN_JOIN_FLAG_MESH );
        return;
    }

    if ( 0 != ( flags & DRN_JOIN_FLAG_MESH ) )
    {
        // peer to peer: a member links with us directly
        m_meshLinks->OnMeshJoin( link, peerId, reader );
        return;
    }

    if ( SESSIONSTATE_HOSTING != m_state )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_NOT_HOSTING, "this node does not host the session", 0, 0 );
        return;
    }
    if ( IsElectionOn() && !m_leaderService->IsLed() )
    {
        // no roster can name it before there is a leader with a quorum
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_NOT_HOSTING, "the session is about to change its leader", 0, 0 );
        return;
    }
    if ( IsElectionOn() && ( link->GetRemoteProtocolMinor() < DRN_PROTOCOL_MINOR_LEADER_ELECTION || 0 == ( flags & DRN_JOIN_FLAG_LEADER_ELECTION ) ) )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "the session has a leader election, which needs DRN protocol 2." + CORE::UInt32ToString( DRN_PROTOCOL_MINOR_LEADER_ELECTION ), 0, 0 );
        return;
    }
    if ( 0 != ( flags & DRN_JOIN_FLAG_RELAY_ONLY ) && !m_settings.m_allowRelayOnlyMembers )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_RELAY_ONLY_REFUSED, "the session takes no members that link through relays only", 0, 0 );
        return;
    }
    if ( !m_node->GetAccessPolicy().MayJoin( *link, m_settings.m_sessionName ) )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_DENIED, "not allowed to join", 0, 0 );
        return;
    }
    RemoveLostNewcomers( true );
    if ( SESSIONSTATE_HOSTING != m_state || link->IsClosed() || GUCEF_NULL != link->GetSession() )
        return;     // the application was asked, and told of members that left: it can end the session or the link
    if ( IsFull() || m_nextPeerId > MaxMemberPeerId )
    {
        m_meshLinks->SendJoinedReply( link, DRN_JOIN_SESSION_FULL, "the session is full", 0, 0 );
        return;
    }

    // the other one of two members that went on apart proves that it was a member, and is that member again
    CORE::CDynamicBuffer proof;
    const bool isReturning = IsElectionOn() && 0 != peerId && peerId < m_nextPeerId && GUCEF_NULL == GetMember( peerId ) &&
                             CDRNMeshLinks::ReadTicket( reader, proof ) && m_reconnector->IsApart( *link, peerId, proof );
    UInt32 newPeerId = isReturning ? peerId : m_nextPeerId++;
    CMember* member = GetOrAddMember( newPeerId );
    member->nodeId = nodeId;
    member->endpoints = endpoints;
    member->known = true;
    member->joinFlags = flags;
    member->joinedTime = CDRNClock::NowInMicroseconds();
    BindLink( link, member );

    m_meshLinks->GiveTickets( newPeerId );
    UInt32 joinedFlags = m_settings.m_lockstep.IsEnabled() ? DRN_JOIN_FLAG_LOCKSTEP : 0;
    if ( IsElectionOn() )
        joinedFlags |= DRN_JOIN_FLAG_LEADER_ELECTION;
    m_meshLinks->SendJoinedReply( link, DRN_JOIN_OK, CORE::CString::Empty, newPeerId, joinedFlags );
    if ( IsElectionOn() )
    {
        for ( UInt32 i=0; i<PartCount && IsElectionOn() && IsKnownMember( newPeerId ); ++i )
            m_parts[ i ]->OnMemberAdmitted( newPeerId );
    }
    // the application heard of the changes this made, and can have ended all of it
    member = GetMember( newPeerId );
    if ( SESSIONSTATE_HOSTING != m_state || GUCEF_NULL == member || member->link.GetPointerAlways() != link )
        return;
    SendMemberList( link );
    m_meshLinks->IntroduceMember( newPeerId );

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Member " << newPeerId << " joined \"" << m_settings.m_sessionName << "\"" );
    TellMemberJoined( newPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsKnownMember( UInt32 peerId ) const
{GUCEF_TRACE;

    const CMember* member = GetMember( peerId );
    return IsActive() && GUCEF_NULL != member && member->known;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::TellMemberJoined( UInt32 peerId )
{GUCEF_TRACE;

    // whoever is told can remove the member or end the session: nobody hears after that that it joined
    if ( !IsKnownMember( peerId ) )
        return false;
    EmitMemberEvent( MemberJoinedEvent, *GetMember( peerId ), 0 );
    for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT && IsKnownMember( peerId ); ++i )
    {
        if ( GUCEF_NULL != m_components[ i ] )
            m_components[ i ]->OnMemberJoined( *this, peerId );
    }
    for ( UInt32 i=0; i<PartCount && IsElectionOn() && IsKnownMember( peerId ); ++i )
        m_parts[ i ]->OnMemberJoined( peerId );
    return IsKnownMember( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsFull( void ) const
{GUCEF_TRACE;

    return ( 0 != m_settings.m_maxMembers && m_memberCount >= m_settings.m_maxMembers ) || ( IsElectionOn() && m_memberCount >= DRN_MAX_ROSTER_MEMBERS );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::RemoveLostNewcomers( bool isPlaceNeeded )
{GUCEF_TRACE;

    // a member that a roster names stays until it leaves in good order or the members drop it. One that no roster names yet
    // has no vote: it has the time to come back, unless another one needs the place
    if ( !IsElectionOn() || !IsSequencer() || 0 == m_rosterService->GetRoster().m_version )
        return;
    const UInt64 now = CDRNClock::NowInMicroseconds();
    TDRNPeerIdVector lost;
    UInt32 longestPeerId = 0;
    UInt64 longestHeardTime = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || member->isLocal || !member->known || 0 == member->joinedTime ||
             m_rosterService->IsNamed( member->peerId ) || m_rosterService->IsHeard( member->peerId ) )
            continue;
        const CDRNPeerLink* link = GetAnyLink( *member );
        UInt64 heardTime = GUCEF_NULL != link && link->GetLastReceiveTime() > member->heardTime ? link->GetLastReceiveTime() : member->heardTime;
        if ( heardTime < member->joinedTime )
            heardTime = member->joinedTime;
        if ( now > heardTime + (UInt64) m_settings.m_leaderElection.m_askAfterMs * 1000 )
            lost.push_back( member->peerId );
        else
        if ( 0 == longestPeerId || heardTime < longestHeardTime )
        {
            longestPeerId = member->peerId;
            longestHeardTime = heardTime;
        }
    }
    if ( isPlaceNeeded && lost.empty() && 0 != longestPeerId && IsFull() )
        lost.push_back( longestPeerId );
    for ( UInt32 i=0; i<lost.size() && IsElectionOn() && IsSequencer(); ++i )
        RemoveMember( lost[ i ], DRN_LEAVE_LINK_LOST, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    if ( m_meshLinks->HoldUntilProven( link, message ) )
        return;
    if ( DRN_MSGCLASS_SESSION == message.m_msgClass )
    {
        HandleSessionMessage( link, message );
        return;
    }
    // a member that is elected gets what it needs from the others before it leads
    if ( IsStandbyLink( link ) && !m_leaderService->IsLeaderToBe( link->GetSessionPeerId() ) && !m_leaderService->IsTakingOver() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Member " << link->GetSessionPeerId() << " sent data over a standby link, class " << message.m_msgClass << " opcode " << message.m_opcode );
        return;
    }
    if ( DRN_MSGCLASS_APP == message.m_msgClass )
    {
        HandleAppMessage( link, message );
        return;
    }
    if ( message.m_msgClass < DRN_MSGCLASS_COUNT )
    {
        CIDRNSessionComponent* component = m_components[ message.m_msgClass ];
        if ( GUCEF_NULL != component )
        {
            // a component takes only the packet kinds it can judge: AEAD unless it says otherwise
            if ( DRN_PACKETKIND_AEAD != message.m_packetKind && !component->MayAcceptPacketKind( message ) )
            {
                link->RefuseDowngrade( message.m_msgClass, message.m_opcode, message.m_packetKind, "the session component takes sealed messages only" );
                return;
            }
            component->OnSessionMessage( *this, *link, link->GetSessionPeerId(), message );
            return;
        }
    }
    m_node->OnUnhandledMessage( *link, message, "no component of the session takes the class" );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleSessionMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.m_payload );
    switch ( message.m_opcode )
    {
        case DRN_SESSION_MEMBER_LIST:
        case DRN_SESSION_MEMBER_ADDED:
        case DRN_SESSION_MEMBER_REMOVED:
        case DRN_SESSION_CONNECT_TO:
        {
            // for the sequencer to say, over its own link
            if ( IsSequencer() || link != GetSequencerLink() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Member " << link->GetSessionPeerId() << " sent message " << message.m_opcode << ", which only the sequencer may send" );
                return;
            }
            break;
        }
        default: break;
    }
    switch ( message.m_opcode )
    {
        case DRN_SESSION_JOIN:              OnJoinRequest( link, message ); break;
        case DRN_SESSION_JOINED:            HandleJoined( link, reader ); break;
        case DRN_SESSION_MEMBER_LIST:       HandleMemberList( reader ); break;
        case DRN_SESSION_MEMBER_ADDED:      HandleMemberAdded( reader ); break;
        case DRN_SESSION_MEMBER_REMOVED:    HandleMemberRemoved( reader ); break;
        case DRN_SESSION_CONNECT_TO:        m_meshLinks->OnConnectTo( reader ); break;
        case DRN_SESSION_LEAVE:             HandleLeave( link, reader ); break;
        default:
        {
            if ( CDRNLeadershipProtocol::IsLeadershipOpcode( message.m_opcode ) )
                HandlePartMessage( link, message.m_opcode, reader );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleJoined( CDRNPeerLink* link, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 result = DRN_JOIN_DENIED;
    CORE::CString reason;
    UInt32 peerId = 0;
    UInt32 flags = 0;
    UInt8 topology = 0;
    UInt32 sequencerPeerId = 0;
    UInt64 sessionEpoch = 0;
    reader.ReadVarUInt32( result );
    reader.ReadString( reason );
    bool complete = reader.ReadVarUInt32( peerId ) && reader.ReadVarUInt32( flags ) && reader.ReadUInt8( topology ) &&
                    reader.ReadVarUInt32( sequencerPeerId ) && reader.ReadVarUInt64( sessionEpoch );

    if ( 0 != ( flags & DRN_JOIN_FLAG_MESH ) )
    {
        // the answer of a member we linked with directly
        m_meshLinks->OnMeshJoined( link, complete && DRN_JOIN_OK == result, peerId, reader );
        return;
    }

    if ( SESSIONSTATE_JOINING != m_state || link != GetSequencerLink() )
        return;

    if ( DRN_JOIN_OK == result && ( !complete || 0 == peerId || peerId > MaxMemberPeerId || 0 == sequencerPeerId || sequencerPeerId > MaxMemberPeerId ||
                                    peerId == sequencerPeerId || topology > DRN_TOPOLOGY_PEER_TO_PEER ||
                                    ( sessionEpoch > CDRNLatencyMeter::MaxStatedTime && 0 - sessionEpoch > CDRNLatencyMeter::MaxStatedTime ) ) )
    {
        FailJoin( "an answer of the host that cannot be" );
        return;
    }
    if ( DRN_JOIN_OK != result )
    {
        FailJoin( reason.IsNULLOrEmpty() ? CORE::CString( "the host refused" ) : reason );
        return;
    }

    m_localPeerId = peerId;
    m_topology = (TDRNTopology) topology;
    m_sequencerPeerId = sequencerPeerId;
    m_sessionEpoch = sessionEpoch;
    m_epochPeerId = sequencerPeerId;
    m_settings.m_lockstep.SetIsEnabled( 0 != ( flags & DRN_JOIN_FLAG_LOCKSTEP ) );
    m_settings.m_leaderElection.m_enabled = 0 != ( flags & DRN_JOIN_FLAG_LEADER_ELECTION );
    m_state = SESSIONSTATE_MEMBER;

    CMember* sequencer = GetOrAddMember( sequencerPeerId );
    BindLink( link, sequencer );
    CMember* self = GetOrAddMember( m_localPeerId );
    self->isLocal = true;
    self->known = true;
    self->nodeId = m_node->GetSettings().m_nodeId;
    self->endpoints = m_meshLinks->GetAdvertisedEndpoints();
    m_meshLinks->OnHostJoined( reader );
    if ( IsElectionOn() )
    {
        for ( UInt32 i=0; i<PartCount; ++i )
            m_parts[ i ]->OnJoined();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleMemberList( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( SESSIONSTATE_MEMBER != m_state )
        return;

    // all of it is read before any of it counts. An entry takes three bytes at least
    UInt32 count = 0;
    TDRNSessionMemberInfoVector listed;
    CORE::CString::StringVector endpointTexts;
    bool isComplete = reader.ReadVarUInt32( count ) && count <= reader.GetRemaining() / 3;
    for ( UInt32 i=0; i<count && isComplete; ++i )
    {
        CDRNSessionMemberInfo info;
        CORE::CString endpoints;
        isComplete = reader.ReadVarUInt32( info.m_peerId ) && reader.ReadString( info.m_nodeId ) && reader.ReadString( endpoints );
        CDRNMeshLinks::LimitTexts( info.m_nodeId, endpoints );
        listed.push_back( info );
        endpointTexts.push_back( endpoints );
    }
    if ( !isComplete )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: The list of members of \"" << m_settings.m_sessionName << "\" is damaged" );
        if ( m_hasMemberList )
            return;
        SendLeave();
        FailJoin( "the list of members is damaged" );
        return;
    }

    m_hasMemberList = true;
    GUCEF::vector< UInt32 > added;
    for ( UInt32 i=0; i<listed.size(); ++i )
    {
        UInt32 peerId = listed[ i ].m_peerId;
        CMember* member = GetOrAddMember( peerId );
        if ( GUCEF_NULL == member || member->isLocal )
            continue;
        member->nodeId = listed[ i ].m_nodeId;
        member->endpoints = endpointTexts[ i ];
        if ( !member->known )
        {
            member->known = true;
            added.push_back( peerId );
        }
    }

    for ( UInt32 i=0; i<added.size(); ++i )
    {
        TellMemberJoined( added[ i ] );
        if ( SESSIONSTATE_MEMBER != m_state )
            return;
    }

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Joined \"" << m_settings.m_sessionName << "\" as peer " << m_localPeerId );
    CORE::TCloneableUInt32 eventData( m_localPeerId );
    Emit( JoinedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleMemberAdded( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 peerId = 0;
    CORE::CString nodeId;
    CORE::CString endpoints;
    if ( !reader.ReadVarUInt32( peerId ) || !reader.ReadString( nodeId ) || !reader.ReadString( endpoints ) )
        return;
    if ( SESSIONSTATE_MEMBER != m_state || peerId == m_localPeerId )
        return;
    CDRNMeshLinks::LimitTexts( nodeId, endpoints );

    CMember* member = GetOrAddMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    member->nodeId = nodeId;
    member->endpoints = endpoints;
    m_meshLinks->OnMemberAdded( peerId, reader );
    if ( member->known )
        return;
    member->known = true;
    if ( TellMemberJoined( peerId ) )
        m_meshLinks->AnswerHeldJoins( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleMemberRemoved( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 peerId = 0;
    UInt32 reason = 0;
    if ( !reader.ReadVarUInt32( peerId ) )
        return;
    reader.ReadVarUInt32( reason );
    // the sequencer goes with LEAVE or with its link
    if ( SESSIONSTATE_MEMBER != m_state || peerId == m_sequencerPeerId )
        return;
    RemoveMember( peerId, reason, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleLeave( CDRNPeerLink* link, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 peerId = 0;
    UInt32 reason = 0;
    reader.ReadVarUInt32( peerId );
    reader.ReadVarUInt32( reason );

    UInt32 linkPeerId = link->GetSessionPeerId();
    if ( !IsSequencer() && link == GetSequencerLink() && linkPeerId == m_sequencerPeerId )
    {
        // the host ends the session, unless another member takes over
        if ( !IsElectionOn() || !m_leaderService->OnLeaderLeft() )
            CloseSession( DRN_LEAVE_SESSION_CLOSED, true );
        return;
    }
    if ( IsSequencer() )
    {
        RemoveMember( linkPeerId, DRN_LEAVE_LEFT, true );
        return;
    }

    // a member we have a direct link with leaves, the sequencer tells us about the membership
    if ( IsElectionOn() && !m_leaderService->IsLed() )
        m_leaderService->OnOtherLeft( linkPeerId );     // it cannot hear it
    CMember* member = GetMember( linkPeerId );
    if ( GUCEF_NULL != member && ( member->link.GetPointerAlways() == link || member->standbyLink.GetPointerAlways() == link ) )
    {
        link->SetSessionBinding( GUCEF_NULL, 0 );
        m_meshLinks->OnMemberLeaves( linkPeerId );
        OnMemberLinkLost( linkPeerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::RemoveMember( UInt32 peerId, UInt32 reason, bool announce )
{GUCEF_TRACE;

    CMember* member = GetMember( peerId );
    if ( GUCEF_NULL == member || member->isLocal )
        return;

    m_members[ peerId ] = GUCEF_NULL;
    --m_memberCount;

    m_meshLinks->OnMemberRemoved( peerId );
    if ( !member->link.IsNULL() )
    {
        member->link->SetSessionBinding( GUCEF_NULL, 0 );
        if ( !member->link->IsClosed() )
            member->link->Close( DRN_LINKREASON_CLOSED_BY_APP, "left the session" );
    }
    if ( !member->standbyLink.IsNULL() )
    {
        member->standbyLink->SetSessionBinding( GUCEF_NULL, 0 );
        if ( !member->standbyLink->IsClosed() )
            member->standbyLink->Close( DRN_LINKREASON_CLOSED_BY_APP, "left the session" );
    }

    if ( announce && IsSequencer() )
    {
        for ( UInt32 i=0; i<m_members.size(); ++i )
        {
            CMember* other = m_members[ i ];
            if ( GUCEF_NULL != other && !other->isLocal && !other->link.IsNULL() )
                SendMemberRemoved( other->link.GetPointerAlways(), peerId, reason );
        }
    }

    if ( GUCEF_NULL != m_latencyGrid && IsSequencer() )
        m_latencyGrid->RemoveKey( CORE::CVariant( peerId ) );

    if ( member->known )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Member " << peerId << " left \"" << m_settings.m_sessionName << "\"" );
        EmitMemberEvent( MemberLeftEvent, *member, reason );
        for ( UInt32 c=0; c<DRN_MSGCLASS_COUNT; ++c )
        {
            if ( GUCEF_NULL != m_components[ c ] )
                m_components[ c ]->OnMemberLeft( *this, peerId );
        }
        for ( UInt32 p=0; p<PartCount && IsElectionOn(); ++p )
            m_parts[ p ]->OnMemberRemoved( peerId, reason );
    }
    GUCEF_DELETE member;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnLinkClosed( CDRNPeerLink* link )
{GUCEF_TRACE;

    UInt32 peerId = link->GetSessionPeerId();
    link->SetSessionBinding( GUCEF_NULL, 0 );

    if ( SESSIONSTATE_CLOSED == m_state || SESSIONSTATE_IDLE == m_state )
        return;

    if ( link == GetSequencerLink() )
    {
        if ( SESSIONSTATE_JOINING == m_state )
            FailJoin( "the link with the host closed" );
        else
        if ( IsElectionOn() )
            OnSequencerLinkLost();
        else
            CloseSession( DRN_LEAVE_LINK_LOST, true );
        return;
    }

    if ( m_meshLinks->OnPendingLinkClosed( link, peerId ) )
        return;
    CMember* member = GetMember( peerId );
    if ( GUCEF_NULL == member || ( member->link.GetPointerAlways() != link && member->standbyLink.GetPointerAlways() != link ) )
        return;

    if ( IsSequencer() && !IsElectionOn() )
    {
        RemoveMember( peerId, DRN_LEAVE_LINK_LOST, true );
        return;
    }
    // with an election the member is missing, not gone
    if ( link->GetLastReceiveTime() > member->heardTime )
        member->heardTime = link->GetLastReceiveTime();
    m_meshLinks->OnDirectLinkGone( peerId );
    OnMemberLinkLost( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendAppEnvelope( CDRNPeerLink* link, UInt32 fromPeer, UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize )
{GUCEF_TRACE;
    UInt8 header[ 16 ];
    UInt32 headerSize = CDRNWireWriter::EncodeVarUInt64( fromPeer, header );
    headerSize += CDRNWireWriter::EncodeVarUInt64( toPeer, header + headerSize );
    header[ headerSize++ ] = flags;
    return link->SendGather( lane, DRN_MSGCLASS_APP, DRN_APP_MESSAGE, header, headerSize, data, dataSize );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendAppMessage( UInt32 toPeer, UInt8 lane, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    return SendAppMessage( toPeer, lane, data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendAppMessage( UInt32 toPeer, UInt8 lane, const void* data, UInt32 dataSize )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );

    if ( ( SESSIONSTATE_MEMBER != m_state && SESSIONSTATE_HOSTING != m_state ) || lane >= DRN_LANE_COUNT || toPeer == m_localPeerId )
        return false;

    if ( IsSequencer() )
    {
        if ( 0 == toPeer )
        {
            bool allSent = true;
            for ( UInt32 i=0; i<m_members.size(); ++i )
            {
                CMember* member = m_members[ i ];
                if ( GUCEF_NULL != member && !member->isLocal && !member->link.IsNULL() )
                    allSent = SendAppEnvelope( member->link.GetPointerAlways(), m_localPeerId, 0, 0, lane, data, dataSize ) && allSent;
            }
            return allSent;
        }
        CMember* member = GetMember( toPeer );
        if ( GUCEF_NULL == member || member->link.IsNULL() )
            return false;
        return SendAppEnvelope( member->link.GetPointerAlways(), m_localPeerId, toPeer, 0, lane, data, dataSize );
    }

    if ( DRN_TOPOLOGY_CLIENT_SERVER == m_topology )
    {
        UInt8 flags = toPeer == m_sequencerPeerId ? 0 : DRN_APP_FLAG_FORWARD;
        return SendOverLeader( toPeer, flags, lane, data, dataSize );
    }

    // peer to peer: directly where there is a link, through the sequencer where there is none yet
    if ( 0 == toPeer )
    {
        bool allSent = true;
        for ( UInt32 i=0; i<m_members.size(); ++i )
        {
            CMember* member = m_members[ i ];
            if ( GUCEF_NULL == member || member->isLocal || !member->known )
                continue;
            if ( !member->link.IsNULL() )
                allSent = SendAppEnvelope( member->link.GetPointerAlways(), m_localPeerId, 0, 0, lane, data, dataSize ) && allSent;
            else
                allSent = SendOverLeader( member->peerId, DRN_APP_FLAG_FORWARD | DRN_APP_FLAG_TO_ALL, lane, data, dataSize ) && allSent;
        }
        return allSent;
    }

    CMember* member = GetMember( toPeer );
    if ( GUCEF_NULL == member || !member->known )
        return false;
    if ( !member->link.IsNULL() )
        return SendAppEnvelope( member->link.GetPointerAlways(), m_localPeerId, toPeer, 0, lane, data, dataSize );
    return SendOverLeader( toPeer, DRN_APP_FLAG_FORWARD, lane, data, dataSize );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendOverLeader( UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize )
{GUCEF_TRACE;

    CDRNPeerLink* sequencerLink = GetSequencerLink();
    if ( !IsElectionOn() || ( GUCEF_NULL != sequencerLink && !m_leaderService->IsElecting() ) )
        return GUCEF_NULL != sequencerLink && SendAppEnvelope( sequencerLink, m_localPeerId, toPeer, flags, lane, data, dataSize );

    // what may get lost is of no use later
    if ( ( DRN_LANE_RELIABLE_ORDERED != lane && DRN_LANE_RELIABLE_UNORDERED != lane ) || m_heldAppMessages.size() >= MaxHeldAppMessages ||
         dataSize > MaxHeldAppBytes || m_heldAppBytes > MaxHeldAppBytes - dataSize )
        return false;
    m_heldAppMessages.push_back( CHeldAppMessage() );
    CHeldAppMessage& held = m_heldAppMessages.back();
    held.toPeer = toPeer;
    held.flags = flags;
    held.lane = lane;
    if ( dataSize > 0 )
        held.data.CopyFrom( 0, dataSize, data );
    m_heldAppBytes += dataSize;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnLeadershipGoesOn( void )
{GUCEF_TRACE;

    THeldAppMessageVector held;
    held.swap( m_heldAppMessages );
    m_heldAppBytes = 0;
    for ( UInt32 i=0; i<held.size(); ++i )
    {
        const CHeldAppMessage& message = held[ i ];
        const CMember* member = GetMember( message.toPeer );
        if ( 0 == message.toPeer )
            SendAppMessage( 0, message.lane, message.data );
        else
        if ( GUCEF_NULL != member && !member->link.IsNULL() )
            SendAppEnvelope( const_cast< CDRNPeerLink* >( member->link.GetPointerAlways() ), m_localPeerId, message.toPeer, (UInt8) ( message.flags & DRN_APP_FLAG_TO_ALL ), message.lane, message.data.GetConstBufferPtr(), message.data.GetDataSize() );
        else
        if ( GUCEF_NULL != member && !IsSequencer() )
            SendOverLeader( message.toPeer, (UInt8) ( message.flags | DRN_APP_FLAG_FORWARD ), message.lane, message.data.GetConstBufferPtr(), message.data.GetDataSize() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::ForwardAppMessage( const CMember& member, UInt32 fromPeer, UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize )
{GUCEF_TRACE;

    if ( member.isLocal || member.peerId == fromPeer || member.link.IsNULL() )
        return;
    CDRNPeerLink* link = const_cast< CDRNPeerLink* >( member.link.GetPointerAlways() );
    bool isReliable = DRN_LANE_RELIABLE_ORDERED == lane || DRN_LANE_RELIABLE_UNORDERED == lane;
    if ( isReliable ? link->GetKeptSendBytes() > MaxForwardKeptBytes : link->GetSendBacklogBytes() > MaxForwardBacklogBytes )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Member " << member.peerId << " is too slow for a message of member " << fromPeer << ", which it does not get" );
        return;
    }
    SendAppEnvelope( link, fromPeer, toPeer, flags, lane, data, dataSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleAppMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    if ( SESSIONSTATE_MEMBER != m_state && SESSIONSTATE_HOSTING != m_state )
        return;

    CDRNWireReader reader( message.m_payload );
    UInt32 fromPeer = 0;
    UInt32 toPeer = 0;
    UInt8 flags = 0;
    if ( !reader.ReadVarUInt32( fromPeer ) || !reader.ReadVarUInt32( toPeer ) || !reader.ReadUInt8( flags ) )
        return;
    const UInt8* data = reader.GetCurrentPtr();
    UInt32 dataSize = reader.GetRemaining();

    // only the sequencer passes on messages of others
    UInt32 linkPeerId = link->GetSessionPeerId();
    if ( linkPeerId != m_sequencerPeerId && fromPeer != linkPeerId )
        return;

    if ( 0 != ( flags & DRN_APP_FLAG_FORWARD ) && IsSequencer() )
    {
        UInt8 forwardFlags = (UInt8) ( flags & DRN_APP_FLAG_TO_ALL );
        if ( 0 == toPeer )
        {
            for ( UInt32 i=0; i<m_members.size(); ++i )
            {
                if ( GUCEF_NULL != m_members[ i ] )
                    ForwardAppMessage( *m_members[ i ], fromPeer, 0, forwardFlags, message.m_lane, data, dataSize );
            }
        }
        else
        if ( toPeer != m_localPeerId )
        {
            CMember* member = GetMember( toPeer );
            if ( GUCEF_NULL != member )
                ForwardAppMessage( *member, fromPeer, toPeer, forwardFlags, message.m_lane, data, dataSize );
        }
    }

    if ( 0 == toPeer || toPeer == m_localPeerId )
        DeliverAppMessage( fromPeer, 0 != ( flags & DRN_APP_FLAG_TO_ALL ) ? 0 : toPeer, message.m_lane, data, dataSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::DeliverAppMessage( UInt32 fromPeer, UInt32 toPeer, UInt8 lane, const UInt8* data, UInt32 dataSize )
{GUCEF_TRACE;

    CDRNAppMessage& appMessage = m_appMessageEvent.GetData();
    appMessage.m_fromPeer = fromPeer;
    appMessage.m_toPeer = toPeer;
    appMessage.m_lane = lane;
    appMessage.m_payload.LinkTo( data, dataSize );
    Emit( AppMessageEvent, &m_appMessageEvent );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::Tick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( SESSIONSTATE_JOINING == m_state && nodeNow >= m_joinDeadline )
    {
        FailJoin( "joining took too long" );
        return;
    }
    if ( SESSIONSTATE_MEMBER != m_state && SESSIONSTATE_HOSTING != m_state )
        return;

    m_meshLinks->Tick( nodeNow );
    for ( UInt32 i=0; i<PartCount && IsElectionOn(); ++i )
        m_parts[ i ]->OnPartTick( nodeNow );
    if ( !IsActive() )
        return;

    if ( m_settings.m_publishLatency && SESSIONSTATE_HOSTING == m_state )
        PublishLatency( nodeNow );

    for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT; ++i )
    {
        if ( GUCEF_NULL != m_components[ i ] )
            m_components[ i ]->OnSessionTick( *this, nodeNow );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::PublishLatency( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( nodeNow < m_nextLatencyPublish )
        return;
    m_nextLatencyPublish = nodeNow + (UInt64) m_settings.m_latencyPublishIntervalMs * 1000;

    if ( GUCEF_NULL == m_latencyGrid )
    {
        CDRNDataGridSettings gridSettings;
        gridSettings.m_name = LatencyGridName;
        gridSettings.m_authority = DRN_AUTHORITY_HOST;
        gridSettings.m_reliable = true;
        gridSettings.m_sendRateHz = 0;
        gridSettings.m_notify = DRN_NOTIFY_POLL;
        m_latencyGrid = m_replicator->CreateGrid( gridSettings );
        if ( GUCEF_NULL == m_latencyGrid )
            return;
    }

    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        CMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || member->isLocal || member->link.IsNULL() )
            continue;
        CDRNLatencyInfo info;
        member->link->GetLatencyInfo( info );
        if ( 0 == info.sampleCount )
            continue;
        m_latencyGrid->SetValue( CORE::CVariant( member->peerId ), CORE::CVariant( info.smoothedRtt ) );
    }
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid*
CDRNSession::CreateGrid( const CDRNDataGridSettings& settings )
{GUCEF_TRACE;

    return m_replicator->CreateGrid( settings );
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNSession::CreateStream( const CDRNDataStreamSettings& settings )
{GUCEF_TRACE;

    return m_replicator->CreateStream( settings );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId )
{GUCEF_TRACE;

    return m_replicator->Subscribe( itemName, ownerPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId, const CDRNSubscribeOptions& options )
{GUCEF_TRACE;

    return m_replicator->Subscribe( itemName, ownerPeerId, options );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::Unsubscribe( const CORE::CString& itemName, UInt32 ownerPeerId )
{GUCEF_TRACE;

    return m_replicator->Unsubscribe( itemName, ownerPeerId );
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid*
CDRNSession::FindGrid( const CORE::CString& itemName, UInt32 ownerPeerId ) const
{GUCEF_TRACE;

    return m_replicator->FindGrid( itemName, ownerPeerId );
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNSession::FindStream( const CORE::CString& itemName, UInt32 ownerPeerId ) const
{GUCEF_TRACE;

    return m_replicator->FindStream( itemName, ownerPeerId );
}

/*-------------------------------------------------------------------------*/

CDRNReplicator&
CDRNSession::GetReplicator( void ) const
{GUCEF_TRACE;

    return *m_replicator;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransferManager&
CDRNSession::GetBulkTransfers( void ) const
{GUCEF_TRACE;

    return *m_bulkTransfers;
}

/*-------------------------------------------------------------------------*/

CDRNResourceSessionComponent&
CDRNSession::GetResources( void ) const
{GUCEF_TRACE;

    return *m_resources;
}

/*-------------------------------------------------------------------------*/

CDRNLockstep&
CDRNSession::GetLockstep( void ) const
{GUCEF_TRACE;

    return *m_lockstep;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::RegisterComponent( CIDRNSessionComponent* component )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    if ( GUCEF_NULL == component )
        return false;
    UInt8 msgClass = component->GetMessageClass();
    if ( msgClass >= DRN_MSGCLASS_COUNT || DRN_MSGCLASS_LINK == msgClass || DRN_MSGCLASS_SESSION == msgClass || DRN_MSGCLASS_APP == msgClass )
        return false;
    if ( GUCEF_NULL != m_components[ msgClass ] && m_components[ msgClass ] != component )
        return false;
    m_components[ msgClass ] = component;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::UnregisterComponent( CIDRNSessionComponent* component )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    for ( UInt32 i=0; i<DRN_MSGCLASS_COUNT; ++i )
    {
        if ( m_components[ i ] == component )
            m_components[ i ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendToMember( UInt32 peerId, UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2, UInt32 size2 )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    CMember* member = GetMember( peerId );
    if ( GUCEF_NULL == member )
        return false;
    CDRNPeerLink* link = const_cast< CDRNPeerLink* >( member->link.GetPointerAlways() );
    if ( member->link.IsNULL() )
    {
        // over a standby link only what a new leader and the members say to each other before it leads
        link = IsElectionOn() && ( m_leaderService->IsTakingOver() || m_leaderService->IsLeaderToBe( peerId ) ) ? GetAnyLink( *member ) : GUCEF_NULL;
    }
    return GUCEF_NULL != link && link->SendGather( lane, msgClass, opcode, part1, size1, part2, size2 );
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNSession::GetLinkToMember( UInt32 peerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    CMember* member = GetMember( peerId );
    if ( GUCEF_NULL == member )
        return CDRNPeerLinkPtr();
    return member->link;
}

/*-------------------------------------------------------------------------*/

const CDRNAuthResult&
CDRNSession::GetMemberAuthResult( UInt32 peerId ) const
{GUCEF_TRACE;

    static const CDRNAuthResult noAuthResult;
    CMember* member = GetMember( peerId );
    if ( GUCEF_NULL == member || member->link.IsNULL() )
        return noAuthResult;
    return member->link->GetAuthResult();
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::GetTelemetry( CORE::CDataNode& telemetry ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    telemetry.SetName( "DRNSessionTelemetry" );
    telemetry.SetAttribute( "sessionName", m_settings.m_sessionName );
    telemetry.SetAttribute( "localPeerId", m_localPeerId );
    telemetry.SetAttribute( "sequencerPeerId", m_sequencerPeerId );
    telemetry.SetAttribute( "nodeTime", CDRNClock::NowInMicroseconds() );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || member->isLocal || member->link.IsNULL() )
            continue;
        CORE::CDataNode* memberNode = telemetry.AddChild( "Member" );
        if ( GUCEF_NULL == memberNode )
            continue;
        memberNode->SetAttribute( "peerId", member->peerId );
        memberNode->SetAttribute( "nodeId", member->nodeId );
        member->link->GetTelemetry( *memberNode );
    }
}

/*-------------------------------------------------------------------------*/

CDRNSessionRecorder*
CDRNSession::GetRecorder( void ) const
{GUCEF_TRACE;

    return m_recorder;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SetRecorder( CDRNSessionRecorder* recorder )
{GUCEF_TRACE;

    m_recorder = recorder;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnLinkTraffic( const CDRNPeerLink& link   ,
                            bool outgoing              ,
                            UInt8 lane                 ,
                            UInt8 msgClass             ,
                            UInt32 opcode              ,
                            const void* part1          ,
                            UInt32 size1               ,
                            const void* part2          ,
                            UInt32 size2               ,
                            UInt8 packetKind           )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_recorder )
        m_recorder->OnTraffic( link, outgoing, lane, msgClass, opcode, part1, size1, part2, size2, packetKind );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNSession::GetSessionTime( void ) const
{GUCEF_TRACE;

    // the epoch of a session that is older than the node of its leader is before the start of the node's clock: the
    // difference counts, not which of both is larger
    MT::CScopeMutex lock( m_node->GetLock() );
    UInt64 now = CDRNClock::NowInMicroseconds();
    UInt64 sessionTime = 0;
    CDRNPeerLink* sequencerLink = GetSequencerLink();
    if ( SESSIONSTATE_HOSTING == m_state )
        sessionTime = now - m_sessionEpoch;
    else
    if ( SESSIONSTATE_MEMBER == m_state && 0 != m_heldSessionTimeSince )
        sessionTime = m_heldSessionTime + ( now - m_heldSessionTimeSince );
    else
    if ( SESSIONSTATE_MEMBER == m_state && GUCEF_NULL != sequencerLink )
        sessionTime = sequencerLink->GetEstimatedRemoteTime( now ) - m_sessionEpoch;
    else
        return 0;
    if ( (Int64) sessionTime < 0 )
        sessionTime = 0;
    return sessionTime > m_sessionTimeFloor ? sessionTime : m_sessionTimeFloor;
}

/*-------------------------------------------------------------------------*/

CDRNSession::TSessionState
CDRNSession::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsActive( void ) const
{GUCEF_TRACE;

    return SESSIONSTATE_MEMBER == m_state || SESSIONSTATE_HOSTING == m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsSequencer( void ) const
{GUCEF_TRACE;

    return SESSIONSTATE_HOSTING == m_state;
}

/*-------------------------------------------------------------------------*/

TDRNTopology
CDRNSession::GetTopology( void ) const
{GUCEF_TRACE;

    return m_topology;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetLocalPeerId( void ) const
{GUCEF_TRACE;

    return m_localPeerId;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetSequencerPeerId( void ) const
{GUCEF_TRACE;

    return m_sequencerPeerId;
}

/*-------------------------------------------------------------------------*/

const CDRNSessionSettings&
CDRNSession::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNSession::GetName( void ) const
{GUCEF_TRACE;

    return m_settings.m_sessionName;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::GetMembers( TDRNSessionMemberInfoVector& members ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    members.clear();
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || !member->known )
            continue;
        CDRNSessionMemberInfo info;
        info.m_peerId = member->peerId;
        info.m_nodeId = member->nodeId;
        info.m_endpoints.FromString( member->endpoints );
        info.m_isLocal = member->isLocal;
        info.m_isSequencer = member->peerId == m_sequencerPeerId;
        info.m_hasDirectLink = !member->link.IsNULL();
        members.push_back( info );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetMemberCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && m_members[ i ]->known )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::HasMember( UInt32 peerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    const CMember* member = GetMember( peerId );
    return GUCEF_NULL != member && member->known;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetDirectLinkCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && !m_members[ i ]->isLocal && !m_members[ i ]->link.IsNULL() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CDRNNode&
CDRNSession::GetNode( void ) const
{GUCEF_TRACE;

    return *m_node;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsElectionOn( void ) const
{GUCEF_TRACE;

    return m_settings.m_leaderElection.m_enabled && ( SESSIONSTATE_MEMBER == m_state || SESSIONSTATE_HOSTING == m_state );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetJoinFlags( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    UInt32 flags = DRN_JOIN_FLAG_MESH_PROOF;
    if ( link.GetRemoteProtocolMinor() < DRN_PROTOCOL_MINOR_LEADER_ELECTION || m_node->GetSettings().m_protocolMinor < DRN_PROTOCOL_MINOR_LEADER_ELECTION )
        return flags;
    flags |= DRN_JOIN_FLAG_LEADER_ELECTION;
    if ( m_settings.m_relayOnly )
        flags |= DRN_JOIN_FLAG_RELAY_ONLY;
    if ( !m_settings.m_leaderElection.m_eligible )
        flags |= DRN_JOIN_FLAG_NOT_ELIGIBLE;
    if ( !m_settings.m_leaderElection.m_hasMemberVote )
        flags |= DRN_JOIN_FLAG_NO_VOTE;
    return flags;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink*
CDRNSession::GetAnyLink( const CMember& member ) const
{GUCEF_TRACE;

    // a link is closing, or closed, before the session is told
    const CDRNPeerLinkPtr& link = member.link.IsNULL() ? member.standbyLink : member.link;
    return link.IsNULL() || !link->IsOperational() ? GUCEF_NULL : const_cast< CDRNPeerLink* >( link.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsStandbyLink( const CDRNPeerLink* link ) const
{GUCEF_TRACE;

    if ( !IsElectionOn() || DRN_TOPOLOGY_CLIENT_SERVER != m_topology )
        return false;
    const CMember* member = GetMember( link->GetSessionPeerId() );
    return GUCEF_NULL != member && !member->standbyLink.IsNULL() && member->standbyLink.GetPointerAlways() == link;
}

/*-------------------------------------------------------------------------*/

CIDRNSessionPart*
CDRNSession::GetPartOf( UInt32 opcode ) const
{GUCEF_TRACE;

    switch ( opcode )
    {
        case DRN_SESSION_ROSTER:
        case DRN_SESSION_ROSTER_ACK:        return m_parts[ PART_ROSTER ];
        case DRN_SESSION_CONTACT:           return m_parts[ PART_RECONNECTOR ];
        case DRN_SESSION_MEMBER_VOTE:
        case DRN_SESSION_MEMBER_VOTE_CAST:  return m_parts[ PART_MEMBER_VOTES ];
        case DRN_SESSION_FIGURES:           return m_parts[ PART_FIGURES ];
        default:                            break;
    }
    return opcode >= DRN_SESSION_SUSPECT && opcode <= DRN_SESSION_HAND_OVER ? m_parts[ PART_LEADER ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::ResetParts( void )
{GUCEF_TRACE;

    m_leadershipUsers->Reset();
    for ( UInt32 i=0; i<PartCount; ++i )
        m_parts[ i ]->OnPartReset();
    m_forwardRun = 0;
    m_forwardNumber = 0;
    m_heldSessionTime = 0;
    m_heldSessionTimeSince = 0;
    m_sessionTimeFloor = 0;
    m_epochPeerId = 0;
    m_hasMemberList = false;
    m_heldAppMessages.clear();
    m_heldAppBytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<PartCount && IsElectionOn(); ++i )
        m_parts[ i ]->OnMemberLinkUp( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnMemberLinkLost( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<PartCount && IsElectionOn(); ++i )
        m_parts[ i ]->OnMemberLinkLost( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::OnSequencerLinkLost( void )
{GUCEF_TRACE;

    // the time of the session goes on by the clock of this node
    m_heldSessionTime = GetSessionTime();
    m_heldSessionTimeSince = CDRNClock::NowInMicroseconds();
    m_sequencerLink.Unlink();
    CMember* sequencer = GetMember( m_sequencerPeerId );
    if ( GUCEF_NULL != sequencer )
        sequencer->link.Unlink();
    OnMemberLinkLost( m_sequencerPeerId );
    if ( IsElectionOn() )
        m_leaderService->OnLeaderLinkLost();
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::SendPartMessage( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    CMember* target = GetMember( toPeerId );
    if ( !IsElectionOn() || GUCEF_NULL == target || target->isLocal || !target->known )
        return false;
    CDRNPeerLink* link = GetAnyLink( *target );
    bool isSent = GUCEF_NULL != link && link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, opcode, payload );
    // a link that is cut is there until its timeout: what goes over a silent one goes over the others as well
    if ( ( GUCEF_NULL != link && m_rosterService->IsHeard( toPeerId ) ) || !CDRNLeadershipProtocol::IsForwardable( opcode ) )
        return isSent;

    // any of the others can have a link with it: all get it, and the target takes it once
    if ( 0 == m_forwardRun )
    {
        UInt8 random[ 4 ] = { 0, 0, 0, 0 };
        CDRNCrypto::RandomBytes( random, sizeof( random ) );
        m_forwardRun = ( ( (UInt32) random[ 0 ] << 24 ) | ( (UInt32) random[ 1 ] << 16 ) | ( (UInt32) random[ 2 ] << 8 ) | random[ 3 ] ) | 1;
    }
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( m_localPeerId );
    writer.WriteVarUInt32( toPeerId );
    writer.WriteUInt32( m_forwardRun );
    writer.WriteVarUInt32( ++m_forwardNumber );
    writer.WriteVarUInt32( opcode );
    writer.WriteSizedBytes( payload.GetConstBufferPtr(), payload.GetDataSize() );
    CORE::CDynamicBuffer proof;
    m_meshLinks->GetForwardProof( toPeerId, m_txBuffer.GetConstBufferPtr(), writer.GetOffset(), proof );
    writer.WriteSizedBytes( proof.GetConstBufferPtr(), proof.GetDataSize() );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( GUCEF_NULL == m_members[ i ] || m_members[ i ]->isLocal || !m_members[ i ]->known || m_members[ i ] == target )
            continue;
        CDRNPeerLink* otherLink = GetAnyLink( *m_members[ i ] );
        if ( GUCEF_NULL != otherLink )
            isSent = otherLink->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_FORWARDED, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() ) || isSent;
    }
    return isSent;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::SendPartMessageToAll( UInt32 opcode, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( GUCEF_NULL != m_members[ i ] && !m_members[ i ]->isLocal && SendPartMessage( m_members[ i ]->peerId, opcode, payload ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandlePartMessage( CDRNPeerLink* link, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    const CMember* member = GetMember( link->GetSessionPeerId() );
    if ( !IsElectionOn() || GUCEF_NULL == member || GetAnyLink( *member ) != link )
        return;
    if ( DRN_SESSION_FORWARDED == opcode )
        HandleForwarded( link, reader );
    else
        DispatchPartMessage( member->peerId, opcode, reader );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::DispatchPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    CIDRNSessionPart* part = GetPartOf( opcode );
    if ( GUCEF_NULL != part && !part->OnPartMessage( fromPeerId, opcode, reader ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNSession: Session message " << opcode << " of member " << fromPeerId << " is not taken" );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::HandleForwarded( CDRNPeerLink* link, CDRNWireReader& reader )
{GUCEF_TRACE;

    const UInt8* message = reader.GetCurrentPtr();
    UInt32 messageSize = reader.GetRemaining();
    UInt32 originPeerId = 0;
    UInt32 targetPeerId = 0;
    UInt32 run = 0;
    UInt32 number = 0;
    UInt32 opcode = 0;
    const UInt8* payload = GUCEF_NULL;
    UInt32 payloadSize = 0;
    const UInt8* proof = GUCEF_NULL;
    UInt32 proofSize = 0;
    if ( !reader.ReadVarUInt32( originPeerId ) || !reader.ReadVarUInt32( targetPeerId ) || !reader.ReadUInt32( run ) || !reader.ReadVarUInt32( number ) ||
         !reader.ReadVarUInt32( opcode ) || !reader.ReadSizedBytes( payload, payloadSize ) || !CDRNLeadershipProtocol::IsForwardable( opcode ) )
        return;
    const UInt32 provenSize = messageSize - reader.GetRemaining();
    if ( !reader.ReadSizedBytes( proof, proofSize ) )
        return;
    CMember* origin = GetMember( originPeerId );
    CMember* target = GetMember( targetPeerId );
    if ( GUCEF_NULL == origin || GUCEF_NULL == target || origin->isLocal || !origin->known || !target->known )
        return;

    if ( !target->isLocal )
    {
        // one hop: only what the origin sent itself is passed on
        CDRNPeerLink* targetLink = GetAnyLink( *target );
        if ( link->GetSessionPeerId() == originPeerId && target != origin && GUCEF_NULL != targetLink )
            targetLink->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_FORWARDED, message, messageSize );
        return;
    }

    // what a member that is heard has to say it says itself: nobody can speak for it
    if ( GUCEF_NULL != GetAnyLink( *origin ) && m_rosterService->IsHeard( originPeerId ) && link->GetSessionPeerId() != originPeerId )
        return;
    // ... and what one that is not heard said has to be proven, whoever passes it on
    if ( link->GetSessionPeerId() != originPeerId && !m_meshLinks->IsForwardProofOf( originPeerId, message, provenSize, proof, proofSize ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Member " << link->GetSessionPeerId() << " passed on a message that member " << originPeerId << " did not prove to be its own" );
        return;
    }

    // it comes once by every member that hears both
    if ( run != origin->forwardRun )
    {
        origin->forwardRun = run;
        origin->forwardHighest = number;
        origin->forwardSeen = 1;
    }
    else
    if ( number > origin->forwardHighest )
    {
        UInt32 step = number - origin->forwardHighest;
        origin->forwardSeen = step < 64 ? ( origin->forwardSeen << step ) | 1 : 1;
        origin->forwardHighest = number;
    }
    else
    {
        UInt32 age = origin->forwardHighest - number;
        if ( age >= 64 || 0 != ( origin->forwardSeen & ( (UInt64) 1 << age ) ) )
            return;
        origin->forwardSeen |= (UInt64) 1 << age;
    }
    CDRNWireReader payloadReader( payload, payloadSize );
    DispatchPartMessage( originPeerId, opcode, payloadReader );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::BecomeLeader( const CDRNLeaderRoster& roster, UInt64 sessionTime )
{GUCEF_TRACE;

    if ( !IsElectionOn() || SESSIONSTATE_MEMBER != m_state || roster.m_leaderPeerId != m_localPeerId || GUCEF_NULL == roster.FindMember( m_localPeerId ) )
        return false;

    m_sessionTimeFloor = GetSessionTime();
    m_state = SESSIONSTATE_HOSTING;
    m_sequencerPeerId = m_localPeerId;
    m_sequencerLink.Unlink();
    m_sessionEpoch = CDRNClock::NowInMicroseconds() - sessionTime;
    m_epochPeerId = m_localPeerId;
    m_heldSessionTimeSince = 0;
    m_nextPeerId = roster.m_nextPeerId > m_nextPeerId ? roster.m_nextPeerId : m_nextPeerId;
    if ( m_nextPeerId < m_members.size() )
        m_nextPeerId = (UInt32) m_members.size();
    m_nextLatencyPublish = 0;
    m_settings.m_maxMembers = roster.m_maxMembers;
    m_settings.m_allowRelayOnlyMembers = roster.m_allowRelayOnly;
    m_settings.m_leaderElection.m_ranking = roster.m_ranking;
    m_settings.m_leaderElection.m_missingChoices = roster.m_choices;
    m_settings.m_leaderElection.m_undecidedChoice = roster.m_undecidedChoice;
    m_settings.m_leaderElection.m_twoMembers = roster.m_twoMembers;
    m_latencyGrid = GUCEF_NULL;
    m_rosterService->AdoptRoster( roster );
    m_meshLinks->OnLeaderChanged();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: This node leads \"" << m_settings.m_sessionName << "\" in term " << roster.m_term << " as peer " << m_localPeerId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::FollowLeader( const CDRNLeaderRoster& roster, UInt64 sessionTime )
{GUCEF_TRACE;

    CMember* leader = GetMember( roster.m_leaderPeerId );
    if ( !IsElectionOn() || GUCEF_NULL == leader || leader->isLocal || !leader->known )
        return false;
    // a member that no roster names yet goes along, and gets its place from the new leader
    const CDRNLeaderRoster& before = m_rosterService->GetRoster();
    if ( GUCEF_NULL == roster.FindMember( m_localPeerId ) && ( 0 == before.m_version || GUCEF_NULL != before.FindMember( m_localPeerId ) ) )
        return false;

    // a leader that goes on in another term keeps its clock and its epoch, and the time it sent is as old as the message
    const bool isEpochKnown = SESSIONSTATE_MEMBER == m_state && m_sequencerPeerId == leader->peerId && m_epochPeerId == leader->peerId;
    m_sessionTimeFloor = GetSessionTime();
    m_state = SESSIONSTATE_MEMBER;
    m_sequencerPeerId = leader->peerId;
    m_sequencerLink.Unlink();
    m_latencyGrid = GUCEF_NULL;
    m_rosterService->AdoptRoster( roster );
    m_meshLinks->OnLeaderChanged();
    m_sequencerLink = leader->link;
    UInt64 now = CDRNClock::NowInMicroseconds();
    m_heldSessionTime = isEpochKnown ? m_sessionTimeFloor : sessionTime;
    m_heldSessionTimeSince = m_sequencerLink.IsNULL() ? now : 0;
    if ( !isEpochKnown )
    {
        // without a link the epoch waits for one, see BindLink()
        m_epochPeerId = m_sequencerLink.IsNULL() ? 0 : leader->peerId;
        if ( !m_sequencerLink.IsNULL() )
            m_sessionEpoch = m_sequencerLink->GetEstimatedRemoteTime( now ) - sessionTime;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Peer " << leader->peerId << " leads \"" << m_settings.m_sessionName << "\" in term " << roster.m_term );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SetOnlyRelayFailures( bool isOnlyFailures )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_node->m_relayClient )
        m_node->m_relayClient->SetOnlyFailures( isOnlyFailures );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetNextPeerIdAfterChange( const CDRNLeaderRoster& roster ) const
{GUCEF_TRACE;

    UInt32 nextPeerId = roster.m_nextPeerId > m_nextPeerId ? roster.m_nextPeerId : m_nextPeerId;
    if ( nextPeerId < m_members.size() )
        nextPeerId = (UInt32) m_members.size();
    UInt32 gap = 0 != roster.m_maxMembers && roster.m_maxMembers < PeerIdGap ? roster.m_maxMembers + 1 : PeerIdGap;
    return nextPeerId + gap <= MaxMemberPeerId + 1 ? nextPeerId + gap : MaxMemberPeerId + 1;
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::CloseByVote( const CORE::CString& choiceName )
{GUCEF_TRACE;

    if ( IsActive() )
        CloseSession( DRN_LEAVE_BY_VOTE, true, choiceName );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::NotifyMemberMissing( const CDRNMissingMemberInfo& info )
{GUCEF_TRACE;

    m_leadershipUsers->OnMemberMissing( info.m_peerId );
    CDRNMissingMemberInfoEventData eventData( info );
    Emit( MemberMissingEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::NotifyMemberBack( const CDRNMemberReturnInfo& info )
{GUCEF_TRACE;

    if ( info.m_wasDropped )
        m_reconnector->ForgetApart( info.m_oldPeerId );
    m_leadershipUsers->OnMemberBack( info.m_oldPeerId, info.m_peerId );
    CDRNMemberReturnInfoEventData eventData( info );
    Emit( info.m_wasDropped ? MemberReturnedEvent : MemberBackEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::NotifyMemberDropped( const CDRNDroppedMemberInfo& info )
{GUCEF_TRACE;

    m_leadershipUsers->OnMemberDropped( info );
    CDRNDroppedMemberInfoEventData eventData( info );
    Emit( MemberDroppedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetCloseReason( void ) const
{GUCEF_TRACE;

    return m_closeReason;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNSession::GetCloseText( void ) const
{GUCEF_TRACE;

    return m_closeText;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::AddLeadershipUser( CIDRNLeadershipUser& user )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    if ( SESSIONSTATE_IDLE != m_state && SESSIONSTATE_CLOSED != m_state )
        return false;
    return m_leadershipUsers->Add( user );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::RemoveLeadershipUser( CIDRNLeadershipUser& user )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return m_leadershipUsers->Remove( user );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SetLeaderFigureSource( CIDRNLeaderFigureSource* source )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    m_figureService->SetFigureSource( source );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SetElectionWitness( CIDRNElectionWitness* witness )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    m_leaderService->SetWitness( witness );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::AnswerWitnessVote( UInt32 term, const UInt8* digest, bool isGiven )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    if ( IsElectionOn() && GUCEF_NULL != digest )
        m_leaderService->OnWitnessVote( term, digest, isGiven );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::HandOverLeadership( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() && IsSequencer() && m_leaderService->HandOver();
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::SuspectLeader( const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    if ( IsElectionOn() && !IsSequencer() )
        m_leaderService->Suspect( reason );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::OpenMemberVote( const CORE::CString& subject, const TDRNMemberVoteChoiceVector& choices )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() && IsSequencer() && m_memberVoteService->Open( subject, choices );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::CastMemberVote( UInt32 voteId, const CORE::CString& choiceName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() && m_memberVoteService->Cast( voteId, choiceName );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::GetLeaderRanking( TDRNLeaderScoreVector& ranking ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    ranking.clear();
    if ( !IsElectionOn() )
        return;
    TDRNLeaderFiguresVector figures;
    m_figureService->GetAllFigures( figures );
    CDRNLeaderRanking::Compute( m_rosterService->GetRoster(), figures, ranking );
}

/*-------------------------------------------------------------------------*/

void
CDRNSession::GetDroppedMembers( TDRNDroppedMemberInfoVector& members ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    members = m_rosterService->GetRoster().m_dropped;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsElecting( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() && m_leaderService->IsElecting();
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsMemberMissing( UInt32 peerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() && m_rosterService->IsMissing( peerId );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSession::GetTerm( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsElectionOn() ? m_leaderService->GetTerm() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::IsMemberRelayOnly( UInt32 peerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return m_meshLinks->IsMemberRelayOnly( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::EndRelayOnly( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    return IsActive() && m_settings.m_relayOnly && m_meshLinks->EndRelayOnly();
}

/*-------------------------------------------------------------------------*/

bool
CDRNSession::GetRelayOfMember( UInt32 peerId, CDRNEndpoint& relay, UInt32& cumulativePingUs ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_node->GetLock() );
    cumulativePingUs = 0;
    const CMember* member = GetMember( peerId );
    const CDRNPeerLink* link = GUCEF_NULL == member ? GUCEF_NULL : GetAnyLink( *member );
    return GUCEF_NULL != link && GUCEF_NULL != m_node->m_relayClient && m_node->m_relayClient->GetRouteOf( *link, relay, cumulativePingUs );
}

/*-------------------------------------------------------------------------*/

CDRNSessionLifetimePtr
CDRNSession::GetLifetime( void ) const
{GUCEF_TRACE;

    return m_lifetime;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNSession::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNSession";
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
