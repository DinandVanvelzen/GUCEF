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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#include "TestDRNSimulatedJitter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#include "TestDRNSimulatedNat.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H
#include "TestDRNSimulatedNatNetwork.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

#include "TestDRNLinkMove.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

using namespace GUCEF;
using namespace DRNTEST;

typedef DRN::CDRNLinkMove TLinkMove;

/** Messages of the test link: a type and 8 bytes */
static const UInt32 MoveMessageSize = 9;
static const UInt8 MoveMsgData = 1;         /**< the time it was sent */
static const UInt8 MoveMsgChallenge = 2;
static const UInt8 MoveMsgResponse = 3;
static const UInt8 MoveMsgToken = 4;
static const UInt8 MoveMsgTokenAck = 5;
static const UInt8 MoveMsgPad = 6;
static const UInt8 MoveMsgTokenNumber = 7;  /**< of the token that follows */
static const UInt8 MoveMsgAck = 8;          /**< the newest packet that arrived */

static const UInt8 MoveLinkPacket = 0xD4;
static const UInt32 MoveLinkHeaderSize = 5;
static const UInt32 MoveLinkTagSize = 16;
static const UInt32 MoveMaxMessages = 8;
static const UInt64 MoveTickUs = 10000;
static const UInt64 MoveFrameTickUs = 16667;    /**< 60 packets a second */
static const UInt64 MoveQuietTickUs = 1000000;
static const UInt64 MoveProbeUs = 5000;         /**< an attacker that forges sends so often */
static const UInt64 MovePeerWaitUs = 10000;     /**< a side acknowledges after that at the latest */
static const UInt64 MoveStartUs = 1000000;
static const UInt32 MoveFlowAttacker = 7;

/*-------------------------------------------------------------------------*/

static void
MovePutUInt64( UInt8* to, UInt64 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<8; ++i )
        to[ i ] = (UInt8) ( value >> ( 56 - 8 * i ) );
}

/*-------------------------------------------------------------------------*/

static UInt64
MoveGetUInt64( const UInt8* from )
{GUCEF_TRACE;

    UInt64 value = 0;
    for ( UInt32 i=0; i<8; ++i )
        value = ( value << 8 ) | from[ i ];
    return value;
}

/*-------------------------------------------------------------------------*/

static DRN::CDRNEndpoint
MoveEndpoint( UInt64 address )
{GUCEF_TRACE;

    UInt32 host = CSimulatedNat::GetHost( address );
    CORE::CString text = CORE::ToString( ( host >> 24 ) & 0xFF ) + "." + CORE::ToString( ( host >> 16 ) & 0xFF ) + "." +
                         CORE::ToString( ( host >> 8 ) & 0xFF ) + "." + CORE::ToString( host & 0xFF ) + ":" +
                         CORE::ToString( (UInt32) CSimulatedNat::GetPort( address ) );
    return DRN::CDRNEndpoint( "udp", text );
}

/*-------------------------------------------------------------------------*/

static UInt64
MoveAddress( const DRN::CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    CORE::CString::StringVector parts = endpoint.GetHost().ParseElements( '.', false );
    UInt32 host = 0;
    for ( size_t i=0; i<parts.size(); ++i )
        host = ( host << 8 ) | CORE::StringToUInt32( parts[ i ] );
    return CSimulatedNat::MakeAddress( host, endpoint.GetPort() );
}

/*-------------------------------------------------------------------------*/

static void
MakeRetry( UInt8 fill, UInt8* retry )
{GUCEF_TRACE;

    memset( retry, fill, DRN::DRN_UDP_COOKIE_SIZE );
    retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
    retry[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
}

/*-------------------------------------------------------------------------*/

/** Packets that were never acknowledged: from then on nothing of this side arrives */
static void
MakeSilent( TLinkMove& connecting )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TLinkMove::MinOverduePackets; ++i )
        connecting.OnPacketSent( 1000000 + i * 100000, i );
}

/*-------------------------------------------------------------------------*/

/** Makes the cookie of a HELLO_RETRY another one per number, with the last bytes and the one before them different as well */
static void
MakeOther( UInt32 number, UInt8* retry )
{GUCEF_TRACE;

    retry[ 17 ] = (UInt8) ( 18 + number % 40 );
    memcpy( retry + 18, &number, sizeof( number ) );
}

/*-------------------------------------------------------------------------*/

/** Uses up what may be answered at once */
static void
Exhaust( TLinkMove& connecting, UInt64 now )
{GUCEF_TRACE;

    UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
    MakeRetry( 0x77, retry );
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    for ( UInt32 i=0; i<TLinkMove::MaxAnswersPerRoundTrip; ++i )
    {
        MakeOther( 1000 + i, retry );
        connecting.OnHelloRetry( now, retry, sizeof( retry ) );
        connecting.WritePathMoved( now, writer );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the next PATH_MOVED is the answer to this HELLO_RETRY */
static bool
IsAnswered( TLinkMove& connecting, UInt64 now, const UInt8* retry )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    return connecting.WritePathMoved( now, writer ) &&
           0 == memcmp( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ) + 1, retry + 1, DRN::DRN_UDP_COOKIE_SIZE - 1 );
}

/*-------------------------------------------------------------------------*/

/** Whether a link with this token still knows that a cookie came before, after another one came between */
static bool
IsKnownAfter( UInt8 tokenFill, const UInt8* retry, UInt32 between )
{GUCEF_TRACE;

    TLinkMove link;
    UInt8 token[ TLinkMove::TokenSize ];
    memset( token, tokenFill, sizeof( token ) );
    link.SetReceivedToken( 1, token );
    MakeSilent( link );

    // answered, and its place taken by the four that follow: only the record of the cookies that came is left
    UInt8 other[ DRN::DRN_UDP_COOKIE_SIZE ];
    memcpy( other, retry, sizeof( other ) );
    link.OnHelloRetry( 2000000, retry, sizeof( other ) );
    if ( !IsAnswered( link, 2000000, retry ) )
        return false;
    for ( UInt32 i=0; i<4; ++i )
    {
        MakeOther( 100 + i, other );
        link.OnHelloRetry( 2000000, other, sizeof( other ) );
    }
    MakeOther( between, other );
    link.OnHelloRetry( 2000000, other, sizeof( other ) );
    link.OnHelloRetry( 2000000, retry, sizeof( other ) );

    // the only one that came again gets one of the next two answers, one among many new ones hardly ever
    for ( UInt32 i=0; i<60; ++i )
    {
        MakeOther( 200 + i, other );
        link.OnHelloRetry( 2000000, other, sizeof( other ) );
    }
    bool first = IsAnswered( link, 2000000, retry );
    return IsAnswered( link, 2000000, retry ) || first;
}

/*-------------------------------------------------------------------------*/

/** Writes PATH_MOVED for a HELLO_RETRY and reads it back; false when there is none */
static bool
MovePathMoved( TLinkMove& connecting, UInt64 now, const UInt8* retry, UInt8* cookie, UInt8* tokenId, UInt8* tag )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    if ( !connecting.OnHelloRetry( now, retry, DRN::DRN_UDP_COOKIE_SIZE ) || !connecting.WritePathMoved( now, writer ) )
        return false;
    DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
    const UInt8* c = GUCEF_NULL;
    const UInt8* t = GUCEF_NULL;
    const UInt8* g = GUCEF_NULL;
    if ( !TLinkMove::ReadPathMoved( reader, c, t, g ) || 0 != reader.GetRemaining() )
        return false;
    memcpy( cookie, c, DRN::DRN_UDP_COOKIE_SIZE - 2 );
    memcpy( tokenId, t, TLinkMove::TokenSize );
    memcpy( tag, g, TLinkMove::TagSize );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A protected packet of the test link: header with the sequence, messages encrypted, a MAC over all */
static void
MoveProtect( const UInt8* key, UInt32 sequence, const UInt8* messages, UInt32 messagesSize, CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    UInt8 packet[ MoveLinkHeaderSize + MoveMaxMessages * MoveMessageSize + MoveLinkTagSize ];
    packet[ 0 ] = MoveLinkPacket;
    packet[ 1 ] = (UInt8) ( sequence >> 24 );
    packet[ 2 ] = (UInt8) ( sequence >> 16 );
    packet[ 3 ] = (UInt8) ( sequence >> 8 );
    packet[ 4 ] = (UInt8) sequence;
    UInt8 stream[ CORE::CHmacSha256::MacSize ];
    for ( UInt32 i=0; i<messagesSize; ++i )
    {
        if ( 0 == i % sizeof( stream ) )
        {
            UInt8 input[ 5 ];
            memcpy( input, packet + 1, 4 );
            input[ 4 ] = (UInt8) ( i / sizeof( stream ) );
            CORE::CHmacSha256::Mac( key, 32, input, sizeof( input ), stream );
        }
        packet[ MoveLinkHeaderSize + i ] = messages[ i ] ^ stream[ i % sizeof( stream ) ];
    }
    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    CORE::CHmacSha256::Mac( key + 32, 32, packet, MoveLinkHeaderSize + messagesSize, mac );
    memcpy( packet + MoveLinkHeaderSize + messagesSize, mac, MoveLinkTagSize );
    output.SetDataSize( 0 );
    output.CopyFrom( 0, MoveLinkHeaderSize + messagesSize + MoveLinkTagSize, packet );
}

/*-------------------------------------------------------------------------*/

