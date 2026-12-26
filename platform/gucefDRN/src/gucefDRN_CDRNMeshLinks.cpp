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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERCONTACT_H
#include "gucefDRN_CDRNMemberContact.h"
#define GUCEF_DRN_CDRNMEMBERCONTACT_H
#endif /* GUCEF_DRN_CDRNMEMBERCONTACT_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#include "gucefDRN_CDRNReconnector.h"
#define GUCEF_DRN_CDRNRECONNECTOR_H
#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#include "gucefDRN_CDRNRosterService.h"
#define GUCEF_DRN_CDRNROSTERSERVICE_H
#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNMeshLinks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char MeshJoinLabel[] = "DRN mesh join";
static const char MeshJoinedLabel[] = "DRN mesh joined";
static const char TokenAuthenticatorType[] = "token";
static const UInt64 HeldJoinTimeoutUs = 5000000;    /**< the announcement of a member comes over another link than its JOIN */
static const UInt32 MaxHeldJoins = 64;
static const UInt64 UpkeepIntervalUs = 1000000;
static const UInt64 NewLeaderPauseUs = 2000000;     /**< the members take the word of a new leader once they follow it */
static const UInt64 GlareTimeUs = 1000000;          /**< a JOIN that crossed the one of this member comes within this time */
static const UInt32 StandbyEchoIntervalMs = 1000;
static const UInt32 MaxPairsAtOnce = 128;
static const UInt32 MaxProvingTickets = 8;
static const UInt32 ForwardProofSize = 16;
static const UInt32 MaxHeldMessages = 2048;         /**< of a member that did not prove itself yet */
static const UInt32 MaxHeldMessageBytes = 2 * 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNMeshLinks::MaxNodeIdSize;
const UInt32 CDRNMeshLinks::MaxEndpointsSize;

/*-------------------------------------------------------------------------*/

