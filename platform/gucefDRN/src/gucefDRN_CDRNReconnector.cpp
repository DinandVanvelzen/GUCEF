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

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#include "gucefDRN_CDRNLeadershipUsers.h"
#define GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPUSERS_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERCONTACT_H
#include "gucefDRN_CDRNMemberContact.h"
#define GUCEF_DRN_CDRNMEMBERCONTACT_H
#endif /* GUCEF_DRN_CDRNMEMBERCONTACT_H ? */

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNRELAYSERVICE_H
#include "gucefDRN_CDRNRelayService.h"
#define GUCEF_DRN_CDRNRELAYSERVICE_H
#endif /* GUCEF_DRN_CDRNRELAYSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#include "gucefDRN_CDRNRosterService.h"
#define GUCEF_DRN_CDRNROSTERSERVICE_H
#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNReconnector.h"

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

static const UInt64 UpkeepIntervalUs = 1000000;
static const UInt64 ContactTimeUs = 3000000;        /**< a link that was made this short ago counts as contact, whatever comes over it */
static const UInt64 NewsGapUs = 500000;             /**< between two rounds, whatever is new */
static const UInt64 RequestGapUs = 500000;          /**< between two answers to a member about the same other one */
static const UInt64 CarrierIdleTimeUs = 60000000;   /**< how long a binding at a member stays that nothing uses */
static const UInt32 MaxTellers = 16;                /**< whose word about where a member is counts */
static const UInt32 MaxHearsayWays = 16;            /**< endpoints others named that are tried in one attempt */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNReconnector::CMeeting::CMeeting( void )
    : peerId( 0 )
    , progress( 0 )
    , ownProgress( 0 )
    , isOwnToEnd( false )
    , endpoints()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::CApart::CApart( void )
    : endpoints()
    , ticket()
    , connector()
    , link()
    , deadline( 0 )
    , nextTry( 0 )
    , delay( 0 )
    , isProgressSaid( false )
    , ownProgress( 0 )
    , isMet( false )
    , progress( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::CWord::CWord( void )
    : next( 0 )
    , delay( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::CTry::CTry( void )
    : nextRound( 0 )
    , lastRound( 0 )
    , delay( 0 )
    , rounds( 0 )
    , contactSince( 0 )
    , isConnectDue( false )
    , isSelfToBeTold( false )
    , hearsay()
    , carriers()
    , lastWays()
    , ticket()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::CCarrier::CCarrier( void )
    : link()
    , lastNeeded( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::CDRNReconnector( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_tries()
    , m_working()
    , m_carriers()
    , m_requests()
    , m_words()
    , m_apart()
    , m_nextUpkeep( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReconnector::~CDRNReconnector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnPartReset( void )
{GUCEF_TRACE;

    // the bindings end with the links
    m_tries.clear();
    m_working.clear();
    m_carriers.clear();
    m_requests.clear();
    m_words.clear();
    m_nextUpkeep = 0;
    TApartMap apart;
    apart.swap( m_apart );
    for ( TApartMap::iterator i=apart.begin(); i!=apart.end(); ++i )
        EndAttempt( (*i).second );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNReconnector::GetFirstDelay( void ) const
{GUCEF_TRACE;

    return (UInt64) m_session->m_settings.m_directLinkRetryMs * 1000;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::Start( UInt32 peerId )
{GUCEF_TRACE;

    if ( 0 == GetFirstDelay() || m_tries.end() != m_tries.find( peerId ) )
        return;
    CTry& memberTry = m_tries[ peerId ];
    memberTry.delay = GetFirstDelay();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNReconnector: Trying every way to member " << peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::Stop( UInt32 peerId )
{GUCEF_TRACE;

    TTryMap::iterator found = m_tries.find( peerId );
    if ( m_tries.end() == found )
        return;
    KeepApart( peerId, (*found).second );
    m_tries.erase( found );
    m_session->m_meshLinks->StopConnecting( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::IsTrying( UInt32 peerId ) const
{GUCEF_TRACE;

    return m_tries.end() != m_tries.find( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::IsWithoutContact( UInt32 peerId ) const
{GUCEF_TRACE;

    TTryMap::const_iterator found = m_tries.find( peerId );
    if ( m_tries.end() == found )
        return false;
    UInt64 contactSince = (*found).second.contactSince;
    return 0 == contactSince || CDRNClock::NowInMicroseconds() - contactSince > ContactTimeUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::KeepApart( UInt32 peerId, const CTry& memberTry )
{GUCEF_TRACE;

    // the roster without the member takes effect before the member is removed, and ends the try
    const TDRNDroppedMemberInfoVector& dropped = m_session->m_rosterService->GetRoster().m_dropped;
    for ( UInt32 i=0; i<dropped.size(); ++i )
    {
        if ( dropped[ i ].m_peerId != peerId || CDRNDroppedMemberInfo::REASON_ALONE != dropped[ i ].m_reason || memberTry.lastWays.IsNULLOrEmpty() )
            continue;
        CApart& apart = m_apart[ peerId ];
        apart.endpoints = memberTry.lastWays;
        apart.ticket = memberTry.ticket;
        apart.delay = GetFirstDelay();
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnMemberRemoved( UInt32 peerId, UInt32 /* reason */ )
{GUCEF_TRACE;

    Stop( peerId );
    m_working.erase( peerId );
    m_words.erase( peerId );
    m_carriers.erase( peerId );
    for ( TTryMap::iterator i=m_tries.begin(); i!=m_tries.end(); ++i )
    {
        (*i).second.hearsay.erase( peerId );
        (*i).second.carriers.erase( peerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    CDRNEndpointList working;
    if ( m_session->m_meshLinks->GetWorkingEndpoints( peerId, working ) )
        m_working[ peerId ] = working.ToString();

    TTryMap::iterator found = m_tries.find( peerId );
    if ( m_tries.end() == found )
        return;
    CTry& memberTry = (*found).second;
    UInt64 now = CDRNClock::NowInMicroseconds();
    memberTry.contactSince = now;
    memberTry.isConnectDue = false;
    memberTry.delay = GetFirstDelay();
    memberTry.nextRound = now + ContactTimeUs;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNReconnector: Contact with member " << peerId );

    // the others look for it too, and it for them
    SendSelf( peerId );
    SpreadContact( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnPartTick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( nodeNow >= m_nextUpkeep )
    {
        m_nextUpkeep = nodeNow + UpkeepIntervalUs;
        CheckCarriers( nodeNow );
        CheckMissedByLeader( nodeNow );
        for ( TPairTimeMap::iterator i=m_requests.begin(); i!=m_requests.end(); )
        {
            TPairTimeMap::iterator request = i++;
            if ( nodeNow > (*request).second + RequestGapUs )
                m_requests.erase( request );
        }
    }

    // what is done for one can end the session, so each is looked up again
    TPeerIdVector peerIds;
    for ( TTryMap::const_iterator i=m_tries.begin(); i!=m_tries.end(); ++i )
        peerIds.push_back( (*i).first );
    for ( UInt32 i=0; i<peerIds.size(); ++i )
        Work( peerIds[ i ], nodeNow );
    LookForApart( nodeNow );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::Work( UInt32 peerId, UInt64 nodeNow )
{GUCEF_TRACE;

    TTryMap::iterator found = m_tries.find( peerId );
    if ( m_tries.end() == found || !IsWithoutContact( peerId ) )
        return;
    CTry& memberTry = (*found).second;
    memberTry.contactSince = 0;

    const CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *m_session->m_node );
    CORE::CString realm = CDRNRelayService::GetMemberRealm( m_session->m_settings.m_sessionName );
    bool isWayNew = false;
    for ( TCarrierUseMap::iterator i=memberTry.carriers.begin(); i!=memberTry.carriers.end(); ++i )
    {
        TCarrierMap::const_iterator carrier = m_carriers.find( (*i).first );
        bool isBound = m_carriers.end() != carrier && GUCEF_NULL != relayClient && relayClient->IsBoundOverLink( *(*carrier).second.link.GetPointerAlways(), realm );
        isWayNew = isWayNew || ( isBound && !(*i).second );
        (*i).second = isBound;
    }

    bool isRound = nodeNow >= memberTry.nextRound;
    bool isConnecting = m_session->m_meshLinks->IsConnecting( peerId );
    if ( !isRound && !isWayNew && ( isConnecting || !memberTry.isConnectDue ) )
        return;
    bool isSelfToBeTold = isRound && memberTry.isSelfToBeTold;
    if ( isRound )
    {
        UInt64 longest = GetLongestDelay();
        memberTry.lastRound = nodeNow;
        memberTry.nextRound = nodeNow + memberTry.delay;
        memberTry.delay = memberTry.delay < longest / 2 ? 2 * memberTry.delay : longest;
        memberTry.isSelfToBeTold = false;
        ++memberTry.rounds;
    }
    memberTry.isConnectDue = isConnecting && ( isRound || memberTry.isConnectDue );

    CDRNEndpointList ways;
    GetWays( peerId, ways );
    memberTry.lastWays = ways.ToString();
    memberTry.ticket = m_session->m_meshLinks->GetTicketFor( peerId );
    if ( isConnecting )
        m_session->m_meshLinks->AddWays( peerId, ways );
    else
        m_session->m_meshLinks->ConnectTo( peerId, ways );
    if ( isSelfToBeTold && IsWithoutContact( peerId ) )
        SendSelf( peerId );
    if ( isRound && IsWithoutContact( peerId ) )
        SendRequests( peerId );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNReconnector::GetLongestDelay( void ) const
{GUCEF_TRACE;

    UInt64 longest = (UInt64) m_session->m_settings.m_directLinkRetryMaxMs * 1000;
    return longest < GetFirstDelay() ? GetFirstDelay() : longest;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::CheckMissedByLeader( UInt64 nodeNow )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = m_session->m_rosterService->GetRoster();
    TPeerIdVector due;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        UInt32 peerId = roster.m_members[ i ].m_peerId;
        const CDRNSession::CMember* member = m_session->GetMember( peerId );
        if ( !roster.m_members[ i ].m_isMissing || m_session->IsSequencer() || peerId == m_session->m_localPeerId || GUCEF_NULL == member || !member->known ||
             !m_session->m_meshLinks->HasWorkingLink( peerId ) || !m_session->m_rosterService->IsHeard( peerId ) )
        {
            m_words.erase( peerId );
            continue;
        }
        CWord& word = m_words[ peerId ];
        if ( nodeNow < word.next )
            continue;
        UInt64 longest = GetLongestDelay();
        word.delay = 0 == word.delay ? UpkeepIntervalUs : ( word.delay < longest / 2 ? 2 * word.delay : longest );
        word.next = nodeNow + word.delay;
        due.push_back( peerId );
    }
    for ( UInt32 i=0; i<due.size() && m_session->IsElectionOn(); ++i )
        SpreadContact( due[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::EndAttempt( CApart& apart )
{GUCEF_TRACE;

    CDRNConnectorPtr connector = apart.connector;
    CDRNPeerLinkPtr link = apart.link;
    apart.connector.Unlink();
    apart.link.Unlink();
    if ( !connector.IsNULL() )
    {
        connector->Cancel();
        if ( link.IsNULL() )
            link = connector->GetLink();
    }
    if ( !link.IsNULL() && !link->IsClosed() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, "only to meet the member" );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::SayProgress( CApart& apart )
{GUCEF_TRACE;

    if ( !apart.isProgressSaid )
        apart.ownProgress = m_session->m_leadershipUsers->GetProgress();
    apart.isProgressSaid = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::LookForApart( UInt64 nodeNow )
{GUCEF_TRACE;

    // closing a link can end the session, so nothing is used after that
    for ( TApartMap::iterator i=m_apart.begin(); i!=m_apart.end(); ++i )
    {
        UInt32 peerId = (*i).first;
        CApart& apart = (*i).second;
        if ( !apart.link.IsNULL() )
        {
            if ( apart.link->IsClosed() || nodeNow >= apart.deadline )
            {
                EndAttempt( apart );
                return;
            }
        }
        else
        if ( !apart.connector.IsNULL() )
        {
            if ( !apart.connector->IsDone() )
                continue;
            if ( !apart.connector->HasSucceeded() )
            {
                apart.connector.Unlink();
                continue;
            }
            // it is no link of the session: the other one is no member
            apart.link = apart.connector->GetLink();
            apart.connector.Unlink();
            apart.deadline = nodeNow + (UInt64) m_session->m_settings.m_joinTimeoutMs * 1000;
            SayProgress( apart );
            m_session->m_meshLinks->SendJoin( apart.link.GetPointerAlways(), m_session->m_localPeerId, DRN_JOIN_FLAG_MESH, apart.ticket, &apart.ownProgress );
        }
        else
        if ( nodeNow >= apart.nextTry )
        {
            UInt64 longest = GetLongestDelay();
            apart.nextTry = nodeNow + apart.delay;
            apart.delay = apart.delay < longest / 2 ? 2 * apart.delay : longest;
            CDRNEndpointList usable;
            m_session->m_meshLinks->GetUsableEndpoints( apart.endpoints, usable );
            if ( usable.IsEmpty() )
                continue;
            CDRNConnectorPtr connector = m_session->m_node->ConnectToNamedEndpoints( usable, true );
            TApartMap::iterator found = m_apart.find( peerId );
            if ( m_apart.end() == found )
                connector->Cancel();
            else
                (*found).second.connector = connector;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnMet( UInt32 peerId, CApart& apart, UInt64 progress )
{GUCEF_TRACE;

    apart.isMet = true;
    apart.progress = progress;
    apart.delay = GetLongestDelay();
    apart.nextTry = CDRNClock::NowInMicroseconds() + apart.delay;
    CMeeting meeting;
    GetMeeting( meeting );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNReconnector: Met member " << peerId << ", which went on apart: it is at " << progress << ", this one at " << apart.ownProgress <<
        ( meeting.isOwnToEnd ? "; this one is to join it" : "; it is to join this one" ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::GetMeeting( CMeeting& meeting ) const
{GUCEF_TRACE;

    for ( TApartMap::const_iterator i=m_apart.begin(); i!=m_apart.end(); ++i )
    {
        const CApart& apart = (*i).second;
        if ( !apart.isMet )
            continue;
        meeting.peerId = (*i).first;
        meeting.progress = apart.progress;
        meeting.ownProgress = apart.ownProgress;
        meeting.isOwnToEnd = apart.progress > apart.ownProgress || ( apart.progress == apart.ownProgress && meeting.peerId < m_session->m_localPeerId );
        meeting.endpoints = apart.endpoints;
        meeting.ticket = apart.ticket;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::OnMeetingJoin( CDRNPeerLink& link, UInt32 peerId, const CORE::CDynamicBuffer& proof, CDRNWireReader& reader )
{GUCEF_TRACE;

    TApartMap::iterator found = m_apart.find( peerId );
    UInt64 progress = 0;
    if ( m_apart.end() == found || !CDRNMeshLinks::IsProofOf( link, (*found).second.ticket, false, proof ) || !reader.ReadVarUInt64( progress ) )
        return false;
    CApart& apart = (*found).second;
    SayProgress( apart );
    m_session->m_meshLinks->SendMeetingAnswer( &link, apart.ticket, apart.ownProgress );
    OnMet( peerId, apart, progress );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::IsApart( const CDRNPeerLink& link, UInt32 peerId, const CORE::CDynamicBuffer& proof ) const
{GUCEF_TRACE;

    TApartMap::const_iterator found = m_apart.find( peerId );
    return m_apart.end() != found && CDRNMeshLinks::IsProofOf( link, (*found).second.ticket, false, proof );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::ForgetApart( UInt32 peerId )
{GUCEF_TRACE;

    TApartMap::iterator found = m_apart.find( peerId );
    if ( m_apart.end() == found )
        return;
    CApart apart( (*found).second );
    m_apart.erase( found );
    EndAttempt( apart );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::OnMeetingAnswer( CDRNPeerLink& link, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    for ( TApartMap::iterator i=m_apart.begin(); i!=m_apart.end(); ++i )
    {
        CApart& apart = (*i).second;
        if ( apart.link.IsNULL() || apart.link.GetPointerAlways() != &link )
            continue;
        CDRNWireReader reader( message.m_payload );
        UInt32 result = 0;
        CORE::CString reason;
        UInt32 answerPeerId = 0;
        UInt32 flags = 0;
        UInt8 topology = 0;
        UInt32 sequencerPeerId = 0;
        UInt64 epoch = 0;
        UInt64 progress = 0;
        CORE::CDynamicBuffer proof;
        if ( reader.ReadVarUInt32( result ) && reader.ReadString( reason ) && reader.ReadVarUInt32( answerPeerId ) && reader.ReadVarUInt32( flags ) &&
             reader.ReadUInt8( topology ) && reader.ReadVarUInt32( sequencerPeerId ) && reader.ReadVarUInt64( epoch ) &&
             DRN_JOIN_DENIED == result && answerPeerId == (*i).first && CDRNMeshLinks::ReadTicket( reader, proof ) &&
             CDRNMeshLinks::IsProofOf( link, apart.ticket, true, proof ) && reader.ReadVarUInt64( progress ) )
            OnMet( (*i).first, apart, progress );
        EndAttempt( apart );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::CheckCarriers( UInt64 nodeNow )
{GUCEF_TRACE;

    CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *m_session->m_node );
    TPeerIdVector notNeeded;
    for ( TCarrierMap::iterator i=m_carriers.begin(); i!=m_carriers.end(); ++i )
    {
        CCarrier& carrier = (*i).second;
        if ( GUCEF_NULL == relayClient || !carrier.link->IsOperational() )
        {
            notNeeded.push_back( (*i).first );
            continue;
        }
        bool isNeeded = relayClient->IsUsedOverLink( *carrier.link.GetPointerAlways() );
        for ( TTryMap::const_iterator n=m_tries.begin(); n!=m_tries.end() && !isNeeded; ++n )
            isNeeded = (*n).second.carriers.end() != (*n).second.carriers.find( (*i).first );
        if ( isNeeded )
            carrier.lastNeeded = nodeNow;
        else
        if ( nodeNow > carrier.lastNeeded + CarrierIdleTimeUs )
            notNeeded.push_back( (*i).first );
    }
    for ( UInt32 i=0; i<notNeeded.size(); ++i )
    {
        TCarrierMap::iterator found = m_carriers.find( notNeeded[ i ] );
        if ( m_carriers.end() == found )
            continue;
        CDRNPeerLinkPtr link = (*found).second.link;
        m_carriers.erase( found );
        if ( GUCEF_NULL != relayClient && link->IsOperational() )
            relayClient->UnbindOverLink( *link.GetPointerAlways() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnNews( CTry& memberTry, UInt64 firstDelay )
{GUCEF_TRACE;

    // not at once after the round before: who sends other news all the time does not make this member connect all the time
    memberTry.delay = firstDelay;
    UInt64 soonest = memberTry.lastRound + ( NewsGapUs < firstDelay ? NewsGapUs : firstDelay );
    if ( memberTry.nextRound > soonest )
        memberTry.nextRound = soonest;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNReconnector::GetKeyIn( const CORE::CString& endpoints )
{GUCEF_TRACE;

    CDRNEndpointList list;
    list.FromString( endpoints );
    for ( UInt32 i=0; i<list.GetCount(); ++i )
    {
        CORE::CString key = list.Get( i ).GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
        if ( !key.IsNULLOrEmpty() )
            return key;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNReconnector::GetKnownKey( UInt32 peerId ) const
{GUCEF_TRACE;

    TEndpointsMap::const_iterator working = m_working.find( peerId );
    CORE::CString key;
    if ( m_working.end() != working )
        key = GetKeyIn( (*working).second );
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( key.IsNULLOrEmpty() && GUCEF_NULL != member )
        key = GetKeyIn( member->endpoints );
    return key;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::GetWays( UInt32 peerId, CDRNEndpointList& ways ) const
{GUCEF_TRACE;

    ways.Clear();
    TTryMap::const_iterator found = m_tries.find( peerId );
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( m_tries.end() == found || GUCEF_NULL == member )
        return;
    const CTry& memberTry = (*found).second;
    CORE::CString key = GetKnownKey( peerId );
    bool isRelayOnly = m_session->m_meshLinks->IsMemberRelayOnly( peerId );

    CDRNEndpointList all;
    CORE::CString noNodeId;
    TEndpointsMap::const_iterator working = m_working.find( peerId );
    CORE::CString known[ 2 ];
    if ( m_working.end() != working )
        known[ 0 ] = (*working).second;
    known[ 1 ] = member->endpoints;
    for ( UInt32 k=0; k<2; ++k )
    {
        CDRNMeshLinks::LimitTexts( noNodeId, known[ k ] );
        CDRNEndpointList list;
        list.FromString( isRelayOnly ? CDRNMeshLinks::KeepRelayEndpoints( known[ k ] ) : known[ k ] );
        for ( UInt32 i=0; i<list.GetCount(); ++i )
            all.Add( list.Get( i ) );
    }

    const CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *m_session->m_node );
    for ( TCarrierUseMap::const_iterator i=memberTry.carriers.begin(); i!=memberTry.carriers.end() && GUCEF_NULL != relayClient; ++i )
    {
        TCarrierMap::const_iterator carrier = m_carriers.find( (*i).first );
        CDRNEndpoint endpoint;
        if ( !(*i).second || m_carriers.end() == carrier || !relayClient->GetEndpointOverLink( *(*carrier).second.link.GetPointerAlways(), peerId, endpoint ) )
            continue;
        if ( !key.IsNULLOrEmpty() )
            endpoint.GetParams().Set( "key", CORE::CVariant( key ) );
        all.Add( endpoint );
    }

    // With the key of the member nobody else at such an endpoint gets as far as a link. Without one it can win from the
    // others and then not prove to be the member, so that every other round goes without
    UInt32 hearsayCount = 0;
    for ( TEndpointsMap::const_iterator i=memberTry.hearsay.begin(); i!=memberTry.hearsay.end() && ( !key.IsNULLOrEmpty() || 0 == ( memberTry.rounds & 1 ) ); ++i )
    {
        CDRNEndpointList list;
        list.FromString( isRelayOnly ? CDRNMeshLinks::KeepRelayEndpoints( (*i).second ) : (*i).second );
        for ( UInt32 n=0; n<list.GetCount() && hearsayCount < MaxHearsayWays; ++n, ++hearsayCount )
        {
            CDRNEndpoint endpoint = list.Get( n );
            if ( !key.IsNULLOrEmpty() )
            {
                // Set() adds to the values that are there
                endpoint.GetParams().Delete( CORE::CString( "key" ) );
                endpoint.GetParams().Set( "key", CORE::CVariant( key ) );
            }
            all.Add( endpoint );
        }
    }

    // each once, in what one list can hold
    UInt32 size = 0;
    for ( UInt32 i=0; i<all.GetCount(); ++i )
    {
        CORE::CString text = all.Get( i ).ToString();
        bool isThere = false;
        for ( UInt32 n=0; n<ways.GetCount() && !isThere; ++n )
            isThere = ways.Get( n ).ToString() == text;
        if ( isThere || size + text.ByteSize() > CDRNMeshLinks::MaxEndpointsSize )
            continue;
        size += text.ByteSize();
        ways.Add( all.Get( i ) );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNReconnector::GetContactEndpoints( UInt32 peerId ) const
{GUCEF_TRACE;

    // neither has what only this node can use, or shows where a member is that links through relays only
    CDRNEndpointList working;
    m_session->m_meshLinks->GetWorkingEndpoints( peerId, working );
    CORE::CString knownText = m_session->m_meshLinks->GetEndpointsOf( peerId );
    CORE::CString noNodeId;
    CDRNMeshLinks::LimitTexts( noNodeId, knownText );
    CDRNEndpointList known;
    known.FromString( knownText );
    UInt32 size = working.ToString().ByteSize();
    for ( UInt32 i=0; i<known.GetCount(); ++i )
    {
        CORE::CString text = known.Get( i ).ToString();
        bool isThere = false;
        for ( UInt32 n=0; n<working.GetCount() && !isThere; ++n )
            isThere = working.Get( n ).ToString() == text;
        if ( isThere || size + text.ByteSize() > CDRNMeshLinks::MaxEndpointsSize )
            continue;
        size += text.ByteSize();
        working.Add( known.Get( i ) );
    }
    return working.ToString();
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNReconnector::GetOwnLink( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || member->isLocal || !member->known || !m_session->m_meshLinks->HasWorkingLink( peerId ) || !m_session->m_rosterService->IsHeard( peerId ) )
        return CDRNPeerLinkPtr();
    CDRNPeerLink* link = m_session->GetAnyLink( *member );
    // one hop: a packet that is passed on twice does not fit
    if ( GUCEF_NULL == link || CDRNRelayClient::IsOverLinkForm( link->GetRemoteEndpoint() ) )
        return CDRNPeerLinkPtr();
    return link->GetSharedPtr();
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::CanCarry( UInt32 peerId, UInt32 otherPeerId ) const
{GUCEF_TRACE;

    if ( peerId == otherPeerId || !m_session->m_settings.m_securityPolicy.IsChannelTypeAllowed( CDRNEndpoint::ChannelTypeRelay ) )
        return false;
    CDRNPeerLinkPtr link = GetOwnLink( peerId );
    CDRNPeerLinkPtr otherLink = GetOwnLink( otherPeerId );
    return !link.IsNULL() && !otherLink.IsNULL() && link->GetRemoteProtocolMinor() >= DRN_PROTOCOL_MINOR_LEADER_ELECTION &&
           otherLink->GetRemoteProtocolMinor() >= DRN_PROTOCOL_MINOR_LEADER_ELECTION;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::GetHeardMembers( UInt32 exceptPeerId, TPeerIdVector& peerIds ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL != member && !member->isLocal && member->known && i != exceptPeerId && m_session->m_meshLinks->HasWorkingLink( i ) )
            peerIds.push_back( i );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::SendContact( UInt32 toPeerId, UInt32 aboutPeerId, const CORE::CString& endpoints, bool passesOn )
{GUCEF_TRACE;

    CDRNMemberContact contact;
    contact.m_peerId = aboutPeerId;
    contact.m_endpoints = endpoints;
    contact.m_passesOn = passesOn;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    contact.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    m_session->SendPartMessage( toPeerId, DRN_SESSION_CONTACT, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::SendRequests( UInt32 peerId )
{GUCEF_TRACE;

    TPeerIdVector others;
    GetHeardMembers( peerId, others );
    for ( UInt32 i=0; i<others.size() && m_session->IsElectionOn(); ++i )
        SendContact( others[ i ], peerId, CORE::CString::Empty, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::SendSelf( UInt32 toPeerId )
{GUCEF_TRACE;

    CORE::CString endpoints = m_session->m_meshLinks->GetAdvertisedEndpoints();
    if ( !endpoints.IsNULLOrEmpty() )
        SendContact( toPeerId, m_session->m_localPeerId, endpoints, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::SpreadContact( UInt32 peerId )
{GUCEF_TRACE;

    TPeerIdVector others;
    GetHeardMembers( peerId, others );
    CORE::CString endpoints = GetContactEndpoints( peerId );
    for ( UInt32 i=0; i<others.size() && m_session->IsElectionOn(); ++i )
    {
        bool passesOn = CanCarry( peerId, others[ i ] );
        if ( passesOn || !endpoints.IsNULLOrEmpty() )
            SendContact( others[ i ], peerId, endpoints, passesOn );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNReconnector::OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNMemberContact contact;
    if ( DRN_SESSION_CONTACT != opcode || !contact.Read( reader ) )
        return false;
    const CDRNSession::CMember* member = m_session->GetMember( contact.m_peerId );
    if ( GUCEF_NULL == member || !member->known || member->isLocal )
        return true;    // of a member that left, or is not announced yet

    bool isRequest = contact.m_endpoints.IsNULLOrEmpty() && !contact.m_passesOn;
    CORE::CString noNodeId;
    CDRNMeshLinks::LimitTexts( noNodeId, contact.m_endpoints );
    if ( m_session->m_meshLinks->IsMemberRelayOnly( contact.m_peerId ) )
        contact.m_endpoints = CDRNMeshLinks::KeepRelayEndpoints( contact.m_endpoints );
    if ( contact.m_peerId == fromPeerId )
        OnOwnWord( fromPeerId, contact.m_endpoints );
    else
    if ( isRequest )
        OnRequest( fromPeerId, contact.m_peerId );
    else
        OnHearsay( fromPeerId, contact );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnOwnWord( UInt32 fromPeerId, const CORE::CString& endpoints )
{GUCEF_TRACE;

    CDRNSession::CMember* member = m_session->GetMember( fromPeerId );
    if ( endpoints.IsNULLOrEmpty() || endpoints == member->endpoints )
        return;

    // without a link another member passed it on, who can have changed it; the key of a member stays the same
    CORE::CString key = GetKnownKey( fromPeerId );
    if ( m_session->m_meshLinks->HasWorkingLink( fromPeerId ) && ( key.IsNULLOrEmpty() || key.Equals( GetKeyIn( endpoints ), false ) ) )
        member->endpoints = endpoints;

    TTryMap::iterator found = m_tries.find( fromPeerId );
    if ( m_tries.end() == found || (*found).second.hearsay[ fromPeerId ] == endpoints )
        return;
    (*found).second.hearsay[ fromPeerId ] = endpoints;
    OnNews( (*found).second, GetFirstDelay() );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnRequest( UInt32 fromPeerId, UInt32 peerId )
{GUCEF_TRACE;

    if ( GetOwnLink( fromPeerId ).IsNULL() || !m_session->m_meshLinks->HasWorkingLink( peerId ) || !m_session->m_rosterService->IsHeard( peerId ) )
        return;
    UInt64 now = CDRNClock::NowInMicroseconds();
    UInt64& lastRequest = m_requests[ ( (UInt64) fromPeerId << 32 ) | peerId ];
    if ( 0 != lastRequest && now - lastRequest < RequestGapUs )
        return;
    lastRequest = now;

    // the one that is looked for has to bind here too, before anything reaches it through this member
    bool passesOn = CanCarry( peerId, fromPeerId );
    if ( passesOn )
        SendContact( peerId, fromPeerId, GetContactEndpoints( fromPeerId ), true );
    CORE::CString endpoints = GetContactEndpoints( peerId );
    if ( passesOn || !endpoints.IsNULLOrEmpty() )
        SendContact( fromPeerId, peerId, endpoints, passesOn );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::OnHearsay( UInt32 fromPeerId, const CDRNMemberContact& contact )
{GUCEF_TRACE;

    if ( contact.m_passesOn )
        BindAt( fromPeerId );
    TTryMap::iterator found = m_tries.find( contact.m_peerId );
    if ( m_tries.end() == found )
        return;
    CTry& memberTry = (*found).second;
    bool isNew = false;
    if ( contact.m_passesOn && m_carriers.end() != m_carriers.find( fromPeerId ) && memberTry.carriers.end() == memberTry.carriers.find( fromPeerId ) )
    {
        memberTry.carriers[ fromPeerId ] = false;
        isNew = true;
    }
    TEndpointsMap::iterator before = memberTry.hearsay.find( fromPeerId );
    if ( !contact.m_endpoints.IsNULLOrEmpty() &&
         ( memberTry.hearsay.end() == before ? memberTry.hearsay.size() < MaxTellers : (*before).second != contact.m_endpoints ) )
    {
        memberTry.hearsay[ fromPeerId ] = contact.m_endpoints;
        isNew = true;
    }
    if ( !isNew )
        return;
    memberTry.isSelfToBeTold = true;
    OnNews( memberTry, GetFirstDelay() );
}

/*-------------------------------------------------------------------------*/

void
CDRNReconnector::BindAt( UInt32 carrierPeerId )
{GUCEF_TRACE;

    CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *m_session->m_node );
    CDRNPeerLinkPtr link = GetOwnLink( carrierPeerId );
    if ( GUCEF_NULL == relayClient || link.IsNULL() || !m_session->m_settings.m_securityPolicy.IsChannelTypeAllowed( CDRNEndpoint::ChannelTypeRelay ) ||
         !relayClient->BindOverLink( link, CDRNRelayService::GetMemberRealm( m_session->m_settings.m_sessionName ) ) )
        return;
    CCarrier& carrier = m_carriers[ carrierPeerId ];
    carrier.link = link;
    carrier.lastNeeded = CDRNClock::NowInMicroseconds();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
