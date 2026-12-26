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

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNRELAYSERVICE_H
#include "gucefDRN_CDRNRelayService.h"
#define GUCEF_DRN_CDRNRELAYSERVICE_H
#endif /* GUCEF_DRN_CDRNRELAYSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNRELAYSERVICE_H
#include "gucefDRN_CDRNRelayService.h"
#define GUCEF_DRN_CDRNRELAYSERVICE_H
#endif /* GUCEF_DRN_CDRNRELAYSERVICE_H ? */

#include "gucefDRN_CDRNRelayChannel.h"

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

/** Room for the FORWARD header in a message on the link to the relay */
static const UInt32 ForwardHeaderRoom = 8;

/** The unfragmented payload of a link over a datagram of the default size */
static const UInt32 DatagramLinkPayload = DRN_DEFAULT_DATAGRAM_SIZE - DRN_PACKET_PROTECTION_OVERHEAD - DRN_MAX_PACKET_HEADER_SIZE - DRN_MAX_MESSAGE_HEADER_SIZE;

/**
 *  The same for a link that itself goes through a relay. A member that passes packets on can have such a link with either
 *  end, so what goes through a member is never larger
 */
static const UInt32 RelayedLinkPayload = DatagramLinkPayload - ForwardHeaderRoom - DRN_PACKET_PROTECTION_OVERHEAD - DRN_MAX_PACKET_HEADER_SIZE - DRN_MAX_MESSAGE_HEADER_SIZE;

/** A binding is made again after this long, twice as long after each further failure */
static const UInt32 FirstRetryDelayMs = 1000;
static const UInt32 MaxRetryDelayMs = 30000;

/** A binding that held this long starts with the first delay again */
static const UInt64 StableBindingTime = 30000000;

/** The other end is told of another ping when it differs by this many microseconds */
static const UInt32 PingChangeToTell = 5000;

/** More than the accepted loss has to last this long in microseconds before the relay counts as failed */
static const UInt64 LossHoldTime = 10000000;

/** How long in microseconds a relay that failed for this end alone is told as not usable, so that the other end leaves it */
static const UInt64 UnusableTime = 2000000;

/** Of the names this node gives the members it is bound at, followed by a number */
static const char* const OverLinkHostPrefix = "drn-member-";
static const char* const OverLinkVia = "link";