static bool
MoveOpen( const UInt8* key, const UInt8* packet, UInt32 size, UInt32& sequence, UInt8* messages, UInt32& messagesSize )
{GUCEF_TRACE;

    if ( size < MoveLinkHeaderSize + MoveLinkTagSize || MoveLinkPacket != packet[ 0 ] )
        return false;
    messagesSize = size - MoveLinkHeaderSize - MoveLinkTagSize;
    if ( messagesSize > MoveMaxMessages * MoveMessageSize || 0 != messagesSize % MoveMessageSize )
        return false;
    UInt8 mac[ CORE::CHmacSha256::MacSize ];
    CORE::CHmacSha256::Mac( key + 32, 32, packet, MoveLinkHeaderSize + messagesSize, mac );
    if ( !CORE::CSha256::ConstantTimeEquals( mac, packet + MoveLinkHeaderSize + messagesSize, MoveLinkTagSize ) )
        return false;
    sequence = ( (UInt32) packet[ 1 ] << 24 ) | ( (UInt32) packet[ 2 ] << 16 ) | ( (UInt32) packet[ 3 ] << 8 ) | packet[ 4 ];
    UInt8 stream[ CORE::CHmacSha256::MacSize ];
    for ( UInt32 i=0; i<messagesSize; ++i )
    {
        if ( 0 == i % sizeof( stream ) )
        {
            UInt8 input[ 5 ];
            memcpy( input, packet + 1, 4 );
            input[ 4 ] = (UInt8) ( i / sizeof( stream ) );
            CORE::CHmacSha256::Mac( key, 32, input, sizeof( input ), stream );
        }
        messages[ i ] = packet[ MoveLinkHeaderSize + i ] ^ stream[ i % sizeof( stream ) ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Messages of one packet being made */
class CMoveMessages
{
    public:

    UInt8 bytes[ MoveMaxMessages * MoveMessageSize ];
    UInt32 count;

    CMoveMessages( void )
        : count( 0 )
    {GUCEF_TRACE;

        memset( bytes, 0, sizeof( bytes ) );
    }

    void Add( UInt8 type, const UInt8* value )
    {GUCEF_TRACE;

        if ( count >= MoveMaxMessages )
            return;
        bytes[ count * MoveMessageSize ] = type;
        memcpy( bytes + count * MoveMessageSize + 1, value, 8 );
        ++count;
    }

    void Add( UInt8 type, UInt64 value )
    {GUCEF_TRACE;

        UInt8 v[ 8 ];
        MovePutUInt64( v, value );
        Add( type, v );
    }

    UInt32 GetSize( void ) const
    {GUCEF_TRACE;

        return count * MoveMessageSize;
    }
};

/*-------------------------------------------------------------------------*/

/** What one side got of the data of the other: when it was sent and when it arrived */
class CMoveDelivery
{
    public:

    UInt64 sent;
    UInt64 arrived;
};

typedef GUCEF::vector< CMoveDelivery > TMoveDeliveryVector;

/*-------------------------------------------------------------------------*/

/** Bytes between the listener and an address that was not the address of a link when they went */
class CMoveAddressBytes
{
    public:

    UInt64 address;
    UInt64 received;
    UInt64 sent;
};

/*-------------------------------------------------------------------------*/

/** The listener's side of one link, as a UDP listener uses CDRNLinkMove */
class CMoveListenerLink
{
    public:

    UInt8 keyUp[ 64 ];              /**< what the client sends */
    UInt8 keyDown[ 64 ];
    UInt64 current;                 /**< 0 = no handshake yet */
    TLinkMove move;
    UInt32 sendSequence;
    GUCEF::set< UInt32 > seen;
    UInt32 newestSeen;
    UInt64 ackDue;                  /**< DRN_TIME_NEVER = nothing to acknowledge */
    UInt32 moves;
    UInt64 lastAuthenticFrom;
    TMoveDeliveryVector deliveries;
    GUCEF::vector< UInt64 > moveTimes;

    CMoveListenerLink( void )
        : current( 0 )
        , move()
        , sendSequence( 0 )
        , seen()
        , newestSeen( 0 )
        , ackDue( DRN::DRN_TIME_NEVER )
        , moves( 0 )
        , lastAuthenticFrom( 0 )
        , deliveries()
        , moveTimes()
    {GUCEF_TRACE;

        memset( keyUp, 0, sizeof( keyUp ) );
        memset( keyDown, 0, sizeof( keyDown ) );
    }
};

/*-------------------------------------------------------------------------*/

/** How a run of the network goes wrong on purpose */
class CMoveFaults
{
    public:

    bool noTag;                     /**< the listener does not check the tag: the scheme without it */
    bool singleChallenge;           /**< the listener sends no repeats */
    bool loseFirstChallenge;
    UInt64 newAddressDeafUntil;     /**< nothing protected reaches an address that is not confirmed */

    CMoveFaults( void )
        : noTag( false )
        , singleChallenge( false )
        , loseFirstChallenge( false )
        , newAddressDeafUntil( 0 )
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** A UDP listener with stateless cookies and links that can move, on a simulated network */
class CMoveListener
{
    public:

    UInt64 address;
    UInt8 cookieSecret[ 32 ];
    CMoveListenerLink links[ 2 ];
    UInt32 linkCount;
    CSimulatedBottleneck* down;
    UInt32 downFlow;
    CSimulatedRandom random;
    GUCEF::vector< CMoveAddressBytes > unconfirmed;
    UInt64 nextTick;
    UInt64 tickUs;
    UInt32 helloRetries;
    UInt32 challengesStarted;
    UInt32 tagRefused;
    UInt32 cookieRefused;
    CMoveFaults faults;
    UInt32 repeatsSent;

    CMoveListener( void )
        : address( CSimulatedNat::MakeAddress( 1, 5000 ) )
        , linkCount( 0 )
        , down( GUCEF_NULL )
        , downFlow( 0 )
        , random()
        , unconfirmed()
        , nextTick( MoveStartUs )
        , tickUs( MoveTickUs )
        , helloRetries( 0 )
        , challengesStarted( 0 )
        , tagRefused( 0 )
        , cookieRefused( 0 )
        , faults()
        , repeatsSent( 0 )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<sizeof( cookieSecret ); ++i )
            cookieSecret[ i ] = (UInt8) ( 0x5A + i );
    }

    void MakeCookie( UInt64 to, UInt32 window, UInt8* cookie ) const
    {GUCEF_TRACE;

        // window and MAC, as HELLO_RETRY has them from its third byte on
        UInt8 input[ 12 ];
        MovePutUInt64( input, to );
        input[ 8 ] = (UInt8) ( window >> 24 );
        input[ 9 ] = (UInt8) ( window >> 16 );
        input[ 10 ] = (UInt8) ( window >> 8 );
        input[ 11 ] = (UInt8) window;
        UInt8 mac[ CORE::CHmacSha256::MacSize ];
        CORE::CHmacSha256::Mac( cookieSecret, sizeof( cookieSecret ), input, sizeof( input ), mac );
        memcpy( cookie, input + 8, 4 );
        memcpy( cookie + 4, mac, DRN::DRN_UDP_COOKIE_MAC_SIZE );
    }

    bool IsCookieValid( UInt64 now, UInt64 from, const UInt8* cookie ) const
    {GUCEF_TRACE;

        UInt32 window = ( (UInt32) cookie[ 0 ] << 24 ) | ( (UInt32) cookie[ 1 ] << 16 ) | ( (UInt32) cookie[ 2 ] << 8 ) | cookie[ 3 ];
        UInt32 nowWindow = (UInt32) ( now / ( DRN::DRN_UDP_COOKIE_WINDOW_MS * 1000 ) );
        if ( window != nowWindow && window + 1 != nowWindow )
            return false;
        UInt8 expected[ DRN::DRN_UDP_COOKIE_SIZE - 2 ];
        MakeCookie( from, window, expected );
        return CORE::CSha256::ConstantTimeEquals( expected, cookie, sizeof( expected ) );
    }

    CMoveAddressBytes& GetBytes( UInt64 of )
    {GUCEF_TRACE;

        for ( size_t i=0; i<unconfirmed.size(); ++i )
            if ( unconfirmed[ i ].address == of )
                return unconfirmed[ i ];
        CMoveAddressBytes added;
        added.address = of;
        added.received = 0;
        added.sent = 0;
        unconfirmed.push_back( added );
        return unconfirmed.back();
    }

    bool IsLinkAddress( UInt64 of ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<linkCount; ++i )
            if ( links[ i ].current == of )
                return true;
        return false;
    }

    void SendRaw( UInt64 now, UInt64 to, const UInt8* data, UInt32 size, bool isRetry )
    {GUCEF_TRACE;

        if ( !isRetry && !IsLinkAddress( to ) )
            GetBytes( to ).sent += size;
        down->Send( now, downFlow, data, size, DRN::DRN_PACKETKIND_AEAD, address, to );
    }

    void SendLink( UInt64 now, CMoveListenerLink& link, UInt64 to, CMoveMessages& messages, bool pending )
    {GUCEF_TRACE;

        if ( to != link.current && now < faults.newAddressDeafUntil )
            return;
        CORE::CDynamicBuffer packet;
        MoveProtect( link.keyDown, ++link.sendSequence, messages.bytes, messages.GetSize(), packet );
        if ( pending && !link.move.TakePendingAllowance( MoveEndpoint( to ), packet.GetDataSize() ) )
            return;
        SendRaw( now, to, static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), false );
    }

    void SendHelloRetry( UInt64 now, UInt64 to )
    {GUCEF_TRACE;

        UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
        retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
        retry[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
        MakeCookie( to, (UInt32) ( now / ( DRN::DRN_UDP_COOKIE_WINDOW_MS * 1000 ) ), retry + 2 );
        ++helloRetries;
        SendRaw( now, to, retry, sizeof( retry ), true );
    }

    void IssueToken( CMoveListenerLink& link )
    {GUCEF_TRACE;

        UInt8 token[ 8 ];
        for ( UInt32 i=0; i<8; ++i )
            token[ i ] = (UInt8) random.GetNext();
        if ( link.move.IsTokenWanted() )
            link.move.SetIssuedToken( token );
    }

    /** What goes in every packet: the acknowledgement and the token that is on its way */
    void AddState( CMoveListenerLink& link, CMoveMessages& out )
    {GUCEF_TRACE;

        out.Add( MoveMsgAck, (UInt64) link.newestSeen );
        UInt32 number = 0;
        UInt8 token[ 8 ];
        if ( link.move.GetUnacknowledgedToken( number, token ) )
        {
            out.Add( MoveMsgTokenNumber, (UInt64) number );
            out.Add( MoveMsgToken, token );
        }
        link.ackDue = DRN::DRN_TIME_NEVER;
    }

    void SendBoth( UInt64 now, CMoveListenerLink& link, CMoveMessages& out )
    {GUCEF_TRACE;

        // the address stays until the new one is confirmed; the new one gets what its allowance lets through
        SendLink( now, link, link.current, out, false );
        if ( link.move.IsChallenging( now ) )
            SendLink( now, link, MoveAddress( link.move.GetPendingAddress() ), out, true );
    }

    /** The messages of an authentic packet of the link that came from 'from' */
    void OnMessages( UInt64 now, CMoveListenerLink& link, UInt64 from, const UInt8* messages, UInt32 size )
    {GUCEF_TRACE;

        link.lastAuthenticFrom = from;
        for ( UInt32 at=0; at+MoveMessageSize<=size; at+=MoveMessageSize )
        {
            UInt8 type = messages[ at ];
            const UInt8* value = messages + at + 1;
            if ( MoveMsgData == type )
            {
                CMoveDelivery delivery;
                delivery.sent = MoveGetUInt64( value );
                delivery.arrived = now;
                link.deliveries.push_back( delivery );
                if ( DRN::DRN_TIME_NEVER == link.ackDue )
                    link.ackDue = now + MovePeerWaitUs;
            }
            else
            if ( MoveMsgTokenAck == type )
            {
                link.move.OnTokenAcknowledged( (UInt32) MoveGetUInt64( value ) );
                IssueToken( link );
            }
            else
            if ( MoveMsgResponse == type )
            {
                DRN::CDRNEndpoint moved;
                if ( link.move.OnResponse( now, MoveEndpoint( from ), value, moved ) )
                {
                    link.current = MoveAddress( moved );
                    ++link.moves;
                    link.moveTimes.push_back( now );
                    IssueToken( link );
                }
            }
        }
    }

    bool OpenFor( CMoveListenerLink& link, const UInt8* data, UInt32 size, UInt8* messages, UInt32& messagesSize )
    {GUCEF_TRACE;

        UInt32 sequence = 0;
        if ( !MoveOpen( link.keyUp, data, size, sequence, messages, messagesSize ) )
            return false;
        if ( link.seen.find( sequence ) != link.seen.end() )
            return false;
        link.seen.insert( sequence );
        link.newestSeen = sequence > link.newestSeen ? sequence : link.newestSeen;
        return true;
    }

    void OnPathMoved( UInt64 now, UInt64 from, const UInt8* data, UInt32 size )
    {GUCEF_TRACE;

        DRN::CDRNWireReader reader( data, size );
        const UInt8* cookie = GUCEF_NULL;
        const UInt8* tokenId = GUCEF_NULL;
        const UInt8* tag = GUCEF_NULL;
        if ( !TLinkMove::ReadPathMoved( reader, cookie, tokenId, tag ) )
            return;
        if ( !IsCookieValid( now, from, cookie ) )
        {
            ++cookieRefused;
            SendHelloRetry( now, from );
            return;
        }
        for ( UInt32 i=0; i<linkCount; ++i )
        {
            CMoveListenerLink& link = links[ i ];
            if ( !link.move.IsIssuedToken( tokenId ) )
                continue;
            if ( !faults.noTag && !link.move.CheckPathMoved( cookie, tokenId, tag ) )
            {
                ++tagRefused;
                return;
            }
            UInt8 messages[ MoveMaxMessages * MoveMessageSize ];
            UInt32 messagesSize = 0;
            if ( !OpenFor( link, reader.GetCurrentPtr(), reader.GetRemaining(), messages, messagesSize ) )
                return;
            if ( from == link.current )
            {
                OnMessages( now, link, from, messages, messagesSize );
                return;
            }
            UInt8 challenge[ TLinkMove::ChallengeSize ];
            for ( UInt32 b=0; b<sizeof( challenge ); ++b )
                challenge[ b ] = (UInt8) random.GetNext();
            DRN::CDRNEndpoint fromEndpoint = MoveEndpoint( from );
            bool started = link.move.StartChallenge( now, MoveEndpoint( link.current ), fromEndpoint, tokenId, challenge, size );
            if ( !link.move.IsPending( now, fromEndpoint ) )
                return;
            OnMessages( now, link, from, messages, messagesSize );
            if ( started )
            {
                ++challengesStarted;
                IssueToken( link );
                CMoveMessages out;
                out.Add( MoveMsgChallenge, challenge );
                out.Add( MoveMsgData, now );
                AddState( link, out );
                if ( !faults.loseFirstChallenge )
                    SendLink( now, link, from, out, true );
            }
            return;
        }
    }

    void OnDatagram( UInt64 now, const CSimulatedPacket& packet )
    {GUCEF_TRACE;

        const UInt8* data = packet.GetData();
        UInt32 size = packet.GetSize();
        if ( 0 == size )
            return;
        if ( !IsLinkAddress( packet.from ) )
            GetBytes( packet.from ).received += size;

        if ( TLinkMove::PacketId == data[ 0 ] )
        {
            OnPathMoved( now, packet.from, data, size );
            return;
        }
        if ( MoveLinkPacket != data[ 0 ] )
            return;

        UInt8 messages[ MoveMaxMessages * MoveMessageSize ];
        UInt32 messagesSize = 0;
        DRN::CDRNEndpoint fromEndpoint = MoveEndpoint( packet.from );
        for ( UInt32 i=0; i<linkCount; ++i )
        {
            CMoveListenerLink& link = links[ i ];
            if ( 0 == link.current )
            {
                // the handshake, in short: the first packet with the keys of a link gives its address
                if ( OpenFor( link, data, size, messages, messagesSize ) )
                {
                    link.current = packet.from;
                    IssueToken( link );
                    OnMessages( now, link, packet.from, messages, messagesSize );
                    return;
                }
                continue;
            }
            if ( link.current == packet.from )
            {
                if ( OpenFor( link, data, size, messages, messagesSize ) )
                    OnMessages( now, link, packet.from, messages, messagesSize );
                return;
            }
            if ( link.move.IsPending( now, fromEndpoint ) )
            {
                if ( OpenFor( link, data, size, messages, messagesSize ) )
                {
                    link.move.OnPendingReceived( fromEndpoint, size );
                    OnMessages( now, link, packet.from, messages, messagesSize );
                }
                return;
            }
        }
        SendHelloRetry( now, packet.from );
    }

    void Pass( UInt64 now )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<linkCount; ++i )
        {
            CMoveListenerLink& link = links[ i ];
            if ( 0 == link.current )
                continue;
            DRN::CDRNEndpoint to;
            UInt8 challenge[ TLinkMove::ChallengeSize ];
            while ( link.move.TakeChallengeRepeat( now, MoveLinkHeaderSize + 5 * MoveMessageSize + MoveLinkTagSize, to, challenge ) )
            {
                if ( faults.singleChallenge )
                    continue;
                ++repeatsSent;
                CMoveMessages out;
                out.Add( MoveMsgChallenge, challenge );
                out.Add( MoveMsgData, now );
                AddState( link, out );
                SendLink( now, link, MoveAddress( to ), out, false );
            }
            if ( now >= link.ackDue && now < nextTick )
            {
                CMoveMessages out;
                AddState( link, out );
                SendBoth( now, link, out );
            }
        }
        if ( now < nextTick )
            return;
        nextTick += tickUs;
        for ( UInt32 i=0; i<linkCount; ++i )
        {
            CMoveListenerLink& link = links[ i ];
            if ( 0 == link.current )
                continue;
            CMoveMessages out;
            out.Add( MoveMsgData, now );
            AddState( link, out );
            out.Add( MoveMsgPad, (UInt64) 0 );
            SendBoth( now, link, out );
        }
    }

    UInt64 GetNextTime( void ) const
    {GUCEF_TRACE;

        UInt64 next = nextTick;
        for ( UInt32 i=0; i<linkCount; ++i )
        {
            if ( links[ i ].move.GetNextTime() < next )
                next = links[ i ].move.GetNextTime();
            if ( links[ i ].ackDue < next )
                next = links[ i ].ackDue;
        }
        return next;
    }

    private:

    CMoveListener( const CMoveListener& src );
    CMoveListener& operator=( const CMoveListener& src );
};

/*-------------------------------------------------------------------------*/

/** The connecting side of a link on a simulated network */
class CMoveClient
{
    public:

    UInt64 inside;                  /**< its own address, behind a router or not */
    UInt64 listener;
    UInt8 keyUp[ 64 ];
    UInt8 keyDown[ 64 ];
    TLinkMove move;
    UInt32 sendSequence;
    GUCEF::set< UInt32 > seen;
    CSimulatedBottleneck* up;
    UInt32 flow;
    UInt64 nextTick;
    GUCEF::vector< UInt64 > sendTimes;
    TMoveDeliveryVector deliveries;
    UInt64 tokenAck;                /**< number of a token to acknowledge, 0 = none */
    UInt64 flushAt;                 /**< a packet with acknowledgements only, DRN_TIME_NEVER = none */
    UInt64 alsoInside;              /**< an address it left and that still receives, 0 = none */
    UInt64 tickUs;
    UInt8 response[ 8 ];
    UInt32 responseRepeats;         /**< the answer goes in this many packets */
    UInt32 pathMovedSent;
    bool dropResponses;

    CMoveClient( void )
        : inside( 0 )
        , listener( 0 )
        , move()
        , sendSequence( 0 )
        , seen()
        , up( GUCEF_NULL )
        , flow( 0 )
        , nextTick( MoveStartUs )
        , sendTimes()
        , deliveries()
        , tokenAck( 0 )
        , flushAt( DRN::DRN_TIME_NEVER )
        , alsoInside( 0 )
        , tickUs( MoveTickUs )
        , responseRepeats( 0 )
        , pathMovedSent( 0 )
        , dropResponses( false )
    {GUCEF_TRACE;

        memset( keyUp, 0, sizeof( keyUp ) );
        memset( keyDown, 0, sizeof( keyDown ) );
        memset( response, 0, sizeof( response ) );
    }

    /** A protected packet; one with data wants an acknowledgement */
    void MakePacket( UInt64 now, bool withData, CORE::CDynamicBuffer& packet )
    {GUCEF_TRACE;

        CMoveMessages out;
        if ( withData )
        {
            out.Add( MoveMsgData, now );
            out.Add( MoveMsgPad, (UInt64) 0 );
            out.Add( MoveMsgPad, (UInt64) 0 );
            sendTimes.push_back( now );
        }
        if ( 0 != tokenAck )
            out.Add( MoveMsgTokenAck, tokenAck );
        tokenAck = 0;
        flushAt = DRN::DRN_TIME_NEVER;
        if ( 0 != responseRepeats && !dropResponses )
            out.Add( MoveMsgResponse, response );
        responseRepeats = 0 != responseRepeats ? responseRepeats - 1 : 0;
        MoveProtect( keyUp, ++sendSequence, out.bytes, out.GetSize(), packet );
        if ( withData )
            move.OnPacketSent( now, sendSequence );
    }

    void SendPacket( UInt64 now, bool withData = true )
    {GUCEF_TRACE;

        CORE::CDynamicBuffer packet;
        MakePacket( now, withData, packet );
        up->Send( now, flow, packet.GetConstBufferPtr(), packet.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, inside, listener );
    }

    UInt64 GetNextTime( void ) const
    {GUCEF_TRACE;

        UInt64 next = move.GetNextTime() < nextTick ? move.GetNextTime() : nextTick;
        return flushAt < next ? flushAt : next;
    }

    void Pass( UInt64 now )
    {GUCEF_TRACE;

        for (;;)
        {
            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            if ( !move.WritePathMoved( now, writer ) )
                break;
            CORE::CDynamicBuffer packet;
            MakePacket( now, true, packet );
            writer.WriteBytes( packet.GetConstBufferPtr(), packet.GetDataSize() );
            ++pathMovedSent;
            up->Send( now, flow, buffer.GetConstBufferPtr(), writer.GetOffset(), DRN::DRN_PACKETKIND_AEAD, inside, listener );
        }
        if ( now >= nextTick )
        {
            nextTick += tickUs;
            SendPacket( now );
        }
        if ( move.TakeProbeRequest( now ) )
            SendPacket( now );
        if ( now >= flushAt )
            SendPacket( now, false );
    }