CDRNMeshLinks::CMemberState::CMemberState( void )
    : connector()
    , givenEndpoints()
    , ticket()
    , previousTicket()
    , provingTickets()
    , pendingTicket()
    , pendingLink()
    , pendingSince( 0 )
    , pendingDeadline( 0 )
    , heldMessages()
    , heldMessageBytes( 0 )
    , connectsFromHere( false )
    , nextConnect( 0 )
    , failedConnects( 0 )
    , linkedSince( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMeshLinks::CHeldJoin::CHeldJoin( void )
    : link()
    , peerId( 0 )
    , proof()
    , deadline( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMeshLinks::CDRNMeshLinks( CDRNSession& session )
    : m_session( &session )
    , m_generation( 0 )
    , m_members()
    , m_heldJoins()
    , m_newTickets()
    , m_core()
    , m_introduced()
    , m_hostRelay()
    , m_endpointsVersion( 0 )
    , m_nextUpkeep( 0 )
    , m_txBuffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMeshLinks::~CDRNMeshLinks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::Reset( void )
{GUCEF_TRACE;

    ++m_generation;
    m_heldJoins.clear();
    m_newTickets.clear();
    m_core.clear();
    m_introduced.clear();
    m_hostRelay.Clear();
    m_endpointsVersion = 0;
    m_nextUpkeep = 0;
    TMemberStateMap members;
    members.swap( m_members );
    for ( TMemberStateMap::iterator i=members.begin(); i!=members.end(); ++i )
    {
        CancelConnector( (*i).second );
        DropPendingLink( (*i).second, "session closed" );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::Tick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( nodeNow >= m_nextUpkeep )
    {
        m_nextUpkeep = nodeNow + UpkeepIntervalUs;
        CheckOwnEndpoints();
        if ( m_session->IsElectionOn() && m_session->IsSequencer() )
        {
            KeepCore();
            IntroducePairs();
        }
    }
    if ( !IsLinkingMembers() || ( CDRNSession::SESSIONSTATE_MEMBER != m_session->m_state && !m_session->IsElectionOn() ) )
        return;
    CheckHeldJoins( nodeNow );
    CheckDirectLinks( nodeNow );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsLinkingMembers( void ) const
{GUCEF_TRACE;

    return DRN_TOPOLOGY_PEER_TO_PEER == m_session->m_topology || m_session->IsElectionOn();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::CanHonourSettings( const CDRNSessionSettings& settings, CORE::CString& whyNot ) const
{GUCEF_TRACE;

    // never ignored: the user of this member relies on it
    if ( settings.m_relayOnly && !m_session->m_node->HasOwnRelay() && !CDRNNode::HasAlwaysRelayedPlatform() )
    {
        whyNot = "relayOnly needs a relay that is not run by this node, and the node was not told to bind at one (CDRNNode::BindAtRelay()), nor is there a platform that relays every link (CDRNNode::SetPlatformRelay())";
        return false;
    }
    if ( settings.m_leaderElection.m_enabled )
    {
        if ( !m_session->m_node->GetSettings().m_securityPolicy.m_requireEncryption )
        {
            whyNot = "a leader election needs links that are encrypted: the tickets the members prove themselves with go over them, and the security policy of the node does not require it";
            return false;
        }
        const CDRNAuthSettings& auth = m_session->m_node->GetSettings().m_auth;
        if ( !settings.m_leaderElection.m_allowSharedSecretTokens && auth.authenticatorType.Equals( TokenAuthenticatorType, false ) &&
             !auth.authenticatorConfig.GetAttributeValueOrChildValueByName( "key" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() &&
             auth.authenticatorConfig.GetAttributeValueOrChildValueByName( "issuerPublicKey" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
        {
            whyNot = "with a leader election every member checks the tokens of the others, and with an HMAC key each could make tokens: use signed tokens, or set allowSharedSecretTokens";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::LimitTexts( CORE::CString& nodeId, CORE::CString& endpoints )
{GUCEF_TRACE;

    if ( nodeId.ByteSize() > MaxNodeIdSize + 1 )
        nodeId.Clear();
    if ( endpoints.ByteSize() > MaxEndpointsSize + 1 )
        endpoints.Clear();
    if ( endpoints.HasSubstr( "link", true ) < 0 && endpoints.HasSubstr( "drn-member", true ) < 0 )
        return;

    // the way over a link of the other node: here it would be over a link of this one, with somebody else
    CDRNEndpointList all;
    all.FromString( endpoints );
    CDRNEndpointList usable;
    for ( UInt32 i=0; i<all.GetCount(); ++i )
        if ( !CDRNRelayClient::IsOverLinkForm( all.Get( i ) ) )
            usable.Add( all.Get( i ) );
    if ( usable.GetCount() != all.GetCount() )
        endpoints = usable.ToString();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsEndpointAllowed( const CDRNSessionSettings& settings, const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    if ( settings.m_relayOnly && !endpoint.GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) &&
         !CDRNNode::IsAlwaysRelayed( endpoint.GetChannelType() ) )
        return false;
    return settings.m_securityPolicy.IsEndpointAllowed( endpoint );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsEndpointAllowed( const CDRNEndpoint& endpoint ) const
{GUCEF_TRACE;

    return IsEndpointAllowed( m_session->m_settings, endpoint );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsLinkAllowed( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    CIDRNChannelPtr channel = link.GetChannel();
    if ( channel.IsNULL() || IsHiddenFrom( link ) )
        return false;
    CDRNEndpoint endpoint = link.GetRemoteEndpoint();
    endpoint.SetChannelType( channel->GetChannelType() );
    return m_session->m_settings.m_securityPolicy.IsEndpointAllowed( endpoint );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsHiddenFrom( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    if ( !m_session->m_settings.m_relayOnly )
        return false;
    CIDRNChannelPtr channel = link.GetChannel();
    return channel.IsNULL() || !channel->IsRelayed();
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::GetUsableEndpoints( const CORE::CString& endpoints, CDRNEndpointList& usable ) const
{GUCEF_TRACE;

    usable.Clear();
    CDRNEndpointList all;
    all.FromString( endpoints );
    for ( UInt32 i=0; i<all.GetCount(); ++i )
    {
        const CDRNEndpoint& endpoint = all.Get( i );
        if ( !IsEndpointAllowed( endpoint ) )
            continue;
        if ( CDRNRelayClient::IsOverLinkForm( endpoint ) )
        {
            // through a member there is a link with, which knows no more of this one than it does already
            const CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *m_session->m_node );
            if ( GUCEF_NULL != relayClient && relayClient->IsEndpointOverLink( endpoint ) )
                usable.Add( endpoint );
            continue;
        }
        if ( !m_session->m_settings.m_relayOnly && !m_session->m_settings.m_securityPolicy.m_relayOnly )
        {
            usable.Add( endpoint );
            continue;
        }
        // another member can name a machine of its own as the relay, and learn who connects to it
        CDRNEndpoint resolved;
        if ( m_session->m_node->ResolveOwnRelay( endpoint, resolved ) ||
             ( !m_session->m_settings.m_relayOnly && CDRNNode::ResolveAtRelay( endpoint, m_hostRelay, resolved ) ) )
            usable.Add( resolved );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Not connecting to " << endpoint.ToString() << ": links go through relays only, and this node was not told to use this one" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsLinked( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    return GUCEF_NULL != member && !member->isLocal && GUCEF_NULL != m_session->GetAnyLink( *member );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::HasWorkingLink( UInt32 peerId ) const
{GUCEF_TRACE;

    return IsLinked( peerId ) && !m_session->m_reconnector->IsWithoutContact( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsPendingLink( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( link.GetSessionPeerId() );
    return m_members.end() != found && !(*found).second.pendingLink.IsNULL() && (*found).second.pendingLink.GetPointerAlways() == &link;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsConnecting( UInt32 peerId ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( peerId );
    return m_members.end() != found && ( !(*found).second.connector.IsNULL() || !(*found).second.pendingLink.IsNULL() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::AddWays( UInt32 peerId, const CDRNEndpointList& endpoints )
{GUCEF_TRACE;

    TMemberStateMap::iterator found = m_members.find( peerId );
    if ( m_members.end() == found || (*found).second.connector.IsNULL() )
        return false;
    CDRNEndpointList usable;
    GetUsableEndpoints( endpoints.ToString(), usable );
    return (*found).second.connector->AddEndpoints( usable );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::StopConnecting( UInt32 peerId )
{GUCEF_TRACE;

    TMemberStateMap::iterator found = m_members.find( peerId );
    if ( m_members.end() == found )
        return;
    (*found).second.givenEndpoints.Clear();
    (*found).second.failedConnects = 0;
    CancelConnector( (*found).second );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsReachedByMember( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    const CDRNPeerLink* link = GUCEF_NULL == member ? GUCEF_NULL : m_session->GetAnyLink( *member );
    return GUCEF_NULL != link && !link->IsInitiator() && !link->GetChannel().IsNULL() && !link->GetChannel()->IsRelayed();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsStandbyPair( UInt32 peerId ) const
{GUCEF_TRACE;

    return DRN_TOPOLOGY_CLIENT_SERVER == m_session->m_topology && !m_session->IsSequencer() && peerId != m_session->m_sequencerPeerId;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnLeaderChanged( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL == member || member->isLocal )
            continue;
        CDRNPeerLinkPtr& there = IsStandbyPair( member->peerId ) ? member->link : member->standbyLink;
        CDRNPeerLinkPtr& wanted = IsStandbyPair( member->peerId ) ? member->standbyLink : member->link;
        if ( wanted.IsNULL() && !there.IsNULL() )
        {
            wanted = there;
            there.Unlink();
        }
        if ( !wanted.IsNULL() )
            SetEchoIntervalOf( *wanted.GetPointerAlways(), IsStandbyPair( member->peerId ) );
    }

    // which pairs the leader before introduced is not known: all are again, with new tickets
    m_newTickets.clear();
    m_core.clear();
    m_introduced.clear();
    m_nextUpkeep = CDRNClock::NowInMicroseconds() + NewLeaderPauseUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SetEchoIntervalOf( CDRNPeerLink& link, bool isStandby ) const
{GUCEF_TRACE;

    const CDRNNodeSettings& settings = m_session->m_node->GetSettings();
    UInt32 intervalMs = settings.m_echoIntervalMs;
    if ( isStandby )
    {
        // often enough for the other end to know that it is there
        UInt32 standbyMs = StandbyEchoIntervalMs < settings.m_linkTimeoutMs / 4 ? StandbyEchoIntervalMs : settings.m_linkTimeoutMs / 4;
        if ( standbyMs > intervalMs )
            intervalMs = standbyMs;
    }
    link.SetEchoInterval( intervalMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::ConnectTo( UInt32 peerId, const CDRNEndpointList& endpoints )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || member->isLocal || !member->known || HasWorkingLink( peerId ) )
        return false;
    bool isHosting = CDRNSession::SESSIONSTATE_HOSTING == m_session->m_state && m_session->IsElectionOn();
    if ( !IsLinkingMembers() || ( CDRNSession::SESSIONSTATE_MEMBER != m_session->m_state && !isHosting ) )
        return false;
    CMemberState& state = m_members[ peerId ];
    if ( !state.connector.IsNULL() || !state.pendingLink.IsNULL() || ( m_session->IsElectionOn() && !HasTicketFor( peerId ) ) )
        return false;
    CORE::CString text = endpoints.ToString();
    CDRNEndpointList usable;
    if ( text.ByteSize() <= MaxEndpointsSize + 1 )
        GetUsableEndpoints( text, usable );
    if ( usable.IsEmpty() )
        return false;
    // also those that may not be used: EndRelayOnly() can change that
    state.givenEndpoints = text;
    state.connectsFromHere = true;
    ConnectToMember( peerId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::HasTicketFor( UInt32 peerId ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( peerId );
    return m_members.end() != found && (*found).second.ticket.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
CDRNMeshLinks::GetTicketFor( UInt32 peerId ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( peerId );
    return m_members.end() == found ? CORE::CDynamicBuffer() : (*found).second.ticket;
}

/*-------------------------------------------------------------------------*/

static bool
MakeForwardProof( const CORE::CDynamicBuffer& ticket, const void* message, UInt32 messageSize, UInt8* proof )
{GUCEF_TRACE;

    static const char info[] = "DRN forwarded";
    UInt8 digest[ CDRNCrypto::HashSize ];
    CDRNCrypto::Sha256( message, messageSize, digest );
    return DRN_MESH_TICKET_SIZE == ticket.GetDataSize() &&
           CDRNCrypto::Hkdf( digest, sizeof( digest ), ticket.GetConstBufferPtr(), ticket.GetDataSize(), info, sizeof( info ) - 1, proof, ForwardProofSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::GetForwardProof( UInt32 peerId, const void* message, UInt32 messageSize, CORE::CDynamicBuffer& proof ) const
{GUCEF_TRACE;

    proof.SetDataSize( 0 );
    TMemberStateMap::const_iterator found = m_members.find( peerId );
    if ( m_members.end() == found )
        return;
    const TTicketVector& tickets = (*found).second.provingTickets;
    UInt8 made[ ForwardProofSize ];
    for ( UInt32 i=0; i<tickets.size(); ++i )
    {
        if ( MakeForwardProof( tickets[ i ], message, messageSize, made ) )
            proof.CopyFrom( proof.GetDataSize(), sizeof( made ), made );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsForwardProofOf( UInt32 peerId, const void* message, UInt32 messageSize, const UInt8* proof, UInt32 proofSize ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( peerId );
    if ( m_members.end() == found || 0 == proofSize || proofSize > MaxProvingTickets * ForwardProofSize || 0 != proofSize % ForwardProofSize )
        return false;
    const TTicketVector& tickets = (*found).second.provingTickets;
    UInt8 expected[ ForwardProofSize ];
    for ( UInt32 i=0; i<tickets.size(); ++i )
    {
        if ( !MakeForwardProof( tickets[ i ], message, messageSize, expected ) )
            continue;
        for ( UInt32 offset=0; offset<proofSize; offset+=ForwardProofSize )
        {
            if ( CDRNCrypto::ConstantTimeEquals( expected, proof + offset, ForwardProofSize ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::GetTicketHash( UInt32 peerId, UInt8* digest ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_members.find( peerId );
    if ( m_members.end() == found || 0 == (*found).second.ticket.GetDataSize() )
        return false;
    CORE::CSha256::Hash( (*found).second.ticket.GetConstBufferPtr(), (*found).second.ticket.GetDataSize(), digest );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::GetWorkingEndpoints( UInt32 peerId, CDRNEndpointList& endpoints ) const
{GUCEF_TRACE;

    endpoints.Clear();
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    const CDRNPeerLink* link = GUCEF_NULL == member ? GUCEF_NULL : m_session->GetAnyLink( *member );
    if ( GUCEF_NULL == link || !link->IsInitiator() || CDRNRelayClient::IsOverLinkForm( link->GetRemoteEndpoint() ) )
        return false;
    CORE::CString text = FilterEndpoints( link->GetRemoteEndpoint().ToString() );
    endpoints.FromString( IsMemberRelayOnly( peerId ) ? KeepRelayEndpoints( text ) : text );
    return !endpoints.IsEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsMemberRelayOnly( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return false;
    if ( member->isLocal )
        return m_session->m_settings.m_relayOnly;
    const CDRNLeaderRosterMember* rosterMember = m_session->m_rosterService->GetRoster().FindMember( peerId );
    return GUCEF_NULL != rosterMember ? rosterMember->m_isRelayOnly : 0 != ( member->joinFlags & DRN_JOIN_FLAG_RELAY_ONLY );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::EndRelayOnly( void )
{GUCEF_TRACE;

    // while there is contact with anybody the address stays hidden
    if ( !m_session->IsElectionOn() )
        return false;
    TPeerIdVector others;
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL == member || member->isLocal || !member->known )
            continue;
        if ( HasWorkingLink( member->peerId ) )
            return false;
        others.push_back( member->peerId );
    }
    if ( others.empty() )
        return false;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Links of \"" << m_session->m_settings.m_sessionName << "\" may be direct from here on: no member can be reached through a relay" );
    UInt32 generation = m_generation;
    m_session->m_settings.m_relayOnly = false;
    m_endpointsVersion = 0;
    m_nextUpkeep = 0;
    for ( UInt32 i=0; i<others.size(); ++i )
    {
        if ( !HasTicketFor( others[ i ] ) || HasWorkingLink( others[ i ] ) )
            continue;
        CancelConnector( m_members[ others[ i ] ] );
        if ( !IsStillMember( generation, others[ i ] ) )
            continue;
        DropPendingLink( m_members[ others[ i ] ], "linking in another way" );
        if ( !IsStillMember( generation, others[ i ] ) )
            continue;
        CMemberState& state = m_members[ others[ i ] ];
        state.failedConnects = 0;
        state.connectsFromHere = true;
        ConnectToMember( others[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNMeshLinks::GetAdvertisedEndpoints( void ) const
{GUCEF_TRACE;

    // with the node's public key, so that members who connect to these endpoints pin it
    const CDRNSessionSettings& settings = m_session->m_settings;
    CORE::CString key = m_session->m_node->GetPublicKeyString();
    CDRNEndpointList all = settings.m_advertisedEndpoints.IsEmpty() ? m_session->m_node->GetPublishedEndpoints() : settings.m_advertisedEndpoints;
    CDRNEndpointList endpoints;
    UInt32 size = 0;
    for ( UInt32 i=0; i<all.GetCount(); ++i )
    {
        CDRNEndpoint endpoint = all.Get( i );
        if ( !key.IsNULLOrEmpty() && !endpoint.GetParams().HasKey( "key" ) )
            endpoint.GetParams().Set( "key", CORE::CVariant( key ) );
        if ( settings.m_relayOnly )
        {
            CDRNEndpoint resolved;
            if ( !m_session->m_node->ResolveOwnRelay( endpoint, resolved ) )
                continue;
            endpoint = resolved;
        }
        // others take no longer list than this
        UInt32 endpointSize = endpoint.ToString().ByteSize();
        if ( size + endpointSize > MaxEndpointsSize )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Too many endpoints for the others to be told of " << endpoint.ToString() );
            continue;
        }
        size += endpointSize;
        endpoints.Add( endpoint );
    }
    return FilterEndpoints( endpoints.ToString() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::CheckOwnEndpoints( void )
{GUCEF_TRACE;

    CDRNSession::CMember* self = m_session->GetMember( m_session->m_localPeerId );
    UInt32 version = m_session->m_node->GetEndpointsVersion();
    if ( GUCEF_NULL == self || version == m_endpointsVersion )
        return;
    m_endpointsVersion = version;
    CORE::CString endpoints = GetAdvertisedEndpoints();
    if ( endpoints.IsNULLOrEmpty() || endpoints == self->endpoints )
        return;
    self->endpoints = endpoints;
    if ( !m_session->IsElectionOn() )
        return;

    // a member that says of itself how it is reached
    CDRNMemberContact contact;
    contact.m_peerId = m_session->m_localPeerId;
    contact.m_endpoints = endpoints;
    contact.m_passesOn = false;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    contact.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    m_session->SendPartMessageToAll( DRN_SESSION_CONTACT, payload );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNMeshLinks::KeepRelayEndpoints( const CORE::CString& endpoints )
{GUCEF_TRACE;

    CDRNEndpointList all;
    all.FromString( endpoints );
    CDRNEndpointList relayed;
    for ( UInt32 i=0; i<all.GetCount(); ++i )
    {
        if ( all.Get( i ).GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) || CDRNNode::IsPlatformRelay( all.Get( i ).GetChannelType() ) )
            relayed.Add( all.Get( i ) );
    }
    return relayed.ToString();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::HasRelayEndpoint( const CORE::CString& endpoints )
{GUCEF_TRACE;

    return !KeepRelayEndpoints( endpoints ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNMeshLinks::GetEndpointsOf( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return CORE::CString::Empty;
    CORE::CString endpoints = FilterEndpoints( member->endpoints );
    return IsMemberRelayOnly( peerId ) ? KeepRelayEndpoints( endpoints ) : endpoints;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNMeshLinks::FilterEndpoints( const CORE::CString& endpoints ) const
{GUCEF_TRACE;

    // what the security policy does not allow is never passed on: with relayOnly only relay endpoints
    const CDRNSecurityPolicy& policy = m_session->m_settings.m_securityPolicy;
    if ( !policy.m_relayOnly && policy.m_allowedChannelTypes.empty() )
        return endpoints;

    CDRNEndpointList all;
    all.FromString( endpoints );
    CDRNEndpointList allowed;
    for ( UInt32 i=0; i<all.GetCount(); ++i )
    {
        if ( policy.IsEndpointAllowed( all.Get( i ) ) )
            allowed.Add( all.Get( i ) );
    }
    return allowed.ToString();
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendJoin( CDRNPeerLink* link, UInt32 peerId, UInt32 flags, const CORE::CDynamicBuffer& ticket, const UInt64* progress )
{GUCEF_TRACE;

    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteString( m_session->m_settings.m_sessionName );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( flags );
    writer.WriteString( m_session->m_node->GetSettings().m_nodeId );
    writer.WriteString( GetAdvertisedEndpoints() );
    UInt8 proof[ DRN_MESH_TICKET_SIZE ];
    if ( MakeMeshProof( *link, ticket, false, proof ) )
        writer.WriteSizedBytes( proof, DRN_MESH_TICKET_SIZE );
    if ( GUCEF_NULL != progress )
        writer.WriteVarUInt64( *progress );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_JOIN, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendJoinedReply( CDRNPeerLink* link, UInt32 result, const CORE::CString& reason, UInt32 peerId, UInt32 flags )
{GUCEF_TRACE;

    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( result );
    writer.WriteString( reason );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( flags );
    writer.WriteUInt8( (UInt8) m_session->m_topology );
    writer.WriteVarUInt32( m_session->m_sequencerPeerId );
    writer.WriteVarUInt64( m_session->m_sessionEpoch );
    if ( DRN_JOIN_OK == result && 0 != ( flags & DRN_JOIN_FLAG_LEADER_ELECTION ) )
    {
        const CORE::CDynamicBuffer& ticket = m_members[ peerId ].ticket;
        writer.WriteSizedBytes( ticket.GetConstBufferPtr(), ticket.GetDataSize() );
    }
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_JOINED, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendMeshJoined( CDRNPeerLink* link, const CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( DRN_JOIN_OK );
    writer.WriteString( CORE::CString::Empty );
    writer.WriteVarUInt32( m_session->m_localPeerId );
    writer.WriteVarUInt32( DRN_JOIN_FLAG_MESH );
    writer.WriteUInt8( (UInt8) m_session->m_topology );
    writer.WriteVarUInt32( m_session->m_sequencerPeerId );
    writer.WriteVarUInt64( m_session->m_sessionEpoch );
    UInt8 proof[ DRN_MESH_TICKET_SIZE ];
    if ( MakeMeshProof( *link, ticket, true, proof ) )
        writer.WriteSizedBytes( proof, DRN_MESH_TICKET_SIZE );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_JOINED, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendMeetingAnswer( CDRNPeerLink* link, const CORE::CDynamicBuffer& ticket, UInt64 progress )
{GUCEF_TRACE;

    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( DRN_JOIN_DENIED );
    writer.WriteString( "this member goes on without that one" );
    writer.WriteVarUInt32( m_session->m_localPeerId );
    writer.WriteVarUInt32( DRN_JOIN_FLAG_MESH );
    writer.WriteUInt8( (UInt8) m_session->m_topology );
    writer.WriteVarUInt32( m_session->m_sequencerPeerId );
    writer.WriteVarUInt64( m_session->m_sessionEpoch );
    UInt8 proof[ DRN_MESH_TICKET_SIZE ];
    if ( MakeMeshProof( *link, ticket, true, proof ) )
    {
        writer.WriteSizedBytes( proof, DRN_MESH_TICKET_SIZE );
        writer.WriteVarUInt64( progress );
    }
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_JOINED, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendMemberAdded( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( member->peerId );
    writer.WriteString( member->nodeId );
    writer.WriteString( GetEndpointsOf( peerId ) );
    if ( ticket.GetDataSize() > 0 )
        writer.WriteSizedBytes( ticket.GetConstBufferPtr(), ticket.GetDataSize() );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_MEMBER_ADDED, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SendConnectTo( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& ticket, UInt32 flags )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( member->peerId );
    writer.WriteString( GetEndpointsOf( peerId ) );
    if ( ticket.GetDataSize() > 0 || 0 != flags )
        writer.WriteSizedBytes( ticket.GetConstBufferPtr(), ticket.GetDataSize() );
    if ( 0 != flags )
        writer.WriteVarUInt32( flags );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_CONNECT_TO, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::MakeMeshProof( const CDRNPeerLink& link, const CORE::CDynamicBuffer& ticket, bool isAnswer, UInt8* proof )
{GUCEF_TRACE;

    // the answer has another label: the proof of the JOIN sent back proves nothing
    const char* label = isAnswer ? MeshJoinedLabel : MeshJoinLabel;
    UInt32 labelSize = (UInt32) ( isAnswer ? sizeof( MeshJoinedLabel ) : sizeof( MeshJoinLabel ) ) - 1;
    return DRN_MESH_TICKET_SIZE == ticket.GetDataSize() &&
           CDRNCrypto::Hkdf( link.GetTranscriptHash(), DRN_HANDSHAKE_HASH_SIZE, ticket.GetConstBufferPtr(), ticket.GetDataSize(),
                             label, labelSize, proof, DRN_MESH_TICKET_SIZE );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsProofOf( const CDRNPeerLink& link, const CORE::CDynamicBuffer& ticket, bool isAnswer, const CORE::CDynamicBuffer& proof )
{GUCEF_TRACE;

    UInt8 expected[ DRN_MESH_TICKET_SIZE ];
    return MakeMeshProof( link, ticket, isAnswer, expected ) && DRN_MESH_TICKET_SIZE == proof.GetDataSize() &&
           CDRNCrypto::ConstantTimeEquals( expected, proof.GetConstBufferPtr(), DRN_MESH_TICKET_SIZE );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::ReadTicket( CDRNWireReader& reader, CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    // an older sequencer gives none
    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    if ( 0 == reader.GetRemaining() || !reader.ReadSizedBytes( data, size ) || DRN_MESH_TICKET_SIZE != size )
        return false;
    ticket.SetDataSize( 0 );
    ticket.CopyFrom( 0, size, data );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::SetTicket( CMemberState& state, const CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    if ( ticket == state.ticket )
        return;
    state.previousTicket = state.ticket;
    state.ticket = ticket;
    state.provingTickets.insert( state.provingTickets.begin(), ticket );
    if ( state.provingTickets.size() > MaxProvingTickets )
        state.provingTickets.pop_back();
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnTicketShared( CMemberState& state, const CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    if ( ticket == state.ticket )
        state.previousTicket.Clear();
    for ( UInt32 i=0; i<state.provingTickets.size(); ++i )
    {
        if ( !( state.provingTickets[ i ] == ticket ) )
            continue;
        state.provingTickets.resize( i + 1 );
        break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::MakeTicket( CORE::CDynamicBuffer& ticket )
{GUCEF_TRACE;

    UInt8 secret[ DRN_MESH_TICKET_SIZE ];
    if ( !CDRNCrypto::RandomBytes( secret, DRN_MESH_TICKET_SIZE ) )
        return false;
    ticket.CopyFrom( 0, DRN_MESH_TICKET_SIZE, secret );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::GiveTickets( UInt32 newPeerId )
{GUCEF_TRACE;

    m_newTickets.clear();
    CDRNSession::CMember* member = m_session->GetMember( newPeerId );
    if ( GUCEF_NULL == member )
        return;
    // the others are told of it from here on
    LimitTexts( member->nodeId, member->endpoints );
    if ( IsMemberRelayOnly( newPeerId ) )
        member->endpoints = KeepRelayEndpoints( member->endpoints );
    if ( !IsLinkingMembers() || ( !m_session->IsElectionOn() && 0 == ( member->joinFlags & DRN_JOIN_FLAG_MESH_PROOF ) ) )
        return;
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* other = m_session->m_members[ i ];
        if ( GUCEF_NULL != other && other != member && !other->isLocal && other->known )
            MakeTicket( m_newTickets[ other->peerId ] );
    }
    if ( m_session->IsElectionOn() )
    {
        CORE::CDynamicBuffer ticket;
        if ( MakeTicket( ticket ) )
            SetTicket( m_members[ newPeerId ], ticket );
        m_introduced[ GetPairKey( newPeerId, m_session->m_localPeerId ) ] = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::IntroduceMember( UInt32 newPeerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( newPeerId );
    if ( GUCEF_NULL == member || member->link.IsNULL() )
        return;
    if ( m_session->IsElectionOn() )
        KeepCore();
    CDRNPeerLinkPtr link = member->link;
    UInt32 connectToFlags = DRN_TOPOLOGY_PEER_TO_PEER == m_session->m_topology ? 0 : DRN_CONNECT_TO_FLAG_STANDBY;
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        CDRNSession::CMember* other = m_session->m_members[ i ];
        if ( GUCEF_NULL == other || other == member || other->isLocal || !other->known )
            continue;
        // a secret for the two of them, which the new member proves itself with
        CORE::CDynamicBuffer ticket;
        TTicketMap::const_iterator found = m_newTickets.find( other->peerId );
        if ( m_newTickets.end() != found )
            ticket = (*found).second;
        if ( m_session->IsElectionOn() )
        {
            // a member that is away hears of the new one when it is back
            if ( !IsLinked( other->peerId ) )
                continue;
            bool isToBeLinked = IsPairToBeLinked( newPeerId, other->peerId );
            m_introduced[ GetPairKey( newPeerId, other->peerId ) ] = isToBeLinked;
            if ( !isToBeLinked )
            {
                SendMemberAdded( other->link.GetPointerAlways(), newPeerId, CORE::CDynamicBuffer() );
                continue;
            }
        }
        if ( !other->link.IsNULL() )
            SendMemberAdded( other->link.GetPointerAlways(), newPeerId, ticket );
        if ( IsLinkingMembers() )
            SendConnectTo( link.GetPointerAlways(), other->peerId, ticket, connectToFlags );
        // the new one can reach the other one only through a relay, and that one is at none: it can come to the new one
        if ( m_session->IsElectionOn() && IsMemberRelayOnly( newPeerId ) && !HasRelayEndpoint( other->endpoints ) )
            SendConnectTo( other->link.GetPointerAlways(), newPeerId, ticket, connectToFlags );
    }
    m_newTickets.clear();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNMeshLinks::GetPairKey( UInt32 peerId, UInt32 otherPeerId )
{GUCEF_TRACE;

    return peerId < otherPeerId ? ( (UInt64) peerId << 32 ) | otherPeerId : ( (UInt64) otherPeerId << 32 ) | peerId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsPairToBeLinked( UInt32 peerId, UInt32 otherPeerId ) const
{GUCEF_TRACE;

    // the links of PEER_TO_PEER carry the data, so there everybody has one with everybody
    return DRN_TOPOLOGY_PEER_TO_PEER == m_session->m_topology || m_session->m_memberCount <= m_session->m_settings.m_leaderElection.m_maxStandbyMembers ||
           m_core.end() != m_core.find( peerId ) || m_core.end() != m_core.find( otherPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsEligible( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    const CDRNLeaderRosterMember* rosterMember = m_session->m_rosterService->GetRoster().FindMember( peerId );
    return GUCEF_NULL != rosterMember ? rosterMember->m_isEligible : GUCEF_NULL != member && 0 == ( member->joinFlags & DRN_JOIN_FLAG_NOT_ELIGIBLE );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::KeepCore( void )
{GUCEF_TRACE;

    if ( m_session->m_memberCount <= m_session->m_settings.m_leaderElection.m_maxStandbyMembers )
    {
        // all are linked with each other
        m_core.clear();
        return;
    }

    // the leader is one of them
    UInt32 seats = m_session->m_settings.m_leaderElection.m_maxStandbyMembers;
    seats = seats > 0 ? seats - 1 : 0;

    TPeerIdSet core;
    for ( TPeerIdSet::const_iterator i=m_core.begin(); i!=m_core.end(); ++i )
        if ( core.size() < seats && IsLinked( *i ) && IsEligible( *i ) )
            core.insert( *i );

    // the best candidates by their score, who has none by the order they joined; who cannot lead comes last
    TPeerIdVector candidates;
    if ( core.size() < seats )
    {
        TDRNLeaderScoreVector ranking;
        m_session->GetLeaderRanking( ranking );
        for ( UInt32 i=0; i<ranking.size(); ++i )
            candidates.push_back( ranking[ i ].m_peerId );
        for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
            if ( GUCEF_NULL != m_session->m_members[ i ] )
                candidates.push_back( i );
    }
    for ( UInt32 pass=0; pass<2; ++pass )
        for ( UInt32 i=0; i<candidates.size() && core.size() < seats; ++i )
            if ( candidates[ i ] != m_session->m_localPeerId && IsLinked( candidates[ i ] ) && ( 0 < pass || IsEligible( candidates[ i ] ) ) )
                core.insert( candidates[ i ] );
    m_core.swap( core );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::IntroducePairs( void )
{GUCEF_TRACE;

    // members that were away, or have a place among those that are linked with everybody
    TPeerIdVector linked;
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
        if ( GUCEF_NULL != m_session->m_members[ i ] && m_session->m_members[ i ]->known && IsLinked( i ) )
            linked.push_back( i );
    UInt32 count = 0;
    for ( UInt32 i=0; i<linked.size(); ++i )
    {
        // the leaders before know the tickets between it and the members
        if ( m_introduced.end() != m_introduced.find( GetPairKey( linked[ i ], m_session->m_localPeerId ) ) )
            continue;
        if ( ++count > MaxPairsAtOnce )
            return;
        GiveOwnTicket( linked[ i ] );
    }
    for ( UInt32 i=0; i<linked.size(); ++i )
    {
        for ( UInt32 n=i + 1; n<linked.size(); ++n )
        {
            TPairMap::const_iterator found = m_introduced.find( GetPairKey( linked[ i ], linked[ n ] ) );
            if ( m_introduced.end() != found && ( (*found).second || !IsPairToBeLinked( linked[ i ], linked[ n ] ) ) )
                continue;
            if ( ++count > MaxPairsAtOnce )
                return;
            IntroducePair( linked[ i ], linked[ n ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::IntroducePair( UInt32 peerId, UInt32 otherPeerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    const CDRNSession::CMember* other = m_session->GetMember( otherPeerId );
    if ( GUCEF_NULL == member || GUCEF_NULL == other || member->link.IsNULL() || other->link.IsNULL() )
        return;
    CORE::CDynamicBuffer ticket;
    bool isToBeLinked = IsPairToBeLinked( peerId, otherPeerId );
    if ( isToBeLinked && !MakeTicket( ticket ) )
        return;
    m_introduced[ GetPairKey( peerId, otherPeerId ) ] = isToBeLinked;
    CDRNPeerLinkPtr link = member->link;
    CDRNPeerLinkPtr otherLink = other->link;
    SendMemberAdded( link.GetPointerAlways(), otherPeerId, ticket );
    SendMemberAdded( otherLink.GetPointerAlways(), peerId, ticket );
    if ( !isToBeLinked )
        return;
    // either can be the one that reaches the other
    UInt32 connectToFlags = DRN_TOPOLOGY_PEER_TO_PEER == m_session->m_topology ? 0 : DRN_CONNECT_TO_FLAG_STANDBY;
    SendConnectTo( link.GetPointerAlways(), otherPeerId, ticket, connectToFlags );
    SendConnectTo( otherLink.GetPointerAlways(), peerId, ticket, connectToFlags );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::GiveOwnTicket( UInt32 peerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    CORE::CDynamicBuffer ticket;
    if ( GUCEF_NULL == member || member->link.IsNULL() || !MakeTicket( ticket ) )
        return;
    m_introduced[ GetPairKey( peerId, m_session->m_localPeerId ) ] = true;
    SetTicket( m_members[ peerId ], ticket );
    CDRNPeerLinkPtr link = member->link;
    SendMemberAdded( link.GetPointerAlways(), m_session->m_localPeerId, ticket );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMemberProven( UInt32 peerId, const CDRNPeerLink& link )
{GUCEF_TRACE;

    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || !m_session->IsElectionOn() || !m_session->IsSequencer() || !IsMemberRelayOnly( peerId ) ||
         link.GetChannel().IsNULL() || link.GetChannel()->IsRelayed() ||
         CDRNNode::IsPlatformRelay( link.GetChannel()->GetChannelType() ) )
        return;
    // CDRNSession::EndRelayOnly() at the member
    member->joinFlags &= ~DRN_JOIN_FLAG_RELAY_ONLY;
    CDRNLeaderRoster roster;
    m_session->m_rosterService->BuildRoster( roster );
    CDRNLeaderRosterMember* entry = roster.FindMember( peerId );
    if ( GUCEF_NULL == entry )
        return;
    entry->m_isRelayOnly = false;
    m_session->m_rosterService->ChangeRoster( roster );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnLinkBound( UInt32 peerId )
{GUCEF_TRACE;

    m_members[ peerId ].linkedSince = CDRNClock::NowInMicroseconds();
    m_members[ peerId ].givenEndpoints.Clear();
    CDRNSession::CMember* member = m_session->GetMember( peerId );
    bool isStandby = IsStandbyPair( peerId );
    if ( GUCEF_NULL != member && !( isStandby ? member->standbyLink : member->link ).IsNULL() )
        SetEchoIntervalOf( *( isStandby ? member->standbyLink : member->link ).GetPointerAlways(), isStandby );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMemberAdded( UInt32 peerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL != member )
        LimitTexts( member->nodeId, member->endpoints );
    CORE::CDynamicBuffer ticket;
    if ( ReadTicket( reader, ticket ) )
        SetTicket( m_members[ peerId ], ticket );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMemberRemoved( UInt32 peerId )
{GUCEF_TRACE;

    m_core.erase( peerId );
    for ( UInt32 i=0; i<m_session->m_members.size() && !m_introduced.empty(); ++i )
        m_introduced.erase( GetPairKey( peerId, i ) );
    TMemberStateMap::iterator found = m_members.find( peerId );
    if ( m_members.end() == found )
        return;
    CMemberState state = (*found).second;
    m_members.erase( found );
    CancelConnector( state );
    DropPendingLink( state, "left the session" );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMemberLeaves( UInt32 peerId )
{GUCEF_TRACE;

    m_members[ peerId ].connectsFromHere = false;
    OnDirectLinkGone( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::OnPendingLinkClosed( CDRNPeerLink* link, UInt32 peerId )
{GUCEF_TRACE;

    TMemberStateMap::iterator found = m_members.find( peerId );
    if ( m_members.end() == found || (*found).second.pendingLink.IsNULL() || (*found).second.pendingLink.GetPointerAlways() != link )
        return false;
    (*found).second.pendingLink.Unlink();
    (*found).second.heldMessages.clear();
    (*found).second.heldMessageBytes = 0;
    RetryLater( (*found).second );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnConnectorDone( CDRNConnector* connector, bool succeeded )
{GUCEF_TRACE;

    for ( TMemberStateMap::iterator i=m_members.begin(); i!=m_members.end(); ++i )
    {
        UInt32 peerId = (*i).first;
        CMemberState& state = (*i).second;
        if ( state.connector.IsNULL() || state.connector.GetPointerAlways() != connector )
            continue;

        CDRNConnectorPtr memberConnector = state.connector;
        state.connector.Unlink();
        if ( !succeeded )
        {
            if ( 0 == state.failedConnects )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: No direct link with member " << peerId << ", its messages go through the sequencer" );
            RetryLater( state );
            return;
        }
        CDRNPeerLinkPtr link = memberConnector->GetLink();
        // the member is linked once it answered the JOIN, until then messages go through the sequencer
        link->SetSessionBinding( m_session, peerId );
        state.pendingLink = link;
        state.pendingSince = CDRNClock::NowInMicroseconds();
        state.pendingDeadline = state.pendingSince + (UInt64) m_session->m_settings.m_joinTimeoutMs * 1000;
        // when the member refused with the last ticket it may have missed that one
        state.pendingTicket = 0 != ( state.failedConnects & 1 ) && state.previousTicket.GetDataSize() > 0 ? state.previousTicket : state.ticket;
        SendJoin( link.GetPointerAlways(), m_session->m_localPeerId, DRN_JOIN_FLAG_MESH, state.pendingTicket );
        link->Flush();
        return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::HoldUntilProven( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    UInt32 peerId = link->GetSessionPeerId();
    TMemberStateMap::iterator found = m_members.find( peerId );
    if ( m_members.end() == found || (*found).second.pendingLink.IsNULL() || (*found).second.pendingLink.GetPointerAlways() != link )
        return false;
    if ( DRN_MSGCLASS_SESSION == message.m_msgClass && DRN_SESSION_JOINED == message.m_opcode )
        return false;
    if ( DRN_LANE_RELIABLE_ORDERED != message.m_lane && DRN_LANE_RELIABLE_UNORDERED != message.m_lane )
        return true;    // the sender does not count on it

    CMemberState& state = (*found).second;
    UInt32 size = message.m_payload.GetDataSize();
    if ( state.heldMessages.size() >= MaxHeldMessages || size > MaxHeldMessageBytes - state.heldMessageBytes )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Node \"" << link->GetRemoteNodeId() << "\" sends too much before it proves to be member " << peerId );
        RetryLater( state );
        DropPendingLink( state, "not proven to be the member" );
        return true;
    }
    state.heldMessages.push_back( message );
    state.heldMessageBytes += size;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMeshJoined( CDRNPeerLink* link, bool isAccepted, UInt32 peerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 linkPeerId = link->GetSessionPeerId();
    CDRNSession::CMember* member = m_session->GetMember( linkPeerId );
    TMemberStateMap::iterator found = m_members.find( linkPeerId );
    if ( GUCEF_NULL == member || m_members.end() == found || (*found).second.pendingLink.IsNULL() || (*found).second.pendingLink.GetPointerAlways() != link )
        return;     // nobody asked
    CMemberState& state = (*found).second;
    if ( !isAccepted || peerId != linkPeerId )
    {
        RetryLater( state );
        DropPendingLink( state, "no direct link with the member" );
        return;
    }

    // who answers proves itself too, or anybody at the endpoint could be the member. A node before protocol 2.6 cannot
    bool hasTicket = state.pendingTicket.GetDataSize() > 0;
    if ( m_session->IsElectionOn() || ( hasTicket && link->GetRemoteProtocolMinor() >= DRN_PROTOCOL_MINOR_LEADER_ELECTION ) )
    {
        CORE::CDynamicBuffer proof;
        if ( !ReadTicket( reader, proof ) || !IsProofOf( *link, state.pendingTicket, true, proof ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Node \"" << link->GetRemoteNodeId() << "\" answers as member " << linkPeerId << " and does not prove it" );
            RetryLater( state );
            DropPendingLink( state, "not proven to be the member" );
            return;
        }
        OnTicketShared( state, state.pendingTicket );
    }
    CDRNPeerLinkPtr linkPtr = state.pendingLink;
    TLinkMessageVector heldMessages;
    heldMessages.swap( state.heldMessages );
    state.heldMessageBytes = 0;
    state.pendingLink.Unlink();
    UInt32 generation = m_generation;
    CDRNPeerLinkPtr oldLink = IsStandbyPair( linkPeerId ) ? member->standbyLink : member->link;
    m_session->BindLink( link, member );
    if ( hasTicket && IsStillMember( generation, linkPeerId ) )
        OnMemberProven( linkPeerId, *link );
    EndReplacedLink( linkPeerId, oldLink, *link );

    // the lanes have no order among each other, so the member can have sent these after its answer
    for ( UInt32 i=0; i<heldMessages.size() && link->GetSession() == m_session && !link->IsClosed(); ++i )
        m_session->OnLinkMessage( link, heldMessages[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnHostJoined( CDRNWireReader& reader )
{GUCEF_TRACE;

    CORE::CDynamicBuffer ticket;
    if ( ReadTicket( reader, ticket ) )
        SetTicket( m_members[ m_session->m_sequencerPeerId ], ticket );
    const CDRNPeerLink* link = m_session->GetSequencerLink();
    if ( GUCEF_NULL != link && link->GetRemoteEndpoint().GetChannelType().Equals( CDRNEndpoint::ChannelTypeRelay, false ) )
        m_hostRelay = link->GetRemoteEndpoint();
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnMeshJoin( CDRNPeerLink* link, UInt32 peerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CORE::CDynamicBuffer proof;
    ReadTicket( reader, proof );

    // the later member makes the link with the earlier ones, and each has one with the sequencer from its own JOIN. With an
    // election, where everybody is proven, any member may make a link with any other one, the leader too
    bool isElectionOn = m_session->IsElectionOn();
    bool isMember = CDRNSession::SESSIONSTATE_MEMBER == m_session->m_state;
    if ( !IsLinkingMembers() || 0 == peerId || peerId == m_session->m_localPeerId || peerId > DRN_MAX_PEER_ID ||
         ( isElectionOn ? !isMember && CDRNSession::SESSIONSTATE_HOSTING != m_session->m_state : !isMember || peerId < m_session->m_localPeerId ) )
    {
        SendJoinedReply( link, DRN_JOIN_NOT_HOSTING, "no direct link with this member", 0, DRN_JOIN_FLAG_MESH );
        return;
    }
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL != member && member->known )
    {
        AnswerMeshJoin( link, peerId, proof );
        return;
    }
    if ( m_session->IsSequencer() )
    {
        if ( m_session->m_reconnector->OnMeetingJoin( *link, peerId, proof, reader ) )
            return;
        // it is its own word that is missing
        SendJoinedReply( link, DRN_JOIN_DENIED, "not a member of the session", 0, DRN_JOIN_FLAG_MESH );
        return;
    }

    // the word of the sequencer about this member can still be on its way
    CDRNPeerLinkPtr linkPtr = link->GetSharedPtr();
    bool isHeld = false;
    for ( UInt32 i=0; i<m_heldJoins.size() && !isHeld; ++i )
        isHeld = m_heldJoins[ i ].link == linkPtr;
    if ( isHeld || m_heldJoins.size() >= MaxHeldJoins )
    {
        SendJoinedReply( link, DRN_JOIN_DENIED, "too many wait to be linked", 0, DRN_JOIN_FLAG_MESH );
        return;
    }
    CHeldJoin held;
    held.link = linkPtr;
    held.peerId = peerId;
    held.proof = proof;
    held.deadline = CDRNClock::NowInMicroseconds() + HeldJoinTimeoutUs;
    m_heldJoins.push_back( held );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::AnswerMeshJoin( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& proof )
{GUCEF_TRACE;

    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    CMemberState& state = m_members[ peerId ];
    bool isProven = false;
    CORE::CDynamicBuffer ticket;
    if ( state.ticket.GetDataSize() > 0 || m_session->IsElectionOn() )
    {
        ticket = state.ticket;
        isProven = IsProofOf( *link, ticket, false, proof );
        if ( !isProven && state.previousTicket.GetDataSize() > 0 )
        {
            ticket = state.previousTicket;
            isProven = IsProofOf( *link, ticket, false, proof );
            // a leader before knows it: it does not take the place of a link that works
            if ( isProven && HasWorkingLink( peerId ) )
            {
                SendJoinedReply( link, DRN_JOIN_DENIED, "the member is linked", 0, DRN_JOIN_FLAG_MESH );
                return;
            }
        }
        else
        if ( isProven )
            OnTicketShared( state, ticket );
        if ( !isProven )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Node \"" << link->GetRemoteNodeId() << "\" claims to be member " << peerId << " and does not prove it" );
            SendJoinedReply( link, DRN_JOIN_DENIED, "not proven to be the member", 0, DRN_JOIN_FLAG_MESH );
            return;
        }
    }
    // without a ticket (an older node) nothing tells the member from another one: it keeps the link it has
    CDRNPeerLinkPtr oldLink = IsStandbyPair( peerId ) ? member->standbyLink : member->link;
    if ( !oldLink.IsNULL() && !oldLink->IsClosed() && !isProven )
    {
        SendJoinedReply( link, DRN_JOIN_DENIED, "the member is linked", 0, DRN_JOIN_FLAG_MESH );
        return;
    }
    // both make a link at once: the one of the higher peer id stays, also when the JOINs crossed
    if ( m_session->m_localPeerId > peerId &&
         ( ( !state.pendingLink.IsNULL() && CDRNClock::NowInMicroseconds() - state.pendingSince < GlareTimeUs ) ||
           ( !oldLink.IsNULL() && oldLink->IsOperational() && oldLink->IsInitiator() && CDRNClock::NowInMicroseconds() - state.linkedSince < GlareTimeUs ) ) )
    {
        SendJoinedReply( link, DRN_JOIN_DENIED, "a link with the member is being made", 0, DRN_JOIN_FLAG_MESH );
        return;
    }
    UInt32 generation = m_generation;
    CDRNPeerLinkPtr linkPtr = link->GetSharedPtr();
    CancelConnector( state );
    if ( !IsStillMember( generation, peerId ) )
        return;
    DropPendingLink( m_members[ peerId ], "the member made the link" );
    if ( !IsStillMember( generation, peerId ) || link->IsClosed() || GUCEF_NULL != link->GetSession() )
        return;

    member = m_session->GetMember( peerId );
    oldLink = IsStandbyPair( peerId ) ? member->standbyLink : member->link;
    SendMeshJoined( link, ticket );
    m_session->BindLink( link, member );
    if ( isProven && IsStillMember( generation, peerId ) )
        OnMemberProven( peerId, *link );
    EndReplacedLink( peerId, oldLink, *link );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::EndReplacedLink( UInt32 peerId, const CDRNPeerLinkPtr& oldLink, const CDRNPeerLink& newLink )
{GUCEF_TRACE;

    if ( oldLink.IsNULL() || oldLink.GetPointerAlways() == &newLink )
        return;
    // one end lost it and the other did not notice yet
    CDRNPeerLinkPtr link = oldLink;
    UInt32 generation = m_generation;
    link->SetSessionBinding( GUCEF_NULL, 0 );
    if ( !link->IsClosed() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, "the member made another link" );
    if ( IsStillMember( generation, peerId ) && !IsStandbyPair( peerId ) )
        m_session->m_replicator->OnDirectLinkLost( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::AnswerHeldJoins( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_heldJoins.size(); )
    {
        if ( m_heldJoins[ i ].peerId != peerId )
        {
            ++i;
            continue;
        }
        CHeldJoin held = m_heldJoins[ i ];
        m_heldJoins.erase( m_heldJoins.begin() + i );
        if ( !held.link->IsClosed() )
            AnswerMeshJoin( held.link.GetPointerAlways(), peerId, held.proof );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::CheckHeldJoins( UInt64 nodeNow )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_heldJoins.size(); )
    {
        CDRNPeerLinkPtr link = m_heldJoins[ i ].link;
        if ( !link->IsClosed() && nodeNow < m_heldJoins[ i ].deadline )
        {
            ++i;
            continue;
        }
        m_heldJoins.erase( m_heldJoins.begin() + i );
        if ( !link->IsClosed() )
            SendJoinedReply( link.GetPointerAlways(), DRN_JOIN_DENIED, "not a member of the session", 0, DRN_JOIN_FLAG_MESH );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnConnectTo( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 peerId = 0;
    CORE::CString endpoints;
    if ( !reader.ReadVarUInt32( peerId ) || !CDRNLeadershipProtocol::ReadBoundedString( reader, endpoints, MaxEndpointsSize ) )
        return;
    if ( CDRNSession::SESSIONSTATE_MEMBER != m_session->m_state || !IsLinkingMembers() || peerId == m_session->m_localPeerId )
        return;

    // MEMBER_LIST came first
    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || !member->known )
        return;
    CMemberState& state = m_members[ peerId ];
    bool isUnderWay = HasWorkingLink( peerId ) || !state.connector.IsNULL() || !state.pendingLink.IsNULL();
    if ( isUnderWay && !m_session->IsElectionOn() )
        return;
    // a new ticket counts for the next link, also when there is one
    CORE::CDynamicBuffer ticket;
    if ( ReadTicket( reader, ticket ) )
        SetTicket( state, ticket );
    if ( m_session->IsElectionOn() && !HasTicketFor( peerId ) )
        return;
    CORE::CString noNodeId;
    LimitTexts( noNodeId, endpoints );
    member->endpoints = endpoints;
    state.givenEndpoints.Clear();
    state.connectsFromHere = true;
    if ( !isUnderWay )
        ConnectToMember( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::ConnectToMember( UInt32 peerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    CMemberState& state = m_members[ peerId ];
    CDRNEndpointList endpointList;
    CORE::CString endpoints = state.givenEndpoints;
    if ( endpoints.IsNULLOrEmpty() )
    {
        CORE::CString noNodeId;
        endpoints = member->endpoints;
        LimitTexts( noNodeId, endpoints );
    }
    GetUsableEndpoints( endpoints, endpointList );
    if ( endpointList.IsEmpty() )
    {
        if ( 0 == state.failedConnects )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: Member " << peerId << " has no endpoints this one can use, its messages go through the sequencer" );
        // with an election it can tell of a relay it bound at later
        if ( m_session->IsElectionOn() )
            RetryLater( state );
        else
            state.connectsFromHere = false;
        return;
    }
    UInt32 generation = m_generation;
    CDRNConnectorPtr connector = m_session->m_node->ConnectToNamedEndpoints( endpointList, m_session->m_reconnector->IsTrying( peerId ) );
    if ( !IsStillMember( generation, peerId ) || !m_members[ peerId ].connector.IsNULL() || !m_members[ peerId ].pendingLink.IsNULL() || HasWorkingLink( peerId ) )
    {
        // the application ended it or made another one meanwhile
        connector->Cancel();
        if ( connector->HasSucceeded() )
            connector->GetLink()->Close( DRN_LINKREASON_CLOSED_BY_APP, "linking in another way" );
        return;
    }
    m_members[ peerId ].connector = connector;
    m_session->m_observer.SubscribeTo( connector.GetPointerAlways() );
    if ( connector->IsDone() )
    {
        m_session->m_observer.UnsubscribeFrom( *connector.GetPointerAlways() );
        OnConnectorDone( connector.GetPointerAlways(), connector->HasSucceeded() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::RetryLater( CMemberState& state )
{GUCEF_TRACE;

    UInt64 delayMs = m_session->m_settings.m_directLinkRetryMs;
    UInt64 longestMs = m_session->m_settings.m_directLinkRetryMaxMs > delayMs ? m_session->m_settings.m_directLinkRetryMaxMs : delayMs;
    for ( UInt32 i=0; i<state.failedConnects && delayMs < longestMs; ++i )
        delayMs *= 2;
    if ( delayMs > longestMs )
        delayMs = longestMs;
    ++state.failedConnects;
    state.nextConnect = CDRNClock::NowInMicroseconds() + delayMs * 1000;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMeshLinks::IsStillMember( UInt32 generation, UInt32 peerId ) const
{GUCEF_TRACE;

    return generation == m_generation && GUCEF_NULL != m_session->GetMember( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::CancelConnector( CMemberState& state )
{GUCEF_TRACE;

    if ( state.connector.IsNULL() )
        return;
    CDRNConnectorPtr connector = state.connector;
    state.connector.Unlink();
    m_session->m_observer.UnsubscribeFrom( *connector.GetPointerAlways() );
    connector->Cancel();
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::DropPendingLink( CMemberState& state, const CORE::CString& why )
{GUCEF_TRACE;

    if ( state.pendingLink.IsNULL() )
        return;
    CDRNPeerLinkPtr link = state.pendingLink;
    state.pendingLink.Unlink();
    state.heldMessages.clear();
    state.heldMessageBytes = 0;
    link->SetSessionBinding( GUCEF_NULL, 0 );
    if ( !link->IsClosed() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, why );
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::CheckDirectLinks( UInt64 nodeNow )
{GUCEF_TRACE;

    // an attempt can end at once and change the members, so each is looked up again
    GUCEF::vector< UInt32 > peerIds;
    for ( TMemberStateMap::const_iterator i=m_members.begin(); i!=m_members.end(); ++i )
        if ( (*i).second.connectsFromHere )
            peerIds.push_back( (*i).first );
    for ( UInt32 i=0; i<peerIds.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->GetMember( peerIds[ i ] );
        TMemberStateMap::iterator found = m_members.find( peerIds[ i ] );
        if ( GUCEF_NULL == member || m_members.end() == found )
            continue;
        CMemberState& state = (*found).second;
        if ( !state.connectsFromHere || !state.connector.IsNULL() )
            continue;
        if ( !state.pendingLink.IsNULL() )
        {
            if ( nodeNow < state.pendingDeadline )
                continue;
            RetryLater( state );
            DropPendingLink( state, "the member does not answer" );
        }
        else
        if ( 0 != m_session->m_settings.m_directLinkRetryMs && nodeNow >= state.nextConnect &&
             !IsLinked( peerIds[ i ] ) && !m_session->m_reconnector->IsTrying( peerIds[ i ] ) )
            ConnectToMember( peerIds[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMeshLinks::OnDirectLinkGone( UInt32 peerId )
{GUCEF_TRACE;

    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member )
        return;
    if ( IsStandbyPair( peerId ) )
        member->standbyLink.Unlink();
    else
    {
        UInt32 generation = m_generation;
        member->link.Unlink();
        m_session->m_replicator->OnDirectLinkLost( peerId );
        if ( !IsStillMember( generation, peerId ) )
            return;
    }
    CMemberState& state = m_members[ peerId ];
    if ( !state.connectsFromHere )
        return;
    // a link that comes and goes is not made again at once each time
    if ( CDRNClock::NowInMicroseconds() - state.linkedSince >= (UInt64) m_session->m_settings.m_directLinkRetryMaxMs * 1000 )
        state.failedConnects = 0;
    RetryLater( state );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