/** Relays in one RELAY_PATHS, what CDRNRelayRouteSettings::maxRelays can be */
static const UInt32 MaxToldPaths = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Splits the path of a relay endpoint, /realm/peerId, the peer id being one a relay service can have */
static bool
ParseRelayPath( const CORE::CString& path, CORE::CString& realm, UInt32& peerId )
{GUCEF_TRACE;

    if ( path.Length() < 2 || '/' != path[ 0 ] )
        return false;
    CORE::CString rest = path.SubstrFromRange( 1, path.Length() );
    Int32 slash = rest.HasChar( '/', false );
    if ( slash <= 0 )
        return false;
    realm = rest.SubstrToIndex( (UInt32) slash, true );
    UInt64 id = CORE::StringToUInt64( rest.SubstrFromRange( (UInt32) slash + 1, rest.Length() ), 0 );
    if ( 0 == id || id > MaxRelayPeerId )
        return false;
    peerId = (UInt32) id;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether a packet opens a handshake: it is not of a link that is there already */
static bool
OpensHandshake( const UInt8* packet, UInt32 packetSize )
{GUCEF_TRACE;

    CDRNWireReader reader( packet, packetSize );
    CDRNPacketHeader header;
    if ( !CDRNPacketCodec::ReadHeader( reader, header ) )
        return false;
    CDRNMessageView message;
    while ( reader.GetRemaining() > 0 && CDRNPacketCodec::ReadMessage( reader, message ) )
        if ( DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_HELLO == message.opcode )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNRelayBinding::MaxAcceptedChannels;
const UInt32 CDRNRelayBinding::MaxRealmNameSize;

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::CPath::CPath( void )
    : pathId( 0 )
    , binding( GUCEF_NULL )
    , relayKey()
    , relayAddress()
    , remotePeerId( 0 )
    , isPrimary( false )
    , isAccepted( false )
    , isOpenedByOther( false )
    , isOtherKnown( false )
    , isOtherUsable( false )
    , otherPingUs( 0 )
    , isTold( false )
    , awaitsUnknown( false )
    , saysUnknown( false )
    , saysUnusable( false )
    , isUnusableSent( false )
    , unusableSince( 0 )
    , lastArrival( 0 )
    , sentPeerId( 0 )
    , sentPingUs( 0 )
    , isUsableSent( false )
    , isKnownSent( false )
    , isSent( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::CDRNRelayChannel( CDRNRelayClient& client )
    : CIDRNChannel()
    , m_client( &client )
    , m_capabilities()
    , m_pulseGenerator()
    , m_remote()
    , m_realm()
    , m_paths()
    , m_nextPathId( 1 )
    , m_pathInUse( 0 )
    , m_route()
    , m_told()
    , m_seenBindings( 0 )
    , m_routeNumber( 0 )
    , m_choiceNumber( 0 )
    , m_isRouteDue( false )
    , m_pendingChoice( 0 )
    , m_isLinkOperational( false )
    , m_isInitiator( false )
    , m_lastReceive( 0 )
    , m_usualGap( 0 )
    , m_isSilent( false )
    , m_hasNoWorkingPath( false )
    , m_lastRouteChange( 0 )
    , m_lossPermille( 0 )
    , m_lossSince( 0 )
    , m_lastPathsSent( 0 )
    , m_arePathsForced( false )
    , m_connected( false )
    , m_announceConnected( false )
    , m_announceDisconnected( false )
    , m_rxView()
    , m_rxEventData( &m_rxView )
{GUCEF_TRACE;

    m_capabilities.m_isReliable = false;
    m_capabilities.m_isDatagram = true;
    m_capabilities.m_maxPacketSize = DRN_DEFAULT_DATAGRAM_SIZE;
    m_capabilities.m_isBrowserCompatible = false;
    m_capabilities.m_canListen = false;
}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::~CDRNRelayChannel()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_client )
        m_client->Detach( *this );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::Connect( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    CORE::CString realm;
    UInt32 peerId = 0;
    if ( GUCEF_NULL == m_client || remote.GetChannelType() != CDRNEndpoint::ChannelTypeRelay ||
         0 == remote.GetPort() || !ParseRelayPath( remote.GetPath(), realm, peerId ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayChannel: Not a relay endpoint: " << remote.ToString() );
        return false;
    }
    CORE::CString via = remote.GetParams().GetValueAlways( "via", CORE::CVariant( CDRNEndpoint::ChannelTypeUdp ) ).AsString( CDRNEndpoint::ChannelTypeUdp, true );
    CORE::CString relayPolicy = remote.GetParams().GetValueAlways( "relayPolicy" ).AsString( CORE::CString::Empty, true );
    CORE::CString relayKey = remote.GetParams().GetValueAlways( "relayKey" ).AsString( CORE::CString::Empty, true );

    m_remote = remote;
    m_realm = realm;
    CDRNRelayBinding* binding = m_client->FindBinding( remote.GetHost(), remote.GetPort(), via, realm );
    // the other end can know the relay at an address of its own, the key tells that this node is bound there already
    if ( GUCEF_NULL == binding )
        binding = m_client->FindBindingByKey( relayKey, realm );
    if ( GUCEF_NULL == binding && CDRNRelayClient::IsOverLinkForm( remote ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayChannel: Not bound at " << remote.ToString() );
        return false;
    }
    if ( GUCEF_NULL == binding || ( !binding->m_isOverLink && !binding->m_advertise ) )
    {
        // another node can name a relay of its own to collect the token: it is for those the application named
        bool isTold = m_client->m_node->IsToldRelay( GUCEF_NULL == binding ? remote : binding->GetEndpoint(), relayPolicy, relayKey );
        const CORE::CString token = isTold ? m_client->m_node->GetSettings().m_relayToken : CORE::CString();
        if ( GUCEF_NULL == binding )
            binding = m_client->AddBinding( remote.GetHost(), remote.GetPort(), via, realm, 0, token, false, relayPolicy, relayKey );
        else
        if ( isTold )
            m_client->TrustBinding( *binding, token, relayPolicy, relayKey );
    }
    if ( GUCEF_NULL == binding )
        return false;
    if ( CDRNRelayBinding::BINDINGSTATE_WAITING == binding->m_state )
        m_client->StartBinding( *binding );
    m_client->AttachChannel( *binding, *this, peerId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::Close( void )
{GUCEF_TRACE;

    m_connected = false;
    m_announceConnected = false;
    if ( GUCEF_NULL != m_client )
        m_client->Detach( *this );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsConnected( void ) const
{GUCEF_TRACE;

    return m_connected;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::SendPacket( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_connected || GUCEF_NULL == m_client || size > m_capabilities.m_maxPacketSize )
        return false;
    const CPath* path = FindPath( m_pathInUse );
    if ( !m_isSilent && !m_hasNoWorkingPath && GUCEF_NULL != path && IsPathReady( *path ) )
        return SendOver( *path, data, size );

    // nobody knows which way still works: over all, what arrives twice is dropped by the link
    bool isSent = false;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        isSent = ( IsPathReady( m_paths[ i ] ) && SendOver( m_paths[ i ], data, size ) ) || isSent;
    return isSent;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::SendOver( const CPath& path, const void* data, UInt32 size )
{GUCEF_TRACE;

    return m_client->Forward( *path.binding, path.remotePeerId, data, size );
}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::CPath*
CDRNRelayChannel::FindPath( UInt32 pathId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( m_paths[ i ].pathId == pathId )
            return &m_paths[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNRelayChannel::CPath*
CDRNRelayChannel::FindPath( UInt32 pathId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( m_paths[ i ].pathId == pathId )
            return &m_paths[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::CPath*
CDRNRelayChannel::FindPathOf( const CDRNRelayBinding& binding )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( m_paths[ i ].binding == &binding )
            return &m_paths[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel::CPath&
CDRNRelayChannel::AddPrimaryPath( CDRNRelayBinding& binding, UInt32 remotePeerId )
{GUCEF_TRACE;

    // whom the link is made with over this relay knows this end there, or learns it from the first packet
    CPath path;
    path.pathId = m_nextPathId++;
    path.binding = &binding;
    path.remotePeerId = remotePeerId;
    path.isPrimary = true;
    path.isOtherKnown = true;
    path.isOtherUsable = true;
    m_paths.push_back( path );
    m_pathInUse = path.pathId;
    return m_paths.back();
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsClaimStanding( const CPath& path ) const
{GUCEF_TRACE;

    if ( 0 == path.remotePeerId || CDRNRelayBinding::BINDINGSTATE_BOUND != path.binding->m_state )
        return false;
    const CDRNRelayChannel* owner = CDRNRelayClient::GetOwner( *path.binding, path.remotePeerId );
    return GUCEF_NULL == owner || this == owner;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsPathReady( const CPath& path ) const
{GUCEF_TRACE;

    // to an end that does not know the id of this one there a packet would be one of a stranger
    return path.isOtherKnown && 0 != path.remotePeerId && CDRNRelayBinding::BINDINGSTATE_BOUND == path.binding->m_state &&
           path.binding->m_maxPacketSize >= m_capabilities.m_maxPacketSize;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsPathWorking( const CPath& path, UInt64 now ) const
{GUCEF_TRACE;

    return CDRNRelayBinding::BINDINGSTATE_BOUND == path.binding->m_state && path.binding->m_maxPacketSize >= m_capabilities.m_maxPacketSize &&
           m_client->IsAnswering( *path.binding, now );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayChannel::GetReadyPathCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( IsPathReady( m_paths[ i ] ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayChannel::GetCumulativePingUs( void ) const
{GUCEF_TRACE;

    return m_route.GetCumulativePingUs( m_pathInUse );
}

/*-------------------------------------------------------------------------*/

const CDRNChannelCapabilities&
CDRNRelayChannel::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNRelayChannel::GetRemoteEndpoint( void ) const
{GUCEF_TRACE;

    const CPath* path = FindPath( m_pathInUse );
    if ( GUCEF_NULL == path || path->isPrimary )
        return m_remote;
    return path->binding->GetEndpointOf( path->remotePeerId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNRelayChannel::GetChannelType( void ) const
{GUCEF_TRACE;

    return CDRNEndpoint::ChannelTypeRelay;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNRelayChannel::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsRelayed( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayChannel::GetRemotePeerId( void ) const
{GUCEF_TRACE;

    const CPath* path = FindPath( m_pathInUse );
    return GUCEF_NULL != path ? path->remotePeerId : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::OnBindingReady( UInt32 maxPacketSize )
{GUCEF_TRACE;

    if ( maxPacketSize < m_capabilities.m_maxPacketSize )
        m_capabilities.m_maxPacketSize = maxPacketSize;
    if ( !m_connected )
    {
        m_connected = true;
        m_announceConnected = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::OnBindingGone( void )
{GUCEF_TRACE;

    m_pathInUse = 0;
    m_isLinkOperational = false;
    m_announceConnected = false;
    m_announceDisconnected = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::OnPacket( const UInt8* data, UInt32 size )
{GUCEF_TRACE;
    if ( !m_connected )
        return;
    m_rxView.LinkTo( data, size );
    NotifyObservers( PacketReceivedEvent, &m_rxEventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::Tick( UInt64 now )
{GUCEF_TRACE;
    if ( m_announceConnected )
    {
        m_announceConnected = false;
        if ( !NotifyObservers( ChannelConnectedEvent ) )
            return;
    }
    if ( m_announceDisconnected )
    {
        m_announceDisconnected = false;
        m_connected = false;
        NotifyObservers( ChannelDisconnectedEvent );
        return;
    }
    if ( m_isLinkOperational && m_connected && GUCEF_NULL != m_client )
        UpdateRoute( now );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::NameRelay( CPath& path )
{GUCEF_TRACE;

    path.relayKey = path.binding->m_provenKey;
    path.relayAddress = CORE::CString::Empty;
    if ( path.relayKey.IsNULLOrEmpty() && !path.binding->m_isOverLink )
        path.relayAddress = path.binding->m_via + "://" + CDRNEndpoint::MakeHostAndPort( path.binding->m_relayHost, path.binding->m_relayPort );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsSameRelay( const CPath& path, const CORE::CString& realm, const CDRNRelayPathInfo& info )
{GUCEF_TRACE;

    if ( realm != info.m_realm )
        return false;
    if ( !path.relayKey.IsNULLOrEmpty() || !info.m_relayKey.IsNULLOrEmpty() )
        return path.relayKey == info.m_relayKey;
    return !path.relayAddress.IsNULLOrEmpty() && path.relayAddress == info.m_relayEndpoint;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::SyncPaths( bool isNews )
{GUCEF_TRACE;

    m_seenBindings = m_client->m_bindingsNumber;

    // a path for each relay this node is bound at in the realm, one relay reached in two ways being one
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( CDRNRelayBinding::BINDINGSTATE_BOUND == m_paths[ i ].binding->m_state )
            NameRelay( m_paths[ i ] );
    for ( UInt32 b=0; b<m_client->m_bindings.size(); ++b )
    {
        CDRNRelayBinding* binding = m_client->m_bindings[ b ];
        if ( CDRNRelayBinding::BINDINGSTATE_BOUND != binding->m_state || binding->m_realm != m_realm || GUCEF_NULL != FindPathOf( *binding ) || !m_client->MayUse( *binding ) )
            continue;
        CPath path;
        path.binding = binding;
        NameRelay( path );
        bool isListed = !path.relayKey.IsNULLOrEmpty() || !path.relayAddress.IsNULLOrEmpty();
        for ( UInt32 i=0; i<m_paths.size() && isListed; ++i )
            isListed = path.relayKey != m_paths[ i ].relayKey || path.relayAddress != m_paths[ i ].relayAddress;
        if ( !isListed )
            continue;
        path.pathId = m_nextPathId++;
        m_paths.push_back( path );
    }

    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        const CDRNRelayPathInfo* told = GUCEF_NULL;
        for ( UInt32 n=0; n<m_told.size() && GUCEF_NULL == told; ++n )
            if ( IsSameRelay( path, m_realm, m_told[ n ] ) )
                told = &m_told[ n ];
        if ( GUCEF_NULL == told )
        {
            if ( path.isTold )
            {
                path.isOtherKnown = false;
                path.isOtherUsable = false;
            }
            continue;
        }
        path.isTold = true;
        if ( told->m_ownPeerId != path.remotePeerId )
        {
            // it stays one of the accepted channels, or an end that names another id each time could make any number of them
            bool isAccepted = path.isAccepted;
            path.isAccepted = false;
            CDRNRelayClient::ReleasePath( *this, path );
            path.isAccepted = isAccepted;
            path.saysUnknown = path.saysUnknown || 0 != path.remotePeerId;
            path.isPrimary = false;
            path.remotePeerId = told->m_ownPeerId;
        }
        path.otherPingUs = told->m_pingUs;
        path.isOtherUsable = told->m_isUsable && 0 != told->m_ownPeerId;
        bool isBound = CDRNRelayBinding::BINDINGSTATE_BOUND == path.binding->m_state;
        if ( isBound && 0 != path.remotePeerId && !path.isPrimary )
            CDRNRelayClient::AddClaim( *path.binding, *this );
        if ( !isNews )
            continue;
        if ( !told->m_isOtherKnown )
        {
            path.isOtherKnown = false;
            path.awaitsUnknown = false;
        }
        else
        if ( !isBound )
        {
            // that is the id of a binding that is gone
            path.isOtherKnown = false;
            path.awaitsUnknown = true;
        }
        else
        if ( !path.awaitsUnknown )
        {
            path.isOtherKnown = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::OnBindingLost( CDRNRelayBinding& binding )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        if ( path.binding != &binding )
            continue;
        if ( path.isOtherKnown )
            path.awaitsUnknown = true;
        path.isOtherKnown = false;
        path.isPrimary = false;
        path.isAccepted = false;
        if ( CDRNRelayBinding::BINDINGSTATE_FAILED == binding.m_state )
        {
            // it does not come again
            m_route.RemovePath( path.pathId );
            m_paths.erase( m_paths.begin() + i );
        }
        return GetReadyPathCount() > 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::SetPeerLinkState( bool isInitiator, UInt64 lastReceive, UInt32 lossPermille )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_client || m_announceDisconnected || !m_connected )
        return;
    if ( !m_isLinkOperational )
    {
        m_isLinkOperational = true;
        m_isInitiator = isInitiator;
        m_route.SetSettings( m_client->m_node->GetSettings().m_relayRoute );
        SyncPaths( false );
    }
    else
    if ( lastReceive > m_lastReceive )
    {
        // one long silence says little of how often the other end sends
        UInt64 gap = lastReceive - m_lastReceive;
        UInt64 most = 2 * m_client->GetSilenceTime();
        m_usualGap = ( 7 * m_usualGap + ( gap < most ? gap : most ) ) / 8;
    }
    m_lastReceive = lastReceive;
    m_lossPermille = lossPermille;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayChannel::GetRouteNumber( void ) const
{GUCEF_TRACE;

    return m_routeNumber;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::UsePath( UInt32 pathId, UInt64 now )
{GUCEF_TRACE;

    m_hasNoWorkingPath = 0 == pathId;
    if ( 0 == pathId || pathId == m_pathInUse )
        return;
    m_pathInUse = pathId;
    ++m_routeNumber;
    m_lastRouteChange = now;
    m_lossSince = 0;
    if ( m_isInitiator )
    {
        ++m_choiceNumber;
        m_isRouteDue = true;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayChannel(" << CORE::PointerToString( this ) << "): Packets go to " << GetRemoteEndpoint().ToString() << " from here on" );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::FailPathInUse( UInt64 now, const char* why )
{GUCEF_TRACE;

    CPath* path = FindPath( m_pathInUse );
    if ( GUCEF_NULL == path )
        return;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayChannel(" << CORE::PointerToString( this ) << "): Leaving the relay at " << path->binding->m_relayHost << ":" <<
        path->binding->m_relayPort << ": " << why );
    m_route.OnPathFailed( path->pathId, now / 1000 );
    path->saysUnusable = true;
    path->isUnusableSent = false;
    path->unusableSince = now;
    m_lossSince = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsOtherHeardElsewhere( UInt64 now, UInt64 silenceTime ) const
{GUCEF_TRACE;

    // The other end has left the path in use and what it says about that is still on its way: the path can be the reason
    const CPath* inUse = FindPath( m_pathInUse );
    if ( GUCEF_NULL == inUse )
        return false;
    UInt64 since = inUse->lastArrival > m_lastRouteChange ? inUse->lastArrival : m_lastRouteChange;
    if ( 0 == since || now <= since || now - since <= silenceTime )
        return false;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( &m_paths[ i ] != inUse && m_paths[ i ].lastArrival > since )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::UpdateSilence( UInt64 now )
{GUCEF_TRACE;

    UInt64 silenceTime = m_client->GetSilenceTime();
    if ( silenceTime < 2 * m_usualGap )
        silenceTime = 2 * m_usualGap;
    bool isOtherSilent = now > m_lastReceive && now - m_lastReceive > silenceTime;
    m_isSilent = isOtherSilent || IsOtherHeardElsewhere( now, silenceTime );
    if ( !isOtherSilent )
        return;

    // The half of the way that this end does not see can be cut, for one direction only too. Then the other end does not
    // notice, so after half that time more it is told to use another relay
    UInt64 since = m_lastReceive > m_lastRouteChange ? m_lastReceive : m_lastRouteChange;
    if ( now > since && now - since > silenceTime + silenceTime / 2 && m_route.HasOtherPath( m_pathInUse, now / 1000 ) )
        FailPathInUse( now, "nothing comes from the other end" );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::UpdateRoute( UInt64 now )
{GUCEF_TRACE;

    if ( m_seenBindings != m_client->m_bindingsNumber )
        SyncPaths( false );
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        UInt32 samples = 0;
        UInt32 pingUs = CDRNRelayClient::GetPingUs( *path.binding, samples );
        m_route.SetPath( path.pathId, pingUs, path.otherPingUs, samples, path.isOtherUsable && IsPathReady( path ) && IsPathWorking( path, now ) );
        if ( path.saysUnusable && path.isUnusableSent && now - path.unusableSince >= UnusableTime )
            path.saysUnusable = false;
    }
    if ( 0 == m_route.GetPath() )
        m_route.SetChoice( m_pathInUse, now / 1000 );
    if ( 0 != m_pendingChoice && m_route.SetChoice( m_pendingChoice, now / 1000 ) )
        m_pendingChoice = 0;

    UpdateSilence( now );

    // a relay over its limit answers in time and drops packets
    UInt32 maxLoss = m_client->m_node->GetSettings().m_relayRoute.m_maxLossPermille;
    if ( 0 == maxLoss || m_lossPermille <= maxLoss )
        m_lossSince = 0;
    else
    if ( 0 == m_lossSince )
        m_lossSince = now;
    else
    if ( now - m_lossSince >= LossHoldTime && m_route.HasOtherPath( m_pathInUse, now / 1000 ) )
        FailPathInUse( now, "too many packets are lost" );

    // the end that did not make the link changes by itself only when the relay in use fails
    UInt32 pathId = 0;
    m_route.Update( now / 1000, !m_isInitiator || m_client->m_onlyFailures, pathId );
    UsePath( pathId, now );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::IsUsableForOther( const CPath& path, UInt64 now ) const
{GUCEF_TRACE;

    if ( !IsPathWorking( path, now ) )
        return false;
    if ( !path.saysUnusable )
        return true;
    // better than none
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( &m_paths[ i ] != &path && IsPathReady( m_paths[ i ] ) && IsPathWorking( m_paths[ i ], now ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::ArePathsDue( UInt64 now ) const
{GUCEF_TRACE;

    if ( m_arePathsForced )
        return true;
    const CDRNRelayRouteSettings& settings = m_client->m_node->GetSettings().m_relayRoute;
    bool isIntervalOver = now - m_lastPathsSent >= (UInt64) settings.m_checkIntervalMs * 1000;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        const CPath& path = m_paths[ i ];
        if ( path.relayKey.IsNULLOrEmpty() && path.relayAddress.IsNULLOrEmpty() )
            continue;
        if ( !path.isSent || path.saysUnknown || path.sentPeerId != path.binding->m_boundPeerId || path.isUsableSent != IsUsableForOther( path, now ) ||
             path.isKnownSent != IsClaimStanding( path ) )
            return true;
        UInt32 samples = 0;
        UInt32 pingUs = CDRNRelayClient::GetPingUs( *path.binding, samples );
        if ( samples < settings.m_samplesNeeded )
            continue;
        if ( 0 == path.sentPingUs && 0 != pingUs )
            return true;
        UInt32 change = pingUs > path.sentPingUs ? pingUs - path.sentPingUs : path.sentPingUs - pingUs;
        if ( isIntervalOver && change >= PingChangeToTell )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::WritePaths( CORE::CDynamicBuffer& payload, UInt64 now )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( !m_paths[ i ].relayKey.IsNULLOrEmpty() || !m_paths[ i ].relayAddress.IsNULLOrEmpty() )
            ++count;
    if ( count > MaxToldPaths )
        count = MaxToldPaths;

    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( count );
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        if ( path.relayKey.IsNULLOrEmpty() && path.relayAddress.IsNULLOrEmpty() )
            continue;
        UInt32 samples = 0;
        UInt32 pingUs = CDRNRelayClient::GetPingUs( *path.binding, samples );
        CDRNRelayPathInfo info;
        info.m_relayKey = path.relayKey;
        info.m_relayEndpoint = path.relayAddress;
        info.m_realm = m_realm;
        info.m_ownPeerId = path.binding->m_boundPeerId;
        // a ping is told once there are enough samples of it: the other end does not get their number
        info.m_pingUs = samples >= m_client->m_node->GetSettings().m_relayRoute.m_samplesNeeded ? pingUs : path.sentPingUs;
        info.m_isUsable = IsUsableForOther( path, now );
        info.m_isOtherKnown = IsClaimStanding( path ) && !path.saysUnknown;
        if ( count > 0 )
        {
            info.Write( writer );
            --count;
        }
        path.isSent = true;
        path.sentPeerId = info.m_ownPeerId;
        path.sentPingUs = info.m_pingUs;
        path.isUsableSent = info.m_isUsable;
        path.isKnownSent = info.m_isOtherKnown;
        path.saysUnknown = false;
        if ( path.saysUnusable && !info.m_isUsable )
            path.isUnusableSent = true;
    }
    m_arePathsForced = false;
    m_lastPathsSent = now;
    payload.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayChannel::WriteRoute( CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    m_isRouteDue = false;
    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( m_choiceNumber );
    const CPath* path = FindPath( m_pathInUse );
    writer.WriteString( GUCEF_NULL != path ? path->relayKey : CORE::CString::Empty );
    writer.WriteString( GUCEF_NULL != path ? path->relayAddress : CORE::CString::Empty );
    writer.WriteString( m_realm );
    payload.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::TakePeerMessage( UInt32& opcode, CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    if ( !m_isLinkOperational || GUCEF_NULL == m_client )
        return false;
    // what the choice stands on goes first
    UInt64 now = CDRNClock::NowInMicroseconds();
    if ( ArePathsDue( now ) )
    {
        opcode = DRN_LINK_RELAY_PATHS;
        WritePaths( payload, now );
        return true;
    }
    if ( m_isRouteDue )
    {
        opcode = DRN_LINK_RELAY_ROUTE;
        WriteRoute( payload );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::OnPeerMessage( UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_client || !m_connected || m_announceDisconnected )
        return false;
    switch ( opcode )
    {
        case DRN_LINK_RELAY_PATHS: return ReadPaths( reader );
        case DRN_LINK_RELAY_ROUTE: return ReadRoute( reader );
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::ReadPaths( CDRNWireReader& reader )
{GUCEF_TRACE;

    // all of it or nothing
    UInt32 count = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, count, MaxToldPaths ) )
        return false;
    TDRNRelayPathInfoVector told;
    for ( UInt32 i=0; i<count; ++i )
    {
        CDRNRelayPathInfo info;
        if ( !info.Read( reader ) || info.m_ownPeerId > MaxRelayPeerId )
            return false;
        told.push_back( info );
    }
    m_told.swap( told );
    SyncPaths( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayChannel::ReadRoute( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 number = 0;
    CDRNRelayPathInfo info;
    if ( !reader.ReadVarUInt32( number ) || !CDRNLeadershipProtocol::ReadBoundedString( reader, info.m_relayKey, 128 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, info.m_relayEndpoint, 512 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, info.m_realm, CDRNRelayBinding::MaxRealmNameSize ) )
        return false;
    // only the end that made the link chooses
    if ( m_isInitiator || !m_isLinkOperational || number <= m_choiceNumber )
        return false;
    m_choiceNumber = number;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        if ( IsSameRelay( m_paths[ i ], m_realm, info ) )
        {
            // taken at the next tick, with what is known of the relay then
            m_pendingChoice = m_paths[ i ].pathId;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CDRNRelayBinding::CDRNRelayBinding( void )
    : m_relayHost()
    , m_relayPort( 0 )
    , m_via()
    , m_realm()
    , m_token()
    , m_relayPolicy()
    , m_relayKey()
    , m_provenKey()
    , m_requestedPeerId( 0 )
    , m_boundPeerId( 0 )
    , m_isOverLink( false )
    , m_advertise( false )
    , m_state( BINDINGSTATE_CONNECTING )
    , m_failure()
    , m_connector()
    , m_link()
    , m_maxPacketSize( DRN_DEFAULT_DATAGRAM_SIZE )
    , m_channelsByPeerId()
    , m_waiting()
    , m_claims()
    , m_acceptedCount( 0 )
    , m_acceptLimitReported( false )
    , m_stateSince( 0 )
    , m_retryDelayMs( 0 )
    , m_retryTime( 0 )
    , m_isLossReported( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNRelayBinding::GetEndpoint( void ) const
{GUCEF_TRACE;

    CDRNEndpoint endpoint = GetEndpointOf( m_boundPeerId );
    if ( !m_relayPolicy.IsNULLOrEmpty() )
        endpoint.GetParams().Set( "relayPolicy", CORE::CVariant( m_relayPolicy ) );
    if ( !m_relayKey.IsNULLOrEmpty() )
        endpoint.GetParams().Set( "relayKey", CORE::CVariant( m_relayKey ) );
    return endpoint;
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNRelayBinding::GetEndpointOf( UInt32 peerId ) const
{GUCEF_TRACE;

    return CDRNEndpoint( "relay://" + CDRNEndpoint::MakeHostAndPort( m_relayHost, m_relayPort ) + "/" + m_realm + "/" +
                         CORE::UInt32ToString( peerId ) + "?via=" + m_via );
}

/*-------------------------------------------------------------------------*/

CDRNRelayClient::CDRNRelayClient( CDRNNode& node )
    : m_node( &node )
    , m_bindings()
    , m_channels()
    , m_onlyFailures( false )
    , m_bindingsNumber( 1 )
    , m_nextOverLinkNumber( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayClient::~CDRNRelayClient()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

CDRNRelayClient*
CDRNRelayClient::GetClientOf( const CDRNNode& node )
{GUCEF_TRACE;

    return node.m_relayClient;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::Shutdown( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_channels.size(); ++i )
    {
        m_channels[ i ]->m_paths.clear();
        m_channels[ i ]->m_pathInUse = 0;
        m_channels[ i ]->m_isLinkOperational = false;
        m_channels[ i ]->m_client = GUCEF_NULL;
        m_channels[ i ]->m_connected = false;
    }
    m_channels.clear();
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        CDRNRelayBinding* binding = m_bindings[ i ];
        if ( !binding->m_connector.IsNULL() )
            binding->m_connector->Cancel();
        GUCEF_DELETE binding;
    }
    m_bindings.clear();
}

/*-------------------------------------------------------------------------*/

CDRNRelayBinding*
CDRNRelayClient::FindBinding( const CORE::CString& host, UInt16 port, const CORE::CString& via, const CORE::CString& realm ) const
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        CDRNRelayBinding* binding = m_bindings[ i ];
        if ( binding->m_relayPort == port && binding->m_relayHost == host && binding->m_via == via && binding->m_realm == realm &&
             CDRNRelayBinding::BINDINGSTATE_FAILED != binding->m_state )
            return binding;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNRelayBinding*
CDRNRelayClient::FindBindingByLink( const CDRNPeerLink* link ) const
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        CDRNRelayBinding* binding = m_bindings[ i ];
        if ( !binding->m_link.IsNULL() && binding->m_link.GetPointerAlways() == link )
            return binding;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNRelayBinding*
CDRNRelayClient::FindBindingByKey( const CORE::CString& relayKey, const CORE::CString& realm ) const
{GUCEF_TRACE;

    if ( relayKey.IsNULLOrEmpty() )
        return GUCEF_NULL;
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        CDRNRelayBinding* binding = m_bindings[ i ];
        if ( CDRNRelayBinding::BINDINGSTATE_BOUND == binding->m_state && !binding->m_isOverLink && binding->m_provenKey.Equals( relayKey, false ) && binding->m_realm == realm )
            return binding;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNRelayBinding*
CDRNRelayClient::AddBinding( const CORE::CString& host, UInt16 port, const CORE::CString& via, const CORE::CString& realm, UInt32 requestedPeerId,
                             const CORE::CString& token, bool advertise, const CORE::CString& relayPolicy, const CORE::CString& relayKey )
{GUCEF_TRACE;

    CDRNRelayBinding* binding = GUCEF_NEW CDRNRelayBinding();
    binding->m_relayHost = host;
    binding->m_relayPort = port;
    binding->m_via = via;
    binding->m_realm = realm;
    binding->m_token = token;
    binding->m_requestedPeerId = requestedPeerId;
    binding->m_relayPolicy = relayPolicy;
    binding->m_relayKey = relayKey;
    binding->m_advertise = advertise;
    m_bindings.push_back( binding );
    StartBinding( *binding );
    return binding;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::StartBinding( CDRNRelayBinding& binding )
{GUCEF_TRACE;

    binding.m_state = CDRNRelayBinding::BINDINGSTATE_CONNECTING;
    binding.m_stateSince = CDRNClock::NowInMicroseconds();

    // the link to the relay runs under the relay's policy when it is known, the links over it under the game's
    CDRNEndpoint relay( binding.m_via, CDRNEndpoint::MakeHostAndPort( binding.m_relayHost, binding.m_relayPort ) );
    if ( !binding.m_relayKey.IsNULLOrEmpty() )
        relay.GetParams().Set( "key", CORE::CVariant( binding.m_relayKey ) );
    UInt8 policyHash[ DRN_HANDSHAKE_HASH_SIZE ];
    bool havePolicy = !binding.m_relayPolicy.IsNULLOrEmpty() && CDRNCrypto::FromHex( binding.m_relayPolicy, policyHash, DRN_HANDSHAKE_HASH_SIZE );
    if ( !binding.m_relayPolicy.IsNULLOrEmpty() && !havePolicy )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayClient: The relay policy of " << relay.ToString() << " is not a policy hash, the node's own is used" );
    binding.m_connector = m_node->ConnectToService( CDRNEndpointList( relay ), havePolicy ? policyHash : GUCEF_NULL );
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNRelayClient: Binding at " << relay.ToString() << " in realm \"" << binding.m_realm << "\"" );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::TrustBinding( CDRNRelayBinding& binding, const CORE::CString& token, const CORE::CString& relayPolicy, const CORE::CString& relayKey )
{GUCEF_TRACE;

    bool isBound = CDRNRelayBinding::BINDINGSTATE_BOUND == binding.m_state;
    bool isOtherKey = !relayKey.IsNULLOrEmpty() && !relayKey.Equals( binding.m_relayKey, false );
    if ( isOtherKey && isBound && binding.m_provenKey.Equals( relayKey, false ) )
        isOtherKey = false;     // it proved the key without being asked for it
    bool isOtherPolicy = !relayPolicy.IsNULLOrEmpty() && !relayPolicy.Equals( binding.m_relayPolicy, false );
    if ( !isOtherKey && ( isBound || ( !isOtherPolicy && token == binding.m_token ) ) )
        return;

    binding.m_token = token;
    if ( !relayPolicy.IsNULLOrEmpty() )
        binding.m_relayPolicy = relayPolicy;
    if ( !relayKey.IsNULLOrEmpty() )
        binding.m_relayKey = relayKey;
    // without the token it is refused, so it need not wait for that
    if ( isOtherKey || isOtherPolicy || CDRNRelayBinding::BINDINGSTATE_BINDING == binding.m_state )
        FailBinding( binding, "it is made again as the application says" );
    if ( CDRNRelayBinding::BINDINGSTATE_WAITING == binding.m_state )
        StartBinding( binding );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::Bind( const CDRNEndpoint& relayService, const CORE::CString& realm, UInt32 requestedPeerId, const CORE::CString& token )
{GUCEF_TRACE;

    if ( 0 == relayService.GetPort() || realm.IsNULLOrEmpty() || relayService.GetChannelType() == CDRNEndpoint::ChannelTypeRelay )
        return false;
    if ( realm.ByteSize() > CDRNRelayBinding::MaxRealmNameSize )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayClient: The name of a realm has " << CDRNRelayBinding::MaxRealmNameSize << " bytes at most" );
        return false;
    }
    CORE::CString relayPolicy = relayService.GetParams().GetValueAlways( "policy" ).AsString( CORE::CString::Empty, true );
    CORE::CString relayKey = relayService.GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
    CDRNRelayBinding* binding = FindBinding( relayService.GetHost(), relayService.GetPort(), relayService.GetChannelType(), realm );
    if ( GUCEF_NULL != binding && binding->m_advertise )
    {
        if ( CDRNRelayBinding::BINDINGSTATE_BOUND != binding->m_state )
        {
            // asked for again: with what is given this time, and at once when it waits for its next try
            binding->m_requestedPeerId = requestedPeerId;
            binding->m_token = token;
            binding->m_relayPolicy = relayPolicy;
            binding->m_relayKey = relayKey;
            binding->m_isLossReported = false;
            if ( CDRNRelayBinding::BINDINGSTATE_WAITING == binding->m_state )
                StartBinding( *binding );
        }
        return true;
    }

    UInt32 relayCount = 0;
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
        if ( m_bindings[ i ]->m_advertise && m_bindings[ i ]->m_realm == realm )
            ++relayCount;
    if ( relayCount >= m_node->GetSettings().m_relayRoute.m_maxRelays )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayClient: Not binding at " << relayService.ToString() << ", the node binds at " << relayCount << " relays in realm \"" <<
            realm << "\" already" );
        return false;
    }
    if ( GUCEF_NULL != binding )
    {
        binding->m_requestedPeerId = requestedPeerId;
        TrustBinding( *binding, token, relayPolicy, relayKey );
        binding->m_advertise = true;
        return true;
    }
    return GUCEF_NULL != AddBinding( relayService.GetHost(), relayService.GetPort(), relayService.GetChannelType(), realm, requestedPeerId, token, true, relayPolicy, relayKey );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsBound( const CDRNEndpoint& relayService, const CORE::CString& realm ) const
{GUCEF_TRACE;

    CDRNRelayBinding* binding = FindBinding( relayService.GetHost(), relayService.GetPort(), relayService.GetChannelType(), realm );
    return GUCEF_NULL != binding && CDRNRelayBinding::BINDINGSTATE_BOUND == binding->m_state;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::GetBoundEndpoints( CDRNEndpointList& endpoints ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        const CDRNRelayBinding* binding = m_bindings[ i ];
        if ( binding->m_advertise && CDRNRelayBinding::BINDINGSTATE_BOUND == binding->m_state )
            endpoints.Add( binding->GetEndpoint() );
    }
}

/*-------------------------------------------------------------------------*/

CIDRNChannelPtr
CDRNRelayClient::CreateChannel( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    if ( remote.GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
        return CIDRNChannelPtr();
    CDRNRelayChannel* channel = GUCEF_NEW CDRNRelayChannel( *this );

    // the link on the channel takes the size of its packets before the channel connects
    bool isOverLink = IsOverLinkForm( remote );
    channel->m_capabilities.m_maxPacketSize = ( isOverLink ? RelayedLinkPayload : DatagramLinkPayload ) - ForwardHeaderRoom;
    return CIDRNChannelPtr( channel );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::AttachChannel( CDRNRelayBinding& binding, CDRNRelayChannel& channel, UInt32 remotePeerId )
{GUCEF_TRACE;

    channel.AddPrimaryPath( binding, remotePeerId );
    m_channels.push_back( &channel );
    if ( CDRNRelayBinding::BINDINGSTATE_BOUND == binding.m_state )
    {
        // The other end connects as well and its handshake is under way: with the higher id it goes on with that and answers no
        // other one, so its packets stay with the link that was accepted. This channel gets them when that one ends
        CDRNRelayChannel* owner = remotePeerId > binding.m_boundPeerId ? GetOwner( binding, remotePeerId ) : GUCEF_NULL;
        const CDRNRelayChannel::CPath* path = GUCEF_NULL != owner ? owner->FindPathOf( binding ) : GUCEF_NULL;
        CDRNPeerLinkPtr accepted = GUCEF_NULL != path && path->isPrimary && path->isAccepted && path->isOpenedByOther ? FindLinkOf( *owner ) : CDRNPeerLinkPtr();
        if ( !accepted.IsNULL() && !accepted->IsOperational() && !accepted->IsClosed() )
            AddClaim( binding, channel );
        else
            SetOwner( binding, remotePeerId, &channel );
        channel.OnBindingReady( binding.m_maxPacketSize );
    }
    else
    {
        binding.m_waiting.push_back( &channel );
    }
}

/*-------------------------------------------------------------------------*/

CDRNRelayChannel*
CDRNRelayClient::GetOwner( const CDRNRelayBinding& binding, UInt32 peerId )
{GUCEF_TRACE;

    return peerId < binding.m_channelsByPeerId.size() ? binding.m_channelsByPeerId[ peerId ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::SetOwner( CDRNRelayBinding& binding, UInt32 peerId, CDRNRelayChannel* channel )
{GUCEF_TRACE;

    if ( peerId >= binding.m_channelsByPeerId.size() )
        binding.m_channelsByPeerId.resize( peerId + 1, GUCEF_NULL );
    binding.m_channelsByPeerId[ peerId ] = channel;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::RemoveFrom( TChannelVector& channels, const CDRNRelayChannel* channel )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<channels.size(); ++i )
    {
        if ( channels[ i ] == channel )
        {
            channels.erase( channels.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::AddClaim( CDRNRelayBinding& binding, CDRNRelayChannel& channel )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<binding.m_claims.size(); ++i )
        if ( binding.m_claims[ i ] == &channel )
            return;
    binding.m_claims.push_back( &channel );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::MayUse( const CDRNRelayBinding& binding ) const
{GUCEF_TRACE;

    // the others were made to reach a member at a relay it named
    return binding.m_advertise || binding.m_isOverLink || !m_node->HasRelayOnlySession();
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::ReleasePath( CDRNRelayChannel& channel, CDRNRelayChannel::CPath& path )
{GUCEF_TRACE;

    CDRNRelayBinding& binding = *path.binding;
    if ( GetOwner( binding, path.remotePeerId ) == &channel )
        binding.m_channelsByPeerId[ path.remotePeerId ] = GUCEF_NULL;
    if ( path.isAccepted )
    {
        --binding.m_acceptedCount;
        path.isAccepted = false;
    }
    RemoveFrom( binding.m_claims, &channel );
    RemoveFrom( binding.m_waiting, &channel );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::EndChannel( CDRNRelayChannel& channel )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<channel.m_paths.size(); ++i )
        ReleasePath( channel, channel.m_paths[ i ] );
    channel.m_paths.clear();
    channel.OnBindingGone();
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::Detach( CDRNRelayChannel& channel )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<channel.m_paths.size(); ++i )
        ReleasePath( channel, channel.m_paths[ i ] );
    channel.m_paths.clear();
    channel.m_pathInUse = 0;
    channel.m_isLinkOperational = false;
    RemoveFrom( m_channels, &channel );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsUsed( const CDRNRelayBinding& binding ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_channels.size(); ++i )
        if ( GUCEF_NULL != m_channels[ i ]->FindPathOf( binding ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayClient::GetPingUs( const CDRNRelayBinding& binding, UInt32& samples )
{GUCEF_TRACE;

    samples = 0;
    if ( CDRNRelayBinding::BINDINGSTATE_BOUND != binding.m_state || binding.m_link.IsNULL() )
        return 0;
    CDRNLatencyInfo info;
    binding.m_link->GetLatencyInfo( info );
    samples = info.sampleCount;
    // 0 stands for not measured
    return 0 != samples && 0 == info.smoothedRtt ? 1 : info.smoothedRtt;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNRelayClient::GetSilenceTime( void ) const
{GUCEF_TRACE;

    const CDRNNodeSettings& settings = m_node->GetSettings();
    UInt64 echoes = (UInt64) settings.m_echoIntervalMs * 4000;
    UInt64 silence = (UInt64) settings.m_relayRoute.m_relaySilenceMs * 1000;
    return silence > echoes ? silence : echoes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsAnswering( const CDRNRelayBinding& binding, UInt64 now ) const
{GUCEF_TRACE;

    if ( binding.m_link.IsNULL() || !binding.m_link->IsOperational() )
        return false;
    UInt64 lastReceived = binding.m_link->GetLastReceiveTime();
    return now <= lastReceived || now - lastReceived <= GetSilenceTime();
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNRelayClient::FindLinkOf( const CDRNRelayChannel& channel ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_node->m_links.size(); ++i )
        if ( m_node->m_links[ i ]->GetChannel().GetPointerAlways() == &channel )
            return m_node->m_links[ i ];
    return CDRNPeerLinkPtr();
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::Forward( CDRNRelayBinding& binding, UInt32 toPeerId, const void* data, UInt32 size )
{GUCEF_TRACE;
    if ( CDRNRelayBinding::BINDINGSTATE_BOUND != binding.m_state || binding.m_link.IsNULL() )
        return false;
    // over a stream that does not keep up the packets would pile up here, their link counts them as sent
    if ( binding.m_link->GetSendBacklogBytes() > CDRNRelayService::MaxForwardBacklogBytes )
        return false;
    UInt32 address = binding.m_isOverLink ? toPeerId | CDRNRelayService::ToRelayFlag : toPeerId;
    UInt32 headerSize = CDRNWireWriter::EncodeVarUInt64( address, binding.m_header );
    return binding.m_link->SendGather( DRN_LANE_UNRELIABLE, DRN_MSGCLASS_RELAY, DRN_RELAY_FORWARD, binding.m_header, headerSize, data, size );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::SendBind( CDRNRelayBinding& binding )
{GUCEF_TRACE;

    CORE::CDynamicBuffer request;
    CDRNWireWriter writer( request );
    writer.WriteString( binding.m_realm );
    writer.WriteVarUInt32( binding.m_requestedPeerId );
    writer.WriteString( binding.m_token );
    binding.m_link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_RELAY, DRN_RELAY_BIND, request.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::FailBinding( CDRNRelayBinding& binding, const CORE::CString& reason )
{GUCEF_TRACE;

    if ( CDRNRelayBinding::BINDINGSTATE_FAILED == binding.m_state || CDRNRelayBinding::BINDINGSTATE_WAITING == binding.m_state )
        return;
    UInt64 now = CDRNClock::NowInMicroseconds();
    bool wasStable = CDRNRelayBinding::BINDINGSTATE_BOUND == binding.m_state && now - binding.m_stateSince >= StableBindingTime;
    if ( wasStable || 0 == binding.m_retryDelayMs )
        binding.m_retryDelayMs = FirstRetryDelayMs;
    else
        binding.m_retryDelayMs = binding.m_retryDelayMs < MaxRetryDelayMs / 2 ? 2 * binding.m_retryDelayMs : MaxRetryDelayMs;
    binding.m_state = binding.m_isOverLink ? CDRNRelayBinding::BINDINGSTATE_FAILED : CDRNRelayBinding::BINDINGSTATE_WAITING;
    binding.m_stateSince = now;
    binding.m_retryTime = now + (UInt64) binding.m_retryDelayMs * 1000;
    binding.m_failure = reason;
    ++m_bindingsNumber;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayClient: The binding at " << binding.m_relayHost << ":" << binding.m_relayPort << " in realm \"" << binding.m_realm << "\" failed: " << reason );

    // the channels with another relay go on over that
    CDRNEndpoint endpoint = binding.GetEndpoint();
    binding.m_boundPeerId = 0;
    binding.m_waiting.clear();
    binding.m_claims.clear();
    binding.m_channelsByPeerId.clear();
    binding.m_acceptedCount = 0;
    binding.m_acceptLimitReported = false;
    for ( UInt32 i=0; i<m_channels.size(); ++i )
        if ( !m_channels[ i ]->OnBindingLost( binding ) )
            EndChannel( *m_channels[ i ] );

    if ( !binding.m_connector.IsNULL() )
    {
        binding.m_connector->Cancel();
        binding.m_connector.Unlink();
    }
    if ( !binding.m_link.IsNULL() )
    {
        if ( binding.m_isOverLink )
        {
            // the link is that of a session and stays
            if ( binding.m_link->IsOperational() )
                binding.m_link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_RELAY, DRN_RELAY_UNBIND, GUCEF_NULL, 0 );
        }
        else
        if ( !binding.m_link->IsClosed() )
            binding.m_link->Close( DRN_LINKREASON_CLOSED_BY_APP, "the relay binding ended" );
        binding.m_link.Unlink();
    }
    if ( binding.m_advertise && !binding.m_isLossReported )
    {
        binding.m_isLossReported = true;
        m_node->OnRelayBindingChanged( endpoint, false, reason );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::OnBindReply( CDRNRelayBinding& binding, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 result = 0;
    UInt32 peerId = 0;
    CORE::CString realm;
    bool isReply = reader.ReadVarUInt32( result ) && reader.ReadVarUInt32( peerId ) && reader.ReadString( realm );
    if ( binding.m_isOverLink )
    {
        // Over the link of a session the other end can ask for a binding here. A request starts with the size of the name
        // of the realm, so it does not read as an answer that names this realm and ends there; a node without a relay
        // service answers without a realm
        bool isRefusal = DRN_RELAY_BIND_NO_SERVICE == result && 0 == peerId && realm.IsNULLOrEmpty();
        if ( CDRNRelayBinding::BINDINGSTATE_BINDING != binding.m_state || !isReply || 0 != reader.GetRemaining() || ( realm != binding.m_realm && !isRefusal ) )
            return false;
    }
    if ( CDRNRelayBinding::BINDINGSTATE_BINDING != binding.m_state || !isReply )
        return true;
    if ( DRN_RELAY_BIND_OK != result || 0 == peerId || peerId > MaxRelayPeerId )
    {
        FailBinding( binding, DRN_RELAY_BIND_ID_TAKEN == result ? "the peer id is taken" :
                              DRN_RELAY_BIND_NO_SERVICE == result ? "the node does not relay" :
                              DRN_RELAY_BIND_FULL == result ? "the relay has no room for another realm" : "the relay refused" );
        return true;
    }

    binding.m_boundPeerId = peerId;
    binding.m_state = CDRNRelayBinding::BINDINGSTATE_BOUND;
    binding.m_stateSince = CDRNClock::NowInMicroseconds();
    binding.m_isLossReported = false;
    ++m_bindingsNumber;
    // only the end that made a link knows a key of the other one
    const UInt8* provenKey = binding.m_link->IsInitiator() ? binding.m_link->GetPeerStaticKey() : GUCEF_NULL;
    binding.m_provenKey = GUCEF_NULL != provenKey ? CORE::ConvertBytesToLowerHexString( provenKey, DRN_HANDSHAKE_KEY_SIZE ) : CORE::CString::Empty;
    // relayed packets reach members on datagram channels through the relay too, unfragmented (lane 3): never more
    // than a link of the default datagram carries, also when this binding's own link is a stream channel
    UInt32 linkBudget = binding.m_link->GetMaxUnfragmentedPayload();
    UInt32 mostPayload = binding.m_isOverLink ? RelayedLinkPayload : DatagramLinkPayload;
    if ( linkBudget > mostPayload )
        linkBudget = mostPayload;
    binding.m_maxPacketSize = linkBudget > ForwardHeaderRoom ? linkBudget - ForwardHeaderRoom : 0;
    if ( binding.m_maxPacketSize > DRN_DEFAULT_DATAGRAM_SIZE )
        binding.m_maxPacketSize = DRN_DEFAULT_DATAGRAM_SIZE;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNRelayClient: Bound as " << binding.GetEndpoint().ToString() );

    TChannelVector waiting;
    waiting.swap( binding.m_waiting );
    for ( UInt32 i=0; i<waiting.size(); ++i )
    {
        CDRNRelayChannel* channel = waiting[ i ];
        CDRNRelayChannel::CPath* path = channel->FindPathOf( binding );
        if ( GUCEF_NULL == path )
            continue;
        SetOwner( binding, path->remotePeerId, channel );
        channel->OnBindingReady( binding.m_maxPacketSize );
    }
    if ( binding.m_advertise )
        m_node->OnRelayBindingChanged( binding.GetEndpoint(), true, CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::OnForward( CDRNRelayBinding& binding, CDRNWireReader& reader )
{GUCEF_TRACE;
    UInt32 fromPeerId = 0;
    bool isRead = reader.ReadVarUInt32( fromPeerId );
    if ( binding.m_isOverLink && isRead && 0 != ( fromPeerId & CDRNRelayService::ToRelayFlag ) )
        return false;
    if ( CDRNRelayBinding::BINDINGSTATE_BOUND != binding.m_state || !isRead || 0 == fromPeerId || fromPeerId > MaxRelayPeerId )
        return true;
    const UInt8* packet = reader.GetCurrentPtr();
    UInt32 packetSize = reader.GetRemaining();

    CDRNPeerLinkPtr yielding;
    CDRNRelayChannel* channel = GetOwner( binding, fromPeerId );
    if ( GUCEF_NULL != channel )
    {
        // a peer that opens a handshake where it is known as the other end of a link over another relay makes a new one
        CDRNRelayChannel::CPath* path = channel->FindPathOf( binding );
        if ( GUCEF_NULL != path && !path->isPrimary && OpensHandshake( packet, packetSize ) )
            channel = GUCEF_NULL;
        else
        if ( GUCEF_NULL != path && !path->isAccepted && OpensHandshake( packet, packetSize ) )
        {
            // Both ends connect to each other at once, and neither would answer the other. The one with the higher id goes on
            // and does not count these packets as of its link, the other one takes that link and ends its own
            CDRNPeerLinkPtr link = FindLinkOf( *channel );
            if ( !link.IsNULL() && !link->IsOperational() )
            {
                if ( fromPeerId < binding.m_boundPeerId )
                    return true;
                yielding = link;
                channel = GUCEF_NULL;
            }
        }
    }
    else
    if ( !binding.m_claims.empty() && !OpensHandshake( packet, packetSize ) )
    {
        TChannelVector claims;
        for ( UInt32 i=0; i<binding.m_claims.size(); ++i )
        {
            CDRNRelayChannel::CPath* path = binding.m_claims[ i ]->FindPathOf( binding );
            if ( GUCEF_NULL != path && path->remotePeerId == fromPeerId )
                claims.push_back( binding.m_claims[ i ] );
        }
        if ( !claims.empty() )
        {
            OfferToClaims( binding, fromPeerId, claims, packet, packetSize );
            return true;
        }
    }
    if ( GUCEF_NULL == channel )
    {
        if ( !MayUse( binding ) )
            return true;    // to whom it is answered there it would be known whose address the relay sees
        if ( binding.m_acceptedCount >= CDRNRelayBinding::MaxAcceptedChannels )
        {
            if ( !binding.m_acceptLimitReported )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayClient: " << binding.m_acceptedCount << " channels are accepted through the relay at " <<
                    binding.m_relayHost << ":" << binding.m_relayPort << ", more are not taken" );
            binding.m_acceptLimitReported = true;
            return true;
        }

        // a peer that reaches us through the relay: a new connection, accepted like one from a listener
        CDRNRelayChannel* accepted = GUCEF_NEW CDRNRelayChannel( *this );
        CIDRNChannelPtr acceptedPtr( accepted );
        accepted->m_remote = binding.GetEndpointOf( fromPeerId );
        accepted->m_realm = binding.m_realm;
        CDRNRelayChannel::CPath& acceptedPath = accepted->AddPrimaryPath( binding, fromPeerId );
        acceptedPath.isAccepted = true;
        acceptedPath.isOpenedByOther = OpensHandshake( packet, packetSize );
        ++binding.m_acceptedCount;
        accepted->m_connected = true;
        accepted->m_capabilities.m_maxPacketSize = binding.m_maxPacketSize;
        accepted->SetPulseGenerator( m_node->GetWorkPulseGenerator() );
        accepted->SetDrivingPulseGenerator( m_node->GetPulseGenerator() );
        m_channels.push_back( accepted );
        SetOwner( binding, fromPeerId, accepted );
        m_node->OnChannelAccepted( acceptedPtr );
        accepted->OnPacket( packet, packetSize );
        // last, as who hears of it can do anything
        if ( !yielding.IsNULL() && !yielding->IsClosed() )
        {
            // without its channel it says nothing to the other end, which would take that as about the link it goes on with
            yielding->GetChannel()->Close();
            yielding->Close( DRN_LINKREASON_CLOSED_BY_APP, "the other end connects as well" );
        }
        return true;
    }
    CDRNRelayChannel::CPath* path = channel->FindPathOf( binding );
    if ( GUCEF_NULL != path )
        path->lastArrival = CDRNClock::NowInMicroseconds();
    channel->OnPacket( packet, packetSize );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::OfferToClaims( CDRNRelayBinding& binding, UInt32 fromPeerId, const TChannelVector& claims, const UInt8* packet, UInt32 packetSize )
{GUCEF_TRACE;

    // the one whose link takes the packet is the one it is from, and gets the others without asking
    for ( UInt32 i=0; i<claims.size(); ++i )
    {
        // a channel can end, and take others along, while the one before it handles the packet
        bool isStillThere = false;
        for ( UInt32 n=0; n<binding.m_claims.size() && !isStillThere; ++n )
            isStillThere = binding.m_claims[ n ] == claims[ i ];
        if ( !isStillThere )
            continue;
        CDRNPeerLinkPtr link = FindLinkOf( *claims[ i ] );
        UInt64 before = link.IsNULL() ? 0 : link->GetStats().m_packetsReceived;
        claims[ i ]->OnPacket( packet, packetSize );
        if ( link.IsNULL() || link->GetStats().m_packetsReceived == before )
            continue;
        for ( UInt32 n=0; n<binding.m_claims.size(); ++n )
        {
            if ( binding.m_claims[ n ] == claims[ i ] && GUCEF_NULL == GetOwner( binding, fromPeerId ) )
            {
                CDRNRelayChannel::CPath* path = claims[ i ]->FindPathOf( binding );
                if ( GUCEF_NULL != path && path->remotePeerId == fromPeerId )
                {
                    path->lastArrival = CDRNClock::NowInMicroseconds();
                    SetOwner( binding, fromPeerId, claims[ i ] );
                }
                break;
            }
        }
        return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::BindOverLink( const CDRNPeerLinkPtr& link, const CORE::CString& realm )
{GUCEF_TRACE;

    if ( link.IsNULL() || !link->IsOperational() || GUCEF_NULL == link->GetSession() || realm.IsNULLOrEmpty() ||
         realm.ByteSize() > CDRNRelayBinding::MaxRealmNameSize || link->GetRemoteProtocolMinor() < DRN_PROTOCOL_MINOR_LEADER_ELECTION )
        return false;
    CDRNRelayBinding* binding = FindBindingByLink( link.GetPointerAlways() );
    if ( GUCEF_NULL != binding )
        return binding->m_isOverLink && binding->m_realm == realm;

    binding = GUCEF_NEW CDRNRelayBinding();
    binding->m_isOverLink = true;
    binding->m_relayHost = OverLinkHostPrefix + CORE::UInt32ToString( m_nextOverLinkNumber++ );
    binding->m_relayPort = 1;
    binding->m_via = OverLinkVia;
    binding->m_realm = realm;
    binding->m_requestedPeerId = link->GetSession()->GetLocalPeerId();
    binding->m_link = link;
    binding->m_state = CDRNRelayBinding::BINDINGSTATE_BINDING;
    binding->m_stateSince = CDRNClock::NowInMicroseconds();
    m_bindings.push_back( binding );
    SendBind( *binding );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsBoundOverLink( const CDRNPeerLink& link, const CORE::CString& realm ) const
{GUCEF_TRACE;

    const CDRNRelayBinding* binding = FindBindingByLink( &link );
    return GUCEF_NULL != binding && binding->m_isOverLink && binding->m_realm == realm && CDRNRelayBinding::BINDINGSTATE_BOUND == binding->m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsUsedOverLink( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    const CDRNRelayBinding* binding = FindBindingByLink( &link );
    return GUCEF_NULL != binding && binding->m_isOverLink && IsUsed( *binding );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsOverLinkForm( const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    if ( endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
        return false;
    return 0 == endpoint.GetHost().Lowercase().HasSubstr( OverLinkHostPrefix, true ) ||
           endpoint.GetParams().GetValueAlways( "via" ).AsString( CORE::CString::Empty, true ).Equals( OverLinkVia, false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::IsEndpointOverLink( const CDRNEndpoint& endpoint ) const
{GUCEF_TRACE;

    if ( !IsOverLinkForm( endpoint ) )
        return false;
    CORE::CString realm;
    UInt32 peerId = 0;
    if ( !ParseRelayPath( endpoint.GetPath(), realm, peerId ) )
        return false;
    const CDRNRelayBinding* binding = FindBinding( endpoint.GetHost(), endpoint.GetPort(), OverLinkVia, realm );
    return GUCEF_NULL != binding && binding->m_isOverLink;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::UnbindOverLink( const CDRNPeerLink& link )
{GUCEF_TRACE;

    CDRNRelayBinding* binding = FindBindingByLink( &link );
    if ( GUCEF_NULL != binding && binding->m_isOverLink )
        FailBinding( *binding, "it is not needed any more" );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::GetEndpointOverLink( const CDRNPeerLink& link, UInt32 remotePeerId, CDRNEndpoint& endpoint ) const
{GUCEF_TRACE;

    const CDRNRelayBinding* binding = FindBindingByLink( &link );
    if ( GUCEF_NULL == binding || !binding->m_isOverLink || 0 == remotePeerId || remotePeerId > MaxRelayPeerId )
        return false;
    endpoint = binding->GetEndpointOf( remotePeerId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::SortByPing( CDRNEndpointList& endpoints ) const
{GUCEF_TRACE;

    CDRNEndpointList sorted;
    GUCEF::vector< UInt32 > places;
    GUCEF::vector< UInt32 > pings;
    for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
    {
        const CDRNEndpoint& endpoint = endpoints.Get( i );
        if ( endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
        {
            sorted.Add( endpoint );
            continue;
        }
        CORE::CString realm;
        UInt32 peerId = 0;
        const CDRNRelayBinding* binding = GUCEF_NULL;
        if ( ParseRelayPath( endpoint.GetPath(), realm, peerId ) )
        {
            binding = FindBinding( endpoint.GetHost(), endpoint.GetPort(),
                                   endpoint.GetParams().GetValueAlways( "via", CORE::CVariant( CDRNEndpoint::ChannelTypeUdp ) ).AsString( CDRNEndpoint::ChannelTypeUdp, true ), realm );
            if ( GUCEF_NULL == binding )
                binding = FindBindingByKey( endpoint.GetParams().GetValueAlways( "relayKey" ).AsString( CORE::CString::Empty, true ), realm );
        }
        UInt32 samples = 0;
        UInt32 pingUs = GUCEF_NULL != binding ? GetPingUs( *binding, samples ) : 0;
        if ( 0 == pingUs )
            pingUs = GUCEF_UINT32MAX;

        // behind those with the same ping
        UInt32 at = (UInt32) pings.size();
        while ( at > 0 && pings[ at-1 ] > pingUs )
            --at;
        pings.insert( pings.begin() + at, pingUs );
        places.insert( places.begin() + at, i );
    }
    for ( UInt32 i=0; i<places.size(); ++i )
        sorted.Add( endpoints.Get( places[ i ] ) );
    endpoints = sorted;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::GetRouteOf( const CDRNPeerLink& link, CDRNEndpoint& relay, UInt32& cumulativePingUs ) const
{GUCEF_TRACE;

    cumulativePingUs = 0;
    CIDRNChannelPtr channel = link.GetChannel();
    for ( UInt32 i=0; i<m_channels.size(); ++i )
    {
        if ( m_channels[ i ] != channel.GetPointerAlways() )
            continue;
        const CDRNRelayChannel::CPath* path = static_cast< const CDRNRelayChannel* >( m_channels[ i ] )->FindPath( m_channels[ i ]->m_pathInUse );
        if ( GUCEF_NULL == path )
            return false;
        relay = path->binding->GetEndpoint();
        cumulativePingUs = m_channels[ i ]->GetCumulativePingUs();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::SetOnlyFailures( bool onlyFailures )
{GUCEF_TRACE;

    m_onlyFailures = onlyFailures;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayClient::OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;
    if ( DRN_MSGCLASS_RELAY != message.m_msgClass )
        return false;
    CDRNRelayBinding* binding = FindBindingByLink( link );
    if ( GUCEF_NULL == binding )
        return false;
    CDRNWireReader reader( message.m_payload );
    if ( DRN_RELAY_FORWARD == message.m_opcode )
        return OnForward( *binding, reader );
    if ( DRN_RELAY_BIND == message.m_opcode )
        return OnBindReply( *binding, reader );
    // over the link of a session the rest is for the relay service of this node
    return !binding->m_isOverLink;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::OnLinkClosed( CDRNPeerLink* link )
{GUCEF_TRACE;

    CDRNRelayBinding* binding = FindBindingByLink( link );
    if ( GUCEF_NULL != binding )
        FailBinding( *binding, "the link to the relay closed" );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayClient::Tick( UInt64 nodeNow )
{GUCEF_TRACE;
    UInt64 replyTime = (UInt64) m_node->GetSettings().m_handshakeTimeoutMs * 1000;
    for ( UInt32 i=0; i<m_bindings.size(); ++i )
    {
        CDRNRelayBinding& binding = *m_bindings[ i ];
        if ( CDRNRelayBinding::BINDINGSTATE_CONNECTING == binding.m_state && !binding.m_connector.IsNULL() && binding.m_connector->IsDone() )
        {
            CDRNConnectorPtr connector = binding.m_connector;
            binding.m_connector.Unlink();
            if ( !connector->HasSucceeded() )
            {
                FailBinding( binding, "the relay could not be reached" );
                continue;
            }
            binding.m_link = connector->GetLink();
            binding.m_state = CDRNRelayBinding::BINDINGSTATE_BINDING;
            binding.m_stateSince = nodeNow;
            SendBind( binding );
        }
        else
        if ( CDRNRelayBinding::BINDINGSTATE_BINDING == binding.m_state && nodeNow > binding.m_stateSince && nodeNow - binding.m_stateSince > replyTime )
        {
            FailBinding( binding, "the relay did not answer" );
        }
    }

    // what failed is made again while somebody wants it, else it goes
    for ( UInt32 i=0; i<m_bindings.size(); )
    {
        CDRNRelayBinding* binding = m_bindings[ i ];
        bool isWaiting = CDRNRelayBinding::BINDINGSTATE_WAITING == binding->m_state;
        if ( ( isWaiting && !binding->m_advertise && !IsUsed( *binding ) ) || CDRNRelayBinding::BINDINGSTATE_FAILED == binding->m_state )
        {
            m_bindings.erase( m_bindings.begin() + i );
            GUCEF_DELETE binding;
            continue;
        }
        if ( isWaiting && nodeNow >= binding->m_retryTime )
            StartBinding( *binding );
        ++i;
    }

    for ( UInt32 i=0; i<m_channels.size(); ++i )
        m_channels[ i ]->Tick( nodeNow );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
