/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #define __APPLE_USE_RFC_3542      /* makes IPV6_DONTFRAG visible */
#endif

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_COMCORE_CDNSRESOLVER_H
#include "gucefCOMCORE_CDnsResolver.h"
#define GUCEF_COMCORE_CDNSRESOLVER_H
#endif /* GUCEF_COMCORE_CDNSRESOLVER_H ? */

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CCOM_H
#include "CCom.h"
#define GUCEF_COMCORE_CCOM_H
#endif /* GUCEF_COMCORE_CCOM_H ? */

#include "CUDPSocket.h"

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#include "gucefCOMCORE_CUdpDatagram.h"
#define GUCEF_COMCORE_CUDPDATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */

#ifndef GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#include "gucefCOMCORE_CUdpIPv4Datagram.h"
#define GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPIPV4DATAGRAM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

  #include <netinet/udp.h>

  #ifndef SOL_UDP
    #define SOL_UDP 17
  #endif
  #ifndef UDP_SEGMENT
    #define UDP_SEGMENT 103
  #endif

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CUDPSocket::UDPSocketErrorEvent = "GUCEF::COMCORE::CUDPSocket::UDPSocketErrorEvent";
const CORE::CEvent CUDPSocket::UDPSocketClosingEvent = "GUCEF::COMCORE::CUDPSocket::UDPSocketClosingEvent";
const CORE::CEvent CUDPSocket::UDPSocketClosedEvent = "GUCEF::COMCORE::CUDPSocket::UDPSocketClosedEvent";
const CORE::CEvent CUDPSocket::UDPSocketOpenedEvent = "GUCEF::COMCORE::CUDPSocket::UDPSocketOpenedEvent";
const CORE::CEvent CUDPSocket::UDPPacketsRecievedEvent = "GUCEF::COMCORE::CUDPSocket::UDPPacketsRecievedEvent";

#define GUCEF_PULSE_UPDATE_INTERVAL                         25     // We use 25 as the magic number to allow for some real yielding
#define GUCEF_DEFAULT_NR_OF_RECEIVE_PACKET_BUFFERS          10     // default nr of packets we can process per pulse and/or can grab in bulk from the OS layer
#define GUCEF_DEFAULT_UDP_RECEIVE_PACKET_BUFFER_SIZE        9216   // Set a default buffer size large enough to handle Jumbo frames
#define GUCEF_DEFAULT_UDP_OS_LEVEL_RECEIVE_BUFFER_SIZE      65535  // Set the default OS level buffer a little more generous then historical defaults
#define GUCEF_UDP_REOPEN_PAUSE_IN_MS                        1000   // between attempts to open a socket again which an error closed

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
  #define GUCEF_UDP_SEND_MESSAGES_PER_CALL                  64     // messages handed to sendmmsg() at once
  #define GUCEF_UDP_SEND_DATAGRAMS_PER_CALL                 512    // datagrams in those messages
  #define GUCEF_UDP_MAX_SEGMENTS                            64     // segments of one message every kernel with segmentation takes
  #define GUCEF_UDP_MAX_SEGMENTED_BYTES                     65507  // payload of one message before it is cut up
#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #define GUCEF_UDP_EMSGSIZE                                WSAEMSGSIZE
#else
  #define GUCEF_UDP_EMSGSIZE                                EMSGSIZE
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Forward declarations of types used
 */
