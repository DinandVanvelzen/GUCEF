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

#include <string.h>                     /* standard string utils */
#include <errno.h>
#ifdef __APPLE__
#include <stdlib.h>
#else
#include <malloc.h>                     /* Memory management */
#endif

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "dvstrutils.h"                 /* my own string utils */
#include "tsprinting.h"			/* threadsafe printing */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"              /* we want the log manager for its defines */
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_COMCORE_CIPV4ADDRESS_H
#include "gucefCOMCORE_CIPv4Address.h"
#define GUCEF_COMCORE_CIPV4ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV4ADDRESS_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#include "CTCPServerSocket.h"           /* this file's header */

#ifndef GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H
#include "gucefCOMCORE_CTlsProviderRegistry.h"
#define GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H
#endif /* GUCEF_COMCORE_CTLSPROVIDERREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      DEFINES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_TCP_RELISTEN_PAUSE_IN_MS                      1000   // between attempts to listen again after a failure

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CTCPServerSocket::ClientConnectedEvent = "GUCEF::COMCORE::CTCPServerSocket::ClientConnectedEvent";
const CORE::CEvent CTCPServerSocket::ClientDisconnectedEvent = "GUCEF::COMCORE::CTCPServerSocket::ClientDisconnectedEvent";
const CORE::CEvent CTCPServerSocket::ClientErrorEvent = "GUCEF::COMCORE::CTCPServerSocket::ClientErrorEvent";
const CORE::CEvent CTCPServerSocket::ServerSocketOpenedEvent = "GUCEF::COMCORE::CTCPServerSocket::ServerSocketOpenedEvent";
const CORE::CEvent CTCPServerSocket::ServerSocketClosedEvent = "GUCEF::COMCORE::CTCPServerSocket::ServerSocketClosedEvent";
const CORE::CEvent CTCPServerSocket::ServerSocketErrorEvent = "GUCEF::COMCORE::CTCPServerSocket::ServerSocketErrorEvent";
const CORE::CEvent CTCPServerSocket::ServerSocketClientErrorEvent = "GUCEF::COMCORE::CTCPServerSocket::ServerSocketClientErrorEvent";
const CORE::CEvent CTCPServerSocket::ServerSocketMaxConnectionsChangedEvent = "GUCEF::COMCORE::CTCPServerSocket::ServerSocketMaxConnectionsChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct STCPServerConData
{
    SOCKET sockid;
    CORE::CString clientip;
    CIPAddress clientAddress;
    struct timeval timeout;         /* timeout for blocking operations */
};
typedef struct STCPServerConData TTCPServerConData;

/*-------------------------------------------------------------------------*/

