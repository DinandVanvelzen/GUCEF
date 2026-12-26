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

//-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------//

#include <assert.h>
#include <string.h>

#ifndef DVSTRUTILS_H
#include "dvstrutils.h"
#define DVSTRUTILS_H
#endif /* DVSTRUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H ? */

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#include "CTCPClientSocket.h"           /* Header with class for these utils */

#ifdef ACTIVATE_MEMORY_MANAGER
  #ifndef GUCEF_NEW_ON_H
  #include "gucef_new_on.h"   /* Use the GUCEF memory manager instead of the standard manager ? */
  #define GUCEF_NEW_ON_H
  #endif /* GUCEF_NEW_ON_H ? */
#endif /* ACTIVATE_MEMORY_MANAGER ? */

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

const CORE::CEvent CTCPClientSocket::ConnectingEvent = "GUCEF::COMCORE::CTCPClientSocket::ConnectingEvent";

//-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------//

#define MAX_PULSE_INTERVAL_IN_MS    10
#define BUFFER_READ_SIZE            16

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      struct with os implementation specific data
 */
struct CTCPClientSocket::STCPClientSockData
{
    SOCKET sockid;
    struct timeval timeout;         /* timeout for blocking operations */
};
typedef struct CTCPClientSocket::STCPClientSockData TTCPClientSockData;

//-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------//