    void OnDatagram( UInt64 now, const CSimulatedPacket& packet )
    {GUCEF_TRACE;

        const UInt8* data = packet.GetData();
        UInt32 size = packet.GetSize();
        if ( move.OnHelloRetry( now, data, size ) )
        {
            Pass( now );
            return;
        }
        UInt8 messages[ MoveMaxMessages * MoveMessageSize ];
        UInt32 messagesSize = 0;
        UInt32 sequence = 0;
        if ( !MoveOpen( keyDown, data, size, sequence, messages, messagesSize ) || seen.find( sequence ) != seen.end() )
            return;
        seen.insert( sequence );
        bool answer = false;
        UInt32 tokenNumber = 0;
        for ( UInt32 at=0; at+MoveMessageSize<=messagesSize; at+=MoveMessageSize )
        {
            const UInt8* value = messages + at + 1;
            if ( MoveMsgData == messages[ at ] )
            {
                CMoveDelivery delivery;
                delivery.sent = MoveGetUInt64( value );
                delivery.arrived = now;
                deliveries.push_back( delivery );
            }
            else
            if ( MoveMsgToken == messages[ at ] )
            {
                if ( move.SetReceivedToken( tokenNumber, value ) )
                {
                    tokenAck = tokenNumber;
                    flushAt = now + MovePeerWaitUs < flushAt ? now + MovePeerWaitUs : flushAt;
                }
            }
            else
            if ( MoveMsgTokenNumber == messages[ at ] )
            {
                tokenNumber = (UInt32) MoveGetUInt64( value );
            }
            else
            if ( MoveMsgAck == messages[ at ] )
            {
                move.OnPacketAcknowledged( now, (UInt32) MoveGetUInt64( value ) );
            }
            else
            if ( MoveMsgChallenge == messages[ at ] )
            {
                memcpy( response, value, 8 );
                responseRepeats = 3;
                answer = true;
            }
        }
        if ( answer )
            SendPacket( now );
    }

    private:

    CMoveClient( const CMoveClient& src );
    CMoveClient& operator=( const CMoveClient& src );
};

/*-------------------------------------------------------------------------*/

/** What an observer on the path saw of a PATH_MOVED */
class CMoveSighting
{
    public:

    UInt64 tokenId;
    UInt64 from;
};

/**
 *  Somebody on the path from the clients to the listener who sees every datagram, copies them and sends them from its own
 *  addresses over a faster path, replays them later, and sends PATH_MOVED of its own
 */
class CMoveAttacker : public CSimulatedPacketFilter
{
    public:

    class CCopy
    {
        public:
        CORE::CDynamicBuffer data;
        UInt64 from;
        UInt64 at;
    };

    bool active;
    UInt64 activeFrom;              /**< after the handshake, which the test does not model */
    bool copyWithOwnCookie;
    bool copyAsIs;
    bool copyLinkPackets;
    bool replayLater;
    bool forgeRandom;
    bool forgeRetries;              /**< sends the client HELLO_RETRY with cookies it made up, in the name of the listener */
    bool relay;                     /**< passes everything on, so that its address looks like the new one of the client */
    CSimulatedBottleneck* down;
    UInt64 lastClientFrom;
    bool forgeFromId;               /**< takes the token id for the token and makes a PATH_MOVED of its own with it */
    UInt64 address;
    UInt64 listener;
    UInt8 cookie[ DRN::DRN_UDP_COOKIE_SIZE - 2 ];
    bool haveCookie;
    GUCEF::vector< CCopy > recorded;
    GUCEF::vector< CCopy > queue;
    GUCEF::vector< CMoveSighting > sightings;
    UInt64 bytesFromListener;
    UInt64 retriesFromListener;
    UInt64 otherFromListener;
    UInt64 bytesSent;
    CSimulatedRandom random;
    UInt64 nextProbe;
    UInt64 probeUs;                 /**< how often it forges */
    UInt32 retryCookies;            /**< how many different cookies it forges in turn, 0 = a new one each time */
    UInt32 nextRetry;

    CMoveAttacker( void )
        : active( false )
        , activeFrom( MoveStartUs + 200000 )
        , copyWithOwnCookie( false )
        , copyAsIs( false )
        , copyLinkPackets( false )
        , replayLater( false )
        , forgeRandom( false )
        , forgeRetries( false )
        , relay( false )
        , down( GUCEF_NULL )
        , lastClientFrom( 0 )
        , forgeFromId( false )
        , address( CSimulatedNat::MakeAddress( 50, 6000 ) )
        , listener( 0 )
        , haveCookie( false )
        , recorded()
        , queue()
        , sightings()
        , bytesFromListener( 0 )
        , retriesFromListener( 0 )
        , otherFromListener( 0 )
        , bytesSent( 0 )
        , random()
        , nextProbe( MoveStartUs + 200000 )
        , probeUs( MoveProbeUs )
        , retryCookies( 0 )
        , nextRetry( 0 )
    {GUCEF_TRACE;

        memset( cookie, 0, sizeof( cookie ) );
    }

    void Queue( UInt64 at, const UInt8* data, UInt32 size, UInt64 from )
    {GUCEF_TRACE;

        CCopy copy;
        copy.data.CopyFrom( 0, size, data );
        copy.from = from;
        copy.at = at;
        queue.push_back( copy );
    }

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( MoveFlowAttacker == packet.flow || 0 == packet.GetSize() )
            return true;
        const UInt8* data = packet.GetData();
        UInt32 size = packet.GetSize();
        if ( TLinkMove::PacketId == data[ 0 ] && size > 2 + 20 + 8 )
        {
            CMoveSighting sighting;
            sighting.tokenId = MoveGetUInt64( data + 2 + 20 );
            sighting.from = packet.from;
            sightings.push_back( sighting );
        }
        lastClientFrom = packet.from;
        if ( !active || now < activeFrom )
            return true;
        if ( TLinkMove::PacketId == data[ 0 ] )
        {
            if ( copyAsIs )
                Queue( now, data, size, address );
            if ( forgeFromId && haveCookie && size > 2 + 20 + 8 + 16 )
            {
                TLinkMove guess;
                guess.SetReceivedToken( 1, data + 2 + 20 );
                MakeSilent( guess );
                UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
                retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
                retry[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
                memcpy( retry + 2, cookie, sizeof( cookie ) );
                CORE::CDynamicBuffer forged;
                DRN::CDRNWireWriter writer( forged );
                if ( guess.OnHelloRetry( 100000000, retry, sizeof( retry ) ) && guess.WritePathMoved( 100000000, writer ) )
                {
                    writer.WriteBytes( data + 2 + 20 + 8 + 16, size - ( 2 + 20 + 8 + 16 ) );
                    Queue( now, static_cast< const UInt8* >( forged.GetConstBufferPtr() ), writer.GetOffset(), address );
                }
            }
            if ( copyWithOwnCookie && haveCookie && size > 2 + sizeof( cookie ) )
            {
                CORE::CDynamicBuffer changed;
                changed.CopyFrom( 0, size, data );
                memcpy( static_cast< UInt8* >( changed.GetBufferPtr() ) + 2, cookie, sizeof( cookie ) );
                Queue( now, static_cast< const UInt8* >( changed.GetConstBufferPtr() ), size, address );
            }
        }
        else
        if ( copyLinkPackets )
        {
            Queue( now, data, size, address );
        }
        if ( replayLater && recorded.size() < 400 )
        {
            CCopy copy;
            copy.data.CopyFrom( 0, size, data );
            copy.from = packet.from;
            copy.at = now;
            recorded.push_back( copy );
        }
        return true;
    }

    void OnDatagram( UInt64 now, const CSimulatedPacket& packet )
    {GUCEF_TRACE;

        bytesFromListener += packet.GetSize();
        if ( relay )
        {
            // on to the client, with the address of the listener as the source
            CORE::CDynamicBuffer passed;
            passed.CopyFrom( 0, packet.GetSize(), packet.GetData() );
            down->Send( now, MoveFlowAttacker, passed.GetConstBufferPtr(), passed.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, listener, lastClientFrom );
        }
        if ( DRN::DRN_UDP_COOKIE_SIZE == packet.GetSize() && DRN::DRN_UDP_HELLO_RETRY == packet.GetData()[ 0 ] )
        {
            if ( packet.to == address )
            {
                memcpy( cookie, packet.GetData() + 2, sizeof( cookie ) );
                haveCookie = true;
            }
            ++retriesFromListener;
            return;
        }
        ++otherFromListener;
    }

