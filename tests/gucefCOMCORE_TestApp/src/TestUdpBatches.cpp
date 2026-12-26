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

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#include "gucefCOMCORE_CUdpDatagram.h"
#define GUCEF_COMCORE_CUDPDATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_COMCORE_CRPCPROTOCOLTASK_H
#include "gucefCOMCORE_CRpcProtocolTask.h"
#define GUCEF_COMCORE_CRPCPROTOCOLTASK_H
#endif /* GUCEF_COMCORE_CRPCPROTOCOLTASK_H ? */

#include "TestCode_Pump.h"
#include "TestRpcAllocationCounter.h"
#include "TestUdpBatches.h"

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>

#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

  #include <dlfcn.h>
  #include <errno.h>
  #include <netdb.h>
  #include <fcntl.h>
  #include <linux/filter.h>
  #include <linux/seccomp.h>
  #include <sched.h>
  #include <stddef.h>
  #include <stdlib.h>
  #include <sys/prctl.h>
  #include <sys/syscall.h>
  #include <time.h>
  #include <unistd.h>

#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) && defined( SYS_sendto ) && defined( SYS_recvmmsg )
  #define GUCEF_TEST_CAN_FAIL_SYSTEM_CALLS

/*-------------------------------------------------------------------------//
//                                                                         //
//      SYSTEM CALLS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

// These take the place of those of the C library so that a test can make a call fail; else they only pass it on

/** A name which stands for an address of this machine whose last number is 128 or more */
static const char* const g_nameOfHighAddress = "high-address.test";
static const char* const g_highAddress = "127.0.0.200";

static int g_nrOfSendsToInterrupt = 0;
static int g_errorOfNextReceive = 0;

extern "C" ssize_t
sendto( int descriptor, const void* data, size_t size, int flags, const struct sockaddr* address, socklen_t addressSize )
{
    if ( g_nrOfSendsToInterrupt > 0 )
    {
        --g_nrOfSendsToInterrupt;
        errno = EINTR;
        return -1;
    }
    return (ssize_t) syscall( SYS_sendto, descriptor, data, size, flags, address, addressSize );
}

extern "C" int
recvmmsg( int descriptor, struct mmsghdr* messages, unsigned int messageCount, int flags, struct timespec* timeout )
{
    if ( 0 != g_errorOfNextReceive )
    {
        errno = g_errorOfNextReceive;
        g_errorOfNextReceive = 0;
        return -1;
    }
    return (int) syscall( SYS_recvmmsg, descriptor, messages, messageCount, flags, timeout );
}

extern "C" struct hostent*
gethostbyname( const char* name )
{
    typedef struct hostent* ( *TFunction )( const char* );
    static const TFunction next = reinterpret_cast< TFunction >( dlsym( RTLD_NEXT, "gethostbyname" ) );
    return next( 0 == strcmp( name, g_nameOfHighAddress ) ? g_highAddress : name );
}

extern "C" int
getaddrinfo( const char* node, const char* service, const struct addrinfo* hints, struct addrinfo** results )
{
    typedef int ( *TFunction )( const char*, const char*, const struct addrinfo*, struct addrinfo** );
    static const TFunction next = reinterpret_cast< TFunction >( dlsym( RTLD_NEXT, "getaddrinfo" ) );
    return next( GUCEF_NULL != node && 0 == strcmp( node, g_nameOfHighAddress ) ? g_highAddress : node, service, hints, results );
}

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

namespace GUCEF {
namespace COMCORE {

/** The steps the pulse thread takes to open a socket again, one at a time */
class CUDPSocketReopenTestAccess
{
    public:

    static bool IsReopenPending( CUDPSocket& socket, UInt32& closeRequests ) { return socket.IsReopenPending( closeRequests ); }

    static bool Reopen( CUDPSocket& socket, UInt32 closeRequests ) { return socket.Reopen( closeRequests ); }

    /** Takes what waits, without what a pulse does around it */
    static void Read( CUDPSocket& socket ) { socket.Update( true ); }
};

} /* namespace COMCORE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

namespace {

const UInt32 g_timeoutInMs = 5000;
const UInt32 g_maxDatagramSize = 2048;

/*-------------------------------------------------------------------------*/

/** A socket on loopback which keeps what it receives: the number each datagram starts with and its size */
class CBatchReceiver : public CORE::CObserver
{
    public:

    CBatchReceiver( CIPAddress::EFamily family = CIPAddress::FamilyIPv4 )
        : CORE::CObserver()
        , m_socket( false )
        , m_count( 0 )
        , m_errorCount( 0 )
        , m_isDamaged( false )
        , m_keep( true )
        , m_address()
        , m_numbers()
        , m_sizes()
    {
        typedef CORE::CTEventHandlerFunctor< CBatchReceiver > TEventCallback;
        TEventCallback onDatagramsCallback( this, &CBatchReceiver::OnDatagrams );
        SubscribeTo( &m_socket, CUDPSocket::UDPPacketsRecievedEvent, onDatagramsCallback );
        TEventCallback onErrorCallback( this, &CBatchReceiver::OnError );
        SubscribeTo( &m_socket, CUDPSocket::UDPSocketErrorEvent, onErrorCallback );

        m_socket.SetNrOfReceiveBuffers( 64, g_maxDatagramSize );
        m_socket.SetOsLevelSocketReceiveBufferSize( 4 * 1024 * 1024 );
        if ( m_socket.Open( CIPAddress::GetLoopback( family ) ) )
            m_address = CIPAddress::GetLoopback( family, m_socket.GetPort() );
    }

    virtual ~CBatchReceiver()
    {
        SignalUpcomingObserverDestruction();
    }

    bool WaitFor( UInt32 count ) { return PumpUntilAtLeast( m_count, count, g_timeoutInMs ); }

    const CIPAddress& GetAddress( void ) const { return m_address; }

    UInt32 GetCount( void ) const { return m_count; }

    UInt32 GetNumber( UInt32 index ) const { return m_numbers[ index ]; }

    UInt32 GetSize( UInt32 index ) const { return m_sizes[ index ]; }

    bool IsDamaged( void ) const { return m_isDamaged; }

    CUDPSocket& GetSocket( void ) { return m_socket; }

    const CIPAddress& GetSource( void ) const { return m_source; }

    /** Without it datagrams are counted only, which allocates nothing */
    void SetKeep( bool keep ) { m_keep = keep; }

    private:

    void OnDatagrams( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        const CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
        for ( UInt32 i=0; i<data.packetsReceived; ++i )
        {
            const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
            const UInt8* bytes = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
            const UInt32 size = buffer.GetDataSize();
            UInt32 number = 0;
            if ( size >= 4 )
                memcpy( &number, bytes, 4 );
            for ( UInt32 b=4; b<size; ++b )
                m_isDamaged = m_isDamaged || bytes[ b ] != (UInt8) ( number + b );
            if ( m_keep )
            {
                m_source = data.packets[ i ].sourceIPAddress;
                m_numbers.push_back( number );
                m_sizes.push_back( size );
            }
            ++m_count;
        }
    }

    void OnError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_errorCount;
    }

    CUDPSocket m_socket;
    UInt32 m_count;
    UInt32 m_errorCount;
    bool m_isDamaged;
    bool m_keep;
    CIPAddress m_address;
    CIPAddress m_source;
    GUCEF::vector< UInt32 > m_numbers;
    GUCEF::vector< UInt32 > m_sizes;
};

/*-------------------------------------------------------------------------*/

/** Keeps the error events of a sending socket */
class CSendErrorCollector : public CORE::CObserver
{
    public:

    CSendErrorCollector( CUDPSocket& socket )
        : CORE::CObserver()
        , m_count( 0 )
        , m_tooLargeCount( 0 )
        , m_activeCount( 0 )
        , m_socket( &socket )
    {
        typedef CORE::CTEventHandlerFunctor< CSendErrorCollector > TEventCallback;
        TEventCallback onErrorCallback( this, &CSendErrorCollector::OnError );
        SubscribeTo( &socket, CUDPSocket::UDPSocketErrorEvent, onErrorCallback );
    }

    virtual ~CSendErrorCollector()
    {
        SignalUpcomingObserverDestruction();
    }

    UInt32 GetCount( void ) const { return m_count; }

    UInt32 GetTooLargeCount( void ) const { return m_tooLargeCount; }

    /** The number of errors during which the socket still said it was open */
    UInt32 GetActiveCount( void ) const { return m_activeCount; }

    private:

    void OnError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        if ( m_socket->IsActive() )
            ++m_activeCount;
        ++m_count;
        if ( CUDPSocket::IsDatagramTooLargeError( static_cast< CUDPSocket::TSocketErrorEventData* >( eventData )->GetData() ) )
            ++m_tooLargeCount;
    }

    UInt32 m_count;
    UInt32 m_tooLargeCount;
    UInt32 m_activeCount;
    CUDPSocket* m_socket;
};

/*-------------------------------------------------------------------------*/

/** Datagrams with the memory they are sent from: each starts with its number, the rest follows from it */
class CBatch
{
    public:

    CBatch( UInt32 capacity )
        : m_memory( capacity * g_maxDatagramSize )
        , m_datagrams( capacity )
        , m_count( 0 )
    {
    }

    void Add( const CIPAddress& destination, UInt32 size )
    {
        UInt8* bytes = &m_memory[ m_count * g_maxDatagramSize ];
        const UInt32 number = m_count;
        for ( UInt32 b=4; b<size; ++b )
            bytes[ b ] = (UInt8) ( number + b );
        if ( size >= 4 )
            memcpy( bytes, &number, 4 );
        m_datagrams[ m_count ].Set( destination, bytes, (UInt16) size );
        ++m_count;
    }

    const CUdpDatagram* Get( void ) const { return &m_datagrams[ 0 ]; }