CTCPClientSocket::CTCPClientSocket( CORE::PulseGeneratorPtr pulseGenerator ,
                                    bool blocking                          )
    : CTCPConnection()
    , _blocking( blocking )
    , _active( false )
    , datalock()
    , m_readbuffer()
    , m_receivedBuffer()
    , m_sendBuffer()
    , m_sendOpBuffer()
    , m_maxreadbytes( 0 )
    , m_hostAddress()
    , m_target()
    , m_isConnecting( false )
    , m_pulseGenerator( pulseGenerator )
    , m_coaleseDataSends( false )
    , m_maxUpdatesPerCycle( 10 )
    , m_autoReconnectOnError( false )
    , m_lastConnFailed( false )
    , m_useTcpKeepAlive( false )
    , m_maxKeepAliveProbeFails( 3 )
    , m_bytesReceived( 0 )
    , m_bytesTransmitted( 0 )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_nrOfConnects( 0 )
    , m_isBeingDestroyed( false )
{GUCEF_TRACE;

    RegisterEvents();

    _data = GUCEF_NEW TTCPClientSockData;
    assert( _data != GUCEF_NULL );
    memset( &_data->timeout, 0, sizeof( struct timeval ) );

    TEventCallback callback( this, &CTCPClientSocket::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

CTCPClientSocket::CTCPClientSocket( bool blocking )
    : CTCPConnection()
    , _blocking( blocking )
    , _active( false )
    , datalock()
    , m_readbuffer()
    , m_receivedBuffer()
    , m_sendBuffer()
    , m_sendOpBuffer()
    , m_maxreadbytes( 0 )
    , m_hostAddress()
    , m_target()
    , m_isConnecting( false )
    , m_pulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_coaleseDataSends( false )
    , m_maxUpdatesPerCycle( 10 )
    , m_autoReconnectOnError( false )
    , m_lastConnFailed( false )
    , m_useTcpKeepAlive( false )
    , m_maxKeepAliveProbeFails( 3 )
    , m_bytesReceived( 0 )
    , m_bytesTransmitted( 0 )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_nrOfConnects( 0 )
    , m_isBeingDestroyed( false )
{GUCEF_TRACE;

    RegisterEvents();

    _data = GUCEF_NEW TTCPClientSockData;
    assert( _data != GUCEF_NULL );
    memset( &_data->timeout, 0, sizeof( struct timeval ) );

    TEventCallback callback( this, &CTCPClientSocket::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

CTCPClientSocket::~CTCPClientSocket()
{GUCEF_TRACE;

    m_isBeingDestroyed = true;
    Close();
    GUCEF_DELETE _data;
    _data = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::IsActive( void ) const
{GUCEF_TRACE;

        return _active;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::RegisterEvents( void )
{GUCEF_TRACE;

    ConnectingEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::IsBlocking( void ) const
{GUCEF_TRACE;

    return _blocking;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::SetMaxRead( UInt32 mr )
{GUCEF_TRACE;

    Lock();
    m_maxreadbytes = mr;
    Unlock();
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPClientSocket::GetMaxRead( void ) const
{GUCEF_TRACE;
        return m_maxreadbytes;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::CloseToConnect( void )
{GUCEF_TRACE;

    Lock();
    const UInt32 nrOfConnects = m_nrOfConnects;
    Unlock();

    if ( !CloseImp() )
        return false;

    // a connect made meanwhile, by an observer of the DisconnectedEvent, stands
    Lock();
    if ( nrOfConnects == m_nrOfConnects )
        return true;
    Unlock();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::Reconnect( bool blocking )
{GUCEF_TRACE;

    // closing and connecting raise events, which observers get without the lock of this socket
    if ( !CloseToConnect() )
        return false;

    bool isDestroyed = false;
    return Connect( blocking, isDestroyed );
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::ConnectTo( const CORE::CString& remoteaddr ,
                             UInt16 port                     ,
                             bool blocking                   )
{GUCEF_TRACE;

    if ( remoteaddr.Length() == 0 ) return false;

    CIPAddress ipAddress;
    if ( ipAddress.FromString( CORE::ResolveVars( remoteaddr ) ) )
    {
        // the port that is given separately goes before one in the text
        ipAddress.SetPortInHostByteOrder( port );
        return ConnectTo( ipAddress, blocking );
    }

    // Don't bother trying to connect if the DNS resolution fails
    CHostAddress remoteAddress;

    if ( !remoteAddress.SetHostnameAndPort( remoteaddr, port ) )
        return false;

    if ( !CloseToConnect() )
        return false;

    m_hostAddress = remoteAddress;
    bool isDestroyed = false;
    bool success = Connect( blocking, isDestroyed );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::ConnectTo( const CIPv4Address& address ,
                             bool blocking             )
{GUCEF_TRACE;

    if ( !CloseToConnect() )
        return false;

    m_hostAddress = address;
    bool isDestroyed = false;
    bool success = Connect( blocking, isDestroyed );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::ConnectTo( const CHostAddress& address ,
                             bool blocking               )
{GUCEF_TRACE;

    if ( !CloseToConnect() )
        return false;

    m_hostAddress = address;
    bool isDestroyed = false;
    bool success = Connect( blocking, isDestroyed );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::ConnectTo( const CIPAddress& address ,
                             bool blocking             )
{GUCEF_TRACE;

    if ( !address.IsValid() )
        return false;
    if ( address.IsIPv4() )
        return ConnectTo( address.GetIPv4Address(), blocking );

    CHostAddress hostAddress;
    hostAddress = address;
    return ConnectTo( hostAddress, blocking );
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::CloseFailedDescriptor( void )
{GUCEF_TRACE;

    int errorCode = 0;
    dvsocket_closesocket( _data->sockid, &errorCode );
    _data->sockid = INVALID_SOCKET;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::Connect( bool blocking, bool& isDestroyed )
{GUCEF_TRACE;

    isDestroyed = false;

    // an observer of the DisconnectedEvent of the destructor cannot connect anymore
    if ( m_isBeingDestroyed )
    {
        Unlock();
        return false;
    }
    ++m_nrOfConnects;

    _active = true;

    // IPv6 when that is all the host has
    if ( m_hostAddress.GetIPv4Addresses().empty() && !m_hostAddress.GetIPv6Addresses().empty() )
        m_target = m_hostAddress.GetFirstIPAddress();
    else
        m_target = CIPAddress( m_hostAddress.GetRandomIPv4Address() );
    const int socketFamily = m_target.IsIPv6() ? AF_INET6 : AF_INET;

    int errorCode = 0;
    _data->sockid = CreateSocketForFamily( socketFamily ,
                                           SOCK_STREAM  ,
                                           errorCode    );

    // Check for an error
    if ( errorCode != 0 )
    {
        // After a socket error you must always close the connection.
        _active = false;
        m_lastConnFailed = true;

        // Notify our users of the error
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " + CORE::Int32ToString( errorCode ) );

        Unlock();

        TSocketErrorEventData eData( errorCode );
        isDestroyed = !NotifyObservers( SocketErrorEvent, &eData );
        return false;
    }

    if ( _data->sockid == INVALID_SOCKET )
    {
        Unlock();
        return false;
    }

    /* Set the desired blocking mode */
    if ( !SetBlockingMode( _data->sockid ,
                           _blocking     ) )
    {
        _active = false;
        CloseFailedDescriptor();
        Unlock();
        return false;
    }

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Using IP " + m_target.AddressAsString() + " for target " + m_hostAddress.GetHostname() );

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    int noDelayFlag = (m_coaleseDataSends ? 0 : 1);   // TCP_NODELAY switches the Nagle algorithm off: no coalescing is 1
    if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_TCP, TCP_NODELAY, (char*) &noDelayFlag, sizeof(noDelayFlag), &errorCode ) )
    {
        _active = m_lastConnFailed = false;

        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::ToString( this ) + "): Failed to set no delay mode \"" + CORE::BoolToString( m_coaleseDataSends )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
        CloseFailedDescriptor();
        Unlock();
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::ToString( this ) + "): Successfully set no delay mode \"" + CORE::BoolToString( m_coaleseDataSends ) + "\" on socket" );

    #else
        // TCP_NODELAY is not supported in Emscripten/WebAssembly
        // WebSockets don't have the concept of Nagle's algorithm
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::ToString( this ) + "): TCP_NODELAY not supported in WebAssembly environment, skipping" );
    #endif

    int allowAddressReuse = 1;
    if ( 0 > dvsocket_setsockopt( _data->sockid, SOL_SOCKET, SO_REUSEADDR, (const char*) &allowAddressReuse, sizeof(int), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to set address reuse mode \"" + CORE::BoolToString( allowAddressReuse != 0 )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    else
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Successfully set address reuse mode \"" + CORE::BoolToString( allowAddressReuse != 0 ) + "\" on socket" );

    #ifdef SO_REUSEPORT
    int allowPortReuse = 1;
    if ( 0 > dvsocket_setsockopt( _data->sockid, SOL_SOCKET, SO_REUSEPORT, (const char*) &allowPortReuse, sizeof(int), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to set port reuse mode \"" + CORE::BoolToString( allowPortReuse != 0 )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    else
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Successfully set port reuse mode \"" + CORE::BoolToString( allowPortReuse != 0 ) + "\" on socket" );
    #endif

    int keepAlive = (m_useTcpKeepAlive ? 1 : 0);
    if ( 0 > dvsocket_setsockopt( _data->sockid, SOL_SOCKET, SO_KEEPALIVE, (const char*) &keepAlive, sizeof(int), &errorCode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to set keep alive mode \"" + CORE::BoolToString( m_useTcpKeepAlive )
            + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    }
    else
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Successfully set keep alive mode \"" + CORE::BoolToString( m_useTcpKeepAlive ) + "\" on socket" );

    //int maxFails = (int)m_maxKeepAliveProbeFails;
    //if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_TCP, TCP_KEEPCNT, (const char*) &maxFails, sizeof(int), &errorCode ) )
    //{
    //    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to set keep alive max probe failures \"" + CORE::Int32ToString( maxFails )
    //        + "\" on socket. Error code: " + CORE::UInt32ToString( errorCode ) );
    //}
    //else
    //GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Successfully set keep alive max probe failures \"" + CORE::Int32ToString( maxFails ) + "\" on socket" );

	/*
	 *      We now attempt to create a connection.
	 */
    TSocketAddress targetAddress;
    const UInt32 targetAddressSize = ToSocketAddress( m_target, socketFamily, targetAddress );
    if ( dvsocket_connect( _data->sockid           ,
                           &targetAddress.generic  ,
                           (int) targetAddressSize ,
                           &errorCode              ) == SOCKET_ERROR )
    {
        // It is normal for DVSOCKET_EWOULDBLOCK (Windows) or DVSOCKET_EINPROGRESS (Linux) to be reported
        // as the result from calling connect on a nonblocking SOCK_STREAM socket, since some time must elapse
        // for the connection to be established.
        if ( errorCode != DVSOCKET_EWOULDBLOCK && errorCode != DVSOCKET_EINPROGRESS )
        {
            // After a socket error you must always close the connection.
            _active = false;
            m_lastConnFailed = true;
            CloseFailedDescriptor();
            Unlock();

            // Check for an error
            if ( errorCode != 0 )
            {
                // Notify our users of the error
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " + CORE::Int32ToString( errorCode ) );
                TSocketErrorEventData eData( errorCode );
                isDestroyed = !NotifyObservers( SocketErrorEvent, &eData );
            }
            return false;
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Connecting to " + m_hostAddress.HostnameAndPortAsString() );

            m_readbuffer.Clear();

            m_isConnecting = true;

            // the end of the connect makes the socket writable: that wakes the owner
            RegisterForReadinessWake();
            ArmReadinessWake();

            Unlock();

            // an observer of the events from here on can destroy this object
            if ( !NotifyObservers( ConnectingEvent ) )
            {
                isDestroyed = true;
                return false;
            }

            // Check if the caller wants this specific call to act as a blocking call but has the socket set as non-blocking
            if ( !_blocking && blocking )
            {
                while ( m_isConnecting && _active )
                {
                    // We will manually cycle here to wait for the call to complete
                    if ( !Service() )
                    {
                        isDestroyed = true;
                        return false;
                    }

                    if ( m_isConnecting && _active )
                        MT::PrecisionDelay( 25 );
                }
            }

            // with the readiness wake the periodic pulses only look again: the connect, received data and room to
            // send wake the owner, so the pulse generator's task sleeps while nothing happens
            m_pulseGenerator->RequestPeriodicPulses( this, 0 != m_readinessId ? CSocketReadinessWaiter::FallbackPulseIntervalMs : MAX_PULSE_INTERVAL_IN_MS );

            return true;
        }
    }

    // The connection exists as soon as the call returns: always for a blocking socket
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Connected to " << m_target.AddressAndPortAsString() );
    m_readbuffer.Clear();
    m_isConnecting = false;
    RegisterForReadinessWake();
    ArmReadinessWake();
    if ( !_blocking )
        m_pulseGenerator->RequestPeriodicPulses( this, 0 != m_readinessId ? CSocketReadinessWaiter::FallbackPulseIntervalMs : MAX_PULSE_INTERVAL_IN_MS );
    Unlock();

    // Observers hear of it without the lock of this socket: one of them may delete it or close the connection
    if ( !NotifyObservers( ConnectingEvent ) )
    {
        isDestroyed = true;
        return false;
    }
    // no ConnectedEvent for a connection an observer closed again
    if ( !_active )
        return false;
    if ( !NotifyObservers( ConnectedEvent ) )
    {
        isDestroyed = true;
        return false;
    }
    return _active;
}


/*-------------------------------------------------------------------------*/

const CORE::CString&
CTCPClientSocket::GetRemoteHostName( void ) const
{GUCEF_TRACE;

    return m_hostAddress.GetHostname();
}

/*-------------------------------------------------------------------------*/

UInt16
CTCPClientSocket::GetRemoteTCPPort( void ) const
{GUCEF_TRACE;

    return m_hostAddress.GetPortInHostByteOrder();
}

/*-------------------------------------------------------------------------*/

CIPv4Address
CTCPClientSocket::GetRemoteIP( void ) const
{GUCEF_TRACE;

    return m_target.GetIPv4Address();
}

/*-------------------------------------------------------------------------*/

CIPAddress
CTCPClientSocket::GetRemoteIPAddress( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::CheckRecieveBuffer( void )
{GUCEF_TRACE;

    if ( !_blocking && _active )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Checking the recieve buffer for incoming data" );

        Lock();

        /*
         *      Since this is a non-blocking socket we need to poll for received data
         */
        int bytesrecv;
        int errorcode = 0;
        UInt32 readblocksize;
        m_maxreadbytes > 0 ? readblocksize = m_maxreadbytes : readblocksize = 1024;

        // reset our logical data size delimiter
        m_readbuffer.SetDataSize( 0 );

        do
        {
            // make sure the buffer can hold another read block
            m_readbuffer.SetBufferSize( m_readbuffer.GetDataSize()+readblocksize, false );

            // read an additional block
            bytesrecv = dvsocket_recv( _data->sockid                                                                ,
                                       static_cast<char*>(m_readbuffer.GetBufferPtr()) + m_readbuffer.GetDataSize() ,
                                       readblocksize                                                                ,
                                       0                                                                            ,
                                       &errorcode                                                                   );

            // A non-blocking socket which has been read empty reports that nothing more can be read right now,
            // which is the normal end of a read cycle when the amount of data was an exact multiple of the block size
            if ( bytesrecv == SOCKET_ERROR && DVSOCKET_EWOULDBLOCK == errorcode )
                break;

            // Check for an error
            if ( ( bytesrecv == SOCKET_ERROR ) || ( errorcode != 0 ) )
            {
                m_lastConnFailed = true;
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " + CORE::Int32ToString( errorcode ) );

                // Observers run without the lock of this socket: one of them may delete it
                Unlock();

                // Notify our users of the error
                TSocketErrorEventData eData( errorcode );
                if ( !NotifyObservers( SocketErrorEvent, &eData ) ) return false;

                // After a socket error you must always close the connection.
                return CloseImp();
            }
            else
            if ( bytesrecv == 0 )
            {
                // What was read earlier in this cycle is delivered first: the server sent it and closed right after, so the data and
                // the end of the connection are both there. The end of the connection is seen again by the read of the next cycle
                if ( m_readbuffer.GetDataSize() > 0 )
                    break;

                // For the purpose of reconnecting we consider the connection failed if is closed for any reason other than
                // purposefully closing it on the client's side as the reconnect setting indicates the intent of a persistent connection
                m_lastConnFailed = true;

                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): The server has closed the connection" );

                // The connection has been closed on us. Observers hear of that without the lock of this socket
                Unlock();
                return CloseImp();
            }

            // Increase the logical data size delimiter by the amount we just copied into the buffer
            m_readbuffer.SetDataSize( m_readbuffer.GetDataSize() + bytesrecv );
            m_bytesReceived += bytesrecv;

            // Is there a limit on the number of bytes we want to read ?
            if ( m_maxreadbytes > 0 )
            {
                // Check to make sure we do not exceed the maximum
                if ( m_maxreadbytes <= m_readbuffer.GetDataSize() )
                {
                    // This is a busy socket, don't yield to the scheduler
                    m_pulseGenerator->RequestImmediatePulse();
                    break;
                }
            }
        }
        while ( bytesrecv == readblocksize );

        if ( m_readbuffer.GetDataSize() > 0 )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Received " << m_readbuffer.GetDataSize() << " bytes" );

            // Observers hear of the data without the lock of this socket: one of them may delete it. The data moves to the
            // buffer only this thread uses, so a close or connect from another thread meanwhile leaves it alone. The two
            // buffers trade places every time, both keep the memory they have for the next reads
            m_receivedBuffer.Swap( m_readbuffer );
            Unlock();

            CORE::CDynamicBuffer linkedBuffer;
            linkedBuffer.LinkTo( m_receivedBuffer.GetConstBufferPtr(), m_receivedBuffer.GetDataSize() );
            TDataRecievedEventData cData( &linkedBuffer );
            if ( !NotifyObservers( DataRecievedEvent, &cData ) ) return false;
        }
        else
            Unlock();
    }

    return true;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::OnPulse( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    Service();
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::Service( void )
{GUCEF_TRACE;

    if ( !_active && m_autoReconnectOnError && m_lastConnFailed && !m_isConnecting )
    {
        // nothing to close first, unless another thread connected in the meantime
        bool isDestroyed = false;
        Lock();
        if ( !_active )
            Connect( false, isDestroyed );
        else
            Unlock();
        if ( isDestroyed )
            return false;
    }

    if ( !_blocking && _active )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Pulse received" );

        fd_set writefds;     /* Setup the write variable for the select function */
        fd_set readfds;      /* Setup the read variable for the select function */
        fd_set exceptfds;    /* Setup the except variable for the select function */

        FD_ZERO( &writefds );
        FD_ZERO( &readfds );
        FD_ZERO( &exceptfds );

        Lock();

        FD_SET( _data->sockid, &writefds );
        FD_SET( _data->sockid, &readfds );
        FD_SET( _data->sockid, &exceptfds );

        int errorCode = 0;
        int selectResult = dvsocket_select( (int)_data->sockid+1 ,
                                            &readfds             ,
                                            &writefds            ,
                                            &exceptfds           ,
                                            &_data->timeout      ,
                                            &errorCode           );

        if ( selectResult != SOCKET_ERROR )
        {
            // something happened on the socket

            if ( FD_ISSET( _data->sockid, &exceptfds ) )
            {
                // This set is watched for "exceptional conditions".
                // In practice, only one such exceptional condition is common: the availability of out-of-band (OOB) data for reading from a TCP socket.
                // (One other less common case where select() indicates an exceptional condition occurs with pseudoterminals in packet mode;
                // see tty_ioctl().) After select() has returned, exceptfds will be cleared of all file descriptors except for those for which an
                // exceptional condition has occurred.

                m_lastConnFailed = true;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): An exception flag was set on the socket file descriptor. Typically this signals out-of-band data" );
                Unlock();

                TSocketErrorEventData eData( errorCode );
                if ( !NotifyObservers( SocketErrorEvent, &eData ) ) return false;

                return CloseImp();
            }

            // A connect in progress has finished once the socket is readable or writable, either way. Which way has to
            // be known before anything is read: a server can talk first, and its data must not come before the connect.
            if ( m_isConnecting && ( FD_ISSET( _data->sockid, &readfds ) || FD_ISSET( _data->sockid, &writefds ) ) )
            {
                int connectError = 0;
                int optionSize = (int) sizeof( connectError );
                int getOptionError = 0;
                if ( 0 > dvsocket_getsockopt( _data->sockid, SOL_SOCKET, SO_ERROR, (char*) &connectError, &optionSize, &getOptionError ) )
                    connectError = getOptionError;

                if ( 0 != connectError )
                {
                    m_lastConnFailed = true;
                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): The connection could not be made: " + CORE::Int32ToString( connectError ) );
                    Unlock();

                    TSocketErrorEventData eData( connectError );
                    if ( !NotifyObservers( SocketErrorEvent, &eData ) ) return false;

                    return CloseImp();
                }

                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket is now connected to the server, TCP channel established" );

                // We are now connected. Observers hear of it without the lock of this socket: one of them may delete it
                m_isConnecting = false;
                Unlock();
                if ( !NotifyObservers( ConnectedEvent ) ) return false;
                Lock();

                // An observer may have closed the connection again
                if ( !_active )
                {
                    Unlock();
                    return true;
                }
            }

            if ( FD_ISSET( _data->sockid, &readfds ) )
            {
                /* data can be read from the socket */
                // CheckRecieveBuffer() takes the lock itself and gives it up before observers hear of the data.
                // false means this object was deleted by one of the observers, we must not touch it anymore
                Unlock();
                if ( !CheckRecieveBuffer() )
                    return false;
                Lock();

                // closed meanwhile, by an observer or because the connection ended
                if ( !_active )
                {
                    Unlock();
                    return true;
                }
            }
        }
        else
        {
            m_lastConnFailed = true;
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured (select call failed): " + CORE::Int32ToString( errorCode ) );
            Unlock();

           /* select call failed */
            TSocketErrorEventData eData( errorCode );
            if ( !NotifyObservers( SocketErrorEvent, &eData ) ) return false;

            return CloseImp();
        }

        // Check if we still have data queued to be sent,..
        while ( m_sendBuffer.HasBufferedData() )
        {
            // read an entire block
            if ( 0 != m_sendBuffer.ReadBlockTo( m_sendOpBuffer ) )
            {
                // We will try looping until we have transmitted all the data
                int error;
                UInt32 totalBytesSent = 0;
                Int32 wbytes;
                while ( totalBytesSent < m_sendOpBuffer.GetDataSize() )
                {
                    // perform a send, trying to send as much of the given data as possible
                    const Int8* data = static_cast< const Int8* >( m_sendOpBuffer.GetConstBufferPtr() );
                    Int32 remnant = m_sendOpBuffer.GetDataSize() - totalBytesSent;
                    wbytes = dvsocket_send( _data->sockid       ,
                                            data+totalBytesSent ,
                                            remnant             ,
                                            0                   ,
                                            &error              );
                    if ( wbytes != SOCKET_ERROR )
                    {
                        // we where able to send at least some of the data
                        totalBytesSent += wbytes;
                        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Succeeded in delayed sending " << wbytes << "bytes of queued data" );
                    }
                    else
                    {
                        // Socket error,..
                        // Check if we have to delay sending the data
                        if ( DVSOCKET_EWOULDBLOCK == error && !_blocking )
                        {
                            // Cannot send now,... try again next pulse
                            // We have to place remaining data we grabbed from the send buffer back in
                            // the send buffer in a FIFO manner
                            m_sendBuffer.WriteAtFrontOfQueue( data+totalBytesSent ,
                                                              remnant             ,
                                                              1                   );

                            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Unable to delayed send queued data at this time" );

                            // writable again ends the wait
                            ArmReadinessWake();
                            Unlock();
                            return true;
                        }
                        else
                        {
                            m_lastConnFailed = true;
                            Unlock();

                            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " + CORE::Int32ToString( error ) );

                            TSocketErrorEventData eData( error );
                            if ( !NotifyObservers( SocketErrorEvent, &eData ) ) return false;

                            return CloseImp();
                        }
                    }
                }
            }
        }

        ArmReadinessWake();
        Unlock();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::Close( void )
{GUCEF_TRACE;

    // This is an explicit close request so clear the last fail flag to prevent reconnects
    m_lastConnFailed = false;

    CloseImp();
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::CloseImp( void )
{GUCEF_TRACE;

    /*
     *      close the socket connection
     */
    Lock();
    if ( IsActive() )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Closing active socket" );

        // the waiter must not wait on a descriptor number the system may hand to the next socket
        UnregisterFromReadinessWake();

        /* prevent any further sends on the socket */
        shutdown( _data->sockid ,
                  1             );

        /* close the socket, this de-allocates the winsock buffers for the socket */
        int errorCode;
        if ( 0 != dvsocket_closesocket( _data->sockid, &errorCode ) )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): closesocket() failed. ErrorCode: " + CORE::Int32ToString( errorCode ) );
        }
        _active = false;
        m_isConnecting = false;

        // Wipe the buffers
        m_sendBuffer.Clear( false );
        m_sendOpBuffer.Clear( false );
        m_readbuffer.Clear( false );

        if ( !m_lastConnFailed || ( !m_autoReconnectOnError && m_lastConnFailed ) )
            m_pulseGenerator->RequestStopOfPeriodicUpdates( this );

        Unlock();

        if ( !NotifyObservers( DisconnectedEvent ) ) return false;
    }
    else
        Unlock();

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::Send( const void* dataSource ,
                        const UInt32 dataSize  )
{GUCEF_TRACE;

    return Send( dataSource ,
                 dataSize   ,
                 0          );
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPClientSocket::GetBufferedDataToSendInBytes( void ) const
{GUCEF_TRACE;

    Lock();
    UInt32 bBytes = m_sendBuffer.GetBufferedDataSizeInBytes();
    Unlock();
    return bBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPClientSocket::GetBytesReceived( bool resetCounter )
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
CTCPClientSocket::GetBytesTransmitted( bool resetCounter )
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

bool
CTCPClientSocket::Send( const void* data ,
                        UInt32 length    ,
                        UInt32 timeout   )
{GUCEF_TRACE;

    if ( IsActive() )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Sending data of length " << length << " with timeout " << timeout );

        // notify observers that we are sending data, without the lock of this socket: one of them may delete it
        CORE::CDynamicBuffer linkedBuffer;
        linkedBuffer.LinkTo( data, length );
        TDataRecievedEventData cData( &linkedBuffer );
        if ( !NotifyObservers( DataSentEvent, &cData ) ) return false;

        Lock();

        // Check if we still have data queued to be sent,..
        // TCP has to be in-order so we will have to queue the new data behind the already queued data
        if ( m_sendBuffer.HasBufferedData() )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Delaying sending of data because there is still data queued to be send from the previous send" );
            m_sendBuffer.Write( data, 1, length );
            ArmReadinessWake();
            Unlock();
            return true;
        }

        // We will try looping until we have transmitted all the data
        int error = 0;
        UInt32 totalBytesSent = 0;
        Int32 wbytes = 0;
        while ( totalBytesSent < length )
        {
            // perform a send, trying to send as much of the given data as possible
            Int32 remnant = length - totalBytesSent;
            wbytes = dvsocket_send( _data->sockid                 ,
                                    ((Int8*)data)+totalBytesSent  ,
                                    remnant                       ,
                                    0                             ,
                                    &error                        );
            if ( wbytes != SOCKET_ERROR )
            {
                // we where able to send at least some of the data
                totalBytesSent += wbytes;
                m_bytesTransmitted += wbytes;

                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Succeeded in sending " << wbytes << " bytes of data" );
            }
            else
            {
                // Socket error,..
                // Check if we have to delay sending the data
                if ( DVSOCKET_EWOULDBLOCK == error && !_blocking )
                {
                    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "CTCPClientSocket(" << CORE::PointerToString( this ) << "): Delaying sending of data" );
                    m_sendBuffer.Write( ((Int8*)data)+totalBytesSent, 1, remnant );

                    // The remainder is queued, it will be sent when the socket can take more data.
                    // Without leaving the loop the same remainder would be queued again on every iteration
                    ArmReadinessWake();
                    break;
                }
                else
                {
                    m_lastConnFailed = true;
                    Unlock();

                    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Socket error occured: " + CORE::Int32ToString( error ) );

                    TSocketErrorEventData eData( error );
                    NotifyObservers( SocketErrorEvent, &eData );
                    return false;
                }
            }
        }

        Unlock();
        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTCPClientSocket::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;

    return datalock.Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTCPClientSocket::Unlock( void ) const
{GUCEF_TRACE;

    return datalock.Unlock();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTCPClientSocket::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static CORE::CString typeName = "GUCEF::COMCORE::CTCPClientSocket";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::SetUseTcpSendCoalescing( bool coaleseData )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN  )

    if ( _active )
    {
        int errorCode = 0;
        int flag = (coaleseData ? 0 : 1);   // TCP_NODELAY switches the Nagle algorithm off: no coalescing is 1
        if ( 0 > dvsocket_setsockopt( _data->sockid, IPPROTO_TCP, TCP_NODELAY, (char*) &flag, sizeof(flag), &errorCode ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::ToString( this ) + "): Failed to apply data coalescing (TCP_NODELAY) setting \""
                + CORE::ToString( coaleseData ) + "\" to active socket. ErrorCode: " + CORE::ToString( errorCode ) );
            return false;
        }
    }

    m_coaleseDataSends = coaleseData;
    return true;

    #else

    // TCP_NODELAY is not supported in Emscripten/WebAssembly
    // WebSockets don't have the concept of Nagle's algorithm
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTCPClientSocket(" + CORE::ToString( this ) + "): TCP_NODELAY not supported in WebAssembly environment, skipping" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::GetUseTcpSendCoalescing( void ) const
{GUCEF_TRACE;

    return m_coaleseDataSends;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::GetTcpNoDelayOfSocket( bool& noDelay ) const
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    if ( !_active || GUCEF_NULL == _data )
        return false;
    int flag = 0;
    int optionSize = (int) sizeof( flag );
    int errorCode = 0;
    if ( 0 > dvsocket_getsockopt( _data->sockid, IPPROTO_TCP, TCP_NODELAY, (char*) &flag, &optionSize, &errorCode ) )
        return false;
    noDelay = 0 != flag;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::SetUseTcpKeepAlive( bool keepAlive )
{
    if ( _active )
    {
        int errorCode = 0;
        int flag = (keepAlive ? 1 : 0);
        if ( 0 > dvsocket_setsockopt( _data->sockid, SOL_SOCKET, SO_KEEPALIVE, (const char*) &flag, sizeof(flag), &errorCode ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to apply keep alive (TCP_NODELAY) setting \""
                + CORE::BoolToString( keepAlive ) + "\" to active socket. ErrorCode: " + CORE::Int32ToString( errorCode ) );
            return false;
        }
    }

    m_useTcpKeepAlive = keepAlive;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::GetUseTcpKeepAlive( void ) const
{
    return m_useTcpKeepAlive;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::SetTcpKeepAliveProbeFailMax( UInt8 maxFails )
{
    // @TODO

    //if ( _active )
    //{
    //    int errorCode = 0;
    //    int flag = (int)maxFails;
    //    if ( 0 > ( _data->sockid, IPPROTO_TCP, TCP_KEEPCNT, (const char*) &flag, sizeof(flag), &errorCode ) )
    //    {
    //        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTCPClientSocket(" + CORE::PointerToString( this ) + "): Failed to apply max keep alive probe failures setting \""
    //            + CORE::Int32ToString( flag ) + "\" to active socket. ErrorCode: " + CORE::Int32ToString( errorCode ) );
    //        return false;
    //    }
    //}

    //m_maxKeepAliveProbeFails = maxFails;
    //return true;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt8
CTCPClientSocket::GetTcpKeepAliveProbeFailMax( void ) const
{
    return m_maxKeepAliveProbeFails;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::SetAutoReconnectOnError( bool autoReconnect )
{GUCEF_TRACE;

    m_autoReconnectOnError = autoReconnect;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::GetAutoReconnectOnError( void ) const
{GUCEF_TRACE;

    return m_autoReconnectOnError;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::SetUseReadinessWake( bool useReadinessWake )
{GUCEF_TRACE;

    m_useReadinessWake = useReadinessWake;
}

/*-------------------------------------------------------------------------*/

bool
CTCPClientSocket::GetUseReadinessWake( void ) const
{GUCEF_TRACE;

    return m_useReadinessWake;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::RegisterForReadinessWake( void )
{GUCEF_TRACE;

    UnregisterFromReadinessWake();
    if ( _blocking || m_pulseGenerator.IsNULL() )
        return;
    if ( m_readinessWaiter.IsNULL() )
        m_readinessWaiter = CComCoreGlobal::Instance()->GetSocketReadinessWaiter();
    if ( m_readinessWaiter.IsNULL() )
        return;

    // asked for by this socket's owner, or by the owner of the pulse generator for every socket on it
    if ( !m_useReadinessWake && !m_readinessWaiter->IsEnabledForPulseGenerator( m_pulseGenerator ) )
        return;
    m_readinessId = m_readinessWaiter->Register( (UInt64) _data->sockid, m_pulseGenerator );
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::ArmReadinessWake( void )
{GUCEF_TRACE;

    if ( 0 == m_readinessId || !_active )
        return;
    UInt32 interest = CSocketReadinessWaiter::ReadinessRead;
    if ( m_isConnecting || m_sendBuffer.HasBufferedData() )
        interest |= CSocketReadinessWaiter::ReadinessWrite;
    m_readinessWaiter->Arm( m_readinessId, interest );
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::UnregisterFromReadinessWake( void )
{GUCEF_TRACE;

    if ( 0 == m_readinessId )
        return;
    m_readinessWaiter->Unregister( m_readinessId );
    m_readinessId = 0;
}

/*-------------------------------------------------------------------------*/

void
CTCPClientSocket::SetMaxUpdatesPerCycle( UInt32 maxUpdates )
{GUCEF_TRACE;

    m_maxUpdatesPerCycle = maxUpdates;
}

/*-------------------------------------------------------------------------*/


UInt32
CTCPClientSocket::GetMaxUpdatesPerCycle( void ) const
{GUCEF_TRACE;

    return m_maxUpdatesPerCycle;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
