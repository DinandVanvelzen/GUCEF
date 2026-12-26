/*
 *  gucefCOMCORE_TestApp: GUCEF test application for the COMCORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #include <fcntl.h>
  #include <ifaddrs.h>
  #include <net/if.h>
  #include <signal.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #define GUCEF_COMCORE_TEST_POSIX_SOCKETS
#endif

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestCode_Pump.h"

#include "TestCode_ClientServer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::COMCORE;

#ifdef GUCEF_COMCORE_TEST_POSIX_SOCKETS

/** How often SIGPIPE came while the counting handler was in place */
static volatile sig_atomic_t g_sigPipeCount = 0;

extern "C" void
CountSigPipe( int signalNumber )
{
    ++g_sigPipeCount;
}

/**
 *  The descriptor of the socket of this process with the given local port and peer port: the socket objects
 *  do not give theirs out
 */
static int
FindConnectedDescriptor( UInt16 localPort, UInt16 peerPort )
{
    for ( int descriptor=0; descriptor<4096; ++descriptor )
    {
        struct sockaddr_in local;
        struct sockaddr_in peer;
        socklen_t localSize = sizeof( local );
        socklen_t peerSize = sizeof( peer );
        if ( 0 == getsockname( descriptor, (struct sockaddr*) &local, &localSize ) && AF_INET == local.sin_family &&
             0 == getpeername( descriptor, (struct sockaddr*) &peer, &peerSize ) &&
             localPort == ntohs( local.sin_port ) && peerPort == ntohs( peer.sin_port ) )
            return descriptor;
    }
    return -1;
}

#endif /* GUCEF_COMCORE_TEST_POSIX_SOCKETS ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A TCP server socket and a TCP client socket which talk to each other, and the record of what they did.
 *  The server answers every message it gets with the reply it was given.
 */
class CTestTCPClientServer : public CORE::CObserver
{
    public:

    CTestTCPClientServer( const CORE::CString& reply )
        : CORE::CObserver()
        , m_serverSock( false )
        , m_clientSock( false )
        , m_serverConnection( GUCEF_NULL )
        , m_reply( reply )
        , m_clientConnected( false )
        , m_clientDisconnected( false )
        , m_serverSawClient( false )
        , m_serverSawDisconnect( false )
        , m_serverReceived()
        , m_clientReceived()
    {GUCEF_TRACE;

        SubscribeTo( &m_serverSock );
        SubscribeTo( &m_clientSock );
    }

    virtual ~CTestTCPClientServer()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CTestTCPClientServer";
        return classTypeName;
    }

    /** listens on the port, 0 for one the system picks, and connects the client to it */
    bool Start( UInt16 port )
    {GUCEF_TRACE;

        return m_serverSock.ListenOnPort( port ) && m_clientSock.ConnectTo( "127.0.0.1", m_serverSock.GetBoundPort() );
    }

    CTCPClientSocket& Client( void ) { return m_clientSock; }

    /** The connection the server accepted, GUCEF_NULL before it did and after it closed */
    CTCPServerConnection* ServerConnection( void ) { return m_serverConnection; }
    CTCPServerSocket& Server( void ) { return m_serverSock; }

    bool m_clientConnected;
    bool m_clientDisconnected;
    bool m_serverSawClient;
    bool m_serverSawDisconnect;
    CORE::CString m_serverReceived;
    CORE::CString m_clientReceived;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( notifier == &m_serverSock )
        {
            if ( CTCPServerSocket::ClientConnectedEvent == eventid )
            {
                CTCPServerSocket::TClientConnectedEventData* data = static_cast< CTCPServerSocket::TClientConnectedEventData* >( eventdata );
                m_serverConnection = data->GetData().connection;
                SubscribeTo( m_serverConnection );
                m_serverSawClient = true;
            }
            else
            if ( CTCPServerSocket::ClientDisconnectedEvent == eventid )
            {
                m_serverConnection = GUCEF_NULL;
                m_serverSawDisconnect = true;
            }
        }
        else
        if ( notifier == &m_clientSock )
        {
            if ( CTCPClientSocket::ConnectedEvent == eventid )
            {
                m_clientConnected = true;
            }
            else
            if ( CTCPClientSocket::DisconnectedEvent == eventid )
            {
                m_clientDisconnected = true;
            }
            else
            if ( CTCPClientSocket::DataRecievedEvent == eventid )
            {
                CTCPClientSocket::TDataRecievedEventData* data = static_cast< CTCPClientSocket::TDataRecievedEventData* >( eventdata );
                m_clientReceived.Append( data->GetData().AsConstTypePtr< char >(), data->GetData().GetDataSize() );
            }
        }
        else
        if ( CTCPConnection::DataRecievedEvent == eventid && notifier == m_serverConnection )
        {
            CTCPConnection::TDataRecievedEventData* data = static_cast< CTCPConnection::TDataRecievedEventData* >( eventdata );
            m_serverReceived.Append( data->GetData().AsConstTypePtr< char >(), data->GetData().GetDataSize() );
            m_serverConnection->Send( m_reply.C_String(), m_reply.ByteSize() - 1 );    // ByteSize includes the null terminator
        }
    }

    private:

    CTCPServerSocket m_serverSock;
    CTCPClientSocket m_clientSock;
    CTCPServerConnection* m_serverConnection;
    CORE::CString m_reply;
};

