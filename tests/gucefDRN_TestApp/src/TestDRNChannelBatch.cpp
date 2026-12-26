/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#include "gucefCOMCORE_CUdpDatagram.h"
#define GUCEF_COMCORE_CUDPDATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */

#ifndef GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"
#define GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#endif /* GUCEF_COMCORE_CTCPCLIENTSOCKET_H ? */

#ifndef GUCEF_DRN_CDRNUDPSENDBATCH_H
#include "gucefDRN_CDRNUdpSendBatch.h"
#define GUCEF_DRN_CDRNUDPSENDBATCH_H
#endif /* GUCEF_DRN_CDRNUDPSENDBATCH_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif

#ifndef GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H
#include "TestDRNTestUtils.h"
#define GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#include "TestDRNChannelBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

namespace {

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )
#define NEEDS_IPV6      GUCEF_TESTFW_SKIP_IF( !COMCORE::CSocket::IsIPv6Available(), "this machine has no IPv6" )

/** An address of the test network that nobody has, on an interface of 1500 bytes */
static const char* const g_addressOnSmallInterface = "10.9.0.2";

/*-------------------------------------------------------------------------*/

static DRN::CDRNEndpoint
Endpoint( const CORE::CString& scheme, const CORE::CString& host, UInt16 port, const CORE::CString& params = CORE::CString::Empty )
{
    return DRN::CDRNEndpoint( scheme + "://" + ( host.IsNULLOrEmpty() ? ":" + CORE::ToString( port ) : DRN::CDRNEndpoint::MakeHostAndPort( host, port ) ) + params );
}

/*-------------------------------------------------------------------------*/

/** One end: the channels a listener accepts and what arrives on them or on one channel */
class CEnd : public CORE::CObserver
{
    public:

    CEnd( void )
        : CORE::CObserver()
        , channels()
        , sizes()
        , firstBytes()
        , count( 0 )
        , errorCount( 0 )
        , echo( false )
        , keep( true )
    {
    }

    virtual ~CEnd()
    {
        UnsubscribeAllFromObserver();
    }

    void Watch( DRN::CIDRNChannelListener& listener ) { SubscribeTo( &listener ); }

    void Watch( DRN::CIDRNChannel& channel ) { SubscribeTo( &channel ); }

