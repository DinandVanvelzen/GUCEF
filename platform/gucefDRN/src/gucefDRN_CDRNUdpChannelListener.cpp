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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#include "gucefDRN_CDRNSecurityPolicy.h"
#define GUCEF_DRN_CDRNSECURITYPOLICY_H
#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_DRN_CDRNUDPCHANNEL_H
#include "gucefDRN_CDRNUdpChannel.h"
#define GUCEF_DRN_CDRNUDPCHANNEL_H
#endif /* GUCEF_DRN_CDRNUDPCHANNEL_H ? */

#include "gucefDRN_CDRNUdpChannelListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------*/

static bool
IsDigitsAndDots( const CORE::CString& text )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    for ( size_t i=0; '\0' != chars[ i ]; ++i )
    {
        if ( '.' != chars[ i ] && ( chars[ i ] < '0' || chars[ i ] > '9' ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNUdpChannelListener::CDRNUdpChannelListener( void )
    : CIDRNChannelListener()
    , m_socket( GUCEF_NULL )
    , m_socket6( GUCEF_NULL )
    , m_useSocket( false )
    , m_useSocket6( false )
    , m_batch()
    , m_pulseGenerator()
    , m_listenEndpoint()
    , m_maxPacketSize( DRN_DEFAULT_DATAGRAM_SIZE )
    , m_channels4()
    , m_channels6()
    , m_lastSource4()
    , m_lastChannel4( GUCEF_NULL )
    , m_lastSource6()
    , m_lastChannel6( GUCEF_NULL )
    , m_statelessCookies( true )
    , m_cookieRetries( 0 )
    , m_invalidCookies( 0 )
    , m_foreignFamily( 0 )
{GUCEF_TRACE;

    memset( m_cookieSecret, 0, sizeof( m_cookieSecret ) );
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannelListener::~CDRNUdpChannelListener()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
    StopListening();

    // the channels that are still around lose their socket
    TChannelMapIPv4 channels4;
    TChannelMapIPv6 channels6;
    channels4.swap( m_channels4 );
    channels6.swap( m_channels6 );
    m_lastChannel4 = GUCEF_NULL;
    m_lastChannel6 = GUCEF_NULL;
    for ( TChannelMapIPv4::iterator i = channels4.begin(); i != channels4.end(); ++i )
        (*i).second->OnListenerGone();
    for ( TChannelMapIPv6::iterator i = channels6.begin(); i != channels6.end(); ++i )
        (*i).second->OnListenerGone();

    GUCEF_DELETE m_socket6;
    m_socket6 = GUCEF_NULL;
    GUCEF_DELETE m_socket;
    m_socket = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNUdpChannelListener::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::Listen( const CDRNEndpoint& local )
{GUCEF_TRACE;

    // what waits of an earlier listen leaves first: an observer of an error of that can destroy this object
    COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );
    StopListening();
    if ( watch.IsDestroyed() )
        return false;

    UInt16 port = local.GetPort();
    if ( 0 == port )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: The listen endpoint needs a port: " << local.ToString() );
        return false;
    }

    if ( m_pulseGenerator.IsNULL() )
        m_pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();

    m_maxPacketSize = CDRNUdpChannel::GetDatagramSize( local );
    m_listenEndpoint = local;

    // a fresh cookie secret per Listen(): without randomness the cookies would be guessable, so no listening
    if ( m_statelessCookies && !CORE::CRandom::GetRandomBytes( m_cookieSecret, sizeof( m_cookieSecret ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DRNUdpChannelListener: No randomness for the cookie secret, not listening on " << local.ToString() );
        return false;
    }
    if ( !m_batch.Prepare() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: No memory for the send buffer, not listening on " << local.ToString() );
        return false;
    }

    const UInt32 receiveBufferSize = local.GetParams().GetValueAlways( "receiveBuffer", CORE::CVariant( DefaultReceiveBufferSize ) ).AsUInt32( DefaultReceiveBufferSize );
    if ( !OpenSockets( local, port, receiveBufferSize ) )
    {
        if ( watch.IsDestroyed() )
            return false;
        StopListening();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: Failed to listen on " << local.ToString() );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNUdpChannelListener: Listening on " << local.ToString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::Open( COMCORE::CUDPSocket*& socket, const COMCORE::CIPAddress& address, UInt32 receiveBufferSize )
{GUCEF_TRACE;

    if ( GUCEF_NULL == socket )
    {
        socket = GUCEF_NEW COMCORE::CUDPSocket( m_pulseGenerator, false );
        SubscribeTo( socket );
    }
    socket->SetDontFragment( false );
    socket->SetOsLevelSocketSendBufferSize( CDRNUdpSendBatch::SocketSendBufferSize );
    if ( 0 != receiveBufferSize )
        socket->SetOsLevelSocketReceiveBufferSize( receiveBufferSize );
    // a socket which cannot be opened tells of it, and an observer of the listener's error can destroy this object
    COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );
    const bool isOpened = socket->Open( address );
    if ( watch.IsDestroyed() )
        return false;
    if ( !isOpened )
    {
        // no later attempts for what never worked
        socket->Close();
        return false;
    }
    socket->SetAutoReOpenOnError( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::OpenSockets( const CDRNEndpoint& local, UInt16 port, UInt32 receiveBufferSize )
{GUCEF_TRACE;

    m_useSocket = false;
    m_useSocket6 = false;

    // no member is used anymore once an observer of an error of a socket destroyed this object
    COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );

    // a bind address opens its family only
    const CORE::CString bindAddress = local.GetParams().GetValueAlways( "bindAddress" ).AsString( CORE::CString::Empty, true );
    if ( !bindAddress.IsNULLOrEmpty() )
    {
        COMCORE::CIPAddress address;
        if ( !address.FromString( bindAddress ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: The bind address \"" << bindAddress << "\" is not an IP address: " << local.ToString() );
            return false;
        }
        address.SetPortInHostByteOrder( port );
        const bool isOpened = Open( address.IsIPv6() ? m_socket6 : m_socket, address, receiveBufferSize );
        if ( watch.IsDestroyed() )
            return false;
        ( address.IsIPv6() ? m_useSocket6 : m_useSocket ) = isOpened;
        return isOpened;
    }

    // a host is what is bound, and nothing else
    const CORE::CString host = local.GetHost();
    if ( !host.IsNULLOrEmpty() )
    {
        COMCORE::CIPAddress address;
        bool isKnown = true;
        if ( host.HasChar( ':', true ) >= 0 )
        {
            isKnown = address.FromString( "[" + host + "]:" + CORE::UInt16ToString( port ) );
        }
        else
        if ( host.Equals( "localhost", false ) )
        {
            // this machine only
            address = COMCORE::CIPAddress::GetLoopback( COMCORE::CIPAddress::FamilyIPv4, port );
        }
        else
        if ( address.FromString( host ) )
        {
            address.SetPortInHostByteOrder( port );
        }
        else
        if ( IsDigitsAndDots( host ) )
        {
            // meant as an address: nothing else is bound in its place
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: The host \"" << host << "\" is not an IP address, not listening: " << local.ToString() );
            return false;
        }
        else
        {
            // no name is looked up: it stands for every interface of IPv4
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: The host \"" << host << "\" is not an IP address, every IPv4 interface is listened on. Name the address with the parameter bindAddress: " << local.ToString() );
            address = COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4, port );
        }
        bool opened = false;
        if ( isKnown )
        {
            opened = Open( address.IsIPv6() ? m_socket6 : m_socket, address, receiveBufferSize );
            if ( watch.IsDestroyed() )
                return false;
            ( address.IsIPv6() ? m_useSocket6 : m_useSocket ) = opened;
        }
        if ( !opened )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: The host \"" << host << "\" cannot be bound, a listener whose host is not an address of this machine needs the parameter bindAddress: " << local.ToString() );
        }
        return opened;
    }

    const bool isOpened = Open( m_socket, COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4, port ), receiveBufferSize );
    if ( watch.IsDestroyed() )
        return false;
    m_useSocket = isOpened;
    if ( !m_useSocket )
        return false;
    if ( !local.GetParams().GetValueAlways( "ipv6", CORE::CVariant( true ) ).AsBool( true ) )
        return true;
    if ( COMCORE::CSocket::IsIPv6Available() )
    {
        const bool isOpened6 = Open( m_socket6, COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv6, port ), receiveBufferSize );
        if ( watch.IsDestroyed() )
            return false;
        m_useSocket6 = isOpened6;
    }
    if ( !m_useSocket6 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNUdpChannelListener: IPv6 cannot be listened on, listening for IPv4: " << local.ToString() );
        return true;
    }

    // one wait for both
    m_socket->SetPulseCompanion( m_socket6 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::SetDontFragment( bool isIPv6, bool dontFragment )
{GUCEF_TRACE;

    COMCORE::CUDPSocket* socket = isIPv6 ? GetIPv6Socket() : ( m_useSocket ? m_socket : GUCEF_NULL );
    if ( GUCEF_NULL != socket )
        socket->SetDontFragment( dontFragment );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::StopListening( void )
{GUCEF_TRACE;

    // what waits leaves first; from within a flush the rest is dropped
    COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );
    if ( !m_batch.Flush() || watch.IsDestroyed() )
        return;
    m_batch.Reset();

    if ( GUCEF_NULL != m_socket )
    {
        m_socket->SetPulseCompanion( GUCEF_NULL );
        m_socket->SetAutoReOpenOnError( false );
        m_socket->Close();
    }
    if ( watch.IsDestroyed() )
        return;
    if ( GUCEF_NULL != m_socket6 )
    {
        m_socket6->SetAutoReOpenOnError( false );
        m_socket6->Close();
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::IsListening( void ) const
{GUCEF_TRACE;

    return ( m_useSocket && m_socket->IsActive() ) ||
           ( m_useSocket6 && m_socket6->IsActive() );
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNUdpChannelListener::GetListenEndpoint( void ) const
{GUCEF_TRACE;

    return m_listenEndpoint;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::ApplySecurityPolicy( const CDRNSecurityPolicy& policy )
{GUCEF_TRACE;

    m_statelessCookies = policy.m_statelessCookies;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::SetStatelessCookies( bool enabled )
{GUCEF_TRACE;

    m_statelessCookies = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::IsUsingStatelessCookies( void ) const
{GUCEF_TRACE;

    return m_statelessCookies;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetCookieRetryCount( void ) const
{GUCEF_TRACE;

    return m_cookieRetries;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetInvalidCookieCount( void ) const
{GUCEF_TRACE;

    return m_invalidCookies;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::MakeCookieMac( const COMCORE::CIPv4Address& source, UInt32 window, UInt8* mac ) const
{GUCEF_TRACE;

    const UInt32 address = source.GetAddress();
    MakeCookieMac( (UInt8) COMCORE::CIPAddress::FamilyIPv4, &address, sizeof( address ), 0, source.GetPortInHostByteOrder(), window, mac );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::MakeCookieMac( const COMCORE::CIPAddress& source, UInt32 window, UInt8* mac ) const
{GUCEF_TRACE;

    MakeCookieMac( (UInt8) COMCORE::CIPAddress::FamilyIPv6, source.GetIPv6Address().GetBytes(), 16, source.GetScopeId(), source.GetPortInHostByteOrder(), window, mac );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::MakeCookieMac( UInt8 family, const void* address, UInt32 addressSize, UInt32 scope, UInt16 port, UInt32 window, UInt8* mac ) const
{GUCEF_TRACE;

    // family, address, scope, port and time window
    UInt8 input[ 1 + 16 + 4 + 2 + 4 ];
    memset( input, 0, sizeof( input ) );
    input[ 0 ] = family;
    memcpy( input + 1, address, addressSize );
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    memcpy( input + 17, &scope, 4 );
    memcpy( input + 21, &port, 2 );
    memcpy( input + 23, &window, 4 );
    #else
    input[ 17 ] = (UInt8) scope;
    input[ 18 ] = (UInt8) ( scope >> 8 );
    input[ 19 ] = (UInt8) ( scope >> 16 );
    input[ 20 ] = (UInt8) ( scope >> 24 );
    input[ 21 ] = (UInt8) port;
    input[ 22 ] = (UInt8) ( port >> 8 );
    input[ 23 ] = (UInt8) window;
    input[ 24 ] = (UInt8) ( window >> 8 );
    input[ 25 ] = (UInt8) ( window >> 16 );
    input[ 26 ] = (UInt8) ( window >> 24 );
    #endif
    UInt8 full[ CORE::CSha256::DigestSize ];
    CORE::CHmacSha256::Mac( m_cookieSecret, sizeof( m_cookieSecret ), input, sizeof( input ), full );
    memcpy( mac, full, DRN_UDP_COOKIE_MAC_SIZE );
}

/*-------------------------------------------------------------------------*/

template < class TAddress >
bool
CDRNUdpChannelListener::IsCookieValid( const TAddress& source, const UInt8* cookie, UInt32 size ) const
{GUCEF_TRACE;

    if ( size < DRN_UDP_COOKIE_SIZE || DRN_UDP_COOKIE_ECHO != cookie[ 0 ] || DRN_UDP_COOKIE_VERSION != cookie[ 1 ] )
        return false;

    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    UInt32 window = 0;
    memcpy( &window, cookie + 2, 4 );
    #else
    UInt32 window = (UInt32) cookie[ 2 ] | ( (UInt32) cookie[ 3 ] << 8 ) | ( (UInt32) cookie[ 4 ] << 16 ) | ( (UInt32) cookie[ 5 ] << 24 );
    #endif
    UInt32 now = (UInt32) ( CDRNClock::NowInMilliseconds() / DRN_UDP_COOKIE_WINDOW_MS );
    if ( window != now && window + 1 != now )
        return false;

    UInt8 mac[ DRN_UDP_COOKIE_MAC_SIZE ];
    MakeCookieMac( source, window, mac );
    return CORE::CSha256::ConstantTimeEquals( mac, cookie + 6, DRN_UDP_COOKIE_MAC_SIZE );
}

/*-------------------------------------------------------------------------*/

template < class TAddress >
void
CDRNUdpChannelListener::SendHelloRetry( const TAddress& source )
{GUCEF_TRACE;

    UInt32 window = (UInt32) ( CDRNClock::NowInMilliseconds() / DRN_UDP_COOKIE_WINDOW_MS );
    UInt8 retry[ DRN_UDP_COOKIE_SIZE ];
    retry[ 0 ] = DRN_UDP_HELLO_RETRY;
    retry[ 1 ] = DRN_UDP_COOKIE_VERSION;
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    memcpy( retry + 2, &window, 4 );
    #else
    retry[ 2 ] = (UInt8) window;
    retry[ 3 ] = (UInt8) ( window >> 8 );
    retry[ 4 ] = (UInt8) ( window >> 16 );
    retry[ 5 ] = (UInt8) ( window >> 24 );
    #endif
    MakeCookieMac( source, window, retry + 6 );
    ++m_cookieRetries;
    SendTo( source, retry, sizeof( retry ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNUdpChannelListener::GetChannelType( void ) const
{GUCEF_TRACE;

    return CDRNEndpoint::ChannelTypeUdp;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNUdpChannelListener::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNUdpChannelListener";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetChannelCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_channels4.size() + m_channels6.size() );
}

/*-------------------------------------------------------------------------*/

COMCORE::CUDPSocket*
CDRNUdpChannelListener::GetSocket( void ) const
{GUCEF_TRACE;

    return !m_useSocket && m_useSocket6 ? m_socket6 : m_socket;
}

/*-------------------------------------------------------------------------*/

COMCORE::CUDPSocket*
CDRNUdpChannelListener::GetIPv6Socket( void ) const
{GUCEF_TRACE;

    return m_useSocket6 ? m_socket6 : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetSendFailureCount( void ) const
{GUCEF_TRACE;

    return m_batch.GetFailedCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetSendCallCount( void ) const
{GUCEF_TRACE;

    return m_batch.GetSendCallCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUdpChannelListener::GetForeignFamilyCount( void ) const
{GUCEF_TRACE;

    return m_foreignFamily;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::SendTo( const COMCORE::CIPv4Address& remote, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_useSocket )
        return false;
    const CDRNUdpSendBatch::TSendResult result = m_batch.Send( *m_socket, remote, data, size );
    if ( CDRNUdpSendBatch::SendResultFailed == result )
        return false;   // an observer of the error can have done anything with this listener
    if ( 0 != m_batch.GetRefusedCount() )
        TakeRefusals();
    return CDRNUdpSendBatch::SendResultSent == result;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUdpChannelListener::SendTo( const COMCORE::CIPAddress& remote, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( !m_useSocket6 )
        return false;
    const CDRNUdpSendBatch::TSendResult result = m_batch.Send( *m_socket6, remote, data, size );
    if ( CDRNUdpSendBatch::SendResultFailed == result )
        return false;
    if ( 0 != m_batch.GetRefusedCount() )
        TakeRefusals();
    return CDRNUdpSendBatch::SendResultSent == result;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::TakeRefusals( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_batch.GetRefusedCount(); ++i )
    {
        const COMCORE::CIPAddress& destination = m_batch.GetRefusedDestination( i );
        CDRNUdpChannel* channel = destination.IsIPv4() ? FindChannel( destination.GetIPv4Address() ) : FindChannel( destination );
        if ( GUCEF_NULL != channel )
            channel->OnDatagramRefused( m_batch.GetRefusedSize( i ) );
    }
    m_batch.ClearRefused();
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::BeginSendBatch( void )
{GUCEF_TRACE;

    m_batch.Begin( m_useSocket ? m_socket : GUCEF_NULL, GetIPv6Socket() );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::EndSendBatch( void )
{GUCEF_TRACE;

    COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );
    if ( m_batch.End() && !watch.IsDestroyed() && 0 != m_batch.GetRefusedCount() )
        TakeRefusals();
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel*
CDRNUdpChannelListener::FindChannel( const COMCORE::CIPv4Address& remote )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_lastChannel4 && remote == m_lastSource4 )
        return m_lastChannel4;
    TChannelMapIPv4::iterator i = m_channels4.find( remote );
    if ( i == m_channels4.end() )
        return GUCEF_NULL;
    m_lastSource4 = remote;
    m_lastChannel4 = (*i).second;
    return m_lastChannel4;
}

/*-------------------------------------------------------------------------*/

CDRNUdpChannel*
CDRNUdpChannelListener::FindChannel( const COMCORE::CIPAddress& remote )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_lastChannel6 && remote == m_lastSource6 )
        return m_lastChannel6;
    TChannelMapIPv6::iterator i = m_channels6.find( remote );
    if ( i == m_channels6.end() )
        return GUCEF_NULL;
    m_lastSource6 = remote;
    m_lastChannel6 = (*i).second;
    return m_lastChannel6;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::AddChannel( const COMCORE::CIPv4Address& remote, CDRNUdpChannel* channel )
{GUCEF_TRACE;

    m_channels4[ remote ] = channel;
    m_lastSource4 = remote;
    m_lastChannel4 = channel;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::AddChannel( const COMCORE::CIPAddress& remote, CDRNUdpChannel* channel )
{GUCEF_TRACE;

    m_channels6[ remote ] = channel;
    m_lastSource6 = remote;
    m_lastChannel6 = channel;
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::OnChannelClosed( CDRNUdpChannel* channel )
{GUCEF_TRACE;

    if ( channel->m_isIPv6 )
    {
        if ( m_lastChannel6 == channel )
            m_lastChannel6 = GUCEF_NULL;
        TChannelMapIPv6::iterator i = m_channels6.find( channel->m_remoteAddress6 );
        if ( i != m_channels6.end() && (*i).second == channel )
            m_channels6.erase( i );
    }
    else
    {
        if ( m_lastChannel4 == channel )
            m_lastChannel4 = GUCEF_NULL;
        TChannelMapIPv4::iterator i = m_channels4.find( channel->m_remoteAddress4 );
        if ( i != m_channels4.end() && (*i).second == channel )
            m_channels4.erase( i );
    }
}

/*-------------------------------------------------------------------------*/

template < class TAddress >
void
CDRNUdpChannelListener::OnDatagram( const TAddress& source, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    UInt32 size = data.GetDataSize();
    if ( 0 == size || GUCEF_NULL == bytes )
        return;

    CDRNUdpChannel* channel = FindChannel( source );
    if ( GUCEF_NULL != channel )
    {
        // the connecting side keeps the cookie in front until it hears from us
        if ( DRN_UDP_COOKIE_ECHO == bytes[ 0 ] )
        {
            if ( size > DRN_UDP_COOKIE_SIZE )
                channel->OnPacket( bytes + DRN_UDP_COOKIE_SIZE, size - DRN_UDP_COOKIE_SIZE );
            return;
        }
        channel->OnPacket( bytes, size );
        return;
    }

    if ( !m_statelessCookies )
    {
        // a new peer, only for something that looks like a DRN packet
        if ( DRN_PROTOCOL_ID == bytes[ 0 ] )
            AcceptChannel( source, bytes, size );
        return;
    }

    // stateless: a DRN packet of an unknown address gets a cookie, no more than it sent
    if ( DRN_PROTOCOL_ID == bytes[ 0 ] )
    {
        if ( size >= DRN_UDP_COOKIE_SIZE )
            SendHelloRetry( source );
        return;
    }

    // only the address that got the cookie can send it back
    if ( DRN_UDP_COOKIE_ECHO == bytes[ 0 ] )
    {
        if ( size <= DRN_UDP_COOKIE_SIZE || DRN_PROTOCOL_ID != bytes[ DRN_UDP_COOKIE_SIZE ] || !IsCookieValid( source, bytes, size ) )
        {
            ++m_invalidCookies;
            return;
        }
        AcceptChannel( source, bytes + DRN_UDP_COOKIE_SIZE, size - DRN_UDP_COOKIE_SIZE );
    }
}

/*-------------------------------------------------------------------------*/

template < class TPacketEntry >
void
CDRNUdpChannelListener::OnPacketEntry( bool isIPv6, const TPacketEntry& entry )
{GUCEF_TRACE;

    if ( entry.dataBuffer.IsNULL() )
        return;
    if ( !isIPv6 )
    {
        OnDatagram( entry.sourceAddress, entry.dataBuffer.GetData() );
    }
    else
    if ( entry.sourceIPAddress.IsIPv6() )
    {
        OnDatagram( entry.sourceIPAddress, entry.dataBuffer.GetData() );
    }
    else
    {
        ++m_foreignFamily;
    }
}

/*-------------------------------------------------------------------------*/

template < class TAddress >
void
CDRNUdpChannelListener::AcceptChannel( const TAddress& source, const UInt8* packet, UInt32 packetSize )
{GUCEF_TRACE;

    CDRNUdpChannel* newChannel = GUCEF_NEW CDRNUdpChannel( this, source, m_pulseGenerator, m_maxPacketSize );
    CIDRNChannelPtr channelPtr( newChannel );
    AddChannel( source, newChannel );

    CDRNChannelEventData channelData( channelPtr );
    if ( !NotifyObservers( ChannelAcceptedEvent, &channelData ) )
        return;

    // the first datagram goes to whoever took the channel, if nobody did it is closed when the pointer goes
    if ( newChannel->IsConnected() )
        newChannel->OnPacket( packet, packetSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNUdpChannelListener::OnNotify( CORE::CNotifier* notifier                 ,
                                  const CORE::CEvent& eventid               ,
                                  CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( GUCEF_NULL == notifier || ( notifier != m_socket && notifier != m_socket6 ) )
        return;

    if ( COMCORE::CUDPSocket::UDPPacketsRecievedEvent == eventid && GUCEF_NULL != eventdata )
    {
        const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& packets = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventdata )->GetData();
        const bool isIPv6 = notifier == m_socket6;

        // one datagram: nothing to collect, and nothing is used after it was delivered
        if ( 1 == packets.packetsReceived && !packets.packets.empty() )
        {
            OnPacketEntry( isIPv6, packets.packets[ 0 ] );
            return;
        }

        // the answers to what is delivered leave together once all of it is
        COMCORE::CDestructionWatch watch( m_batch.GetWatchedObject() );
        if ( !m_batch.Begin( m_useSocket ? m_socket : GUCEF_NULL, GetIPv6Socket() ) || watch.IsDestroyed() )
            return;
        for ( UInt32 i=0; i<packets.packetsReceived && i<packets.packets.size(); ++i )
        {
            OnPacketEntry( isIPv6, packets.packets[ i ] );
            if ( watch.IsDestroyed() )
                return;
        }

        if ( !m_batch.End() || watch.IsDestroyed() )
            return;
        // also within a pass of a sender: the answers do not wait for that one
        if ( !m_batch.Flush() || watch.IsDestroyed() )
            return;
        if ( 0 != m_batch.GetRefusedCount() )
            TakeRefusals();
    }
    else
    if ( COMCORE::CUDPSocket::UDPSocketErrorEvent == eventid )
    {
        m_batch.OnSocketError();
        CDRNChannelErrorEventData errorData( "udp socket error" );
        NotifyObservers( ListenerErrorEvent, &errorData );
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