/*-------------------------------------------------------------------------*/

/**
 *  A server that greets every client the moment it accepts it, the way IRC and SMTP servers do, and a client
 *  that records in which order its events come
 */
class CGreetingServerAndClient : public CORE::CObserver
{
    public:

    CGreetingServerAndClient( bool serverFirst )
        : CORE::CObserver()
        , m_firstServerSock( GUCEF_NULL )
        , m_clientSock( GUCEF_NULL )
        , m_secondServerSock( GUCEF_NULL )
        , m_connectedSeen( false )
        , m_dataBeforeConnected( false )
        , m_dataSeen( false )
    {GUCEF_TRACE;

        // The order of creation is the order the pulse generator serves them in
        if ( serverFirst )
            m_firstServerSock = GUCEF_NEW CTCPServerSocket( false );
        m_clientSock = GUCEF_NEW CTCPClientSocket( false );
        if ( !serverFirst )
            m_secondServerSock = GUCEF_NEW CTCPServerSocket( false );
        SubscribeTo( Server() );
        SubscribeTo( m_clientSock );
    }

    virtual ~CGreetingServerAndClient()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
        GUCEF_DELETE m_clientSock;
        GUCEF_DELETE m_firstServerSock;
        GUCEF_DELETE m_secondServerSock;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CGreetingServerAndClient";
        return classTypeName;
    }

    CTCPServerSocket* Server( void ) { return GUCEF_NULL != m_firstServerSock ? m_firstServerSock : m_secondServerSock; }
    CTCPClientSocket* Client( void ) { return m_clientSock; }

    bool m_connectedSeen;
    bool m_dataBeforeConnected;
    bool m_dataSeen;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( notifier == Server() && CTCPServerSocket::ClientConnectedEvent == eventid )
        {
            CTCPServerSocket::TClientConnectedEventData* data = static_cast< CTCPServerSocket::TClientConnectedEventData* >( eventdata );
            data->GetData().connection->Send( "hello\r\n", 7 );
        }
        else
        if ( notifier == m_clientSock )
        {
            if ( CTCPClientSocket::ConnectedEvent == eventid )
                m_connectedSeen = true;
            else
            if ( CTCPClientSocket::DataRecievedEvent == eventid )
            {
                m_dataSeen = true;
                if ( !m_connectedSeen )
                    m_dataBeforeConnected = true;
            }
        }
    }

    private:

    CTCPServerSocket* m_firstServerSock;
    CTCPClientSocket* m_clientSock;
    CTCPServerSocket* m_secondServerSock;
};

/*-------------------------------------------------------------------------*/

/**
 *  Records what a UDP socket receives
 */
class CUdpReceiveRecorder : public CORE::CObserver
{
    public:

    CUdpReceiveRecorder( void )
        : CORE::CObserver()
        , m_received()
        , m_receivedSomething( false )
    {GUCEF_TRACE;

    }

    virtual ~CUdpReceiveRecorder()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CUdpReceiveRecorder";
        return classTypeName;
    }

    CORE::CString m_received;
    bool m_receivedSomething;
    CIPv4Address m_source;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( CUDPSocket::UDPPacketsRecievedEvent == eventid && GUCEF_NULL != eventdata )
        {
            const CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< CUDPSocket::UDPPacketsRecievedEventData* >( eventdata )->GetData();
            for ( UInt32 i=0; i<data.packetsReceived; ++i )
            {
                const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
                m_received.Append( buffer.AsConstTypePtr< char >(), buffer.GetDataSize() );
                m_source = data.packets[ i ].sourceAddress;
                m_receivedSomething = true;
            }
        }
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Counts the clients a TCP server socket accepts
 */
class CAcceptCounter : public CORE::CObserver
{
    public:

    CAcceptCounter( CTCPServerSocket& server )
        : CORE::CObserver()
        , m_accepted( 0 )
        , m_serverErrors( 0 )
    {GUCEF_TRACE;

        SubscribeTo( &server );
    }

    virtual ~CAcceptCounter()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CAcceptCounter";
        return classTypeName;
    }

    UInt32 m_accepted;
    UInt32 m_serverErrors;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( CTCPServerSocket::ClientConnectedEvent == eventid )
            ++m_accepted;
        else
        if ( CTCPServerSocket::ServerSocketErrorEvent == eventid )
            ++m_serverErrors;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  A TCP client that tries to connect to an address and port and records how that went
 */
class CConnectAttempt : public CORE::CObserver
{
    public:

    CConnectAttempt( const CORE::CString& address, UInt16 port )
        : CORE::CObserver()
        , m_connected( false )
        , m_failed( false )
        , m_client( false )
    {GUCEF_TRACE;

        SubscribeTo( &m_client );
        m_client.ConnectTo( address, port );
    }