struct CUDPSocket::SUDPSockData
{
    SOCKET sockid;
    int socketFamily;               /* AF_INET or AF_INET6, 0 while the socket was never opened */
    struct timeval timeout;         /* timeout for blocking operations */

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    std::vector< struct mmsghdr > msgs;
    std::vector< struct iovec > iovecs;
    GUCEF::vector< TSocketAddress > sourceAddresses;    /* where recvmmsg() writes the sender of each packet */
    #endif
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CUDPSocket::CUDPSocket( const CORE::PulseGeneratorPtr& pulseGenerator ,
                        bool blocking                                 )
    : CSocket()
    , m_autoReopenOnError( false )
    , _blocking( blocking )
    , _data( GUCEF_NULL )
    , m_hostAddress()
    , m_localAddress()
    , m_destructionWatches()
    , m_underlyingReceiveBuffer()
    , m_receiveBuffers()
    , m_udpPacketsReceivedEventData()
    , m_maxRecievedDataBufferSize( GUCEF_DEFAULT_UDP_RECEIVE_PACKET_BUFFER_SIZE )
    , m_pulseGenerator( pulseGenerator )
    , m_maxUpdatesPerCycle( 100 )
    , m_allowMulticastLoopback( false )
    , m_multicastTTL( 8 )
    , m_allowBroadcast( false )
    , m_osLevelSocketReceiveBufferSize( GUCEF_DEFAULT_UDP_OS_LEVEL_RECEIVE_BUFFER_SIZE )
    , m_osLevelSocketSendBufferSize( 0 )
    , m_dontFragment( false )
    , m_isDontFragmentFailed( false )
    , m_isReopenPending( false )
    , m_closeRequests( 0 )
    , m_closesInProgress( 0 )
    , m_openLock()
    , m_lastReopenAttempt( 0 )
    , m_useSegmentationOffload( true )
    , m_useBatchedSystemCalls( true )
    , m_segmentationRefused( false )
    , m_nrOfDatagramsSentSegmented( 0 )
    , m_bytesReceived( 0 )
    , m_bytesTransmitted( 0 )
    , m_nrOfDataReceivedEvents( 0 )
    , m_nrOfDataSentEvents( 0 )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_pulseLeader( GUCEF_NULL )
    , m_companion( GUCEF_NULL )
    , m_isCompanionWaited( false )
    , m_isCompanionReady( false )
{GUCEF_TRACE;

    RegisterEvents();

    _data = GUCEF_NEW TUDPSockData;
    memset( _data, 0, sizeof( TUDPSockData ) );

    SetNrOfReceiveBuffers( GUCEF_DEFAULT_NR_OF_RECEIVE_PACKET_BUFFERS, GUCEF_DEFAULT_UDP_RECEIVE_PACKET_BUFFER_SIZE );

    RegisterEventHandlers();
}

/*-------------------------------------------------------------------------*/

CUDPSocket::CUDPSocket( bool blocking )
    : CSocket()
    , m_autoReopenOnError( false )
    , _blocking( blocking )
    , _data( GUCEF_NULL )
    , m_hostAddress()
    , m_localAddress()
    , m_destructionWatches()
    , m_underlyingReceiveBuffer()
    , m_receiveBuffers()
    , m_udpPacketsReceivedEventData()
    , m_maxRecievedDataBufferSize( GUCEF_DEFAULT_UDP_RECEIVE_PACKET_BUFFER_SIZE )
    , m_pulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_maxUpdatesPerCycle( 100 )
    , m_allowMulticastLoopback( false )
    , m_multicastTTL( 8 )
    , m_allowBroadcast( false )
    , m_osLevelSocketReceiveBufferSize( GUCEF_DEFAULT_UDP_OS_LEVEL_RECEIVE_BUFFER_SIZE )
    , m_osLevelSocketSendBufferSize( 0 )
    , m_dontFragment( false )
    , m_isDontFragmentFailed( false )
    , m_isReopenPending( false )
    , m_closeRequests( 0 )
    , m_closesInProgress( 0 )
    , m_openLock()
    , m_lastReopenAttempt( 0 )
    , m_useSegmentationOffload( true )
    , m_useBatchedSystemCalls( true )
    , m_segmentationRefused( false )
    , m_nrOfDatagramsSentSegmented( 0 )
    , m_bytesReceived( 0 )
    , m_bytesTransmitted( 0 )
    , m_nrOfDataReceivedEvents( 0 )
    , m_nrOfDataSentEvents( 0 )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_pulseLeader( GUCEF_NULL )
    , m_companion( GUCEF_NULL )
    , m_isCompanionWaited( false )
    , m_isCompanionReady( false )
{GUCEF_TRACE;

    RegisterEvents();

    _data = GUCEF_NEW TUDPSockData;
    memset( _data, 0, sizeof( TUDPSockData ) );

    SetNrOfReceiveBuffers( GUCEF_DEFAULT_NR_OF_RECEIVE_PACKET_BUFFERS, GUCEF_DEFAULT_UDP_RECEIVE_PACKET_BUFFER_SIZE );

    RegisterEventHandlers();
}

/*-------------------------------------------------------------------------*/

CUDPSocket::~CUDPSocket()
{GUCEF_TRACE;

    m_destructionWatches.SignalDestruction();

    if ( GUCEF_NULL != m_pulseLeader )
        m_pulseLeader->m_companion = GUCEF_NULL;
    m_pulseLeader = GUCEF_NULL;
    SetPulseCompanion( GUCEF_NULL );

    Close( false );

    GUCEF_DELETE _data;
    _data = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::RegisterEvents( void )
{GUCEF_TRACE;

    UDPSocketErrorEvent.Initialize();
    UDPSocketClosingEvent.Initialize();
    UDPSocketClosedEvent.Initialize();
    UDPSocketOpenedEvent.Initialize();
    UDPPacketsRecievedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::RegisterEventHandlers( void )
{GUCEF_TRACE;

    UnsubscribeFrom( m_pulseGenerator.GetPointerAlways() );
    if ( GUCEF_NULL != m_pulseLeader )
        return;
    TEventCallback callback( this, &CUDPSocket::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetPulseCompanion( CUDPSocket* companion )
{GUCEF_TRACE;

    if ( companion == m_companion )
        return true;
    // one leader and one companion: no socket is both, which also rules out a circle
    if ( GUCEF_NULL != companion && ( companion == this || GUCEF_NULL != m_pulseLeader || GUCEF_NULL != companion->m_companion ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "): A socket which leads or follows already cannot take this companion" );
        return false;
    }
    if ( GUCEF_NULL != m_companion )
    {
        CUDPSocket* former = m_companion;
        m_companion = GUCEF_NULL;
        former->m_pulseLeader = GUCEF_NULL;
        former->RegisterEventHandlers();
    }
    if ( GUCEF_NULL != companion )
    {
        if ( GUCEF_NULL != companion->m_pulseLeader )
            companion->m_pulseLeader->m_companion = GUCEF_NULL;
        companion->m_pulseLeader = this;
        companion->RegisterEventHandlers();
        m_companion = companion;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetPulseGenerator( CORE::PulseGeneratorPtr newPulseGenerator )
{GUCEF_TRACE;

    // the pulses of the old pulse generator must not reach the socket any more: it may be driven by another thread
    UnsubscribeFrom( m_pulseGenerator.GetPointerAlways() );
    m_pulseGenerator = newPulseGenerator;
    RegisterEventHandlers();

    // an open socket wakes the new pulse generator from now on
    if ( 0 != m_readinessId )
    {
        RegisterForReadinessWake();
        ArmReadinessWake();
    }
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetNrOfReceiveBuffers( UInt32 nrOfReceiveBuffers ,
                                   UInt32 newBufferSize      )
{GUCEF_TRACE;

    // Having multiple receive buffers is not supported for blocking sockets at the moment
    if ( _blocking && nrOfReceiveBuffers > 1 )
        return false;

    if ( 0 == nrOfReceiveBuffers )
    {
        nrOfReceiveBuffers = 1;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "):SetNrOfReceiveBuffers: Attempt to set nrOfReceiveBuffers to 0, this is not allowed. Forcing to 1" );
    }

    // The logical receive buffers and the packet entries are views on the underlying receive buffer.
    // Resizing the underlying buffer can move its memory, so drop every view first: resizing a vector
    // of views afterwards would copy them and with that read memory which was already released
    UInt32 oldNrOfReceiveBuffers = (UInt32) m_receiveBuffers.size();
    UInt32 oldBufferSize = m_maxRecievedDataBufferSize;
    TUdpPacketsRecievedEventData& infoStruct = m_udpPacketsReceivedEventData.GetData();
    infoStruct.packets.clear();
    infoStruct.packetsReceived = 0;
    m_receiveBuffers.clear();

    if ( !m_underlyingReceiveBuffer.SetBufferSize( nrOfReceiveBuffers * newBufferSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "):SetNrOfReceiveBuffers: Failed to allocate enough memory for " + CORE::UInt32ToString( nrOfReceiveBuffers ) +
            " receive buffers with each buffer having a size of " + CORE::UInt32ToString( newBufferSize ) + " bytes."
            " Total required bytes for underlying buffer in bytes = " + CORE::UInt32ToString( nrOfReceiveBuffers * newBufferSize ) );

        // A failed resize leaves the underlying buffer as it was, so the previous views are still valid
        LinkReceiveBuffers( oldNrOfReceiveBuffers, oldBufferSize );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "):SetNrOfReceiveBuffers: Successfully allocated enough memory for " + CORE::UInt32ToString( nrOfReceiveBuffers ) +
        " receive buffers with each buffer having a size of " + CORE::UInt32ToString( newBufferSize ) + " bytes."
        " Total required bytes for underlying buffer in bytes = " + CORE::UInt32ToString( nrOfReceiveBuffers * newBufferSize ) );

    m_maxRecievedDataBufferSize = newBufferSize;
    LinkReceiveBuffers( nrOfReceiveBuffers, newBufferSize );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::LinkReceiveBuffers( UInt32 nrOfReceiveBuffers, UInt32 bufferSize )
{GUCEF_TRACE;

    TUdpPacketsRecievedEventData& infoStruct = m_udpPacketsReceivedEventData.GetData();
    infoStruct.packets.clear();
    infoStruct.packets.resize( nrOfReceiveBuffers );
    infoStruct.packetsReceived = 0;

    m_receiveBuffers.clear();
    m_receiveBuffers.resize( nrOfReceiveBuffers );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    _data->msgs.resize( nrOfReceiveBuffers );
    _data->iovecs.resize( nrOfReceiveBuffers );
    _data->sourceAddresses.resize( nrOfReceiveBuffers );
    #endif

    for ( UInt32 i=0; i<nrOfReceiveBuffers; ++i )
    {
        CORE::CDynamicBuffer& linkedBuffer = m_receiveBuffers[ i ];
        linkedBuffer.LinkTo( m_underlyingReceiveBuffer.GetBufferPtr( i * bufferSize ), bufferSize );
        infoStruct.packets[ i ].dataBuffer.LinkTo( &linkedBuffer );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        memset( &_data->iovecs[ i ], 0, sizeof( _data->iovecs[ i ] ) );
        _data->iovecs[ i ].iov_base         = m_underlyingReceiveBuffer.GetBufferPtr( i * bufferSize );
        _data->iovecs[ i ].iov_len          = bufferSize;
        memset( &_data->msgs[ i ], 0, sizeof( _data->msgs[ i ] ) );
        _data->msgs[ i ].msg_hdr.msg_iov    = &_data->iovecs[ i ];
        _data->msgs[ i ].msg_hdr.msg_iovlen = 1;
        memset( &_data->sourceAddresses[ i ], 0, sizeof( _data->sourceAddresses[ i ] ) );
        _data->msgs[ i ].msg_hdr.msg_name    = &_data->sourceAddresses[ i ];
        _data->msgs[ i ].msg_hdr.msg_namelen = sizeof( TSocketAddress );
        #endif

        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "):SetNrOfReceiveBuffers: Linked logical receive buffer " +
                CORE::UInt32ToString( i+1 ) + "/" + CORE::UInt32ToString( nrOfReceiveBuffers ) );
    }

}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetNrOfReceiveBuffers( const UInt32 nrOfReceiveBuffers )
{GUCEF_TRACE;

    return SetNrOfReceiveBuffers( nrOfReceiveBuffers, GetRecievedDataBufferSize() );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetNrOfReceiveBuffers( void ) const
{GUCEF_TRACE;

    return (UInt32) m_receiveBuffers.size();
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendPacketTo( const CIPv4Address& dest ,
                          const void* data         ,
                          UInt16 datasize          )
{GUCEF_TRACE;

    if ( !IsActive() && !OpenForSending( CIPAddress::FamilyIPv4 ) )
        return -1;
    return const_cast< const CUDPSocket* >( this )->SendPacketTo( dest     ,
                                                                  data     ,
                                                                  datasize );
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendPacketTo( const CIPv4Address& dest ,
                          const void* data         ,
                          UInt16 datasize          ) const
{GUCEF_TRACE;

    UInt32 destAddr = dest.GetAddress();
    if ( 0 == destAddr )
        destAddr = CIPv4Address::Loopback.GetAddress();

    TSocketAddress remote;
    if ( AF_INET6 == _data->socketFamily )
    {
        ReportUnreachableFamily( dest );
        return -1;
    }

    memset( &remote.ipv4, 0, sizeof( remote.ipv4 ) );
    remote.ipv4.sin_addr.s_addr = destAddr;
    remote.ipv4.sin_port = dest.GetPort();
    remote.ipv4.sin_family = AF_INET;
    return SendDatagram( remote, (UInt32) sizeof( remote.ipv4 ), data, datasize );
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendPacketTo( const CIPAddress& dest ,
                          const void* data       ,
                          UInt16 datasize        )
{GUCEF_TRACE;

    if ( !IsActive() && !OpenForSending( dest.GetFamily() ) )
        return -1;
    return const_cast< const CUDPSocket* >( this )->SendPacketTo( dest     ,
                                                                  data     ,
                                                                  datasize );
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendPacketTo( const CIPAddress& dest ,
                          const void* data       ,
                          UInt16 datasize        ) const
{GUCEF_TRACE;

    TSocketAddress remote;
    const UInt32 remoteSize = ToDestinationAddress( dest, remote );
    if ( 0 == remoteSize )
    {
        ReportUnreachableFamily( dest );
        return -1;
    }
    return SendDatagram( remote, remoteSize, data, datasize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::OpenForSending( CIPAddress::EFamily destinationFamily )
{GUCEF_TRACE;

    // a socket which was open before keeps its port and families
    if ( m_localAddress.IsValid() )
        return Open();
    return CIPAddress::FamilyNone != destinationFamily && Open( CIPAddress::GetAny( destinationFamily ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::ToDestinationAddress( const CIPAddress& destination ,
                                  TSocketAddress& remote        ) const
{GUCEF_TRACE;

    // systems disagree on what a datagram to the address that stands for every address means
    if ( destination.IsAny() )
        return ToSocketAddress( CIPAddress::GetLoopback( destination.GetFamily(), destination.GetPortInHostByteOrder() ), _data->socketFamily, remote );
    return ToSocketAddress( destination, _data->socketFamily, remote );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::ToDestinationAddress( const CIPv4Address& destination ,
                                  TSocketAddress& remote          ) const
{GUCEF_TRACE;

    if ( AF_INET != _data->socketFamily )
        return ToDestinationAddress( CIPAddress( destination ), remote );

    UInt32 address = destination.GetAddress();
    if ( 0 == address )
        address = CIPv4Address::Loopback.GetAddress();
    memset( &remote.ipv4, 0, sizeof( remote.ipv4 ) );
    remote.ipv4.sin_addr.s_addr = address;
    remote.ipv4.sin_port = destination.GetPort();
    remote.ipv4.sin_family = AF_INET;
    return (UInt32) sizeof( remote.ipv4 );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::ReportUnreachableFamily( const CIPv4Address& destination ) const
{GUCEF_TRACE;

    ReportUnreachableFamily( CIPAddress( destination ) );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::ReportUnreachableFamily( const CIPAddress& destination ) const
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPacketTo: The socket at " << m_localAddress.AddressAndPortAsString()
        << " is not of the family of the destination \"" << destination.AddressAndPortAsString() << "\"" );

    TSocketErrorEventData eData( DVSOCKET_EAFNOSUPPORT );
    NotifyObservers( UDPSocketErrorEvent, &eData );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsDatagramTooLargeError( Int32 socketErrorCode )
{GUCEF_TRACE;

    return GUCEF_UDP_EMSGSIZE == socketErrorCode;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetUseSegmentationOffload( bool useSegmentationOffload )
{GUCEF_TRACE;

    m_useSegmentationOffload = useSegmentationOffload;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetUseSegmentationOffload( void ) const
{GUCEF_TRACE;

    return m_useSegmentationOffload;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsSegmentationOffloadSupported( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    // found out once: 0 while unknown. Threads which find it out at the same time find the same
    static volatile int support = 0;
    if ( 0 == support )
    {
        int errorCode = 0;
        SOCKET sock = dvsocket_socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP, &errorCode );
        if ( INVALID_SOCKET == sock )
            return false;
        int segmentSize = 0;
        int optionSize = (int) sizeof( segmentSize );
        support = 0 == dvsocket_getsockopt( sock, SOL_UDP, UDP_SEGMENT, (char*) &segmentSize, &optionSize, &errorCode ) ? 1 : -1;
        dvsocket_closesocket( sock, &errorCode );
    }
    return 1 == support;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetNrOfDatagramsSentSegmented( bool resetCounter )
{GUCEF_TRACE;

    UInt32 nrOfDatagrams = m_nrOfDatagramsSentSegmented;
    if ( resetCounter )
        m_nrOfDatagramsSentSegmented = 0;
    return nrOfDatagrams;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::SendPackets( const CUdpDatagram* datagrams ,
                         UInt32 datagramCount          ,
                         TSendStatus& status           )
{GUCEF_TRACE;

    if ( datagramCount > 0 && GUCEF_NULL != datagrams && !IsActive() && !OpenForSending( datagrams[ 0 ].GetDestination().GetFamily() ) )
    {
        status = SendStatusFailed;
        return 0;
    }
    return const_cast< const CUDPSocket* >( this )->SendPackets( datagrams, datagramCount, status );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::SendPackets( const CUdpDatagram* datagrams ,
                         UInt32 datagramCount          ,
                         TSendStatus& status           ) const
{GUCEF_TRACE;

    status = SendStatusOk;
    if ( GUCEF_NULL == datagrams )
    {
        if ( 0 != datagramCount )
            status = SendStatusFailed;
        return 0;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( m_useBatchedSystemCalls )
        return SendPacketsBatched( datagrams, datagramCount, status );
    #endif
    return SendPacketsOneByOne( datagrams, datagramCount, status );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::SendIPv4Packets( const CUdpIPv4Datagram* datagrams ,
                             UInt32 datagramCount              ,
                             TSendStatus& status               )
{GUCEF_TRACE;

    if ( datagramCount > 0 && GUCEF_NULL != datagrams && !IsActive() && !OpenForSending( CIPAddress::FamilyIPv4 ) )
    {
        status = SendStatusFailed;
        return 0;
    }
    return const_cast< const CUDPSocket* >( this )->SendIPv4Packets( datagrams, datagramCount, status );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::SendIPv4Packets( const CUdpIPv4Datagram* datagrams ,
                             UInt32 datagramCount              ,
                             TSendStatus& status               ) const
{GUCEF_TRACE;

    status = SendStatusOk;
    if ( GUCEF_NULL == datagrams )
    {
        if ( 0 != datagramCount )
            status = SendStatusFailed;
        return 0;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( m_useBatchedSystemCalls )
        return SendPacketsBatched( datagrams, datagramCount, status );
    #endif
    return SendPacketsOneByOne( datagrams, datagramCount, status );
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

template < class TDatagram >
UInt32
CUDPSocket::SendPacketsBatched( const TDatagram* datagrams ,
                                UInt32 datagramCount       ,
                                TSendStatus& status        ) const
{GUCEF_TRACE;

    const bool useSegmentation = m_useSegmentationOffload && !m_segmentationRefused && IsSegmentationOffloadSupported();

    // everything the call needs is on the stack: no allocation, and threads can send at the same time
    struct mmsghdr messages[ GUCEF_UDP_SEND_MESSAGES_PER_CALL ];
    struct iovec vectors[ GUCEF_UDP_SEND_DATAGRAMS_PER_CALL ];
    TSocketAddress addresses[ GUCEF_UDP_SEND_MESSAGES_PER_CALL ];
    UInt32 datagramsInMessage[ GUCEF_UDP_SEND_MESSAGES_PER_CALL ];
    union
    {
        char buffer[ CMSG_SPACE( sizeof( UInt16 ) ) ];
        struct cmsghdr alignment;
    } controls[ GUCEF_UDP_SEND_MESSAGES_PER_CALL ];

    UInt32 accepted = 0;
    UInt32 oneByOneUntil = 0;   // datagrams before this index get a message each
    while ( accepted < datagramCount )
    {
        UInt32 messageCount = 0;
        UInt32 prepared = 0;
        while ( messageCount < GUCEF_UDP_SEND_MESSAGES_PER_CALL && prepared < GUCEF_UDP_SEND_DATAGRAMS_PER_CALL && accepted + prepared < datagramCount )
        {
            const UInt32 first = accepted + prepared;
            const TDatagram& datagram = datagrams[ first ];
            TSocketAddress& remote = addresses[ messageCount ];
            const UInt32 remoteSize = ToDestinationAddress( datagram.GetDestination(), remote );
            if ( 0 == remoteSize )
                break;

            UInt32 run = 1;
            const UInt16 segmentSize = datagram.GetDataSize();
            if ( useSegmentation && first >= oneByOneUntil && segmentSize > 0 )
            {
                UInt32 bytes = segmentSize;
                while ( run < GUCEF_UDP_MAX_SEGMENTS && prepared + run < GUCEF_UDP_SEND_DATAGRAMS_PER_CALL && first + run < datagramCount )
                {
                    const TDatagram& next = datagrams[ first + run ];
                    const UInt16 nextSize = next.GetDataSize();
                    if ( 0 == nextSize || nextSize > segmentSize || bytes + nextSize > GUCEF_UDP_MAX_SEGMENTED_BYTES ||
                         next.GetDestination() != datagram.GetDestination() )
                        break;
                    bytes += nextSize;
                    ++run;

                    // only the last segment can be a shorter one
                    if ( nextSize < segmentSize )
                        break;
                }
            }

            for ( UInt32 i=0; i<run; ++i )
            {
                vectors[ prepared + i ].iov_base = const_cast< void* >( datagrams[ first + i ].GetData() );
                vectors[ prepared + i ].iov_len = datagrams[ first + i ].GetDataSize();
            }

            struct msghdr& header = messages[ messageCount ].msg_hdr;
            memset( &messages[ messageCount ], 0, sizeof( messages[ messageCount ] ) );
            header.msg_name = &remote;
            header.msg_namelen = remoteSize;
            header.msg_iov = &vectors[ prepared ];
            header.msg_iovlen = run;
            if ( run > 1 )
            {
                memset( &controls[ messageCount ], 0, sizeof( controls[ messageCount ] ) );
                header.msg_control = controls[ messageCount ].buffer;
                header.msg_controllen = sizeof( controls[ messageCount ].buffer );
                struct cmsghdr* control = CMSG_FIRSTHDR( &header );
                control->cmsg_level = SOL_UDP;
                control->cmsg_type = UDP_SEGMENT;
                control->cmsg_len = CMSG_LEN( sizeof( UInt16 ) );
                memcpy( CMSG_DATA( control ), &segmentSize, sizeof( segmentSize ) );
            }

            datagramsInMessage[ messageCount ] = run;
            ++messageCount;
            prepared += run;
        }

        if ( 0 == messageCount )
        {
            ReportUnreachableFamily( datagrams[ accepted ].GetDestination() );
            status = SendStatusFailed;
            break;
        }

        const int sent = sendmmsg( _data->sockid, messages, messageCount, MSG_NOSIGNAL );
        if ( sent > 0 )
        {
            for ( int m=0; m<sent; ++m )
            {
                accepted += datagramsInMessage[ m ];
                m_nrOfDataSentEvents += datagramsInMessage[ m ];
                if ( datagramsInMessage[ m ] > 1 )
                    m_nrOfDatagramsSentSegmented += datagramsInMessage[ m ];
                m_bytesTransmitted += messages[ m ].msg_len;
            }
            continue;
        }

        // the first message was not taken
        const int socketError = errno;
        if ( EINTR == socketError )
            continue;
        if ( EWOULDBLOCK == socketError || EAGAIN == socketError || ENOBUFS == socketError )
        {
            status = SendStatusBufferFull;
            break;
        }
        if ( datagramsInMessage[ 0 ] > 1 )
        {
            // Segments can be refused where the same datagrams by themselves are not, for one when they are larger than
            // the MTU and may be fragmented. EIO says that the interface cannot do it at all
            oneByOneUntil = accepted + datagramsInMessage[ 0 ];
            if ( EIO == socketError )
                m_segmentationRefused = true;
            continue;
        }
        if ( IsDatagramTooLargeError( socketError ) )
        {
            status = SendStatusDatagramTooLarge;
            break;
        }

        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPackets: Failed to send " << datagrams[ accepted ].GetDataSize() <<
            " bytes to " << datagrams[ accepted ].GetDestination().AddressAndPortAsString() << " from " << m_localAddress.AddressAndPortAsString() << ". ErrorCode: " << socketError );

        TSocketErrorEventData eData( socketError );
        NotifyObservers( UDPSocketErrorEvent, &eData );
        status = SendStatusFailed;
        break;
    }
    return accepted;
}

#endif

/*-------------------------------------------------------------------------*/

template < class TDatagram >
UInt32
CUDPSocket::SendPacketsOneByOne( const TDatagram* datagrams ,
                                 UInt32 datagramCount       ,
                                 TSendStatus& status        ) const
{GUCEF_TRACE;

    UInt32 accepted = 0;
    while ( accepted < datagramCount )
    {
        const TDatagram& datagram = datagrams[ accepted ];
        TSocketAddress remote;
        const UInt32 remoteSize = ToDestinationAddress( datagram.GetDestination(), remote );
        if ( 0 == remoteSize )
        {
            ReportUnreachableFamily( datagram.GetDestination() );
            status = SendStatusFailed;
            break;
        }

        const char* data = 0 == datagram.GetDataSize() ? "" : static_cast< const char* >( datagram.GetData() );
        const int sent = (int) sendto( _data->sockid, data, datagram.GetDataSize(), 0, &remote.generic, (socklen_t) remoteSize );
        if ( sent >= 0 )
        {
            ++m_nrOfDataSentEvents;
            m_bytesTransmitted += sent;
            ++accepted;
            continue;
        }

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        const int socketError = WSAGetLastError();
        const bool isBufferFull = WSAEWOULDBLOCK == socketError || WSAENOBUFS == socketError;
        #else
        const int socketError = errno;
        // a signal arrived before anything was sent
        if ( EINTR == socketError )
            continue;
        const bool isBufferFull = EWOULDBLOCK == socketError || EAGAIN == socketError || ENOBUFS == socketError;
        #endif

        if ( isBufferFull )
        {
            status = SendStatusBufferFull;
        }
        else
        if ( IsDatagramTooLargeError( socketError ) )
        {
            status = SendStatusDatagramTooLarge;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPackets: Failed to send " << datagram.GetDataSize() <<
                " bytes to " << datagram.GetDestination().AddressAndPortAsString() << " from " << m_localAddress.AddressAndPortAsString() << ". ErrorCode: " << socketError );

            TSocketErrorEventData eData( socketError );
            NotifyObservers( UDPSocketErrorEvent, &eData );
            status = SendStatusFailed;
        }
        break;
    }
    return accepted;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetUseBatchedSystemCalls( bool useBatchedSystemCalls )
{GUCEF_TRACE;

    m_useBatchedSystemCalls = useBatchedSystemCalls;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetUseBatchedSystemCalls( void ) const
{GUCEF_TRACE;

    return m_useBatchedSystemCalls;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetDontFragment( bool dontFragment )
{GUCEF_TRACE;

    // nothing is set on a socket for which it was never asked: it keeps the behaviour of the system
    if ( m_dontFragment == dontFragment && !m_isDontFragmentFailed )
        return true;

    m_dontFragment = dontFragment;
    m_isDontFragmentFailed = IsActive() && !ApplyDontFragment();
    return !m_isDontFragmentFailed;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetDontFragment( void ) const
{GUCEF_TRACE;

    return m_dontFragment;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::ApplyDontFragment( void )
{GUCEF_TRACE;

    bool success = true;
    int errorCode = 0;

    const bool sendsIPv4 = AF_INET == _data->socketFamily;
    const bool sendsIPv6 = AF_INET6 == _data->socketFamily;

    if ( sendsIPv4 )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
          #ifdef IP_PMTUDISC_PROBE
          const int mode = m_dontFragment ? IP_PMTUDISC_PROBE : IP_PMTUDISC_WANT;
          #else
          const int mode = m_dontFragment ? IP_PMTUDISC_DO : IP_PMTUDISC_WANT;
          #endif
          success = 0 <= dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_MTU_DISCOVER, (const char*) &mode, sizeof( mode ), &errorCode );
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) && defined( IP_DONTFRAGMENT )
          const DWORD dontFragment = m_dontFragment ? 1 : 0;
          success = 0 <= dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_DONTFRAGMENT, (const char*) &dontFragment, sizeof( dontFragment ), &errorCode );
        #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) && defined( IP_DONTFRAG )
          const int dontFragment = m_dontFragment ? 1 : 0;
          success = 0 <= dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_DONTFRAG, (const char*) &dontFragment, sizeof( dontFragment ), &errorCode );
        #else
          success = !m_dontFragment;
        #endif
    }

    if ( sendsIPv6 )
    {
        #ifdef IPV6_DONTFRAG
        const int dontFragment = m_dontFragment ? 1 : 0;
        success = ( 0 <= dvsocket_setsockopt( _data->sockid, IPPROTO_IPV6, IPV6_DONTFRAG, (const char*) &dontFragment, sizeof( dontFragment ), &errorCode ) ) && success;
        #else
        success = !m_dontFragment && success;
        #endif

        #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) ) && defined( IPV6_PMTUDISC_PROBE )
        const int mode = m_dontFragment ? IPV6_PMTUDISC_PROBE : IPV6_PMTUDISC_WANT;
        success = ( 0 <= dvsocket_setsockopt( _data->sockid, IPPROTO_IPV6, IPV6_MTU_DISCOVER, (const char*) &mode, sizeof( mode ), &errorCode ) ) && success;
        #endif
    }

    if ( !success )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "): Failed to set \"do not fragment\" to " << CORE::BoolToString( m_dontFragment )
            << " on the socket at " << m_localAddress.AddressAndPortAsString() << ". Error code: " << errorCode );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
SocketAddressToString( const TSocketAddress& socketAddress )
{GUCEF_TRACE;

    CIPAddress address;
    FromSocketAddress( socketAddress, address );
    return address.AddressAndPortAsString();
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendDatagram( const TSocketAddress& remote ,
                          UInt32 remoteSize            ,
                          const void* data             ,
                          UInt16 datasize              ) const
{GUCEF_TRACE;

    int socketError = 0;
    Int32 returnValue = 0;
    bool isInterrupted = false;
    do
    {
        returnValue = dvsocket_sendto( _data->sockid     ,
                                       (const char*)data ,
                                       datasize          ,
                                       0                 ,
                                       &remote.generic   ,
                                       (int) remoteSize  ,
                                       &socketError      );

        // a signal arrived before anything was sent
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
        isInterrupted = returnValue < 0 && EINTR == socketError;
        #endif
    }
    while ( isInterrupted );

    if ( returnValue >= 0 )
    {
        m_bytesTransmitted += returnValue;
        ++m_nrOfDataSentEvents;

        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPacketTo: Sent " << datasize <<
            " bytes to " << SocketAddressToString( remote ) << " from " << m_localAddress.AddressAndPortAsString() );
    }
    else
    {
        if ( m_dontFragment && IsDatagramTooLargeError( socketError ) )
        {
            // an answer the application asked for by setting "do not fragment"
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPacketTo: " << datasize <<
                " bytes to " << SocketAddressToString( remote ) << " are more than the path allows" );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "):SendPacketTo: Failed to send " << datasize <<
                " bytes to " << SocketAddressToString( remote ) << " from " << m_localAddress.AddressAndPortAsString() << ". ErrorCode: " << socketError );
        }

        TSocketErrorEventData eData( socketError );
        NotifyObservers( UDPSocketErrorEvent, &eData );
    }
    return returnValue;
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::SendPacketTo( const CORE::CString& dnsname ,
                          UInt16 port                  ,
                          const void* data             ,
                          UInt16 datasize              )
{GUCEF_TRACE;

    CIPAddress::TIPAddressVector addresses;
    if ( !CDnsResolver::Resolve( dnsname, port, addresses ) )
        return -1;

    // a socket which is or was open for IPv6 only reaches IPv6, every other one IPv4
    const bool prefersIPv4 = !m_localAddress.IsValid() || m_localAddress.IsIPv4();
    size_t choice = 0;
    for ( size_t i=0; i<addresses.size(); ++i )
    {
        if ( addresses[ i ].IsIPv4() == prefersIPv4 )
        {
            choice = i;
            break;
        }
    }
    return SendPacketTo( addresses[ choice ], data, datasize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsIncomingDataQueued( void )
{GUCEF_TRACE;

    return Update( false );
}

/*-------------------------------------------------------------------------*/

static int
CloseUdpDescriptor( MT::CMutex& dataLock, SOCKET& published, SOCKET sockid )
{GUCEF_TRACE;

    // The descriptor is no longer ours either way: the system may hand the number to the next socket, which a
    // second close would take away from it. A descriptor another thread closed (or replaced) meanwhile is left alone.
    MT::CScopeMutex lock( dataLock );
    if ( 0 == sockid || published != sockid )
        return 0;
    int errorCode = 0;
    int closeResult = dvsocket_closesocket( sockid, &errorCode );
    published = 0;
    return 0 == closeResult ? 0 : ( 0 != errorCode ? errorCode : -1 );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Update( bool performRead )
{GUCEF_TRACE;

    bool skipCompanion = !performRead;

    // the descriptor is published by Open() and Close() under the data lock: they may run on another thread
    // than the one that pulses this socket
    SOCKET sockid = 0;
    UInt32 closeRequests = 0;
    {
        MT::CScopeMutex lock( _datalock );
        sockid = _data->sockid;
        closeRequests = m_closeRequests;
    }

    if ( !_blocking && sockid > 0 )
    {
        fd_set readfds;      /* Setup the read variable for the select function */
        fd_set exceptfds;    /* Setup the except variable for the select function */
        int errorCode = 0;

        TUdpPacketsRecievedEventData& eventData = m_udpPacketsReceivedEventData.GetData();
        UInt32 maxPackets = 1;
        if ( performRead )
        {
            maxPackets = (UInt32) m_receiveBuffers.size();
        }

        eventData.packetsReceived = 0;
        UInt32 i=0;
        for ( ; i<maxPackets; ++i )
        {
            FD_ZERO( &readfds );
            FD_ZERO( &exceptfds );
            FD_SET( sockid, &readfds );
            FD_SET( sockid, &exceptfds );

            // one wait for this socket and its companion
            SOCKET companionId = 0;
            if ( 0 == i && !skipCompanion && GUCEF_NULL != m_companion && !m_companion->_blocking )
            {
                MT::CScopeMutex lock( m_companion->_datalock );
                companionId = m_companion->_data->sockid;
            }
            int descriptorCount = (int)sockid+1;
            if ( companionId > 0 )
            {
                FD_SET( companionId, &readfds );
                FD_SET( companionId, &exceptfds );
                if ( (int)companionId >= descriptorCount )
                    descriptorCount = (int)companionId+1;
            }

            if ( dvsocket_select( descriptorCount      ,
                                  &readfds             ,
                                  GUCEF_NULL                 , // We don't care about socket writes here
                                  &exceptfds           ,
                                  &_data->timeout      ,
                                  &errorCode           ) != SOCKET_ERROR )
            {
                // something happened on the socket
                if ( companionId > 0 )
                {
                    m_isCompanionWaited = true;
                    if ( FD_ISSET( companionId, &readfds ) || FD_ISSET( companionId, &exceptfds ) )
                        m_isCompanionReady = true;
                }

                if ( FD_ISSET( sockid, &exceptfds ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CUDPSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " +
                            CORE::Int32ToString( errorCode ) );

                    if ( 0 == errorCode )
                        errorCode = -1;
                    UnregisterFromReadinessWake();
                    CloseUdpDescriptor( _datalock, _data->sockid, sockid );
                    MarkForReopenUnlessClosed( closeRequests );
                    break;
                }
                else
                if ( FD_ISSET( sockid, &readfds ) )
                {
                    // data can be read from the socket
                    // This is why we loop, to batch multiple reads per cycle
                    if ( performRead )
                    {
                        UInt32 packetsRead = 0;
                        // a failed read can close the socket, and an observer of that can destroy this object
                        CDestructionWatch watch( m_destructionWatches );
                        const bool isRead = PerformRead( i, packetsRead, closeRequests );
                        if ( watch.IsDestroyed() )
                            return false;
                        if ( !isRead || 0 == packetsRead )
                            break;

                        // In some cases we can read multiple packets in a single read operation
                        // not all operating systems support this. For those that do packetsRead can be > 1
                        i += ( packetsRead - 1 );

                        eventData.packetsReceived += packetsRead;
                    }
                }
                else
                {
                    // Nothing more to do on this socket
                    break;
                }
            }
            else
            {
                // select call failed
                if ( companionId > 0 )
                {
                    // the companion can be the reason, closed meanwhile by another thread: without it
                    skipCompanion = true;
                    --i;
                    continue;
                }
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" + CORE::PointerToString( this ) + "): Socket error occured (select call failed) on socket " +
                    m_localAddress.AddressAndPortAsString() + ". Error code: " + CORE::Int32ToString( errorCode ) );

                UnregisterFromReadinessWake();
                CloseUdpDescriptor( _datalock, _data->sockid, sockid );
                MarkForReopenUnlessClosed( closeRequests );
                break;
            }
        }

        if ( eventData.packetsReceived > 0 )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "):Update: Received " << eventData.packetsReceived << " packets in one cycle" );

            // Send an event notifying people that the data was recieved
            if ( !NotifyObservers( UDPPacketsRecievedEvent, &m_udpPacketsReceivedEventData ) ) return false;

            // Sanity check to enure nobody messed with our structure
            // The linking between these is for performance and should not be messed with
            assert( eventData.packets.size() == m_receiveBuffers.size() );
        }

        if ( 0 != errorCode )
        {
            TSocketErrorEventData eData( errorCode );
            if ( !NotifyObservers( UDPSocketErrorEvent, &eData ) ) return false;

            UInt32 reopenRequests = 0;
            if ( m_autoReopenOnError && IsReopenPending( reopenRequests ) && !Reopen( reopenRequests ) )
                return false;
        }

        if ( i >= maxPackets )
        {
            // We reached out max bulk operation size per notification
            // However there is more work to do
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "):Update: Max operations per Update() cycle reached for the current nr of read buffers" );
            return true;
        }
        else
        {
            // no more work, thus false
            return false;
        }
    }

    // Not applicable thus no work to do
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetUseReadinessWake( bool useReadinessWake )
{GUCEF_TRACE;

    m_useReadinessWake = useReadinessWake;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetUseReadinessWake( void ) const
{GUCEF_TRACE;

    return m_useReadinessWake;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::RegisterForReadinessWake( void )
{GUCEF_TRACE;

    UnregisterFromReadinessWake();

    SOCKET sockid = 0;
    CSocketReadinessWaiterPtr waiter;
    {
        MT::CScopeMutex lock( _datalock );
        sockid = _data->sockid;
        waiter = m_readinessWaiter;
    }
    if ( _blocking || 0 == sockid || m_pulseGenerator.IsNULL() )
        return;
    if ( waiter.IsNULL() )
        waiter = CComCoreGlobal::Instance()->GetSocketReadinessWaiter();
    if ( waiter.IsNULL() )
        return;

    // asked for by this socket's owner, or by the owner of the pulse generator for every socket on it
    if ( !m_useReadinessWake && !waiter->IsEnabledForPulseGenerator( m_pulseGenerator ) )
        return;
    CSocketReadinessWaiter::TRegistrationId id = waiter->Register( (UInt64) sockid, m_pulseGenerator );

    // published under the data lock: the thread that pulses this socket arms the registration
    MT::CScopeMutex lock( _datalock );
    m_readinessWaiter = waiter;
    m_readinessId = id;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::ArmReadinessWake( void )
{GUCEF_TRACE;

    CSocketReadinessWaiter::TRegistrationId id = 0;
    CSocketReadinessWaiterPtr waiter;
    {
        MT::CScopeMutex lock( _datalock );
        if ( 0 == m_readinessId || 0 == _data->sockid )
            return;
        id = m_readinessId;
        waiter = m_readinessWaiter;
    }
    waiter->Arm( id, CSocketReadinessWaiter::ReadinessRead );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::UnregisterFromReadinessWake( void )
{GUCEF_TRACE;

    CSocketReadinessWaiter::TRegistrationId id = 0;
    CSocketReadinessWaiterPtr waiter;
    {
        MT::CScopeMutex lock( _datalock );
        if ( 0 == m_readinessId )
            return;
        id = m_readinessId;
        waiter = m_readinessWaiter;
        m_readinessId = 0;
    }
    waiter->Unregister( id );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetMaxUpdatesPerCycle( UInt32 maxUpdates )
{GUCEF_TRACE;

    m_maxUpdatesPerCycle = maxUpdates;
}

/*-------------------------------------------------------------------------*/


UInt32
CUDPSocket::GetMaxUpdatesPerCycle( void ) const
{GUCEF_TRACE;

    return m_maxUpdatesPerCycle;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::OnPulse( CORE::CNotifier* notifier                 ,
                     const CORE::CEvent& eventid               ,
                     CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    m_isCompanionWaited = false;
    m_isCompanionReady = false;
    if ( !ServicePulse() )
        return;

    if ( GUCEF_NULL == m_companion )
        return;
    if ( !m_isCompanionWaited || m_isCompanionReady )
        m_companion->ServicePulse();
    else
        // nothing to read, so it is left alone. The waiter may still have been handling a readiness of it, whose
        // datagram an earlier pulse took: every pulse arms, or the next datagram waits for a periodic pulse
        m_companion->ArmReadinessWake();
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::ServicePulse( void )
{GUCEF_TRACE;

    // An observer of a packet can destroy this object
    CDestructionWatch watch( m_destructionWatches );

    // Update() has nothing to work with without a descriptor: the socket is opened again from here
    UInt32 closeRequests = 0;
    if ( m_autoReopenOnError && !IsActive() && IsReopenPending( closeRequests ) &&
         MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_lastReopenAttempt ) >= GUCEF_UDP_REOPEN_PAUSE_IN_MS )
    {
        m_lastReopenAttempt = MT::PrecisionTickCount();
        Reopen( closeRequests );
        if ( watch.IsDestroyed() )
            return false;
    }

    if ( m_maxUpdatesPerCycle > 0 )
    {
        UInt32 cycleCount = 0;
        while( ( cycleCount < m_maxUpdatesPerCycle ) && Update( true ) )
        {
            ++cycleCount;
        }
        if ( watch.IsDestroyed() )
            return false;
        if ( cycleCount >= m_maxUpdatesPerCycle )
        {
            // This is a busy socket, don't yield to the scheduler
            if ( !m_pulseGenerator.IsNULL() )
            {
                m_pulseGenerator->RequestImmediatePulse();
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "):OnPulse: Max update cycles per pulse reached, will request an immediate pulse (CPU burst mode)" );
            }
        }
    }
    else
    {
        while( Update( true ) );
        if ( watch.IsDestroyed() )
            return false;
    }

    ArmReadinessWake();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetRecievedDataBufferSize( void ) const
{GUCEF_TRACE;

    return m_maxRecievedDataBufferSize;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetRecievedDataBufferSize( const UInt32 newBufferSize )
{GUCEF_TRACE;

    return SetNrOfReceiveBuffers( GetNrOfReceiveBuffers(), newBufferSize );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetAllowBroadcast( bool allowBroadcast )
{GUCEF_TRACE;

    m_allowBroadcast = allowBroadcast;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetAllowBroadcast( void ) const
{GUCEF_TRACE;

    return m_allowBroadcast;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetAllowMulticastLoopback( bool allowLoopback )
{GUCEF_TRACE;

    m_allowMulticastLoopback = allowLoopback;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetAllowMulticastLoopback( void ) const
{GUCEF_TRACE;

    return m_allowMulticastLoopback;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetMulticastTTL( Int32 ttl )
{GUCEF_TRACE;

    m_multicastTTL = ttl;
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::GetMulticastTTL( void ) const
{GUCEF_TRACE;

    return m_multicastTTL;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetNrOfDataReceivedEvents( bool resetCounter )
{GUCEF_TRACE;

    if ( resetCounter )
    {
        UInt32 nrOfDataReceivedEvents = m_nrOfDataReceivedEvents;
        m_nrOfDataReceivedEvents = 0;
        return nrOfDataReceivedEvents;
    }
    else
        return m_nrOfDataReceivedEvents;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetNrOfDataSentEvents( bool resetCounter )
{GUCEF_TRACE;

    if ( resetCounter )
    {
        UInt32 nrOfDataSentEvents = m_nrOfDataSentEvents;
        m_nrOfDataSentEvents = 0;
        return nrOfDataSentEvents;
    }
    else
        return m_nrOfDataSentEvents;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetBytesReceived( bool resetCounter )
{GUCEF_TRACE;

    if ( resetCounter )
    {
        UInt32 bytesReceived = m_bytesReceived;
        m_bytesReceived = 0;
        return bytesReceived;
    }
    else
        return m_bytesReceived;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetBytesTransmitted( bool resetCounter )
{GUCEF_TRACE;

    if ( resetCounter )
    {
        UInt32 bytesTransmitted = m_bytesTransmitted;
        m_bytesTransmitted = 0;
        return bytesTransmitted;
    }
    else
        return m_bytesTransmitted;
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::Recieve( void )
{GUCEF_TRACE;

    return Recieve( GUCEF_NULL, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::PerformRead( void )
{GUCEF_TRACE;

    TUdpPacketsRecievedEventData& eventData = m_udpPacketsReceivedEventData.GetData();
    eventData.packetsReceived = 0;

    UInt32 packetsRead = 0;
    UInt32 closeRequests = 0;
    IsReopenPending( closeRequests );
    return PerformRead( 0, packetsRead, closeRequests );
}

/*-------------------------------------------------------------------------*/

static void
SetPacketSource( CUDPSocket::TPacketEntry& packet, const TSocketAddress& remote )
{GUCEF_TRACE;

    FromSocketAddress( remote, packet.sourceIPAddress );
    if ( AF_INET == remote.generic.sa_family )
    {
        packet.sourceAddress.SetPort( remote.ipv4.sin_port );
        packet.sourceAddress.SetAddress( (UInt32) remote.ipv4.sin_addr.s_addr );
    }
    else
        packet.sourceAddress = packet.sourceIPAddress.GetIPv4Address();
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::OnDescriptorLost( UInt32 closeRequests, int errorCode )
{GUCEF_TRACE;

    SOCKET sockid = 0;
    {
        MT::CScopeMutex lock( _datalock );
        sockid = _data->sockid;
    }
    UnregisterFromReadinessWake();
    CloseUdpDescriptor( _datalock, _data->sockid, sockid );
    MarkForReopenUnlessClosed( closeRequests );

    TSocketErrorEventData eData( errorCode );
    NotifyObservers( UDPSocketErrorEvent, &eData );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::PerformRead( UInt32 readIndex, UInt32& packetsRead, UInt32 closeRequests )
{GUCEF_TRACE;

    TUdpPacketsRecievedEventData& eventData = m_udpPacketsReceivedEventData.GetData();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

    if ( m_useBatchedSystemCalls )
    {
        UInt32 maxPackets = (UInt32) m_receiveBuffers.size() - readIndex;

        // recvmmsg() sets the name length to what it wrote: give every entry the full room again
        for ( UInt32 i=readIndex; i<readIndex+maxPackets; ++i )
            _data->msgs[ i ].msg_hdr.msg_namelen = sizeof( TSocketAddress );

        struct timespec timeout;
        memset( &timeout, 0, sizeof( timeout ) );
        int retval = recvmmsg( _data->sockid, &_data->msgs[ readIndex ], maxPackets, 0, &timeout );
        if ( retval < 0 )
        {
            int sockError = errno;
            if ( EWOULDBLOCK == sockError )
            {
                // Not an error
                packetsRead = 0;
                return false;
            }
            if ( ENETRESET == sockError )
            {
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "):PerformRead: Discovered the socket was closed gracefully on socket " +
                    m_hostAddress.HostnameAndPortAsString() );

                packetsRead = 0;
                MarkForReopenUnlessClosed( closeRequests );
                CloseSocket( false );
                return false;
            }

            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" + CORE::PointerToString( this ) + "):PerformRead: Socket error occured (recvmmsg call failed) on socket " +
                m_hostAddress.HostnameAndPortAsString() + ". Error code: " + CORE::Int32ToString( sockError ) );

            packetsRead = 0;
            if ( EBADF == sockError || ENOTSOCK == sockError )
                OnDescriptorLost( closeRequests, sockError );
            return false;
        }
        packetsRead = (UInt32) retval;

        UInt32 maxIndex = readIndex + packetsRead;
        for ( UInt32 i=readIndex; i<maxIndex; ++i )
        {
            // Set the actual usefull bytes of data in the buffer to match the number of retrieved bytes
            // We achieve this by linking. The data is retained in the underlying buffer.
            // We are merely setting the demarkation of the logical buffer into the underlying buffer
            CORE::CDynamicBuffer& bufferLink = m_receiveBuffers[ i ];
            bufferLink.LinkTo( m_underlyingReceiveBuffer.GetBufferPtr( i * m_maxRecievedDataBufferSize ), (UInt32) _data->msgs[ i ].msg_len );

            // Fill in the remote source address from where the data originated
            SetPacketSource( eventData.packets[ i ], _data->sourceAddresses[ i ] );

            // Update our metrics
            m_bytesReceived += _data->msgs[ i ].msg_len;
            ++m_nrOfDataReceivedEvents;
        }

        return true;
    }

    #endif

    int sockError = 0;
    TSocketAddress remote;
    memset( &remote, 0, sizeof( remote ) );
    socklen_t structsize( sizeof( remote ) );

    // Carry out the receive which copies from the OS buffer into our application memory's buffer
    int retval = dvsocket_recvfrom( _data->sockid                          ,
                                    m_underlyingReceiveBuffer.GetBufferPtr( readIndex * m_maxRecievedDataBufferSize ) ,
                                    m_maxRecievedDataBufferSize            ,
                                    0                                      ,
                                    &remote.generic                        ,
                                    &structsize                            ,
                                    &sockError                             );
    if ( retval < 0 )
    {
        // recvfrom call failed
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" + CORE::PointerToString( this ) + "):PerformRead: Socket error occured (recvfrom call failed) on socket " +
            m_localAddress.AddressAndPortAsString() + ". Error code: " + CORE::Int32ToString( sockError ) );

        packetsRead = 0;
        return false;
    }
    // Set the actual usefull bytes of data in the buffer to match the number of retrieved bytes
    // We achieve this by linking. The data is retained in the underlying buffer.
    // We are merely setting the demarkation of the logical buffer into the underlying buffer
    CORE::CDynamicBuffer& bufferLink = m_receiveBuffers[ readIndex ];
    bufferLink.LinkTo( m_underlyingReceiveBuffer.GetBufferPtr( readIndex * m_maxRecievedDataBufferSize ), (UInt32) retval );

    // Fill in the remote source address from where the data originated
    SetPacketSource( eventData.packets[ readIndex ], remote );

    packetsRead = 1;

    // Update our metrics
    m_bytesReceived += retval;
    ++m_nrOfDataReceivedEvents;

    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::Recieve( CIPv4Address& src ,
                     void* destbuf   ,
                     UInt16 bufsize  )
{GUCEF_TRACE;

    // When using this API enforce the historical default for now
    // This is for blocking sockets only
    // Setting it up again would allocate
    if ( 1 != m_receiveBuffers.size() )
        SetNrOfReceiveBuffers( 1 );

    if ( !m_receiveBuffers.empty() )
    {
        if ( PerformRead() )
        {
            TPacketEntry& entry = m_udpPacketsReceivedEventData.GetData().packets.front();
            src = entry.sourceAddress;
            return (Int32) entry.dataBuffer.GetData().CopyTo( 0, bufsize, destbuf );
        }
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::Recieve( CIPAddress& src ,
                     void* destbuf   ,
                     UInt16 bufsize  )
{GUCEF_TRACE;

    if ( 1 != m_receiveBuffers.size() )
        SetNrOfReceiveBuffers( 1 );
    if ( m_receiveBuffers.empty() || !PerformRead() )
        return 0;

    TPacketEntry& entry = m_udpPacketsReceivedEventData.GetData().packets.front();
    src = entry.sourceIPAddress;
    return (Int32) entry.dataBuffer.GetData().CopyTo( 0, bufsize, destbuf );
}

/*-------------------------------------------------------------------------*/

Int32
CUDPSocket::Recieve( void* destbuf  ,
                     UInt16 bufsize )
{GUCEF_TRACE;

    CIPv4Address src;
    return Recieve( src     ,
                    destbuf ,
                    bufsize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Open( void )
{GUCEF_TRACE;

    // a copy: opening replaces the member
    const CIPAddress localAddress = m_localAddress;
    return Open( localAddress );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Reopen( UInt32 closeRequests )
{GUCEF_TRACE;

    // a copy: opening replaces the member
    const CIPAddress localAddress = m_localAddress;
    return OpenSocket( localAddress, &closeRequests );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Open( UInt16 port )
{GUCEF_TRACE;

    CIPv4Address address( INADDR_ANY, htons( port ) );
    return Open( address );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Open( const CORE::CString& localaddr ,
                  UInt16 port                    )
{GUCEF_TRACE;

    // an address of either family written out needs no lookup
    CIPAddress literal;
    if ( literal.FromString( localaddr ) )
    {
        literal.SetPortInHostByteOrder( port );
        return Open( literal );
    }

    CHostAddress address( localaddr, port );
    const CIPAddress resolved = address.GetFirstIPAddress();
    if ( !resolved.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Unable to resolve the local address \"" + localaddr + "\" to open the socket on" );
        return false;
    }

    // Open() takes the address and keeps it, with the port the system assigned when 0 was asked for
    const bool success = Open( resolved );
    if ( success )
        m_hostAddress = CHostAddress( m_hostAddress.GetFirstIPAddress(), address.GetHostname() );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Open( const CIPv4Address& localaddr )
{GUCEF_TRACE;

    return OpenSocket( CIPAddress( localaddr ) );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Open( const CIPAddress& localaddr )
{GUCEF_TRACE;

    if ( !localaddr.IsValid() )
        return false;

    return OpenSocket( localaddr );
}

/*-------------------------------------------------------------------------*/

CIPAddress
CUDPSocket::GetLocalAddress( void ) const
{GUCEF_TRACE;

    return m_localAddress;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::OpenSocket( const CIPAddress& localAddress, const UInt32* reopenRequests )
{GUCEF_TRACE;

    // The events of closing and opening reach observers, which can destroy this object: false then, and no member is
    // used anymore. Sockets are opened from more than one thread, so this is taken from the notifications themselves
    if ( !CloseSocket( false ) )
        return false;

    // Held until the descriptor is complete and never while observers are told anything. Close() takes it before it
    // closes, so it either comes first, which ends a reopen here, or finds the finished descriptor
    MT::CScopeMutex openLock( m_openLock );
    if ( GUCEF_NULL != reopenRequests )
    {
        MT::CScopeMutex lock( _datalock );
        if ( *reopenRequests != m_closeRequests || 0 != m_closesInProgress )
            return true;
    }

    m_hostAddress = localAddress;
    m_localAddress = localAddress;
    _data->socketFamily = m_localAddress.IsIPv6() ? AF_INET6 : AF_INET;

    //create a UDP socket
    int errorCode = 0;
    SOCKET sockid = CreateSocketForFamily( _data->socketFamily ,
                                           SOCK_DGRAM          ,
                                           errorCode           );
    {
        // published under the data lock: the thread that pulses this socket reads it in Update()
        MT::CScopeMutex lock( _datalock );
        _data->sockid = INVALID_SOCKET == sockid ? 0 : sockid;
    }
    if ( INVALID_SOCKET == sockid )
    {
        MarkForReopen();
        openLock.EarlyUnlock();
        TSocketErrorEventData eData( errorCode );
        if ( !NotifyObservers( UDPSocketErrorEvent, &eData ) ) return false;

        if ( m_autoReopenOnError )
            m_pulseGenerator->RequestPeriodicPulses( this, GUCEF_PULSE_UPDATE_INTERVAL );

        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to open socket at " +
            m_localAddress.AddressAndPortAsString() + ". Error code: " + CORE::Int32ToString( errorCode ) );
        return false;
    }

    // Set the desired blocking mode
    if ( !SetBlockingMode( sockid, _blocking ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set blocking mode \"" +
            CORE::BoolToString( _blocking ) + "\" on socket" );

        CloseUdpDescriptor( _datalock, _data->sockid, sockid );
        MarkForReopen();

        if ( m_autoReopenOnError )
            m_pulseGenerator->RequestPeriodicPulses( this, GUCEF_PULSE_UPDATE_INTERVAL );

        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set blocking mode \"" <<
        CORE::BoolToString( _blocking ) << "\" on socket" );

    // Sockets can share a given port (several receivers of a multicast group). A port that the system picks is not to be
    // shared: with reuse set the system can pick a port that another socket with reuse set already has, which then takes
    // packets that are meant for that other socket
    const bool sharesPort = 0 != m_localAddress.GetPortInHostByteOrder();

    int allowAddressReuse = sharesPort ? 1 : 0;
    if ( 0 > dvsocket_setsockopt( sockid, SOL_SOCKET, SO_REUSEADDR, (const char*) &allowAddressReuse, sizeof(int), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set address reuse mode \"" + CORE::BoolToString( allowAddressReuse != 0 )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set address reuse mode \"" << CORE::BoolToString( allowAddressReuse != 0 ) << "\" on socket" );

    #ifdef SO_REUSEPORT
    int allowPortReuse = sharesPort ? 1 : 0;
    if ( 0 > dvsocket_setsockopt( sockid, SOL_SOCKET, SO_REUSEPORT, (const char*) &allowPortReuse, sizeof(int), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set port reuse mode \"" + CORE::BoolToString( allowPortReuse != 0 )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set port reuse mode \"" << CORE::BoolToString( allowPortReuse != 0 ) << "\" on socket" );
    #endif

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( !_blocking )
    {
        // Important: SO_RCVTIMEO must be set when using non-blocking or recvmmsg will block until data is received regardless
        // of the overall socket blocking mode
        struct timeval receiveTimeout;
        memset( &receiveTimeout, 0, sizeof( receiveTimeout ) );
        if ( 0 > dvsocket_setsockopt( sockid, SOL_SOCKET, SO_RCVTIMEO, (const char*) &receiveTimeout, sizeof(receiveTimeout), &errorCode ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set receive timeout \"0\" on socket"
                + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        }
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set receive timeout \"0\" on socket" );
    }
    #endif

    SetOsLevelSocketReceiveBufferSize( m_osLevelSocketReceiveBufferSize );
    if ( 0 != m_osLevelSocketSendBufferSize )
        SetOsLevelSocketSendBufferSize( m_osLevelSocketSendBufferSize );
    m_isDontFragmentFailed = m_dontFragment && !ApplyDontFragment();
    m_segmentationRefused = false;

    const bool isIPv6 = AF_INET6 == _data->socketFamily;
    const int multicastLevel = isIPv6 ? IPPROTO_IPV6 : IPPROTO_IP;

    Int32 loopch = m_allowMulticastLoopback ? (Int32)1 : (Int32)0;
    if ( 0 > dvsocket_setsockopt( sockid, multicastLevel, isIPv6 ? IPV6_MULTICAST_LOOP : IP_MULTICAST_LOOP, (const char*) &loopch, sizeof(loopch), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set multicast loopback (dis)allowed mode \"" + CORE::BoolToString( loopch != 0 )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set multicast loopback mode \"" << CORE::BoolToString( loopch != 0 ) << "\" on socket" );

    if ( 0 > dvsocket_setsockopt( sockid, multicastLevel, isIPv6 ? IPV6_MULTICAST_HOPS : IP_MULTICAST_TTL, (const char*) &m_multicastTTL, sizeof(m_multicastTTL), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set multicast TTL to " + CORE::Int32ToString( m_multicastTTL )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set multicast TTL to \"" << m_multicastTTL << "\" on socket" );

    // This option is needed on the socket in order to be able to transmit broadcast messages
    // If not set the socket will not be able to transmit broadcast messages in the local network subnet.
    Int32 broadcastOption = m_allowBroadcast ? 1 : 0;
    if ( 0 > dvsocket_setsockopt( sockid, SOL_SOCKET, SO_BROADCAST, (const char*) &broadcastOption, sizeof(broadcastOption), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set broadcast option to " + CORE::BoolToString( m_allowBroadcast )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UDPSocket(" << CORE::PointerToString( this ) << "): Successfully set broadcast option to \"" << CORE::BoolToString( m_allowBroadcast ) << "\" on socket" );

    if ( !isIPv6 )
        SetDefaultMulticastInterface( m_localAddress.GetIPv4Address() );

    TSocketAddress bindAddress;
    const UInt32 bindAddressSize = ToSocketAddress( m_localAddress, _data->socketFamily, bindAddress );
    if ( dvsocket_bind( sockid                ,
                        &bindAddress.generic  ,
                        (int) bindAddressSize ,
                        &errorCode            ) == 0 )
    {
        // Did we ask the O/S to assign a port?
        if ( 0 == m_localAddress.GetPortInHostByteOrder() )
        {
            CIPAddress boundAddress;
            if ( GetBoundSocketAddress( sockid, boundAddress ) )
            {
                m_localAddress.SetPort( boundAddress.GetPort() );
                m_hostAddress.SetPortInHostByteOrder( boundAddress.GetPortInHostByteOrder() );
            }
        }

        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Successfully bound and opened socket at " + m_localAddress.AddressAndPortAsString() );
        SetReopenPending( false );
        RegisterForReadinessWake();
        ArmReadinessWake();
        openLock.EarlyUnlock();

        if ( !NotifyObservers( UDPSocketOpenedEvent ) ) return false;

        // We will now be requiring periodic updates to poll for data; with the readiness wake they only look again
        m_pulseGenerator->RequestPeriodicPulses( this, 0 != m_readinessId ? CSocketReadinessWaiter::FallbackPulseIntervalMs : GUCEF_PULSE_UPDATE_INTERVAL );

        return true;
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to bind to " + m_localAddress.AddressAndPortAsString() + ". Error code: " + CORE::Int32ToString( errorCode ) );
        CloseUdpDescriptor( _datalock, _data->sockid, sockid );
        MarkForReopen();
        openLock.EarlyUnlock();
        TSocketErrorEventData eData( errorCode );
        if ( !NotifyObservers( UDPSocketErrorEvent, &eData ) ) return false;

        if ( m_autoReopenOnError )
            m_pulseGenerator->RequestPeriodicPulses( this, GUCEF_PULSE_UPDATE_INTERVAL );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetOsLevelSocketReceiveBufferSize( UInt32 osLevelSocketReceiveBufferSize )
{GUCEF_TRACE;

    m_osLevelSocketReceiveBufferSize = osLevelSocketReceiveBufferSize;
    return ApplyOsLevelBufferSize( true, osLevelSocketReceiveBufferSize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetOsLevelSocketSendBufferSize( UInt32 osLevelSocketSendBufferSize )
{GUCEF_TRACE;

    m_osLevelSocketSendBufferSize = osLevelSocketSendBufferSize;
    return 0 == osLevelSocketSendBufferSize || ApplyOsLevelBufferSize( false, osLevelSocketSendBufferSize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::ApplyOsLevelBufferSize( bool isReceiveBuffer, UInt32 size ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == _data || 0 == _data->sockid )
        return true;

    const int option = isReceiveBuffer ? SO_RCVBUF : SO_SNDBUF;
    const int requested = size > (UInt32) GUCEF_INT32MAX ? GUCEF_INT32MAX : (int) size;

    int errorCode = 0;
    dvsocket_setsockopt( _data->sockid, SOL_SOCKET, option, (const char*) &requested, sizeof( requested ), &errorCode );
    UInt32 actual = ObtainOsLevelBufferSize( isReceiveBuffer, 0 );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    if ( actual < (UInt32) requested )
    {
        // with the right to do so the limit of the system can be exceeded
        int forceErrorCode = 0;
        dvsocket_setsockopt( _data->sockid, SOL_SOCKET, isReceiveBuffer ? SO_RCVBUFFORCE : SO_SNDBUFFORCE, (const char*) &requested, sizeof( requested ), &forceErrorCode );
        actual = ObtainOsLevelBufferSize( isReceiveBuffer, 0 );
    }
    #endif

    if ( actual < (UInt32) ( requested - requested / 4 ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "UDPSocket(" << CORE::PointerToString( this ) << "): Asked for an OS level socket " << ( isReceiveBuffer ? "receive" : "send" )
            << " buffer of " << requested << " bytes, the system gave " << actual << " bytes. Error code: " << errorCode );
    }
    return actual >= (UInt32) requested;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::ObtainOsLevelBufferSize( bool isReceiveBuffer, UInt32 sizeWhenUnknown ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == _data || 0 == _data->sockid )
        return sizeWhenUnknown;

    int errorCode = 0;
    int actual = 0;
    int actualParamSize = sizeof( actual );
    if ( 0 > dvsocket_getsockopt( _data->sockid, SOL_SOCKET, isReceiveBuffer ? SO_RCVBUF : SO_SNDBUF, (char*) &actual, &actualParamSize, &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "): Failed to obtain the OS level socket buffer size. Error code: " << errorCode );
        return sizeWhenUnknown;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    actual /= 2;    // the system reports the room it reserves, which is twice what was asked for
    #endif

    return (UInt32) actual;
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetOsLevelSocketReceiveBufferSize( void ) const
{GUCEF_TRACE;

    return ObtainOsLevelBufferSize( true, m_osLevelSocketReceiveBufferSize );
}

/*-------------------------------------------------------------------------*/

UInt32
CUDPSocket::GetOsLevelSocketSendBufferSize( void ) const
{GUCEF_TRACE;

    return ObtainOsLevelBufferSize( false, m_osLevelSocketSendBufferSize );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::SetDefaultMulticastInterface( const CIPv4Address& multicastInterface )
{GUCEF_TRACE;

    struct in_addr interface_addr;
    memset( &interface_addr, 0, sizeof( interface_addr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    interface_addr.S_un.S_addr = multicastInterface.GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    interface_addr.s_addr = multicastInterface.GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_MULTICAST_IF, (char*) &interface_addr, sizeof(interface_addr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to set default multicast interface " + multicastInterface.AddressAsString()
            + ". Error code: " + CORE::UInt32ToString( errorCode ) )
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Successfully set the default multicast interface to " +  multicastInterface.AddressAsString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Join( const CIPv4Address& multicastGroup ,
                  const CIPv4Address& srcAddr        )
{GUCEF_TRACE;

    struct ip_mreq_source imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.S_un.S_addr = srcAddr.GetAddress();
    imr.imr_interface.S_un.S_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.s_addr = srcAddr.GetAddress();
    imr.imr_interface.s_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to join multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming from " + srcAddr.AddressAsString()
            + ". Error code: " + CORE::UInt32ToString( errorCode ) )
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Joined multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming from " + srcAddr.AddressAsString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Join( const CIPv4Address& multicastGroup        ,
                  bool alwaysJoinOnAllNetworkInterfaces   ,
                  bool treatHostInterfaceOfAnyAsJoinOnAll )
{GUCEF_TRACE;

    if ( alwaysJoinOnAllNetworkInterfaces || ( treatHostInterfaceOfAnyAsJoinOnAll && ( 0 == m_hostAddress.GetFirstIPv4Address().GetAddress() ) ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Trying to joined multicast group " + multicastGroup.AddressAsString()
            + ", using all available network interfaces, for all data on the multicast group except explicit blocks" );

        CCom& allCom = CComCoreGlobal::Instance()->GetCom();

        CINetworkInterface::TIPv4InfoVector allIpInfo;
        if ( allCom.GetAllNetworkInterfaceIPInfo( allIpInfo ) )
        {
            bool totalSuccess = true;
            CINetworkInterface::TIPv4InfoVector::iterator i = allIpInfo.begin();
            while ( i != allIpInfo.end() )
            {
                totalSuccess = totalSuccess && JoinOnInterface( multicastGroup, (*i).ip );
                ++i;
            }
            return totalSuccess;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to obtain network interface info, falling back to the host bind interface" );
        }
    }

    return JoinOnInterface( multicastGroup, m_hostAddress.GetFirstIPv4Address() );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::JoinOnInterface( const CIPv4Address& multicastGroup           ,
                             const CIPv4Address& networkInterfaceToJoinOn )
{GUCEF_TRACE;

    struct ip_mreq imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_interface.S_un.S_addr = networkInterfaceToJoinOn.GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_interface.s_addr = networkInterfaceToJoinOn.GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to join multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + networkInterfaceToJoinOn.AddressAsString()
            + " aka " + CORE::UInt32ToString( networkInterfaceToJoinOn.GetAddress() ) + ":" + CORE::UInt16ToString( networkInterfaceToJoinOn.GetPort() ) + " in network format"
            + ", for all data on the multicast group except explicit blocks"
            + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Joined multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + networkInterfaceToJoinOn.AddressAsString() + ", for all data on the multicast group except explicit blocks" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Leave( const CIPv4Address& multicastGroup ,
                   const CIPv4Address& srcAddr        )
{GUCEF_TRACE;

    struct ip_mreq_source imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.S_un.S_addr = srcAddr.GetAddress();
    imr.imr_interface.S_un.S_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.s_addr = srcAddr.GetAddress();
    imr.imr_interface.s_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_DROP_SOURCE_MEMBERSHIP, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to leave multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming data from " + srcAddr.AddressAsString()
            + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Left multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming from " + srcAddr.AddressAsString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Leave( const CIPv4Address& multicastGroup )
{GUCEF_TRACE;

    struct ip_mreq imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_interface.S_un.S_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_interface.s_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_DROP_MEMBERSHIP, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to leave multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for all data on the multicast group"
            + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Left multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for all data on the multicast group" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::ChangeIPv6Membership( const CIPAddress& multicastGroup, bool join )
{GUCEF_TRACE;

    struct ipv6_mreq membership;
    memset( &membership, 0, sizeof( membership ) );
    const CIPv6Address group = multicastGroup.GetIPv6Address();
    memcpy( &membership.ipv6mr_multiaddr, group.GetBytes(), sizeof( membership.ipv6mr_multiaddr ) );
    membership.ipv6mr_interface = multicastGroup.GetScopeId();

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IPV6, join ? IPV6_JOIN_GROUP : IPV6_LEAVE_GROUP, (const char*) &membership, sizeof( membership ), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" << CORE::PointerToString( this ) << "): Failed to " << ( join ? "join" : "leave" ) << " multicast group "
            << multicastGroup.AddressAsString() << ". Error code: " << errorCode );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Join( const CIPAddress& multicastGroup )
{GUCEF_TRACE;

    if ( multicastGroup.IsIPv4() )
        return Join( multicastGroup.GetIPv4Address() );
    return multicastGroup.IsIPv6() && ChangeIPv6Membership( multicastGroup, true );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Leave( const CIPAddress& multicastGroup )
{GUCEF_TRACE;

    if ( multicastGroup.IsIPv4() )
        return Leave( multicastGroup.GetIPv4Address() );
    return multicastGroup.IsIPv6() && ChangeIPv6Membership( multicastGroup, false );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Block( const CIPv4Address& multicastGroup ,
                   const CIPv4Address& srcAddr        )
{GUCEF_TRACE;

    struct ip_mreq_source imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.S_un.S_addr = srcAddr.GetAddress();
    imr.imr_interface.S_un.S_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.s_addr = srcAddr.GetAddress();
    imr.imr_interface.s_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_BLOCK_SOURCE, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to block data for multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming data from " + srcAddr.AddressAsString()
            + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Blocking data for multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming from " + srcAddr.AddressAsString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::Unblock( const CIPv4Address& multicastGroup ,
                     const CIPv4Address& srcAddr        )
{GUCEF_TRACE;

    struct ip_mreq_source imr;
    memset( &imr, 0, sizeof( imr ) );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    imr.imr_multiaddr.S_un.S_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.S_un.S_addr = srcAddr.GetAddress();
    imr.imr_interface.S_un.S_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    imr.imr_multiaddr.s_addr = multicastGroup.GetAddress();
    imr.imr_sourceaddr.s_addr = srcAddr.GetAddress();
    imr.imr_interface.s_addr = m_hostAddress.GetFirstIPv4Address().GetAddress();
    #endif

    int errorCode = 0;
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_IP, IP_UNBLOCK_SOURCE, (char*) &imr, sizeof(imr), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed to unblock data for multicast group " + multicastGroup.AddressAsString()
            + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming data from " + srcAddr.AddressAsString()
            + ". Error code: " + CORE::UInt32ToString( errorCode ) );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Unblocking data for multicast group " + multicastGroup.AddressAsString()
        + ", using interface " + m_hostAddress.GetFirstIPv4Address().AddressAsString() + ", for data coming from " + srcAddr.AddressAsString() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::Close( bool shutdownOnly )
{GUCEF_TRACE;

    if ( shutdownOnly )
    {
        CloseSocket( true );
        return;
    }

    // A socket which is closed on purpose is not opened again, also not by a reopen which another thread has
    // already decided on
    {
        MT::CScopeMutex openLock( m_openLock );
        MT::CScopeMutex lock( _datalock );
        ++m_closeRequests;
        ++m_closesInProgress;
        m_isReopenPending = false;
    }

    if ( !CloseSocket( false ) )
        return;

    MT::CScopeMutex lock( _datalock );
    --m_closesInProgress;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::CloseSocket( bool shutdownOnly )
{GUCEF_TRACE;

    if ( IsActive() )
    {
        if ( !NotifyObservers( UDPSocketClosingEvent ) )
            return false;

        if ( !shutdownOnly )
        {
            // the waiter must not wait on a descriptor number the system may hand to the next socket
            UnregisterFromReadinessWake();

            // A socket close will trigger a shutdown sequence if one hasnt occured yet and will also free up the related
            // system resources
            SOCKET sockid = 0;
            {
                MT::CScopeMutex lock( _datalock );
                sockid = _data->sockid;
            }
            int errorCode = CloseUdpDescriptor( _datalock, _data->sockid, sockid );

            if ( 0 == errorCode )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Closed socket at " + m_localAddress.AddressAndPortAsString() );

                // We now no longer require periodic updates to poll for data
                if ( !m_autoReopenOnError )
                    m_pulseGenerator->RequestStopOfPeriodicUpdates( this );

                return NotifyObservers( UDPSocketClosedEvent );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): Failed close socket at " + m_localAddress.AddressAndPortAsString() );

                TSocketErrorEventData eData( errorCode );
                return NotifyObservers( UDPSocketErrorEvent, &eData );
            }
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "UDPSocket(" + CORE::PointerToString( this ) + "): shutting down socket at " + m_localAddress.AddressAndPortAsString() );
            MT::CScopeMutex lock( _datalock );
            shutdown( _data->sockid, 1 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsBlocking( void ) const
{GUCEF_TRACE;

    return _blocking;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsActive( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( _datalock );
    return _data->sockid > 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CUDPSocket::GetPort( void ) const
{GUCEF_TRACE;

    return m_localAddress.GetPortInHostByteOrder();
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetAutoReOpenOnError( bool autoReOpen )
{GUCEF_TRACE;

    m_autoReopenOnError = autoReOpen;
    if ( m_autoReopenOnError && IsReopenPending() )
        m_pulseGenerator->RequestPeriodicPulses( this, GUCEF_PULSE_UPDATE_INTERVAL );
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::MarkForReopen( void )
{GUCEF_TRACE;

    m_lastReopenAttempt = MT::PrecisionTickCount();
    SetReopenPending( true );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsReopenPending( void )
{GUCEF_TRACE;

    UInt32 closeRequests = 0;
    return IsReopenPending( closeRequests );
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::IsReopenPending( UInt32& closeRequests )
{GUCEF_TRACE;

    MT::CScopeMutex lock( _datalock );
    closeRequests = m_closeRequests;
    return m_isReopenPending && 0 == m_closesInProgress;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::MarkForReopenUnlessClosed( UInt32 closeRequests )
{GUCEF_TRACE;

    MT::CScopeMutex lock( _datalock );
    if ( closeRequests != m_closeRequests || 0 != m_closesInProgress )
        return;
    m_lastReopenAttempt = MT::PrecisionTickCount();
    m_isReopenPending = true;
}

/*-------------------------------------------------------------------------*/

void
CUDPSocket::SetReopenPending( bool isReopenPending )
{GUCEF_TRACE;

    MT::CScopeMutex lock( _datalock );
    m_isReopenPending = isReopenPending;
}

/*-------------------------------------------------------------------------*/

bool
CUDPSocket::GetAutoReOpenOnError( void ) const
{GUCEF_TRACE;

    return m_autoReopenOnError;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