    /** Sends what is due on the attacker's own path */
    void Pass( UInt64 now, CSimulatedBottleneck& line )
    {GUCEF_TRACE;

        if ( !active || now < activeFrom )
            return;
        if ( now >= nextProbe )
        {
            // a packet of its own, to get a cookie for its address
            UInt8 probe[ 40 ];
            memset( probe, 0x33, sizeof( probe ) );
            probe[ 0 ] = MoveLinkPacket;
            line.Send( now, MoveFlowAttacker, probe, sizeof( probe ), DRN::DRN_PACKETKIND_AEAD, address, listener );
            bytesSent += sizeof( probe );
            if ( forgeRandom && haveCookie )
            {
                // a PATH_MOVED with its own cookie and a token id and tag it made up
                UInt8 forged[ 2 + 20 + 8 + 16 + 40 ];
                forged[ 0 ] = TLinkMove::PacketId;
                forged[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
                memcpy( forged + 2, cookie, sizeof( cookie ) );
                for ( UInt32 i=2+20; i<sizeof( forged ); ++i )
                    forged[ i ] = (UInt8) random.GetNext();
                forged[ 2 + 20 + 8 + 16 ] = MoveLinkPacket;
                line.Send( now, MoveFlowAttacker, forged, sizeof( forged ), DRN::DRN_PACKETKIND_AEAD, address, listener );
                bytesSent += sizeof( forged );
            }
            if ( forgeRetries && 0 != lastClientFrom )
            {
                UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
                for ( UInt32 i=2; i<sizeof( retry ); ++i )
                    retry[ i ] = 0 == retryCookies ? (UInt8) random.GetNext() : (UInt8) ( ( nextRetry % retryCookies + 1 ) * 37 + i );
                ++nextRetry;
                retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
                retry[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
                down->Send( now, MoveFlowAttacker, retry, sizeof( retry ), DRN::DRN_PACKETKIND_AEAD, listener, lastClientFrom );
            }
            nextProbe = now + ( forgeRandom || forgeRetries ? probeUs : 2000000 );
        }
        for ( size_t i=0; i<queue.size(); ++i )
        {
            line.Send( now, MoveFlowAttacker, queue[ i ].data.GetConstBufferPtr(), queue[ i ].data.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, queue[ i ].from, listener );
            bytesSent += queue[ i ].data.GetDataSize();
        }
        queue.clear();
    }

    /** Everything it saw, again, from where it came and from its own address */
    void Replay( UInt64 now, CSimulatedBottleneck& line )
    {GUCEF_TRACE;

        for ( size_t i=0; i<recorded.size(); ++i )
        {
            line.Send( now, MoveFlowAttacker, recorded[ i ].data.GetConstBufferPtr(), recorded[ i ].data.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, recorded[ i ].from, listener );
            line.Send( now, MoveFlowAttacker, recorded[ i ].data.GetConstBufferPtr(), recorded[ i ].data.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, address, listener );
            bytesSent += 2 * recorded[ i ].data.GetDataSize();
        }
    }
};

/*-------------------------------------------------------------------------*/

/** A change of the address of a client */
class CMoveChange
{
    public:

    UInt64 at;
    UInt32 client;
    UInt64 newInside;               /**< 0 = the router rebinds */
};

/** Somebody who sees every HELLO_RETRY for a client and has forged ones arrive directly before or after it */
class CMoveAim
{
    public:

    bool active;
    bool before;
    UInt32 perSecond;               /**< what it sends at most, 0 = one for each real one */
    UInt32 repeated;                /**< one in so many is a cookie it sent before, 0 = none */
    UInt32 sent;
    UInt64 since;

    CMoveAim( void )
        : active( false )
        , before( false )
        , perSecond( 0 )
        , repeated( 0 )
        , sent( 0 )
        , since( 0 )
    {GUCEF_TRACE;

    }

    /** The first time 8 cookies twice each, then others that differ from the real one in the last 4 bytes only */
    void Forge( UInt64 now, const UInt8* real, CMoveClient& client )
    {GUCEF_TRACE;

        UInt8 forged[ DRN::DRN_UDP_COOKIE_SIZE ];
        memcpy( forged, real, sizeof( forged ) );
        if ( 0 == sent )
        {
            since = now;
            for ( UInt32 i=0; i<16; ++i )
                Send( now, i % 8, forged, client );
        }
        UInt64 count = 0 == perSecond ? 1 : ( now - since ) * perSecond / 1000000;
        since = 0 == perSecond ? now : since + count * 1000000 / perSecond;
        for ( UInt64 i=0; i<count; ++i )
            Send( now, 0 != repeated && 0 == sent % repeated ? sent / repeated % 8 : 1000 + sent, forged, client );
    }

    private:

    void Send( UInt64 now, UInt32 number, UInt8* forged, CMoveClient& client )
    {GUCEF_TRACE;

        memcpy( forged + DRN::DRN_UDP_COOKIE_SIZE - 4, &number, sizeof( number ) );
        ++sent;
        if ( client.move.OnHelloRetry( now, forged, DRN::DRN_UDP_COOKIE_SIZE ) )
            client.Pass( now );
    }
};

/*-------------------------------------------------------------------------*/

/** Listener, clients, routers, lines and an attacker in simulated time */
class CMoveRun
{
    public:

    CSimulatedBottleneck upLine;
    CSimulatedBottleneck downLine;
    CSimulatedNatNetwork network;
    CSimulatedNat nat;              /**< public host 100, inside 10 to 13 */
    CSimulatedJitter jitter;
    CSimulatedJitter jitterDown;    /**< tokens overtake each other as well */
    CMoveListener listener;
    CMoveClient clients[ 2 ];
    UInt32 clientCount;
    CMoveAttacker attacker;
    CMoveAim aim;
    UInt64 passUs;                  /**< everything happens at multiples of that time, 0 = when it is due */
    GUCEF::vector< CMoveChange > changes;
    UInt32 nextChange;
    UInt64 now;
    UInt64 oneWayUs;
    UInt64 replayAt;
    UInt32 overdue;                 /**< times that something stayed due */
    Float64 timeFactor;             /**< the round trip a client believes in, as a multiple of the real one */
    bool quiet;                     /**< data once a second */
    UInt64 minSilenceUs;
    UInt64 busyTickUs;              /**< time between packets when it is not quiet */

    CMoveRun( void )
        : clientCount( 1 )
        , passUs( 0 )
        , nextChange( 0 )
        , now( MoveStartUs )
        , oneWayUs( 20000 )
        , replayAt( 0 )
        , overdue( 0 )
        , timeFactor( 1.0 )
        , quiet( false )
        , minSilenceUs( TLinkMove::DefaultMinSilenceUs )
        , busyTickUs( MoveTickUs )
    {GUCEF_TRACE;

        nat.SetPublicHost( 100 );
        for ( UInt32 h=10; h<14; ++h )
            nat.AddInsideHost( h );
        network.AddNat( nat );
    }

    /** Before the run: the lines, the keys and the first packets */
    void Setup( UInt32 seed, UInt64 oneWay, Float64 loss, UInt32 jitterUs )
    {GUCEF_TRACE;

        oneWayUs = oneWay;
        upLine.SetSeed( seed * 3 + 1 );
        downLine.SetSeed( seed * 3 + 2 );
        upLine.Configure( 0, 1000, 0, loss );
        downLine.Configure( 0, (UInt32) oneWay, 0, loss );
        upLine.AddFilter( network );
        downLine.AddFilter( network );
        if ( 0 != jitterUs )
        {
            jitter.SetSeed( seed * 3 + 3 );
            jitter.Configure( jitterUs, false );
            upLine.AddFilter( jitter );
            jitterDown.SetSeed( seed * 3 + 4 );
            jitterDown.Configure( jitterUs, false );
            downLine.AddFilter( jitterDown );
        }
        upLine.AddFilter( attacker );
        listener.random.Seed( seed * 7 + 5 );
        listener.down = &downLine;
        listener.linkCount = clientCount;
        listener.tickUs = quiet ? MoveQuietTickUs : busyTickUs;
        attacker.listener = listener.address;
        attacker.down = &downLine;
        attacker.random.Seed( seed * 11 + 3 );
        for ( UInt32 c=0; c<clientCount; ++c )
        {
            CMoveClient& client = clients[ c ];
            client.flow = c;
            client.up = &upLine;
            client.move.SetPathTimes( (UInt64) ( timeFactor * 2.0 * (Float64) oneWay ), 2000 + 2 * jitterUs, MovePeerWaitUs + 2 * passUs );
            client.move.SetMinSilence( minSilenceUs );
            client.listener = listener.address;
            if ( 0 == client.inside )
                client.inside = CSimulatedNat::MakeAddress( 10 + c, 7000 );
            for ( UInt32 i=0; i<64; ++i )
            {
                client.keyUp[ i ] = (UInt8) ( seed + 31 * c + i );
                client.keyDown[ i ] = (UInt8) ( seed * 5 + 17 * c + i + 1 );
            }
            memcpy( listener.links[ c ].keyUp, client.keyUp, 64 );
            memcpy( listener.links[ c ].keyDown, client.keyDown, 64 );
            upLine.SetAccessLine( c, 0, (UInt32) ( oneWay - 1000 ), 0 );
            client.nextTick = MoveStartUs + c * 3000;
            client.tickUs = quiet ? MoveQuietTickUs : busyTickUs;
        }
    }

    void AddChange( UInt64 at, UInt32 client, UInt64 newInside )
    {GUCEF_TRACE;

        CMoveChange change;
        change.at = at;
        change.client = client;
        change.newInside = newInside;
        changes.push_back( change );
        if ( 0 == newInside )
            nat.AddRebind( at );
    }

    UInt64 GetNextTime( void ) const
    {GUCEF_TRACE;

        UInt64 next = upLine.GetNextTime();
        if ( downLine.GetNextTime() < next )
            next = downLine.GetNextTime();
        if ( listener.GetNextTime() < next )
            next = listener.GetNextTime();
        for ( UInt32 c=0; c<clientCount; ++c )
            if ( clients[ c ].GetNextTime() < next )
                next = clients[ c ].GetNextTime();
        if ( nextChange < changes.size() && changes[ nextChange ].at < next )
            next = changes[ nextChange ].at;
        if ( 0 != replayAt && replayAt < next )
            next = replayAt;
        if ( attacker.active && !attacker.queue.empty() )
            next = now;
        if ( attacker.active && attacker.nextProbe < next )
            next = attacker.nextProbe;
        return next;
    }

    void RunUntil( UInt64 end )
    {GUCEF_TRACE;

        UInt32 standing = 0;
        while ( now < end )
        {
            // something that stays due without being done does not stop the time
            UInt64 next = GetNextTime();
            standing = next > now ? 0 : standing + 1;
            if ( standing > 1000 )
            {
                ++overdue;
                next = now + 1000;
            }
            if ( 0 != passUs && next > now )
                next = ( next + passUs - 1 ) / passUs * passUs;
            if ( next > end )
                next = end;
            if ( next > now )
                now = next;
            for ( ; nextChange < changes.size() && changes[ nextChange ].at <= now; ++nextChange )
                if ( 0 != changes[ nextChange ].newInside )
                    clients[ changes[ nextChange ].client ].inside = changes[ nextChange ].newInside;
            const CSimulatedPacket* packet = GUCEF_NULL;
            while ( GUCEF_NULL != ( packet = upLine.Receive( now ) ) )
                if ( packet->to == listener.address )
                    listener.OnDatagram( now, *packet );
            while ( GUCEF_NULL != ( packet = downLine.Receive( now ) ) )
            {
                if ( CSimulatedNat::GetHost( packet->to ) == CSimulatedNat::GetHost( attacker.address ) )
                {
                    attacker.OnDatagram( now, *packet );
                    continue;
                }
                for ( UInt32 c=0; c<clientCount; ++c )
                {
                    if ( clients[ c ].inside != packet->to && clients[ c ].alsoInside != packet->to )
                        continue;
                    bool isRetry = aim.active && DRN::DRN_UDP_COOKIE_SIZE == packet->GetSize() && DRN::DRN_UDP_HELLO_RETRY == packet->GetData()[ 0 ];
                    if ( isRetry && aim.before )
                        aim.Forge( now, packet->GetData(), clients[ c ] );
                    clients[ c ].OnDatagram( now, *packet );
                    if ( isRetry && !aim.before )
                        aim.Forge( now, packet->GetData(), clients[ c ] );
                }
            }
            listener.Pass( now );
            for ( UInt32 c=0; c<clientCount; ++c )
                clients[ c ].Pass( now );
            attacker.Pass( now, upLine );
            if ( 0 != replayAt && now >= replayAt )
            {
                attacker.Replay( now, upLine );
                replayAt = 0;
            }
        }
    }

    /**
     *  How long after a change both directions carry data again, from the first packet the client sent after it:
     *  DRN_TIME_NEVER = not within the run
     */
    UInt64 GetContinueTime( UInt32 c, UInt64 change, UInt64& fromChange ) const
    {GUCEF_TRACE;

        const CMoveClient& client = clients[ c ];
        UInt64 firstSend = DRN::DRN_TIME_NEVER;
        for ( size_t i=0; i<client.sendTimes.size(); ++i )
            if ( client.sendTimes[ i ] >= change && client.sendTimes[ i ] < firstSend )
                firstSend = client.sendTimes[ i ];
        UInt64 upArrival = DRN::DRN_TIME_NEVER;
        const TMoveDeliveryVector& ups = listener.links[ c ].deliveries;
        for ( size_t i=0; i<ups.size(); ++i )
            if ( ups[ i ].sent >= change && ups[ i ].arrived < upArrival )
                upArrival = ups[ i ].arrived;
        UInt64 downArrival = DRN::DRN_TIME_NEVER;
        for ( size_t i=0; i<client.deliveries.size(); ++i )
            if ( client.deliveries[ i ].sent >= change && client.deliveries[ i ].arrived < downArrival )
                downArrival = client.deliveries[ i ].arrived;
        if ( DRN::DRN_TIME_NEVER == firstSend || DRN::DRN_TIME_NEVER == upArrival || DRN::DRN_TIME_NEVER == downArrival )
            return DRN::DRN_TIME_NEVER;
        UInt64 last = upArrival > downArrival ? upArrival : downArrival;
        fromChange = last - change;
        return last - firstSend;
    }

    /** Whether data went both ways in the last part of the run */
    bool IsFlowing( UInt32 c, UInt64 since ) const
    {GUCEF_TRACE;

        const TMoveDeliveryVector& ups = listener.links[ c ].deliveries;
        const TMoveDeliveryVector& downs = clients[ c ].deliveries;
        return !ups.empty() && ups.back().arrived >= since && !downs.empty() && downs.back().arrived >= since;
    }

    /** Nothing went to an address that was not confirmed beyond three times what came from it */
    bool IsAmplificationKept( void ) const
    {GUCEF_TRACE;

        for ( size_t i=0; i<listener.unconfirmed.size(); ++i )
            if ( listener.unconfirmed[ i ].sent > TLinkMove::MaxAmplification * listener.unconfirmed[ i ].received )
                return false;
        return true;
    }

    /** No token id was seen from two addresses */
    UInt32 CountLinkedAddresses( void ) const
    {GUCEF_TRACE;

        UInt32 linked = 0;
        const GUCEF::vector< CMoveSighting >& seen = attacker.sightings;
        for ( size_t i=0; i<seen.size(); ++i )
            for ( size_t j=i+1; j<seen.size(); ++j )
                if ( seen[ i ].tokenId == seen[ j ].tokenId && seen[ i ].from != seen[ j ].from )
                {
                    ++linked;
                    break;
                }
        return linked;
    }

    private:

    CMoveRun( const CMoveRun& src );
    CMoveRun& operator=( const CMoveRun& src );
};

/*-------------------------------------------------------------------------*/

/** Figures of many runs */
class CMoveFigures
{
    public:

    UInt32 runs;
    UInt32 changes;
    UInt32 late;
    UInt32 stuck;
    UInt64 worstRoundTrips100;      /**< in hundredths of a round trip */
    UInt64 worstMs;
    UInt64 worstFromSendMs;         /**< from the first packet after the change */
    UInt64 sumUs;

    CMoveFigures( void )
        : runs( 0 )
        , changes( 0 )
        , late( 0 )
        , stuck( 0 )
        , worstRoundTrips100( 0 )
        , worstMs( 0 )
        , worstFromSendMs( 0 )
        , sumUs( 0 )
    {GUCEF_TRACE;

    }

    void Add( UInt64 continueUs, UInt64 fromChangeUs, UInt64 roundTripUs, UInt64 boundUs, UInt64 boundFromChangeUs )
    {GUCEF_TRACE;

        ++changes;
        if ( DRN::DRN_TIME_NEVER == continueUs )
        {
            ++stuck;
            return;
        }
        UInt64 trips = continueUs * 100 / roundTripUs;
        worstRoundTrips100 = trips > worstRoundTrips100 ? trips : worstRoundTrips100;
        worstMs = fromChangeUs / 1000 > worstMs ? fromChangeUs / 1000 : worstMs;
        worstFromSendMs = continueUs / 1000 > worstFromSendMs ? continueUs / 1000 : worstFromSendMs;
        sumUs += fromChangeUs;
        if ( continueUs > boundUs || fromChangeUs > boundFromChangeUs )
            ++late;
    }

    void Log( const char* what ) const
    {GUCEF_TRACE;

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: " << what << ": " << runs << " runs, " << changes << " changes, " << late << " late, " << stuck << " stuck, worst " <<
                   worstRoundTrips100 << " % of a round trip and " << worstFromSendMs << " ms from the first packet, " << worstMs << " ms after the change, mean " << ( 0 == changes ? 0 : sumUs / changes / 1000 ) << " ms" );
    }
};

/*-------------------------------------------------------------------------*/

static TSimulatedNatBehaviour
MoveBehaviour( UInt32 value )
{GUCEF_TRACE;

    return 0 == value ? SIMNAT_ENDPOINT_INDEPENDENT : 1 == value ? SIMNAT_ADDRESS_DEPENDENT : SIMNAT_ADDRESS_AND_PORT_DEPENDENT;
}

/*-------------------------------------------------------------------------*/

/** How long a move may take from the first packet after the change, when nothing is lost */
static UInt64
MoveBound( UInt64 roundTrip, bool quiet, Float64 factor )
{GUCEF_TRACE;

    // a client that believes in a longer round trip waits for that one
    UInt64 longer = factor > 1.0 ? (UInt64) ( ( factor - 1.0 ) * (Float64) roundTrip ) : 0;
    return ( quiet ? roundTrip * 7 / 2 : roundTrip * 2 ) + longer + 250000;
}

/*-------------------------------------------------------------------------*/

/** A run with one or two clients behind a rebinding router, no loss; adds what it measured */
static bool
MoveRunRebinds( UInt32 seed, bool withAttacker, bool twoClients, CMoveFigures& figures, CMoveFaults faults = CMoveFaults(), bool networkChanges = true )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    CMoveRun run;
    run.clientCount = twoClients ? 2 : 1;
    run.nat.SetBehaviour( MoveBehaviour( random.GetBelow( 3 ) ), MoveBehaviour( random.GetBelow( 3 ) ) );
    UInt64 oneWay = 5000 + random.GetBelow( 45000 );
    run.listener.faults = faults;
    for ( UInt32 c=0; c<run.clientCount; ++c )
        run.listener.links[ c ].move.SetRepeatInterval( 3 * 2 * oneWay );
    if ( withAttacker )
    {
        run.attacker.active = true;
        run.attacker.copyWithOwnCookie = true;
        run.attacker.copyAsIs = true;
        run.attacker.forgeFromId = true;
        run.attacker.copyLinkPackets = 0 == random.GetBelow( 2 );
        run.attacker.forgeRandom = 0 == random.GetBelow( 4 );
    }
    run.Setup( seed, oneWay, 0.0, 0 );

    // changes apart by more than a move takes
    UInt64 at = MoveStartUs + 300000 + random.GetBelow( 200000 );
    UInt32 count = 1 + random.GetBelow( 3 );
    GUCEF::vector< UInt64 > times;
    UInt32 switches = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        // one client also changes network, to the other inside address and back to the first, whose address it gets again
        bool other = !twoClients && networkChanges && 0 == random.GetBelow( 2 );
        run.AddChange( at, 0, other ? CSimulatedNat::MakeAddress( 0 == switches % 2 ? 11 : 10, 7000 ) : 0 );
        switches += other ? 1 : 0;
        if ( twoClients )
            run.AddChange( at, 1, 0 );
        times.push_back( at );
        at += 300000 + random.GetBelow( 400000 );
    }
    UInt64 end = at + 300000;
    run.RunUntil( end );

    bool good = true;
    UInt64 roundTrip = 2 * oneWay;
    for ( UInt32 c=0; c<run.clientCount; ++c )
    {
        for ( size_t i=0; i<times.size(); ++i )
        {
            UInt64 fromChange = 0;
            UInt64 continueUs = run.GetContinueTime( c, times[ i ], fromChange );
            figures.Add( continueUs, fromChange, roundTrip, MoveBound( roundTrip, false, 1.0 ), 2 * roundTrip + 250000 );
            if ( DRN::DRN_TIME_NEVER == continueUs || continueUs > MoveBound( roundTrip, false, 1.0 ) || fromChange > 2 * roundTrip + 250000 )
                good = false;
        }
        const CMoveListenerLink& link = run.listener.links[ c ];
        good = good && link.moves == count && link.current == link.lastAuthenticFrom && 100 == CSimulatedNat::GetHost( link.current );
        good = good && run.IsFlowing( c, end - 50000 );
    }
    if ( twoClients && run.listener.links[ 0 ].current == run.listener.links[ 1 ].current )
        good = false;
    good = good && 0 == run.overdue && run.IsAmplificationKept() && 0 == run.CountLinkedAddresses();
    if ( withAttacker )
        good = good && 0 == run.attacker.otherFromListener && run.attacker.bytesFromListener <= run.attacker.bytesSent;
    ++figures.runs;
    return good;
}

/*-------------------------------------------------------------------------*/

/** One change of network without loss: with a dead or a living way down, on a busy or a quiet link; adds what it measured */
static bool
MoveRunChange( UInt32 seed, bool quiet, bool livingDown, bool forgedRetries, Float64 factor, UInt64 oneWay, CMoveFigures& figures, UInt64 probeUs = MoveProbeUs, UInt32 retryCookies = 0, UInt64 passUs = 0 )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    CMoveRun run;
    run.busyTickUs = MoveFrameTickUs;
    run.quiet = quiet;
    run.timeFactor = factor;
    run.attacker.active = forgedRetries;
    run.attacker.forgeRetries = forgedRetries;
    run.attacker.probeUs = probeUs;
    run.attacker.retryCookies = retryCookies;
    run.passUs = passUs;
    run.listener.links[ 0 ].move.SetRepeatInterval( 3 * 2 * oneWay );
    run.Setup( seed, oneWay, 0.0, 0 );
    if ( livingDown )
        run.clients[ 0 ].alsoInside = run.clients[ 0 ].inside;

    UInt64 at = MoveStartUs + 2300000 + random.GetBelow( 500000 );
    run.AddChange( at, 0, CSimulatedNat::MakeAddress( 11, 7000 ) );
    run.RunUntil( at );
    bool good = 0 == run.clients[ 0 ].pathMovedSent;
    run.RunUntil( at + 4000000 );

    UInt64 roundTrip = 2 * oneWay;
    // each of the steps waits for a pass: the first packet, HELLO_RETRY, the evidence, PATH_MOVED and the challenge
    UInt64 bound = MoveBound( roundTrip, quiet, factor ) + 5 * passUs;
    UInt64 fromChange = 0;
    UInt64 continueUs = run.GetContinueTime( 0, at, fromChange );
    figures.Add( continueUs, fromChange, roundTrip, bound, DRN::DRN_TIME_NEVER - 1 );
    // as long as the client believes that it moved, however many are forged
    good = good && DRN::DRN_TIME_NEVER != continueUs && run.clients[ 0 ].pathMovedSent <= TLinkMove::MaxAnswersPerRoundTrip * ( 3 + fromChange / roundTrip );
    ++figures.runs;
    const CMoveListenerLink& link = run.listener.links[ 0 ];
    return good && continueUs <= bound && 1 == link.moves && link.current == link.lastAuthenticFrom &&
           link.moveTimes[ 0 ] <= at + fromChange + 2 * roundTrip + bound && run.IsFlowing( 0, run.now - 1200000 ) && run.IsAmplificationKept() && 0 == run.overdue;
}

