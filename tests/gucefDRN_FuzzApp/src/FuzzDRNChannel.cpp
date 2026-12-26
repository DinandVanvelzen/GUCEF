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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#include "FuzzDRNChannel.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#include "FuzzDRNListener.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

const char* const CFuzzDRNChannel::TypeName = "fuzz";
/*-------------------------------------------------------------------------*/

CFuzzDRNChannel::CFuzzDRNChannel( void )
    : DRN::CIDRNChannel()
    , m_capabilities()
    , m_pulseGenerator()
    , m_remote()
    , m_peer( GUCEF_NULL )
    , m_isAlone( false )
    , m_isAccepted( false )
    , m_connected( false )
    , m_announceConnected( false )
    , m_announceDisconnected( false )
    , m_queue()
    , m_delivering()
    , m_view()
    , m_eventData( &m_view )
    , m_lastSent()
    , m_sentCount( 0 )
{GUCEF_TRACE;

    m_capabilities.m_isReliable = false;
    m_capabilities.m_isDatagram = true;
    m_capabilities.m_maxPacketSize = DRN::DRN_DEFAULT_DATAGRAM_SIZE;
    m_capabilities.m_isBrowserCompatible = false;
    m_capabilities.m_canListen = true;
    CFuzzDRNNetwork::Add( this );
}
/*-------------------------------------------------------------------------*/

CFuzzDRNChannel::~CFuzzDRNChannel()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Close();
    CFuzzDRNNetwork::Remove( this );
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::Connect( const DRN::CDRNEndpoint& remote )
{GUCEF_TRACE;

    CFuzzDRNListener* listener = CFuzzDRNNetwork::FindListener( remote.GetAddress() );
    if ( GUCEF_NULL == listener )
        return false;
    CFuzzDRNChannel* peer = listener->AcceptFrom( this );
    if ( GUCEF_NULL == peer )
        return false;
    Join( peer, remote, false );
    CFuzzDRNNetwork::SetLastConnected( this, peer );
    m_announceConnected = true;
    return true;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNChannel::Join( CFuzzDRNChannel* peer, const DRN::CDRNEndpoint& remote, bool isAccepted )
{GUCEF_TRACE;

    m_isAccepted = isAccepted;
    m_peer = peer;
    m_remote = remote;
    m_connected = true;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNChannel::OpenAlone( const DRN::CDRNEndpoint& remote )
{GUCEF_TRACE;

    m_isAlone = true;
    m_remote = remote;
    m_connected = true;
    m_announceConnected = true;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNChannel::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_peer )
    {
        m_peer->m_peer = GUCEF_NULL;
        m_peer->m_announceDisconnected = true;
        m_peer = GUCEF_NULL;
    }
    m_connected = false;
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::IsAccepted( void ) const
{GUCEF_TRACE;

    return m_isAccepted;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::IsConnected( void ) const
{GUCEF_TRACE;

    return m_connected;
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::SendPacket( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_connected || size > MaxPacketSize )
        return false;
    ++m_sentCount;
    CFuzzDRNNetwork::OnPacketSent( *this, data, size );
    if ( m_isAlone )
    {
        m_lastSent.SetDataSize( 0 );
        m_lastSent.CopyFrom( size, data );
        return true;
    }
    if ( GUCEF_NULL == m_peer )
        return false;
    m_peer->Enqueue( data, size );
    return true;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNChannel::Enqueue( const void* data, UInt32 size )
{GUCEF_TRACE;

    m_queue.push_back( CORE::CDynamicBuffer() );
    m_queue.back().CopyFrom( size, data );
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::Deliver( const void* data, UInt32 size )
{GUCEF_TRACE;

    m_view.LinkTo( data, size );
    return NotifyObservers( PacketReceivedEvent, &m_eventData );
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::Inject( const void* data, UInt32 size )
{GUCEF_TRACE;

    return Deliver( data, size );
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::HasWork( void ) const
{GUCEF_TRACE;

    return m_announceConnected || m_announceDisconnected || !m_queue.empty();
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNChannel::Pump( void )
{GUCEF_TRACE;

    if ( m_announceConnected )
    {
        m_announceConnected = false;
        if ( !NotifyObservers( ChannelConnectedEvent ) )
            return false;
    }

    // what a delivery adds waits for the next pass
    size_t count = m_queue.size();
    for ( size_t i=0; i<count && !m_queue.empty(); ++i )
    {
        m_delivering.SetDataSize( 0 );
        m_delivering.CopyFrom( m_queue.front().GetDataSize(), m_queue.front().GetConstBufferPtr() );
        m_queue.erase( m_queue.begin() );
        if ( !Deliver( m_delivering.GetConstBufferPtr(), m_delivering.GetDataSize() ) )
            return false;
    }

    if ( m_announceDisconnected )
    {
        m_announceDisconnected = false;
        m_connected = false;
        return NotifyObservers( ChannelDisconnectedEvent );
    }
    return true;
}
/*-------------------------------------------------------------------------*/

const DRN::CDRNChannelCapabilities&
CFuzzDRNChannel::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}
/*-------------------------------------------------------------------------*/

DRN::CDRNEndpoint
CFuzzDRNChannel::GetRemoteEndpoint( void ) const
{GUCEF_TRACE;

    return m_remote;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CFuzzDRNChannel::GetChannelType( void ) const
{GUCEF_TRACE;

    return TypeName;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNChannel::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}
/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CFuzzDRNChannel::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}
/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNChannel::GetSentCount( void ) const
{GUCEF_TRACE;

    return m_sentCount;
}
/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CFuzzDRNChannel::GetLastSent( void ) const
{GUCEF_TRACE;

    return m_lastSent;
}

}; /* namespace DRNFUZZ */
