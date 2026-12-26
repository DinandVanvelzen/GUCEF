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

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#include "gucefDRN_CDRNRelayService.h"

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

/**
 *  The peer ids of a realm: those a node asks for (its session peer id, for instance a host binding as 1) are at most
 *  MaxFixedRelayPeerId, those the relay hands out to a node that asks for none are above it: a node binding without
 *  an id never takes the id another node of the session binds with later
 */
static const UInt32 MaxFixedRelayPeerId = 0x7FFF;
static const UInt32 FirstAutomaticRelayPeerId = MaxFixedRelayPeerId + 1;

/** Before the name of a realm of members, no other realm starts with it */
static const char MemberRealmPrefix[] = "drn.session:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNRelayService::ToRelayFlag;
const UInt32 CDRNRelayService::MaxForwardBacklogBytes;

/*-------------------------------------------------------------------------*/

CDRNRelayService::CBinding::CBinding( void )
    : realm( GUCEF_NULL )
    , peerId( 0 )
    , link( GUCEF_NULL )
    , linkPtr()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayService::CRealm::CRealm( void )
    : name()
    , bindings()
    , nextPeerId( FirstAutomaticRelayPeerId )
    , budget( 0 )
    , lastRefill( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNRelayService::GetMemberRealm( const CORE::CString& sessionName )
{GUCEF_TRACE;

    // of a fixed size, whatever the size of the name of the session
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( sessionName.C_String(), sessionName.Length(), digest );
    return MemberRealmPrefix + CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayService::IsMemberRealm( const CORE::CString& realmName )
{GUCEF_TRACE;

    return 0 == realmName.HasSubstr( MemberRealmPrefix, true );
}

/*-------------------------------------------------------------------------*/

CDRNRelayService::CDRNRelayService( CDRNNode& node )
    : m_node( &node )
    , m_realms()
    , m_bindingsByLinkId()
    , m_bindingsOfOwnLinks()
    , m_bindingCount( 0 )
    , m_newRealmBudget( 0 )
    , m_newRealmRefill( 0 )
    , m_forwardedBytes( 0 )
    , m_droppedBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayService::~CDRNRelayService()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_bindingsByLinkId.size(); ++i )
        GUCEF_DELETE m_bindingsByLinkId[ i ];
    m_bindingsByLinkId.clear();
    for ( UInt32 i=0; i<m_bindingsOfOwnLinks.size(); ++i )
        GUCEF_DELETE m_bindingsOfOwnLinks[ i ];
    m_bindingsOfOwnLinks.clear();
    TRealmMap::iterator i = m_realms.begin();
    while ( i != m_realms.end() )
    {
        GUCEF_DELETE (*i).second;
        ++i;
    }
    m_realms.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayService::GetBindingCount( void ) const
{GUCEF_TRACE;

    return m_bindingCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayService::GetRealmCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_realms.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNRelayService::GetForwardedBytes( void ) const
{GUCEF_TRACE;

    return m_forwardedBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNRelayService::GetDroppedBytes( void ) const
{GUCEF_TRACE;

    return m_droppedBytes;
}

/*-------------------------------------------------------------------------*/

CDRNRelayService::CBinding*
CDRNRelayService::GetBinding( const CDRNPeerLink* link ) const
{GUCEF_TRACE;
    if ( link->IsInitiator() )
    {
        // the other end gave the link its id: any number, and one that a link here can have too
        for ( UInt32 i=0; i<m_bindingsOfOwnLinks.size(); ++i )
            if ( m_bindingsOfOwnLinks[ i ]->link == link )
                return m_bindingsOfOwnLinks[ i ];
        return GUCEF_NULL;
    }
    UInt32 linkId = link->GetLinkId();
    if ( linkId >= m_bindingsByLinkId.size() )
        return GUCEF_NULL;
    CBinding* binding = m_bindingsByLinkId[ linkId ];
    return ( GUCEF_NULL != binding && binding->link == link ) ? binding : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::SendBindReply( CDRNPeerLink* link, UInt32 result, UInt32 peerId, const CORE::CString& realm )
{GUCEF_TRACE;

    CORE::CDynamicBuffer reply;
    CDRNWireWriter writer( reply );
    writer.WriteVarUInt32( result );
    writer.WriteVarUInt32( peerId );
    writer.WriteString( realm );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_RELAY, DRN_RELAY_BIND, reply.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayService::OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message )
{GUCEF_TRACE;
    if ( DRN_MSGCLASS_RELAY != message.m_msgClass )
        return false;
    CDRNWireReader reader( message.m_payload );
    switch ( message.m_opcode )
    {
        case DRN_RELAY_BIND:    OnBind( link, reader ); return true;
        case DRN_RELAY_FORWARD: OnForward( link, reader ); return true;
        case DRN_RELAY_UNBIND:  Unbind( link ); return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayService::MayBind( const CDRNPeerLink& link )
{GUCEF_TRACE;

    return !link.IsInitiator() || GUCEF_NULL != link.GetSession();
}

/*-------------------------------------------------------------------------*/

CDRNRelayService::CRealm*
CDRNRelayService::FindRealm( const CORE::CString& realmName ) const
{GUCEF_TRACE;

    TRealmMap::const_iterator i = m_realms.find( realmName );
    return i != m_realms.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::OnBind( CDRNPeerLink* link, CDRNWireReader& reader )
{GUCEF_TRACE;

    CORE::CString realmName;
    UInt32 requestedId = 0;
    CORE::CString token;
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, realmName, CDRNRelayBinding::MaxRealmNameSize ) || !reader.ReadVarUInt32( requestedId ) || !reader.ReadString( token ) )
        return;

    bool isMember = m_node->PassesOnFor( *link, realmName );
    if ( !isMember && !m_node->GetSettings().m_relayEnabled )
    {
        SendBindReply( link, DRN_RELAY_BIND_NO_SERVICE, 0, CORE::CString::Empty );
        return;
    }
    const CORE::CString& expectedToken = m_node->GetSettings().m_relayToken;
    bool tokenOk = isMember || expectedToken.IsNULLOrEmpty() ||
                   CDRNCrypto::ConstantTimeEqualsHashed( token.C_String(), token.ByteSize(), expectedToken.C_String(), expectedToken.ByteSize() );
    if ( !MayBind( *link ) || !tokenOk || requestedId > MaxFixedRelayPeerId || ( !isMember && ( IsMemberRealm( realmName ) || m_node->IsUnproven( *link ) ) ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayService: Refused a binding in realm \"" << realmName << "\"" );
        SendBindReply( link, DRN_RELAY_BIND_REFUSED, 0, realmName );
        return;
    }
    if ( GUCEF_NULL != link->GetSession() )
    {
        // the session proved who this is
        UInt32 sessionPeerId = link->GetSessionPeerId();
        if ( 0 == sessionPeerId || sessionPeerId > MaxFixedRelayPeerId || ( 0 != requestedId && requestedId != sessionPeerId ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayService: Refused member " << sessionPeerId << " a binding as " << requestedId << " in realm \"" << realmName << "\"" );
            SendBindReply( link, DRN_RELAY_BIND_REFUSED, 0, realmName );
            return;
        }
        requestedId = sessionPeerId;
    }

    // Nothing is made and nothing of the link's present binding ends before it is known that the binding succeeds. A link
    // binds once, binding again replaces it: what the present binding holds counts as free
    CBinding* present = GetBinding( link );
    CRealm* realm = FindRealm( realmName );
    if ( GUCEF_NULL == realm )
    {
        UInt32 realmLimit = m_node->GetSettings().m_securityPolicy.m_limits.m_maxRelayRealms;
        UInt32 realmCount = (UInt32) m_realms.size();
        if ( GUCEF_NULL != present && 1 == present->realm->bindings.size() )
            --realmCount;
        if ( 0 != realmLimit && realmCount >= realmLimit )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayService: Refused a binding in realm \"" << realmName << "\", there are " << realmCount << " realms already" );
            SendBindReply( link, DRN_RELAY_BIND_FULL, 0, realmName );
            return;
        }
    }

    UInt32 peerId = requestedId;
    if ( 0 == peerId )
    {
        // the next free id of the automatic range
        UInt32 candidate = GUCEF_NULL != realm ? realm->nextPeerId : FirstAutomaticRelayPeerId;
        for ( UInt32 n=FirstAutomaticRelayPeerId; n<=MaxRelayPeerId && 0 == peerId; ++n )
        {
            if ( GUCEF_NULL == realm || GUCEF_NULL == FindBinding( *realm, candidate ) )
                peerId = candidate;
            candidate = candidate >= MaxRelayPeerId ? FirstAutomaticRelayPeerId : candidate + 1;
        }
        if ( 0 == peerId )
        {
            SendBindReply( link, DRN_RELAY_BIND_REFUSED, 0, realmName );
            return;
        }
    }
    CBinding* existing = GUCEF_NULL != realm ? FindBinding( *realm, peerId ) : GUCEF_NULL;
    if ( GUCEF_NULL != existing && existing != present )
    {
        // A binding whose link is gone without a close, a peer whose process ended for instance, would hold the
        // id until its link times out: a new bind takes the id over once that link is stale. A member proved that the id is its own
        if ( !isMember && !IsBindingStale( *existing ) )
        {
            SendBindReply( link, DRN_RELAY_BIND_ID_TAKEN, 0, realmName );
            return;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRelayService: Peer id " << peerId << " in realm \"" << realmName << "\" is taken over by " <<
            link->GetRemoteEndpoint().ToString() << ", the link of its binding is gone" );
        CDRNPeerLinkPtr staleLink = existing->linkPtr;
        Unbind( existing->link );
        // the link of a member belongs to its session
        if ( !staleLink.IsNULL() && !staleLink->IsClosed() && GUCEF_NULL == staleLink->GetSession() )
            staleLink->Close( DRN_LINKREASON_LINK_TIMEOUT, "the binding was taken over" );
    }
    Unbind( link );

    // the realm went when that was its last binding
    realm = FindRealm( realmName );
    if ( GUCEF_NULL == realm )
    {
        realm = GUCEF_NEW CRealm();
        realm->name = realmName;
        realm->lastRefill = CDRNClock::NowInMicroseconds();
        realm->budget = TakeNewRealmBudget( realm->lastRefill );
        m_realms[ realmName ] = realm;
    }
    if ( peerId >= FirstAutomaticRelayPeerId )
        realm->nextPeerId = peerId >= MaxRelayPeerId ? FirstAutomaticRelayPeerId : peerId + 1;

    CBinding* binding = GUCEF_NEW CBinding();
    binding->realm = realm;
    binding->peerId = peerId;
    binding->link = link;
    binding->linkPtr = link->GetSharedPtr();
    realm->bindings.insert( realm->bindings.begin() + FindPlace( *realm, peerId ), binding );
    if ( link->IsInitiator() )
    {
        m_bindingsOfOwnLinks.push_back( binding );
    }
    else
    {
        UInt32 linkId = link->GetLinkId();
        if ( linkId >= m_bindingsByLinkId.size() )
            m_bindingsByLinkId.resize( linkId + 1, GUCEF_NULL );
        m_bindingsByLinkId[ linkId ] = binding;
    }
    ++m_bindingCount;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNRelayService: Bound " << link->GetRemoteEndpoint().ToString() << " as " << peerId << " in realm \"" << realmName << "\"" );
    SendBindReply( link, DRN_RELAY_BIND_OK, peerId, realmName );
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::OnForward( CDRNPeerLink* link, CDRNWireReader& reader )
{GUCEF_TRACE;
    CBinding* from = GetBinding( link );
    UInt32 toPeerId = 0;
    if ( GUCEF_NULL == from || !reader.ReadVarUInt32( toPeerId ) )
        return;
    toPeerId &= ~ToRelayFlag;
    const UInt8* packet = reader.GetCurrentPtr();
    UInt32 packetSize = reader.GetRemaining();

    CRealm* realm = from->realm;
    CBinding* to = FindBinding( *realm, toPeerId );
    if ( GUCEF_NULL == to || to == from || to->link->GetSendBacklogBytes() > MaxForwardBacklogBytes )
    {
        m_droppedBytes += packetSize;
        return;
    }
    UInt32 limit = m_node->GetSettings().m_relayMaxBytesPerSecondPerRealm;
    if ( 0 != limit )
    {
        if ( realm->budget < (Int64) packetSize )
        {
            m_droppedBytes += packetSize;
            return;
        }
        realm->budget -= packetSize;
    }

    // unreliable whatever lane the sender took: a reliable one would keep it here until the addressee acknowledged it
    UInt32 headerSize = CDRNWireWriter::EncodeVarUInt64( from->peerId, m_header );
    if ( to->link->SendGather( DRN_LANE_UNRELIABLE, DRN_MSGCLASS_RELAY, DRN_RELAY_FORWARD, m_header, headerSize, packet, packetSize ) )
        m_forwardedBytes += packetSize;
    else
        m_droppedBytes += packetSize;
}

/*-------------------------------------------------------------------------*/

Int64
CDRNRelayService::TakeNewRealmBudget( UInt64 now )
{GUCEF_TRACE;

    Int64 limit = m_node->GetSettings().m_relayMaxBytesPerSecondPerRealm;
    UInt64 elapsed = now > m_newRealmRefill ? now - m_newRealmRefill : 0;
    if ( 0 == m_newRealmRefill || elapsed >= 1000000 )
        m_newRealmBudget = limit;
    else
        m_newRealmBudget += limit * (Int64) elapsed / 1000000;
    if ( m_newRealmBudget > limit )
        m_newRealmBudget = limit;
    m_newRealmRefill = now;
    // others can be made at the same time
    Int64 budget = m_newRealmBudget / 2;
    m_newRealmBudget -= budget;
    return budget;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::Unbind( CDRNPeerLink* link )
{GUCEF_TRACE;

    CBinding* binding = GetBinding( link );
    if ( GUCEF_NULL == binding )
        return;
    if ( link->IsInitiator() )
    {
        for ( UInt32 i=0; i<m_bindingsOfOwnLinks.size(); ++i )
        {
            if ( m_bindingsOfOwnLinks[ i ] == binding )
            {
                m_bindingsOfOwnLinks.erase( m_bindingsOfOwnLinks.begin() + i );
                break;
            }
        }
    }
    else
    {
        m_bindingsByLinkId[ link->GetLinkId() ] = GUCEF_NULL;
    }
    --m_bindingCount;

    // the last one takes the realm with it
    CRealm* realm = binding->realm;
    UInt32 place = FindPlace( *realm, binding->peerId );
    if ( place < realm->bindings.size() && realm->bindings[ place ] == binding )
        realm->bindings.erase( realm->bindings.begin() + place );
    if ( realm->bindings.empty() )
    {
        m_realms.erase( realm->name );
        GUCEF_DELETE realm;
    }
    GUCEF_DELETE binding;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::UnbindAllButMembers( void )
{GUCEF_TRACE;

    GUCEF::vector< CDRNPeerLinkPtr > links;
    for ( TRealmMap::const_iterator i=m_realms.begin(); i!=m_realms.end(); ++i )
    {
        if ( IsMemberRealm( (*i).first ) )
            continue;
        const TBindingVector& bindings = (*i).second->bindings;
        for ( UInt32 n=0; n<bindings.size(); ++n )
            links.push_back( bindings[ n ]->linkPtr );
    }
    for ( UInt32 i=0; i<links.size(); ++i )
        Unbind( links[ i ].GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayService::FindPlace( const CRealm& realm, UInt32 peerId )
{GUCEF_TRACE;

    UInt32 low = 0;
    UInt32 high = (UInt32) realm.bindings.size();
    while ( low < high )
    {
        UInt32 middle = low + ( high - low ) / 2;
        if ( realm.bindings[ middle ]->peerId < peerId )
            low = middle + 1;
        else
            high = middle;
    }
    return low;
}

/*-------------------------------------------------------------------------*/

CDRNRelayService::CBinding*
CDRNRelayService::FindBinding( const CRealm& realm, UInt32 peerId )
{GUCEF_TRACE;

    UInt32 place = FindPlace( realm, peerId );
    return place < realm.bindings.size() && realm.bindings[ place ]->peerId == peerId ? realm.bindings[ place ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::OnLinkClosed( CDRNPeerLink* link )
{GUCEF_TRACE;

    Unbind( link );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayService::IsBindingStale( const CBinding& binding ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == binding.link || binding.link->IsClosed() || !binding.link->IsOperational() )
        return true;

    // An alive peer answers the echoes of the relay, four echo intervals without a word and at least a second
    UInt64 staleAfter = (UInt64) m_node->GetSettings().m_echoIntervalMs * 4000;
    if ( staleAfter < 1000000 )
        staleAfter = 1000000;
    UInt64 now = CDRNClock::NowInMicroseconds();
    UInt64 lastReceived = binding.link->GetLastReceiveTime();
    return now > lastReceived && now - lastReceived > staleAfter;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayService::Tick( UInt64 nodeNow )
{GUCEF_TRACE;
    UInt32 limit = m_node->GetSettings().m_relayMaxBytesPerSecondPerRealm;
    if ( 0 == limit )
        return;
    TRealmMap::iterator i = m_realms.begin();
    while ( i != m_realms.end() )
    {
        CRealm* realm = (*i).second;
        UInt64 elapsed = nodeNow > realm->lastRefill ? nodeNow - realm->lastRefill : 0;
        Int64 refill = (Int64) ( (UInt64) limit * elapsed / 1000000 );
        if ( refill > 0 )
        {
            realm->budget += refill;
            if ( realm->budget > (Int64) limit )
                realm->budget = limit;
            realm->lastRefill = nodeNow;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
