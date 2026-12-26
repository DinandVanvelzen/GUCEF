/*
 *  gucefCOMCORE_TestApp: GUCEF test application for the COMCORE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H ? */

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCode_Pump.h"
#include "TestIPAddressFamilies.h"

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

  #include <ifaddrs.h>
  #include <net/if.h>
  #include <unistd.h>

#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

  #include <stddef.h>
  #include <sys/prctl.h>
  #include <sys/syscall.h>
  #include <linux/filter.h>
  #include <linux/seccomp.h>

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::COMCORE;

#define ASSERT_TRUE( t )        GUCEF_TESTFW_ASSERT_TRUE( t )
#define ERRORHERE               GUCEF_TESTFW_ERRORHERE
#define NEEDS_IPV6              GUCEF_TESTFW_SKIP_IF( !CSocket::IsIPv6Available(), "this machine has no IPv6: no socket can be bound to ::1" )

namespace {

const UInt32 g_timeoutInMs = 5000;

/*-------------------------------------------------------------------------*/

CIPAddress
Parse( const char* text )
{
    CIPAddress address;
    ASSERT_TRUE( address.FromString( text ) );
    return address;
}

/*-------------------------------------------------------------------------*/

CIPAddress
LocalIPv4( UInt16 port )
{
    return CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, port );
}

/*-------------------------------------------------------------------------*/

CIPAddress
LocalIPv6( UInt16 port )
{
    return CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, port );
}

/*-------------------------------------------------------------------------*/

/** Keeps the datagrams and errors of a UDP socket */
class CDatagramCollector : public CORE::CObserver
{
    public:

    CDatagramCollector( CUDPSocket& socket )
        : CORE::CObserver()
        , m_count( 0 )
        , m_errorCount( 0 )
    {
        typedef CORE::CTEventHandlerFunctor< CDatagramCollector > TEventCallback;
        TEventCallback onDatagramsCallback( this, &CDatagramCollector::OnDatagrams );
        SubscribeTo( &socket, CUDPSocket::UDPPacketsRecievedEvent, onDatagramsCallback );
        TEventCallback onErrorCallback( this, &CDatagramCollector::OnError );
        SubscribeTo( &socket, CUDPSocket::UDPSocketErrorEvent, onErrorCallback );
    }

    virtual ~CDatagramCollector()
    {
        SignalUpcomingObserverDestruction();
    }

    bool WaitFor( UInt32 count )
    {
        return PumpUntilAtLeast( m_count, count, g_timeoutInMs );
    }

    UInt32 GetErrorCount( void ) const { return m_errorCount; }

    const CIPAddress& GetSource( void ) const { return m_source; }

    const CIPv4Address& GetIPv4Source( void ) const { return m_ipv4Source; }

    const CORE::CString& GetText( void ) const { return m_text; }

    private:

    void OnDatagrams( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        const CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
        for ( UInt32 i=0; i<data.packetsReceived; ++i )
        {
            const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
            m_text.Set( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
            m_source = data.packets[ i ].sourceIPAddress;
            m_ipv4Source = data.packets[ i ].sourceAddress;
            ++m_count;
        }
    }

    void OnError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_errorCount;
    }

    UInt32 m_count;
    UInt32 m_errorCount;
    CIPAddress m_source;
    CIPv4Address m_ipv4Source;
    CORE::CString m_text;
};

/*-------------------------------------------------------------------------*/

/** Keeps what the TCP clients of a server socket send, and answers them */
class CTcpEchoServer : public CORE::CObserver
{
    public:

    CTcpEchoServer( CTCPServerSocket& server )
        : CORE::CObserver()
        , m_connectCount( 0 )
        , m_disconnectCount( 0 )
        , m_connectionIndex( 0 )
    {
        typedef CORE::CTEventHandlerFunctor< CTcpEchoServer > TEventCallback;
        TEventCallback onConnectedCallback( this, &CTcpEchoServer::OnConnected );
        SubscribeTo( &server, CTCPServerSocket::ClientConnectedEvent, onConnectedCallback );
        TEventCallback onDisconnectedCallback( this, &CTcpEchoServer::OnDisconnected );
        SubscribeTo( &server, CTCPServerSocket::ClientDisconnectedEvent, onDisconnectedCallback );
    }

    virtual ~CTcpEchoServer()
    {
        SignalUpcomingObserverDestruction();
    }

    bool WaitForConnects( UInt32 count ) { return PumpUntilAtLeast( m_connectCount, count, g_timeoutInMs ); }

    bool WaitForDisconnects( UInt32 count ) { return PumpUntilAtLeast( m_disconnectCount, count, g_timeoutInMs ); }

    const CIPAddress& GetClient( void ) const { return m_client; }

    const CIPv4Address& GetIPv4Client( void ) const { return m_ipv4Client; }

    const CHostAddress& GetClientHost( void ) const { return m_clientHost; }

    UInt32 GetConnectionIndex( void ) const { return m_connectionIndex; }

    private:

    void OnConnected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        const CTCPServerSocket::TConnectionInfo& info = static_cast< CTCPServerSocket::TClientConnectedEventData* >( eventData )->GetData();
        m_client = info.connection->GetRemoteIPAddress();
        m_ipv4Client = info.connection->GetRemoteIP();
        m_clientHost = info.hostAddress;
        m_connectionIndex = info.connectionIndex;
        ++m_connectCount;

        typedef CORE::CTEventHandlerFunctor< CTcpEchoServer > TEventCallback;
        TEventCallback onDataCallback( this, &CTcpEchoServer::OnData );
        SubscribeTo( info.connection, CTCPConnection::DataRecievedEvent, onDataCallback );
    }

    void OnDisconnected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        CTCPServerSocket::TConnectionInfo info = static_cast< CTCPServerSocket::TClientDisconnectedEventData* >( eventData )->GetData().connectionInfo;
        UnsubscribeFrom( *info.connection );
        ++m_disconnectCount;
    }

    void OnData( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        const CORE::CDynamicBuffer& buffer = static_cast< CTCPConnection::TDataRecievedEventData* >( eventData )->GetData();
        static_cast< CTCPServerConnection* >( notifier )->Send( buffer.GetConstBufferPtr(), buffer.GetDataSize() );
    }

    UInt32 m_connectCount;
    UInt32 m_disconnectCount;
    UInt32 m_connectionIndex;
    CIPAddress m_client;
    CIPv4Address m_ipv4Client;
    CHostAddress m_clientHost;
};

/*-------------------------------------------------------------------------*/

/** Keeps the events of a TCP client */
class CTcpClientObserver : public CORE::CObserver
{
    public:

    CTcpClientObserver( CTCPClientSocket& client )
        : CORE::CObserver()
        , m_isConnected( false )
        , m_hasError( false )
        , m_receivedBytes( 0 )
    {
        typedef CORE::CTEventHandlerFunctor< CTcpClientObserver > TEventCallback;
        TEventCallback onConnectedCallback( this, &CTcpClientObserver::OnConnected );
        SubscribeTo( &client, CTCPConnection::ConnectedEvent, onConnectedCallback );
        TEventCallback onErrorCallback( this, &CTcpClientObserver::OnError );
        SubscribeTo( &client, CTCPConnection::SocketErrorEvent, onErrorCallback );
        TEventCallback onDataCallback( this, &CTcpClientObserver::OnData );
        SubscribeTo( &client, CTCPConnection::DataRecievedEvent, onDataCallback );
    }

    virtual ~CTcpClientObserver()
    {
        SignalUpcomingObserverDestruction();
    }

    bool WaitForConnect( void ) { return PumpUntilTrue( m_isConnected, g_timeoutInMs ); }

    bool WaitForError( void ) { return PumpUntilTrue( m_hasError, g_timeoutInMs ); }

    bool WaitForBytes( UInt32 count ) { return PumpUntilAtLeast( m_receivedBytes, count, g_timeoutInMs ); }

    bool HasError( void ) const { return m_hasError; }

    bool IsConnected( void ) const { return m_isConnected; }

    private:

    void OnConnected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) { m_isConnected = true; }

    void OnError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) { m_hasError = true; }

    void OnData( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        m_receivedBytes += static_cast< CTCPConnection::TDataRecievedEventData* >( eventData )->GetData().GetDataSize();
    }

    bool m_isConnected;
    bool m_hasError;
    UInt32 m_receivedBytes;
};

