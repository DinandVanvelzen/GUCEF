/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#include "FuzzDRNLinkPair.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

static const char* const LinkPairEndpoint = "fuzz://127.0.0.1:1500";

/*-------------------------------------------------------------------------*/

CFuzzDRNLinkPair::CFuzzDRNLinkPair( void )
    : m_connector()
{GUCEF_TRACE;

    m_nodes[ 0 ] = GUCEF_NULL;
    m_nodes[ 1 ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNLinkPair::~CFuzzDRNLinkPair()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLinkPair::Start( bool secured, bool relay )
{GUCEF_TRACE;

    Stop();

    DRN::CDRNNodeSettings settings;
    settings.m_echoIntervalMs = 50;
    settings.m_pulseIntervalMs = 1;
    if ( !secured )
    {
        settings.m_securityPolicy.m_requireEncryption = false;
        settings.m_securityPolicy.m_ciphers.clear();
    }
    settings.m_securityPolicy.m_limits.m_maxMessagesPerSecond = 100000000;
    settings.m_securityPolicy.m_limits.m_maxBytesPerSecond = 2000000000;
    settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = 1000000;

    for ( UInt32 i=0; i<2; ++i )
    {
        m_nodes[ i ] = GUCEF_NEW DRN::CDRNNode( CFuzzDRNEnvironment::GetPulseGenerator() );
        DRN::CDRNNodeSettings own = settings;
        own.m_relayEnabled = relay && 1 == i;
        m_nodes[ i ]->SetSettings( own );
    }
    if ( !m_nodes[ 1 ]->Listen( DRN::CDRNEndpoint( LinkPairEndpoint ) ) )
        return false;
    m_connector = m_nodes[ 0 ]->Connect( DRN::CDRNEndpointList( DRN::CDRNEndpoint( LinkPairEndpoint ) ) );
    return !m_connector.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNLinkPair::Stop( void )
{GUCEF_TRACE;

    m_connector.Unlink();
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( GUCEF_NULL != m_nodes[ i ] )
        {
            m_nodes[ i ]->Stop();
            GUCEF_DELETE m_nodes[ i ];
            m_nodes[ i ] = GUCEF_NULL;
        }
    }
    CFuzzDRNNetwork::Pump();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNLinkPair::Step( UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        CFuzzDRNEnvironment::AdvanceTime( 5 );
        CFuzzDRNEnvironment::Pulse();
        CFuzzDRNNetwork::Pump();
    }
}

/*-------------------------------------------------------------------------*/

DRN::CDRNPeerLinkPtr
CFuzzDRNLinkPair::GetLink( bool acceptor ) const
{GUCEF_TRACE;

    DRN::TDRNPeerLinkVector links;
    m_nodes[ acceptor ? 1 : 0 ]->GetLinks( links );
    return links.empty() ? DRN::CDRNPeerLinkPtr() : links.front();
}

/*-------------------------------------------------------------------------*/

DRN::CDRNNode&
CFuzzDRNLinkPair::GetNode( bool acceptor )
{GUCEF_TRACE;

    return *m_nodes[ acceptor ? 1 : 0 ];
}

/*-------------------------------------------------------------------------*/

CFuzzDRNChannel*
CFuzzDRNLinkPair::GetChannel( bool acceptor ) const
{GUCEF_TRACE;

    return acceptor ? CFuzzDRNNetwork::GetLastAccepted() : CFuzzDRNNetwork::GetLastConnecting();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLinkPair::IsOperational( void ) const
{GUCEF_TRACE;

    DRN::CDRNPeerLinkPtr connecting = GetLink( false );
    DRN::CDRNPeerLinkPtr accepting = GetLink( true );
    return !connecting.IsNULL() && !accepting.IsNULL() && connecting->IsOperational() && accepting->IsOperational();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLinkPair::WaitForLink( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<100 && !IsOperational(); ++i )
        Step();
    return IsOperational();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLinkPair::CanStillConnect( void )
{GUCEF_TRACE;

    UInt32 before = m_nodes[ 1 ]->GetLinkCount( true );
    DRN::CDRNConnectorPtr connector = m_nodes[ 0 ]->Connect( DRN::CDRNEndpointList( DRN::CDRNEndpoint( LinkPairEndpoint ) ) );
    for ( UInt32 i=0; i<200; ++i )
    {
        Step();
        if ( m_nodes[ 1 ]->GetLinkCount( true ) > before )
            return true;
    }
    return false;
}

}; /* namespace DRNFUZZ */