    virtual ~CConnectAttempt()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CConnectAttempt";
        return classTypeName;
    }

    /** Pulses until the attempt has come to an end one way or the other, true when it did */
    bool WaitForOutcome( UInt32 timeoutInMs )
    {GUCEF_TRACE;

        for ( UInt32 waited=0; waited<timeoutInMs && !m_connected && !m_failed; ++waited )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            MT::ThreadDelay( 1 );
        }
        return m_connected || m_failed;
    }

    void Close( void ) { m_client.Close(); }

    bool m_connected;
    bool m_failed;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( CTCPClientSocket::ConnectedEvent == eventid )
            m_connected = true;
        else
        if ( CTCPClientSocket::SocketErrorEvent == eventid || CTCPClientSocket::DisconnectedEvent == eventid )
            m_failed = true;
    }

    private:

    CTCPClientSocket m_client;
};

/*-------------------------------------------------------------------------*/

/**
 *  An IPv4 address of this machine that is not on the loopback interface, as dotted text
 *  @return false when the machine has none or when it cannot be found out on this platform
 */
static bool
FindNonLoopbackIPv4Address( CORE::CString& address )
{GUCEF_TRACE;

    #ifdef GUCEF_COMCORE_TEST_POSIX_SOCKETS

    struct ifaddrs* interfaces = GUCEF_NULL;
    if ( 0 != getifaddrs( &interfaces ) )
        return false;

    bool found = false;
    for ( struct ifaddrs* entry = interfaces; GUCEF_NULL != entry && !found; entry = entry->ifa_next )
    {
        if ( GUCEF_NULL == entry->ifa_addr || AF_INET != entry->ifa_addr->sa_family || 0 == ( entry->ifa_flags & IFF_UP ) )
            continue;
        const struct sockaddr_in* ipv4 = reinterpret_cast< const struct sockaddr_in* >( entry->ifa_addr );
        if ( 127 == ( ntohl( ipv4->sin_addr.s_addr ) >> 24 ) || 0 == ipv4->sin_addr.s_addr )
            continue;
        char text[ INET_ADDRSTRLEN ];
        if ( GUCEF_NULL != inet_ntop( AF_INET, &ipv4->sin_addr, text, sizeof( text ) ) )
        {
            address = text;
            found = true;
        }
    }
    freeifaddrs( interfaces );
    return found;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether a client can connect to the address and port and the server accepts it
 */
static bool
CanConnect( CTCPServerSocket& server, CAcceptCounter& counter, const CORE::CString& address, UInt16 port )
{GUCEF_TRACE;

    const UInt32 acceptedBefore = counter.m_accepted;
    CConnectAttempt attempt( address, port );
    bool ended = attempt.WaitForOutcome( 5000 );
    bool accepted = false;
    if ( ended && attempt.m_connected )
        accepted = PumpUntilAtLeast( counter.m_accepted, acceptedBefore + 1, 2000 );

    // closing the client is an event of its own, so the outcome is read first
    const bool connected = ended && attempt.m_connected && !attempt.m_failed;
    attempt.Close();
    return connected && accepted && counter.m_accepted == acceptedBefore + 1;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether a client fails to connect to the address and port, and the server never sees it
 */
static bool
IsRefused( CTCPServerSocket& server, CAcceptCounter& counter, const CORE::CString& address, UInt16 port )
{GUCEF_TRACE;

    const UInt32 acceptedBefore = counter.m_accepted;
    CConnectAttempt attempt( address, port );
    bool ended = attempt.WaitForOutcome( 5000 );

    // a refusal can still show up on the server side, give it the time
    PumpFor( 100 );
    attempt.Close();
    return ended && attempt.m_failed && !attempt.m_connected && counter.m_accepted == acceptedBefore;
}

/*-------------------------------------------------------------------------*/

/**
 *  Starts the server on a port of the system that nothing uses at the other address either.
 *  The system only looks at the address the server is bound to, another program can have the same port at another address.
 */
bool
ListenOnPortFreeAt( CTCPServerSocket& server, const CORE::CString& otherAddress )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<20; ++i )
    {
        if ( !server.ListenOnPort( 0 ) )
            return false;

        CTCPServerSocket probe( false );
        if ( probe.SetBindAddress( otherAddress ) && probe.ListenOnPort( server.GetBoundPort() ) )
        {
            probe.Close();
            return true;
        }
        server.Close();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  A server that greets every client it accepts and closes the connection when asked, and an observer of a client
 *  socket that has the socket deleted from within one of its events, the supported way: ScheduleForDestruction()
 */
class CClientDestroyedInEvent : public CORE::CObserver
{
    public:

    enum TEventToDestroyIn
    {
        DESTROY_IN_CONNECTED    = 0,
        DESTROY_IN_DATA         = 1,
        DESTROY_IN_DISCONNECTED = 2
    };

    explicit CClientDestroyedInEvent( TEventToDestroyIn destroyIn )
        : CORE::CObserver()
        , m_server( false )
        , m_serverConnection( GUCEF_NULL )
        , m_client( GUCEF_NULL )
        , m_destroyIn( destroyIn )
        , m_destroyed( false )
        , m_sawData( false )
    {GUCEF_TRACE;

        SubscribeTo( &m_server );
    }

    virtual ~CClientDestroyedInEvent()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
        if ( GUCEF_NULL != m_client )
        {
            m_client->Close();
            GUCEF_DELETE m_client;
            m_client = GUCEF_NULL;
        }
        m_server.Close();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CClientDestroyedInEvent";
        return classTypeName;
    }

    bool Start( void )
    {GUCEF_TRACE;

        if ( !m_server.ListenOnPort( 0 ) )
            return false;
        m_client = GUCEF_NEW CTCPClientSocket( false );
        SubscribeTo( m_client );
        return m_client->ConnectTo( "127.0.0.1", m_server.GetBoundPort() );
    }

    /** the server ends the connection: the client hears of it */
    void CloseFromServer( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_serverConnection )
            m_serverConnection->Close();
    }

    bool m_destroyed;
    bool m_sawData;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventid         ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( notifier == &m_server )
        {
            if ( CTCPServerSocket::ClientConnectedEvent == eventid )
            {
                CTCPServerSocket::TClientConnectedEventData* data = static_cast< CTCPServerSocket::TClientConnectedEventData* >( eventdata );
                m_serverConnection = data->GetData().connection;
                m_serverConnection->Send( "hello", 5 );
            }
            else
            if ( CTCPServerSocket::ClientDisconnectedEvent == eventid )
                m_serverConnection = GUCEF_NULL;
            return;
        }

        if ( notifier != m_client || GUCEF_NULL == m_client )
            return;

        if ( CTCPClientSocket::DataRecievedEvent == eventid )
            m_sawData = true;

        if ( ( DESTROY_IN_CONNECTED == m_destroyIn && CTCPClientSocket::ConnectedEvent == eventid )       ||
             ( DESTROY_IN_DATA == m_destroyIn && CTCPClientSocket::DataRecievedEvent == eventid )         ||
             ( DESTROY_IN_DISCONNECTED == m_destroyIn && CTCPClientSocket::DisconnectedEvent == eventid ) )
        {
            m_client->ScheduleForDestruction();
            m_client = GUCEF_NULL;
            m_destroyed = true;
        }
    }

    private:

    CTCPServerSocket m_server;
    CTCPServerConnection* m_serverConnection;
    CTCPClientSocket* m_client;
    TEventToDestroyIn m_destroyIn;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** PumpUntil() condition: the client connected and the server saw the client */
