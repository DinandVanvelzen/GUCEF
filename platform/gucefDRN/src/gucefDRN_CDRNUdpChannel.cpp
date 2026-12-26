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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_DRN_CDRNUDPCHANNELLISTENER_H
#include "gucefDRN_CDRNUdpChannelListener.h"
#define GUCEF_DRN_CDRNUDPCHANNELLISTENER_H
#endif /* GUCEF_DRN_CDRNUDPCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNUDPSENDBATCH_H
#include "gucefDRN_CDRNUdpSendBatch.h"
#define GUCEF_DRN_CDRNUDPSENDBATCH_H
#endif /* GUCEF_DRN_CDRNUDPSENDBATCH_H ? */

#include "gucefDRN_CDRNUdpChannel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNUdpChannel::MaxDatagramSize;
const UInt32 CDRNUdpChannel::MinDatagramSize;

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannel::GetDatagramSize( const CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    UInt32 size = endpoint.GetParams().GetValueAlways( "maxPacketSize", CORE::CVariant( DRN_DEFAULT_DATAGRAM_SIZE ) ).AsUInt32( DRN_DEFAULT_DATAGRAM_SIZE );
    return size < MinDatagramSize ? MinDatagramSize : ( size > MaxDatagramSize ? MaxDatagramSize : size );
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel::CDRNUdpChannel( void )
    : CIDRNChannel()
    , m_socket( GUCEF_NULL )
    , m_listener( GUCEF_NULL )
    , m_batch( GUCEF_NULL )
    , m_heldBatches( 0 )
    , m_refusedPacketSize( 0 )
    , m_isIPv6( false )
    , m_remoteAddress4()
    , m_remoteAddress6()
    , m_dontFragment( false )
    , m_warnedOfRefusal( false )
    , m_watchedObject()
    , m_pulseGenerator()
    , m_capabilities()
    , m_remote()
    , m_rxView()
    , m_rxEventData( &m_rxView )
    , m_connected( false )
    , m_answered( false )
    , m_haveCookie( false )
    , m_lastUnanswered()
    , m_cookieScratch()
{GUCEF_TRACE;

    memset( m_cookie, 0, sizeof( m_cookie ) );
    m_capabilities.m_isReliable = false;
    m_capabilities.m_isDatagram = true;
    m_capabilities.m_maxPacketSize = DRN_DEFAULT_DATAGRAM_SIZE;
    m_capabilities.m_isBrowserCompatible = false;
    m_capabilities.m_canListen = true;
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel::CDRNUdpChannel( CDRNUdpChannelListener* listener              ,
                                const COMCORE::CIPv4Address& remote          ,
                                CORE::PulseGeneratorPtr pulseGenerator       ,
                                UInt32 maxPacketSize                         )
    : CIDRNChannel()
    , m_socket( GUCEF_NULL )
    , m_listener( listener )
    , m_batch( GUCEF_NULL )
    , m_heldBatches( 0 )
    , m_refusedPacketSize( 0 )
    , m_isIPv6( false )
    , m_remoteAddress4( remote )
    , m_remoteAddress6()
    , m_dontFragment( false )
    , m_warnedOfRefusal( false )
    , m_watchedObject()
    , m_pulseGenerator( pulseGenerator )
    , m_capabilities()
    , m_remote( CDRNEndpoint::ChannelTypeUdp, remote.AddressAndPortAsString() )
    , m_rxView()
    , m_rxEventData( &m_rxView )
    , m_connected( true )
    , m_answered( true )
    , m_haveCookie( false )
    , m_lastUnanswered()
    , m_cookieScratch()
{GUCEF_TRACE;

    memset( m_cookie, 0, sizeof( m_cookie ) );
    m_capabilities.m_isReliable = false;
    m_capabilities.m_isDatagram = true;
    m_capabilities.m_maxPacketSize = maxPacketSize;
    m_capabilities.m_isBrowserCompatible = false;
    m_capabilities.m_canListen = true;
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel::CDRNUdpChannel( CDRNUdpChannelListener* listener              ,
                                const COMCORE::CIPAddress& remote            ,
                                CORE::PulseGeneratorPtr pulseGenerator       ,
                                UInt32 maxPacketSize                         )
    : CIDRNChannel()
    , m_socket( GUCEF_NULL )
    , m_listener( listener )
    , m_batch( GUCEF_NULL )
    , m_heldBatches( 0 )
    , m_refusedPacketSize( 0 )
    , m_isIPv6( true )
    , m_remoteAddress4()
    , m_remoteAddress6( remote )
    , m_dontFragment( false )
    , m_warnedOfRefusal( false )
    , m_watchedObject()
    , m_pulseGenerator( pulseGenerator )
    , m_capabilities()
    , m_remote( CDRNEndpoint::ChannelTypeUdp, remote.AddressAndPortAsString() )
    , m_rxView()
    , m_rxEventData( &m_rxView )
    , m_connected( true )
    , m_answered( true )
    , m_haveCookie( false )
    , m_lastUnanswered()
    , m_cookieScratch()
{GUCEF_TRACE;

    memset( m_cookie, 0, sizeof( m_cookie ) );
    m_capabilities.m_isReliable = false;
    m_capabilities.m_isDatagram = true;
    m_capabilities.m_maxPacketSize = maxPacketSize;
    m_capabilities.m_isBrowserCompatible = false;
    m_capabilities.m_canListen = true;
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel::~CDRNUdpChannel()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
    Close();
    m_watchedObject.SignalDestruction();
    GUCEF_DELETE m_batch;
    m_batch = GUCEF_NULL;
    GUCEF_DELETE m_socket;
    m_socket = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNUdpChannel::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::Connect( const CDRNEndpoint& remote )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
        return false;

    UInt16 port = remote.GetPort();
    CORE::CString host = remote.GetHost();
    if ( 0 == port || host.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannel: Cannot connect to an endpoint without host and port: " << remote.ToString() );
        return false;
    }

    COMCORE::CIPAddress address;
    if ( !remote.ResolveAddress( address ) || address.IsAny() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannel: Cannot resolve " << host );
        return false;
    }
    // a pass of before, and what waits in it, was for the address before
    if ( GUCEF_NULL != m_batch )
        m_batch->Reset();
    m_isIPv6 = address.IsIPv6();
    if ( m_isIPv6 )
        m_remoteAddress6 = address;
    else
        m_remoteAddress4 = address.GetIPv4Address();
    m_capabilities.m_maxPacketSize = GetDatagramSize( remote );

    if ( m_pulseGenerator.IsNULL() )
        m_pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();

    if ( GUCEF_NULL == m_batch )
        m_batch = GUCEF_NEW CDRNUdpSendBatch();
    if ( !m_batch->Prepare() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannel: No memory for the send buffer for " << remote.ToString() );
        return false;
    }

    if ( GUCEF_NULL == m_socket )
    {
        m_socket = GUCEF_NEW COMCORE::CUDPSocket( m_pulseGenerator, false );
        SubscribeTo( m_socket );
    }
    if ( m_socket->IsActive() && m_socket->GetLocalAddress().GetFamily() != address.GetFamily() )
        m_socket->Close();

    m_socket->SetDontFragment( m_dontFragment );
    m_socket->SetOsLevelSocketSendBufferSize( CDRNUdpSendBatch::SocketSendBufferSize );
    const UInt32 receiveBufferSize = remote.GetParams().GetValueAlways( "receiveBuffer", CORE::CVariant( CDRNUdpChannelListener::DefaultReceiveBufferSize ) ).AsUInt32( CDRNUdpChannelListener::DefaultReceiveBufferSize );
    if ( 0 != receiveBufferSize )
        m_socket->SetOsLevelSocketReceiveBufferSize( receiveBufferSize );

    if ( !m_socket->IsActive() && !m_socket->Open( COMCORE::CIPAddress::GetAny( address.GetFamily() ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannel: Failed to open a socket for " << remote.ToString() );
        return false;
    }

    m_remote = remote;
    m_connected = true;
    m_answered = false;
    m_haveCookie = false;
    m_refusedPacketSize = 0;
    m_warnedOfRefusal = false;
    m_lastUnanswered.SetDataSize( 0 );
    NotifyObservers( ChannelConnectedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::Close( void )
{GUCEF_TRACE;

    m_connected = false;

    // what was sent before the close leaves before it
    if ( GUCEF_NULL != m_batch )
    {
        COMCORE::CDestructionWatch watch( m_watchedObject );
        m_batch->Flush();
        if ( watch.IsDestroyed() )
            return;
        m_batch->Reset();
    }
    if ( !ReleaseSendBatches() )
        return;
    if ( GUCEF_NULL != m_socket && m_socket->IsActive() )
        m_socket->Close();
    if ( GUCEF_NULL != m_listener )
    {
        CDRNUdpChannelListener* listener = m_listener;
        m_listener = GUCEF_NULL;
        listener->OnChannelClosed( this );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::OnListenerGone( void )
{GUCEF_TRACE;

    m_listener = GUCEF_NULL;
    m_heldBatches = 0;
    if ( m_connected )
    {
        m_connected = false;
        NotifyObservers( ChannelDisconnectedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::IsConnected( void ) const
{GUCEF_TRACE;

    return m_connected;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::SendPacket( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_connected || size > 65507 - DRN_UDP_COOKIE_SIZE )
        return false;

    if ( GUCEF_NULL != m_listener )
        return m_isIPv6 ? m_listener->SendTo( m_remoteAddress6, data, size ) : m_listener->SendTo( m_remoteAddress4, data, size );
    if ( GUCEF_NULL == m_socket )
        return false;

    if ( !m_answered )
    {
        // kept to send again with the cookie should the listener ask for one
        m_lastUnanswered.SetDataSize( 0 );
        m_lastUnanswered.CopyFrom( 0, size, data );
        if ( m_haveCookie )
        {
            m_cookieScratch.SetDataSize( 0 );
            m_cookieScratch.CopyFrom( 0, DRN_UDP_COOKIE_SIZE, m_cookie );
            m_cookieScratch.CopyFrom( DRN_UDP_COOKIE_SIZE, size, data );
            return SendRaw( m_cookieScratch.GetConstBufferPtr(), m_cookieScratch.GetDataSize() );
        }
    }
    return SendRaw( data, size );
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::SendRaw( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_socket || GUCEF_NULL == m_batch )
        return false;

    const CDRNUdpSendBatch::TSendResult result = m_isIPv6 ? m_batch->Send( *m_socket, m_remoteAddress6, data, size )
                                                          : m_batch->Send( *m_socket, m_remoteAddress4, data, size );
    if ( CDRNUdpSendBatch::SendResultFailed == result )
        return false;
    if ( 0 != m_batch->GetRefusedCount() )
        TakeRefusals();
    return CDRNUdpSendBatch::SendResultSent == result;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::SetDontFragment( bool dontFragment )
{GUCEF_TRACE;

    m_dontFragment = dontFragment;
    if ( GUCEF_NULL != m_listener )
        m_listener->SetDontFragment( m_isIPv6, dontFragment );
    else
    if ( GUCEF_NULL != m_socket )
        m_socket->SetDontFragment( dontFragment );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::TakeRefusals( void )
{GUCEF_TRACE;

    // a connecting channel has the one destination
    for ( UInt32 i=0; i<m_batch->GetRefusedCount(); ++i )
        OnDatagramRefused( m_batch->GetRefusedSize( i ) );
    m_batch->ClearRefused();
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::OnDatagramRefused( UInt32 size )
{GUCEF_TRACE;

    if ( !m_warnedOfRefusal )
    {
        m_warnedOfRefusal = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannel: A datagram of " << size << " bytes to " << m_remote.ToString() << " is more than the path takes without fragments" );
    }
    if ( 0 == m_refusedPacketSize || size < m_refusedPacketSize )
        m_refusedPacketSize = size;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannel::TakeRefusedPacketSize( void )
{GUCEF_TRACE;

    UInt32 size = m_refusedPacketSize;
    m_refusedPacketSize = 0;
    return size;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannel::GetInterfacePacketLimit( void ) const
{GUCEF_TRACE;

    const UInt32 limit = m_isIPv6 ? EthernetPacketLimitIPv6 : EthernetPacketLimitIPv4;
    return m_capabilities.m_maxPacketSize > limit ? m_capabilities.m_maxPacketSize : limit;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannel::GetSendFailureCount( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
        return m_listener->GetSendFailureCount();
    return GUCEF_NULL != m_batch ? m_batch->GetFailedCount() : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::BeginSendBatch( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
    {
        ++m_heldBatches;
        m_listener->BeginSendBatch();
    }
    else
    if ( GUCEF_NULL != m_batch && GUCEF_NULL != m_socket && m_connected )
    {
        m_batch->Begin( m_isIPv6 ? GUCEF_NULL : m_socket, m_isIPv6 ? m_socket : GUCEF_NULL );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::EndSendBatch( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
    {
        if ( 0 != m_heldBatches )
        {
            --m_heldBatches;
            m_listener->EndSendBatch();
        }
    }
    else
    if ( GUCEF_NULL != m_batch )
    {
        COMCORE::CDestructionWatch watch( m_watchedObject );
        m_batch->End();
        if ( !watch.IsDestroyed() && 0 != m_batch->GetRefusedCount() )
            TakeRefusals();
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::ReleaseSendBatches( void )
{GUCEF_TRACE;

    COMCORE::CDestructionWatch watch( m_watchedObject );
    while ( 0 != m_heldBatches && GUCEF_NULL != m_listener )
    {
        EndSendBatch();
        if ( watch.IsDestroyed() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::OnHelloRetry( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( m_answered || DRN_UDP_COOKIE_SIZE != size || DRN_UDP_COOKIE_VERSION != data[ 1 ] )
        return true;

    memcpy( m_cookie, data, DRN_UDP_COOKIE_SIZE );
    m_cookie[ 0 ] = DRN_UDP_COOKIE_ECHO;
    m_haveCookie = true;
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNUdpChannel: " << m_remote.ToString() << " asked for its cookie" );

    COMCORE::CDestructionWatch watch( m_watchedObject );
    if ( m_lastUnanswered.GetDataSize() > 0 )
    {
        m_cookieScratch.SetDataSize( 0 );
        m_cookieScratch.CopyFrom( 0, DRN_UDP_COOKIE_SIZE, m_cookie );
        m_cookieScratch.CopyFrom( DRN_UDP_COOKIE_SIZE, m_lastUnanswered.GetDataSize(), m_lastUnanswered.GetConstBufferPtr() );
        SendRaw( m_cookieScratch.GetConstBufferPtr(), m_cookieScratch.GetDataSize() );
    }
    return !watch.IsDestroyed();
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::OnDatagram( const COMCORE::CIPv4Address& source4, const COMCORE::CIPAddress& source6, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    // the family of the socket was that of the remote address when it was opened
    if ( m_isIPv6 ? ( !source6.IsIPv6() || source6 != m_remoteAddress6 ) : source4 != m_remoteAddress4 )
        return true;

    const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    if ( data.GetDataSize() > 0 && DRN_UDP_HELLO_RETRY == bytes[ 0 ] )
        return OnHelloRetry( bytes, data.GetDataSize() );
    if ( !m_answered && data.GetDataSize() > 0 && ( DRN_PROTOCOL_ID == bytes[ 0 ] || DRN_PROTOCOL_ID_PROTECTED_0 == bytes[ 0 ] || DRN_PROTOCOL_ID_PROTECTED_1 == bytes[ 0 ] ||
                                                 DRN_PROTOCOL_ID_MAC_0 == bytes[ 0 ] || DRN_PROTOCOL_ID_MAC_1 == bytes[ 0 ] || DRN_PROTOCOL_ID_PUBLIC_PLAIN == bytes[ 0 ] ) )
    {
        m_answered = true;
        m_lastUnanswered.Clear();
    }
    return OnPacket( data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannel::OnPacket( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_connected )
        return true;
    m_rxView.LinkTo( data, size );
    return NotifyObservers( PacketReceivedEvent, &m_rxEventData );
}

/*-------------------------------------------------------------------------*/

const CDRNChannelCapabilities&
CDRNUdpChannel::GetCapabilities( void ) const
{GUCEF_TRACE;

    return m_capabilities;
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNUdpChannel::GetRemoteEndpoint( void ) const
{GUCEF_TRACE;

    return m_remote;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNUdpChannel::GetChannelType( void ) const
{GUCEF_TRACE;

    return CDRNEndpoint::ChannelTypeUdp;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNUdpChannel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNUdpChannel";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannel::OnNotify( CORE::CNotifier* notifier                 ,
                          const CORE::CEvent& eventid               ,
                          CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_socket || notifier != m_socket )
        return;

    if ( COMCORE::CUDPSocket::UDPPacketsRecievedEvent == eventid && GUCEF_NULL != eventdata )
    {
        const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& packets = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventdata )->GetData();
        if ( GUCEF_NULL == m_batch )
            return;

        // one datagram: nothing to collect, and nothing is used after it was delivered
        if ( 1 == packets.packetsReceived && !packets.packets.empty() )
        {
            const COMCORE::CUDPSocket::TPacketEntry& entry = packets.packets[ 0 ];
            if ( !entry.dataBuffer.IsNULL() )
                OnDatagram( entry.sourceAddress, entry.sourceIPAddress, entry.dataBuffer.GetData() );
            return;
        }

        // the answers to what is delivered leave together once all of it is
        COMCORE::CDestructionWatch watch( m_watchedObject );
        if ( !m_batch->Begin( m_isIPv6 ? GUCEF_NULL : m_socket, m_isIPv6 ? m_socket : GUCEF_NULL ) || watch.IsDestroyed() )
            return;
        for ( UInt32 i=0; i<packets.packetsReceived && i<packets.packets.size(); ++i )
        {
            const COMCORE::CUDPSocket::TPacketEntry& entry = packets.packets[ i ];
            if ( entry.dataBuffer.IsNULL() )
                continue;
            if ( !OnDatagram( entry.sourceAddress, entry.sourceIPAddress, entry.dataBuffer.GetData() ) || watch.IsDestroyed() )
                return;
            if ( !m_connected )
                return;     // Close() ended the pass
        }
        if ( !m_batch->End() || watch.IsDestroyed() )
            return;
        // also within a pass of the sender: the answers do not wait for that one
        if ( !m_batch->Flush() || watch.IsDestroyed() )
            return;
        if ( 0 != m_batch->GetRefusedCount() )
            TakeRefusals();
    }
    else
    if ( COMCORE::CUDPSocket::UDPSocketErrorEvent == eventid )
    {
        if ( GUCEF_NULL != m_batch )
            m_batch->OnSocketError();
        if ( m_connected )
        {
            CDRNChannelErrorEventData errorData( "udp socket error" );
            NotifyObservers( ChannelErrorEvent, &errorData );
        }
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