    UInt32 GetCount( void ) const { return m_count; }

    private:

    GUCEF::vector< UInt8 > m_memory;
    GUCEF::vector< CUdpDatagram > m_datagrams;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------*/

/** Whether the receiver got exactly the datagrams of the batch which are for it, in the order of the batch */
bool
HasReceived( CBatchReceiver& receiver, const CBatch& batch )
{
    UInt32 expected = 0;
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
        if ( batch.Get()[ i ].GetDestination() == receiver.GetAddress() )
            ++expected;
    if ( !receiver.WaitFor( expected ) )
        return false;
    PumpFor( 5 );
    if ( receiver.GetCount() != expected || receiver.IsDamaged() )
        return false;

    UInt32 next = 0;
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
    {
        const CUdpDatagram& datagram = batch.Get()[ i ];
        if ( datagram.GetDestination() != receiver.GetAddress() )
            continue;
        if ( receiver.GetSize( next ) != datagram.GetDataSize() || ( datagram.GetDataSize() >= 4 && receiver.GetNumber( next ) != i ) )
            return false;
        ++next;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Three destinations: runs of one size, runs which end in a shorter one, sizes which differ, single datagrams which
 *  take turns, and more datagrams than one call into the system takes
 */
void
CheckMixedBatch( CUDPSocket& sender, CIPAddress::EFamily firstFamily, CIPAddress::EFamily secondFamily, bool useSegmentation, bool useBatchedCalls = true )
{
    CBatchReceiver first( firstFamily );
    CBatchReceiver second( secondFamily );
    CBatchReceiver third( firstFamily );
    sender.SetUseBatchedSystemCalls( useBatchedCalls );
    first.GetSocket().SetUseBatchedSystemCalls( useBatchedCalls );
    second.GetSocket().SetUseBatchedSystemCalls( useBatchedCalls );
    third.GetSocket().SetUseBatchedSystemCalls( useBatchedCalls );

    CBatch batch( 800 );
    for ( UInt32 i=0; i<100; ++i )
        batch.Add( first.GetAddress(), 200 );
    batch.Add( first.GetAddress(), 50 );
    for ( UInt32 i=0; i<100; ++i )
        batch.Add( second.GetAddress(), 4 + ( i * 37 ) % 900 );
    for ( UInt32 i=0; i<150; ++i )
        batch.Add( 0 == i % 3 ? first.GetAddress() : ( 1 == i % 3 ? second.GetAddress() : third.GetAddress() ), 64 );
    for ( UInt32 i=0; i<60; ++i )
        batch.Add( third.GetAddress(), 1200 );
    batch.Add( third.GetAddress(), 1300 );      // longer than the run before it
    batch.Add( third.GetAddress(), 1300 );
    batch.Add( third.GetAddress(), 0 );
    for ( UInt32 i=0; i<200; ++i )
        batch.Add( 0 == i % 2 ? first.GetAddress() : second.GetAddress(), 32 );

    sender.SetUseSegmentationOffload( useSegmentation );
    sender.GetNrOfDatagramsSentSegmented( true );
    sender.GetBytesTransmitted( true );
    sender.GetNrOfDataSentEvents( true );

    CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
    ASSERT_TRUE( batch.GetCount() == sender.SendPackets( batch.Get(), batch.GetCount(), status ) );
    ASSERT_TRUE( CUDPSocket::SendStatusOk == status );

    UInt32 bytes = 0;
    for ( UInt32 i=0; i<batch.GetCount(); ++i )
        bytes += batch.Get()[ i ].GetDataSize();
    ASSERT_TRUE( bytes == sender.GetBytesTransmitted( true ) );
    ASSERT_TRUE( batch.GetCount() == sender.GetNrOfDataSentEvents( true ) );

    if ( useSegmentation && useBatchedCalls && CUDPSocket::IsSegmentationOffloadSupported() )
        ASSERT_TRUE( sender.GetNrOfDatagramsSentSegmented( true ) >= 160 );
    else
        ASSERT_TRUE( 0 == sender.GetNrOfDatagramsSentSegmented( true ) );

    ASSERT_TRUE( HasReceived( first, batch ) );
    ASSERT_TRUE( HasReceived( second, batch ) );
    ASSERT_TRUE( HasReceived( third, batch ) );
}

/*-------------------------------------------------------------------------*/

void
TestMixedBatches( void )
{
    GUCEF_TESTFW_TESTCASE( "batches: IPv4, mixed destinations and sizes, with and without segmentation" )
    try
    {
        CUDPSocket sender( false );   // opened by the first batch
        CheckMixedBatch( sender, CIPAddress::FamilyIPv4, CIPAddress::FamilyIPv4, true );
        ASSERT_TRUE( sender.IsActive() );
        ASSERT_TRUE( sender.GetUseSegmentationOffload() );
        CheckMixedBatch( sender, CIPAddress::FamilyIPv4, CIPAddress::FamilyIPv4, false );
        ASSERT_TRUE( !sender.GetUseSegmentationOffload() );
        ASSERT_TRUE( sender.GetUseBatchedSystemCalls() );
        CheckMixedBatch( sender, CIPAddress::FamilyIPv4, CIPAddress::FamilyIPv4, true, false );
        ASSERT_TRUE( !sender.GetUseBatchedSystemCalls() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "batches: IPv6" )
    NEEDS_IPV6;
    try
    {
        CUDPSocket sender( false );
        CheckMixedBatch( sender, CIPAddress::FamilyIPv6, CIPAddress::FamilyIPv6, true );
        CheckMixedBatch( sender, CIPAddress::FamilyIPv6, CIPAddress::FamilyIPv6, false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/

void
TestRefusedDatagrams( void )
{
    GUCEF_TESTFW_TESTCASE( "batches: a destination of the other family and a datagram beyond what UDP holds stop a batch" )
    try
    {
        CBatchReceiver receiver;
        CUDPSocket sender( false );
        CSendErrorCollector errors( sender );
        ASSERT_TRUE( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );

        CBatch batch( 5 );
        batch.Add( receiver.GetAddress(), 100 );
        batch.Add( receiver.GetAddress(), 100 );
        batch.Add( CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, 9 ), 100 );
        batch.Add( receiver.GetAddress(), 100 );

        CUDPSocket::TSendStatus status = CUDPSocket::SendStatusOk;
        ASSERT_TRUE( 2 == sender.SendPackets( batch.Get(), batch.GetCount(), status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusFailed == status );
        ASSERT_TRUE( 1 == errors.GetCount() );
        ASSERT_TRUE( 0 == errors.GetTooLargeCount() );

        // the caller goes on behind the one which cannot be sent
        ASSERT_TRUE( 1 == sender.SendPackets( batch.Get() + 3, 1, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusOk == status );
        ASSERT_TRUE( receiver.WaitFor( 3 ) );

        static UInt8 huge[ 65535 ];
        CUdpDatagram datagrams[ 2 ];
        datagrams[ 0 ].Set( receiver.GetAddress(), huge, 100 );
        datagrams[ 1 ].Set( receiver.GetAddress(), huge, 65535 );
        ASSERT_TRUE( 1 == sender.SendPackets( datagrams, 2, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusDatagramTooLarge == status );
        ASSERT_TRUE( 1 == errors.GetCount() );

        ASSERT_TRUE( 0 == sender.SendPackets( datagrams, 0, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusOk == status );
        ASSERT_TRUE( 0 == sender.SendPackets( GUCEF_NULL, 0, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusOk == status );
        ASSERT_TRUE( 0 == sender.SendPackets( GUCEF_NULL, 1, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusFailed == status );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestEmptyDatagram( void )
{
    GUCEF_TESTFW_TESTCASE( "batches: an empty datagram does not close the receiving socket" )
    try
    {
        for ( int i=0; i<4; ++i )
        {
            CBatchReceiver receiver;
            receiver.GetSocket().SetUseBatchedSystemCalls( 0 == ( i & 1 ) );
            CUDPSocket sender( false );
            sender.SetUseBatchedSystemCalls( 0 == ( i & 2 ) );
            CUdpDatagram datagrams[ 2 ];
            datagrams[ 0 ].Set( receiver.GetAddress(), GUCEF_NULL, 0 );
            datagrams[ 1 ].Set( receiver.GetAddress(), "\0\0\0\0", 4 );
            CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
            ASSERT_TRUE( 2 == sender.SendPackets( datagrams, 2, status ) );
            const bool bothArrived = receiver.WaitFor( 2 );
            ASSERT_TRUE( bothArrived );
            if ( bothArrived )
            {
                ASSERT_TRUE( 0 == receiver.GetSize( 0 ) );
                ASSERT_TRUE( 4 == receiver.GetSize( 1 ) );
            }
            ASSERT_TRUE( receiver.GetSocket().IsActive() );
        }

        // the same for a blocking socket which is read by hand
        CUDPSocket blockingReceiver( true );
        blockingReceiver.SetUseBatchedSystemCalls( false );
        ASSERT_TRUE( blockingReceiver.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        CUDPSocket sender( false );
        CUdpDatagram empty( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, blockingReceiver.GetPort() ), GUCEF_NULL, 0 );
        CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
        ASSERT_TRUE( 1 == sender.SendPackets( &empty, 1, status ) );
        CIPAddress source;
        UInt8 received[ 8 ];
        ASSERT_TRUE( 0 == blockingReceiver.Recieve( source, received, sizeof( received ) ) );
        ASSERT_TRUE( source.IsValid() );
        ASSERT_TRUE( blockingReceiver.IsActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/** The number the next descriptor gets: it moves up when one stays open */
int
GetNextDescriptor( void )
{
    const int descriptor = dup( 0 );
    close( descriptor );
    return descriptor;
}

#endif

/*-------------------------------------------------------------------------*/

void
TestFailedOpen( void )
{
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    GUCEF_TESTFW_TESTCASE( "UDP: a failed bind leaves no descriptor open and the socket closed" )
    try
    {
        CBatchReceiver receiver;
        CUDPSocket socket( false );
        CSendErrorCollector errors( socket );
        CIPAddress notOurs;
        ASSERT_TRUE( notOurs.FromString( "192.0.2.1" ) );      // reserved for documentation: no machine has it

        const int before = GetNextDescriptor();
        for ( int i=0; i<3; ++i )
        {
            ASSERT_TRUE( !socket.Open( notOurs ) );
            ASSERT_TRUE( !socket.IsActive() );
        }
        ASSERT_TRUE( before == GetNextDescriptor() );
        ASSERT_TRUE( 3 == errors.GetCount() );
        ASSERT_TRUE( 0 == errors.GetActiveCount() );

        // sending does not leave from some other address and port instead
        ASSERT_TRUE( -1 == socket.SendPacketTo( receiver.GetAddress(), "lost", 4 ) );
        ASSERT_TRUE( -1 == socket.SendPacketTo( receiver.GetAddress().GetIPv4Address(), "lost", 4 ) );
        CUdpDatagram datagram( receiver.GetAddress(), "lost", 4 );
        CUDPSocket::TSendStatus status = CUDPSocket::SendStatusOk;
        ASSERT_TRUE( 0 == socket.SendPackets( &datagram, 1, status ) );
        ASSERT_TRUE( CUDPSocket::SendStatusFailed == status );
        PumpFor( 20 );
        ASSERT_TRUE( 0 == receiver.GetCount() );
        ASSERT_TRUE( !socket.IsActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a failed bind of an IPv6 socket leaves it closed" )
    NEEDS_IPV6;
    try
    {
        // a port held by a socket which does not share it
        const int holder = socket( AF_INET6, SOCK_DGRAM, 0 );
        const int ipv6Only = 1;
        setsockopt( holder, IPPROTO_IPV6, IPV6_V6ONLY, &ipv6Only, sizeof( ipv6Only ) );
        struct sockaddr_in6 address;
        memset( &address, 0, sizeof( address ) );
        address.sin6_family = AF_INET6;
        socklen_t size = sizeof( address );
        ASSERT_TRUE( 0 == bind( holder, (struct sockaddr*) &address, sizeof( address ) ) );
        ASSERT_TRUE( 0 == getsockname( holder, (struct sockaddr*) &address, &size ) );

        CUDPSocket udp( false );
        CSendErrorCollector errors( udp );
        const int before = GetNextDescriptor();
        ASSERT_TRUE( !udp.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6, ntohs( address.sin6_port ) ) ) );
        ASSERT_TRUE( !udp.IsActive() );
        ASSERT_TRUE( before == GetNextDescriptor() );
        ASSERT_TRUE( 1 == errors.GetCount() && 0 == errors.GetActiveCount() );
        close( holder );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

/*-------------------------------------------------------------------------*/

/** Closes the socket, sends with it and checks that it came from the same port */
void
CheckSendReopens( CUDPSocket& sender, CBatchReceiver& receiver, UInt32 how )
{
    const UInt16 port = sender.GetPort();
    const UInt32 count = receiver.GetCount();
    sender.Close();
    ASSERT_TRUE( !sender.IsActive() );

    if ( 0 == how )
    {
        ASSERT_TRUE( 4 == sender.SendPacketTo( receiver.GetAddress(), "\0\0\0\0", 4 ) );
    }
    else
    if ( 1 == how )
    {
        ASSERT_TRUE( 4 == sender.SendPacketTo( receiver.GetAddress().GetIPv4Address(), "\0\0\0\0", 4 ) );
    }
    else
    {
        CUdpDatagram datagram( receiver.GetAddress(), "\0\0\0\0", 4 );
        CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
        ASSERT_TRUE( 1 == sender.SendPackets( &datagram, 1, status ) );
    }

    ASSERT_TRUE( sender.IsActive() );
    ASSERT_TRUE( port == sender.GetPort() );
    ASSERT_TRUE( receiver.WaitFor( count + 1 ) );
    ASSERT_TRUE( port == receiver.GetSource().GetPortInHostByteOrder() );
}

/*-------------------------------------------------------------------------*/

void
TestSendingReopens( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: sending on a closed socket opens it as it was" )
    try
    {
        CBatchReceiver receiver;
        for ( UInt32 how=0; how<3; ++how )
        {
            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
            CheckSendReopens( sender, receiver, how );
            ASSERT_TRUE( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, sender.GetPort() ) == sender.GetLocalAddress() );

            // never opened: for the family of the destination
            CUDPSocket fresh( false );
            const UInt32 count = receiver.GetCount();
            if ( 1 == how )
            {
                ASSERT_TRUE( 4 == fresh.SendPacketTo( receiver.GetAddress().GetIPv4Address(), "\0\0\0\0", 4 ) );
                ASSERT_TRUE( receiver.WaitFor( count + 1 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAddressText( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: the local address can be written out for either family" )
    try
    {
        CUDPSocket socket( false );
        ASSERT_TRUE( socket.Open( "127.0.0.1", 0 ) );
        ASSERT_TRUE( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, socket.GetPort() ) == socket.GetLocalAddress() );
        if ( CSocket::IsIPv6Available() )
        {
            ASSERT_TRUE( socket.Open( "::1", 0 ) );
            ASSERT_TRUE( CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, socket.GetPort() ) == socket.GetLocalAddress() );
            ASSERT_TRUE( socket.Open( "[::1]", 0 ) );
            ASSERT_TRUE( CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, socket.GetPort() ) == socket.GetLocalAddress() );
        }
        ASSERT_TRUE( socket.Open( "localhost", 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBufferSizes( void )
{
    GUCEF_TESTFW_TESTCASE( "socket buffers: the size the system gave is read back" )
    try
    {
        CUDPSocket socket( false );
        ASSERT_TRUE( socket.SetOsLevelSocketReceiveBufferSize( 100000 ) );    // kept while closed
        ASSERT_TRUE( 100000 == socket.GetOsLevelSocketReceiveBufferSize() );
        ASSERT_TRUE( socket.SetOsLevelSocketSendBufferSize( 90000 ) );
        ASSERT_TRUE( 90000 == socket.GetOsLevelSocketSendBufferSize() );
        ASSERT_TRUE( socket.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        ASSERT_TRUE( 100000 == socket.GetOsLevelSocketReceiveBufferSize() );
        ASSERT_TRUE( 90000 == socket.GetOsLevelSocketSendBufferSize() );

        ASSERT_TRUE( socket.SetOsLevelSocketReceiveBufferSize( 32768 ) );
        ASSERT_TRUE( 32768 == socket.GetOsLevelSocketReceiveBufferSize() );
        ASSERT_TRUE( socket.SetOsLevelSocketSendBufferSize( 40000 ) );
        ASSERT_TRUE( 40000 == socket.GetOsLevelSocketSendBufferSize() );

        // more than the system allows without special rights: the answer and what is read back agree
        const UInt32 much = 512 * 1024 * 1024;
        const bool gotReceive = socket.SetOsLevelSocketReceiveBufferSize( much );
        const UInt32 receive = socket.GetOsLevelSocketReceiveBufferSize();
        ASSERT_TRUE( gotReceive == ( receive >= much ) );
        ASSERT_TRUE( receive >= 32768 );
        const bool gotSend = socket.SetOsLevelSocketSendBufferSize( much );
        const UInt32 send = socket.GetOsLevelSocketSendBufferSize();
        ASSERT_TRUE( gotSend == ( send >= much ) );
        ASSERT_TRUE( send >= 40000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestNoAllocations( void )
{
    GUCEF_TESTFW_TESTCASE( "batches: sending and receiving allocate nothing once warm" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !RPCTEST::IsAllocationCountingAvailable(), RPCTEST::GetAllocationCountingUnavailableReason() );

        CBatchReceiver receiver;
        receiver.SetKeep( false );
        CUDPSocket sender( false );
        CUDPSocket blockingReceiver( true );
        ASSERT_TRUE( blockingReceiver.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        const CIPAddress blocking = CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, blockingReceiver.GetPort() );

        CBatch batch( 100 );
        for ( UInt32 i=0; i<50; ++i )
            batch.Add( receiver.GetAddress(), 500 );
        for ( UInt32 i=0; i<50; ++i )
            batch.Add( receiver.GetAddress(), 4 + i );

        UInt32 sendAllocations = 1;
        UInt32 receiveAllocations = 1;
        UInt8 received[ 64 ];
        for ( UInt32 round=0; round<3; ++round )
        {
            CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
            RPCTEST::StartAllocationCounting();
            const UInt32 accepted = sender.SendPackets( batch.Get(), batch.GetCount(), status );
            sendAllocations = RPCTEST::StopAllocationCounting();
            ASSERT_TRUE( batch.GetCount() == accepted );

            // only what the socket module does: the pulse generator has other users
            RPCTEST::StartAllocationCounting( (const void*) &CUDPSocket::RegisterEvents );
            const bool all = receiver.WaitFor( ( round + 1 ) * batch.GetCount() );
            receiveAllocations = RPCTEST::StopAllocationCounting();
            ASSERT_TRUE( all );

            const UInt32 datagramSize = 64;
            ASSERT_TRUE( (Int32) datagramSize == sender.SendPacketTo( blocking, batch.Get()[ 0 ].GetData(), (UInt16) datagramSize ) );
            CIPAddress source;
            RPCTEST::StartAllocationCounting();
            const Int32 size = blockingReceiver.Recieve( source, received, sizeof( received ) );
            const UInt32 blockingAllocations = RPCTEST::StopAllocationCounting();
            ASSERT_TRUE( (Int32) datagramSize == size );
            if ( 2 == round )
                ASSERT_TRUE( 0 == blockingAllocations );
        }
        if ( 0 != sendAllocations || 0 != receiveAllocations )
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Allocations to send " << sendAllocations << ", to receive " << receiveAllocations << "\n" << RPCTEST::GetCountedAllocationStacks() );
        ASSERT_TRUE( 0 == sendAllocations );
        ASSERT_TRUE( 0 == receiveAllocations );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/* for the process with a network of its own: the number of the line which failed */
#define CHECK( t )  if ( !( t ) ) return __LINE__

bool
WriteTextFile( const char* path, const CORE::CString& text )
{
    const int file = open( path, O_WRONLY );
    if ( file < 0 )
        return false;
    const bool written = (ssize_t) text.ByteSize()-1 == write( file, text.C_String(), text.ByteSize()-1 );
    close( file );
    return written;
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives this process a network of its own, with the right to set it up: as it is when the process may do that,
 *  otherwise inside a user namespace. Then adds an interface with a small MTU which leads nowhere (gu0) and a pair of
 *  connected interfaces (gu1, gu2) on which nobody answers, so that datagrams wait for an address that never comes.
 */
bool
EnterOwnNetwork( void )
{
    if ( 0 != unshare( CLONE_NEWNET ) )
    {
        const UInt32 uid = (UInt32) getuid();
        const UInt32 gid = (UInt32) getgid();
        if ( 0 != unshare( CLONE_NEWUSER | CLONE_NEWNET ) )
            return false;
        WriteTextFile( "/proc/self/setgroups", "deny" );
        if ( !WriteTextFile( "/proc/self/uid_map", "0 " + CORE::ToString( uid ) + " 1" ) ||
             !WriteTextFile( "/proc/self/gid_map", "0 " + CORE::ToString( gid ) + " 1" ) )
            return false;
    }
    return 0 == system( "PATH=$PATH:/usr/sbin:/sbin; export PATH;"
                        " ip link set lo up &&"
                        " ip link add gu0 type dummy && ip link set gu0 mtu 1280 && ip addr add 10.77.0.1/24 dev gu0 &&"
                        " ip link set gu0 up && ip -6 addr add fd77::1/64 dev gu0 nodad &&"
                        " ip link add gu1 type veth peer name gu2 && ip addr add 10.78.0.1/24 dev gu1 &&"
                        " ip link set gu1 up && ip link set gu2 up" );
}

/*-------------------------------------------------------------------------*/

int
CheckDontFragment( CUDPSocket& sender, const CIPAddress& destination, UInt16 largestDatagram )
{
    static UInt8 data[ 4000 ];
    CSendErrorCollector errors( sender );
    CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
    CUdpDatagram datagrams[ 4 ];

    // off: the system fragments, also where it cannot cut up segments of that size by itself
    CHECK( !sender.GetDontFragment() );
    CHECK( 2000 == sender.SendPacketTo( destination, data, 2000 ) );
    sender.GetNrOfDatagramsSentSegmented( true );
    for ( int i=0; i<4; ++i )
        datagrams[ i ].Set( destination, data, 2000 );
    CHECK( 4 == sender.SendPackets( datagrams, 4, status ) );
    CHECK( CUDPSocket::SendStatusOk == status );
    CHECK( 0 == sender.GetNrOfDatagramsSentSegmented( true ) );
    CHECK( 0 == errors.GetCount() );

    CHECK( sender.SetDontFragment( true ) );
    CHECK( sender.GetDontFragment() );
    CHECK( largestDatagram == sender.SendPacketTo( destination, data, largestDatagram ) );
    CHECK( -1 == sender.SendPacketTo( destination, data, (UInt16) ( largestDatagram + 1 ) ) );
    CHECK( 1 == errors.GetCount() && 1 == errors.GetTooLargeCount() );

    // one too large among others
    datagrams[ 0 ].Set( destination, data, 1000 );
    datagrams[ 1 ].Set( destination, data, 2000 );
    datagrams[ 2 ].Set( destination, data, 1000 );
    CHECK( 1 == sender.SendPackets( datagrams, 3, status ) );
    CHECK( CUDPSocket::SendStatusDatagramTooLarge == status );
    CHECK( 1 == sender.SendPackets( datagrams + 2, 1, status ) );
    CHECK( CUDPSocket::SendStatusOk == status );

    // a run of them
    for ( int i=0; i<4; ++i )
        datagrams[ i ].Set( destination, data, 2000 );
    CHECK( 0 == sender.SendPackets( datagrams, 4, status ) );
    CHECK( CUDPSocket::SendStatusDatagramTooLarge == status );
    for ( int i=0; i<4; ++i )
        datagrams[ i ].Set( destination, data, largestDatagram );
    CHECK( 4 == sender.SendPackets( datagrams, 4, status ) );
    CHECK( CUDPSocket::SendStatusOk == status );
    CHECK( 1 == errors.GetCount() );

    // kept when the socket is opened again, and can be taken back
    const CIPAddress local = sender.GetLocalAddress();
    CHECK( sender.Open( CIPAddress::GetAny( local.GetFamily() ) ) );
    CHECK( -1 == sender.SendPacketTo( destination, data, 2000 ) );
    CHECK( sender.SetDontFragment( false ) );
    CHECK( 2000 == sender.SendPacketTo( destination, data, 2000 ) );
    return 0;
}

/*-------------------------------------------------------------------------*/

int
CheckFullSendBuffer( bool useSegmentation, UInt16 port )
{
    static UInt8 data[ 1000 ];
    CUDPSocket sender( false );
    CSendErrorCollector errors( sender );
    sender.SetUseSegmentationOffload( useSegmentation );
    CHECK( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
    sender.SetOsLevelSocketSendBufferSize( 4096 );

    CIPAddress destination;
    CHECK( destination.FromString( "10.78.0.2" ) );
    destination.SetPortInHostByteOrder( port );
    CUdpDatagram datagrams[ 200 ];
    for ( int i=0; i<200; ++i )
        datagrams[ i ].Set( destination, data, 1000 );

    CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
    UInt32 sent = sender.SendPackets( datagrams, 200, status );
    CHECK( CUDPSocket::SendStatusBufferFull == status );
    CHECK( sent > 0 && sent < 200 );

    // the caller goes on once the system gave up on the address and released what waited for it
    UInt32 more = 0;
    for ( int i=0; i<150 && 0 == more; ++i )
    {
        MT::ThreadDelay( 100 );
        more = sender.SendPackets( datagrams + sent, 200 - sent, status );
    }
    CHECK( more > 0 );
    CHECK( 0 == errors.GetCount() );
    return 0;
}

/*-------------------------------------------------------------------------*/

#ifdef SYS_fcntl

/** From here on the system refuses this process to change the flags of a descriptor, its blocking mode among them */
bool
TakeSettingFlagsAway( void )
{
    struct sock_filter instructions[] =
    {
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, nr ) ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, SYS_fcntl, 0, 3 ),
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, args[ 1 ] ) ),      // little endian
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, F_SETFL, 0, 1 ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EPERM ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ALLOW )
    };
    struct sock_fprog program;
    program.len = (unsigned short) ( sizeof( instructions ) / sizeof( instructions[ 0 ] ) );
    program.filter = instructions;
    return 0 == prctl( PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0 ) && 0 == prctl( PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program );
}

/*-------------------------------------------------------------------------*/

/** From here on the system refuses the "do not fragment" option of IPv4 */
bool
TakeDontFragmentAway( void )
{
    struct sock_filter instructions[] =
    {
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, nr ) ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, SYS_setsockopt, 0, 5 ),
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, args[ 1 ] ) ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, IPPROTO_IP, 0, 3 ),
        BPF_STMT( BPF_LD | BPF_W | BPF_ABS, (UInt32) offsetof( struct seccomp_data, args[ 2 ] ) ),
        BPF_JUMP( BPF_JMP | BPF_JEQ | BPF_K, IP_MTU_DISCOVER, 0, 1 ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EPERM ),
        BPF_STMT( BPF_RET | BPF_K, SECCOMP_RET_ALLOW )
    };
    struct sock_fprog program;
    program.len = (unsigned short) ( sizeof( instructions ) / sizeof( instructions[ 0 ] ) );
    program.filter = instructions;
    return 0 == prctl( PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0 ) && 0 == prctl( PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program );
}

/*-------------------------------------------------------------------------*/

int
CheckDontFragmentFailure( void )
{
    CUDPSocket openSocket( false );
    CHECK( openSocket.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
    CUDPSocket closedSocket( false );
    CHECK( TakeDontFragmentAway() );

    CHECK( !openSocket.SetDontFragment( true ) );
    CHECK( !openSocket.SetDontFragment( true ) );

    CHECK( closedSocket.SetDontFragment( true ) );
    CHECK( closedSocket.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
    CHECK( !closedSocket.SetDontFragment( true ) );
    return 0;
}

/*-------------------------------------------------------------------------*/

int
CheckBlockingModeFailure( void )
{
    CUDPSocket socket( false );
    CHECK( TakeSettingFlagsAway() );
    const int before = GetNextDescriptor();
    CHECK( !socket.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
    CHECK( !socket.IsActive() );
    CHECK( before == GetNextDescriptor() );
    return 0;
}

#endif

/*-------------------------------------------------------------------------*/

int
CheckSocketsInOwnNetwork( void )
{
    CIPAddress ipv4;
    CHECK( ipv4.FromString( "10.77.0.2:9" ) );
    CIPAddress ipv6;
    CHECK( ipv6.FromString( "[fd77::2]:9" ) );

    // 1280 less the headers of IP and UDP
    {
        CUDPSocket sender( false );
        CHECK( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
        const int result = CheckDontFragment( sender, ipv4, 1252 );
        if ( 0 != result )
            return result;
    }
    {
        CUDPSocket sender( false );
        CHECK( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
        const int result = CheckDontFragment( sender, ipv6, 1232 );
        if ( 0 != result )
            return result;
    }
    {
        // asked for before the socket is open
        static UInt8 data[ 2000 ];
        CUDPSocket sender( false );
        CHECK( sender.SetDontFragment( true ) );
        CHECK( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
        CHECK( -1 == sender.SendPacketTo( ipv4, data, 2000 ) );
    }

    int result = CheckFullSendBuffer( false, 9 );
    if ( 0 != result )
        return result;
    result = CheckFullSendBuffer( true, 10 );
    if ( 0 != result )
        return result;

    // last: what is taken away does not come back
    result = CheckDontFragmentFailure();
    if ( 0 != result )
        return result;
    #ifdef SYS_fcntl
    return CheckBlockingModeFailure();
    #else
    return 0;
    #endif
}

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ? */

/*-------------------------------------------------------------------------*/

void
TestOwnNetwork( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "batches: do not fragment and a full send buffer, in a network of its own" )

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

        try
        {
            // in a process of its own: it moves to another network
            char exePath[ 4096 ];
            ssize_t exePathLength = readlink( "/proc/self/exe", exePath, sizeof( exePath ) - 1 );
            ASSERT_TRUE( exePathLength > 0 );
            exePath[ exePathLength > 0 ? exePathLength : 0 ] = '\0';

            const CORE::CString resultFile = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "gucef_own_network_" + CORE::ToString( MT::GetCurrentThreadID() ) + ".txt" );
            CORE::DeleteFile( resultFile );
            CORE::CProcess::TStringVector args;
            args.push_back( GUCEF_COMCORE_TESTAPP_OWN_NETWORK_ARG );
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
            GUCEF_TESTFW_SKIP_IF( "-1" == outcome, "no network of its own can be set up here: that takes user namespaces or the rights to make a network, and the ip program" );
            if ( "0" != outcome )
                GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "The process with a network of its own failed at line " << outcome << " of TestUdpBatches.cpp" );
            ASSERT_TRUE( "0" == outcome );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "a network of its own can be made on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

UInt64
NanoSeconds( clockid_t clock )
{
    struct timespec time;
    clock_gettime( clock, &time );
    return (UInt64) time.tv_sec * 1000000000 + (UInt64) time.tv_nsec;
}

/*-------------------------------------------------------------------------*/

/**
 *  Datagrams of 1200 bytes over loopback to sockets which are not read, one call per datagram and in batches of 1000
 *  with and without segmentation offload. With several destinations each gets runs of the given length.
 */
void
MeasureSending( UInt32 destinationCount, UInt32 runLength )
{
    const UInt32 batchSize = 1000;
    const UInt32 batches = 200;
    static UInt8 data[ 1200 ];

    GUCEF::vector< CUDPSocket* > receivers;
    for ( UInt32 i=0; i<destinationCount; ++i )
    {
        receivers.push_back( GUCEF_NEW CUDPSocket( false ) );
        ASSERT_TRUE( receivers[ i ]->Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
    }
    GUCEF::vector< CUdpDatagram > datagrams( batchSize );
    for ( UInt32 i=0; i<batchSize; ++i )
    {
        const UInt32 destination = ( i / runLength ) % destinationCount;
        datagrams[ i ].Set( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, receivers[ destination ]->GetPort() ), data, 1200 );
    }

    CUDPSocket sender( false );
    ASSERT_TRUE( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
    sender.SetOsLevelSocketSendBufferSize( 4 * 1024 * 1024 );

    static const char* const names[] = { "one call per datagram", "batches", "batches with segmentation" };
    for ( UInt32 repeat=0; repeat<3; ++repeat )
    {
        for ( UInt32 method=0; method<3; ++method )
        {
            sender.SetUseSegmentationOffload( 2 == method );
            const UInt64 startTime = NanoSeconds( CLOCK_MONOTONIC );
            const UInt64 startCpu = NanoSeconds( CLOCK_THREAD_CPUTIME_ID );
            for ( UInt32 b=0; b<batches; ++b )
            {
                if ( 0 == method )
                {
                    for ( UInt32 i=0; i<batchSize; ++i )
                        sender.SendPacketTo( datagrams[ i ].GetDestination(), data, 1200 );
                }
                else
                {
                    CUDPSocket::TSendStatus status = CUDPSocket::SendStatusOk;
                    UInt32 sent = 0;
                    while ( sent < batchSize && CUDPSocket::SendStatusFailed != status )
                        sent += sender.SendPackets( &datagrams[ sent ], batchSize - sent, status );
                }
            }
            const UInt64 time = NanoSeconds( CLOCK_MONOTONIC ) - startTime;
            const UInt64 cpu = NanoSeconds( CLOCK_THREAD_CPUTIME_ID ) - startCpu;
            const UInt64 total = (UInt64) batches * batchSize;
            const CORE::CString line = "udp_batch_perf: " + CORE::ToString( destinationCount ) + " destinations, runs of " + CORE::ToString( runLength ) + ", " + names[ method ] +
                ": " + CORE::ToString( total * 1000000000 / time ) + " datagrams/s, " + CORE::ToString( cpu / total ) + " ns processor time per datagram";
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, line );
        }
    }

    for ( UInt32 i=0; i<destinationCount; ++i )
        GUCEF_DELETE receivers[ i ];
}

#endif

/*-------------------------------------------------------------------------*/

/** Asks for the destruction of an object the first time it raises the event */
class CDestroyOnEvent : public CORE::CObserver
{
    public:

    CDestroyOnEvent( CORE::CNotifier& notifier, const CORE::CEvent& eventId, CORE::CNotifier& target )
        : CORE::CObserver()
        , m_target( &target )
    {
        typedef CORE::CTEventHandlerFunctor< CDestroyOnEvent > TEventCallback;
        TEventCallback callback( this, &CDestroyOnEvent::OnEvent );
        SubscribeTo( &notifier, eventId, callback );
    }

    virtual ~CDestroyOnEvent()
    {
        SignalUpcomingObserverDestruction();
    }

    bool HasDestroyed( void ) const { return GUCEF_NULL == m_target; }

    private:

    void OnEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        CORE::CNotifier* target = m_target;
        m_target = GUCEF_NULL;
        if ( GUCEF_NULL != target )
            target->ScheduleForDestruction();
    }

    CORE::CNotifier* m_target;
};

/*-------------------------------------------------------------------------*/

/** A channel destroyed from within its own data event: it says that it has no socket anymore */
class CChannelDestroyer : public CORE::CObserver
{
    public:

    CChannelDestroyer( CUDPMasterSocket& master, CUDPChannel& channel )
        : CORE::CObserver()
        , m_master( &master )
        , m_hasRun( false )
        , m_hadSocket( false )
        , m_hasSocket( true )
    {
        typedef CORE::CTEventHandlerFunctor< CChannelDestroyer > TEventCallback;
        TEventCallback callback( this, &CChannelDestroyer::OnPacket );
        SubscribeTo( &channel, CUDPChannel::UDPPacketReceivedEvent, callback );
    }

    virtual ~CChannelDestroyer()
    {
        SignalUpcomingObserverDestruction();
    }

    bool m_hasRun;
    bool m_hadSocket;
    bool m_hasSocket;

    private:

    void OnPacket( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        CUDPChannel* channel = static_cast< CUDPChannel* >( notifier );
        m_hadSocket = channel->GetParentSocket() == m_master;
        m_master->DestroyChannelForAddress( channel->GetRemoteIPAddress() );
        m_hasSocket = GUCEF_NULL != channel->GetParentSocket();
        m_hasRun = true;
    }

    CUDPMasterSocket* m_master;
};

/*-------------------------------------------------------------------------*/

void
TestSendingByName( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: sending to a name or an address as text reaches the port which was asked for" )
    try
    {
        CBatchReceiver receiver;
        CUDPSocket sender( false );
        const UInt8 data[ 16 ] = { 0 };
        const UInt16 port = receiver.GetAddress().GetPortInHostByteOrder();
        ASSERT_TRUE( 16 == sender.SendPacketTo( "127.0.0.1", port, data, 16 ) );
        ASSERT_TRUE( 16 == sender.SendPacketTo( "localhost", port, data, 16 ) );
        ASSERT_TRUE( receiver.WaitFor( 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: sending to a name of an address whose last number is 128 or more" )

        #ifdef GUCEF_TEST_CAN_FAIL_SYSTEM_CALLS

        try
        {
            CIPv4Address resolved;
            ASSERT_TRUE( CSocket::ConvertToIPAddress( g_nameOfHighAddress, 1234, resolved ) );
            ASSERT_TRUE( 1234 == resolved.GetPortInHostByteOrder() );

            // every address of 127.0.0.0/8 is this machine
            CUDPSocket receiver( false );
            ASSERT_TRUE( receiver.Open( g_highAddress, 0 ) );
            CUDPSocket sender( false );
            const UInt8 data[ 16 ] = { 0 };
            ASSERT_TRUE( 16 == sender.SendPacketTo( g_nameOfHighAddress, receiver.GetPort(), data, 16 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "names are made up on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: sending to an IPv6 address as text" )
    NEEDS_IPV6;
    try
    {
        CBatchReceiver receiver( CIPAddress::FamilyIPv6 );
        CUDPSocket sender( false );
        const UInt8 data[ 16 ] = { 0 };
        ASSERT_TRUE( 16 == sender.SendPacketTo( "::1", receiver.GetAddress().GetPortInHostByteOrder(), data, 16 ) );
        ASSERT_TRUE( receiver.WaitFor( 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a name which has only an IPv6 address resolves, and a socket can be opened on it" )
    NEEDS_IPV6;
    CIPAddress::TIPAddressVector addresses;
    GUCEF_TESTFW_SKIP_IF( !CDnsResolver::Resolve( "ip6-localhost", 0, addresses ) || !addresses[ 0 ].IsIPv6() || addresses.size() != 1, "this machine has no name for ::1 alone" );
    try
    {
        CHostAddress address( "ip6-localhost", 1234 );
        ASSERT_TRUE( address.GetFirstIPAddress() == CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, 1234 ) );
        CHostAddress literal( "::1", 1234 );
        ASSERT_TRUE( literal.GetFirstIPAddress() == CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, 1234 ) );
        CHostAddress renamed( "127.0.0.1", 1234 );
        ASSERT_TRUE( renamed.SetHostname( "ip6-localhost" ) );
        ASSERT_TRUE( 1234 == renamed.GetPortInHostByteOrder() );

        CUDPSocket socket( false );
        ASSERT_TRUE( socket.Open( "ip6-localhost", 0 ) );
        ASSERT_TRUE( socket.GetLocalAddress().IsIPv6() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDestructionWhileOpening( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a socket destroyed by an observer of the events of closing and opening" )
    try
    {
        const CIPAddress any = CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 );
        const UInt8 data[ 16 ] = { 0 };
        const CIPAddress destination = CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, 9 );

        {
            CUDPSocket* socket = GUCEF_NEW CUDPSocket( false );
            ASSERT_TRUE( socket->Open( any ) );
            CDestroyOnEvent destroyer( *socket, CUDPSocket::UDPSocketClosingEvent, *socket );
            socket->Close();
            ASSERT_TRUE( destroyer.HasDestroyed() );
        }
        {
            CUDPSocket* socket = GUCEF_NEW CUDPSocket( false );
            ASSERT_TRUE( socket->Open( any ) );
            CDestroyOnEvent destroyer( *socket, CUDPSocket::UDPSocketClosedEvent, *socket );
            ASSERT_TRUE( !socket->Open( any ) );
            ASSERT_TRUE( destroyer.HasDestroyed() );
        }
        {
            CUDPMasterSocket* master = GUCEF_NEW CUDPMasterSocket( false );
            ASSERT_TRUE( master->Open( any ) );
            CDestroyOnEvent destroyer( *master, CUDPMasterSocket::UDPMasterSocketClosedEvent, *master );
            master->Open( any );
            ASSERT_TRUE( destroyer.HasDestroyed() );
        }
        for ( UInt32 way=0; way<5; ++way )
        {
            CUDPSocket* socket = GUCEF_NEW CUDPSocket( false );
            CDestroyOnEvent destroyer( *socket, CUDPSocket::UDPSocketOpenedEvent, *socket );
            if ( 0 == way )
                ASSERT_TRUE( -1 == socket->SendPacketTo( destination, data, 16 ) );
            else
            if ( 1 == way )
                ASSERT_TRUE( -1 == socket->SendPacketTo( destination.GetIPv4Address(), data, 16 ) );
            else
            if ( 2 == way )
                ASSERT_TRUE( -1 == socket->SendPacketTo( "127.0.0.1", 9, data, 16 ) );
            else
            if ( 3 == way )
            {
                CUdpDatagram datagram;
                datagram.Set( destination, data, 16 );
                CUDPSocket::TSendStatus status = CUDPSocket::SendStatusOk;
                ASSERT_TRUE( 0 == socket->SendPackets( &datagram, 1, status ) );
                ASSERT_TRUE( CUDPSocket::SendStatusFailed == status );
            }
            else
                socket->Open( "localhost", 0 );
            ASSERT_TRUE( destroyer.HasDestroyed() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSystemCallFailures( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a send which a signal interrupts is made again" )

        #ifdef GUCEF_TEST_CAN_FAIL_SYSTEM_CALLS

        try
        {
            CBatchReceiver receiver;
            CUDPSocket sender( false );
            ASSERT_TRUE( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
            sender.SetUseBatchedSystemCalls( false );
            const UInt8 data[ 16 ] = { 0 };
            CUdpDatagram datagrams[ 2 ];
            datagrams[ 0 ].Set( receiver.GetAddress(), data, 16 );
            datagrams[ 1 ].Set( receiver.GetAddress(), data, 16 );

            g_nrOfSendsToInterrupt = 3;
            CUDPSocket::TSendStatus status = CUDPSocket::SendStatusFailed;
            ASSERT_TRUE( 2 == sender.SendPackets( datagrams, 2, status ) );
            ASSERT_TRUE( CUDPSocket::SendStatusOk == status );
            g_nrOfSendsToInterrupt = 3;
            ASSERT_TRUE( 16 == sender.SendPacketTo( receiver.GetAddress(), data, 16 ) );
            ASSERT_TRUE( receiver.WaitFor( 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        g_nrOfSendsToInterrupt = 0;

        #else

        GUCEF_TESTFW_SKIP( "system calls are made to fail on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a socket which a failed read closed is destroyed by an observer of that, or opened again" )

        #ifdef GUCEF_TEST_CAN_FAIL_SYSTEM_CALLS

        try
        {
            const UInt8 data[ 16 ] = { 0 };
            CUDPSocket sender( false );

            CUDPSocket* socket = GUCEF_NEW CUDPSocket( false );
            ASSERT_TRUE( socket->Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
            CDestroyOnEvent destroyer( *socket, CUDPSocket::UDPSocketClosedEvent, *socket );
            ASSERT_TRUE( 16 == sender.SendPacketTo( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, socket->GetPort() ), data, 16 ) );
            g_errorOfNextReceive = ENETRESET;
            PumpFor( 200 );
            ASSERT_TRUE( destroyer.HasDestroyed() );

            CUDPSocket kept( false );
            kept.SetAutoReOpenOnError( true );
            ASSERT_TRUE( kept.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
            ASSERT_TRUE( 16 == sender.SendPacketTo( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, kept.GetPort() ), data, 16 ) );
            g_errorOfNextReceive = ENETRESET;
            PumpFor( 200 );
            ASSERT_TRUE( !kept.IsActive() );
            PumpFor( 1500 );
            ASSERT_TRUE( kept.IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        g_errorOfNextReceive = 0;

        #else

        GUCEF_TESTFW_SKIP( "system calls are made to fail on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestReopening( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: with auto reopen a socket which could not be opened is opened later, with a pause between the attempts" )

        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

        try
        {
            // a port held by a socket which does not share it
            const int holder = socket( AF_INET, SOCK_DGRAM, 0 );
            struct sockaddr_in held;
            memset( &held, 0, sizeof( held ) );
            held.sin_family = AF_INET;
            held.sin_addr.s_addr = CIPv4Address::Loopback.GetAddress();
            ASSERT_TRUE( 0 == bind( holder, reinterpret_cast< const struct sockaddr* >( &held ), sizeof( held ) ) );
            socklen_t heldSize = sizeof( held );
            ASSERT_TRUE( 0 == getsockname( holder, reinterpret_cast< struct sockaddr* >( &held ), &heldSize ) );
            const CIPAddress address = CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, ntohs( held.sin_port ) );

            CUDPSocket reopened( false );
            reopened.SetAutoReOpenOnError( true );
            CUDPSocket askedLater( false );
            CUDPSocket givenUp( false );
            givenUp.SetAutoReOpenOnError( true );
            CSendErrorCollector errors( reopened );
            ASSERT_TRUE( !reopened.Open( address ) );
            ASSERT_TRUE( !askedLater.Open( address ) );
            ASSERT_TRUE( !givenUp.Open( address ) );
            askedLater.SetAutoReOpenOnError( true );
            givenUp.Close();

            PumpFor( 1700 );
            ASSERT_TRUE( !reopened.IsActive() );
            ASSERT_TRUE( errors.GetCount() >= 2 && errors.GetCount() <= 3 );

            close( holder );
            PumpFor( 1500 );
            ASSERT_TRUE( reopened.IsActive() );
            ASSERT_TRUE( askedLater.IsActive() );
            ASSERT_TRUE( !givenUp.IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "holds the port with a plain BSD socket" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

bool WaitForStep( const MT::CTAtomic< UInt32 >& step, UInt32 wanted );

/** As many sockets as this are opened again in one pass of the pulse thread */
static const UInt32 g_reopenedSockets = 200;

/**
 *  On the thread of a task: once the pulse thread has opened the first socket again, closes all of them
 *  from the last to the first, so that the two threads meet on one of the sockets
 */
class CCloseOnTaskThread : public CORE::CObserver
{
    public:

    CCloseOnTaskThread( CORE::PulseGeneratorPtr pulseGenerator, CUDPSocket** sockets )
        : CORE::CObserver()
        , m_step( 0 )
        , m_sockets( sockets )
    {
        typedef CORE::CTEventHandlerFunctor< CCloseOnTaskThread > TEventCallback;
        TEventCallback callback( this, &CCloseOnTaskThread::OnPulse );
        SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, callback );
    }

    virtual ~CCloseOnTaskThread()
    {
        UnsubscribeAllFromObserver();
    }

    /** The opening of this socket is what the thread of the task waits for */
    void
    WaitForOpeningOf( CUDPSocket& socket )
    {
        typedef CORE::CTEventHandlerFunctor< CCloseOnTaskThread > TEventCallback;
        TEventCallback callback( this, &CCloseOnTaskThread::OnSocketOpened );
        SubscribeTo( &socket, CUDPSocket::UDPSocketOpenedEvent, callback );
    }

    MT::CTAtomic< UInt32 > m_step;    /**< 1: wait and close, 2: opening has begun, 3: all closed */

    private:

    void OnPulse( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* )
    {
        if ( 1 != m_step.Load() && 2 != m_step.Load() )
            return;
        for ( UInt32 waited=0; waited<g_timeoutInMs && m_step.Load() < 2; ++waited )
            MT::ThreadDelay( 1 );
        for ( UInt32 i=g_reopenedSockets; i>0; --i )
            m_sockets[ i-1 ]->Close();
        m_step.Store( 3 );
    }

    void OnSocketOpened( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* )
    {
        if ( 1 == m_step.Load() )
            m_step.Store( 2 );
    }

    CUDPSocket** m_sockets;
};

/*-------------------------------------------------------------------------*/

void
TestCloseWhileReopening( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a reopen decided on before a Close() does not open the socket" )
    try
    {
        CUDPSocket socket( false );
        ASSERT_TRUE( socket.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        const UInt16 port = socket.GetPort();
        socket.Close();
        ASSERT_TRUE( socket.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, port ) ) );

        UInt32 closeRequests = 0;
        CUDPSocketReopenTestAccess::IsReopenPending( socket, closeRequests );
        socket.Close();
        CUDPSocketReopenTestAccess::Reopen( socket, closeRequests );
        ASSERT_TRUE( !socket.IsActive() );

        // one decided on after the Close() does
        CUDPSocketReopenTestAccess::IsReopenPending( socket, closeRequests );
        ASSERT_TRUE( CUDPSocketReopenTestAccess::Reopen( socket, closeRequests ) );
        ASSERT_TRUE( socket.IsActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a Close() of another thread as the pulse thread opens the socket again wins" )

        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

        try
        {
            CRpcProtocolTaskPtr task = CRpcProtocolTask::Start( "udp_batches_close_pool" );
            ASSERT_TRUE( !task.IsNULL() );
            if ( !task.IsNULL() )
            {
                // the two threads work on the same sockets at the same time, where they meet is chance
                CUDPSocket* sockets[ g_reopenedSockets ];
                int holders[ g_reopenedSockets ];
                CCloseOnTaskThread closer( task->GetPulseGenerator(), sockets );
                for ( UInt32 i=0; i<g_reopenedSockets; ++i )
                {
                    holders[ i ] = socket( AF_INET, SOCK_DGRAM, 0 );
                    struct sockaddr_in held;
                    memset( &held, 0, sizeof( held ) );
                    held.sin_family = AF_INET;
                    held.sin_addr.s_addr = CIPv4Address::Loopback.GetAddress();
                    ASSERT_TRUE( 0 == bind( holders[ i ], reinterpret_cast< const struct sockaddr* >( &held ), sizeof( held ) ) );
                    socklen_t heldSize = sizeof( held );
                    ASSERT_TRUE( 0 == getsockname( holders[ i ], reinterpret_cast< struct sockaddr* >( &held ), &heldSize ) );

                    sockets[ i ] = GUCEF_NEW CUDPSocket( false );
                    sockets[ i ]->SetAutoReOpenOnError( true );
                    ASSERT_TRUE( !sockets[ i ]->Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, ntohs( held.sin_port ) ) ) );
                }
                closer.WaitForOpeningOf( *sockets[ 0 ] );
                for ( UInt32 i=0; i<g_reopenedSockets; ++i )
                    close( holders[ i ] );

                closer.m_step.Store( 1 );
                task->GetPulseGenerator()->RequestImmediatePulseThroughDriver();
                PumpFor( 1500 );
                ASSERT_TRUE( WaitForStep( closer.m_step, 3 ) );
                PumpFor( 1200 );

                UInt32 nrLeftOpen = 0;
                for ( UInt32 i=0; i<g_reopenedSockets; ++i )
                {
                    if ( sockets[ i ]->IsActive() )
                        ++nrLeftOpen;
                    GUCEF_DELETE sockets[ i ];
                }
                ASSERT_TRUE( 0 == nrLeftOpen );

                // closed is not the end of the socket
                CUDPSocket again( false );
                ASSERT_TRUE( again.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
                again.Close();
                ASSERT_TRUE( again.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
                task->Stop();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "holds the ports with plain BSD sockets" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A pulse generator driver which pulses nothing and counts what it is asked for */
class CCountingDriver : public CORE::CIPulseGeneratorDriver
{
    public:

    MT::CTAtomic< UInt64 > requests;

    CCountingDriver( void ) : CORE::CIPulseGeneratorDriver(), requests( 0 ) {}

    virtual void RequestImmediatePulse( CORE::CPulseGenerator& ) GUCEF_VIRTUAL_OVERRIDE { requests.FetchAdd( 1 ); }
    virtual void RequestPulsesPerImmediatePulseRequest( CORE::CPulseGenerator&, const Int32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void RequestPeriodicPulses( CORE::CPulseGenerator&, const UInt32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void RequestPulseInterval( CORE::CPulseGenerator&, const UInt32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void RequestStopOfPeriodicUpdates( CORE::CPulseGenerator& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual TThreadId GetPulseDriverThreadId( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }

    bool WaitFor( UInt64 count ) const
    {
        for ( UInt32 i=0; i<1000 && requests.Load() < count; ++i )
            MT::PrecisionDelay( 1 );
        return requests.Load() >= count;
    }
};

/*-------------------------------------------------------------------------*/

void
TestPulseCompanion( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a socket and its companion both receive, and either can be destroyed first" )
    try
    {
        for ( UInt32 companionFirst=0; companionFirst<2; ++companionFirst )
        {
            CBatchReceiver* leader = GUCEF_NEW CBatchReceiver();
            CBatchReceiver* companion = GUCEF_NEW CBatchReceiver( CIPAddress::FamilyIPv6 );
            CUDPSocket sender4( false );
            CUDPSocket sender6( false );
            ASSERT_TRUE( sender4.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
            ASSERT_TRUE( sender6.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
            UInt8 data[ 8 ] = { 0 };
            leader->GetSocket().SetPulseCompanion( &companion->GetSocket() );

            ASSERT_TRUE( 8 == sender4.SendPacketTo( leader->GetAddress(), data, 8 ) );
            ASSERT_TRUE( leader->WaitFor( 1 ) );
            ASSERT_TRUE( 8 == sender6.SendPacketTo( companion->GetAddress(), data, 8 ) );
            ASSERT_TRUE( companion->WaitFor( 1 ) );

            CBatchReceiver* other = companionFirst ? leader : companion;
            CUDPSocket& sender = companionFirst ? sender4 : sender6;
            GUCEF_DELETE ( companionFirst ? companion : leader );
            ASSERT_TRUE( 8 == sender.SendPacketTo( other->GetAddress(), data, 8 ) );
            ASSERT_TRUE( other->WaitFor( 2 ) );
            GUCEF_DELETE other;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UDP: a companion which would make a circle or a chain is refused" )
    NEEDS_IPV6;
    try
    {
        CBatchReceiver a;
        CBatchReceiver b( CIPAddress::FamilyIPv6 );
        CBatchReceiver c;
        ASSERT_TRUE( !a.GetSocket().SetPulseCompanion( &a.GetSocket() ) );
        ASSERT_TRUE( a.GetSocket().SetPulseCompanion( &b.GetSocket() ) );
        ASSERT_TRUE( !b.GetSocket().SetPulseCompanion( &a.GetSocket() ) );
        ASSERT_TRUE( !b.GetSocket().SetPulseCompanion( &c.GetSocket() ) );
        ASSERT_TRUE( !c.GetSocket().SetPulseCompanion( &a.GetSocket() ) );

        CUDPSocket sender4( false );
        CUDPSocket sender6( false );
        ASSERT_TRUE( sender4.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
        ASSERT_TRUE( sender6.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) ) );
        const UInt8 data[ 8 ] = { 0 };
        ASSERT_TRUE( 8 == sender4.SendPacketTo( a.GetAddress(), data, 8 ) );
        ASSERT_TRUE( 8 == sender6.SendPacketTo( b.GetAddress(), data, 8 ) );
        ASSERT_TRUE( 8 == sender4.SendPacketTo( c.GetAddress(), data, 8 ) );
        ASSERT_TRUE( a.WaitFor( 1 ) && b.WaitFor( 1 ) && c.WaitFor( 1 ) );
        ASSERT_TRUE( a.GetSocket().SetPulseCompanion( GUCEF_NULL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "UDP: a socket whose companion is gone under the wait is waited for without it" )
    NEEDS_IPV6;
    try
    {
        CBatchReceiver leader;
        CBatchReceiver companion( CIPAddress::FamilyIPv6 );
        CUDPSocket sender( false );
        ASSERT_TRUE( sender.Open( CIPAddress::GetAny( CIPAddress::FamilyIPv4 ) ) );
        leader.GetSocket().SetPulseCompanion( &companion.GetSocket() );

        // the descriptor goes behind the back of the companion, as a close by another thread between the reading of the
        // descriptor and the wait
        int descriptor = -1;
        for ( int i=3; i<1024 && descriptor < 0; ++i )
        {
            sockaddr_in6 address;
            socklen_t size = sizeof( address );
            if ( 0 == getsockname( i, reinterpret_cast< sockaddr* >( &address ), &size ) && AF_INET6 == address.sin6_family &&
                 ntohs( address.sin6_port ) == companion.GetSocket().GetPort() )
                descriptor = i;
        }
        ASSERT_TRUE( descriptor >= 0 );
        ::close( descriptor );

        const UInt8 data[ 8 ] = { 0 };
        ASSERT_TRUE( 8 == sender.SendPacketTo( leader.GetAddress(), data, 8 ) );
        ASSERT_TRUE( leader.WaitFor( 1 ) );
        ASSERT_TRUE( leader.GetSocket().IsActive() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "UDP: a companion whose datagram another pulse took is armed again by the next pulse" )
    try
    {
        CSocketReadinessWaiterPtr waiter = CComCoreGlobal::Instance()->GetSocketReadinessWaiter();
        if ( waiter.IsNULL() || !waiter->IsAvailable() )
        {
            GUCEF_TESTFW_SKIP( "no readiness wake on this system" );
        }
        else
        {
            CCountingDriver driver;
            CORE::PulseGeneratorPtr pg = CORE::CPulseGenerator::CreateSharedObj();
            pg->SetPulseGeneratorDriver( &driver );
            {
                CUDPSocket leader( pg, false );
                CUDPSocket companion( pg, false );
                CUDPSocket sender( false );
                leader.SetUseReadinessWake( true );
                companion.SetUseReadinessWake( true );
                ASSERT_TRUE( leader.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
                ASSERT_TRUE( companion.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
                ASSERT_TRUE( sender.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
                leader.SetPulseCompanion( &companion );
                pg->ForceDirectPulse();

                // the waiter handles the readiness, another pulse has the datagram before the one it asked for comes
                const UInt64 before = driver.requests.Load();
                UInt8 data[ 8 ] = { 0 };
                ASSERT_TRUE( 8 == sender.SendPacketTo( companion.GetLocalAddress(), data, 8 ) );
                ASSERT_TRUE( driver.WaitFor( before + 1 ) );
                CUDPSocketReopenTestAccess::Read( companion );
                pg->ForceDirectPulse();

                const UInt64 armed = driver.requests.Load();
                ASSERT_TRUE( 8 == sender.SendPacketTo( companion.GetLocalAddress(), data, 8 ) );
                ASSERT_TRUE( driver.WaitFor( armed + 1 ) );
            }
            pg->SetPulseGeneratorDriver( GUCEF_NULL );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDestroyedChannel( void )
{
    GUCEF_TESTFW_TESTCASE( "UDP: a channel destroyed while it notifies its observers has no socket" )
    try
    {
        CUDPMasterSocket master( false );
        ASSERT_TRUE( master.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        CUDPSocket peer( false );
        ASSERT_TRUE( peer.Open( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4 ) ) );
        CUDPChannel* channel = master.ReserveChannelForAddress( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, peer.GetPort() ) );
        ASSERT_TRUE( GUCEF_NULL != channel );
        CChannelDestroyer destroyer( master, *channel );

        const UInt8 data[ 16 ] = { 0 };
        ASSERT_TRUE( 16 == peer.SendPacketTo( CIPAddress::GetLoopback( CIPAddress::FamilyIPv4, master.GetPort() ), data, 16 ) );
        ASSERT_TRUE( PumpUntilTrue( destroyer.m_hasRun, g_timeoutInMs ) );
        ASSERT_TRUE( destroyer.m_hadSocket );
        ASSERT_TRUE( !destroyer.m_hasSocket );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Waits for the other thread of a case to reach a step */
bool
WaitForStep( const MT::CTAtomic< UInt32 >& step, UInt32 wanted )
{
    for ( UInt32 waited=0; waited<g_timeoutInMs && step.Load() < wanted; ++waited )
        MT::ThreadDelay( 1 );
    return step.Load() >= wanted;
}

/*-------------------------------------------------------------------------*/

/** On the thread of a task: keeps a watch of an object while the test thread ends its own and destroys the object */
class CWatchOnTaskThread : public CORE::CObserver
{
    public:

    CWatchOnTaskThread( CORE::PulseGeneratorPtr pulseGenerator, CDestructionWatch::CWatchedObject& watchedObject )
        : CORE::CObserver()
        , m_step( 0 )
        , m_sawDestruction( false )
        , m_watchedObject( watchedObject )
        , m_hasRun( false )
    {
        typedef CORE::CTEventHandlerFunctor< CWatchOnTaskThread > TEventCallback;
        TEventCallback callback( this, &CWatchOnTaskThread::OnPulse );
        SubscribeTo( pulseGenerator.GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, callback );
    }

    virtual ~CWatchOnTaskThread()
    {
        UnsubscribeAllFromObserver();
    }

    MT::CTAtomic< UInt32 > m_step;    /**< 1: watching, 2: the object is destroyed, 3: done */
    bool m_sawDestruction;

    private:

    void OnPulse( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* )
    {
        if ( m_hasRun )
            return;
        m_hasRun = true;

        {
            CDestructionWatch watch( m_watchedObject );
            m_step.Store( 1 );
            WaitForStep( m_step, 2 );
            m_sawDestruction = watch.IsDestroyed();
        }
        m_step.Store( 3 );
    }

    CDestructionWatch::CWatchedObject& m_watchedObject;
    bool m_hasRun;
};

/*-------------------------------------------------------------------------*/

void
TestWatchesOfTwoThreads( void )
{
    GUCEF_TESTFW_TESTCASE( "destruction watches of two threads which end in another order than they began are all told of the destruction" )
    try
    {
        CRpcProtocolTaskPtr task = CRpcProtocolTask::Start( "udp_batches_watch_pool" );
        ASSERT_TRUE( !task.IsNULL() );
        if ( !task.IsNULL() )
        {
            CDestructionWatch::CWatchedObject watchedObject;
            {
                CWatchOnTaskThread other( task->GetPulseGenerator(), watchedObject );
                {
                    CDestructionWatch watch( watchedObject );
                    task->GetPulseGenerator()->RequestImmediatePulseThroughDriver();
                    ASSERT_TRUE( WaitForStep( other.m_step, 1 ) );
                }
                watchedObject.SignalDestruction();
                other.m_step.Store( 2 );
                ASSERT_TRUE( WaitForStep( other.m_step, 3 ) );
                ASSERT_TRUE( other.m_sawDestruction );
                task->Stop();
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestHostAndPortText( void )
{
    GUCEF_TESTFW_TESTCASE( "host and port in one string: an IPv6 address in brackets with and without a port, or bare without one" )
    NEEDS_IPV6;
    try
    {
        const CIPAddress loopback = CIPAddress::GetLoopback( CIPAddress::FamilyIPv6, 80 );
        CHostAddress address;
        ASSERT_TRUE( address.SetHostnameAndPort( "[::1]:80" ) );
        ASSERT_TRUE( address.GetFirstIPAddress() == loopback );
        ASSERT_TRUE( 80 == address.GetPortInHostByteOrder() );
        ASSERT_TRUE( "[::1]:80" == address.HostnameAndPortAsString() );

        // without a port the one there was stays
        ASSERT_TRUE( address.SetHostnameAndPort( "[::1]" ) );
        ASSERT_TRUE( address.GetFirstIPAddress() == loopback );
        ASSERT_TRUE( address.SetHostnameAndPort( "::1" ) );
        ASSERT_TRUE( address.GetFirstIPAddress() == loopback );

        CHostAddress constructed( "[2001:db8::7]:65535" );
        ASSERT_TRUE( 65535 == constructed.GetPortInHostByteOrder() );
        ASSERT_TRUE( "[2001:db8::7]:65535" == constructed.HostnameAndPortAsString() );

        CHostAddress separate( "[::1]", 80 );
        ASSERT_TRUE( "[::1]:80" == separate.HostnameAndPortAsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "host and port in one string: malformed text is refused and leaves no address" )
    try
    {
        static const char* const malformed[] = { "[::1", "[::1]80", "[::1]:", "[::1]:80x", "[::1]x", "[::1]:65536", "[]:80", "[127.0.0.1]:80",
                                                 "[localhost]:80", "a:b:c", "127.0.0.1:65536", "127.0.0.1:-1", "localhost:70000", "localhost:4294967376" };
        for ( UInt32 i=0; i<sizeof( malformed )/sizeof( malformed[ 0 ] ); ++i )
        {
            CHostAddress address( "127.0.0.1", 5 );
            const bool isAccepted = address.SetHostnameAndPort( malformed[ i ] );
            if ( isAccepted )
                GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "accepted: " << malformed[ i ] );
            ASSERT_TRUE( !isAccepted );
            ASSERT_TRUE( !address.GetFirstIPAddress().IsValid() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "host and port in one string: names and IPv4 addresses with and without a port" )
    try
    {
        CHostAddress address;
        ASSERT_TRUE( address.SetHostnameAndPort( "127.0.0.1:8080" ) );
        ASSERT_TRUE( "127.0.0.1:8080" == address.HostnameAndPortAsString() );
        ASSERT_TRUE( address.SetHostnameAndPort( "localhost:65535" ) );
        ASSERT_TRUE( "localhost:65535" == address.HostnameAndPortAsString() );
        ASSERT_TRUE( address.SetHostnameAndPort( "127.0.0.2" ) );
        ASSERT_TRUE( "127.0.0.2:65535" == address.HostnameAndPortAsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPerformance( void )
{
    GUCEF_TESTFW_LONG_PERF_TESTCASE( "udp_batch_perf: datagrams of 1200 bytes per second and their processor time" )

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

        try
        {
            MeasureSending( 1, 1000 );
            MeasureSending( 100, 1 );
            MeasureSending( 100, 10 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        #else

        GUCEF_TESTFW_SKIP( "processor time is measured on Linux only" );

        #endif

    GUCEF_TESTFW_TESTCASE_END
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

int
RunUdpSocketsInOwnNetwork( const char* resultFile )
{GUCEF_TRACE;

    int outcome = -1;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( EnterOwnNetwork() )
        outcome = CheckSocketsInOwnNetwork();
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
PerformUdpBatchesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "udp_batches" );

    TestMixedBatches();
    TestRefusedDatagrams();
    TestEmptyDatagram();
    TestFailedOpen();
    TestSendingReopens();
    TestAddressText();
    TestSendingByName();
    TestDestructionWhileOpening();
    TestSystemCallFailures();
    TestReopening();
    TestCloseWhileReopening();
    TestPulseCompanion();
    TestDestroyedChannel();
    TestWatchesOfTwoThreads();
    TestHostAndPortText();
    TestBufferSizes();
    TestNoAllocations();
    TestOwnNetwork();
    TestPerformance();
}

/*-------------------------------------------------------------------------*/