class CClientAndServerConnected
{
    public:
    explicit CClientAndServerConnected( const CTestTCPClientServer& test ) : m_test( test ) {}
    bool operator()( void ) const { return m_test.m_clientConnected && m_test.m_serverSawClient; }
    private:
    const CTestTCPClientServer& m_test;
};

/** PumpUntil() condition: the server received the given text */
class CServerReceived
{
    public:
    CServerReceived( const CTestTCPClientServer& test, const char* text ) : m_test( test ), m_text( text ) {}
    bool operator()( void ) const { return m_test.m_serverReceived == m_text; }
    private:
    const CTestTCPClientServer& m_test;
    const char* m_text;
};

/** PumpUntil() condition: the client received the given text */
class CClientReceived
{
    public:
    CClientReceived( const CTestTCPClientServer& test, const char* text ) : m_test( test ), m_text( text ) {}
    bool operator()( void ) const { return m_test.m_clientReceived == m_text; }
    private:
    const CTestTCPClientServer& m_test;
    const char* m_text;
};

/*-------------------------------------------------------------------------*/

void
PerformClientServerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ClientServer" );

    GUCEF_TESTFW_TESTCASE( "Test: A TCP client connects to a TCP server, they exchange data and the client disconnects" )
        try
        {
            CTestTCPClientServer test( "pong" );
            ASSERT_TRUE( test.Start( 0 ) );

            ASSERT_TRUE( PumpUntil( CClientAndServerConnected( test ), 5000 ) );

            ASSERT_TRUE( test.Client().Send( "ping", 4 ) );
            ASSERT_TRUE( PumpUntil( CServerReceived( test, "ping" ), 5000 ) );
            ASSERT_TRUE( PumpUntil( CClientReceived( test, "pong" ), 5000 ) );

            test.Client().Close();
            ASSERT_TRUE( PumpUntilTrue( test.m_serverSawDisconnect, 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A TCP client reports an error when nothing is listening" )
        try
        {
            CTCPClientSocket client( false );
            bool errorOrClosed = false;
            struct CErrorObserver : public CORE::CObserver
            {
                bool* flag;
                CErrorObserver( bool* f ) : flag( f ) {}
                virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { static const CORE::CString n = "CErrorObserver"; return n; }
                virtual void OnNotify( CORE::CNotifier*, const CORE::CEvent& eventid, CORE::CICloneable* ) GUCEF_VIRTUAL_OVERRIDE
                {
                    if ( CTCPClientSocket::SocketErrorEvent == eventid || CTCPClientSocket::DisconnectedEvent == eventid )
                        *flag = true;
                }
            } observer( &errorOrClosed );
            observer.SubscribeTo( &client );

            // a port that was free when it was looked up, nothing is started on it
            client.ConnectTo( "127.0.0.1", TESTFW::FindFreeTcpPort() );
            ASSERT_TRUE( PumpUntilTrue( errorOrClosed, 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A TCP client reports the connection before the data of a server that talks first" )
        try
        {
            for ( int serverFirst=0; serverFirst<2; ++serverFirst )
            {
                CGreetingServerAndClient test( 0 != serverFirst );
                ASSERT_TRUE( test.Server()->ListenOnPort( 0 ) );
                UInt16 port = test.Server()->GetBoundPort();
                ASSERT_TRUE( test.Client()->ConnectTo( "127.0.0.1", port ) );

                ASSERT_TRUE( PumpUntilTrue( test.m_dataSeen, 5000 ) );
                ASSERT_TRUE( test.m_connectedSeen );
                ASSERT_FALSE( test.m_dataBeforeConnected );
                test.Client()->Close();
                test.Server()->Close();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A UDP socket opens on a local address given as text and receives there" )
        try
        {
            CUDPSocket receiver( false );
            CUdpReceiveRecorder recorder;
            recorder.SubscribeTo( &receiver );
            // a given port, so it can be seen that it is the one opened
            const UInt16 receiverPort = TESTFW::FindFreeUdpPort();
            ASSERT_TRUE( receiver.Open( "127.0.0.1", receiverPort ) );
            ASSERT_TRUE( receiver.IsActive() );
            ASSERT_TRUE( receiverPort == receiver.GetPort() );

            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( (UInt16) 0 ) );
            ASSERT_TRUE( 5 == sender.SendPacketTo( CIPv4Address( "127.0.0.1", receiverPort ), "hello", 5 ) );
            ASSERT_TRUE( PumpUntilTrue( recorder.m_receivedSomething, 5000 ) );
            ASSERT_TRUE( recorder.m_received == "hello" );

            // The receiver knows where it came from, so it can answer
            ASSERT_TRUE( recorder.m_source.AddressAsString() == "127.0.0.1" );
            ASSERT_TRUE( recorder.m_source.GetPortInHostByteOrder() == sender.GetPort() );

            // A local address that is not there cannot be opened
            CUDPSocket nowhere( false );
            ASSERT_FALSE( nowhere.Open( "no.such.host.invalid", TESTFW::FindFreeUdpPort() ) );

            sender.Close();
            receiver.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: UDP sockets share a given port, a port that the system picked is not shared" )
        try
        {
            const UInt16 givenPort = TESTFW::FindFreeUdpPort();
            CUDPSocket first( false );
            CUDPSocket second( false );
            ASSERT_TRUE( first.Open( givenPort ) );
            ASSERT_TRUE( second.Open( givenPort ) );

            CUDPSocket picked( false );
            CUDPSocket intruder( false );
            intruder.SetAutoReOpenOnError( false );
            ASSERT_TRUE( picked.Open( (UInt16) 0 ) );
            ASSERT_TRUE( 0 != picked.GetPort() );
            ASSERT_FALSE( intruder.Open( picked.GetPort() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A UDP socket whose receive buffers grow and shrink receives full size packets intact" )
        try
        {
            CUDPSocket receiver( false );
            CUdpReceiveRecorder recorder;
            recorder.SubscribeTo( &receiver );

            // More buffers than before, and other sizes: the memory the receive buffers are views on moves
            ASSERT_TRUE( receiver.SetNrOfReceiveBuffers( 16, 64 ) );
            ASSERT_TRUE( receiver.SetNrOfReceiveBuffers( 40, 9216 ) );
            ASSERT_TRUE( receiver.SetNrOfReceiveBuffers( 3, 9216 ) );
            ASSERT_TRUE( receiver.Open( "127.0.0.1", (UInt16) 0 ) );

            char packet[ 9000 ];
            for ( UInt32 i=0; i<sizeof( packet ); ++i )
                packet[ i ] = (char)( 'a' + i % 26 );
            packet[ sizeof( packet ) - 1 ] = '\0';

            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( (UInt16) 0 ) );
            ASSERT_TRUE( sizeof( packet ) == sender.SendPacketTo( CIPv4Address( "127.0.0.1", receiver.GetPort() ), packet, sizeof( packet ) ) );
            ASSERT_TRUE( PumpUntilTrue( recorder.m_receivedSomething, 2000 ) );
            ASSERT_TRUE( recorder.m_received == CORE::CString( packet ) );

            sender.Close();
            receiver.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A closed UDP socket is inactive and closing it again leaves the socket opened after it alone" )
        try
        {
            CUDPSocket first( false );
            ASSERT_TRUE( first.Open( (UInt16) 0 ) );
            first.Close();
            ASSERT_FALSE( first.IsActive() );

            // The system hands the freed descriptor to the next socket
            CUDPSocket receiver( false );
            CUdpReceiveRecorder recorder;
            recorder.SubscribeTo( &receiver );
            ASSERT_TRUE( receiver.Open( "127.0.0.1", (UInt16) 0 ) );

            first.Close();
            ASSERT_TRUE( receiver.IsActive() );

            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( (UInt16) 0 ) );
            ASSERT_TRUE( 5 == sender.SendPacketTo( CIPv4Address( "127.0.0.1", receiver.GetPort() ), "again", 5 ) );
            ASSERT_TRUE( PumpUntilTrue( recorder.m_receivedSomething, 2000 ) );
            ASSERT_TRUE( recorder.m_received == "again" );

            sender.Close();
            receiver.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: SetBlockingMode switches a socket to non-blocking and back" )
        #ifndef GUCEF_COMCORE_TEST_POSIX_SOCKETS
        GUCEF_TESTFW_SKIP( "The blocking mode of a socket is read with fcntl()" );
        #else
        try
        {
            int descriptor = socket( AF_INET, SOCK_STREAM, 0 );
            ASSERT_TRUE( descriptor >= 0 );
            if ( descriptor >= 0 )
            {
                ASSERT_TRUE( SetBlockingMode( descriptor, false ) );
                ASSERT_TRUE( 0 != ( fcntl( descriptor, F_GETFL ) & O_NONBLOCK ) );
                ASSERT_TRUE( SetBlockingMode( descriptor, true ) );
                ASSERT_TRUE( 0 == ( fcntl( descriptor, F_GETFL ) & O_NONBLOCK ) );
                close( descriptor );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        #endif
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A connection a non-blocking TCP server accepts is non-blocking too" )
        #ifndef GUCEF_COMCORE_TEST_POSIX_SOCKETS
        GUCEF_TESTFW_SKIP( "The blocking mode of a socket is read with fcntl()" );
        #else
        try
        {
            CTestTCPClientServer test( "reply" );
            ASSERT_TRUE( test.Start( 0 ) );
            ASSERT_TRUE( PumpUntilTrue( test.m_serverSawClient, 5000 ) );
            CTCPServerConnection* connection = test.ServerConnection();
            ASSERT_TRUE( GUCEF_NULL != connection );
            if ( GUCEF_NULL != connection )
            {
                int descriptor = FindConnectedDescriptor( test.Server().GetBoundPort(), connection->GetRemoteTCPPort() );
                ASSERT_TRUE( descriptor >= 0 );
                int flags = descriptor >= 0 ? fcntl( descriptor, F_GETFL ) : -1;
                ASSERT_TRUE( flags >= 0 && 0 != ( flags & O_NONBLOCK ) );
            }
            test.Client().Close();
            test.Server().Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        #endif
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Sending to a TCP peer that closed is an error, not a SIGPIPE" )
        #ifndef GUCEF_COMCORE_TEST_POSIX_SOCKETS
        GUCEF_TESTFW_SKIP( "There is no SIGPIPE on this platform" );
        #else
        // The default action of SIGPIPE ends the process: count it instead, so the test can report it
        struct sigaction counting;
        struct sigaction previous;
        memset( &counting, 0, sizeof( counting ) );
        counting.sa_handler = CountSigPipe;
        sigemptyset( &counting.sa_mask );
        sigaction( SIGPIPE, &counting, &previous );
        g_sigPipeCount = 0;
        try
        {
            // The server writes to a client that is gone; no pulses in between, so the server does not know yet
            {
                CTestTCPClientServer test( "reply" );
                ASSERT_TRUE( test.Start( 0 ) );
                ASSERT_TRUE( PumpUntilTrue( test.m_serverSawClient, 5000 ) && PumpUntilTrue( test.m_clientConnected, 5000 ) );
                CTCPServerConnection* connection = test.ServerConnection();
                ASSERT_TRUE( GUCEF_NULL != connection );
                test.Client().Close();
                MT::ThreadDelay( 50 );
                for ( UInt32 i=0; i<5 && GUCEF_NULL != connection; ++i )
                {
                    connection->Send( "data", 4 );
                    MT::ThreadDelay( 20 );
                }
                ASSERT_TRUE( 0 == g_sigPipeCount );
                test.Server().Close();
            }

            // The client writes to a server connection that is gone
            {
                CTestTCPClientServer test( "reply" );
                ASSERT_TRUE( test.Start( 0 ) );
                ASSERT_TRUE( PumpUntilTrue( test.m_serverSawClient, 5000 ) && PumpUntilTrue( test.m_clientConnected, 5000 ) );
                CTCPServerConnection* connection = test.ServerConnection();
                ASSERT_TRUE( GUCEF_NULL != connection );
                if ( GUCEF_NULL != connection )
                    connection->Close();
                MT::ThreadDelay( 50 );
                for ( UInt32 i=0; i<5; ++i )
                {
                    test.Client().Send( "data", 4 );
                    MT::ThreadDelay( 20 );
                }
                ASSERT_TRUE( 0 == g_sigPipeCount );
                test.Client().Close();
                test.Server().Close();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        sigaction( SIGPIPE, &previous, GUCEF_NULL );
        #endif
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A TCP server bound to 127.0.0.1 accepts loopback clients and no connection to another address of the machine, the default and 0.0.0.0 accept both" )
        try
        {
            CORE::CString otherAddress;
            bool haveOtherAddress = FindNonLoopbackIPv4Address( otherAddress );
            if ( !haveOtherAddress )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ClientServer TESTS: This machine has no address besides the loopback one, the refusal on another address is not tested" );
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ClientServer TESTS: Using the address " << otherAddress << " as the address besides the loopback one" );
            }

            // The system picks a free port for every listen, a fixed port would fail when anything else on the machine holds it
            UInt16 port = 0;

            // default: every NIC
            {
                CTCPServerSocket server( false );
                CAcceptCounter counter( server );
                ASSERT_TRUE( server.GetBindAddress().IsNULLOrEmpty() );
                ASSERT_TRUE( server.ListenOnPort( 0 ) );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                if ( haveOtherAddress )
                    ASSERT_TRUE( CanConnect( server, counter, otherAddress, port ) );
                server.Close();
            }

            // loopback only
            {
                CTCPServerSocket server( false );
                CAcceptCounter counter( server );
                ASSERT_TRUE( server.SetBindAddress( "127.0.0.1" ) );
                ASSERT_TRUE( "127.0.0.1" == server.GetBindAddress() );
                ASSERT_TRUE( server.ListenOnPort( 0 ) );
                ASSERT_TRUE( server.IsActive() );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                if ( haveOtherAddress )
                {
                    ASSERT_TRUE( IsRefused( server, counter, otherAddress, port ) );
                }
                CHostAddress listenAddress;
                server.GetListenAddress( listenAddress );
                ASSERT_TRUE( "127.0.0.1" == listenAddress.GetHostname() );
                server.Close();

                // Listen() takes the same bind address, and clearing it goes back to every NIC
                ASSERT_TRUE( server.Listen() );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                if ( haveOtherAddress )
                {
                    ASSERT_TRUE( IsRefused( server, counter, otherAddress, port ) );
                }

                // an active server listens again on the new address
                ASSERT_TRUE( server.SetBindAddress( CORE::CString::Empty ) );
                ASSERT_TRUE( server.IsActive() );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                if ( haveOtherAddress )
                {
                    ASSERT_TRUE( CanConnect( server, counter, otherAddress, port ) );
                }
                server.Close();
            }

            // 0.0.0.0 is every NIC as well
            {
                CTCPServerSocket server( false );
                CAcceptCounter counter( server );
                ASSERT_TRUE( server.SetBindAddress( "0.0.0.0" ) );
                ASSERT_TRUE( server.ListenOnPort( 0 ) );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                if ( haveOtherAddress )
                {
                    ASSERT_TRUE( CanConnect( server, counter, otherAddress, port ) );
                }
                server.Close();
            }

            // bound to the other address: that one only
            if ( haveOtherAddress )
            {
                CTCPServerSocket server( false );
                CAcceptCounter counter( server );
                ASSERT_TRUE( server.SetBindAddress( otherAddress ) );
                ASSERT_TRUE( ListenOnPortFreeAt( server, "127.0.0.1" ) );
                port = server.GetBoundPort();
                ASSERT_TRUE( 0 != port );
                ASSERT_TRUE( CanConnect( server, counter, otherAddress, port ) );
                ASSERT_TRUE( IsRefused( server, counter, "127.0.0.1", port ) );
                server.Close();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A TCP server told to listen on port 0 listens on a free port of the system and reports it, bound to the loopback address too" )
        try
        {
            CTCPServerSocket server( false );
            CAcceptCounter counter( server );
            ASSERT_TRUE( 0 == server.GetBoundPort() );
            ASSERT_TRUE( server.SetBindAddress( "127.0.0.1" ) );
            ASSERT_TRUE( server.ListenOnPort( 0 ) );
            ASSERT_TRUE( server.IsActive() );
            UInt16 boundPort = server.GetBoundPort();
            ASSERT_TRUE( 0 != boundPort );
            ASSERT_TRUE( 0 == server.GetPort() );
            if ( 0 != boundPort )
            {
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", boundPort ) );
            }
            server.Close();
            ASSERT_TRUE( 0 == server.GetBoundPort() );

            // a given port is the bound port
            const UInt16 port = TESTFW::FindFreeTcpPort();
            ASSERT_TRUE( server.ListenOnPort( port ) );
            ASSERT_TRUE( port == server.GetBoundPort() && port == server.GetPort() );
            server.Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A bind address that is neither a dotted IPv4 address nor an IPv6 address is refused and the server does not listen, not even on every NIC" )
        try
        {
            const UInt16 port = TESTFW::FindFreeTcpPort();
            const char* invalid[] = { "localhost", "256.1.1.1", "1.2.3", "1.2.3.4.5", "::1::", "[::1]:80", "abc", " 127.0.0.1", "127.0.0.1 ", "127.0.0.1:80", "-1.0.0.1", "127.0.0.", "http://127.0.0.1", "0x7f.0.0.1" };
            for ( UInt32 i=0; i<sizeof( invalid ) / sizeof( invalid[ 0 ] ); ++i )
            {
                CTCPServerSocket server( false );
                CAcceptCounter counter( server );
                ASSERT_FALSE( server.SetBindAddress( invalid[ i ] ) );
                ASSERT_FALSE( server.ListenOnPort( port ) );
                ASSERT_FALSE( server.IsActive() );
                ASSERT_FALSE( server.Listen() );
                ASSERT_TRUE( counter.m_serverErrors >= 2 );

                // nothing is listening
                CConnectAttempt attempt( "127.0.0.1", port );
                ASSERT_TRUE( attempt.WaitForOutcome( 5000 ) );
                ASSERT_FALSE( attempt.m_connected );
                attempt.Close();
                ASSERT_TRUE( 0 == counter.m_accepted );

                // a valid address after an invalid one works
                ASSERT_TRUE( server.SetBindAddress( "127.0.0.1" ) );
                ASSERT_TRUE( server.ListenOnPort( port ) && server.IsActive() );
                ASSERT_TRUE( CanConnect( server, counter, "127.0.0.1", port ) );
                server.Close();
            }

            // an address that is well formed but not one of this machine cannot be bound
            {
                CTCPServerSocket server( false );
                ASSERT_TRUE( server.SetBindAddress( "203.0.113.77" ) );
                ASSERT_FALSE( server.ListenOnPort( port ) );
                ASSERT_FALSE( server.IsActive() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A TCP client socket scheduled for destruction from within its connect, data or disconnect event goes, and sockets made after it work" )
        try
        {
            // the socket holds no lock of its own any more when it is deleted: a mutex that is destroyed while it is locked
            // is undefined behaviour, the thread sanitizer reports it and its deadlock detector loses track of its locks
            for ( int destroyIn=0; destroyIn<3; ++destroyIn )
            {
                CClientDestroyedInEvent check( (CClientDestroyedInEvent::TEventToDestroyIn) destroyIn );
                ASSERT_TRUE( check.Start() );
                if ( CClientDestroyedInEvent::DESTROY_IN_DISCONNECTED == destroyIn )
                {
                    ASSERT_TRUE( PumpUntilTrue( check.m_sawData, 10000 ) );
                    check.CloseFromServer();
                }
                ASSERT_TRUE( PumpUntilTrue( check.m_destroyed, 10000 ) );
                PumpFor( 20 );
            }

            // new sockets and their locks after it
            CTestTCPClientServer test( "pong" );
            ASSERT_TRUE( test.Start( 0 ) );
            ASSERT_TRUE( PumpUntil( CClientAndServerConnected( test ), 5000 ) );
            ASSERT_TRUE( test.Client().Send( "ping", 4 ) );
            ASSERT_TRUE( PumpUntil( CClientReceived( test, "pong" ), 5000 ) );
            test.Client().Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The test helper hands out free ports, each once, and from GUCEF_TEST_PORT_BASE upward when that is set" )
        try
        {
            const CORE::CString baseBefore = CORE::GetEnv( "GUCEF_TEST_PORT_BASE" );
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", "" );

            // free, not the same twice, and not from the ports the system gives to others on its own
            const UInt16 first = TESTFW::FindFreeTcpPort();
            const UInt16 second = TESTFW::FindFreeTcpPort();
            ASSERT_TRUE( first >= 20000 && first < 30000 && second >= 20000 && second < 30000 && first != second );
            {
                CTCPServerSocket server( false );
                ASSERT_TRUE( server.ListenOnPort( first ) );
                server.Close();
            }

            // from the base: that base and the ports above it, still only free ones and each once
            const UInt16 base = TESTFW::FindFreeTcpPort();
            ASSERT_TRUE( 0 != base && base < 65000 );
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", CORE::ToString( base ) );
            ASSERT_TRUE( base == TESTFW::TestPortBase() );
            const UInt16 fromBase = TESTFW::FindFreeTcpPort();
            const UInt16 nextFromBase = TESTFW::FindFreeUdpPort();
            ASSERT_TRUE( fromBase >= base && fromBase < base + 64 );
            ASSERT_TRUE( nextFromBase > fromBase && nextFromBase < base + 128 );
            {
                CTCPServerSocket server( false );
                ASSERT_TRUE( server.ListenOnPort( fromBase ) );
                server.Close();
            }

            // what is not a port is not a base
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", "70000" );
            ASSERT_TRUE( 0 == TESTFW::TestPortBase() );
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", "12a" );
            ASSERT_TRUE( 0 == TESTFW::TestPortBase() );

            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", baseBefore );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The test helper hands out ports free for TCP and UDP both, and passes over a port that only TCP has free" )
        try
        {
            const CORE::CString baseBefore = CORE::GetEnv( "GUCEF_TEST_PORT_BASE" );
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", "" );

            // both protocols can have it
            const UInt16 both = TESTFW::FindFreeTcpAndUdpPort();
            ASSERT_TRUE( 0 != both );
            {
                CTCPServerSocket server( false );
                CUDPSocket udp( false );
                ASSERT_TRUE( server.ListenOnPort( both ) );
                ASSERT_TRUE( udp.Open( both ) );
                udp.Close();
                server.Close();
            }

            // a port that is taken for UDP only is not handed out for both: the base is that port, the next one comes
            const UInt16 udpTaken = TESTFW::FindFreeUdpPort();
            ASSERT_TRUE( 0 != udpTaken && udpTaken < 65000 );
            CUDPSocket holder( false );
            ASSERT_TRUE( holder.Open( udpTaken ) );
            ASSERT_TRUE( 0 != TESTFW::TryBindTestPort( false, udpTaken ) );     // TCP has it free
            ASSERT_TRUE( 0 == TESTFW::TryBindTestPort( true, udpTaken ) );      // UDP does not
            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", CORE::ToString( udpTaken ) );
            const UInt16 next = TESTFW::FindFreeTcpAndUdpPort();
            ASSERT_TRUE( next > udpTaken && next < udpTaken + 64 );
            holder.Close();
            {
                CTCPServerSocket server( false );
                CUDPSocket udp( false );
                ASSERT_TRUE( server.ListenOnPort( next ) );
                ASSERT_TRUE( udp.Open( next ) );
                udp.Close();
                server.Close();
            }

            CORE::SetEnv( "GUCEF_TEST_PORT_BASE", baseBefore );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
