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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#include "gucefDRN_CDRNRelayChannel.h"
#define GUCEF_DRN_CDRNRELAYCHANNEL_H
#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */

#include "gucefDRN_CDRNConnector.h"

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

const CORE::CEvent CDRNConnector::ConnectedEvent = "GUCEF::DRN::CDRNConnector::ConnectedEvent";
const CORE::CEvent CDRNConnector::ConnectFailedEvent = "GUCEF::DRN::CDRNConnector::ConnectFailedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CDRNConnector::RegisterEvents( void )
{GUCEF_TRACE;

    ConnectedEvent.Initialize();
    ConnectFailedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNConnector::CDRNConnector( void )
    : CORE::CObservingNotifier()
    , CORE::CTSharedObjCreator< CDRNConnector, MT::CMutex >( this )
    , m_node( GUCEF_NULL )
    , m_endpoints()
    , m_authenticatorType()
    , m_authenticator()
    , m_timeoutMs( 2000 )
    , m_attemptDelayMs( 250 )
    , m_haveServicePolicy( false )
    , m_nextIndex( 0 )
    , m_attempts( 0 )
    , m_currentEndpoint()
    , m_candidates()
    , m_link()
    , m_nextStart( 0 )
    , m_done( false )
    , m_succeeded( false )
    , m_trying( false )
    , m_triesAllWays( false )
    , m_lastReason( DRN_LINKREASON_CONNECT_FAILED )
    , m_lastText( "no endpoints" )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CDRNConnector::~CDRNConnector()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
    for ( size_t i=0; i<m_candidates.size(); ++i )
        UnsubscribeFrom( m_candidates[ i ].link.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::Initialize( CDRNNode* node, const CDRNEndpointList& endpoints, const CDRNAuthSettings& auth, UInt32 timeoutPerCandidateMs, UInt32 attemptDelayMs )
{GUCEF_TRACE;

    m_node = node;

    // a direct way first, the relay as the last resort; otherwise the order the endpoints were given in
    m_endpoints.Clear();
    for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
        if ( endpoints.Get( i ).GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
            m_endpoints.Add( endpoints.Get( i ) );
    for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
        if ( endpoints.Get( i ).GetChannelType() == CDRNEndpoint::ChannelTypeRelay )
            m_endpoints.Add( endpoints.Get( i ) );
    const CDRNRelayClient* relayClient = CDRNRelayClient::GetClientOf( *node );
    if ( GUCEF_NULL != relayClient )
        relayClient->SortByPing( m_endpoints );
    m_authenticatorType = auth.authenticatorType;
    m_authenticator = auth.CreateAuthenticator();
    m_timeoutMs = timeoutPerCandidateMs;
    m_attemptDelayMs = attemptDelayMs;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::SetServicePolicyHash( const UInt8* policyHash )
{GUCEF_TRACE;

    m_haveServicePolicy = GUCEF_NULL != policyHash;
    if ( m_haveServicePolicy )
        memcpy( m_servicePolicyHash, policyHash, DRN_HANDSHAKE_HASH_SIZE );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::SetTriesAllWays( bool triesAllWays )
{GUCEF_TRACE;

    m_triesAllWays = triesAllWays;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnector::AddEndpoints( const CDRNEndpointList& endpoints )
{GUCEF_TRACE;

    if ( m_done )
        return false;
    bool isAdded = false;
    for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
    {
        const CORE::CString text = endpoints.Get( i ).ToString();
        bool isKnown = false;
        for ( UInt32 n=0; n<m_endpoints.GetCount() && !isKnown; ++n )
            isKnown = m_endpoints.Get( n ).ToString() == text;
        if ( isKnown )
            continue;
        m_endpoints.Add( endpoints.Get( i ) );
        isAdded = true;
    }
    return isAdded;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnector::Start( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_node || m_done || m_trying )
        return false;
    if ( m_authenticator.IsNULL() )
    {
        Fail( DRN_LINKREASON_AUTH_METHOD, "the authenticator could not be created" );
        return false;
    }
    const CDRNSecurityPolicy& policy = m_node->GetSettings().m_securityPolicy;
    CORE::CString whyNot;
    if ( !policy.CanBeHonoured( whyNot ) )
    {
        Fail( DRN_LINKREASON_POLICY, whyNot );
        return false;
    }
    if ( !policy.IsAuthenticatorAllowed( m_authenticatorType ) )
    {
        Fail( DRN_LINKREASON_POLICY, "the security policy does not allow the authenticator \"" + m_authenticatorType + "\"" );
        return false;
    }
    StartNext();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::ReleaseLink( CDRNPeerLinkPtr link )
{GUCEF_TRACE;

    UnsubscribeFrom( link.GetPointerAlways() );
    if ( !link->IsClosed() )
        link->Close( DRN_LINKREASON_CONNECT_FAILED, "connect attempt abandoned" );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::DropCandidates( void )
{GUCEF_TRACE;

    TCandidateVector candidates;
    candidates.swap( m_candidates );
    for ( size_t i=0; i<candidates.size(); ++i )
        ReleaseLink( candidates[ i ].link );
}

/*-------------------------------------------------------------------------*/

Int32
CDRNConnector::FindCandidate( const CORE::CNotifier* link ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_candidates.size(); ++i )
        if ( link == static_cast< const CORE::CNotifier* >( m_candidates[ i ].link.GetPointerAlways() ) )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnector::CanStartNext( void ) const
{GUCEF_TRACE;

    if ( m_nextIndex >= m_endpoints.GetCount() )
        return false;
    const bool nextIsRelay = m_endpoints.Get( m_nextIndex ).GetChannelType() == CDRNEndpoint::ChannelTypeRelay;
    for ( size_t i=0; i<m_candidates.size(); ++i )
    {
        if ( CDRNPeerLink::LINKSTATE_AUTH_SENT == m_candidates[ i ].link->GetState() )
            return false;
        if ( nextIsRelay && !m_triesAllWays && m_candidates[ i ].endpoint.GetChannelType() != CDRNEndpoint::ChannelTypeRelay )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::StartNext( void )
{GUCEF_TRACE;

    m_trying = true;
    while ( !m_done && CanStartNext() )
    {
        const CDRNEndpoint endpoint = m_endpoints.Get( m_nextIndex++ );
        m_currentEndpoint = endpoint;
        ++m_attempts;

        if ( !m_node->GetSettings().m_securityPolicy.IsChannelTypeAllowed( endpoint.GetChannelType() ) )
        {
            m_lastReason = DRN_LINKREASON_POLICY;
            m_lastText = "the security policy does not allow channel type \"" + endpoint.GetChannelType() + "\"";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNConnector: " << m_lastText );
            continue;
        }

        CIDRNChannelPtr channel = m_node->CreateChannel( endpoint );
        if ( channel.IsNULL() )
        {
            m_lastReason = DRN_LINKREASON_CONNECT_FAILED;
            m_lastText = "unknown channel type \"" + endpoint.GetChannelType() + "\"";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNConnector: " << m_lastText );
            continue;
        }
        channel->SetPulseGenerator( m_node->GetWorkPulseGenerator() );
        channel->SetDrivingPulseGenerator( m_node->GetPulseGenerator() );

        const UInt64 now = CDRNClock::NowInMicroseconds();
        m_nextStart = now + (UInt64) m_attemptDelayMs * 1000;
        CCandidate candidate;
        candidate.endpoint = endpoint;
        candidate.link = m_node->CreateLink();
        candidate.deadline = now + (UInt64) m_timeoutMs * 1000;
        SubscribeTo( candidate.link.GetPointerAlways() );
        m_candidates.push_back( candidate );

        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNConnector: Trying " << endpoint.ToString() );
        if ( m_haveServicePolicy )
        {
            CDRNLinkSettings settings = m_node->GetLinkSettings();
            memcpy( settings.m_policyHash, m_servicePolicyHash, DRN_HANDSHAKE_HASH_SIZE );
            candidate.link->StartConnect( channel, endpoint, settings, m_authenticator );
        }
        else
        {
            candidate.link->StartConnect( channel, endpoint, m_node->GetLinkSettings(), m_authenticator );
        }
        if ( m_done )
            break;
        const Int32 index = FindCandidate( candidate.link.GetPointerAlways() );
        if ( index >= 0 && !candidate.link->IsClosed() )
            break;      // this one is on its way
        if ( index >= 0 )
        {
            m_candidates.erase( m_candidates.begin() + index );
            ReleaseLink( candidate.link );
        }
    }
    m_trying = false;
    if ( !m_done && m_candidates.empty() )
        Fail( m_lastReason, m_lastText );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::Fail( TDRNLinkReason reason, const CORE::CString& text )
{GUCEF_TRACE;

    if ( m_done )
        return;
    m_done = true;
    m_succeeded = false;
    DropCandidates();

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNConnector: Failed to connect: " << text );
    CDRNLinkClosedEventData eventData;
    eventData.GetData().m_reason = reason;
    eventData.GetData().m_text = text;
    NotifyObservers( ConnectFailedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::Cancel( void )
{GUCEF_TRACE;

    if ( m_done )
        return;
    m_done = true;
    DropCandidates();
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::Tick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( m_done || m_trying || m_candidates.empty() )
        return;

    bool dropped = false;
    for ( size_t i=0; i<m_candidates.size(); )
    {
        if ( !m_candidates[ i ].isAnswered && CDRNPeerLink::LINKSTATE_AUTH_SENT == m_candidates[ i ].link->GetState() )
        {
            // there is a peer: what is left takes another round trip, and more when packets are lost
            m_candidates[ i ].isAnswered = true;
            m_candidates[ i ].deadline = nodeNow + (UInt64) m_timeoutMs * 1000;
        }
        if ( nodeNow < m_candidates[ i ].deadline )
        {
            ++i;
            continue;
        }
        const CCandidate candidate = m_candidates[ i ];
        m_candidates.erase( m_candidates.begin() + i );
        m_lastReason = DRN_LINKREASON_HANDSHAKE_TIMEOUT;
        m_lastText = "no link with " + candidate.endpoint.ToString() + " in time";
        ReleaseLink( candidate.link );
        dropped = true;
    }
    if ( dropped || nodeNow >= m_nextStart )
        StartNext();
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnector::IsDone( void ) const
{GUCEF_TRACE;

    return m_done;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnector::HasSucceeded( void ) const
{GUCEF_TRACE;

    return m_succeeded;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNConnector::GetLink( void ) const
{GUCEF_TRACE;

    return m_link;
}

/*-------------------------------------------------------------------------*/

const CDRNEndpoint&
CDRNConnector::GetCurrentEndpoint( void ) const
{GUCEF_TRACE;

    return m_currentEndpoint;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNConnector::GetAttemptCount( void ) const
{GUCEF_TRACE;

    return m_attempts;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNConnector::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNConnector";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnector::OnNotify( CORE::CNotifier* notifier                 ,
                         const CORE::CEvent& eventid               ,
                         CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( m_done )
        return;
    const Int32 index = FindCandidate( notifier );
    if ( index < 0 )
        return;

    if ( CDRNPeerLink::LinkOperationalEvent == eventid )
    {
        CCandidate winner = m_candidates[ index ];
        m_done = true;
        m_succeeded = true;
        m_link = winner.link;
        m_currentEndpoint = winner.endpoint;
        m_candidates.erase( m_candidates.begin() + index );
        UnsubscribeFrom( winner.link.GetPointerAlways() );
        DropCandidates();
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNConnector: Connected to " << m_currentEndpoint.ToString() );
        CDRNPeerLinkEventData eventData( m_link );
        NotifyObservers( ConnectedEvent, &eventData );
    }
    else
    if ( CDRNPeerLink::LinkRefusedEvent == eventid )
    {
        // The other endpoints lead to the same peer. An attempt that it is answering already can still succeed: a proof
        // that is good for one use is refused the second time
        const CDRNLinkClosedInfo& info = static_cast< CDRNLinkClosedEventData* >( eventdata )->GetData();
        if ( !m_triesAllWays )
            m_nextIndex = m_endpoints.GetCount();
        m_lastReason = info.m_reason;
        m_lastText = info.m_text;
        CCandidate refused = m_candidates[ index ];
        m_candidates.erase( m_candidates.begin() + index );
        UnsubscribeFrom( refused.link.GetPointerAlways() );
        bool isAnswering = false;
        for ( size_t i=0; i<m_candidates.size() && !isAnswering; ++i )
            isAnswering = CDRNPeerLink::LINKSTATE_AUTH_SENT == m_candidates[ i ].link->GetState();
        if ( m_triesAllWays )
        {
            if ( !m_trying )
                StartNext();
        }
        else
        if ( !isAnswering )
            Fail( m_lastReason, m_lastText );
    }
    else
    if ( CDRNPeerLink::LinkClosedEvent == eventid )
    {
        const CDRNLinkClosedInfo& info = static_cast< CDRNLinkClosedEventData* >( eventdata )->GetData();
        m_lastReason = info.m_reason;
        m_lastText = info.m_text;
        CCandidate closed = m_candidates[ index ];
        m_candidates.erase( m_candidates.begin() + index );
        UnsubscribeFrom( closed.link.GetPointerAlways() );
        if ( !m_trying )
            StartNext();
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