/*-------------------------------------------------------------------------*/

/** Keeps the peers of a UDP master socket */
class CChannelCollector : public CORE::CObserver
{
    public:

    CChannelCollector( CUDPMasterSocket& socket )
        : CORE::CObserver()
        , m_channelCount( 0 )
        , m_datagramCount( 0 )
        , m_channel( GUCEF_NULL )
    {
        typedef CORE::CTEventHandlerFunctor< CChannelCollector > TEventCallback;
        TEventCallback onChannelCallback( this, &CChannelCollector::OnChannel );
        SubscribeTo( &socket, CUDPMasterSocket::UDPChannelCreatedEvent, onChannelCallback );
    }

    virtual ~CChannelCollector()
    {
        SignalUpcomingObserverDestruction();
    }

    bool WaitForDatagrams( UInt32 count ) { return PumpUntilAtLeast( m_datagramCount, count, g_timeoutInMs ); }

    UInt32 GetChannelCount( void ) const { return m_channelCount; }

    CUDPChannel* GetLastChannel( void ) const { return m_channel; }

    private:

    void OnChannel( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        m_channel = static_cast< CUDPMasterSocket::UDPChannelCreatedEventData* >( eventData )->GetData();
        ++m_channelCount;
        typedef CORE::CTEventHandlerFunctor< CChannelCollector > TEventCallback;
        TEventCallback onDatagramCallback( this, &CChannelCollector::OnDatagram );
        SubscribeTo( m_channel, CUDPChannel::UDPPacketReceivedEvent, onDatagramCallback );
    }

    void OnDatagram( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) { ++m_datagramCount; }

    UInt32 m_channelCount;
    UInt32 m_datagramCount;
    CUDPChannel* m_channel;
};

/*-------------------------------------------------------------------------*/

/** Counts the messages in the log that have the given text in them */
class CLogMessageCounter : public CORE::CILogger
{
    public:

    CLogMessageCounter( const char* text )
        : CORE::CILogger()
        , m_text( text )
        , m_count( 0 )
        , m_lock()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
    }

    virtual ~CLogMessageCounter()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    UInt32 GetCount( void )
    {
        CORE::CLogStreamScope::FlushLogs();
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        return m_count;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        if ( logMessage.HasSubstr( m_text ) >= 0 )
            ++m_count;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    CORE::CString m_text;
    UInt32 m_count;
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

/** Destroys channels, or the master socket, while it hears of a new channel, a packet or the end of a channel */
class CChannelDestroyer : public CORE::CObserver
{
    public:

    enum EAction
    {
        ActionNone,
        ActionDestroyNewChannel,        /**< when it is created */
        ActionDestroyChannel,           /**< when it gets a packet */
        ActionDestroyAllChannels,       /**< when one of them is about to be destroyed */
        ActionDeleteMasterOnChannel,
        ActionDeleteMasterOnPacket,
        ActionDeleteMasterOnDestroy
    };

    CChannelDestroyer( EAction action )
        : CORE::CObserver()
        , m_master( new CUDPMasterSocket( false ) )
        , m_action( action )
        , m_channelCount( 0 )
        , m_packetCount( 0 )
        , m_destroyCount( 0 )
    {
        typedef CORE::CTEventHandlerFunctor< CChannelDestroyer > TEventCallback;
        TEventCallback onChannelCallback( this, &CChannelDestroyer::OnChannel );
        SubscribeTo( m_master, CUDPMasterSocket::UDPChannelCreatedEvent, onChannelCallback );
        TEventCallback onDestroyCallback( this, &CChannelDestroyer::OnDestroy );
        SubscribeTo( m_master, CUDPMasterSocket::UDPChannelToBeDestroyedEvent, onDestroyCallback );
    }

    virtual ~CChannelDestroyer()
    {
        SignalUpcomingObserverDestruction();
        delete m_master;
    }

    CUDPMasterSocket* GetMaster( void ) const { return m_master; }

    bool WaitForChannels( UInt32 count ) { return PumpUntilAtLeast( m_channelCount, count, g_timeoutInMs ); }

    bool WaitForPackets( UInt32 count ) { return PumpUntilAtLeast( m_packetCount, count, g_timeoutInMs ); }

    UInt32 GetChannelCount( void ) const { return m_channelCount; }

    UInt32 GetPacketCount( void ) const { return m_packetCount; }

    UInt32 GetDestroyCount( void ) const { return m_destroyCount; }

    private:

    void DeleteMaster( void )
    {
        CUDPMasterSocket* master = m_master;
        m_master = GUCEF_NULL;
        delete master;
    }

    /** For events of the master socket itself */
    void DeleteNotifyingMaster( void )
    {
        CUDPMasterSocket* master = m_master;
        m_master = GUCEF_NULL;
        master->ScheduleForDestruction();
    }

    void OnChannel( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_channelCount;
        CUDPChannel* channel = static_cast< CUDPMasterSocket::UDPChannelCreatedEventData* >( eventData )->GetData();
        if ( ActionDestroyNewChannel == m_action )
            m_master->DestroyChannelForAddress( channel->GetRemoteIPAddress() );
        else
        if ( ActionDeleteMasterOnChannel == m_action )
            DeleteNotifyingMaster();
        else
        {
            typedef CORE::CTEventHandlerFunctor< CChannelDestroyer > TEventCallback;
            TEventCallback onPacketCallback( this, &CChannelDestroyer::OnPacket );
            SubscribeTo( channel, CUDPChannel::UDPPacketReceivedEvent, onPacketCallback );
        }
    }

    void OnPacket( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_packetCount;
        if ( ActionDestroyChannel == m_action )
            m_master->DestroyChannelForAddress( static_cast< CUDPChannel* >( notifier )->GetRemoteIPAddress() );
        else
        if ( ActionDeleteMasterOnPacket == m_action )
            DeleteMaster();
    }

    void OnDestroy( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_destroyCount;
        if ( ActionDestroyAllChannels == m_action )
        {
            CUDPChannel* channel = static_cast< CUDPMasterSocket::UDPChannelToBeDestroyedEventData* >( eventData )->GetData();
            ASSERT_TRUE( !m_master->DestroyChannelForAddress( channel->GetRemoteIPAddress() ) );
            m_master->DestroyAllChannels();
        }
        else
        if ( ActionDeleteMasterOnDestroy == m_action )
            DeleteNotifyingMaster();
    }

    CUDPMasterSocket* m_master;
    EAction m_action;
    UInt32 m_channelCount;
    UInt32 m_packetCount;
    UInt32 m_destroyCount;
};

/*-------------------------------------------------------------------------*/

void
CheckTcpEcho( CTcpEchoServer& echo, const CIPAddress& serverAddress, UInt32 connectNumber )
{
    CTCPClientSocket client( false );
    CTcpClientObserver observer( client );
    ASSERT_TRUE( client.ConnectTo( serverAddress ) );
    ASSERT_TRUE( observer.WaitForConnect() );
    ASSERT_TRUE( echo.WaitForConnects( connectNumber ) );

    ASSERT_TRUE( client.GetRemoteIPAddress() == serverAddress );
    ASSERT_TRUE( client.GetRemoteTCPPort() == serverAddress.GetPortInHostByteOrder() );
    ASSERT_TRUE( client.GetRemoteHostName() == serverAddress.AddressAsString() );

    CIPAddress expectedClient = CIPAddress::GetLoopback( serverAddress.GetFamily() );
    ASSERT_TRUE( echo.GetClient().HasSameAddress( expectedClient ) );
    ASSERT_TRUE( 0 != echo.GetClient().GetPort() );
    ASSERT_TRUE( echo.GetClientHost().GetFirstIPAddress() == echo.GetClient() );
    ASSERT_TRUE( echo.GetClientHost().GetPortInHostByteOrder() == echo.GetClient().GetPortInHostByteOrder() );
    ASSERT_TRUE( echo.GetClientHost().GetHostname() == expectedClient.AddressAsString() );
    ASSERT_TRUE( echo.GetIPv4Client() == echo.GetClient().GetIPv4Address() );
    ASSERT_TRUE( serverAddress.IsIPv4() || CIPv4Address::None.GetAddress() == echo.GetIPv4Client().GetAddress() );

    ASSERT_TRUE( client.Send( "hello", 5 ) );
    ASSERT_TRUE( observer.WaitForBytes( 5 ) );
    client.Close();
    ASSERT_TRUE( echo.WaitForDisconnects( connectNumber ) );
}

/*-------------------------------------------------------------------------*/

void
TestText( void )
{
    GUCEF_TESTFW_TESTCASE( "IP address: text conversion" )
        try
        {
            // text, the family, the address alone, the port, the text with a port
            static const char* const valid[][ 5 ] =
            {
                { "1.2.3.4:80", "4", "1.2.3.4", "80", "1.2.3.4:80" },
                { "1.2.3.4", "4", "1.2.3.4", "0", "1.2.3.4:0" },
                { "0.0.0.0:65535", "4", "0.0.0.0", "65535", "0.0.0.0:65535" },
                { "255.255.255.255:1", "4", "255.255.255.255", "1", "255.255.255.255:1" },
                { "[2001:db8::1]:80", "6", "2001:db8::1", "80", "[2001:db8::1]:80" },
                { "[2001:db8::1]", "6", "2001:db8::1", "0", "[2001:db8::1]:0" },
                { "2001:db8::1", "6", "2001:db8::1", "0", "[2001:db8::1]:0" },
                { "2001:0DB8:0:0:0:0:0:0001", "6", "2001:db8::1", "0", "[2001:db8::1]:0" },
                { "::", "6", "::", "0", "[::]:0" },
                { "[::1]:4000", "6", "::1", "4000", "[::1]:4000" },
                { "[fe80::1%3]:80", "6", "fe80::1%3", "80", "[fe80::1%3]:80" },
                { "fe80::1%4294967295", "6", "fe80::1%4294967295", "0", "[fe80::1%4294967295]:0" },
                { "1111:2222:3333:4444:5555:6666:7777:8888", "6", "1111:2222:3333:4444:5555:6666:7777:8888", "0", "[1111:2222:3333:4444:5555:6666:7777:8888]:0" },
                { "[::ffff:1.2.3.4]:80", "4", "1.2.3.4", "80", "1.2.3.4:80" },
                { "::ffff:102:304", "4", "1.2.3.4", "0", "1.2.3.4:0" }
            };
            for ( size_t i=0; i<sizeof( valid ) / sizeof( valid[ 0 ] ); ++i )
            {
                CIPAddress address;
                const bool isUnderstood = address.FromString( valid[ i ][ 0 ] ) &&
                                          address.IsIPv4() == ( '4' == valid[ i ][ 1 ][ 0 ] ) &&
                                          address.AddressAsString() == valid[ i ][ 2 ] &&
                                          address.PortAsString() == valid[ i ][ 3 ] &&
                                          address.AddressAndPortAsString() == valid[ i ][ 4 ];
                if ( !isUnderstood )
                    GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "IP address test: \"" << valid[ i ][ 0 ] << "\" became \"" << address.AddressAndPortAsString() << "\"" );
                ASSERT_TRUE( isUnderstood );
                CIPAddress again;
                ASSERT_TRUE( again.FromString( address.AddressAndPortAsString() ) && again == address );
                ASSERT_TRUE( ToString( address ) == address.AddressAndPortAsString() );
            }

            static const char* const invalid[] =
            {
                "", " ", ":", "::1:", "host", "host:80", "1.2.3", "1.2.3.4.5", "1.2.3.256", "1.2.3.4:", "1.2.3.4:65536", "1.2.3.4:-1",
                "1.2.3.4:+1", "1.2.3.4: 80", "1.2.3.4:80x", "1.2.3.4:000080", " 1.2.3.4", "1.2.3.4%1", "[1.2.3.4]:80", "[2001:db8::1", "[2001:db8::1]80",
                "[2001:db8::1]:", "[2001:db8::1]:65536", "[2001:db8::1]:80:90", "[]:80", "[%1]:80", "2001:db8::1::2", "2001:db8:::1", "12345::1",
                "1:2:3:4:5:6:7", "1:2:3:4:5:6:7:8:9", "fe80::1%", "fe80::1%4294967296", "fe80::1%no such interface here",
                "1111:2222:3333:4444:5555:6666:7777:8888:1111:2222:3333:4444:5555:6666:7777:8888"
            };
            const CIPAddress before = Parse( "[fe80::9%2]:99" );
            for ( size_t i=0; i<sizeof( invalid ) / sizeof( invalid[ 0 ] ); ++i )
            {
                CIPAddress address = before;
                const bool isRefused = !address.FromString( invalid[ i ] ) && address == before;
                if ( !isRefused )
                    GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "IP address test: \"" << invalid[ i ] << "\" was understood as \"" << address.AddressAndPortAsString() << "\"" );
                ASSERT_TRUE( isRefused );
            }

            CIPAddress none;
            ASSERT_TRUE( !none.IsValid() && !none.IsIPv4() && !none.IsIPv6() && !none.IsAny() );
            ASSERT_TRUE( none.AddressAsString().IsNULLOrEmpty() && none.AddressAndPortAsString().IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestNormalForm( void )
{
    GUCEF_TESTFW_TESTCASE( "IP address: a mapped IPv4 address is the IPv4 address" )
        try
        {
            const CIPv4Address ipv4( "1.2.3.4", 80 );
            const CIPAddress direct( ipv4 );
            const CIPAddress mapped( CIPv6Address( ipv4 ), 80, 7 );
            ASSERT_TRUE( mapped.IsIPv4() );
            ASSERT_TRUE( 0 == mapped.GetScopeId() );
            ASSERT_TRUE( direct == mapped );
            ASSERT_TRUE( direct.GetHash() == mapped.GetHash() );
            ASSERT_TRUE( !( direct < mapped ) && !( mapped < direct ) );
            ASSERT_TRUE( mapped.GetIPv4Address() == ipv4 );
            ASSERT_TRUE( direct.GetIPv6Address().IsIPv4Mapped() );
            ASSERT_TRUE( direct.GetIPv6Address() == ipv4 );
            ASSERT_TRUE( direct.GetIPv6Address().ToString() == "::ffff:1.2.3.4" );

            // an IPv6 address has no IPv4 form, and ::1.2.3.4 is not a mapped one
            const CIPAddress ipv6 = Parse( "[2001:db8::1]:80" );
            ASSERT_TRUE( ipv6.GetIPv4Address() == CIPv4Address( CIPv4Address::None.GetAddress(), ipv6.GetPort() ) );
            ASSERT_TRUE( Parse( "::1.2.3.4" ).IsIPv6() );
            ASSERT_TRUE( ipv6.GetPort() == CIPv4Address::HostByteOrderToNetworkByteOrder( (UInt16) 80 ) );

            ASSERT_TRUE( Parse( "0.0.0.0" ).IsAny() && Parse( "::" ).IsAny() && !Parse( "::1" ).IsAny() && !Parse( "0.0.0.1" ).IsAny() );
            ASSERT_TRUE( Parse( "127.0.0.2" ).IsLoopback() && Parse( "::1" ).IsLoopback() && !Parse( "::2" ).IsLoopback() && !Parse( "128.0.0.1" ).IsLoopback() );
            ASSERT_TRUE( Parse( "224.0.0.1" ).IsMulticast() && Parse( "239.1.1.1" ).IsMulticast() && Parse( "ff02::1" ).IsMulticast() );
            ASSERT_TRUE( !Parse( "192.0.2.2" ).IsMulticast() && !Parse( "240.0.0.1" ).IsMulticast() && !Parse( "fe80::1" ).IsMulticast() );
            ASSERT_TRUE( Parse( "169.254.1.1" ).IsLinkLocal() && Parse( "fe80::1" ).IsLinkLocal() && !Parse( "2001:db8::1" ).IsLinkLocal() );
            ASSERT_TRUE( LocalIPv4( 5 ) == Parse( "127.0.0.1:5" ) && LocalIPv6( 5 ) == Parse( "[::1]:5" ) );
            ASSERT_TRUE( CIPAddress::GetAny( CIPAddress::FamilyIPv4, 5 ) == Parse( "0.0.0.0:5" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestOrderAndHash( void )
{
    GUCEF_TESTFW_TESTCASE( "IP address: order and hash" )
        try
        {
            static const char* const ascending[] =
            {
                "1.2.3.4:80", "1.2.3.4:443", "1.2.3.5:1", "9.0.0.0:1", "10.0.0.0:1", "200.0.0.0:1",
                "[::1]:1", "[::1]:256", "[::2]:1", "[2001:db8::1]:80", "[fe80::1]:80", "[fe80::1%1]:80", "[fe80::1%2]:80", "[fe80::1%256]:80", "[fe80::2]:80"
            };
            const size_t count = sizeof( ascending ) / sizeof( ascending[ 0 ] );
            CIPAddress::TIPAddressSet sorted;
            GUCEF::set< UInt64 > hashes;
            for ( size_t i=0; i<count; ++i )
            {
                const CIPAddress first = Parse( ascending[ i ] );
                sorted.insert( Parse( ascending[ count - 1 - i ] ) );
                hashes.insert( first.GetHash() );
                for ( size_t n=0; n<count; ++n )
                {
                    const CIPAddress second = Parse( ascending[ n ] );
                    ASSERT_TRUE( ( first < second ) == ( i < n ) );
                    ASSERT_TRUE( ( first == second ) == ( i == n ) );
                    ASSERT_TRUE( ( first != second ) == ( i != n ) );
                }
                ASSERT_TRUE( first.GetHash() == Parse( ascending[ i ] ).GetHash() );
            }
            ASSERT_TRUE( count == sorted.size() );
            ASSERT_TRUE( count == hashes.size() );
            ASSERT_TRUE( *sorted.begin() == Parse( ascending[ 0 ] ) );
            ASSERT_TRUE( CIPAddress() < Parse( ascending[ 0 ] ) );

            ASSERT_TRUE( Parse( "[::1]:1" ).HasSameAddress( Parse( "[::1]:2" ) ) );
            ASSERT_TRUE( !Parse( "[fe80::1%1]:1" ).HasSameAddress( Parse( "[fe80::1%2]:1" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestIPv4AddressClasses( void )
{
    GUCEF_TESTFW_TESTCASE( "IPv4 address: loopback, class and multicast" )
        try
        {
            ASSERT_TRUE( CIPv4Address::Loopback.AddressAsString() == "127.0.0.1" );
            ASSERT_TRUE( 0x7F000001 == CIPv4Address::Loopback.GetAddressInHostByteOrder() );

            ASSERT_TRUE( 'A' == CIPv4Address( "10.0.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'A' == CIPv4Address( "127.0.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'B' == CIPv4Address( "128.0.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'B' == CIPv4Address( "191.255.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'C' == CIPv4Address( "192.0.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'C' == CIPv4Address( "223.0.0.1", 0 ).GetIPClass() );
            ASSERT_TRUE( 'D' == CIPv4Address( "224.0.0.251", 0 ).GetIPClass() );
            ASSERT_TRUE( 'D' == CIPv4Address( "239.255.255.250", 0 ).GetIPClass() );
            ASSERT_TRUE( 'E' == CIPv4Address( "240.0.0.1", 0 ).GetIPClass() );

            ASSERT_TRUE( CIPv4Address( "224.0.0.251", 0 ).IsMulticast() && CIPv4Address( "239.255.255.250", 0 ).IsMulticast() );
            ASSERT_TRUE( !CIPv4Address( "10.0.0.1", 0 ).IsMulticast() && !CIPv4Address( "223.0.0.1", 0 ).IsMulticast() );
            ASSERT_TRUE( !CIPv4Address( "240.0.0.1", 0 ).IsMulticast() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestIPv6AddressText( void )
{
    GUCEF_TESTFW_TESTCASE( "IPv6 address: text and subnet mask" )
        try
        {
            CIPv6Address address;
            ASSERT_TRUE( address.FromIPv6String( "2001:db8:ffff:ffff:ffff::1" ) );
            ASSERT_TRUE( address.ToString() == "2001:db8:ffff:ffff:ffff::1" );
            ASSERT_TRUE( address.ToString().ByteSize() == 27 );

            CIPv6Address masked = address;
            ASSERT_TRUE( masked.ApplyMask( 64 ) && masked.ToString() == "2001:db8:ffff:ffff::" );
            masked = address;
            ASSERT_TRUE( masked.ApplyMask( 60 ) && masked.ToString() == "2001:db8:ffff:fff0::" );
            masked = address;
            ASSERT_TRUE( masked.ApplyMask( 128 ) && masked == address );
            masked = address;
            ASSERT_TRUE( masked.ApplyMask( 0 ) && masked.IsUnspecified() );

            CORE::CString ipv4Text;
            ASSERT_TRUE( CIPv6Address::TryConvertIPv4StringToIPv6Address( "1.2.3.4", address ) );
            ASSERT_TRUE( address.IsIPv4Mapped() && address.TryConvertToIPv4String( ipv4Text ) && ipv4Text == "1.2.3.4" );
            ASSERT_TRUE( ipv4Text.ByteSize() == 8 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestHostAddress( void )
{
    GUCEF_TESTFW_TESTCASE( "Host address and name lookup with both families" )
        try
        {
            CHostAddress host;
            ASSERT_TRUE( !host.GetFirstIPAddress().IsValid() );
            host = Parse( "[fe80::1%3]:80" );
            ASSERT_TRUE( host.GetFirstIPAddress() == Parse( "[fe80::1%3]:80" ) );
            ASSERT_TRUE( host.GetHostname() == "fe80::1%3" && 80 == host.GetPortInHostByteOrder() );
            ASSERT_TRUE( host.HostnameAndPortAsString() == "[fe80::1%3]:80" && host.GetFirstAddressAndPortAsString() == "[fe80::1%3]:80" );
            ASSERT_TRUE( !host.HasDnsBasedHostname() );
            ASSERT_TRUE( host.Refresh() && host.GetFirstIPAddress() == Parse( "[fe80::1%3]:80" ) );
            CHostAddress other( host );
            ASSERT_TRUE( other.Equals( host, true ) );
            ASSERT_TRUE( other.SetPortInHostByteOrder( 81 ) && 81 == other.GetPortInHostByteOrder() && !other.Equals( host, true ) );
            other.Assign( host, false );
            ASSERT_TRUE( other.GetFirstIPAddress() == Parse( "[fe80::1%3]:81" ) );
            host = Parse( "1.2.3.4:80" );
            ASSERT_TRUE( host.GetFirstIPv4Address() == CIPv4Address( "1.2.3.4", 80 ) && host.IsIPv4Only() );
            ASSERT_TRUE( host.HostnameAndPortAsString() == "1.2.3.4:80" );

            CIPAddress::TIPAddressVector addresses;
            ASSERT_TRUE( CDnsResolver::Resolve( "fe80::1%3", 80, addresses ) && 1 == addresses.size() && addresses[ 0 ] == Parse( "[fe80::1%3]:80" ) );
            ASSERT_TRUE( CDnsResolver::Resolve( "1.2.3.4", 80, addresses ) && 1 == addresses.size() && addresses[ 0 ] == Parse( "1.2.3.4:80" ) );
            ASSERT_TRUE( CDnsResolver::Resolve( "localhost", 80, addresses ) && !addresses.empty() );
            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            // systems differ in the name they have for ::1. The question is that of the resolver, for both families: one for IPv6
            // alone can have an answer from a source that a question for both does not get to
            const char* const names[] = { "localhost", "ip6-localhost" };
            for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
            {
                struct addrinfo hints;
                memset( &hints, 0, sizeof( hints ) );
                hints.ai_family = AF_UNSPEC;
                struct addrinfo* results = GUCEF_NULL;
                if ( 0 != getaddrinfo( names[ i ], GUCEF_NULL, &hints, &results ) )
                    continue;
                bool isIPv6Known = false;
                for ( const struct addrinfo* result = results; GUCEF_NULL != result; result = result->ai_next )
                    isIPv6Known = isIPv6Known || AF_INET6 == result->ai_family;
                freeaddrinfo( results );
                if ( !isIPv6Known )
                    continue;
                bool hasIPv6 = false;
                CIPAddress::TIPAddressVector found;
                ASSERT_TRUE( CDnsResolver::Resolve( names[ i ], 80, found ) );
                for ( size_t n=0; n<found.size(); ++n )
                    hasIPv6 = hasIPv6 || found[ n ] == LocalIPv6( 80 );
                ASSERT_TRUE( hasIPv6 );
            }
            #endif
            for ( size_t i=0; i<addresses.size(); ++i )
            {
                ASSERT_TRUE( addresses[ i ].IsLoopback() && 80 == addresses[ i ].GetPortInHostByteOrder() );
                for ( size_t n=0; n<i; ++n )
                    ASSERT_TRUE( addresses[ i ] != addresses[ n ] );
            }
            ASSERT_TRUE( !CDnsResolver::Resolve( "", 80, addresses ) && addresses.empty() );
            ASSERT_TRUE( !CDnsResolver::Resolve( "1.2.3.4:90", 80, addresses ) && addresses.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUdpIPv4( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: IPv4 with both kinds of addresses" )
        try
        {
            CUDPSocket receiver( false );
            CDatagramCollector received( receiver );
            ASSERT_TRUE( receiver.Open( CIPv4Address( "127.0.0.1", 0 ) ) );
            ASSERT_TRUE( 0 != receiver.GetPort() && receiver.GetLocalAddress() == LocalIPv4( receiver.GetPort() ) );

            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( LocalIPv4( 0 ) ) );
            ASSERT_TRUE( 3 == sender.SendPacketTo( LocalIPv4( receiver.GetPort() ), "one", 3 ) );
            ASSERT_TRUE( received.WaitFor( 1 ) );
            ASSERT_TRUE( 3 == sender.SendPacketTo( CIPv4Address( "127.0.0.1", receiver.GetPort() ), "two", 3 ) );
            ASSERT_TRUE( received.WaitFor( 2 ) );
            ASSERT_TRUE( received.GetText() == "two" );
            ASSERT_TRUE( received.GetSource() == sender.GetLocalAddress() );
            ASSERT_TRUE( received.GetIPv4Source() == CIPv4Address( "127.0.0.1", sender.GetPort() ) );

            // opened again without an address it keeps the one it had
            const UInt16 port = receiver.GetPort();
            receiver.Close();
            ASSERT_TRUE( !receiver.IsActive() && receiver.Open() && port == receiver.GetPort() );
            ASSERT_TRUE( 5 == sender.SendPacketTo( LocalIPv4( port ), "three", 5 ) );
            ASSERT_TRUE( received.WaitFor( 3 ) );

            CUDPSocket neverOpened( false );
            ASSERT_TRUE( !neverOpened.Open() && 0 == neverOpened.GetPort() );
            ASSERT_TRUE( !neverOpened.Open( CIPAddress() ) && !neverOpened.IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/** A link local IPv6 address of this machine with its scope, an address without a family if it has none */
CIPAddress
FindLinkLocalIPv6Address( void )
{
    CIPAddress found;
    struct ifaddrs* interfaces = GUCEF_NULL;
    if ( 0 != getifaddrs( &interfaces ) )
        return found;
    for ( const struct ifaddrs* entry = interfaces; GUCEF_NULL != entry && !found.IsValid(); entry = entry->ifa_next )
    {
        if ( GUCEF_NULL == entry->ifa_addr || AF_INET6 != entry->ifa_addr->sa_family )
            continue;
        struct sockaddr_in6 ipv6;
        memcpy( &ipv6, entry->ifa_addr, sizeof( ipv6 ) );
        CIPAddress address;
        address.SetIPv6( reinterpret_cast< const UInt8* >( &ipv6.sin6_addr ), 0, (UInt32) if_nametoindex( entry->ifa_name ) );
        if ( address.IsLinkLocal() )
            found = address;
    }
    freeifaddrs( interfaces );
    return found;
}

/*-------------------------------------------------------------------------*/

void
TestLinkLocalScope( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a link local address is used with its scope" )
        const CIPAddress linkLocal = FindLinkLocalIPv6Address();
        GUCEF_TESTFW_SKIP_IF( !linkLocal.IsValid(), "this machine has no link local IPv6 address" );
        try
        {
            CUDPSocket receiver( false );
            CDatagramCollector received( receiver );
            ASSERT_TRUE( receiver.Open( linkLocal ) );
            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( linkLocal ) );
            ASSERT_TRUE( 5 == sender.SendPacketTo( receiver.GetLocalAddress(), "scope", 5 ) );
            ASSERT_TRUE( received.WaitFor( 1 ) );
            ASSERT_TRUE( received.GetSource() == sender.GetLocalAddress() );
            ASSERT_TRUE( 0 != received.GetSource().GetScopeId() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

#endif

/*-------------------------------------------------------------------------*/

void
TestUdpIPv6( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: IPv6" )
        NEEDS_IPV6;
        try
        {
            CUDPSocket receiver( false );
            CDatagramCollector received( receiver );
            ASSERT_TRUE( receiver.Open( LocalIPv6( 0 ) ) );
            ASSERT_TRUE( 0 != receiver.GetPort() && receiver.GetLocalAddress() == LocalIPv6( receiver.GetPort() ) );

            // a socket that is not open yet is opened for the family of the destination
            CUDPSocket sender( false );
            CDatagramCollector answers( sender );
            ASSERT_TRUE( 5 == sender.SendPacketTo( receiver.GetLocalAddress(), "hello", 5 ) );
            ASSERT_TRUE( sender.GetLocalAddress() == CIPAddress::GetAny( CIPAddress::FamilyIPv6, sender.GetPort() ) );
            ASSERT_TRUE( received.WaitFor( 1 ) );
            ASSERT_TRUE( received.GetText() == "hello" );
            ASSERT_TRUE( received.GetSource() == LocalIPv6( sender.GetPort() ) );
            ASSERT_TRUE( received.GetIPv4Source() == received.GetSource().GetIPv4Address() );

            ASSERT_TRUE( 6 == receiver.SendPacketTo( received.GetSource(), "answer", 6 ) );
            ASSERT_TRUE( answers.WaitFor( 1 ) );
            ASSERT_TRUE( answers.GetText() == "answer" && answers.GetSource() == receiver.GetLocalAddress() );

            // the address that stands for every address is taken as the machine itself
            ASSERT_TRUE( 4 == sender.SendPacketTo( CIPAddress::GetAny( CIPAddress::FamilyIPv6, receiver.GetPort() ), "self", 4 ) );
            ASSERT_TRUE( received.WaitFor( 2 ) && received.GetText() == "self" );

            const UInt16 port = receiver.GetPort();
            receiver.Close();
            ASSERT_TRUE( receiver.Open() && receiver.GetLocalAddress() == LocalIPv6( port ) );
            ASSERT_TRUE( 5 == sender.SendPacketTo( LocalIPv6( port ), "again", 5 ) );
            ASSERT_TRUE( received.WaitFor( 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: blocking receive over IPv6" )
        NEEDS_IPV6;
        try
        {
            CUDPSocket receiver( true );
            ASSERT_TRUE( receiver.SetNrOfReceiveBuffers( 1 ) );
            ASSERT_TRUE( receiver.Open( LocalIPv6( 0 ) ) );
            CUDPSocket sender( false );
            ASSERT_TRUE( 5 == sender.SendPacketTo( receiver.GetLocalAddress(), "hello", 5 ) );

            char buffer[ 16 ];
            CIPAddress source;
            ASSERT_TRUE( 5 == receiver.Recieve( source, buffer, sizeof( buffer ) ) );
            ASSERT_TRUE( 0 == memcmp( buffer, "hello", 5 ) );
            ASSERT_TRUE( source == LocalIPv6( sender.GetPort() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a socket for IPv6 does not send to an address of IPv4" )
        NEEDS_IPV6;
        try
        {
            CUDPSocket receiver( false );
            CDatagramCollector received( receiver );
            ASSERT_TRUE( receiver.Open( LocalIPv4( 0 ) ) );
            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
            ASSERT_TRUE( -1 == sender.SendPacketTo( CIPv4Address( "127.0.0.1", receiver.GetPort() ), "one", 3 ) );
            ASSERT_TRUE( -1 == sender.SendPacketTo( LocalIPv4( receiver.GetPort() ), "two", 3 ) );
            ASSERT_TRUE( !received.WaitFor( 1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a destination of the other family is an error" )
        NEEDS_IPV6;
        try
        {
            CUDPSocket ipv4( false );
            CDatagramCollector ipv4Events( ipv4 );
            ASSERT_TRUE( ipv4.Open( LocalIPv4( 0 ) ) );
            ASSERT_TRUE( -1 == ipv4.SendPacketTo( LocalIPv6( 9 ), "x", 1 ) );
            ASSERT_TRUE( 1 == ipv4Events.GetErrorCount() );
            ASSERT_TRUE( -1 == ipv4.SendPacketTo( CIPAddress(), "x", 1 ) );
            ASSERT_TRUE( 2 == ipv4Events.GetErrorCount() );

            CUDPSocket ipv6( false );
            CDatagramCollector ipv6Events( ipv6 );
            ASSERT_TRUE( ipv6.Open( LocalIPv6( 0 ) ) );
            ASSERT_TRUE( -1 == ipv6.SendPacketTo( LocalIPv4( 9 ), "x", 1 ) );
            ASSERT_TRUE( 1 == ipv6Events.GetErrorCount() );
            ASSERT_TRUE( ipv4.IsActive() && ipv6.IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUdpPerFamily( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a socket per family on one port" )
        NEEDS_IPV6;
        try
        {
            CUDPSocket ipv6( false );
            CDatagramCollector ipv6Received( ipv6 );
            ASSERT_TRUE( ipv6.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
            const UInt16 port = ipv6.GetPort();
            CUDPSocket ipv4( false );
            CDatagramCollector ipv4Received( ipv4 );
            ASSERT_TRUE( ipv4.Open( port ) );

            CUDPSocket ipv4Sender( false );
            CUDPSocket ipv6Sender( false );
            ASSERT_TRUE( 4 == ipv4Sender.SendPacketTo( LocalIPv4( port ), "ipv4", 4 ) );
            ASSERT_TRUE( 4 == ipv6Sender.SendPacketTo( LocalIPv6( port ), "ipv6", 4 ) );
            ASSERT_TRUE( ipv4Received.WaitFor( 1 ) && ipv4Received.GetText() == "ipv4" );
            ASSERT_TRUE( ipv6Received.WaitFor( 1 ) && ipv6Received.GetText() == "ipv6" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: channels of a master socket over IPv6" )
        NEEDS_IPV6;
        try
        {
            CUDPMasterSocket master( false );
            CChannelCollector channels( master );
            ASSERT_TRUE( master.Open( LocalIPv6( 0 ) ) );

            CUDPSocket ipv6( false );
            CDatagramCollector ipv6Answers( ipv6 );
            ASSERT_TRUE( ipv6.Open( LocalIPv6( 0 ) ) );

            ASSERT_TRUE( 1 == ipv6.SendPacketTo( LocalIPv6( master.GetPort() ), "c", 1 ) );
            ASSERT_TRUE( channels.WaitForDatagrams( 1 ) && 1 == channels.GetChannelCount() );
            CUDPChannel* channel = channels.GetLastChannel();
            ASSERT_TRUE( channel == master.GetChannelForAddress( ipv6.GetLocalAddress() ) );
            if ( GUCEF_NULL != channel )
            {
                ASSERT_TRUE( channel->GetRemoteIPAddress() == ipv6.GetLocalAddress() );
                ASSERT_TRUE( 1 == channel->SendPacket( "d", 1 ) );
                ASSERT_TRUE( ipv6Answers.WaitFor( 1 ) );
            }
            ASSERT_TRUE( master.DestroyChannelForAddress( ipv6.GetLocalAddress() ) );
            ASSERT_TRUE( GUCEF_NULL == master.GetChannelForAddress( ipv6.GetLocalAddress() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUdpMasterSocket( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a channel of a master socket that is destroyed by whoever hears of it" )
        try
        {
            CChannelDestroyer onCreate( CChannelDestroyer::ActionDestroyNewChannel );
            ASSERT_TRUE( GUCEF_NULL == onCreate.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.1:9" ) ) );
            ASSERT_TRUE( 1 == onCreate.GetChannelCount() && 0 == onCreate.GetMaster()->GetNrOfChannels() );

            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( LocalIPv4( 0 ) ) );
            ASSERT_TRUE( onCreate.GetMaster()->Open( LocalIPv4( 0 ) ) );
            for ( int i=0; i<3; ++i )
                ASSERT_TRUE( 1 == sender.SendPacketTo( LocalIPv4( onCreate.GetMaster()->GetPort() ), "x", 1 ) );
            ASSERT_TRUE( onCreate.WaitForChannels( 4 ) );
            ASSERT_TRUE( 0 == onCreate.GetMaster()->GetNrOfChannels() );

            // the packets that follow in the same read get a new channel each
            CChannelDestroyer onPacket( CChannelDestroyer::ActionDestroyChannel );
            ASSERT_TRUE( onPacket.GetMaster()->Open( LocalIPv4( 0 ) ) );
            for ( int i=0; i<3; ++i )
                ASSERT_TRUE( 1 == sender.SendPacketTo( LocalIPv4( onPacket.GetMaster()->GetPort() ), "x", 1 ) );
            ASSERT_TRUE( onPacket.WaitForPackets( 3 ) );
            ASSERT_TRUE( 3 == onPacket.GetChannelCount() && 0 == onPacket.GetMaster()->GetNrOfChannels() );

            CChannelDestroyer onDestroy( CChannelDestroyer::ActionDestroyAllChannels );
            onDestroy.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.1:9" ) );
            onDestroy.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.2:9" ) );
            ASSERT_TRUE( onDestroy.GetMaster()->DestroyChannelForAddress( Parse( "10.0.0.1:9" ) ) );
            ASSERT_TRUE( 0 == onDestroy.GetMaster()->GetNrOfChannels() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a master socket that is deleted by whoever hears of its channels" )
        try
        {
            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( LocalIPv4( 0 ) ) );

            CChannelDestroyer onPacket( CChannelDestroyer::ActionDeleteMasterOnPacket );
            ASSERT_TRUE( onPacket.GetMaster()->Open( LocalIPv4( 0 ) ) );
            const CIPAddress packetPort = LocalIPv4( onPacket.GetMaster()->GetPort() );
            for ( int i=0; i<3; ++i )
                ASSERT_TRUE( 1 == sender.SendPacketTo( packetPort, "x", 1 ) );
            ASSERT_TRUE( onPacket.WaitForPackets( 1 ) );
            ASSERT_TRUE( GUCEF_NULL == onPacket.GetMaster() && 1 == onPacket.GetPacketCount() );

            CChannelDestroyer onChannel( CChannelDestroyer::ActionDeleteMasterOnChannel );
            ASSERT_TRUE( onChannel.GetMaster()->Open( LocalIPv4( 0 ) ) );
            const CIPAddress channelPort = LocalIPv4( onChannel.GetMaster()->GetPort() );
            for ( int i=0; i<3; ++i )
                ASSERT_TRUE( 1 == sender.SendPacketTo( channelPort, "x", 1 ) );
            ASSERT_TRUE( onChannel.WaitForChannels( 1 ) );
            ASSERT_TRUE( GUCEF_NULL == onChannel.GetMaster() && 1 == onChannel.GetChannelCount() );

            CChannelDestroyer onReserve( CChannelDestroyer::ActionDeleteMasterOnChannel );
            ASSERT_TRUE( GUCEF_NULL == onReserve.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.1:9" ) ) );

            CChannelDestroyer onDestroy( CChannelDestroyer::ActionDeleteMasterOnDestroy );
            onDestroy.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.1:9" ) );
            onDestroy.GetMaster()->ReserveChannelForAddress( Parse( "10.0.0.2:9" ) );
            onDestroy.GetMaster()->DestroyAllChannels();
            ASSERT_TRUE( GUCEF_NULL == onDestroy.GetMaster() && 1 == onDestroy.GetDestroyCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: new sources get no channels beyond the maximum of a master socket" )
        try
        {
            CLogMessageCounter messages( "packets of new sources are dropped" );
            CChannelDestroyer observer( CChannelDestroyer::ActionNone );
            CUDPMasterSocket& master = *observer.GetMaster();
            ASSERT_TRUE( master.GetMaxNrOfChannels() == CUDPMasterSocket::DefaultMaxNrOfChannels );
            master.SetMaxNrOfChannels( 2 );
            ASSERT_TRUE( master.Open( LocalIPv4( 0 ) ) );
            const CIPAddress masterAddress = LocalIPv4( master.GetPort() );

            CUDPSocket known( false );
            ASSERT_TRUE( 1 == known.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( observer.WaitForPackets( 1 ) );
            for ( int i=0; i<5; ++i )
            {
                CUDPSocket stranger( false );
                ASSERT_TRUE( stranger.Open( LocalIPv4( 0 ) ) );
                ASSERT_TRUE( 1 == stranger.SendPacketTo( masterAddress, "x", 1 ) );
            }
            // sent last, so it ends the wait
            ASSERT_TRUE( 1 == known.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( observer.WaitForPackets( 3 ) );
            ASSERT_TRUE( 2 == master.GetNrOfChannels() && 3 == observer.GetPacketCount() );
            ASSERT_TRUE( 4 == master.GetNrOfDroppedPackets() );
            ASSERT_TRUE( 1 == messages.GetCount() );

            // room for new ones, and the maximum is reached a second time
            master.DestroyAllChannels();
            CUDPSocket first( false );
            CUDPSocket second( false );
            CUDPSocket third( false );
            ASSERT_TRUE( 1 == first.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( 1 == second.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( 1 == third.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( 1 == first.SendPacketTo( masterAddress, "x", 1 ) );
            ASSERT_TRUE( observer.WaitForPackets( 6 ) );
            ASSERT_TRUE( 5 == master.GetNrOfDroppedPackets() );
            ASSERT_TRUE( 2 == messages.GetCount() );

            // whoever uses the object is not held to the maximum
            ASSERT_TRUE( GUCEF_NULL != master.ReserveChannelForAddress( Parse( "10.0.0.1:9" ) ) );
            ASSERT_TRUE( 3 == master.GetNrOfChannels() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUdpIPv6Multicast( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: IPv6 multicast" )
        NEEDS_IPV6;

        // the group of one machine only, so nothing leaves it. A machine without a route for multicast cannot send there
        const CIPAddress group = Parse( "ff01::4d2" );
        CUDPSocket receiver( false );
        receiver.SetAllowMulticastLoopback( true );
        CDatagramCollector received( receiver );
        ASSERT_TRUE( receiver.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
        GUCEF_TESTFW_SKIP_IF( !receiver.Join( group ), "this machine has no network interface for IPv6 multicast" );
        try
        {
            CIPAddress destination = group;
            destination.SetPortInHostByteOrder( receiver.GetPort() );
            ASSERT_TRUE( 5 == receiver.SendPacketTo( destination, "group", 5 ) );
            ASSERT_TRUE( received.WaitFor( 1 ) && received.GetText() == "group" );
            ASSERT_TRUE( receiver.Leave( group ) );
            ASSERT_TRUE( !receiver.Leave( group ) );
            ASSERT_TRUE( !receiver.Join( LocalIPv6( 0 ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTcp( void )
{
    GUCEF_TESTFW_TESTCASE( "TCP: IPv6" )
        NEEDS_IPV6;
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( !server.GetBoundAddress().IsValid() );
            ASSERT_TRUE( server.ListenOnAddress( LocalIPv6( 0 ) ) );
            ASSERT_TRUE( server.GetBoundAddress() == LocalIPv6( server.GetBoundPort() ) && 0 != server.GetBoundPort() );
            ASSERT_TRUE( server.GetBindAddress() == "::1" );
            CheckTcpEcho( echo, server.GetBoundAddress(), 1 );
            CheckTcpEcho( echo, server.GetBoundAddress(), 2 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TCP: IPv4 with an address of either kind" )
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( server.ListenOnAddress( LocalIPv4( 0 ) ) );
            CheckTcpEcho( echo, server.GetBoundAddress(), 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TCP: a listening socket per family on one port" )
        NEEDS_IPV6;
        try
        {
            CTCPServerSocket ipv6Server( false, 10 );
            CTcpEchoServer ipv6Echo( ipv6Server );
            ASSERT_TRUE( ipv6Server.ListenOnAddress( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
            const UInt16 port = ipv6Server.GetBoundPort();
            CTCPServerSocket ipv4Server( false, 10 );
            CTcpEchoServer ipv4Echo( ipv4Server );
            ASSERT_TRUE( ipv4Server.ListenOnPort( port ) );
            CheckTcpEcho( ipv4Echo, LocalIPv4( port ), 1 );
            CheckTcpEcho( ipv6Echo, LocalIPv6( port ), 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TCP: sending to a connection of a known client only" )
        NEEDS_IPV6;
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( server.ListenOnAddress( LocalIPv6( 0 ) ) );
            CTCPClientSocket client( false );
            CTcpClientObserver observer( client );
            ASSERT_TRUE( client.ConnectTo( server.GetBoundAddress(), true ) );
            ASSERT_TRUE( echo.WaitForConnects( 1 ) );

            const UInt32 index = echo.GetConnectionIndex();
            CIPAddress other = echo.GetClient();
            other.SetPortInHostByteOrder( (UInt16) ( other.GetPortInHostByteOrder() ^ 1 ) );
            const CIPv4Address ipv4Form = echo.GetClient().GetIPv4Address();
            ASSERT_TRUE( !server.SendToConnection( index, "no", 2, other ) );
            ASSERT_TRUE( !server.SendToConnection( index, "no", 2, &ipv4Form ) );
            ASSERT_TRUE( !server.SendToConnection( 1000, "no", 2, echo.GetClient() ) );
            ASSERT_TRUE( server.SendToConnection( index, "yes", 3, echo.GetClient() ) );
            ASSERT_TRUE( observer.WaitForBytes( 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Gives access to the lock of a client */
class CTcpClientWithLock : public CTCPClientSocket
{
    public:

    CTcpClientWithLock( bool blocking )
        : CTCPClientSocket( blocking )
    {
    }

    /** @return false when this thread does not hold the lock */
    bool ReleaseLock( void ) { return MT::LOCKSTATUS_OPERATION_SUCCESS == Unlock(); }
};

/*-------------------------------------------------------------------------*/

void
TestTcpByText( void )
{
    GUCEF_TESTFW_TESTCASE( "TCP: IPv6 addresses as text" )
        NEEDS_IPV6;
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( server.SetBindAddress( "::1" ) && server.ListenOnPort( 0 ) );
            ASSERT_TRUE( server.GetBindAddress() == "::1" );
            ASSERT_TRUE( server.GetBoundAddress() == LocalIPv6( server.GetBoundPort() ) );

            const char* const texts[] = { "::1", "[::1]", "[::1]:9" };
            for ( UInt32 i=0; i<sizeof( texts ) / sizeof( texts[ 0 ] ); ++i )
            {
                CTCPClientSocket client( false );
                CTcpClientObserver observer( client );
                ASSERT_TRUE( client.ConnectTo( texts[ i ], server.GetBoundPort() ) );
                ASSERT_TRUE( observer.WaitForConnect() && echo.WaitForConnects( i + 1 ) );
                ASSERT_TRUE( client.GetRemoteIPAddress() == server.GetBoundAddress() );
            }
            server.Close();

            ASSERT_TRUE( server.SetBindAddress( "[::1]" ) && server.ListenOnPort( 0 ) );
            ASSERT_TRUE( server.GetBoundAddress() == LocalIPv6( server.GetBoundPort() ) );
            server.Close();

            const char* const refused[] = { "[::1]:80", "::1::", "127.0.0.1:80", "1.2.3", "localhost" };
            for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            {
                ASSERT_TRUE( !server.SetBindAddress( refused[ i ] ) );
                ASSERT_TRUE( !server.ListenOnPort( 0 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TCP: a mapped IPv4 address as text is the IPv4 address" )
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( server.SetBindAddress( "::ffff:127.0.0.1" ) && server.ListenOnPort( 0 ) );
            ASSERT_TRUE( server.GetBoundAddress() == LocalIPv4( server.GetBoundPort() ) );
            CHostAddress listenAddress;
            server.GetListenAddress( listenAddress );
            ASSERT_TRUE( listenAddress.GetFirstIPv4Address().AddressAsString() == "127.0.0.1" );

            CTCPClientSocket client( false );
            ASSERT_TRUE( client.ConnectTo( "::ffff:127.0.0.1", server.GetBoundPort() ) );
            ASSERT_TRUE( echo.WaitForConnects( 1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TCP: a blocking connect that succeeds at once" )
        try
        {
            CTCPServerSocket server( false, 10 );
            CTcpEchoServer echo( server );
            ASSERT_TRUE( server.ListenOnAddress( LocalIPv4( 0 ) ) );

            CTcpClientWithLock client( true );
            CTcpClientObserver observer( client );
            ASSERT_TRUE( client.ConnectTo( server.GetBoundAddress() ) );
            ASSERT_TRUE( client.IsActive() && observer.IsConnected() && !observer.HasError() );
            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            // only a lock that is held can be released
            ASSERT_TRUE( !client.ReleaseLock() );
            #endif
            ASSERT_TRUE( client.Send( "hello", 5 ) );
            ASSERT_TRUE( echo.WaitForConnects( 1 ) );
            client.Close();
            ASSERT_TRUE( !client.IsActive() && echo.WaitForDisconnects( 1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/** The descriptor the system hands out next: the lowest one that is free */
int
GetNextDescriptor( void )
{
    const int descriptor = ::socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP );
    if ( descriptor >= 0 )
        ::close( descriptor );
    return descriptor;
}

/*-------------------------------------------------------------------------*/

void
TestFailuresKeepNoDescriptors( void )
{
    GUCEF_TESTFW_TESTCASE( "TCP: a failed listen or connect leaves no descriptor open" )
        try
        {
            CTCPServerSocket inUse( false, 1 );
            ASSERT_TRUE( inUse.ListenOnAddress( LocalIPv4( 0 ) ) );
            CTCPServerSocket server( false, 1 );
            CTCPClientSocket client( false );

            const int before = GetNextDescriptor();
            for ( int i=0; i<3; ++i )
            {
                ASSERT_TRUE( !server.ListenOnAddress( inUse.GetBoundAddress() ) );

                // a TCP connection to every machine of the network is refused at once
                ASSERT_TRUE( !client.ConnectTo( Parse( "255.255.255.255:9" ) ) );
                ASSERT_TRUE( !client.IsActive() );
            }
            ASSERT_TRUE( before == GetNextDescriptor() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

#endif

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) && defined( SYS_socket )

/** From here on the system refuses this process sockets for IPv6, as a kernel without IPv6 does */
bool
TakeIPv6Away( void )
{
    const UInt32 lowWordOfFamily = (UInt32) offsetof( struct seccomp_data, args[ 0 ] );     // little endian
    struct sock_filter instructions[] =
    {
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, nr ) ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, SYS_socket, 0, 3 ),
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, lowWordOfFamily ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, AF_INET6, 0, 1 ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EAFNOSUPPORT ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ALLOW )
    };
    struct sock_fprog program;
    program.len = (unsigned short) ( sizeof( instructions ) / sizeof( instructions[ 0 ] ) );
    program.filter = instructions;
    return 0 == prctl( PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0 ) && 0 == prctl( PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program );
}

/*-------------------------------------------------------------------------*/

int
CheckSocketsWithoutIPv6( void )
{
    if ( !TakeIPv6Away() )
        return 1;
    if ( CSocket::IsIPv6Available() )
        return 2;

    CUDPSocket receiver( false );
    CDatagramCollector received( receiver );
    if ( !receiver.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) || !receiver.IsActive() || 0 != received.GetErrorCount() )
        return 3;
    if ( receiver.GetLocalAddress() != CIPAddress::GetAny( CIPAddress::FamilyIPv4, receiver.GetPort() ) )
        return 4;
    CUDPSocket sender( false );
    if ( 5 != sender.SendPacketTo( LocalIPv4( receiver.GetPort() ), "hello", 5 ) || !received.WaitFor( 1 ) || !received.GetSource().IsIPv4() )
        return 5;

    CTCPServerSocket server( false, 10 );
    CTcpEchoServer echo( server );
    if ( !server.ListenOnPort( 0 ) )
        return 6;
    CTCPClientSocket client( false );
    CTcpClientObserver observer( client );
    if ( !client.ConnectTo( LocalIPv4( server.GetBoundPort() ), true ) || !echo.WaitForConnects( 1 ) || !client.Send( "hello", 5 ) || !observer.WaitForBytes( 5 ) )
        return 7;

    // what was explicitly asked for with IPv6 fails
    CUDPSocket ipv6( false );
    if ( ipv6.Open( LocalIPv6( 0 ) ) || ipv6.IsActive() )
        return 8;
    CTCPServerSocket ipv6Server( false, 10 );
    if ( ipv6Server.ListenOnAddress( LocalIPv6( 0 ) ) || ipv6Server.IsActive() )
        return 9;
    CTCPClientSocket ipv6Client( false );
    CTcpClientObserver ipv6Observer( ipv6Client );
    if ( ipv6Client.ConnectTo( LocalIPv6( 9 ) ) || ipv6Client.IsActive() || !ipv6Observer.HasError() )
        return 10;
    return 0;
}

#endif

/*-------------------------------------------------------------------------*/

void
TestFallback( void )
{
    GUCEF_TESTFW_TESTCASE( "IPv4 works and IPv6 fails on a system without IPv6" )

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) && defined( SYS_socket )

        try
        {
            // in a process of its own: what is taken away does not come back
            char exePath[ 4096 ];
            ssize_t exePathLength = readlink( "/proc/self/exe", exePath, sizeof( exePath ) - 1 );
            ASSERT_TRUE( exePathLength > 0 );
            exePath[ exePathLength > 0 ? exePathLength : 0 ] = '\0';

            const CORE::CString resultFile = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucef_without_ipv6_" + CORE::ToString( MT::GetCurrentThreadID() ) + ".txt" );
            CORE::DeleteFile( resultFile );
            CORE::CProcess::TStringVector args;
            args.push_back( GUCEF_COMCORE_TESTAPP_WITHOUT_IPV6_ARG );
            args.push_back( resultFile );
            CORE::CProcess child;
            child.SetIsolateFromParent( true );
            ASSERT_TRUE( child.Launch( exePath, args ) );
            Int32 exitCode = -1;
            const bool ended = child.WaitForExit( 60000, exitCode );
            if ( !ended )
                child.Terminate( false );
            ASSERT_TRUE( ended );
            CORE::CString outcome;
            ASSERT_TRUE( CORE::LoadTextFileAsString( resultFile, outcome ) );
            CORE::DeleteFile( resultFile );
            if ( "0" != outcome )
                GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "The process without IPv6 ended with outcome " << outcome << ", see CheckSocketsWithoutIPv6()" );
            ASSERT_TRUE( "0" == outcome );
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "IPv6 can be taken away from a process on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

int
RunSocketsWithoutIPv6( const char* resultFile )
{GUCEF_TRACE;

    int outcome = -1;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) && defined( SYS_socket )
    outcome = CheckSocketsWithoutIPv6();
    #endif

    // the outcome goes into the file: the exit code of a process is not only ours (a sanitizer sets it too)
    CORE::CFileAccess file( resultFile, "wb" );
    if ( file.IsValid() )
        file.Write( CORE::ToString( (Int32) outcome ), false );
    file.Close();
    return outcome;
}

/*-------------------------------------------------------------------------*/

void
PerformIPAddressFamiliesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ip_address_families" );

    TestText();
    TestNormalForm();
    TestOrderAndHash();
    TestIPv4AddressClasses();
    TestIPv6AddressText();
    TestHostAddress();
    TestUdpIPv4();
    TestUdpIPv6();
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    TestLinkLocalScope();
    #endif
    TestUdpPerFamily();
    TestUdpMasterSocket();
    TestUdpIPv6Multicast();
    TestTcp();
    TestTcpByText();

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    TestFailuresKeepNoDescriptors();
    #endif

    TestFallback();
}

/*-------------------------------------------------------------------------*/