    GUCEF::vector< DRN::CIDRNChannelPtr > channels;
    GUCEF::vector< UInt32 > sizes;
    GUCEF::vector< UInt32 > firstBytes;
    UInt32 count;
    UInt32 errorCount;
    bool echo;
    bool keep;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CIDRNChannelListener::ChannelAcceptedEvent == eventid )
        {
            DRN::CIDRNChannelPtr channel = static_cast< DRN::CDRNChannelEventData* >( eventdata )->GetData();
            channels.push_back( channel );
            SubscribeTo( channel.GetPointerAlways() );
        }
        else
        if ( DRN::CIDRNChannel::PacketReceivedEvent == eventid )
        {
            const CORE::CDynamicBuffer& data = static_cast< const DRN::CDRNPacketEventData* >( eventdata )->GetData();
            ++count;
            if ( keep )
            {
                sizes.push_back( data.GetDataSize() );
                firstBytes.push_back( data.GetDataSize() > 1 ? static_cast< const UInt8* >( data.GetConstBufferPtr() )[ 1 ] : 0 );
            }
            if ( echo )
                static_cast< DRN::CIDRNChannel* >( notifier )->SendPacket( data.GetConstBufferPtr(), data.GetDataSize() );
        }
        else
        if ( DRN::CIDRNChannel::ChannelErrorEvent == eventid )
        {
            ++errorCount;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** The datagrams a plain socket receives */
class CDatagrams : public CORE::CObserver
{
    public:

    explicit CDatagrams( COMCORE::CUDPSocket& socket )
        : CORE::CObserver()
        , count( 0 )
        , last()
    {
        SubscribeTo( &socket, COMCORE::CUDPSocket::UDPPacketsRecievedEvent );
    }

    virtual ~CDatagrams()
    {
        UnsubscribeAllFromObserver();
    }

    UInt32 count;
    CORE::CDynamicBuffer last;

    protected:

    virtual void OnNotify( CORE::CNotifier*, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( COMCORE::CUDPSocket::UDPPacketsRecievedEvent != eventid )
            return;
        const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& packets = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventdata )->GetData();
        for ( UInt32 i=0; i<packets.packetsReceived && i<packets.packets.size(); ++i )
        {
            const CORE::CDynamicBuffer& data = packets.packets[ i ].dataBuffer.GetData();
            last.SetDataSize( 0 );
            last.CopyFrom( 0, data.GetDataSize(), data.GetConstBufferPtr() );
            ++count;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** A udp listener with what it accepts, and a channel connected to it */
class CUdpPair
{
    public:

    CUdpPair( void )
        : listener()
        , server()
        , client()
        , channel( GUCEF_NEW DRN::CDRNUdpChannel() )
        , clientChannelPtr( channel )
    {
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        server.Watch( listener );
        client.Watch( *channel );
    }

    bool Setup( const DRN::CDRNEndpoint& listenOn, const DRN::CDRNEndpoint& connectTo )
    {
        listener.SetStatelessCookies( false );
        return listener.Listen( listenOn ) && channel->Connect( connectTo );
    }

    /** A packet which the listener takes for one of DRN, byte 1 is the number */
    bool Send( DRN::CIDRNChannel& from, UInt8 number, UInt32 size = 100 )
    {
        CORE::CDynamicBuffer packet;
        packet.SetDataSize( size );
        memset( packet.GetBufferPtr(), 0, size );
        static_cast< UInt8* >( packet.GetBufferPtr() )[ 0 ] = DRN::DRN_PROTOCOL_ID;
        static_cast< UInt8* >( packet.GetBufferPtr() )[ 1 ] = number;
        return from.SendPacket( packet.GetConstBufferPtr(), size );
    }

    bool Exchange( void )
    {
        server.echo = true;
        UInt32 before = client.count;
        return Send( *channel, 1 ) && PumpUntil( client.count, before + 1, 3000 );
    }

    DRN::CDRNUdpChannel* Accepted( void )
    {
        return server.channels.empty() ? GUCEF_NULL : static_cast< DRN::CDRNUdpChannel* >( server.channels[ 0 ].GetPointerAlways() );
    }

    DRN::CDRNUdpChannelListener listener;
    CEnd server;
    CEnd client;
    DRN::CDRNUdpChannel* channel;
    DRN::CIDRNChannelPtr clientChannelPtr;
};

/*-------------------------------------------------------------------------*/

void
TestEndpoints( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: endpoints with IPv6 addresses parse, and text and endpoint turn into each other unchanged" )
    try
    {
        DRN::CDRNEndpoint udp( "udp://[2001:db8::1]:4000" );
        ASSERT_TRUE( udp.IsValid() );
        ASSERT_TRUE( "2001:db8::1" == udp.GetHost() );
        ASSERT_TRUE( 4000 == udp.GetPort() );
        ASSERT_TRUE( "udp://[2001:db8::1]:4000" == udp.ToString() );

        static const char* const wellFormed[] = { "udp://[::1]:4000", "tcp://[2001:db8::1]:65535?maxConnections=4", "udp://[fe80::1%eth0]:4000",
                                                  "udp://[fe80::1%3]:4000?maxPacketSize=1200", "tcp://[::]:0", "udp://[::ffff:127.0.0.1]:5", "udp://[::1]",
                                                  "ws://[::1]:8080/game/lobby?max=8", "relay://[::1]:7000/session1/42", "udp://:4000", "tcp://127.0.0.1:80",
                                                  "tcp://example.org:4000", "relay://relay.example.org:7000/a:b/1" };
        for ( UInt32 i=0; i<sizeof( wellFormed )/sizeof( wellFormed[ 0 ] ); ++i )
        {
            DRN::CDRNEndpoint endpoint;
            const bool parsed = endpoint.FromString( wellFormed[ i ] );
            if ( !parsed || endpoint.ToString() != wellFormed[ i ] )
                GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "endpoint: " << wellFormed[ i ] << " became " << endpoint.ToString() );
            ASSERT_TRUE( parsed );
            ASSERT_TRUE( endpoint.ToString() == wellFormed[ i ] );
            ASSERT_TRUE( DRN::CDRNEndpoint( endpoint.ToString() ) == endpoint );
        }
        ASSERT_TRUE( "fe80::1%eth0" == DRN::CDRNEndpoint( "udp://[fe80::1%eth0]:4000" ).GetHost() );
        ASSERT_TRUE( "/game/lobby" == DRN::CDRNEndpoint( "ws://[::1]:8080/game/lobby" ).GetPath() );
        ASSERT_TRUE( 0 == DRN::CDRNEndpoint( "udp://[::1]" ).GetPort() );
        ASSERT_TRUE( "[::1]:7" == DRN::CDRNEndpoint::MakeHostAndPort( "::1", 7 ) );
        ASSERT_TRUE( "10.0.0.1:7" == DRN::CDRNEndpoint::MakeHostAndPort( "10.0.0.1", 7 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: malformed endpoints are refused and give no host and no port" )
    try
    {
        static const char* const malformed[] = { "udp://[::1", "udp://[::1]x", "udp://[::1]80", "udp://[::1]:", "udp://[::1]:8x", "udp://[::1]:65536",
                                                 "udp://[::1]:123456", "udp://[]:80", "udp://[127.0.0.1]:80", "udp://[localhost]:80", "udp://::1:4000",
                                                 "udp://a:b:4000", "udp://[::1%]:80", "udp://[::1%a%b]:80", "udp://[[::1]]:80", "udp://[::1]]:80",
                                                 "udp://::1]:80", "udp://[1:2:3:4:5:6:7:8:9]:80", "udp://[g::1]:80", "udp://[::1]:-1" };
        for ( UInt32 i=0; i<sizeof( malformed )/sizeof( malformed[ 0 ] ); ++i )
        {
            DRN::CDRNEndpoint endpoint;
            const bool parsed = endpoint.FromString( malformed[ i ] );
            if ( parsed || endpoint.IsValid() )
                GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "accepted: " << malformed[ i ] );
            ASSERT_TRUE( !parsed );
            ASSERT_TRUE( !endpoint.IsValid() );
            ASSERT_TRUE( endpoint.GetHost().IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == endpoint.GetPort() );

            DRN::CDRNUdpChannel channel;
            ASSERT_TRUE( !channel.Connect( endpoint ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: every address of a host, the families alternating, as endpoints that need no lookup" )
    try
    {
        DRN::CDRNEndpoint::TEndpointVector endpoints;
        ASSERT_TRUE( DRN::CDRNEndpoint( "udp://localhost:4000?maxPacketSize=900" ).ResolveEndpoints( endpoints ) );
        ASSERT_TRUE( !endpoints.empty() );
        for ( UInt32 i=0; i<endpoints.size(); ++i )
        {
            COMCORE::CIPAddress address;
            ASSERT_TRUE( address.FromString( endpoints[ i ].GetAddress() ) );
            ASSERT_TRUE( address.IsLoopback() && 4000 == address.GetPortInHostByteOrder() );
            ASSERT_TRUE( 900 == endpoints[ i ].GetParams().GetValueAlways( "maxPacketSize", CORE::CVariant( 0 ) ).AsUInt32( 0 ) );
        }
        ASSERT_TRUE( DRN::CDRNEndpoint( "ws://[::1]:80/x" ).ResolveEndpoints( endpoints ) );
        ASSERT_TRUE( 1 == endpoints.size() && "ws://[::1]:80/x" == endpoints[ 0 ].ToString() );

        // as before, a name means its IPv4 address when it has one
        COMCORE::CIPAddress address;
        ASSERT_TRUE( DRN::CDRNEndpoint( "udp://localhost:4000" ).ResolveAddress( address ) );
        ASSERT_TRUE( address.IsIPv4() );
        ASSERT_TRUE( !DRN::CDRNEndpoint( "udp://:4000" ).ResolveAddress( address ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAddressBans( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: an address ban holds for the /64 of an IPv6 address, and for an IPv4 address in either form" )
    try
    {
        ASSERT_TRUE( "2001:db8:1:2::/64" == DRN::CDRNEndpoint::GetAddressKey( "2001:db8:1:2:3:4:5:6" ) );
        ASSERT_TRUE( "2001:db8:1:2::/64" == DRN::CDRNEndpoint::GetAddressKey( "2001:DB8:1:2::/64" ) );
        ASSERT_TRUE( "2001:db8:1::/48" == DRN::CDRNEndpoint::GetWideAddressKey( "2001:db8:1:2::/64" ) );
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "::ffff:10.1.2.3" ) );
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "10.1.2.3" ) );
        ASSERT_TRUE( "host.example" == DRN::CDRNEndpoint::GetAddressKey( "host.example" ) );
        ASSERT_TRUE( "relayhost:7000/s/1" == DRN::CDRNEndpoint::GetAddressKey( "relayhost:7000/s/1" ) );

        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::5" ) );
        // many addresses of one household
        for ( UInt32 i=0; i<256; ++i )
            ASSERT_TRUE( bans.IsAddressBanned( "2001:db8:1:2:" + CORE::UInt32ToString( i ) + ":ffff::1" ) );
        ASSERT_TRUE( !bans.IsAddressBanned( "2001:db8:1:3::5" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::6" ) );
        ASSERT_TRUE( 2 == bans.GetCount() );
        ASSERT_TRUE( !bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::7" ) );
        ASSERT_TRUE( bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::/64" ) );
        ASSERT_TRUE( !bans.IsAddressBanned( "2001:db8:1:2::5" ) );

        // every machine of the network has the same /64 of link local addresses
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "fe80::1%2" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "fe80::1%2" ) && !bans.IsAddressBanned( "fe80::2%2" ) );

        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "10.1.2.3" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "::ffff:10.1.2.3" ) && !bans.IsAddressBanned( "10.1.2.4" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_USER_ID, "::1" ) );
        ASSERT_TRUE( !bans.IsUserBanned( "::2" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a ban file with plain addresses is read, and bans of a /64 survive the file" )
    try
    {
        CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( path, "gucefDRN_TestApp_bans_" + CORE::UInt32ToString( NextTestPort() ) + ".txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "# bans\naddress\t0\t10.1.2.3\told\naddress\t0\t2001:db8:9::1\t\naddress\t0\t2001:db8:a::/64\tnet\n" ) );
        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.LoadFromFile( path ) );
        ASSERT_TRUE( 3 == bans.GetCount() );
        ASSERT_TRUE( bans.IsAddressBanned( "10.1.2.3" ) && bans.IsAddressBanned( "2001:db8:9::77" ) && bans.IsAddressBanned( "2001:db8:a::1" ) );
        ASSERT_TRUE( bans.SaveToFile( path ) );
        DRN::CDRNBanList again;
        ASSERT_TRUE( again.LoadFromFile( path ) );
        DRN::TDRNBanEntryVector entries;
        again.GetEntries( entries );
        bool isKept = false;
        for ( UInt32 i=0; i<entries.size(); ++i )
            isKept = isKept || "2001:db8:9::1" == entries[ i ].m_value;
        ASSERT_TRUE( 3 == entries.size() && isKept );
        ASSERT_TRUE( again.IsAddressBanned( "2001:db8:9::2" ) );
        CORE::DeleteFile( path );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUdpFamilies( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: udp over IPv6, the accepted channel has the address of the peer" )
    NEEDS_IPV6;
    try
    {
        UInt16 port = NextTestPort();
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( Endpoint( "udp", "::1", port ), Endpoint( "udp", "::1", port ) ) );
        ASSERT_TRUE( pair.Exchange() );
        REQUIRE_TRUE( GUCEF_NULL != pair.Accepted() );
        ASSERT_TRUE( "::1" == pair.Accepted()->GetRemoteEndpoint().GetHost() );
        ASSERT_TRUE( pair.Accepted()->GetRemoteEndpoint().IsValid() );
        ASSERT_TRUE( 1452 == pair.channel->GetInterfacePacketLimit() );
        ASSERT_TRUE( 1200 == pair.channel->GetCapabilities().m_maxPacketSize );
        ASSERT_TRUE( !pair.listener.GetIPv6Socket()->GetDontFragment() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: udp without a bind address takes IPv4 and IPv6, each on its own socket" )
    NEEDS_IPV6;
    try
    {
        UInt16 port = NextTestPort();
        CUdpPair ipv4;
        REQUIRE_TRUE( ipv4.Setup( Endpoint( "udp", "", port ), Endpoint( "udp", "127.0.0.1", port ) ) );
        REQUIRE_TRUE( GUCEF_NULL != ipv4.listener.GetIPv6Socket() && ipv4.listener.GetIPv6Socket() != ipv4.listener.GetSocket() );
        ASSERT_TRUE( ipv4.listener.GetSocket()->GetLocalAddress().IsIPv4() );
        ASSERT_TRUE( ipv4.listener.GetIPv6Socket()->GetLocalAddress().IsIPv6() );
        ASSERT_TRUE( ipv4.Exchange() );
        REQUIRE_TRUE( GUCEF_NULL != ipv4.Accepted() );
        ASSERT_TRUE( "127.0.0.1" == ipv4.Accepted()->GetRemoteEndpoint().GetHost() );
        ASSERT_TRUE( 1472 == ipv4.channel->GetInterfacePacketLimit() );

        CEnd client6;
        DRN::CIDRNChannelPtr channel6( GUCEF_NEW DRN::CDRNUdpChannel() );
        client6.Watch( *channel6.GetPointerAlways() );
        REQUIRE_TRUE( channel6->Connect( Endpoint( "udp", "::1", port ) ) );
        ASSERT_TRUE( ipv4.Send( *channel6.GetPointerAlways(), 2 ) );
        ASSERT_TRUE( PumpUntil( client6.count, 1, 3000 ) );
        ASSERT_TRUE( 2 == ipv4.listener.GetChannelCount() );
        ASSERT_TRUE( 2 == ipv4.server.channels.size() && "::1" == ipv4.server.channels[ 1 ]->GetRemoteEndpoint().GetHost() );

        REQUIRE_TRUE( ipv4.listener.Listen( Endpoint( "udp", "", NextTestPort(), "?ipv6=false" ) ) );
        ASSERT_TRUE( GUCEF_NULL == ipv4.listener.GetIPv6Socket() && ipv4.listener.IsListening() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a udp listener on a given address takes its family only" )
    NEEDS_IPV6;
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            const char* listenOn = 0 == i ? "::1" : "127.0.0.1";
            const char* other = 0 == i ? "127.0.0.1" : "::1";
            UInt16 port = NextTestPort();
            CUdpPair pair;
            REQUIRE_TRUE( pair.Setup( Endpoint( "udp", "", port, CORE::CString( "?bindAddress=" ) + listenOn ), Endpoint( "udp", other, port ) ) );
            pair.Send( *pair.channel, 1 );
            PumpFor( 100 );
            ASSERT_TRUE( 0 == pair.listener.GetChannelCount() );

            // and the channel opens a socket of the family it is told to connect to next
            REQUIRE_TRUE( pair.channel->Connect( Endpoint( "udp", listenOn, port ) ) );
            ASSERT_TRUE( pair.Exchange() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Sends a HELLO from a plain socket and returns the cookie of the retry, ready to echo in front of the HELLO */
static bool
ObtainCookie( COMCORE::CUDPSocket& socket, CDatagrams& datagrams, const COMCORE::CIPAddress& listener, CORE::CDynamicBuffer& echo )
{
    UInt8 hello[ 48 ];
    memset( hello, 1, sizeof( hello ) );
    hello[ 0 ] = DRN::DRN_PROTOCOL_ID;
    UInt32 before = datagrams.count;
    if ( socket.SendPacketTo( listener, hello, (UInt16) sizeof( hello ) ) < 0 || !PumpUntil( datagrams.count, before + 1, 3000 ) )
        return false;
    if ( DRN::DRN_UDP_COOKIE_SIZE != datagrams.last.GetDataSize() )
        return false;
    echo.SetDataSize( 0 );
    echo.CopyFrom( 0, DRN::DRN_UDP_COOKIE_SIZE, datagrams.last.GetConstBufferPtr() );
    echo.CopyFrom( DRN::DRN_UDP_COOKIE_SIZE, (UInt32) sizeof( hello ), hello );
    static_cast< UInt8* >( echo.GetBufferPtr() )[ 0 ] = DRN::DRN_UDP_COOKIE_ECHO;
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestCookies( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: a cookie is good for the family, address and port it was given to only" )
    NEEDS_IPV6;
    try
    {
        DRN::CDRNUdpChannelListener listener;
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        CEnd server;
        server.Watch( listener );
        UInt16 port = NextTestPort();
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "", port ) ) );

        const COMCORE::CIPAddress listener4 = COMCORE::CIPAddress::GetLoopback( COMCORE::CIPAddress::FamilyIPv4, port );
        const COMCORE::CIPAddress listener6 = COMCORE::CIPAddress::GetLoopback( COMCORE::CIPAddress::FamilyIPv6, port );
        COMCORE::CUDPSocket source6( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
        REQUIRE_TRUE( source6.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv6 ) ) );
        CDatagrams datagrams6( source6 );
        CORE::CDynamicBuffer echo6;
        REQUIRE_TRUE( ObtainCookie( source6, datagrams6, listener6, echo6 ) );

        // the same port of the other family, and another port of the same one
        COMCORE::CUDPSocket source4( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
        REQUIRE_TRUE( source4.Open( COMCORE::CIPv4Address( "127.0.0.1", source6.GetPort() ) ) );
        CDatagrams datagrams4( source4 );
        source4.SendPacketTo( listener4, echo6.GetConstBufferPtr(), (UInt16) echo6.GetDataSize() );
        COMCORE::CUDPSocket other6( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
        REQUIRE_TRUE( other6.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv6 ) ) );
        other6.SendPacketTo( listener6, echo6.GetConstBufferPtr(), (UInt16) echo6.GetDataSize() );
        PumpFor( 100 );
        ASSERT_TRUE( 2 == listener.GetInvalidCookieCount() );
        ASSERT_TRUE( 0 == listener.GetChannelCount() );

        // the cookie of IPv4 is not one of IPv6
        CORE::CDynamicBuffer echo4;
        REQUIRE_TRUE( ObtainCookie( source4, datagrams4, listener4, echo4 ) );
        source6.SendPacketTo( listener6, echo4.GetConstBufferPtr(), (UInt16) echo4.GetDataSize() );
        PumpFor( 100 );
        ASSERT_TRUE( 3 == listener.GetInvalidCookieCount() );
        ASSERT_TRUE( 0 == listener.GetChannelCount() );

        source6.SendPacketTo( listener6, echo6.GetConstBufferPtr(), (UInt16) echo6.GetDataSize() );
        source4.SendPacketTo( listener4, echo4.GetConstBufferPtr(), (UInt16) echo4.GetDataSize() );
        ASSERT_TRUE( PumpUntil( server.count, 2, 3000 ) );
        ASSERT_TRUE( 2 == listener.GetChannelCount() );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBatches( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: what is sent in a pass leaves at its end, in order, more than one call takes early" )
    try
    {
        UInt16 port = NextTestPort();
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( LoopbackEndpoint( "udp", port ), LoopbackEndpoint( "udp", port ) ) );
        ASSERT_TRUE( pair.Exchange() );
        pair.server.echo = false;
        UInt32 before = pair.server.count;
        pair.server.firstBytes.clear();

        pair.channel->BeginSendBatch();
        pair.channel->BeginSendBatch();
        for ( UInt8 i=0; i<10; ++i )
            ASSERT_TRUE( pair.Send( *pair.channel, i ) );
        pair.channel->EndSendBatch();
        PumpFor( 50 );
        ASSERT_TRUE( before == pair.server.count );
        pair.channel->EndSendBatch();
        ASSERT_TRUE( PumpUntil( pair.server.count, before + 10, 3000 ) );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( i == pair.server.firstBytes[ i ] );

        // more datagrams, and more bytes, than are held
        before = pair.server.count;
        pair.server.firstBytes.clear();
        pair.channel->BeginSendBatch();
        for ( UInt8 i=0; i<100; ++i )
            ASSERT_TRUE( pair.Send( *pair.channel, i, 1000 ) );
        ASSERT_TRUE( PumpUntil( pair.server.count, before + 64, 3000 ) );
        pair.channel->EndSendBatch();
        ASSERT_TRUE( PumpUntil( pair.server.count, before + 100, 3000 ) );
        for ( UInt32 i=0; i<100; ++i )
            ASSERT_TRUE( i == pair.server.firstBytes[ i ] );
        ASSERT_TRUE( 0 == pair.channel->GetSendFailureCount() );

        // the same through the accepted channel, and nothing is left behind by one that is closed during its pass
        DRN::CDRNUdpChannel* accepted = pair.Accepted();
        REQUIRE_TRUE( GUCEF_NULL != accepted );
        before = pair.client.count;
        accepted->BeginSendBatch();
        for ( UInt8 i=0; i<5; ++i )
            ASSERT_TRUE( pair.Send( *accepted, i ) );
        PumpFor( 50 );
        ASSERT_TRUE( before == pair.client.count );
        accepted->Close();
        ASSERT_TRUE( PumpUntil( pair.client.count, before + 5, 3000 ) );

        // and what a connecting channel holds leaves before it closes
        before = pair.server.count;
        pair.channel->BeginSendBatch();
        ASSERT_TRUE( pair.Send( *pair.channel, 1 ) );
        pair.channel->Close();
        ASSERT_TRUE( PumpUntil( pair.server.count, before + 1, 3000 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: sending in passes allocates nothing once warm" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        UInt16 port = NextTestPort();
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( LoopbackEndpoint( "udp", port ), LoopbackEndpoint( "udp", port ) ) );
        ASSERT_TRUE( pair.Exchange() );
        pair.server.echo = false;
        pair.server.keep = false;
        DRN::CDRNUdpChannel* accepted = pair.Accepted();
        REQUIRE_TRUE( GUCEF_NULL != accepted );

        UInt8 packet[ 1000 ];
        memset( packet, 0, sizeof( packet ) );
        packet[ 0 ] = DRN::DRN_PROTOCOL_ID;
        DRN::CIDRNChannel* from[ 2 ] = { pair.channel, accepted };
        for ( UInt32 round=0; round<2; ++round )
        {
            if ( 1 == round )
                StartAllocationCounting();
            for ( UInt32 pass=0; pass<4; ++pass )
            {
                pair.channel->BeginSendBatch();
                accepted->BeginSendBatch();
                for ( UInt32 i=0; i<20; ++i )
                    from[ i%2 ]->SendPacket( packet, sizeof( packet ) );
                accepted->EndSendBatch();
                pair.channel->EndSendBatch();
                from[ pass%2 ]->SendPacket( packet, sizeof( packet ) );
            }
        }
        const UInt32 allocations = StopAllocationCounting();
        if ( 0 != allocations )
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "allocations: " << GetCountedAllocationStacks() );
        ASSERT_TRUE( 0 == allocations );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Whether there is an interface which refuses a datagram of 1600 bytes that is not to be fragmented */
static bool
HasSmallInterface( void )
{
    COMCORE::CUDPSocket socket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
    socket.SetDontFragment( true );
    if ( !socket.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4 ) ) )
        return false;
    COMCORE::CIPAddress address;
    address.FromString( CORE::CString( g_addressOnSmallInterface ) + ":9" );
    UInt8 data[ 1600 ];
    memset( data, 0, sizeof( data ) );
    COMCORE::CUdpDatagram datagram( address, data, (UInt16) sizeof( data ) );
    COMCORE::CUDPSocket::TSendStatus status = COMCORE::CUDPSocket::SendStatusOk;
    socket.SendPackets( &datagram, 1, status );
    return COMCORE::CUDPSocket::SendStatusDatagramTooLarge == status;
}

/*-------------------------------------------------------------------------*/

void
TestDatagramsAndBuffers( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: a datagram refused as too large is told, counted and no error of the channel" )
    GUCEF_TESTFW_SKIP_IF( !HasSmallInterface(), "no interface of 1500 bytes: run under the network of the test script" );
    try
    {
        DRN::CDRNUdpChannel* channel = GUCEF_NEW DRN::CDRNUdpChannel();
        DRN::CIDRNChannelPtr channelPtr( channel );
        CEnd client;
        client.Watch( *channel );
        REQUIRE_TRUE( channel->Connect( Endpoint( "udp", g_addressOnSmallInterface, 9 ) ) );
        channel->SetDontFragment( true );
        UInt8 data[ 2000 ];
        memset( data, 0, sizeof( data ) );
        ASSERT_TRUE( channel->SendPacket( data, 1200 ) );
        ASSERT_TRUE( 0 == channel->TakeRefusedPacketSize() );
        ASSERT_TRUE( !channel->SendPacket( data, 1600 ) );
        ASSERT_TRUE( 1600 == channel->TakeRefusedPacketSize() );
        ASSERT_TRUE( 0 == channel->TakeRefusedPacketSize() );
        ASSERT_TRUE( 1 == channel->GetSendFailureCount() );

        // in a pass the others still leave
        channel->BeginSendBatch();
        channel->SendPacket( data, 1200 );
        channel->SendPacket( data, 1700 );
        channel->SendPacket( data, 1650 );
        channel->SendPacket( data, 1200 );
        channel->EndSendBatch();
        ASSERT_TRUE( 1650 == channel->TakeRefusedPacketSize() );
        ASSERT_TRUE( 3 == channel->GetSendFailureCount() );
        ASSERT_TRUE( channel->IsConnected() && 0 == client.errorCount );

        // by default the datagram may be fragmented and is not refused
        DRN::CDRNUdpChannel large;
        REQUIRE_TRUE( large.Connect( Endpoint( "udp", g_addressOnSmallInterface, 9, "?maxPacketSize=4000" ) ) );
        ASSERT_TRUE( large.SendPacket( data, 2000 ) );
        ASSERT_TRUE( 4000 == large.GetInterfacePacketLimit() );
        ASSERT_TRUE( 0 == large.TakeRefusedPacketSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: the receive buffer of a udp listener is a setting of its endpoint" )
    try
    {
        COMCORE::CUDPSocket plain( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
        REQUIRE_TRUE( plain.Open( COMCORE::CIPAddress::GetLoopback( COMCORE::CIPAddress::FamilyIPv4 ) ) );
        plain.SetOsLevelSocketReceiveBufferSize( DRN::CDRNUdpChannelListener::DefaultReceiveBufferSize );
        const UInt32 asLarge = plain.GetOsLevelSocketReceiveBufferSize();
        plain.SetOsLevelSocketReceiveBufferSize( 100000 );
        const UInt32 smaller = plain.GetOsLevelSocketReceiveBufferSize();

        CUdpPair byDefault;
        UInt16 port = NextTestPort();
        REQUIRE_TRUE( byDefault.Setup( LoopbackEndpoint( "udp", port ), LoopbackEndpoint( "udp", port ) ) );
        ASSERT_TRUE( asLarge == byDefault.listener.GetSocket()->GetOsLevelSocketReceiveBufferSize() );

        CUdpPair asSet;
        port = NextTestPort();
        REQUIRE_TRUE( asSet.Setup( LoopbackEndpoint( "udp", port, "?receiveBuffer=100000" ), LoopbackEndpoint( "udp", port ) ) );
        ASSERT_TRUE( smaller == asSet.listener.GetSocket()->GetOsLevelSocketReceiveBufferSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static bool
TcpExchange( DRN::CDRNTcpChannelListener& listener, CEnd& server, const CORE::CString& host, UInt16 port )
{
    DRN::CIDRNChannelPtr channel( GUCEF_NEW DRN::CDRNTcpChannel() );
    CEnd client;
    client.Watch( *channel.GetPointerAlways() );
    if ( !channel->Connect( Endpoint( "tcp", host, port ) ) )
        return false;
    for ( UInt32 i=0; i<300 && !channel->IsConnected(); ++i )
        PumpFor( 10 );
    server.echo = true;
    const UInt8 data[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    bool exchanged = channel->IsConnected() && channel->SendPacket( data, sizeof( data ) ) && PumpUntil( client.count, 1, 3000 );
    channel->Close();
    PumpFor( 50 );
    return exchanged;
}

/*-------------------------------------------------------------------------*/

void
TestTcp( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: tcp without a bind address takes IPv4 and IPv6" )
    NEEDS_IPV6;
    try
    {
        DRN::CDRNTcpChannelListener listener;
        CEnd server;
        server.Watch( listener );
        UInt16 port = NextTestPort();
        REQUIRE_TRUE( listener.Listen( Endpoint( "tcp", "::1", port ) ) );
        ASSERT_TRUE( TcpExchange( listener, server, "127.0.0.1", port ) );
        REQUIRE_TRUE( 1 == server.channels.size() );
        ASSERT_TRUE( server.channels[ 0 ]->GetRemoteEndpoint().GetHost() == "127.0.0.1" );
        ASSERT_TRUE( TcpExchange( listener, server, "::1", port ) );
        REQUIRE_TRUE( 2 == server.channels.size() );
        ASSERT_TRUE( server.channels[ 1 ]->GetRemoteEndpoint().GetHost() == "::1" );
        server.channels.clear();
        listener.StopListening();
        ASSERT_TRUE( !listener.IsListening() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: tcp with a bind address takes its family only" )
    NEEDS_IPV6;
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            DRN::CDRNTcpChannelListener listener;
            CEnd server;
            server.Watch( listener );
            UInt16 port = NextTestPort();
            const CORE::CString bindAddress = 0 == i ? "::1" : "127.0.0.1";
            REQUIRE_TRUE( listener.Listen( Endpoint( "tcp", bindAddress, port, "?bindAddress=" + bindAddress ) ) );
            ASSERT_TRUE( !TcpExchange( listener, server, 0 == i ? "127.0.0.1" : "::1", port ) );
            ASSERT_TRUE( server.channels.empty() );
            ASSERT_TRUE( TcpExchange( listener, server, bindAddress, port ) );
            server.channels.clear();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: the connection limit of tcp is the limit of both families together" )
    NEEDS_IPV6;
    try
    {
        DRN::CDRNTcpChannelListener listener;
        CEnd server;
        server.Watch( listener );
        UInt16 port = NextTestPort();
        REQUIRE_TRUE( listener.Listen( Endpoint( "tcp", "::1", port, "?maxConnections=2" ) ) );
        COMCORE::CTCPClientSocket first( false );
        COMCORE::CTCPClientSocket second( false );
        COMCORE::CTCPClientSocket third( false );
        ASSERT_TRUE( first.ConnectTo( "127.0.0.1", port ) );
        ASSERT_TRUE( second.ConnectTo( "::1", port ) );
        PumpFor( 200 );
        ASSERT_TRUE( 2 == server.channels.size() );
        third.ConnectTo( "::1", port );
        PumpFor( 200 );
        ASSERT_TRUE( 2 == server.channels.size() );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: the connection limit of a later listen of a tcp listener counts" )
    try
    {
        DRN::CDRNTcpChannelListener listener;
        CEnd server;
        server.Watch( listener );
        const UInt16 port = NextTestPort();
        const UInt32 limits[] = { 1, 3, 2 };
        for ( UInt32 round=0; round<3; ++round )
        {
            REQUIRE_TRUE( listener.Listen( Endpoint( "tcp", "", port, "?ipv6=false&maxConnections=" + CORE::UInt32ToString( limits[ round ] ) ) ) );
            COMCORE::CTCPClientSocket first( false );
            COMCORE::CTCPClientSocket second( false );
            COMCORE::CTCPClientSocket third( false );
            COMCORE::CTCPClientSocket fourth( false );
            COMCORE::CTCPClientSocket* clients[] = { &first, &second, &third, &fourth };
            for ( UInt32 i=0; i<4; ++i )
            {
                clients[ i ]->ConnectTo( "127.0.0.1", port );
                PumpFor( 100 );
            }
            ASSERT_TRUE( limits[ round ] == server.channels.size() );
            server.channels.clear();
            listener.StopListening();
            PumpFor( 50 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A listener which can be handed a datagram as if one of its sockets had received it */
class CInjectingListener : public DRN::CDRNUdpChannelListener
{
    public:

    void Inject( COMCORE::CUDPSocket* socket, const COMCORE::CIPAddress& source, const void* data, UInt32 size )
    {
        CORE::CDynamicBuffer buffer;
        buffer.CopyFrom( 0, size, data );
        COMCORE::CUDPSocket::UDPPacketsRecievedEventData eventData;
        COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& packets = eventData.GetData();
        packets.packets.resize( 1 );
        packets.packets[ 0 ].dataBuffer.LinkTo( &buffer );
        packets.packets[ 0 ].sourceIPAddress = source;
        packets.packets[ 0 ].sourceAddress = source.GetIPv4Address();
        packets.packetsReceived = 1;
        OnNotify( socket, COMCORE::CUDPSocket::UDPPacketsRecievedEvent, &eventData );
    }

    void Mac( const COMCORE::CIPAddress& source, UInt8* mac ) const { MakeCookieMac( source, 1, mac ); }
};

/*-------------------------------------------------------------------------*/

/** Stops the listener, closes the channel or lets go of it when it is told of an error */
class COnError : public CORE::CObserver
{
    public:

    COnError( void ) : CORE::CObserver(), destroy( GUCEF_NULL ), stop( GUCEF_NULL ), close( GUCEF_NULL ), release( GUCEF_NULL ), count( 0 ) {}

    virtual ~COnError() { UnsubscribeAllFromObserver(); }

    void Watch( CORE::CNotifier& notifier ) { SubscribeTo( &notifier ); }

    CInjectingListener* destroy;
    DRN::CIDRNChannelListener* stop;
    DRN::CIDRNChannel* close;
    GUCEF::vector< DRN::CIDRNChannelPtr >* release;
    UInt32 count;

    protected:

    virtual void OnNotify( CORE::CNotifier*, const CORE::CEvent& eventid, CORE::CICloneable* = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CIDRNChannel::ChannelErrorEvent != eventid && DRN::CIDRNChannelListener::ListenerErrorEvent != eventid )
            return;
        ++count;
        CInjectingListener* doomed = destroy;
        destroy = GUCEF_NULL;
        GUCEF_DELETE doomed;
        // once: a socket which a later send opens again stays open
        if ( GUCEF_NULL != stop )
            stop->StopListening();
        stop = GUCEF_NULL;
        if ( GUCEF_NULL != close )
            close->Close();
        close = GUCEF_NULL;
        if ( GUCEF_NULL != release )
            release->clear();
    }
};

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** The descriptor of this process which is a socket of the family and type bound to the port, -1 for none */
static int
FindSocket( int family, int type, UInt16 port )
{
    for ( int fd=3; fd<1024; ++fd )
    {
        struct sockaddr_storage address;
        socklen_t size = sizeof( address );
        int actualType = 0;
        socklen_t typeSize = sizeof( actualType );
        if ( 0 != getsockname( fd, reinterpret_cast< struct sockaddr* >( &address ), &size ) || address.ss_family != family )
            continue;
        if ( 0 != getsockopt( fd, SOL_SOCKET, SO_TYPE, &actualType, &typeSize ) || actualType != type )
            continue;
        const UInt16 bound = AF_INET == family ? reinterpret_cast< struct sockaddr_in* >( &address )->sin_port
                                               : reinterpret_cast< struct sockaddr_in6* >( &address )->sin6_port;
        if ( ntohs( bound ) == port )
            return fd;
    }
    return -1;
}

static UInt32
CountSockets( void )
{
    UInt32 count = 0;
    for ( int fd=3; fd<1024; ++fd )
    {
        int type = 0;
        socklen_t size = sizeof( type );
        if ( 0 == getsockopt( fd, SOL_SOCKET, SO_TYPE, &type, &size ) )
            ++count;
    }
    return count;
}

/** Puts something which is not a socket where the descriptor was: every call on it fails from then on */
static bool
LoseSocket( int family, int type, UInt16 port )
{
    const int fd = FindSocket( family, type, port );
    const int nothing = open( "/dev/null", O_RDWR );
    if ( fd < 0 || nothing < 0 )
        return false;
    dup2( nothing, fd );
    close( nothing );
    return true;
}

/** Takes a port for IPv6 only, without sharing it */
static int
TakeIPv6Port( int type, UInt16 port )
{
    const int fd = socket( AF_INET6, type, 0 );
    int only = 1;
    setsockopt( fd, IPPROTO_IPV6, IPV6_V6ONLY, &only, sizeof( only ) );
    struct sockaddr_in6 address;
    memset( &address, 0, sizeof( address ) );
    address.sin6_family = AF_INET6;
    address.sin6_port = htons( port );
    if ( 0 != bind( fd, reinterpret_cast< struct sockaddr* >( &address ), sizeof( address ) ) || ( SOCK_STREAM == type && 0 != listen( fd, 4 ) ) )
    {
        close( fd );
        return -1;
    }
    return fd;
}

#endif

/*-------------------------------------------------------------------------*/

/** A datagram a listener without cookies takes for a new peer */
static const UInt8 g_newPeerPacket[ 8 ] = { DRN::DRN_PROTOCOL_ID, 0, 0, 0, 0, 0, 0, 0 };

/** A listener with a peer it cannot send to: the broadcast address, which its socket may not send to */
static DRN::CDRNUdpChannel*
AcceptUnreachablePeer( CInjectingListener& listener, CEnd& server, UInt16 port )
{
    listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
    listener.SetStatelessCookies( false );
    server.Watch( listener );
    if ( !listener.Listen( Endpoint( "udp", "", port ) ) )
        return GUCEF_NULL;
    COMCORE::CIPAddress source;
    source.FromString( "255.255.255.255:9" );
    listener.Inject( listener.GetSocket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
    return server.channels.empty() ? GUCEF_NULL : static_cast< DRN::CDRNUdpChannel* >( server.channels[ 0 ].GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

/** Destroys a listener when it is told of its first error */
template< class TListener >
class CDestroyListenerOnError : public CORE::CObserver
{
    public:

    explicit CDestroyListenerOnError( TListener* listener ) : CORE::CObserver(), m_listener( listener )
    {
        SubscribeTo( listener );
    }

    virtual ~CDestroyListenerOnError() { UnsubscribeAllFromObserver(); }

    bool IsDestroyed( void ) const { return GUCEF_NULL == m_listener; }

    protected:

    virtual void OnNotify( CORE::CNotifier*, const CORE::CEvent& eventid, CORE::CICloneable* = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CIDRNChannelListener::ListenerErrorEvent != eventid )
            return;
        TListener* doomed = m_listener;
        m_listener = GUCEF_NULL;
        GUCEF_DELETE doomed;
    }

    private:

    TListener* m_listener;
};

/*-------------------------------------------------------------------------*/

/** Listen() of a new listener which an observer destroys when a socket of it cannot listen */
template< class TListener >
static bool
ListenDestroyedByError( const DRN::CDRNEndpoint& local )
{
    TListener* listener = GUCEF_NEW TListener();
    listener->SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
    CDestroyListenerOnError< TListener > observer( listener );
    const bool isListening = listener->Listen( local );
    const bool isDestroyed = observer.IsDestroyed();
    if ( !isDestroyed )
        GUCEF_DELETE listener;
    return isDestroyed && !isListening;
}

/*-------------------------------------------------------------------------*/

void
TestClosingDuringSends( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: a listener which an observer destroys while Listen() sends what waited is not used after that" )
    try
    {
        CInjectingListener* listener = GUCEF_NEW CInjectingListener();
        CEnd server;
        const UInt16 port = NextTestPort();
        DRN::CDRNUdpChannel* peer = AcceptUnreachablePeer( *listener, server, port );
        REQUIRE_TRUE( GUCEF_NULL != peer );
        COnError onError;
        onError.destroy = listener;
        onError.Watch( *listener );
        peer->BeginSendBatch();
        for ( UInt32 i=0; i<3; ++i )
            peer->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) );
        ASSERT_TRUE( !listener->Listen( Endpoint( "udp", "", port ) ) );
        ASSERT_TRUE( onError.count > 0 );
        ASSERT_TRUE( GUCEF_NULL == onError.destroy );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a flush does not open a listener again that an observer of its error stopped" )
    try
    {
        CInjectingListener listener;
        CEnd server;
        const UInt16 port = NextTestPort();
        DRN::CDRNUdpChannel* peer = AcceptUnreachablePeer( listener, server, port );
        REQUIRE_TRUE( GUCEF_NULL != peer );
        COnError onError;
        onError.stop = &listener;
        onError.Watch( listener );
        peer->BeginSendBatch();
        for ( UInt32 i=0; i<3; ++i )
            peer->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) );
        peer->EndSendBatch();
        ASSERT_TRUE( onError.count > 0 );
        ASSERT_TRUE( !listener.IsListening() );
        ASSERT_TRUE( !peer->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) ) );
        ASSERT_TRUE( !listener.IsListening() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "Channels: a flush does not open a channel again that an observer of its error closed" )
    try
    {
        const UInt32 socketsBefore = CountSockets();
        DRN::CDRNUdpChannel* channel = GUCEF_NEW DRN::CDRNUdpChannel();
        DRN::CIDRNChannelPtr channelPtr( channel );
        REQUIRE_TRUE( channel->Connect( DRN::CDRNEndpoint( "udp://255.255.255.255:9" ) ) );
        COnError onError;
        onError.close = channel;
        onError.Watch( *channel );
        channel->BeginSendBatch();
        for ( UInt32 i=0; i<3; ++i )
            channel->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) );
        channel->EndSendBatch();
        ASSERT_TRUE( onError.count > 0 );
        ASSERT_TRUE( !channel->IsConnected() );
        ASSERT_TRUE( socketsBefore == CountSockets() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Channels: a channel which an observer lets go of while it sends is not used after that" )
    try
    {
        for ( UInt32 closes=0; closes<2; ++closes )
        {
            CInjectingListener listener;
            CEnd server;
            DRN::CDRNUdpChannel* peer = AcceptUnreachablePeer( listener, server, NextTestPort() );
            REQUIRE_TRUE( GUCEF_NULL != peer );
            COnError onError;
            onError.release = &server.channels;
            onError.Watch( listener );
            peer->BeginSendBatch();
            peer->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) );
            if ( 0 == closes )
                peer->EndSendBatch();
            else
                peer->Close();
            ASSERT_TRUE( onError.count > 0 );
            ASSERT_TRUE( 0 == listener.GetChannelCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: Close() and Connect() of a connecting channel end its passes, and drop what was for another address" )
    try
    {
        const UInt16 portA = NextTestPort();
        CUdpPair a;
        REQUIRE_TRUE( a.Setup( LoopbackEndpoint( "udp", portA ), LoopbackEndpoint( "udp", portA ) ) );
        const UInt16 portB = NextTestPort();
        CUdpPair b;
        REQUIRE_TRUE( b.Setup( LoopbackEndpoint( "udp", portB ), LoopbackEndpoint( "udp", portB ) ) );

        a.channel->BeginSendBatch();
        a.channel->Close();
        REQUIRE_TRUE( a.channel->Connect( LoopbackEndpoint( "udp", portA ) ) );
        ASSERT_TRUE( a.Send( *a.channel, 1 ) );
        ASSERT_TRUE( PumpUntil( a.server.count, 1, 3000 ) );

        const UInt32 before = a.server.count;
        a.channel->BeginSendBatch();
        ASSERT_TRUE( a.Send( *a.channel, 2 ) );
        REQUIRE_TRUE( a.channel->Connect( LoopbackEndpoint( "udp", portB ) ) );
        a.channel->EndSendBatch();
        ASSERT_TRUE( a.Send( *a.channel, 3 ) );
        ASSERT_TRUE( PumpUntil( b.server.count, 1, 3000 ) );
        PumpFor( 100 );
        ASSERT_TRUE( before == a.server.count );
        ASSERT_TRUE( 1 == b.server.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a listener which an observer destroys when a socket cannot listen is not used after that" )
    try
    {
        // an address which is none of this machine's, as bind address and as host
        const UInt16 port = NextTestPort();
        ASSERT_TRUE( ListenDestroyedByError< DRN::CDRNUdpChannelListener >( Endpoint( "udp", "", port, "?bindAddress=192.0.2.1" ) ) );
        ASSERT_TRUE( ListenDestroyedByError< DRN::CDRNUdpChannelListener >( Endpoint( "udp", "192.0.2.1", port ) ) );
        ASSERT_TRUE( ListenDestroyedByError< DRN::CDRNTcpChannelListener >( Endpoint( "tcp", "", port, "?bindAddress=192.0.2.1" ) ) );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        // the second socket, that of IPv6, finds the port taken
        if ( COMCORE::CSocket::IsIPv6Available() )
        {
            for ( int type=0; type<2; ++type )
            {
                const UInt16 takenPort = NextTestPort();
                const int blocker = socket( AF_INET6, 0 == type ? SOCK_DGRAM : SOCK_STREAM, 0 );
                REQUIRE_TRUE( blocker >= 0 );
                int v6Only = 1;
                setsockopt( blocker, IPPROTO_IPV6, IPV6_V6ONLY, &v6Only, sizeof( v6Only ) );
                struct sockaddr_in6 address;
                memset( &address, 0, sizeof( address ) );
                address.sin6_family = AF_INET6;
                address.sin6_port = htons( takenPort );
                REQUIRE_TRUE( 0 == bind( blocker, reinterpret_cast< struct sockaddr* >( &address ), sizeof( address ) ) );
                if ( 1 == type )
                    REQUIRE_TRUE( 0 == listen( blocker, 1 ) );
                ASSERT_TRUE( 0 == type ? ListenDestroyedByError< DRN::CDRNUdpChannelListener >( Endpoint( "udp", "", takenPort ) )
                                       : ListenDestroyedByError< DRN::CDRNTcpChannelListener >( Endpoint( "tcp", "", takenPort ) ) );
                close( blocker );
            }
        }
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Destroys a batch from within the error event of a socket, as an observer of a channel or listener can */
class CDestroyBatchOnError : public CORE::CObserver
{
    public:

    CDestroyBatchOnError( COMCORE::CUDPSocket& socket, DRN::CDRNUdpSendBatch*& batch )
        : CORE::CObserver()
        , count( 0 )
        , m_batch( batch )
    {
        SubscribeTo( &socket, COMCORE::CUDPSocket::UDPSocketErrorEvent );
    }

    virtual ~CDestroyBatchOnError() { UnsubscribeAllFromObserver(); }

    UInt32 count;

    protected:

    virtual void OnNotify( CORE::CNotifier*, const CORE::CEvent& eventid, CORE::CICloneable* = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        // subscribing is told as well
        if ( COMCORE::CUDPSocket::UDPSocketErrorEvent != eventid )
            return;
        ++count;
        GUCEF_DELETE m_batch;
        m_batch = GUCEF_NULL;
    }

    private:

    DRN::CDRNUdpSendBatch*& m_batch;
};

/*-------------------------------------------------------------------------*/

void
TestSendBatch( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: sending does not open a socket, also not one which is closed within a pass" )
    try
    {
        COMCORE::CUDPSocket socket( false );
        const COMCORE::CIPv4Address destination( "127.0.0.1", 9 );
        DRN::CDRNUdpSendBatch batch;
        REQUIRE_TRUE( batch.Prepare() );
        ASSERT_TRUE( DRN::CDRNUdpSendBatch::SendResultDropped == batch.Send( socket, destination, g_newPeerPacket, sizeof( g_newPeerPacket ) ) );
        ASSERT_TRUE( !socket.IsActive() );

        REQUIRE_TRUE( socket.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4 ) ) );
        REQUIRE_TRUE( batch.Begin( &socket, GUCEF_NULL ) );
        ASSERT_TRUE( DRN::CDRNUdpSendBatch::SendResultSent == batch.Send( socket, destination, g_newPeerPacket, sizeof( g_newPeerPacket ) ) );
        socket.Close();
        ASSERT_TRUE( batch.End() );
        ASSERT_TRUE( !socket.IsActive() );
        ASSERT_TRUE( 2 == batch.GetFailedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a batch destroyed by an observer of a socket error is not used after that" )
    NEEDS_IPV6;
    try
    {
        // a socket without broadcast permission refuses the one, a host without a route the other
        COMCORE::CIPv4Address refused4( "127.0.0.1", 9 );
        refused4.SetAddress( 0xFFFFFFFF );
        const COMCORE::CIPv4Address good4( "127.0.0.1", 9 );
        COMCORE::CIPAddress refused6;
        refused6.FromString( "[2001:db8::1]:9" );
        const UInt32 size = (UInt32) sizeof( g_newPeerPacket );

        // at once, at the end of a pass for either family, at a flush, in a full pass and in a nested pass
        for ( UInt32 path=0; path<6; ++path )
        {
            COMCORE::CUDPSocket socket4( false );
            COMCORE::CUDPSocket socket6( false );
            REQUIRE_TRUE( socket4.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4 ) ) );
            REQUIRE_TRUE( socket6.Open( COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv6 ) ) );
            DRN::CDRNUdpSendBatch* batch = GUCEF_NEW DRN::CDRNUdpSendBatch();
            REQUIRE_TRUE( batch->Prepare() );
            CDestroyBatchOnError destroy( 2 == path ? socket6 : socket4, batch );
            if ( 0 == path )
            {
                ASSERT_TRUE( DRN::CDRNUdpSendBatch::SendResultFailed == batch->Send( socket4, refused4, g_newPeerPacket, size ) );
            }
            else
            {
                REQUIRE_TRUE( batch->Begin( &socket4, &socket6 ) );
                if ( 2 == path )
                {
                    batch->Send( socket4, good4, g_newPeerPacket, size );
                    batch->Send( socket6, refused6, g_newPeerPacket, size );
                    batch->Send( socket6, refused6, g_newPeerPacket, size );
                }
                else
                {
                    const UInt32 count = 4 == path ? DRN::CDRNUdpSendBatch::MaxDatagrams : 3;
                    for ( UInt32 i=0; i<count; ++i )
                        batch->Send( socket4, refused4, g_newPeerPacket, size );
                    batch->Send( socket6, refused6, g_newPeerPacket, size );
                }
                if ( 1 == path || 2 == path )
                {
                    ASSERT_TRUE( !batch->End() );
                }
                else
                if ( 3 == path )
                {
                    ASSERT_TRUE( !batch->Flush() );
                }
                else
                if ( 4 == path )
                {
                    ASSERT_TRUE( DRN::CDRNUdpSendBatch::SendResultFailed == batch->Send( socket4, good4, g_newPeerPacket, size ) );
                }
                else
                {
                    ASSERT_TRUE( !batch->Begin( &socket4, &socket6 ) );
                }
            }
            ASSERT_TRUE( 1 == destroy.count );
            ASSERT_TRUE( GUCEF_NULL == batch );
            GUCEF_DELETE batch;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: peers of both families in turn leave in one call for each family" )
    NEEDS_IPV6;
    try
    {
        CInjectingListener listener;
        CEnd server;
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        listener.SetStatelessCookies( false );
        server.Watch( listener );
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "", NextTestPort() ) ) );
        COMCORE::CIPAddress source;
        source.FromString( "127.0.0.1:9" );
        listener.Inject( listener.GetSocket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        source.FromString( "[::1]:9" );
        listener.Inject( listener.GetIPv6Socket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        REQUIRE_TRUE( 2 == server.channels.size() );
        DRN::CDRNUdpChannel* peer4 = static_cast< DRN::CDRNUdpChannel* >( server.channels[ 0 ].GetPointerAlways() );
        DRN::CDRNUdpChannel* peer6 = static_cast< DRN::CDRNUdpChannel* >( server.channels[ 1 ].GetPointerAlways() );

        const UInt32 callsBefore = listener.GetSendCallCount();
        peer4->BeginSendBatch();
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( peer4->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) ) );
            ASSERT_TRUE( peer6->SendPacket( g_newPeerPacket, sizeof( g_newPeerPacket ) ) );
        }
        peer4->EndSendBatch();
        ASSERT_TRUE( 2 == listener.GetSendCallCount() - callsBefore );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a size refused in a pass is told to the peer it was for" )
    GUCEF_TESTFW_SKIP_IF( !HasSmallInterface(), "no interface of 1500 bytes: run under the network of the test script" );
    try
    {
        CInjectingListener listener;
        CEnd server;
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        listener.SetStatelessCookies( false );
        server.Watch( listener );
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "", NextTestPort() ) ) );
        COMCORE::CIPAddress source;
        source.FromString( "127.0.0.1:9" );
        listener.Inject( listener.GetSocket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        source.FromString( CORE::CString( g_addressOnSmallInterface ) + ":9" );
        listener.Inject( listener.GetSocket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        REQUIRE_TRUE( 2 == server.channels.size() );
        DRN::CDRNUdpChannel* loopback = static_cast< DRN::CDRNUdpChannel* >( server.channels[ 0 ].GetPointerAlways() );
        DRN::CDRNUdpChannel* small = static_cast< DRN::CDRNUdpChannel* >( server.channels[ 1 ].GetPointerAlways() );
        small->SetDontFragment( true );

        UInt8 data[ 1800 ];
        memset( data, 0, sizeof( data ) );
        loopback->BeginSendBatch();
        loopback->SendPacket( data, 100 );
        small->SendPacket( data, 1800 );
        loopback->SendPacket( data, 100 );
        loopback->EndSendBatch();
        ASSERT_TRUE( 1800 == small->TakeRefusedPacketSize() );
        ASSERT_TRUE( 0 == loopback->TakeRefusedPacketSize() );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: the cookie of an address of one scope is not that of another" )
    try
    {
        CInjectingListener listener;
        COMCORE::CIPAddress source;
        UInt8 first[ 32 ];
        UInt8 second[ 32 ];
        memset( first, 0, sizeof( first ) );
        memset( second, 0, sizeof( second ) );
        source.FromString( "[fe80::1%1]:9" );
        listener.Mac( source, first );
        listener.Mac( source, second );
        ASSERT_TRUE( 0 == memcmp( first, second, sizeof( first ) ) );
        source.FromString( "[fe80::1%2]:9" );
        ASSERT_TRUE( 2 == source.GetScopeId() );
        listener.Mac( source, second );
        ASSERT_TRUE( 0 != memcmp( first, second, sizeof( first ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The factory of udp listeners of the library is replaced by one which shows the listener it made */
class CInjectingListenerFactory : public CORE::CTFactory< DRN::CIDRNChannelListener, CInjectingListener, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< DRN::CIDRNChannelListener, CInjectingListener, MT::CMutex > TBase;

    CInjectingListenerFactory( void ) : TBase(), last( GUCEF_NULL ) {}

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        TProductPtr product = TBase::Create();
        last = static_cast< CInjectingListener* >( product.GetPointerAlways() );
        return product;
    }

    CInjectingListener* last;
};

/*-------------------------------------------------------------------------*/

/** A node that listens on a udp listener which can be handed datagrams from any address */
class CNodeUnderFlood
{
    public:

    CNodeUnderFlood( UInt32 maxPerMinute, UInt32 maxPending )
        : node()
        , listener( GUCEF_NULL )
    {
        DRN::CDRNNodeSettings settings;
        settings.m_nodeId = "flooded";
        settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = maxPerMinute;
        settings.m_securityPolicy.m_limits.m_maxPendingHandshakes = maxPending;
        settings.m_securityPolicy.m_requireEncryption = false;
        node.SetSettings( settings );

        DRN::CDRNChannelListenerFactory& factory = DRN::CDRNGlobal::Instance()->GetChannelListenerFactory();
        factory.RegisterConcreteFactory( DRN::CDRNEndpoint::ChannelTypeUdp, &m_factory );
        if ( node.Listen( Endpoint( "udp", "", NextTestPort() ) ) )
        {
            listener = m_factory.last;
            listener->SetStatelessCookies( false );
        }
        factory.RegisterConcreteFactory( DRN::CDRNEndpoint::ChannelTypeUdp, &m_original );
    }

    ~CNodeUnderFlood()
    {
        node.Stop();
    }

    void Connect( const CORE::CString& source )
    {
        COMCORE::CIPAddress address;
        address.FromString( source );
        listener->Inject( address.IsIPv4() ? listener->GetSocket() : listener->GetIPv6Socket(), address, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
    }

    DRN::CDRNNode node;
    CInjectingListener* listener;

    private:

    CInjectingListenerFactory m_factory;
    static CORE::CTFactory< DRN::CIDRNChannelListener, DRN::CDRNUdpChannelListener, MT::CMutex > m_original;
};

CORE::CTFactory< DRN::CIDRNChannelListener, DRN::CDRNUdpChannelListener, MT::CMutex > CNodeUnderFlood::m_original;

/*-------------------------------------------------------------------------*/

static CORE::CString
Address( const char* before, UInt32 number, const char* after )
{GUCEF_TRACE;

    return CORE::CString( before ) + CORE::UInt32ToString( number ) + after;
}

/*-------------------------------------------------------------------------*/

void
TestNodeLimits( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: the handshake rate of a node counts a /64 as one address, and limits a /48" )
    NEEDS_IPV6;
    try
    {
        CNodeUnderFlood flooded( 2, 0 );
        REQUIRE_TRUE( GUCEF_NULL != flooded.listener );
        for ( UInt32 i=1; i<=3; ++i )
            flooded.Connect( Address( "[2001:db8:1:2::", i, "]:9" ) );
        ASSERT_TRUE( 1 == flooded.node.GetRefusedAcceptCount() );

        for ( UInt32 i=1; i<=20; ++i )
            flooded.Connect( Address( "[2001:db8:5:", i, "::1]:9" ) );
        ASSERT_TRUE( 5 == flooded.node.GetRefusedAcceptCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: an address of 6to4 has the handshakes of the IPv4 address it carries" )
    NEEDS_IPV6;
    try
    {
        CNodeUnderFlood flooded( 2, 0 );
        REQUIRE_TRUE( GUCEF_NULL != flooded.listener );
        flooded.Connect( "127.0.0.1:9" );
        flooded.Connect( "127.0.0.1:10" );
        ASSERT_TRUE( 0 == flooded.node.GetRefusedAcceptCount() );
        flooded.Connect( "[2002:7f00:1::5]:9" );
        ASSERT_TRUE( 1 == flooded.node.GetRefusedAcceptCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a node refuses the peers of a banned prefix of 32 to 64 bits" )
    NEEDS_IPV6;
    try
    {
        const char* const prefixes[] = { "2001:db8:5:77::/64", "2001:db8:5:76::/63", "2001:db8:5::/56", "2001:db8:5::/48", "2001:db8::/32", "2002:a00:1::/48" };
        const char* const inside[] = { "[2001:db8:5:77::1]:9", "[2001:db8:5:77::1]:9", "[2001:db8:5:77::1]:9", "[2001:db8:5:77::1]:9", "[2001:db8:5:77::1]:9", "[2002:a00:1::5]:9" };
        for ( UInt32 i=0; i<6; ++i )
        {
            DRN::CDRNBanList bans;
            REQUIRE_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, prefixes[ i ] ) );
            CNodeUnderFlood flooded( 0, 0 );
            REQUIRE_TRUE( GUCEF_NULL != flooded.listener );
            flooded.node.SetBanList( &bans );
            flooded.Connect( inside[ i ] );
            if ( 1 != flooded.node.GetRefusedAcceptCount() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "not refused: " << prefixes[ i ] );
            ASSERT_TRUE( 1 == flooded.node.GetRefusedAcceptCount() );
            flooded.Connect( "127.0.0.1:9" );
            ASSERT_TRUE( 1 == flooded.node.GetRefusedAcceptCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: pending handshakes of IPv6 leave those of IPv4 their room" )
    NEEDS_IPV6;
    try
    {
        CNodeUnderFlood flooded( 0, 3 );
        REQUIRE_TRUE( GUCEF_NULL != flooded.listener );
        for ( UInt32 i=1; i<=4; ++i )
            flooded.Connect( Address( "[2001:db8:", i, "::1]:9" ) );
        ASSERT_TRUE( 1 == flooded.node.GetRefusedAcceptCount() );
        for ( UInt32 i=1; i<=4; ++i )
            flooded.Connect( Address( "127.0.0.", i, ":9" ) );
        ASSERT_TRUE( 2 == flooded.node.GetRefusedAcceptCount() );
        ASSERT_TRUE( 6 == flooded.node.GetPendingHandshakeCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a node whose table of IPv6 rates is full of banned addresses still takes new ones" )
    NEEDS_IPV6;
    try
    {
        CNodeUnderFlood flooded( 1000000, 0 );
        REQUIRE_TRUE( GUCEF_NULL != flooded.listener );
        // every /64 of one /48: as many as the table holds
        for ( UInt32 i=0; i<65536; ++i )
            flooded.Connect( "[2001:db8:9:" + CORE::Base16Encode( &i, 2 ) + "::1]:9" );
        ASSERT_TRUE( 0 == flooded.node.GetRefusedAcceptCount() );
        DRN::CDRNBanList bans;
        REQUIRE_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:9::/48" ) );
        flooded.node.SetBanList( &bans );
        flooded.Connect( "[2001:db8:a::1]:9" );
        ASSERT_TRUE( 0 == flooded.node.GetRefusedAcceptCount() );
        flooded.node.SetBanList( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestKeysAndText( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: each ban in one /64 keeps its own expiry" )
    try
    {
        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::5" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::6", 1 ) );
        ASSERT_TRUE( bans.IsAddressBanned( "2001:db8:1:2::5" ) && bans.IsAddressBanned( "2001:db8:1:2::6" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::7", DRN::CDRNBanList::GetUnixTimeNow() + 1000 ) );
        ASSERT_TRUE( 2 == bans.GetCount() );

        // the entry given goes, the others stay
        ASSERT_TRUE( bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2:0::5" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "2001:db8:1:2::5" ) );
        ASSERT_TRUE( !bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::8" ) );
        ASSERT_TRUE( bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:1:2::/64" ) );
        ASSERT_TRUE( 0 == bans.GetCount() );
        ASSERT_TRUE( !bans.IsAddressBanned( "2001:db8:1:2::5" ) );

        CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( path, "gucefDRN_TestApp_bans_" + CORE::UInt32ToString( NextTestPort() ) + ".txt" );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( path, "address\t0\t2001:db8:9::1\t\naddress\t1\t2001:db8:9::2\t\n" ) );
        DRN::CDRNBanList loaded;
        ASSERT_TRUE( loaded.LoadFromFile( path ) );
        ASSERT_TRUE( loaded.IsAddressBanned( "2001:db8:9::2" ) );
        CORE::DeleteFile( path );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a link local ban holds for every scope, and is kept without one" )
    try
    {
        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "fe80::1" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "fe80::1%1" ) && !bans.IsAddressBanned( "fe80::2%1" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "fe80::3%5" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "fe80::3%1" ) && bans.IsAddressBanned( "fe80::3" ) );
        DRN::TDRNBanEntryVector entries;
        bans.GetEntries( entries );
        for ( UInt32 i=0; i<entries.size(); ++i )
            ASSERT_TRUE( entries[ i ].m_value.HasChar( '%', true ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a ban of a prefix of 32 to 64 bits holds for it, others are refused" )
    try
    {
        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8:5:ffff::/48" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "2001:db8:5:77::1" ) && !bans.IsAddressBanned( "2001:db8:6::1" ) );
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db9::/32" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "2001:db9:abcd::1" ) );
        ASSERT_TRUE( !bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8::/31" ) );
        ASSERT_TRUE( !bans.Ban( DRN::DRN_BAN_ADDRESS, "2001:db8::1/128" ) );
        ASSERT_TRUE( !bans.Ban( DRN::DRN_BAN_ADDRESS, "10.0.0.0/8" ) );
        ASSERT_TRUE( 2 == bans.GetCount() );
        ASSERT_TRUE( bans.Unban( DRN::DRN_BAN_ADDRESS, "2001:db8:5::/48" ) );
        ASSERT_TRUE( !bans.IsAddressBanned( "2001:db8:5:77::1" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: an address which carries an IPv4 address counts as that address" )
    try
    {
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "2002:a01:203:7::1" ) );
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "2001:0:4136:e378:8000:63bf:f5fe:fdfc" ) );
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "64:ff9b::a01:203" ) );
        ASSERT_TRUE( "10.1.2.3" == DRN::CDRNEndpoint::GetAddressKey( "::10.1.2.3" ) );
        ASSERT_TRUE( "2001:db8::/64" == DRN::CDRNEndpoint::GetAddressKey( "2001:db8::a01:203" ) );
        ASSERT_TRUE( "::/64" == DRN::CDRNEndpoint::GetAddressKey( "::1" ) );
        DRN::CDRNBanList bans;
        ASSERT_TRUE( bans.Ban( DRN::DRN_BAN_ADDRESS, "10.1.2.3" ) );
        ASSERT_TRUE( bans.IsAddressBanned( "2002:a01:203::5" ) && bans.IsAddressBanned( "64:ff9b::a01:203" ) );
        ASSERT_TRUE( !bans.IsAddressBanned( "64:ff9b::a01:204" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a port which is not a number of 0 to 65535 makes no endpoint" )
    try
    {
        const char* const malformed[] = { "udp://1.2.3.4:65537", "udp://1.2.3.4:-1", "udp://1.2.3.4:8x", "tcp://host:", "tcp://host:100000", "udp://:65536" };
        for ( UInt32 i=0; i<sizeof(malformed)/sizeof(malformed[0]); ++i )
        {
            DRN::CDRNEndpoint endpoint;
            ASSERT_TRUE( !endpoint.FromString( malformed[ i ] ) );
            ASSERT_TRUE( 0 == endpoint.GetPort() );
        }
        ASSERT_TRUE( 65535 == DRN::CDRNEndpoint( "udp://1.2.3.4:65535" ).GetPort() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: endpoints of the same address are equal however the address is written" )
    try
    {
        const DRN::CDRNEndpoint a( "udp://[::1]:5" );
        const DRN::CDRNEndpoint b( "udp://[0:0::1]:5" );
        ASSERT_TRUE( a == b && !( a != b ) && !( a < b ) && !( b < a ) );
        ASSERT_TRUE( DRN::CDRNEndpoint( "udp://[::ffff:1.2.3.4]:5?x=1" ) == DRN::CDRNEndpoint( "udp://1.2.3.4:5?x=1" ) );
        ASSERT_TRUE( DRN::CDRNEndpoint( "udp://[::1]:5" ) != DRN::CDRNEndpoint( "udp://[::1]:6" ) );
        ASSERT_TRUE( "udp://[0:0::1]:5" == b.ToString() );
        GUCEF::map< DRN::CDRNEndpoint, UInt32 > byEndpoint;
        byEndpoint[ a ] = 1;
        byEndpoint[ b ] = 2;
        ASSERT_TRUE( 1 == byEndpoint.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestListenerSockets( void )
{
    GUCEF_TESTFW_TESTCASE( "Channels: a udp listener with a host binds what the host says, in its family only" )
    try
    {
        DRN::CDRNUdpChannelListener listener;
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        const UInt16 port = NextTestPort();
        const char* const hosts[] = { "127.0.0.1", "0.0.0.0", "localhost", "LocalHost", "host.invalid" };
        // localhost is this machine only, no other name is looked up
        const char* const bound[] = { "127.0.0.1", "0.0.0.0", "127.0.0.1", "127.0.0.1", "0.0.0.0" };
        for ( UInt32 i=0; i<5; ++i )
        {
            REQUIRE_TRUE( listener.Listen( Endpoint( "udp", hosts[ i ], port ) ) );
            ASSERT_TRUE( GUCEF_NULL == listener.GetIPv6Socket() );
            ASSERT_TRUE( bound[ i ] == listener.GetSocket()->GetLocalAddress().AddressAsString() );
        }
        if ( COMCORE::CSocket::IsIPv6Available() )
        {
            const char* const hosts6[] = { "::1", "::" };
            for ( UInt32 i=0; i<2; ++i )
            {
                REQUIRE_TRUE( listener.Listen( Endpoint( "udp", hosts6[ i ], port ) ) );
                REQUIRE_TRUE( GUCEF_NULL != listener.GetIPv6Socket() );
                ASSERT_TRUE( listener.GetSocket() == listener.GetIPv6Socket() );
                COMCORE::CIPAddress wanted;
                REQUIRE_TRUE( wanted.FromString( CORE::CString( "[" ) + hosts6[ i ] + "]:1" ) );
                ASSERT_TRUE( wanted.AddressAsString() == listener.GetIPv6Socket()->GetLocalAddress().AddressAsString() );
            }
        }
        // what is meant as an address and is none is refused, not replaced by every interface
        const char* const noAddresses[] = { "10.0.0.999", "127.1", "1.2.3.4.5", "127.0.0.1." };
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( !listener.Listen( Endpoint( "udp", noAddresses[ i ], port ) ) );
            ASSERT_TRUE( !listener.IsListening() );
        }
        // what is not an address of this machine is not replaced by something else
        ASSERT_TRUE( !listener.Listen( Endpoint( "udp", "10.255.255.1", port ) ) );
        ASSERT_TRUE( !listener.IsListening() );
        // a bind address goes first
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "host.invalid", port, "?bindAddress=127.0.0.1" ) ) );
        ASSERT_TRUE( "127.0.0.1" == listener.GetSocket()->GetLocalAddress().AddressAsString() );
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "", port ) ) );
        ASSERT_TRUE( !COMCORE::CSocket::IsIPv6Available() || GUCEF_NULL != listener.GetIPv6Socket() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a udp listener on 127.0.0.1 does not answer on another address of the machine" )
    try
    {
        COMCORE::CUDPSocket probe( false );
        COMCORE::CIPAddress other;
        REQUIRE_TRUE( other.FromString( "10.9.0.1:0" ) );
        GUCEF_TESTFW_SKIP_IF( !probe.Open( other ), "the machine does not have the address of the test network" );
        probe.Close();

        const UInt16 port = NextTestPort();
        {
            CUdpPair pair;
            REQUIRE_TRUE( pair.Setup( Endpoint( "udp", "127.0.0.1", port ), Endpoint( "udp", "10.9.0.1", port ) ) );
            ASSERT_TRUE( pair.Send( *pair.channel, 1 ) );
            PumpFor( 200 );
            ASSERT_TRUE( pair.server.channels.empty() );
        }
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( Endpoint( "udp", "", port ), Endpoint( "udp", "10.9.0.1", port ) ) );
        ASSERT_TRUE( pair.Exchange() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: datagrams of a channel or listener may be fragmented until it is asked otherwise" )
    try
    {
        const UInt16 port = NextTestPort();
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( LoopbackEndpoint( "udp", port ), LoopbackEndpoint( "udp", port ) ) );
        ASSERT_TRUE( !pair.listener.GetSocket()->GetDontFragment() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a mapped source on the IPv6 socket is dropped" )
    NEEDS_IPV6;
    try
    {
        CInjectingListener listener;
        CEnd server;
        listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
        listener.SetStatelessCookies( false );
        server.Watch( listener );
        REQUIRE_TRUE( listener.Listen( Endpoint( "udp", "", NextTestPort(), "" ) ) );
        REQUIRE_TRUE( GUCEF_NULL != listener.GetIPv6Socket() );
        COMCORE::CIPAddress source;
        source.FromString( "[::ffff:127.0.0.1]:9" );
        listener.Inject( listener.GetIPv6Socket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        ASSERT_TRUE( 0 == listener.GetChannelCount() );
        source.FromString( "[::1]:9" );
        listener.Inject( listener.GetIPv6Socket(), source, g_newPeerPacket, (UInt32) sizeof( g_newPeerPacket ) );
        ASSERT_TRUE( 1 == listener.GetChannelCount() );
        server.channels.clear();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "Channels: the send buffer of udp holds a full batch" )
    try
    {
        const UInt16 port = NextTestPort();
        CUdpPair pair;
        REQUIRE_TRUE( pair.Setup( LoopbackEndpoint( "udp", port ), LoopbackEndpoint( "udp", port ) ) );
        const int fd = FindSocket( AF_INET, SOCK_DGRAM, port );
        int size = 0;
        socklen_t sizeSize = sizeof( size );
        REQUIRE_TRUE( fd >= 0 && 0 == getsockopt( fd, SOL_SOCKET, SO_SNDBUF, &size, &sizeSize ) );
        ASSERT_TRUE( size >= 256 * 1024 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: the receive buffer of a udp channel that connects is that of a listener, and a setting of its endpoint" )
    try
    {
        for ( UInt32 isSet=0; isSet<2; ++isSet )
        {
            const UInt16 port = NextTestPort();
            CUdpPair pair;
            const CORE::CString params( 0 != isSet ? "?receiveBuffer=100000" : "" );
            REQUIRE_TRUE( pair.Setup( LoopbackEndpoint( "udp", port, params ), LoopbackEndpoint( "udp", port, params ) ) );
            REQUIRE_TRUE( pair.Exchange() && GUCEF_NULL != pair.Accepted() );
            const int fd = FindSocket( AF_INET, SOCK_DGRAM, pair.Accepted()->GetRemoteEndpoint().GetPort() );
            int size = 0;
            socklen_t sizeSize = sizeof( size );
            REQUIRE_TRUE( fd >= 0 && 0 == getsockopt( fd, SOL_SOCKET, SO_RCVBUF, &size, &sizeSize ) );
            int listenerSize = 0;
            sizeSize = sizeof( listenerSize );
            const int listenerFd = FindSocket( AF_INET, SOCK_DGRAM, port );
            REQUIRE_TRUE( listenerFd >= 0 && listenerFd != fd && 0 == getsockopt( listenerFd, SOL_SOCKET, SO_RCVBUF, &listenerSize, &sizeSize ) );
            ASSERT_TRUE( size == listenerSize );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a udp listener which loses one of its sockets tells it and opens it again" )
    NEEDS_IPV6;
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            const int family = 0 == i ? AF_INET : AF_INET6;
            const char* host = 0 == i ? "127.0.0.1" : "::1";
            const char* otherHost = 0 == i ? "::1" : "127.0.0.1";
            const UInt16 port = NextTestPort();
            CUdpPair pair;
            REQUIRE_TRUE( pair.Setup( Endpoint( "udp", "", port, "" ), Endpoint( "udp", otherHost, port ) ) );
            ASSERT_TRUE( pair.Exchange() );
            COnError onError;
            onError.Watch( pair.listener );
            REQUIRE_TRUE( LoseSocket( family, SOCK_DGRAM, port ) );
            PumpFor( 50 );
            ASSERT_TRUE( onError.count > 0 );
            ASSERT_TRUE( pair.listener.IsListening() );
            ASSERT_TRUE( pair.Exchange() );    // the other family works meanwhile
            PumpFor( 2500 );

            CEnd client;
            DRN::CIDRNChannelPtr channel( GUCEF_NEW DRN::CDRNUdpChannel() );
            client.Watch( *channel.GetPointerAlways() );
            REQUIRE_TRUE( channel->Connect( Endpoint( "udp", host, port ) ) );
            ASSERT_TRUE( pair.Send( *channel.GetPointerAlways(), 2 ) );
            ASSERT_TRUE( PumpUntil( client.count, 1, 3000 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a tcp listener which loses one of its sockets tells it and opens it again" )
    NEEDS_IPV6;
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            const int family = 0 == i ? AF_INET : AF_INET6;
            const char* host = 0 == i ? "127.0.0.1" : "::1";
            const char* otherHost = 0 == i ? "::1" : "127.0.0.1";
            const UInt16 port = NextTestPort();
            DRN::CDRNTcpChannelListener listener;
            listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CEnd server;
            server.Watch( listener );
            REQUIRE_TRUE( listener.Listen( Endpoint( "tcp", "", port, "" ) ) );
            ASSERT_TRUE( TcpExchange( listener, server, otherHost, port ) );
            COnError onError;
            onError.Watch( listener );
            REQUIRE_TRUE( LoseSocket( family, SOCK_STREAM, port ) );
            PumpFor( 50 );
            ASSERT_TRUE( onError.count > 0 );
            ASSERT_TRUE( listener.IsListening() );
            PumpFor( 2500 );
            CEnd again;
            again.Watch( listener );
            ASSERT_TRUE( TcpExchange( listener, again, host, port ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Channels: a port which is taken for IPv6 only leaves a listener working for IPv4" )
    NEEDS_IPV6;
    try
    {
        UInt16 port = NextTestPort();
        int taken = TakeIPv6Port( SOCK_DGRAM, port );
        REQUIRE_TRUE( taken >= 0 );
        {
            CUdpPair pair;
            ASSERT_TRUE( pair.Setup( Endpoint( "udp", "", port, "" ), Endpoint( "udp", "127.0.0.1", port ) ) );
            ASSERT_TRUE( pair.listener.IsListening() && GUCEF_NULL == pair.listener.GetIPv6Socket() );
            ASSERT_TRUE( pair.Exchange() );
        }
        close( taken );

        port = NextTestPort();
        taken = TakeIPv6Port( SOCK_STREAM, port );
        REQUIRE_TRUE( taken >= 0 );
        {
            DRN::CDRNTcpChannelListener listener;
            listener.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CEnd server;
            server.Watch( listener );
            ASSERT_TRUE( listener.Listen( Endpoint( "tcp", "", port, "" ) ) );
            ASSERT_TRUE( TcpExchange( listener, server, "127.0.0.1", port ) );
        }
        close( taken );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    #endif
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNChannelBatchTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.ChannelBatch" );

    TestEndpoints();
    TestAddressBans();
    TestUdpFamilies();
    TestCookies();
    TestBatches();
    TestDatagramsAndBuffers();
    TestTcp();
    TestClosingDuringSends();
    TestSendBatch();
    TestNodeLimits();
    TestKeysAndText();
    TestListenerSockets();
}

/*-------------------------------------------------------------------------*/