/*-------------------------------------------------------------------------*/

/** How long a move takes while somebody forges HELLO_RETRY at the worst moments, 10 seconds = it did not move */
static UInt64
MoveRunAimed( UInt32 seed, bool quiet, UInt64 oneWay, bool before, UInt32 perSecond, UInt32 repeated )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    CMoveRun run;
    run.quiet = quiet;
    run.busyTickUs = MoveFrameTickUs;
    run.aim.active = true;
    run.aim.before = before;
    run.aim.perSecond = perSecond;
    run.aim.repeated = repeated;
    run.Setup( seed, oneWay, 0.0, 0 );
    UInt64 at = MoveStartUs + 2300000 + random.GetBelow( 500000 );
    run.AddChange( at, 0, CSimulatedNat::MakeAddress( 11, 7000 ) );
    const CMoveListenerLink& link = run.listener.links[ 0 ];
    while ( 0 == link.moves && run.now < at + 10000000 )
        run.RunUntil( run.now + 50000 );
    return 0 != link.moves ? link.moveTimes[ 0 ] - at : 10000000;
}

/*-------------------------------------------------------------------------*/

/** What goes wrong on a line while the address stays */
class CMoveWeather
{
    public:

    Float64 loss;
    UInt64 burstUs;                 /**< once a second one of the lines loses everything for that long */
    UInt64 spikeUs;                 /**< every 10 seconds one of the lines holds everything back for that long */

    CMoveWeather( Float64 lossRate, UInt64 burst, UInt64 spike )
        : loss( lossRate )
        , burstUs( burst )
        , spikeUs( spike )
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** Whether somebody who passes everything on and forges retries gets the link of a client that keeps its address */
static bool
MoveRunRelay( UInt32 seed, bool quiet, UInt64 oneWay, const CMoveWeather& weather, UInt64 lengthUs, bool& flowing, UInt64 minSilenceUs = TLinkMove::DefaultMinSilenceUs )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    CMoveRun run;
    run.quiet = quiet;
    run.busyTickUs = MoveFrameTickUs;
    run.attacker.active = true;
    run.attacker.relay = true;
    run.attacker.copyAsIs = true;
    run.attacker.copyLinkPackets = true;
    run.attacker.forgeRetries = true;
    run.attacker.probeUs = 100000;
    run.minSilenceUs = minSilenceUs;
    run.Setup( seed, oneWay, weather.loss, 0 );
    if ( 0 != weather.burstUs )
        for ( UInt64 at=MoveStartUs+500000; at<MoveStartUs+lengthUs; at+=1000000 )
            ( 0 == random.GetBelow( 2 ) ? run.upLine : run.downLine ).AddInterruption( at + random.GetBelow( 500000 ), weather.burstUs, false );
    if ( 0 != weather.spikeUs )
        for ( UInt64 at=MoveStartUs+1000000; at<MoveStartUs+lengthUs; at+=10000000 )
            ( 0 == random.GetBelow( 2 ) ? run.upLine : run.downLine ).AddInterruption( at + random.GetBelow( 5000000 ), weather.spikeUs, true );
    const CMoveListenerLink& link = run.listener.links[ 0 ];
    while ( run.now < MoveStartUs + lengthUs && 0 == link.moves )
        run.RunUntil( run.now + 1000000 );
    flowing = 0 == run.overdue && run.IsFlowing( 0, run.now - 3200000 );
    return 0 != link.moves;
}

/*-------------------------------------------------------------------------*/

/** A run with loss and jitter, changes in short order, and optionally an attacker; true when it ended well */
static bool
MoveRunLossy( UInt32 seed, bool withAttacker, bool shortOrder, CMoveFigures& figures, UInt32& linked )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    CMoveRun run;
    run.nat.SetBehaviour( MoveBehaviour( random.GetBelow( 3 ) ), MoveBehaviour( random.GetBelow( 3 ) ) );
    UInt64 oneWay = 5000 + random.GetBelow( 45000 );
    Float64 loss = 0.2 * random.GetFraction();
    UInt32 jitterUs = random.GetBelow( 2 ) ? random.GetBelow( 10000 ) : 0;
    run.listener.links[ 0 ].move.SetRepeatInterval( 3 * 2 * oneWay );
    if ( withAttacker )
    {
        run.attacker.active = true;
        run.attacker.copyWithOwnCookie = true;
        run.attacker.copyAsIs = 0 == random.GetBelow( 2 );
        run.attacker.forgeFromId = 0 == random.GetBelow( 2 );
        run.attacker.copyLinkPackets = 0 == random.GetBelow( 2 );
        run.attacker.replayLater = true;
        run.attacker.forgeRandom = 0 == random.GetBelow( 3 );
    }
    run.Setup( seed, oneWay, loss, jitterUs );

    UInt64 at = MoveStartUs + 300000 + random.GetBelow( 200000 );
    UInt32 count = 1 + random.GetBelow( 4 );
    UInt64 first = at;
    for ( UInt32 i=0; i<count; ++i )
    {
        // a rebinding or a change of network, back and forth between two inside addresses
        bool other = 0 == random.GetBelow( 3 );
        run.AddChange( at, 0, other ? CSimulatedNat::MakeAddress( 0 == i % 2 ? 11 : 10, 7000 ) : 0 );
        at += shortOrder ? 1000 + random.GetBelow( (UInt32) ( 3 * oneWay ) ) : 400000 + random.GetBelow( 400000 );
    }
    if ( withAttacker )
        run.replayAt = at + 500000;
    UInt64 end = at + 6000000;
    run.RunUntil( end );

    const CMoveListenerLink& link = run.listener.links[ 0 ];
    UInt64 fromChange = 0;
    UInt64 continueUs = run.GetContinueTime( 0, first, fromChange );
    figures.Add( continueUs, fromChange, 2 * oneWay, DRN::DRN_TIME_NEVER - 1, DRN::DRN_TIME_NEVER - 1 );
    ++figures.runs;
    linked += run.CountLinkedAddresses();
    bool good = link.current == link.lastAuthenticFrom && 100 == CSimulatedNat::GetHost( link.current );
    good = good && run.IsFlowing( 0, end - 1000000 ) && run.IsAmplificationKept() && 0 == run.overdue;
    if ( withAttacker )
        good = good && 0 == run.attacker.otherFromListener && run.attacker.bytesFromListener <= run.attacker.bytesSent;
    return good;
}

/*-------------------------------------------------------------------------*/