struct STCPServerSockData
{
    SOCKET sockid;           /* Winsock socket number */
    UInt32 maxcon;           /* maximum number of connections for this server socket */
    bool blocking;           /* is this a blocking or non-blocking server ? */
    struct timeval timeout;  /* timeout for blocking operations */
};
typedef struct STCPServerSockData TTCPServerSockData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CTCPServerSocket::CTCPServerSocket( const CORE::PulseGeneratorPtr& pulseGenerator ,
                                    bool blocking                                 ,
                                    UInt32 maxConnections                         )
    : CSocket()                               
    , _connections( maxConnections )
    , m_activeConnections() 
    , m_inactiveConnections()
    , _active( false )                        
    , _blocking( blocking )                   
    , m_port( 0 )
    , m_boundPort( 0 )
    , m_bindAddress()
    , m_bindIPAddress( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) )
    , m_bindAddressValid( true )
    , _datalock()
    , _timeout( 0 )
    , m_pulseGenerator( pulseGenerator )
    , m_maxUpdatesPerCycle( 10 )
    , m_autoReopenOnError( false )
    , m_lastListenFailed( false )
    , m_isListenSocketLost( false )
    , m_lastListenAttempt( 0 )
    , m_disconnectClientsIfIdle( false )
    , m_maxClientConnectionIdleTime( 600000 )
    , m_releaseIdleTimers( false )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_tlsSettings()
    , m_tlsProvider()
{GUCEF_TRACE;

    _data = GUCEF_NEW TTCPServerSockData;
    _data->blocking = blocking;
    _data->sockid = 0;
    _data->maxcon = maxConnections;

    _connections.reserve( maxConnections );

    TEventCallback callback( this, &CTCPServerSocket::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

CTCPServerSocket::CTCPServerSocket( bool blocking         ,
                                    UInt32 maxConnections )
    : CSocket()                               
    , _connections( maxConnections ) 
    , m_activeConnections() 
    , m_inactiveConnections()
    , _active( false )                        
    , _blocking( blocking )                   
    , m_port( 0 )
    , m_boundPort( 0 )
    , m_bindAddress()
    , m_bindIPAddress( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) )
    , m_bindAddressValid( true )
    , _datalock()                       
    , _timeout( 0 )
    , m_pulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_maxUpdatesPerCycle( 10 )
    , m_autoReopenOnError( false )
    , m_lastListenFailed( false )
    , m_isListenSocketLost( false )
    , m_lastListenAttempt( 0 )
    , m_disconnectClientsIfIdle( false )
    , m_maxClientConnectionIdleTime( 600000 )
    , m_releaseIdleTimers( false )
    , m_useReadinessWake( false )
    , m_readinessWaiter()
    , m_readinessId( 0 )
    , m_tlsSettings()
    , m_tlsProvider()
{GUCEF_TRACE;

    _data = GUCEF_NEW TTCPServerSockData;
    _data->blocking = blocking;
    _data->sockid = 0;
    _data->maxcon = maxConnections;

    _connections.reserve( maxConnections );

    TEventCallback callback( this, &CTCPServerSocket::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

CTCPServerSocket::~CTCPServerSocket()
{GUCEF_TRACE;

    /*
     *      Clean everything up
     */
    Close();

    /*
     *      Cleanup connection data
     */
    for ( UInt32 i=0; i<_connections.size(); ++i )
    {
        GUCEF_DELETE _connections[ i ];
    }
    _connections.clear();
    m_inactiveConnections.clear();
    m_activeConnections.clear();

    GUCEF_DELETE _data;
    _data = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::RegisterEvents( void )
{GUCEF_TRACE;

    ClientConnectedEvent.Initialize();
    ClientDisconnectedEvent.Initialize();
    ClientErrorEvent.Initialize();
    ServerSocketOpenedEvent.Initialize();
    ServerSocketClosedEvent.Initialize();
    ServerSocketErrorEvent.Initialize();
    ServerSocketClientErrorEvent.Initialize();
    ServerSocketMaxConnectionsChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTCPServerConnection*
CTCPServerSocket::GetConnectionBySocketId( UInt32 socketId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<_connections.size(); ++i )
    {
        if ( GUCEF_NULL != _connections[ i ] && socketId == _connections[ i ]->GetSocketID() )
        {
            return _connections[ i ];
        }
    }
	return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CTCPServerConnection*
CTCPServerSocket::GetConnection( UInt32 index )
{GUCEF_TRACE;

	return _connections[ index ];
}

/*-------------------------------------------------------------------------*/

/** Whether a call failed because what it was given is no socket anymore */
static bool
IsNoSocketError( int errorCode )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return WSAENOTSOCK == errorCode;
    #else
    return EBADF == errorCode || ENOTSOCK == errorCode;
    #endif
}

/*-------------------------------------------------------------------------*/

static bool
IsInterruptedCall( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return WSAEINTR == WSAGetLastError();
    #else
    return EINTR == errno;
    #endif
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::OnPulse( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( !_active && m_autoReopenOnError && m_lastListenFailed &&
         MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_lastListenAttempt ) >= GUCEF_TCP_RELISTEN_PAUSE_IN_MS )
    {
        m_lastListenAttempt = MT::PrecisionTickCount();
        Listen();
    }     
    
    // the connections which a close left behind: it may have run on a thread which does not pulse this socket
    if ( m_releaseIdleTimers )
    {
        m_releaseIdleTimers = false;
        Lock();
        for ( size_t n=0; n<_connections.size(); ++n )
            if ( GUCEF_NULL != _connections[ n ] )
                _connections[ n ]->UpdateIdleTimer();
        Unlock();
    }

    // connections live on while there is nothing to listen with
    if ( _active || !m_activeConnections.empty() )
    {
        /*
         *      Accept new incoming connections
         */
        AcceptClients();

        /*
         *      Update the client connections
         */
        if ( !_blocking )
        {
            TConnectionSet::iterator i = m_activeConnections.begin();
            while ( i != m_activeConnections.end() )
            {
                // the idle disconnect can be asked for, or no longer, at any time
                (*i)->UpdateIdleTimer();

                // false means the connection was deleted by an observer. Connections are owned by this socket
                // which makes it the one that got deleted, so there is nothing left for us to do
                if ( !(*i)->Update( m_maxUpdatesPerCycle ) )
                    return;
                ++i;
            }
            
            // If the update caused connnections to become (in)active in some way we deal with those here
            // Under the lock: a connection closed on another thread queues itself under it (OnClientConnectionClosed()),
            // and SendToAllClients() walks the active connections under it. The accepted ones first: a connection that
            // was accepted and closed since the last pulse (closed from within its ClientConnectedEvent, or by another
            // thread) is in both queues and ends among the inactive ones, where its place is free again
            Lock();
            while ( !m_almostActiveConnections.empty() )
            {
                CTCPServerConnection* connection = m_almostActiveConnections.front();
                m_inactiveConnections.erase( connection );
                m_activeConnections.insert( connection );
                m_almostActiveConnections.pop();
                connection->UpdateIdleTimer();
            }
            while ( !m_almostInactiveConnections.empty() )
            {
                // A connection that is active again was handed to a later client after this socket closed and listened
                // again (Close() moved it among the inactive ones already): the entry is of the close before that
                CTCPServerConnection* connection = m_almostInactiveConnections.front();
                if ( !connection->IsActive() )
                {
                    m_activeConnections.erase( connection );
                    m_inactiveConnections.insert( connection );
                    connection->UpdateIdleTimer();
                }
                m_almostInactiveConnections.pop();
            }
            Unlock();
        }

        // the next connection waiting to be accepted wakes the pulse generator. Not while no more can be accepted:
        // a waiting connection would wake it at every pulse, the periodic pulses look at it again
        if ( _active && 0 != m_readinessId && (UInt32) m_activeConnections.size() < _data->maxcon )
            m_readinessWaiter->Arm( m_readinessId, CSocketReadinessWaiter::ReadinessRead );
    }

    // last, as an observer of the error can destroy this object
    if ( m_isListenSocketLost )
        OnListenSocketLost();
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::OnListenSocketLost( void )
{GUCEF_TRACE;

    m_isListenSocketLost = false;
    if ( !_active )
        return;

    if ( 0 != m_readinessId )
        m_readinessWaiter->Unregister( m_readinessId );
    m_readinessId = 0;
    CloseFailedDescriptor();
    _active = false;

    // the same port again, also when the system had chosen it
    if ( 0 != m_boundPort )
        m_port = m_boundPort;
    m_lastListenFailed = true;
    m_lastListenAttempt = MT::PrecisionTickCount();

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: Lost the listening socket of port " << m_port );
    NotifyObservers( ServerSocketErrorEvent );
}

/*-------------------------------------------------------------------------*/

void 
CTCPServerSocket::SetDisconnectClientConnectionIfIdle( bool disconnectIfIdle )
{GUCEF_TRACE;

    m_disconnectClientsIfIdle = disconnectIfIdle;

    TConnectionSet::iterator i = m_activeConnections.begin();
    while ( i != m_activeConnections.end() )
    {
        (*i)->SetDisconnectIfIdle( disconnectIfIdle );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool 
CTCPServerSocket::GetDisconnectClientConnectionIfIdle( void ) const
{GUCEF_TRACE;

    return m_disconnectClientsIfIdle;
}

/*-------------------------------------------------------------------------*/

void 
CTCPServerSocket::SetClientConnectionMaxIdleDurationInMs( UInt32 maxIdleTimeInMs )
{GUCEF_TRACE;

    m_maxClientConnectionIdleTime = maxIdleTimeInMs;

    TConnectionSet::iterator i = m_activeConnections.begin();
    while ( i != m_activeConnections.end() )
    {
        (*i)->SetMaxIdleDurationInMs( maxIdleTimeInMs );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32 
CTCPServerSocket::GeClientConnectiontMaxIdleDurationInMs( void ) const 
{GUCEF_TRACE;

    return m_maxClientConnectionIdleTime;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::SetAutoReOpenOnError( bool autoReOpen )
{GUCEF_TRACE;

    m_autoReopenOnError = autoReOpen;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::GetAutoReOpenOnError( void ) const
{GUCEF_TRACE;

    return m_autoReopenOnError;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::SetUseReadinessWake( bool useReadinessWake )
{GUCEF_TRACE;

    m_useReadinessWake = useReadinessWake;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::GetUseReadinessWake( void ) const
{GUCEF_TRACE;

    return m_useReadinessWake;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::SetMaxUpdatesPerCycle( UInt32 maxUpdates )
{GUCEF_TRACE;

    m_maxUpdatesPerCycle = maxUpdates;
}

/*-------------------------------------------------------------------------*/


UInt32
CTCPServerSocket::GetMaxUpdatesPerCycle( void ) const
{GUCEF_TRACE;

    return m_maxUpdatesPerCycle;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::AcceptClients( void )
{GUCEF_TRACE;

    // every connection that waits is taken, not one per pulse: a burst of clients is not paced by the pulse interval.
    // Bounded, so that a flood cannot hold the thread
    for ( UInt32 i=0; i<MaxAcceptsPerCycle && _active && !m_isListenSocketLost; ++i )
    {
        if ( !AcceptClient() )
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::AcceptClient( void )
{GUCEF_TRACE;

    int s = 0;           /* s is where the data is stored from the select function */
    int nfds = 0;        /* This is used for Compatibility */
    
    fd_set conn;         /* Setup the read variable for the Select function */
    fd_set exceptfds;    /* Setup the except variable for the select function */

    FD_ZERO( &conn );       // Set the data in conn to nothing
    FD_ZERO( &exceptfds );

    FD_SET( _data->sockid, &conn );   // Tell it to get the data from the Listening Socket
    FD_SET( _data->sockid, &exceptfds );

    if ( !_data->blocking )
    {
        /*
         *  Because we are in non-blocking mode we must make sure the timeout
         *  structure is zero'd or it will block
         */
        memset( &_data->timeout, 0, sizeof( struct timeval ) );

        /*
         *      Up the nfds value by one, shouldnt be the same for each
         *      client that connects for compatibility reasons
         *      Doing a select first will ensure that we don't block on accept()
         */
        nfds = (int)_data->sockid+1;
        s = select( nfds            ,
                    &conn           ,
                    GUCEF_NULL      ,
                    &exceptfds      ,
                    &_data->timeout ); // Is there any data coming in?

        if ( s < 0 && !IsInterruptedCall() )
        {
            m_isListenSocketLost = true;
            return false;
        }

        if ( s > 0 ) /* Someone is trying to Connect */
        {
            // those accepted earlier in this pulse count, they are not among the active ones yet
            if ( (UInt32) ( m_activeConnections.size() + m_almostActiveConnections.size() ) >= _data->maxcon )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TCPServerSocket: More connections incoming than the allowed max, ignoring them. Max: " + CORE::UInt32ToString( _data->maxcon ) );
                return false;
            }
                
            // Not one whose close is still being told: its observers would get the end of the one before
            TConnectionSet::iterator i = m_inactiveConnections.begin();
            while ( i != m_inactiveConnections.end() )
            {
                CTCPServerConnection* clientcon = (*i);
                if ( !clientcon->IsActive() && !clientcon->m_closeBeingTold.Load() )
                {
                    int error = 0;
                    TSocketAddress clientAddress;
                    memset( &clientAddress, 0, sizeof( clientAddress ) );
                    int aint = sizeof( clientAddress );
                    clientcon->_data->sockid = dvsocket_accept( _data->sockid          ,
                                                                &clientAddress.generic ,
                                                                &aint                  ,
                                                                &error                 );
                    if ( INVALID_SOCKET == clientcon->_data->sockid )
                    {
                        clientcon->_data->sockid = 0;
                        if ( IsNoSocketError( error ) )
                            m_isListenSocketLost = true;
                        return false;
                    }

                    /*
                     *      Client Connected
                     *      Store the Ip of the Client that Just Connected.
                     */
                    FromSocketAddress( clientAddress, clientcon->_data->clientAddress );
                    clientcon->_data->clientip = clientcon->_data->clientAddress.AddressAsString();

                    /*
                     *      Set the socket into the desired mode of operation
                     *      ie blocking or non-blocking mode
                     */
                    if ( !SetBlockingMode( clientcon->_data->sockid ,
                                           _blocking                ) )
                    {
                        int closeError = 0;
                        dvsocket_closesocket( clientcon->_data->sockid, &closeError );
                        clientcon->_data->sockid = 0;
                        return false;
                    }
                    clientcon->_blocking = _blocking;

                    // every accepted connection starts with the default (no send coalescing, TCP_NODELAY on), whatever the
                    // client served before it asked for; the option is not inherited from the listening socket
                    clientcon->m_coaleseDataSends = false;
                    clientcon->ApplyTcpNoDelayOfSendCoalescing();

                    // The TLS of the client: a session that cannot be made ends the connection, the client is never served without it
                    TTlsSessionPtr tlsSession;
                    if ( !m_tlsProvider.IsNULL() )
                    {
                        CTlsError tlsError;
                        tlsSession = m_tlsProvider->CreateServerSession( m_tlsSettings, tlsError );
                        if ( tlsSession.IsNULL() || !tlsSession->Start() )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: TLS cannot be used for the client " + clientcon->GetRemoteIPAddress().AddressAndPortAsString() +
                                             ", closing its connection: " + ( tlsSession.IsNULL() ? tlsError.message : tlsSession->GetError().message ) );
                            int closeError = 0;
                            dvsocket_closesocket( clientcon->_data->sockid, &closeError );
                            clientcon->_data->sockid = 0;
                            return true;
                        }
                    }
                    clientcon->BeginTls( tlsSession, m_tlsSettings.GetHandshakeTimeoutInMs() );

                    clientcon->SetUserData( GUCEF_NULL );     // whoever handled the previous client is done with this object
                    if ( !_blocking )
                    {
                        /*
                         *  Because we are in non-blocking mode we must make sure the timeout
                         *  structure is zero'd or it will block
                         */
                        memset( &clientcon->_data->timeout, 0, sizeof( struct timeval ) );
                    }

                    clientcon->_active = true;
                    if ( 0 != m_readinessId )
                    {
                        clientcon->Lock();
                        clientcon->RegisterForReadinessWake( m_readinessWaiter );
                        clientcon->ArmReadinessWake();
                        clientcon->Unlock();
                    }
                    clientcon->SetMaxIdleDurationInMs( m_maxClientConnectionIdleTime );
                    clientcon->SetDisconnectIfIdle( m_disconnectClientsIfIdle );
                    clientcon->m_idleTimer.Reset();     // idle from now on, not since the client before

                    // no longer among the ones that take the next client: closed before this socket made it active (by
                    // another thread, or from within the event below) it is not inactive again before its close was told
                    m_inactiveConnections.erase( clientcon );
                    m_almostActiveConnections.push( clientcon );

                    /*
                     *      Call the on client connect event handler
                     */
                    struct SConnectionInfo eData;
                    eData.hostAddress = clientcon->GetRemoteHostAddress();
                    eData.connection = clientcon;
                    eData.connectionIndex = clientcon->GetConnectionIndex();

                    TClientConnectedEventData cloneableEventData( eData );
                    NotifyObservers( ClientConnectedEvent, &cloneableEventData );

                    return true;
                }
                ++i;
            }
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::PrepareTls( void )
{GUCEF_TRACE;

    m_tlsProvider = TITlsProviderPtr();

    CORE::CString whyNot;
    TITlsProviderPtr provider = CComCoreGlobal::Instance()->GetTlsProviderRegistry().GetBestAvailable( TLSCAP_SERVER, whyNot );
    if ( provider.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: No TLS provider with a server side is available: " + whyNot +
                         ". Install the OpenSSL runtime of the system (for example the package libssl3)" );
        return false;
    }

    // Reads the certificate and key: a mistake in them shows now and not at the first client
    CTlsError error;
    TTlsSessionPtr probe = provider->CreateServerSession( m_tlsSettings, error );
    if ( probe.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: The TLS certificate or key cannot be used: " + error.message );
        return false;
    }

    m_tlsProvider = provider;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CTCPServerSocket: TLS with the certificate \"" + m_tlsSettings.GetCertificateChainPath() + "\" through " + provider->GetProviderName() + " " + provider->GetVersionInfo() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::SetTlsSettings( const CTlsServerSettings& settings )
{GUCEF_TRACE;

    m_tlsSettings = settings;
    m_tlsProvider = TITlsProviderPtr();
    if ( !m_tlsSettings.IsEnabled() )
        return true;
    return PrepareTls();
}

/*-------------------------------------------------------------------------*/

const CTlsServerSettings&
CTCPServerSocket::GetTlsSettings( void ) const
{GUCEF_TRACE;

    return m_tlsSettings;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::IsTlsEnabled( void ) const
{GUCEF_TRACE;

    return m_tlsSettings.IsEnabled() && !m_tlsProvider.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::IsActive( void ) const
{GUCEF_TRACE;

    return _active;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::IsBlocking( void ) const
{GUCEF_TRACE;

    return _blocking;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::Listen( void )
{GUCEF_TRACE;

    return ListenOnPort( m_port );
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::ListenOnAddress( const CIPAddress& localAddress )
{GUCEF_TRACE;

    if ( !localAddress.IsValid() )
        return false;

    // closed first, or the new bind address would make it listen on the previous port
    if ( IsActive() )
        Close();
    SetBindAddress( localAddress );
    return ListenOnPort( localAddress.GetPortInHostByteOrder() );
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::CloseFailedDescriptor( void )
{GUCEF_TRACE;

    int errorCode = 0;
    dvsocket_closesocket( _data->sockid, &errorCode );
    _data->sockid = 0;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::ListenOnPort( UInt16 servport )
{GUCEF_TRACE;

    /*
     *      Close all existing connections
     */
    if ( IsActive() )
    {
            Close();
    }
    m_port = servport;

    // Create connection slot objects for any slots not yet initialized, also those above a lowered limit: a raised one
    // puts them to use. The pre-sized _connections vector starts with all null pointers; we allocate
    // only slots that haven't been created yet so that re-entrant ListenOnPort calls
    // (e.g. after Close()) don't leak the previously created connection objects.
    for ( UInt32 i=0; i<(UInt32) _connections.size(); ++i )
    {
        if ( GUCEF_NULL == _connections[ i ] )
        {
            _connections[ i ] = GUCEF_NEW CTCPServerConnection( this, i );
            m_inactiveConnections.insert( _connections[ i ] );
        }
    }

    // A bind address that could not be understood is not turned into "every NIC"
    if ( !m_bindAddressValid )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: The bind address is not a dotted IPv4 address, not listening" );
        NotifyObservers( ServerSocketErrorEvent );
        return false;
    }

    // TLS that was asked for and cannot be used is not turned into listening without it
    if ( m_tlsSettings.IsEnabled() && m_tlsProvider.IsNULL() && !PrepareTls() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: TLS was asked for and cannot be used, not listening" );
        NotifyObservers( ServerSocketErrorEvent );
        return false;
    }

    CIPAddress localAddress = m_bindIPAddress;
    localAddress.SetPortInHostByteOrder( servport );
    const int socketFamily = localAddress.IsIPv6() ? AF_INET6 : AF_INET;

    int error = 0;
    _data->sockid = CreateSocketForFamily( socketFamily        ,
                                           SOCK_STREAM         ,
                                           error               );

    if ( _data->sockid == INVALID_SOCKET )
    {
        m_lastListenFailed = true;
        if ( m_autoReopenOnError ) 
            m_pulseGenerator->RequestPeriodicPulses( this, 10 );

        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CTCPServerSocket: Socket error: " + CORE::Int32ToString( error ) );
        TServerSocketErrorEventData eData( error );
        NotifyObservers( ServerSocketErrorEvent, &eData );
        return false;
    }

    /* Set the desired blocking mode */
    if ( !SetBlockingMode( _data->sockid ,
                           _blocking     ) )
    {
        CloseFailedDescriptor();
        m_lastListenFailed = true;
        if ( m_autoReopenOnError ) 
            m_pulseGenerator->RequestPeriodicPulses( this, 10 );

        NotifyObservers( ServerSocketErrorEvent );
        return false;
    }

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    // Allow rebinding the port right after a previous server closed, which would otherwise be refused while
    // connections of that previous server linger in TIME_WAIT. On Windows this option has other semantics
    // (it allows port hijacking) and the problem does not exist so it is not set there.
    int allowAddressReuse = 1;
    dvsocket_setsockopt( _data->sockid, SOL_SOCKET, SO_REUSEADDR, (const char*) &allowAddressReuse, sizeof(int), &error );

    #endif

    /*
     *      Bind the socket to our local server address
     */
    TSocketAddress bindAddress;
    const UInt32 bindAddressSize = ToSocketAddress( localAddress, socketFamily, bindAddress );
    int retval = dvsocket_bind( _data->sockid         ,
                                &bindAddress.generic  ,
                                (int) bindAddressSize ,
                                &error                );

	if ( retval == SOCKET_ERROR )
	{
        CloseFailedDescriptor();
        m_lastListenFailed = true;
        if ( m_autoReopenOnError ) 
            m_pulseGenerator->RequestPeriodicPulses( this, 10 );

        GUCEF_ERROR_LOG( 1, "CTCPServerSocket: Socket error: " + CORE::Int32ToString( error ) );
	    TServerSocketErrorEventData eData( error );
	    NotifyObservers( ServerSocketErrorEvent, &eData );
	    return false;
	}

    // A port of 0 asks the system for a free port: find out which one it is
    m_boundPort = servport;
    if ( 0 == servport )
    {
        CIPAddress boundAddress;
        if ( GetBoundSocketAddress( _data->sockid, boundAddress ) )
            m_boundPort = boundAddress.GetPortInHostByteOrder();
    }

    // Before we actually open the socket lets give observers the chance to pre-allocate things if needed
    // based on the max number of connections.
    TServerSocketMaxConnectionsChangedEventData maxConEData( _data->maxcon );
    NotifyObservers( ServerSocketMaxConnectionsChangedEvent, &maxConEData );

    /*
     *      Make the socket listen
     *
     *      Up to maxcon connections may wait at any
     *      one time to be accept()'ed. Windows does not take another number for a socket
     *      which listens already, so there as many may wait as the system allows
     */
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const int backlog = SOMAXCONN;
    #else
    const int backlog = (int) _data->maxcon;
    #endif
    retval = dvsocket_listen( _data->sockid      ,
                              backlog            ,
                              &error             );

	if ( retval == SOCKET_ERROR )
	{
        CloseFailedDescriptor();
		m_lastListenFailed = true;
        if ( m_autoReopenOnError ) 
            m_pulseGenerator->RequestPeriodicPulses( this, 10 );

        TServerSocketErrorEventData eData( error );
		NotifyObservers( ServerSocketErrorEvent, &eData );
		return false;
	}
	_active = true;
    m_lastListenFailed = false;

    if ( 0 != m_readinessId )
        m_readinessWaiter->Unregister( m_readinessId );
    m_readinessId = 0;
    if ( !_blocking && !m_pulseGenerator.IsNULL() )
    {
        if ( m_readinessWaiter.IsNULL() )
            m_readinessWaiter = CComCoreGlobal::Instance()->GetSocketReadinessWaiter();

        // asked for by this socket's owner, or by the owner of the pulse generator for every socket on it
        if ( !m_readinessWaiter.IsNULL() && ( m_useReadinessWake || m_readinessWaiter->IsEnabledForPulseGenerator( m_pulseGenerator ) ) )
            m_readinessId = m_readinessWaiter->Register( (UInt64) _data->sockid, m_pulseGenerator );
    }

    NotifyObservers( ServerSocketOpenedEvent );

	/*
	 *      Accept new connections if there are any.
	 */
    AcceptClients();

    if ( 0 != m_readinessId )
        m_readinessWaiter->Arm( m_readinessId, CSocketReadinessWaiter::ReadinessRead );

    // with the readiness wake the periodic pulses only look again (a socket that holds its maximum of connections is
    // not armed): the pulse generator's task sleeps while nothing arrives
    m_pulseGenerator->RequestPeriodicPulses( this, 0 != m_readinessId ? CSocketReadinessWaiter::FallbackPulseIntervalMs : 10 );

    return true;
}

/*-------------------------------------------------------------------------*/

void 
CTCPServerSocket::SetMaxConnections( UInt32 maxConnections, bool dropConnections )
{GUCEF_TRACE;
    
    UInt32 oldMax = _data->maxcon;

    // every slot up to the limit exists before the limit says so
    Lock();
    for ( UInt32 i=(UInt32) _connections.size(); i<maxConnections; ++i )
    {
        _connections.push_back( GUCEF_NEW CTCPServerConnection( this, i ) );
        m_inactiveConnections.insert( _connections[ i ] );
    }
    _data->maxcon = maxConnections;

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    // as many may wait to be accepted as the raised limit allows
    if ( _active && maxConnections > oldMax )
    {
        int error = 0;
        if ( SOCKET_ERROR == dvsocket_listen( _data->sockid, (int) maxConnections, &error ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTCPServerSocket: The number of connections which may wait to be accepted stays as it was, error code " << error );
        }
    }
    #endif
    Unlock();

    if ( oldMax > maxConnections )
    {
        Lock();
        if ( dropConnections )
        {
            // A closed connection stays among the active ones until the next pulse: the open ones are counted and closed
            UInt32 open = 0;
            TConnectionSet::iterator i = m_activeConnections.begin();
            for ( ; i != m_activeConnections.end(); ++i )
                if ( (*i)->IsActive() )
                    ++open;
            i = m_activeConnections.begin();
            while ( open > maxConnections && i != m_activeConnections.end() )
            {
                CTCPServerConnection* connection = (*i);
                ++i;
                if ( !connection->IsActive() )
                    continue;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TCPServerSocket: Closing connection " << connection->GetSocketID() << " due to lowered max allowed connection" );
                connection->Close();
                --open;
            }
        }
        Unlock();
    }

    TServerSocketMaxConnectionsChangedEventData maxConEData( _data->maxcon );
    NotifyObservers( ServerSocketMaxConnectionsChangedEvent, &maxConEData );
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPServerSocket::GetMaxConnections( void ) const
{GUCEF_TRACE;

    return (UInt32) _data->maxcon;
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPServerSocket::GetActiveCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_activeConnections.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTCPServerSocket::GetBytesReceived( bool resetCounter )
{GUCEF_TRACE;

    UInt32 bytesReceived = 0;
    _datalock.Lock();

    // As a performance compromise we only retrieve and sum for active connections
    // this has the downside that if a connection closed between counter polling cycles you would miss
    // whatever the extra count would have been from that connection
    TConnectionSet::iterator i = m_activeConnections.begin();
    while ( i != m_activeConnections.end() )
    {
        bytesReceived += (*i)->GetBytesReceived( resetCounter );
        ++i;
    }
    
    _datalock.Unlock();
    return bytesReceived;
}

/*-------------------------------------------------------------------------*/

UInt32 
CTCPServerSocket::GetBytesTransmitted( bool resetCounter )
{GUCEF_TRACE;

    UInt32 bytesTransmitted = 0;
    _datalock.Lock();

    // As a performance compromise we only retrieve and sum for active connections
    // this has the downside that if a connection closed between counter polling cycles you would miss
    // whatever the extra count would have been from that connection
    TConnectionSet::iterator i = m_activeConnections.begin();
    while ( i != m_activeConnections.end() )
    {
        bytesTransmitted += (*i)->GetBytesTransmitted( resetCounter );
        ++i;
    }
    
    _datalock.Unlock();
    return bytesTransmitted;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::Close( void )
{GUCEF_TRACE;

    /*
     *      Close the socket
     *      By setting active to false the thread will terminate
     */
    _datalock.Lock();

    if ( IsActive() )
    {
        // the waiter must not wait on a descriptor number the system may hand to the next socket
        if ( 0 != m_readinessId )
            m_readinessWaiter->Unregister( m_readinessId );
        m_readinessId = 0;

        int errorCode = 0;
        dvsocket_closesocket( _data->sockid, &errorCode );

        NotifyObservers( ServerSocketClosedEvent );

        // The connections that are open are closed and told: the active ones and those accepted since the last pulse.
        // One whose close was told already, or is being told by another thread, is not told again
        TConnectionSet::iterator i = m_activeConnections.begin();
        while ( i != m_activeConnections.end() )
        {
            (*i)->CloseImp( false, true, false, true, true );
            ++i;
        }
        while ( !m_almostActiveConnections.empty() )
        {
            m_almostActiveConnections.front()->CloseImp( false, true, false, true, true );
            m_almostActiveConnections.pop();
        }

        // What the next pulse would have moved is done: every connection object waits for a client of the next listen
        while ( !m_almostInactiveConnections.empty() )
            m_almostInactiveConnections.pop();
        m_activeConnections.clear();
        for ( size_t n=0; n<_connections.size(); ++n )
            if ( GUCEF_NULL != _connections[ n ] )
                m_inactiveConnections.insert( _connections[ n ] );
        _active = false;
        m_releaseIdleTimers = true;
    }
    _datalock.Unlock();

    m_pulseGenerator->RequestStopOfPeriodicUpdates( this );
}

/*-------------------------------------------------------------------------*/

bool 
CTCPServerSocket::CloseClientConnection( UInt32 connectionIndex )
{GUCEF_TRACE;

    Lock();
    if ( connectionIndex < _connections.size() && GUCEF_NULL != _connections[ connectionIndex ] )
    {
        _connections[ connectionIndex ]->Close();
        Unlock();
        return true;
    }
    Unlock();
    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CTCPServerSocket::SetPort( UInt16 port )
{GUCEF_TRACE;

    bool wasActive = false;
    if ( IsActive() )
    {
        wasActive = true;
        Close();
    }

    m_port = port;

    if ( wasActive )
    {
        return Listen();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CTCPServerSocket::GetPort( void ) const
{GUCEF_TRACE;

    return m_port;
}

/*-------------------------------------------------------------------------*/

UInt16
CTCPServerSocket::GetBoundPort( void ) const
{GUCEF_TRACE;

    return IsActive() ? m_boundPort : 0;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::SetBindAddress( const CORE::CString& bindAddress )
{GUCEF_TRACE;

    if ( bindAddress == m_bindAddress )
        return m_bindAddressValid;

    CIPv4Address ipv4Address;
    if ( bindAddress.IsNULLOrEmpty() || ipv4Address.SetAddress( bindAddress ) )
        return ApplyBindAddress( bindAddress, CIPAddress( ipv4Address ), true );

    // Text with two colons or more is an IPv6 address, the port is set elsewhere
    CIPAddress address;
    const bool isValid = bindAddress.HasChar( ':', true ) != bindAddress.HasChar( ':', false ) &&
                         address.FromString( bindAddress ) && 0 == address.GetPort();
    return ApplyBindAddress( bindAddress, isValid ? address : CIPAddress( ipv4Address ), isValid );
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::SetBindAddress( const CIPAddress& bindAddress )
{GUCEF_TRACE;

    CIPAddress address = bindAddress.IsValid() ? bindAddress : CIPAddress::GetAny( CIPAddress::FamilyIPv4 );
    address.SetPort( 0 );
    if ( m_bindAddressValid && address == m_bindIPAddress )
        return true;

    const bool isEveryIPv4Address = address.IsIPv4() && address.IsAny();
    return ApplyBindAddress( isEveryIPv4Address ? CORE::CString() : address.AddressAsString(), address, true );
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::ApplyBindAddress( const CORE::CString& bindAddress ,
                                    const CIPAddress& address        ,
                                    bool isValid                     )
{GUCEF_TRACE;

    const bool wasActive = IsActive();
    if ( wasActive )
        Close();

    m_bindAddress = bindAddress;
    m_bindIPAddress = address;
    m_bindAddressValid = isValid;

    if ( wasActive )
        return Listen();
    return isValid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTCPServerSocket::GetBindAddress( void ) const
{GUCEF_TRACE;

    return m_bindAddress;
}

/*-------------------------------------------------------------------------*/

CIPAddress
CTCPServerSocket::GetBoundAddress( void ) const
{GUCEF_TRACE;

    if ( !IsActive() )
        return CIPAddress();
    CIPAddress address = m_bindIPAddress;
    address.SetPortInHostByteOrder( m_boundPort );
    return address;
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::OnClientConnectionClosed( CTCPServerConnection* connection ,
                                            const UInt32 connectionid        ,
                                            bool closedByClient              ,
                                            bool updateActiveLists           )
{GUCEF_TRACE;

    TClientDisconnectedEventData cloneableEventData;    
    struct SDisconnectInfo& eData = cloneableEventData.GetData();
    eData.connectionInfo.hostAddress = connection->GetRemoteHostAddress();
    eData.connectionInfo.connection = connection;
    eData.connectionInfo.connectionIndex = connectionid;
    eData.closedByClient = closedByClient;

    // The connection calls this without its own lock, see CTCPServerConnection::UnlockAndCompleteClose(): this lock
    // comes first, a connection may be closed on a thread other than the one that pulses this socket
    Lock();
    if ( updateActiveLists )
    {
        m_almostInactiveConnections.push( connection );
    }
    NotifyObservers( ClientDisconnectedEvent, &cloneableEventData );
    Unlock();
}

/*-------------------------------------------------------------------------*/

void
CTCPServerSocket::GetListenAddress( CHostAddress& listenAddress ) const
{GUCEF_TRACE;

    _datalock.Lock();
    if ( m_bindAddressValid && m_bindIPAddress.IsIPv6() )
    {
        // nobody can connect to the address that stands for all of them
        CIPAddress address = m_bindIPAddress.IsAny() ? CIPAddress::GetLoopback( CIPAddress::FamilyIPv6 ) : m_bindIPAddress;
        address.SetPortInHostByteOrder( m_port );
        listenAddress = address;
    }
    else
    if ( m_bindAddressValid && !m_bindAddress.IsNULLOrEmpty() && !m_bindIPAddress.IsAny() )
        listenAddress.SetHostnameAndPort( m_bindIPAddress.AddressAsString(), m_port );
    else
        listenAddress.SetHostnameAndPort( "localhost", m_port );
    _datalock.Unlock();
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::SendToAllClients( const void* dataSource , 
                                    const UInt32 dataSize  )
{GUCEF_TRACE;

    bool totalSuccess = true;
    _datalock.Lock();
    if ( IsActive() )
    {
        TConnectionSet::iterator i = m_activeConnections.begin();
        while ( i != m_activeConnections.end() )
        {
            totalSuccess = totalSuccess && (*i)->Send( dataSource, dataSize );
            ++i;
        }
    }
    _datalock.Unlock();
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool 
CTCPServerSocket::SendToConnection( UInt32 connectionIndex                ,
                                    const void* dataSource                , 
                                    const UInt32 dataSize                 ,
                                    const CIPv4Address* remoteClientIPCheck )
{GUCEF_TRACE;

    MT::CObjectScopeLock serverLock( AsLockable() );
    
    if ( connectionIndex < _connections.size() )
    {
        CTCPServerConnection* connection = _connections[ connectionIndex ];
        if ( GUCEF_NULL == connection )
            return false;

        serverLock.EarlyUnlock();
        MT::CObjectScopeLock connectionLock( connection->AsLockable() );

        if ( connection->IsActive() )
        {
            // a client that came through IPv6 is not known by an IPv4 address, so it never passes the check
            if ( GUCEF_NULL != remoteClientIPCheck && connection->GetRemoteIPAddress() != CIPAddress( *remoteClientIPCheck ) )
            {
                // Refusing to send because the IP check failed.
                return false;
            }

            return connection->Send( dataSource, dataSize );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTCPServerSocket::SendToConnection( UInt32 connectionIndex                ,
                                    const void* dataSource                ,
                                    const UInt32 dataSize                 ,
                                    const CIPAddress& remoteClientIPCheck )
{GUCEF_TRACE;

    MT::CObjectScopeLock serverLock( AsLockable() );

    CTCPServerConnection* connection = connectionIndex < _connections.size() ? _connections[ connectionIndex ] : GUCEF_NULL;
    if ( GUCEF_NULL == connection )
        return false;

    serverLock.EarlyUnlock();
    MT::CObjectScopeLock connectionLock( connection->AsLockable() );

    return connection->IsActive() &&
           connection->GetRemoteIPAddress() == remoteClientIPCheck &&
           connection->Send( dataSource, dataSize );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus 
CTCPServerSocket::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;

    return _datalock.Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus 
CTCPServerSocket::Unlock( void ) const
{GUCEF_TRACE;

    return _datalock.Unlock();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