void
PerformDRNLinkMoveTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LinkMove" );

    static const UInt8 tokenA[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    static const UInt8 tokenB[ 8 ] = { 11, 12, 13, 14, 15, 16, 17, 18 };
    static const UInt8 tokenC[ 8 ] = { 21, 22, 23, 24, 25, 26, 27, 28 };
    static const UInt8 tokenD[ 8 ] = { 31, 32, 33, 34, 35, 36, 37, 38 };
    static const UInt8 challengeB[ 8 ] = { 9, 8, 7, 6, 5, 4, 3, 2 };
    static const UInt8 challengeC[ 8 ] = { 19, 18, 17, 16, 15, 14, 13, 12 };
    DRN::CDRNEndpoint oldAddress( "udp", "10.0.0.1:1000" );
    DRN::CDRNEndpoint addressB( "udp", "10.0.0.2:1001" );
    DRN::CDRNEndpoint addressC( "udp", "10.0.0.3:1002" );
    UInt8 idA[ 8 ];
    UInt8 idB[ 8 ];
    UInt8 idC[ 8 ];
    UInt8 idD[ 8 ];
    TLinkMove::MakeTokenId( tokenA, idA );
    TLinkMove::MakeTokenId( tokenB, idB );
    TLinkMove::MakeTokenId( tokenC, idC );
    TLinkMove::MakeTokenId( tokenD, idD );

    GUCEF_TESTFW_TESTCASE( "Tokens: one is on its way at a time, none that is valid is pushed out, a move ends its own and the older ones" )
    try
    {
        TLinkMove accepting;
        ASSERT_TRUE( 0 != memcmp( idA, tokenA, 8 ) && !accepting.IsIssuedToken( idA ) && accepting.IsTokenWanted() );
        // an empty place holds zeros, which are no token
        static const UInt8 zeros[ 8 ] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        ASSERT_TRUE( !accepting.IsIssuedToken( zeros ) && !accepting.StartChallenge( 0, oldAddress, addressB, zeros, challengeB, 100 ) );
        UInt32 number = 0;
        UInt8 token[ 8 ];
        ASSERT_TRUE( !accepting.GetUnacknowledgedToken( number, token ) );
        ASSERT_TRUE( accepting.SetIssuedToken( tokenA ) && accepting.IsIssuedToken( idA ) && !accepting.IsIssuedToken( tokenA ) );
        ASSERT_TRUE( !accepting.IsTokenWanted() && !accepting.SetIssuedToken( tokenB ) && !accepting.IsIssuedToken( idB ) );
        ASSERT_TRUE( accepting.GetUnacknowledgedToken( number, token ) && 1 == number && 0 == memcmp( token, tokenA, 8 ) );
        accepting.OnTokenAcknowledged( 0 );
        accepting.OnTokenAcknowledged( 2 );
        ASSERT_TRUE( !accepting.IsTokenWanted() );
        accepting.OnTokenAcknowledged( 1 );
        ASSERT_TRUE( accepting.IsTokenWanted() && !accepting.GetUnacknowledgedToken( number, token ) );
        ASSERT_TRUE( accepting.SetIssuedToken( tokenB ) && accepting.GetUnacknowledgedToken( number, token ) && 2 == number );
        accepting.OnTokenAcknowledged( 2 );
        ASSERT_TRUE( accepting.SetIssuedToken( tokenC ) );
        accepting.OnTokenAcknowledged( 3 );
        ASSERT_TRUE( accepting.SetIssuedToken( tokenD ) );
        accepting.OnTokenAcknowledged( 4 );
        // all places are taken: no more, and all stay
        ASSERT_TRUE( !accepting.IsTokenWanted() && !accepting.SetIssuedToken( challengeB ) );
        ASSERT_TRUE( accepting.IsIssuedToken( idA ) && accepting.IsIssuedToken( idB ) && accepting.IsIssuedToken( idC ) && accepting.IsIssuedToken( idD ) );
        UInt8 id[ 8 ];
        ASSERT_TRUE( accepting.GetIssuedTokenId( 0, id ) && 0 == memcmp( id, idA, 8 ) && !accepting.GetIssuedTokenId( TLinkMove::TokenSlots, id ) );

        // a move with one of them ends it and the older ones, the newer ones stay
        DRN::CDRNEndpoint moved;
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, addressB, idB, challengeB, 100 ) );
        ASSERT_TRUE( accepting.OnResponse( 10, addressB, challengeB, moved ) && moved == addressB );
        ASSERT_TRUE( !accepting.IsIssuedToken( idA ) && !accepting.IsIssuedToken( idB ) && accepting.IsIssuedToken( idC ) && accepting.IsIssuedToken( idD ) );
        ASSERT_TRUE( !accepting.StartChallenge( 20, addressB, addressC, idB, challengeC, 100 ) && !accepting.IsChallenging( 20 ) );

        // the last one stays valid after its move, until the peer has a newer one
        ASSERT_TRUE( accepting.StartChallenge( 30, addressB, addressC, idD, challengeC, 100 ) );
        ASSERT_TRUE( accepting.OnResponse( 40, addressC, challengeC, moved ) && moved == addressC );
        ASSERT_TRUE( !accepting.IsIssuedToken( idC ) && accepting.IsIssuedToken( idD ) && accepting.IsTokenWanted() );
        ASSERT_TRUE( accepting.SetIssuedToken( tokenA ) && accepting.IsIssuedToken( idD ) );
        ASSERT_TRUE( accepting.StartChallenge( 50, addressC, addressB, idD, challengeB, 100 ) && accepting.OnResponse( 60, addressB, challengeB, moved ) );
        ASSERT_TRUE( accepting.IsIssuedToken( idD ) && accepting.IsIssuedToken( idA ) );
        accepting.OnTokenAcknowledged( 5 );
        ASSERT_TRUE( !accepting.IsIssuedToken( idD ) && accepting.IsIssuedToken( idA ) );

        // to move with a token is to have it
        ASSERT_TRUE( accepting.SetIssuedToken( tokenB ) && !accepting.IsTokenWanted() );
        ASSERT_TRUE( accepting.StartChallenge( 70, addressB, addressC, idB, challengeC, 100 ) && accepting.IsTokenWanted() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Moves whose challenge never arrives take no token away from the peer" )
    try
    {
        // the peer has A; nothing that goes to its new addresses arrives
        TLinkMove accepting;
        accepting.SetIssuedToken( tokenA );
        accepting.OnTokenAcknowledged( 1 );
        CSimulatedRandom random;
        random.Seed( 5 );
        for ( UInt32 i=0; i<60; ++i )
        {
            UInt8 token[ 8 ];
            for ( UInt32 b=0; b<8; ++b )
                token[ b ] = (UInt8) random.GetNext();
            accepting.SetIssuedToken( token );
            DRN::CDRNEndpoint address( "udp", "10.2.0." + CORE::ToString( i + 1 ) + ":2000" );
            ASSERT_TRUE( accepting.StartChallenge( i * 10000, oldAddress, address, idA, challengeB, 100 ) );
        }

        // the same on the network: every change needs a token the client has
        UInt32 failed = 0;
        for ( UInt32 seed=1; seed<=200; ++seed )
        {
            CSimulatedRandom delays;
            delays.Seed( 200000 + seed );
            CMoveRun run;
            run.listener.links[ 0 ].move.SetRepeatInterval( 60000 );
            run.Setup( 200000 + seed, 5000 + delays.GetBelow( 30000 ), 0.0, 0 );
            for ( UInt32 i=0; i<8; ++i )
                run.AddChange( MoveStartUs + 300000 + i * 300000, 0, 0 );
            run.listener.faults.newAddressDeafUntil = MoveStartUs + 2600000;
            run.RunUntil( MoveStartUs + 2600000 );
            bool good = 0 == run.listener.links[ 0 ].moves && run.listener.challengesStarted >= 8;
            run.RunUntil( MoveStartUs + 3300000 );
            const CMoveListenerLink& link = run.listener.links[ 0 ];
            if ( !good || 1 != link.moves || link.current != link.lastAuthenticFrom || !run.IsFlowing( 0, run.now - 50000 ) )
                ++failed;
        }
        ASSERT_TRUE( 0 == failed );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The connecting side: tokens in the order of issue, one per new address, the next one when there is no answer" )
    try
    {
        UInt8 retryX[ DRN::DRN_UDP_COOKIE_SIZE ];
        UInt8 retryY[ DRN::DRN_UDP_COOKIE_SIZE ];
        UInt8 retryZ[ DRN::DRN_UDP_COOKIE_SIZE ];
        MakeRetry( 0x11, retryX );
        MakeRetry( 0x22, retryY );
        MakeRetry( 0x33, retryZ );
        UInt8 cookie[ 20 ];
        UInt8 tokenId[ 8 ];
        UInt8 tag[ 16 ];
        UInt64 at = 2000000;
        TLinkMove connecting;
        MakeSilent( connecting );
        ASSERT_TRUE( !connecting.HasReceivedToken() && !MovePathMoved( connecting, at, retryX, cookie, tokenId, tag ) );
        ASSERT_TRUE( !connecting.SetReceivedToken( 0, tokenA ) && !connecting.HasReceivedToken() );
        // they arrive in another order, one of them twice
        ASSERT_TRUE( connecting.SetReceivedToken( 2, tokenB ) && connecting.SetReceivedToken( 3, tokenC ) );
        ASSERT_TRUE( connecting.SetReceivedToken( 1, tokenA ) && connecting.SetReceivedToken( 2, tokenB ) && connecting.HasReceivedToken() );

        ASSERT_TRUE( MovePathMoved( connecting, at, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idA, 8 ) && 0 == memcmp( cookie, retryX + 2, 20 ) );
        ASSERT_TRUE( MovePathMoved( connecting, at + 10000, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idA, 8 ) );
        ASSERT_TRUE( MovePathMoved( connecting, at + 20000, retryY, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idB, 8 ) );
        // a token that is used up is acknowledged and not taken again; the first address does not get it back
        ASSERT_TRUE( connecting.SetReceivedToken( 1, tokenA ) );
        ASSERT_TRUE( MovePathMoved( connecting, at + 30000, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idC, 8 ) );
        // with no unused one left the last goes again, until there is a new one
        ASSERT_TRUE( MovePathMoved( connecting, at + 40000, retryZ, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idC, 8 ) );
        ASSERT_TRUE( connecting.SetReceivedToken( 4, tokenD ) );
        ASSERT_TRUE( MovePathMoved( connecting, at + 50000, retryZ, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idC, 8 ) );
        ASSERT_TRUE( MovePathMoved( connecting, at + 60000, retryY, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idD, 8 ) );

        // no answer for 2.5 round trips: the next one for the same address
        TLinkMove unanswered;
        MakeSilent( unanswered );
        unanswered.SetReceivedToken( 7, tokenB );
        unanswered.SetReceivedToken( 6, tokenA );
        ASSERT_TRUE( MovePathMoved( unanswered, at, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idA, 8 ) );
        ASSERT_TRUE( MovePathMoved( unanswered, at + 249999, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idA, 8 ) );
        ASSERT_TRUE( MovePathMoved( unanswered, at + 250000, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idB, 8 ) );
        ASSERT_TRUE( MovePathMoved( unanswered, at + 900000, retryX, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idB, 8 ) );

        // as many places as valid tokens and the one in use; one that finds no place is not acknowledged
        TLinkMove full;
        UInt8 token[ 8 ];
        for ( UInt32 i=1; i<=TLinkMove::TokenSlots + 2; ++i )
        {
            memset( token, (int) ( 0x70 + i ), 8 );
            ASSERT_TRUE( ( i <= TLinkMove::TokenSlots + 1 ) == full.SetReceivedToken( i, token ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A datagram that is no HELLO_RETRY changes nothing" )
    try
    {
        TLinkMove connecting;
        MakeSilent( connecting );
        connecting.SetReceivedToken( 1, tokenA );
        connecting.SetReceivedToken( 2, tokenB );
        UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
        MakeRetry( 0x44, retry );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        for ( UInt32 size=0; size<sizeof( retry ); ++size )
            ASSERT_TRUE( !connecting.OnHelloRetry( 2000000, retry, size ) );
        ASSERT_TRUE( !connecting.OnHelloRetry( 2000000, GUCEF_NULL, sizeof( retry ) ) );
        retry[ 0 ] = DRN::DRN_UDP_COOKIE_ECHO;
        ASSERT_TRUE( !connecting.OnHelloRetry( 2000000, retry, sizeof( retry ) ) );
        retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
        retry[ 1 ] ^= 1;
        ASSERT_TRUE( !connecting.OnHelloRetry( 2000000, retry, sizeof( retry ) ) );
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == connecting.GetNextTime() && !connecting.TakeProbeRequest( 3000000 ) );
        ASSERT_TRUE( !connecting.WritePathMoved( 3000000, writer ) && 0 == writer.GetOffset() );
        retry[ 1 ] ^= 1;
        UInt8 cookie[ 20 ];
        UInt8 tokenId[ 8 ];
        UInt8 tag[ 16 ];
        ASSERT_TRUE( MovePathMoved( connecting, 3000000, retry, cookie, tokenId, tag ) && 0 == memcmp( tokenId, idA, 8 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A HELLO_RETRY is answered only when several packets in a row, sent over some time, are not acknowledged" )
    try
    {
        UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
        MakeRetry( 0x11, retry );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        {
            // packets the peer can acknowledge together count once, probes keep that distance
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            link.OnPacketSent( 1000000, 1 );
            link.OnPacketSent( 1010000, 2 );
            link.OnPacketSent( 1030000, 3 );
            ASSERT_TRUE( link.OnHelloRetry( 1035000, retry, sizeof( retry ) ) );
            ASSERT_TRUE( !link.TakeProbeRequest( 1059999 ) && 1060000 == link.GetNextTime() && link.TakeProbeRequest( 1060000 ) );
            // a caller that cannot send is asked again a while later, not at once
            ASSERT_TRUE( !link.TakeProbeRequest( 1060000 ) && 1090000 == link.GetNextTime() );
            // three, but not over the time that is asked for
            link.OnPacketSent( 1060000, 4 );
            link.OnPacketSent( 1090000, 5 );
            ASSERT_TRUE( !link.WritePathMoved( 1090000, writer ) && 1120000 == link.GetNextTime() );
            // then round trip, variance and the wait of the peer after the last
            link.OnPacketSent( 1120000, 6 );
            ASSERT_TRUE( 1250000 == link.GetNextTime() && !link.TakeProbeRequest( 1249999 ) );
            ASSERT_TRUE( !link.WritePathMoved( 1249999, writer ) && 0 == writer.GetOffset() );
            // a time slightly further back is just now
            ASSERT_TRUE( !link.WritePathMoved( 1245000, writer ) );
            ASSERT_TRUE( link.WritePathMoved( 1250000, writer ) && !link.WritePathMoved( 1250000, writer ) );
            // while no packet arrives and nothing else is sent a probe goes after every such wait: it can bring the next retry
            link.OnPacketSent( 1250000, 7 );
            ASSERT_TRUE( 1380000 == link.GetNextTime() && !link.TakeProbeRequest( 1379999 ) && link.TakeProbeRequest( 1380000 ) );
            ASSERT_TRUE( !link.TakeProbeRequest( 1380000 ) && 1510000 == link.GetNextTime() );
        }
        {
            // two are not enough, however far apart; the time that is asked for can be set
            CORE::CDynamicBuffer few;
            DRN::CDRNWireWriter fewWriter( few );
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            link.SetMinSilence( 0 );
            link.OnPacketSent( 1000000, 1 );
            link.OnPacketSent( 1500000, 2 );
            link.OnHelloRetry( 1500000, retry, sizeof( retry ) );
            ASSERT_TRUE( !link.WritePathMoved( 1529999, fewWriter ) );
            link.OnPacketSent( 1530000, 3 );
            ASSERT_TRUE( 1660000 == link.GetNextTime() );
            link.SetMinSilence( 90000 );
            // half a second without a packet counts as a short gap
            ASSERT_TRUE( !link.WritePathMoved( 1560000, fewWriter ) );
            link.OnPacketSent( 1560000, 4 );
            ASSERT_TRUE( 1690000 == link.GetNextTime() && link.WritePathMoved( 1690000, fewWriter ) );
        }
        {
            // however many go out within the wait of the peer: one lost acknowledgement leaves them all without one
            CORE::CDynamicBuffer together;
            DRN::CDRNWireWriter togetherWriter( together );
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            link.SetMinSilence( 0 );
            for ( UInt32 i=0; i<6; ++i )
                link.OnPacketSent( 1000000 + i * 5000, i );
            link.OnHelloRetry( 1100000, retry, sizeof( retry ) );
            ASSERT_TRUE( !link.WritePathMoved( 5000000, togetherWriter ) );
        }
        {
            // also when the marks filled up while a shorter time was asked for
            CORE::CDynamicBuffer late;
            DRN::CDRNWireWriter lateWriter( late );
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 1000, 0, 0 );
            link.SetMinSilence( 0 );
            for ( UInt32 i=0; i<100; ++i )
                link.OnPacketSent( 1000000 + i * 100, i );
            link.SetMinSilence( 100000 );
            link.OnHelloRetry( 1010000, retry, sizeof( retry ) );
            ASSERT_TRUE( !link.WritePathMoved( 1090000, lateWriter ) );
            for ( UInt32 i=0; i<4; ++i )
                link.OnPacketSent( 1100000 + i * 25000, 100 + i );
            ASSERT_TRUE( !link.WritePathMoved( 1175999, lateWriter ) && link.WritePathMoved( 1176000, lateWriter ) );
        }
        {
            // the packets arrive: the retry is dropped, and never answered later
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            ASSERT_TRUE( !link.TakeProbeRequest( 1000000 ) );
            ASSERT_TRUE( link.OnHelloRetry( 1000000, retry, sizeof( retry ) ) && link.GetNextTime() <= 1000000 && link.TakeProbeRequest( 1000000 ) );
            link.OnPacketSent( 1000001, 1 );
            link.OnPacketSent( 1010000, 2 );
            link.OnPacketAcknowledged( 1100000, 1 );
            ASSERT_TRUE( DRN::DRN_TIME_NEVER == link.GetNextTime() && !link.TakeProbeRequest( 1200000 ) );
            link.OnPacketSent( 1020000, 3 );
            link.OnPacketSent( 1030000, 4 );
            CORE::CDynamicBuffer none;
            DRN::CDRNWireWriter noneWriter( none );
            ASSERT_TRUE( !link.WritePathMoved( 5000000, noneWriter ) );
        }
        {
            // an acknowledgement of a packet from before the retry leaves it, but the time starts at the packet after that one
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            for ( UInt32 i=0; i<5; ++i )
                link.OnPacketSent( 1000000 + i * 30000, i );
            ASSERT_TRUE( link.OnHelloRetry( 1125000, retry, sizeof( retry ) ) && 1250000 == link.GetNextTime() );
            link.OnPacketAcknowledged( 1130000, 0 );
            ASSERT_TRUE( !link.WritePathMoved( 1150000, writer ) );
            link.OnPacketSent( 1150000, 5 );
            // that acknowledgement took 130 ms
            CORE::CDynamicBuffer moved;
            DRN::CDRNWireWriter movedWriter( moved );
            ASSERT_TRUE( 1290000 == link.GetNextTime() && link.WritePathMoved( 1290000, movedWriter ) );
        }
        {
            // acknowledgements take longer than was measured: that counts, and less with each one that comes sooner
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 50000, 0, 0 );
            link.OnPacketSent( 1000000, 1 );
            link.OnPacketAcknowledged( 1120000, 1 );
            for ( UInt32 i=2; i<=6; ++i )
                link.OnPacketSent( 1150000 + i * 25000, i );
            ASSERT_TRUE( link.OnHelloRetry( 1310000, retry, sizeof( retry ) ) && 1420000 == link.GetNextTime() );
            link.OnPacketAcknowledged( 1350000, 6 );
            for ( UInt32 i=7; i<=11; ++i )
                link.OnPacketSent( 1225000 + i * 25000, i );
            ASSERT_TRUE( link.OnHelloRetry( 1510000, retry, sizeof( retry ) ) && 1602500 == link.GetNextTime() );
            // four times what was measured is the most
            TLinkMove far;
            far.SetPathTimes( 50000, 0, 0 );
            far.OnPacketSent( 1000000, 1 );
            far.OnPacketAcknowledged( 3000000, 1 );
            for ( UInt32 i=0; i<5; ++i )
                far.OnPacketSent( 4000000 + i * 25000, 2 + i );
            ASSERT_TRUE( far.OnHelloRetry( 4100000, retry, sizeof( retry ) ) && 4300000 == far.GetNextTime() );
        }
        {
            // more HELLO_RETRY than anybody needs: 64 answers at once, 64 in a round trip after that
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            MakeSilent( link );
            UInt32 answers = 0;
            UInt8 forged[ DRN::DRN_UDP_COOKIE_SIZE ];
            memcpy( forged, retry, sizeof( retry ) );
            CORE::CDynamicBuffer many;
            DRN::CDRNWireWriter manyWriter( many );
            for ( UInt32 i=0; i<1000; ++i )
            {
                forged[ 17 ] = (UInt8) i;
                memcpy( forged + 18, &i, 4 );
                link.OnHelloRetry( 2000000, forged, sizeof( forged ) );
                while ( link.WritePathMoved( 2000000, manyWriter ) )
                    ++answers;
            }
            ASSERT_TRUE( TLinkMove::MaxAnswersPerRoundTrip == answers );
            UInt64 due = link.GetNextTime();
            ASSERT_TRUE( due > 2000000 && due <= 2000000 + 100000 / 64 + 1 );
            // the real one came twice; what is made up afterwards does not take its place among those that came again
            link.OnHelloRetry( due - 2, retry, sizeof( retry ) );
            link.OnHelloRetry( due - 1, retry, sizeof( retry ) );
            for ( UInt32 i=0; i<50; ++i )
            {
                forged[ 17 ] = (UInt8) ( 0x80 + i );
                link.OnHelloRetry( due - 1, forged, sizeof( forged ) );
            }
            CORE::CDynamicBuffer real;
            DRN::CDRNWireWriter realWriter( real );
            ASSERT_TRUE( !link.WritePathMoved( due - 1, realWriter ) );
            bool first = IsAnswered( link, due, retry );
            due = link.GetNextTime();
            ASSERT_TRUE( first || IsAnswered( link, due, retry ) );
            answers = 0;
            for ( UInt32 i=0; i<1000; ++i )
            {
                forged[ 17 ] = (UInt8) i;
                memcpy( forged + 18, &i, 4 );
                link.OnHelloRetry( due + i * 100, forged, sizeof( forged ) );
                while ( link.WritePathMoved( due + i * 100, manyWriter ) )
                    ++answers;
            }
            ASSERT_TRUE( answers >= 62 && answers <= 65 );
        }
        {
            // neither kind of cookie shuts out the other, and no place among the others does, with more than may be answered
            UInt32 onceAmongAgain = 0;
            UInt32 againAmongOnce = 0;
            UInt32 firstOfNine = 0;
            UInt32 lastOfNine = 0;
            for ( UInt32 variant=0; variant<4; ++variant )
            {
                TLinkMove link;
                link.SetReceivedToken( 1, tokenA );
                MakeSilent( link );
                Exhaust( link, 2000000 );
                UInt8 other[ DRN::DRN_UDP_COOKIE_SIZE ];
                UInt8 one[ DRN::DRN_UDP_COOKIE_SIZE ];
                memcpy( other, retry, sizeof( retry ) );
                memcpy( one, retry, sizeof( retry ) );
                for ( UInt32 round=0; round<400; ++round )
                {
                    UInt64 now = 2000000 + round * 1600;
                    if ( 0 == variant )
                    {
                        for ( UInt32 i=0; i<8; ++i )
                        {
                            MakeOther( i, other );
                            link.OnHelloRetry( now, other, sizeof( other ) );
                        }
                        // a new one every fourth time
                        MakeOther( 10000 + round / 4, one );
                        if ( 0 == round % 4 )
                            link.OnHelloRetry( now, one, sizeof( one ) );
                        onceAmongAgain += IsAnswered( link, now + 1599, one ) ? 1 : 0;
                        continue;
                    }
                    UInt32 count = 1 == variant ? 40 : 8;
                    if ( 1 != variant )
                        MakeOther( 10000 + round, one );
                    if ( 3 != variant )
                        link.OnHelloRetry( now, one, sizeof( one ) );
                    for ( UInt32 i=0; i<count; ++i )
                    {
                        MakeOther( 20000 + round * 50 + i, other );
                        link.OnHelloRetry( now, other, sizeof( other ) );
                    }
                    if ( 3 == variant )
                        link.OnHelloRetry( now, one, sizeof( one ) );
                    if ( IsAnswered( link, now + 1599, one ) )
                        ++( 1 == variant ? againAmongOnce : 2 == variant ? firstOfNine : lastOfNine );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: answers to one cookie: new among repeated ones " << onceAmongAgain << " of 100, of 400 repeated among new ones " << againAmongOnce <<
                       ", first of nine new ones " << firstOfNine << ", last " << lastOfNine );
            ASSERT_TRUE( onceAmongAgain >= 95 && againAmongOnce >= 150 && firstOfNine >= 15 && lastOfNine >= 15 );
        }
        {
            // whether a cookie came before is not to be hidden by one made for the same place
            UInt32 known = 0;
            for ( UInt32 round=0; round<40; ++round )
            {
                TLinkMove link;
                UInt8 token[ 8 ];
                memset( token, (int) ( round + 1 ), sizeof( token ) );
                link.SetReceivedToken( 1, token );
                MakeSilent( link );
                Exhaust( link, 2000000 );
                UInt8 other[ DRN::DRN_UDP_COOKIE_SIZE ];
                memcpy( other, retry, sizeof( retry ) );
                link.OnHelloRetry( 2000000, retry, sizeof( retry ) );
                for ( UInt32 i=0; i<80; ++i )
                {
                    if ( 40 == i )
                        link.OnHelloRetry( 2000000, retry, sizeof( retry ) );
                    UInt32 number = 5000 + i;
                    memcpy( other + 18, &number, sizeof( number ) );
                    link.OnHelloRetry( 2000000, other, sizeof( other ) );
                }
                bool first = IsAnswered( link, 2001600, retry );
                known += first || IsAnswered( link, 2003200, retry ) ? 1 : 0;
            }
            ASSERT_TRUE( known >= 14 );
        }
        {
            // an observer who has the same code finds cookies that hide the real one on a link of its own: they do not on others
            UInt32 found = 0;
            UInt32 known = 0;
            for ( UInt32 number=1000; number<3000 && found<20; ++number )
            {
                if ( IsKnownAfter( 1, retry, number ) || IsKnownAfter( 1, retry, number ) )
                    continue;
                ++found;
                for ( UInt32 i=0; i<10; ++i )
                    known += IsKnownAfter( (UInt8) ( 10 + found * 10 + i ), retry, number ) ? 1 : 0;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: cookies found to hide the real one " << found << ", on other links it stays known " << known << " of " << found * 10 );
            ASSERT_TRUE( 20 == found && known >= 150 );
        }
        {
            // a clock that is set back: the evidence starts anew, and everything else goes on
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            for ( UInt32 i=0; i<3; ++i )
                link.OnPacketSent( 2000000 + i * 30000, i );
            ASSERT_TRUE( link.OnHelloRetry( 2090000, retry, sizeof( retry ) ) && link.TakeProbeRequest( 2090000 ) );
            link.OnPacketSent( 200000, 3 );
            ASSERT_TRUE( 230000 == link.GetNextTime() && !link.TakeProbeRequest( 229999 ) && link.TakeProbeRequest( 230000 ) );
            for ( UInt32 i=1; i<=4; ++i )
                link.OnPacketSent( 200000 + i * 30000, 3 + i );
            CORE::CDynamicBuffer back;
            DRN::CDRNWireWriter backWriter( back );
            ASSERT_TRUE( !link.WritePathMoved( 449999, backWriter ) && link.WritePathMoved( 450000, backWriter ) );

            link.SetIssuedToken( tokenB );
            ASSERT_TRUE( link.StartChallenge( 5000000, oldAddress, addressB, idB, challengeB, 100 ) );
            DRN::CDRNEndpoint to;
            UInt8 challenge[ 8 ];
            ASSERT_TRUE( !link.TakeChallengeRepeat( 1000000, 100, to, challenge ) && link.TakeChallengeRepeat( 1200000, 100, to, challenge ) );
            ASSERT_TRUE( link.IsChallenging( 3999999 ) && !link.IsChallenging( 4000000 ) );
        }
        {
            // datagrams that carry the time of their arrival, older than that of the packets sent: no clock was set back
            const UInt64 olderBy[] = { 12000, 100000, 900000 };
            for ( UInt32 n=0; n<3; ++n )
            {
                TLinkMove link;
                link.SetReceivedToken( 1, tokenA );
                link.SetPathTimes( 100000, 10000, 20000 );
                for ( UInt32 i=0; i<=4; ++i )
                {
                    link.OnPacketSent( 1000000 + i * 30000, i );
                    ASSERT_TRUE( link.OnHelloRetry( 1000000 + i * 30000 - olderBy[ n ], retry, sizeof( retry ) ) );
                }
                CORE::CDynamicBuffer mixed;
                DRN::CDRNWireWriter mixedWriter( mixed );
                ASSERT_TRUE( !link.WritePathMoved( 1249999, mixedWriter ) && link.WritePathMoved( 1250000, mixedWriter ) );
            }
        }
        {
            // two seconds are the most
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 100000, 10000, 20000 );
            link.SetMinSilence( 60000000 );
            for ( UInt32 i=0; i<=8; ++i )
                link.OnPacketSent( 1000000 + i * 250000, i );
            ASSERT_TRUE( link.OnHelloRetry( 3000000, retry, sizeof( retry ) ) && 3130000 == link.GetNextTime() );
        }
        {
            // times of zero do not make probes without a pause
            TLinkMove link;
            link.SetReceivedToken( 1, tokenA );
            link.SetPathTimes( 0, 0, 0 );
            link.SetMinSilence( 0 );
            link.OnHelloRetry( 1000000, retry, sizeof( retry ) );
            UInt32 probes = 0;
            for ( ; probes<100 && link.TakeProbeRequest( 1000000 ); ++probes )
                link.OnPacketSent( 1000000, probes );
            ASSERT_TRUE( 1 == probes );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A real move with a dead or a living way down, busy or quiet, with forged retries, the round trip measured right or wrong" )
    try
    {
        static const Float64 factors[] = { 1.0, 0.5, 2.0 };
        UInt32 failed = 0;
        for ( UInt32 variant=0; variant<24; ++variant )
        {
            bool quiet = 0 != ( variant & 1 );
            bool living = 0 != ( variant & 2 );
            bool forged = 0 != ( variant & 4 );
            Float64 factor = factors[ variant / 8 ];
            CMoveFigures figures;
            UInt32 wrong = 0;
            for ( UInt32 seed=1; seed<=100; ++seed )
                if ( !MoveRunChange( 210000 + variant * 1000 + seed, quiet, living, forged, factor, 5000 + ( seed * 1465 ) % 145001, figures ) )
                    ++wrong;
            CORE::CString what = quiet ? "quiet" : "busy";
            what += living ? ", way down alive" : ", way down dead";
            what += forged ? ", forged retries" : "";
            what += 0 == variant / 8 ? "" : 1 == variant / 8 ? ", round trip believed half" : ", round trip believed double";
            figures.Log( what.C_String() );
            if ( 0 != wrong )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: " << wrong << " wrong" );
            failed += wrong;
        }

        // both sides work in passes
        for ( UInt32 variant=0; variant<8; ++variant )
        {
            CMoveFigures figures;
            UInt32 wrong = 0;
            UInt64 passUs = 0 != ( variant & 4 ) ? 33000 : 16000;
            for ( UInt32 seed=1; seed<=100; ++seed )
                if ( !MoveRunChange( 260000 + variant * 1000 + seed, 0 != ( variant & 1 ), 0 != ( variant & 2 ), false, 1.0, 5000 + ( seed * 1465 ) % 145001, figures, MoveProbeUs, 0, passUs ) )
                    ++wrong;
            CORE::CString what = "passes of ";
            what += CORE::ToString( passUs / 1000 ) + " ms, ";
            what += 0 != ( variant & 1 ) ? "quiet" : "busy";
            what += 0 != ( variant & 2 ) ? ", way down alive" : ", way down dead";
            figures.Log( what.C_String() );
            failed += wrong;
        }

        // forged ones that arrive directly before or after each real one, made for the place the class keeps of its cookie
        UInt64 roundTrips[] = { 20000, 100000, 300000 };
        for ( UInt32 variant=0; variant<16; ++variant )
        {
            UInt32 held = 0;
            UInt64 worst = 0;
            for ( UInt32 seed=1; seed<=12; ++seed )
            {
                UInt64 took = MoveRunAimed( 250000 + variant * 100 + seed, 0 != ( variant & 1 ), roundTrips[ seed % 3 ] / 2, 0 != ( variant & 2 ), 0 != ( variant & 4 ) ? 1000 : 0, 0 != ( variant & 8 ) ? 2 : 0 );
                held += took >= 3000000 ? 1 : 0;
                worst = took > worst ? took : worst;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: aimed retries, " << ( 0 != ( variant & 1 ) ? "quiet, " : "busy, " ) << ( 0 != ( variant & 2 ) ? "before, " : "after, " ) <<
                       ( 0 != ( variant & 4 ) ? "1000 a second, " : "one for each, " ) << ( 0 != ( variant & 8 ) ? "half repeated" : "all different" ) << ": held " << held << " of 12, worst " << worst / 1000 << " ms" );
            failed += held;
        }

        // ten thousand forged ones a second do not crowd out the real one, whether all differ or some come again and again
        for ( UInt32 variant=0; variant<8; ++variant )
        {
            CMoveFigures figures;
            UInt32 wrong = 0;
            for ( UInt32 seed=1; seed<=20; ++seed )
                if ( !MoveRunChange( 240000 + variant * 1000 + seed, 0 != ( variant & 1 ), 0 != ( variant & 2 ), true, 1.0, 5000 + ( seed * 7465 ) % 145001, figures, 100, variant < 4 ? 0 : 4 ) )
                    ++wrong;
            figures.Log( 0 != ( variant & 1 ) ? "flood of forged retries, quiet" : "flood of forged retries, busy" );
            failed += wrong;
        }
        ASSERT_TRUE( 0 == failed );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The tag binds cookie and token id: a copy with another cookie, a changed byte or an unknown token is refused" )
    try
    {
        TLinkMove accepting;
        TLinkMove connecting;
        accepting.SetIssuedToken( tokenA );
        connecting.SetReceivedToken( 1, tokenA );
        MakeSilent( connecting );
        UInt8 retryX[ DRN::DRN_UDP_COOKIE_SIZE ];
        UInt8 retryY[ DRN::DRN_UDP_COOKIE_SIZE ];
        MakeRetry( 0x11, retryX );
        MakeRetry( 0x22, retryY );
        UInt8 cookie[ 20 ];
        UInt8 tokenId[ 8 ];
        UInt8 tag[ 16 ];
        ASSERT_TRUE( MovePathMoved( connecting, 2000000, retryX, cookie, tokenId, tag ) );
        ASSERT_TRUE( accepting.CheckPathMoved( cookie, tokenId, tag ) );
        ASSERT_TRUE( !accepting.CheckPathMoved( retryY + 2, tokenId, tag ) );
        for ( UInt32 i=0; i<20; ++i )
        {
            cookie[ i ] ^= 1;
            ASSERT_TRUE( !accepting.CheckPathMoved( cookie, tokenId, tag ) );
            cookie[ i ] ^= 1;
        }
        for ( UInt32 i=0; i<16; ++i )
        {
            tag[ i ] ^= 0x80;
            ASSERT_TRUE( !accepting.CheckPathMoved( cookie, tokenId, tag ) );
            tag[ i ] ^= 0x80;
        }
        ASSERT_TRUE( !accepting.CheckPathMoved( cookie, idB, tag ) );

        // somebody who knows the token id but not the token cannot make a tag
        TLinkMove forger;
        forger.SetReceivedToken( 1, tokenB );
        MakeSilent( forger );
        UInt8 forgedCookie[ 20 ];
        UInt8 forgedId[ 8 ];
        UInt8 forgedTag[ 16 ];
        ASSERT_TRUE( MovePathMoved( forger, 2000000, retryY, forgedCookie, forgedId, forgedTag ) );
        ASSERT_TRUE( !accepting.CheckPathMoved( forgedCookie, tokenId, forgedTag ) );
        ASSERT_TRUE( accepting.CheckPathMoved( cookie, tokenId, tag ) );
        accepting.Reset();
        ASSERT_TRUE( !accepting.CheckPathMoved( cookie, tokenId, tag ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Challenges: several addresses wait, each is confirmed only by its own answer from itself" )
    try
    {
        TLinkMove accepting;
        accepting.SetIssuedToken( tokenA );
        accepting.OnTokenAcknowledged( 1 );
        accepting.SetIssuedToken( tokenB );
        DRN::CDRNEndpoint moved;
        ASSERT_TRUE( !accepting.StartChallenge( 0, oldAddress, oldAddress, idA, challengeB, 100 ) );
        ASSERT_TRUE( !accepting.StartChallenge( 0, oldAddress, addressB, idC, challengeB, 100 ) && !accepting.IsChallenging( 0 ) );
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 100 ) );
        ASSERT_TRUE( !accepting.StartChallenge( 10, oldAddress, addressB, idA, challengeC, 100 ) );
        ASSERT_TRUE( accepting.StartChallenge( 20, oldAddress, addressC, idB, challengeC, 100 ) );
        ASSERT_TRUE( accepting.IsPending( 30, addressB ) && accepting.IsPending( 30, addressC ) && !accepting.IsPending( 30, oldAddress ) );
        ASSERT_TRUE( accepting.GetPendingAddress() == addressC );
        // the answer of the other address, an answer from elsewhere, a refreshed challenge that never went
        ASSERT_TRUE( !accepting.OnResponse( 30, addressB, challengeC, moved ) );
        ASSERT_TRUE( !accepting.OnResponse( 30, oldAddress, challengeB, moved ) );
        ASSERT_TRUE( !accepting.OnResponse( 30, addressC, tokenA, moved ) );
        ASSERT_TRUE( accepting.OnResponse( 40, addressB, challengeB, moved ) && moved == addressB );
        ASSERT_TRUE( !accepting.IsChallenging( 40 ) && !accepting.OnResponse( 50, addressC, challengeC, moved ) );
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == accepting.GetNextTime() );

        // the time is over
        accepting.SetIssuedToken( tokenC );
        ASSERT_TRUE( accepting.StartChallenge( 1000, addressB, addressC, idC, challengeC, 100 ) );
        ASSERT_TRUE( accepting.IsChallenging( 1000 + TLinkMove::ChallengeTimeoutUs - 1 ) && !accepting.IsChallenging( 1000 + TLinkMove::ChallengeTimeoutUs ) );
        ASSERT_TRUE( !accepting.OnResponse( 1000 + TLinkMove::ChallengeTimeoutUs, addressC, challengeC, moved ) && accepting.IsIssuedToken( idC ) );

        // more new addresses than places: the one that waits longest goes
        TLinkMove crowded;
        crowded.SetIssuedToken( tokenA );
        UInt8 challenges[ TLinkMove::MaxCandidates + 1 ][ 8 ];
        for ( UInt32 i=0; i<=TLinkMove::MaxCandidates; ++i )
        {
            memset( challenges[ i ], (int) ( 0x40 + i ), 8 );
            DRN::CDRNEndpoint address( "udp", "10.1.0." + CORE::ToString( i + 1 ) + ":2000" );
            ASSERT_TRUE( crowded.StartChallenge( 100 + i, oldAddress, address, idA, challenges[ i ], 100 ) );
        }
        ASSERT_TRUE( !crowded.IsPending( 200, DRN::CDRNEndpoint( "udp", "10.1.0.1:2000" ) ) );
        for ( UInt32 i=1; i<=TLinkMove::MaxCandidates; ++i )
            ASSERT_TRUE( crowded.IsPending( 200, DRN::CDRNEndpoint( "udp", "10.1.0." + CORE::ToString( i + 1 ) + ":2000" ) ) );
        ASSERT_TRUE( crowded.OnResponse( 300, DRN::CDRNEndpoint( "udp", "10.1.0.2:2000" ), challenges[ 1 ], moved ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A challenge without answer goes again, every 400 ms at the latest, until its time is over" )
    try
    {
        TLinkMove accepting;
        accepting.SetIssuedToken( tokenA );
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 1000 ) );
        DRN::CDRNEndpoint to;
        UInt8 challenge[ 8 ];
        ASSERT_TRUE( !accepting.TakeChallengeRepeat( 199999, 100, to, challenge ) );
        for ( UInt64 due=200000; due<TLinkMove::ChallengeTimeoutUs; due+=400000 )
        {
            ASSERT_TRUE( accepting.GetNextTime() == due );
            memset( challenge, 0, sizeof( challenge ) );
            ASSERT_TRUE( accepting.TakeChallengeRepeat( due, 100, to, challenge ) && to == addressB && 0 == memcmp( challenge, challengeB, 8 ) );
            ASSERT_TRUE( !accepting.TakeChallengeRepeat( due, 100, to, challenge ) );
        }
        ASSERT_TRUE( accepting.GetNextTime() == TLinkMove::ChallengeTimeoutUs );
        ASSERT_TRUE( !accepting.TakeChallengeRepeat( TLinkMove::ChallengeTimeoutUs, 100, to, challenge ) );
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == accepting.GetNextTime() && !accepting.IsChallenging( TLinkMove::ChallengeTimeoutUs ) );

        // the answer to a repeat moves the link, also after a PATH_MOVED from there came again
        ASSERT_TRUE( accepting.StartChallenge( 4000000, oldAddress, addressB, idA, challengeC, 100 ) );
        ASSERT_TRUE( accepting.TakeChallengeRepeat( 4200000, 100, to, challenge ) );
        ASSERT_TRUE( !accepting.StartChallenge( 4250000, oldAddress, addressB, idA, challengeB, 100 ) );
        DRN::CDRNEndpoint moved;
        ASSERT_TRUE( accepting.OnResponse( 4300000, addressB, challengeC, moved ) && moved == addressB );

        // the first interval stays within its limits
        static const UInt64 asked[] = { 1, 100000, 5000000, 0 };
        static const UInt64 expected[] = { TLinkMove::MinRepeatIntervalUs, 100000, TLinkMove::MaxRepeatIntervalUs, TLinkMove::DefaultRepeatIntervalUs };
        for ( UInt32 i=0; i<4; ++i )
        {
            TLinkMove link;
            link.SetIssuedToken( tokenA );
            link.SetRepeatInterval( asked[ i ] );
            ASSERT_TRUE( link.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 100 ) && link.GetNextTime() == expected[ i ] );
        }

        // a repeat the allowance refuses was not sent: it goes as soon as more arrived
        TLinkMove refused;
        refused.SetIssuedToken( tokenA );
        ASSERT_TRUE( refused.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 100 ) );
        ASSERT_TRUE( refused.TakeChallengeRepeat( 200000, 200, to, challenge ) );
        ASSERT_TRUE( !refused.TakeChallengeRepeat( 600000, 200, to, challenge ) && refused.GetNextTime() == TLinkMove::ChallengeTimeoutUs );
        refused.OnPendingReceived( addressB, 100 );
        ASSERT_TRUE( 600000 == refused.GetNextTime() && refused.TakeChallengeRepeat( 700000, 200, to, challenge ) && 1100000 == refused.GetNextTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What goes to a new address is at most three times what came from it, for each address" )
    try
    {
        TLinkMove accepting;
        accepting.SetIssuedToken( tokenA );
        ASSERT_TRUE( !accepting.TakePendingAllowance( addressB, 1 ) );
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 100 ) );
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, addressC, idA, challengeC, 10 ) );
        ASSERT_TRUE( accepting.TakePendingAllowance( addressB, 250 ) && accepting.TakePendingAllowance( addressB, 50 ) );
        ASSERT_TRUE( !accepting.TakePendingAllowance( addressB, 1 ) );
        ASSERT_TRUE( accepting.TakePendingAllowance( addressC, 30 ) && !accepting.TakePendingAllowance( addressC, 1 ) );
        accepting.OnPendingReceived( addressB, 10 );
        ASSERT_TRUE( !accepting.TakePendingAllowance( addressB, 31 ) && accepting.TakePendingAllowance( addressB, 30 ) );
        ASSERT_TRUE( !accepting.StartChallenge( 5, oldAddress, addressB, idA, challengeB, 20 ) && accepting.TakePendingAllowance( addressB, 60 ) );
        ASSERT_TRUE( !accepting.TakePendingAllowance( oldAddress, 1 ) );
        accepting.OnPendingReceived( oldAddress, 1000 );
        ASSERT_TRUE( !accepting.TakePendingAllowance( oldAddress, 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "After Reset nothing is left, the times that were set included" )
    try
    {
        TLinkMove link;
        link.SetRepeatInterval( 50000 );
        link.SetPathTimes( 1000, 0, 0 );
        link.SetMinSilence( 0 );
        link.SetIssuedToken( tokenA );
        link.StartChallenge( 0, oldAddress, addressB, idA, challengeB, 100 );
        link.SetReceivedToken( 9, tokenB );
        MakeSilent( link );
        UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
        UInt8 cookie[ 20 ];
        UInt8 tokenId[ 8 ];
        UInt8 tag[ 16 ];
        MakeRetry( 0x11, retry );
        ASSERT_TRUE( MovePathMoved( link, 2000000, retry, cookie, tokenId, tag ) );
        link.OnHelloRetry( 2000000, retry, sizeof( retry ) );
        ASSERT_TRUE( link.GetPendingAddress() == addressB );
        link.Reset();
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == link.GetNextTime() && !link.HasReceivedToken() && !link.IsIssuedToken( idA ) && !link.IsChallenging( 1 ) );
        ASSERT_TRUE( link.GetPendingAddress() == DRN::CDRNEndpoint() && !link.TakePendingAllowance( addressB, 1 ) );
        UInt32 number = 0;
        UInt8 token[ 8 ];
        ASSERT_TRUE( link.SetIssuedToken( tokenC ) && link.GetUnacknowledgedToken( number, token ) && 1 == number );
        ASSERT_TRUE( link.StartChallenge( 0, oldAddress, addressB, idC, challengeB, 100 ) && link.GetNextTime() == TLinkMove::DefaultRepeatIntervalUs );
        // the numbers of the peer start again, the packets as well, and the round trip is the default
        ASSERT_TRUE( link.SetReceivedToken( 1, tokenA ) && link.HasReceivedToken() );
        DRN::CDRNEndpoint moved;
        ASSERT_TRUE( link.OnResponse( 1, addressB, challengeB, moved ) );
        link.OnHelloRetry( 3000000, retry, sizeof( retry ) );
        for ( UInt32 i=0; i<TLinkMove::MinOverduePackets; ++i )
        {
            ASSERT_TRUE( link.TakeProbeRequest( 3000000 + i * 50000 ) );
            link.OnPacketSent( 3000000 + i * 50000, i );
        }
        ASSERT_TRUE( 3250000 == link.GetNextTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "After a rebinding or a change of network, also back to the old address, the link continues at once" )
    try
    {
        CMoveFigures one;
        CMoveFigures two;
        UInt32 failed = 0;
        for ( UInt32 seed=1; seed<=2000; ++seed )
            if ( !MoveRunRebinds( seed, false, false, one ) )
                ++failed;
        for ( UInt32 seed=1; seed<=500; ++seed )
            if ( !MoveRunRebinds( 50000 + seed, false, true, two ) )
                ++failed;
        one.Log( "one client" );
        two.Log( "two clients rebinding at once" );
        ASSERT_TRUE( 0 == failed && 0 == one.late + one.stuck + two.late + two.stuck );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Copied, forged and replayed moves have no effect, and do not slow the real one" )
    try
    {
        CMoveFigures figures;
        UInt32 failed = 0;
        for ( UInt32 seed=1; seed<=1000; ++seed )
            if ( !MoveRunRebinds( 70000 + seed, true, 0 == seed % 4, figures ) )
                ++failed;
        figures.Log( "with an attacker on the path" );
        ASSERT_TRUE( 0 == failed && 0 == figures.late + figures.stuck );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without the tag a copy sent first from elsewhere holds the move up: the attack the tag stops" )
    try
    {
        CMoveFigures figures;
        UInt32 failed = 0;
        CMoveFaults noTag;
        noTag.noTag = true;
        for ( UInt32 seed=1; seed<=50; ++seed )
            if ( !MoveRunRebinds( 90000 + seed, true, false, figures, noTag, false ) )
                ++failed;
        figures.Log( "attacker, tag not checked" );
        ASSERT_TRUE( 50 == failed && figures.stuck == figures.changes );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Somebody who passes everything on from an address of its own does not get the link of a client that stays" )
    try
    {
        // packets get lost, which does not mean that the address changed
        UInt32 taken = 0;
        UInt32 answered = 0;
        for ( UInt32 seed=1; seed<=200; ++seed )
        {
            CSimulatedRandom random;
            random.Seed( 160000 + seed );
            CMoveRun run;
            run.attacker.active = true;
            run.attacker.relay = true;
            run.attacker.copyAsIs = true;
            run.attacker.copyLinkPackets = true;
            run.attacker.forgeRetries = 0 == seed % 2;
            run.timeFactor = 0 == seed % 3 ? 0.5 : 1.0;
            run.quiet = 0 == seed % 5;
            run.Setup( 160000 + seed, 10000 + random.GetBelow( 40000 ), run.quiet ? 0.0 : 0.01, 0 );
            run.RunUntil( MoveStartUs + 5000000 );
            const CMoveListenerLink& link = run.listener.links[ 0 ];
            answered += run.clients[ 0 ].pathMovedSent;
            if ( 0 != link.moves || 0 != run.attacker.otherFromListener || 100 != CSimulatedNat::GetHost( link.current ) )
                ++taken;
            else
                ASSERT_TRUE( run.IsFlowing( 0, run.now - 1200000 ) );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: relaying attacker, 1 % loss, no change: got " << taken << " of 200 links, " << answered << " retries answered" );
        ASSERT_TRUE( 0 == taken && 0 == answered );

        // the same for a minute: single packets lost on a quiet link, and several in a row or late ones on a busy link
        {
            static const CMoveWeather weathers[] = { CMoveWeather( 0.05, 0, 0 ), CMoveWeather( 0.03, 0, 0 ), CMoveWeather( 0.05, 0, 0 ), CMoveWeather( 0.0, 30000, 0 ), CMoveWeather( 0.0, 0, 60000 ) };
            static const char* names[] = { "quiet, 5 % loss", "3 % loss", "5 % loss", "losses for 30 ms", "60 ms late" };
            UInt32 takenAtAll = 0;
            for ( UInt32 variant=0; variant<5; ++variant )
            {
                UInt32 won = 0;
                for ( UInt32 seed=1; seed<=40; ++seed )
                {
                    bool flowing = false;
                    if ( MoveRunRelay( 180000 + variant * 1000 + seed, 0 == variant, 10000 + ( seed % 4 ) * 10000, weathers[ variant ], 60000000, flowing ) )
                        ++won;
                    else
                        ASSERT_TRUE( flowing );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: relaying attacker for a minute, " << names[ variant ] << ": got " << won << " of 40 links" );
                takenAtAll += won;
            }
            ASSERT_TRUE( 0 == takenAtAll );
        }

        // during a real change it can come first and be in between; when it stops passing on, the client gets the link back
        UInt32 between = 0;
        for ( UInt32 seed=1; seed<=200; ++seed )
        {
            CSimulatedRandom random;
            random.Seed( 170000 + seed );
            CMoveRun run;
            run.attacker.active = true;
            run.attacker.relay = true;
            run.attacker.copyAsIs = true;
            run.attacker.copyLinkPackets = true;
            run.Setup( 170000 + seed, 10000 + random.GetBelow( 40000 ), 0.0, 0 );
            run.AddChange( MoveStartUs + 400000 + random.GetBelow( 10000 ), 0, 0 );
            run.RunUntil( MoveStartUs + 1000000 );
            between += 100 != CSimulatedNat::GetHost( run.listener.links[ 0 ].current ) ? 1 : 0;
            run.attacker.active = false;
            run.attacker.relay = false;
            run.RunUntil( MoveStartUs + 2000000 );
            const CMoveListenerLink& link = run.listener.links[ 0 ];
            ASSERT_TRUE( 100 == CSimulatedNat::GetHost( link.current ) && link.current == link.lastAuthenticFrom && run.IsFlowing( 0, run.now - 50000 ) );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: relaying attacker in between after a real change: " << between << " of 200, all links back at the client after it stopped" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With loss, jitter, moves in short order and back, and an attacker, the link ends at the client and goes on" )
    try
    {
        CMoveFigures spaced;
        CMoveFigures quick;
        CMoveFigures attacked;
        UInt32 failed = 0;
        UInt32 linkedSpaced = 0;
        UInt32 linkedQuick = 0;
        UInt32 linkedAttacked = 0;
        for ( UInt32 seed=1; seed<=1000; ++seed )
            if ( !MoveRunLossy( 110000 + seed, false, false, spaced, linkedSpaced ) )
                ++failed;
        for ( UInt32 seed=1; seed<=1000; ++seed )
            if ( !MoveRunLossy( 120000 + seed, false, true, quick, linkedQuick ) )
                ++failed;
        for ( UInt32 seed=1; seed<=1000; ++seed )
            if ( !MoveRunLossy( 130000 + seed, true, 0 == seed % 2, attacked, linkedAttacked ) )
                ++failed;
        spaced.Log( "loss, spaced changes" );
        quick.Log( "loss, changes in short order" );
        attacked.Log( "loss and an attacker" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: token ids seen from two addresses: " << linkedSpaced << " spaced, " << linkedQuick << " in short order, " << linkedAttacked << " attacked" );
        ASSERT_TRUE( 0 == failed && 0 == spaced.stuck + quick.stuck + attacked.stuck );
        ASSERT_TRUE( 0 == linkedSpaced && linkedQuick <= 10 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The old address stays until the new one answers, and the new one gets no more than its allowance" )
    try
    {
        for ( UInt32 seed=1; seed<=200; ++seed )
        {
            CMoveRun run;
            run.listener.links[ 0 ].move.SetRepeatInterval( 40000 );
            run.clients[ 0 ].dropResponses = true;
            run.Setup( 140000 + seed, 10000, 0.0, 0 );
            run.AddChange( MoveStartUs + 300000, 0, 0 );
            run.RunUntil( MoveStartUs + 300000 + 2 * TLinkMove::ChallengeTimeoutUs );
            const CMoveListenerLink& link = run.listener.links[ 0 ];
            ASSERT_TRUE( 0 == link.moves && link.moveTimes.empty() );
            ASSERT_TRUE( 100 == CSimulatedNat::GetHost( link.current ) && link.current != link.lastAuthenticFrom );
            ASSERT_TRUE( run.IsAmplificationKept() && run.listener.repeatsSent > 0 );
            // what came from the new address was taken, what went there stayed within three times that
            ASSERT_TRUE( run.listener.challengesStarted >= 1 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A lost challenge is repeated: with repeats the move succeeds where one challenge alone fails" )
    try
    {
        UInt32 withRepeats = 0;
        UInt32 withoutRepeats = 0;
        for ( UInt32 seed=1; seed<=200; ++seed )
        {
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                CMoveRun run;
                run.listener.links[ 0 ].move.SetRepeatInterval( 60000 );
                run.listener.faults.singleChallenge = 1 == variant;
                run.Setup( 150000 + seed, 10000, 0.0, 0 );
                run.listener.faults.loseFirstChallenge = true;
                run.AddChange( MoveStartUs + 300000, 0, 0 );
                run.RunUntil( MoveStartUs + 300000 + 600000 );
                if ( 1 == run.listener.links[ 0 ].moves && run.listener.links[ 0 ].moveTimes[ 0 ] < MoveStartUs + 300000 + 300000 )
                    ++( 0 == variant ? withRepeats : withoutRepeats );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LinkMove: first challenge lost, moved within 300 ms: " << withRepeats << " of 200 with repeats, " << withoutRepeats << " without" );
        ASSERT_TRUE( 200 == withRepeats && 0 == withoutRepeats );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
