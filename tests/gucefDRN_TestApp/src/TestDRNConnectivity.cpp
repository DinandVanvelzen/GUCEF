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

#include <exception>

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

#include "TestDRNConnectivity.h"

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

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

namespace {

typedef DRN::CDRNConnectivityChecker TChecker;

static const UInt8 Key[ 32 ] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
static const UInt32 IntervalUs = TChecker::DefaultProbeIntervalUs;
static const UInt32 DurationUs = TChecker::DefaultDurationUs;
static const UInt8 KindRequest = 1;
static const UInt8 KindAnswer = 2;
static const UInt8 FlagControlling = 1;
static const UInt8 FlagChosen = 2;

/** What the mapping, or the filter, of a translation depends on */
enum EDependence
{
    INDEPENDENT = 0,
    ON_ADDRESS,
    ON_ADDRESS_AND_PORT
};

/*-------------------------------------------------------------------------*/

class CAddress
{
    public:
    UInt32 ip;
    UInt16 port;

    CAddress( void ) : ip( 0 ), port( 0 ) {}
    CAddress( UInt32 addressIp, UInt16 addressPort ) : ip( addressIp ), port( addressPort ) {}

    bool operator==( const CAddress& other ) const { return ip == other.ip && port == other.port; }

    DRN::CDRNEndpoint ToEndpoint( void ) const
    {GUCEF_TRACE;

        return DRN::CDRNEndpoint( "udp", CORE::ToString( ip >> 24 ) + "." + CORE::ToString( ( ip >> 16 ) & 255 ) + "." +
                                         CORE::ToString( ( ip >> 8 ) & 255 ) + "." + CORE::ToString( ip & 255 ) + ":" + CORE::ToString( port ) );
    }

    static CAddress FromEndpoint( const DRN::CDRNEndpoint& endpoint )
    {GUCEF_TRACE;

        UInt32 parts[ 5 ] = { 0, 0, 0, 0, 0 };
        UInt32 part = 0;
        for ( const char* c=endpoint.GetAddress().C_String(); '\0' != *c; ++c )
        {
            if ( *c >= '0' && *c <= '9' )
                parts[ part ] = parts[ part ] * 10 + (UInt32) ( *c - '0' );
            else
            if ( ++part > 4 )
                break;
        }
        return CAddress( ( parts[ 0 ] << 24 ) | ( parts[ 1 ] << 16 ) | ( parts[ 2 ] << 8 ) | parts[ 3 ], (UInt16) parts[ 4 ] );
    }
};

typedef GUCEF::vector< CAddress > TAddressVector;

static const UInt32 PublicIps[ 2 ] = { 0x05050505, 0x06060606 };
static const CAddress StunServer( 0x09090909, 3478 );
static const CAddress Victim( 0x07070707, 7777 );

/*-------------------------------------------------------------------------*/

/** The address translation of a router */
class CNat
{
    public:

    class CMapping
    {
        public:
        CAddress inside;
        CAddress destination;       /**< as far as the mapping depends on it */
        UInt16 port;
        UInt64 time;                /**< of the last datagram that left */
        TAddressVector contacted;
    };

    UInt32 ip;
    EDependence mapping;
    EDependence filter;
    UInt64 timeoutUs;
    GUCEF::vector< CMapping > mappings;
    CSimulatedRandom* random;

    CNat( void ) : ip( 0 ), mapping( INDEPENDENT ), filter( INDEPENDENT ), timeoutUs( 30000000 ), mappings(), random( GUCEF_NULL ) {}

    bool IsPortInUse( UInt16 port ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<mappings.size(); ++i )
            if ( mappings[ i ].port == port )
                return true;
        return false;
    }

    CAddress Leave( UInt64 now, const CAddress& inside, const CAddress& destination )
    {GUCEF_TRACE;

        CAddress key;
        if ( INDEPENDENT != mapping )
            key.ip = destination.ip;
        if ( ON_ADDRESS_AND_PORT == mapping )
            key.port = destination.port;
        UInt32 index = 0;
        while ( index < mappings.size() && !( mappings[ index ].inside == inside && mappings[ index ].destination == key && now < mappings[ index ].time + timeoutUs ) )
            ++index;
        if ( index == mappings.size() )
        {
            CMapping added;
            added.inside = inside;
            added.destination = key;
            do
                added.port = (UInt16) ( 20000 + random->GetNext() % 40000 );
            while ( IsPortInUse( added.port ) );
            mappings.push_back( added );
        }
        CMapping& used = mappings[ index ];
        used.time = now;
        bool known = false;
        for ( UInt32 i=0; i<used.contacted.size() && !known; ++i )
            known = used.contacted[ i ] == destination;
        if ( !known )
            used.contacted.push_back( destination );
        return CAddress( ip, used.port );
    }

    bool Enter( UInt64 now, const CAddress& source, UInt16 port, CAddress& inside ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<mappings.size(); ++i )
        {
            const CMapping& used = mappings[ i ];
            if ( used.port != port || now >= used.time + timeoutUs )
                continue;
            inside = used.inside;
            if ( INDEPENDENT == filter )
                return true;
            for ( UInt32 c=0; c<used.contacted.size(); ++c )
                if ( used.contacted[ c ].ip == source.ip && ( ON_ADDRESS == filter || used.contacted[ c ].port == source.port ) )
                    return true;
            return false;
        }
        return false;
    }
};

/*-------------------------------------------------------------------------*/

class CSetup
{
    public:
    UInt32 seed;
    bool translated[ 2 ];           /**< behind a router, or on the internet itself */
    EDependence mapping[ 2 ];
    EDependence filter[ 2 ];
    bool sameNetwork;               /**< both behind the router of side 0 */
    bool networkBlocked;            /**< nothing passes directly between the two on the same network */
    bool hairpin;
    UInt64 timeoutUs;
    Float64 loss;
    UInt32 delayUs;                 /**< one way over the internet; half of it more at random */
    UInt64 start[ 2 ];
    bool controlling[ 2 ];
    UInt32 interfaces[ 2 ];
    bool usable[ 2 ][ 8 ];          /**< what is not usable is named to the other side as well, but nothing passes */
    UInt32 interfaceDelayUs[ 2 ][ 8 ];
    UInt32 tickUs;                  /**< the time between two calls, 0 = when something is due */
    UInt32 intervalUs;
    UInt64 searchId;
    UInt32 riseUs;                  /**< what the way over the internet becomes longer when the first choice is announced */

    CSetup( UInt32 setupSeed )
        : seed( setupSeed )
        , sameNetwork( false )
        , networkBlocked( false )
        , hairpin( false )
        , timeoutUs( 30000000 )
        , loss( 0 )
        , delayUs( 20000 )
        , tickUs( 0 )
        , intervalUs( IntervalUs )
        , searchId( setupSeed )
        , riseUs( 0 )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<2; ++i )
        {
            translated[ i ] = true;
            mapping[ i ] = INDEPENDENT;
            filter[ i ] = ON_ADDRESS_AND_PORT;
            start[ i ] = 0;
            controlling[ i ] = 0 == i;
            interfaces[ i ] = 1;
            for ( UInt32 n=0; n<8; ++n )
            {
                usable[ i ][ n ] = true;
                interfaceDelayUs[ i ][ n ] = 0;
            }
        }
    }
};

/*-------------------------------------------------------------------------*/

class CDatagram
{
    public:
    UInt64 time;
    CAddress source;
    CAddress destination;
    UInt32 delivery;                /**< the side whose host gets it, 2 = the router at the address */
    CORE::CDynamicBuffer payload;
};

/*-------------------------------------------------------------------------*/

/** Two members with their routers, and somebody on the path who can record, change and send datagrams on */
class CWorld
{
    public:

    CSetup setup;
    CSimulatedRandom random;
    CNat nats[ 2 ];
    TAddressVector hosts[ 2 ];
    TChecker checkers[ 2 ];
    bool started[ 2 ];
    UInt64 now;
    GUCEF::vector< CDatagram > datagrams;       /**< under way */
    GUCEF::vector< CDatagram > recorded;        /**< as they arrived at a member, when recording */
    bool recording;
    bool checked;                               /**< physically, at the moment both had a pair */
    bool pathWorks;
    UInt32 replays;                             /**< per arriving datagram */
    UInt32 replaysAccepted;
    Float64 diverted;                           /**< the part that arrives from Victim instead */
    UInt32 divertedCount;
    UInt32 sentToVictim;
    UInt32 victimChosen;
    UInt32 sent[ 2 ];
    bool copies;                                /**< of every datagram one from Victim arrives before it */
    UInt32 lateCopies;                          /**< of every datagram that many arrive after it, each from another address */
    UInt32 lateCopyCount;
    UInt32 earlyCopies;                         /**< the same, but they arrive before it */
    bool risen;
    UInt32 tooEarly;                            /**< GetNextTime() named a time at which nothing happened, again and again */
    UInt64 finalTime[ 2 ];

    CWorld( const CSetup& worldSetup )
        : setup( worldSetup )
        , random()
        , now( 0 )
        , datagrams()
        , recorded()
        , recording( false )
        , checked( false )
        , pathWorks( false )
        , replays( 0 )
        , replaysAccepted( 0 )
        , diverted( 0 )
        , divertedCount( 0 )
        , sentToVictim( 0 )
        , victimChosen( 0 )
        , copies( false )
        , lateCopies( 0 )
        , lateCopyCount( 0 )
        , earlyCopies( 0 )
        , risen( false )
        , tooEarly( 0 )
    {GUCEF_TRACE;

        random.Seed( setup.seed );
        for ( UInt32 i=0; i<2; ++i )
        {
            nats[ i ].ip = PublicIps[ i ];
            nats[ i ].mapping = setup.mapping[ i ];
            nats[ i ].filter = setup.filter[ i ];
            nats[ i ].timeoutUs = setup.timeoutUs;
            nats[ i ].random = &random;
            started[ i ] = false;
            sent[ i ] = 0;
            finalTime[ i ] = 0;
            for ( UInt32 n=0; n<setup.interfaces[ i ]; ++n )
            {
                UInt32 ip = PublicIps[ i ] + n;
                if ( setup.translated[ i ] )
                    ip = 0 == i || setup.sameNetwork ? 0xC0A8010A + i * 10 + n : 0x0A00000A + n;
                hosts[ i ].push_back( CAddress( ip, (UInt16) ( 4000 + i ) ) );
            }
        }
        // each learns how others see it and names its addresses to the other over the relay
        for ( UInt32 i=0; i<2; ++i )
            checkers[ i ].Reset( Key, sizeof( Key ), setup.controlling[ i ], setup.searchId );
        for ( UInt32 i=0; i<2; ++i )
        {
            for ( UInt32 n=0; n<setup.interfaces[ i ]; ++n )
            {
                checkers[ i ].AddLocalCandidate( hosts[ i ][ n ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
                checkers[ 1-i ].AddRemoteCandidate( hosts[ i ][ n ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
                if ( setup.translated[ i ] )
                    checkers[ 1-i ].AddRemoteCandidate( GetNat( i ).Leave( 0, hosts[ i ][ n ], StunServer ).ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
            }
        }
    }

    CNat& GetNat( UInt32 side )
    {GUCEF_TRACE;

        return nats[ setup.sameNetwork ? 0 : side ];
    }

    /** From a member to anywhere */
    void Send( UInt32 side, const CAddress& from, const CAddress& to, const CORE::CDynamicBuffer& payload, bool lossless )
    {GUCEF_TRACE;

        CDatagram datagram;
        datagram.source = from;
        datagram.destination = to;
        datagram.payload = payload;
        datagram.delivery = 1 - side;
        UInt64 delay = setup.delayUs + random.GetNext() % ( setup.delayUs / 2 + 1 );
        const UInt8* bytes = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
        if ( payload.GetDataSize() > 1 && KindRequest == bytes[ 0 ] && 0 != ( bytes[ 1 ] & FlagChosen ) )
            risen = true;
        if ( risen )
            delay += setup.riseUs;
        bool known = false;
        for ( UInt32 n=0; n<setup.interfaces[ 1-side ]; ++n )
        {
            if ( hosts[ 1-side ][ n ] == to )
            {
                if ( !setup.usable[ 1-side ][ n ] )
                    return;
                known = true;
                delay += setup.interfaceDelayUs[ 1-side ][ n ];
            }
        }
        for ( UInt32 n=0; n<setup.interfaces[ side ]; ++n )
        {
            if ( hosts[ side ][ n ] == from )
            {
                if ( !setup.usable[ side ][ n ] )
                    return;
                delay += setup.interfaceDelayUs[ side ][ n ];
            }
        }
        if ( known && setup.sameNetwork )
        {
            if ( setup.networkBlocked )
                return;
            delay = 200 + random.GetNext() % 300;
        }
        else
        {
            if ( setup.translated[ side ] )
                datagram.source = GetNat( side ).Leave( now, from, to );
            if ( !known || setup.translated[ 1-side ] )
            {
                if ( to == Victim )
                    ++sentToVictim;
                CNat& nat = GetNat( 1-side );
                if ( !setup.translated[ 1-side ] || to.ip != nat.ip || ( setup.sameNetwork && !setup.hairpin ) )
                    return;
                datagram.delivery = 2;
            }
        }
        if ( !lossless && random.GetFraction() < setup.loss )
            return;
        datagram.time = now + delay;
        datagrams.push_back( datagram );
    }

    /** Takes the datagram that arrives first. False when it does not get in */
    bool Arrive( UInt32& side, CDatagram& datagram )
    {GUCEF_TRACE;

        UInt32 first = 0;
        for ( UInt32 i=1; i<datagrams.size(); ++i )
            if ( datagrams[ i ].time < datagrams[ first ].time )
                first = i;
        datagram = datagrams[ first ];
        datagrams.erase( datagrams.begin() + first );
        side = datagram.delivery;
        if ( 2 != side )
            return true;
        CNat& nat = nats[ setup.sameNetwork || datagram.destination.ip == nats[ 0 ].ip ? 0 : 1 ];
        CAddress inside;
        if ( !nat.Enter( now, datagram.source, datagram.destination.port, inside ) )
            return false;
        datagram.destination = inside;
        for ( side=0; side<2; ++side )
            for ( UInt32 n=0; n<setup.interfaces[ side ]; ++n )
                if ( hosts[ side ][ n ] == inside )
                    return setup.usable[ side ][ n ];
        return false;
    }

    /** Sends over the pair of one side: it has to arrive at the other one as its pair says */
    bool IsPathOpen( UInt32 side )
    {GUCEF_TRACE;

        DRN::CDRNEndpoint local[ 2 ];
        DRN::CDRNEndpoint remote[ 2 ];
        for ( UInt32 i=0; i<2; ++i )
            if ( !checkers[ i ].GetBestPair( local[ i ], remote[ i ] ) )
                return false;
        GUCEF::vector< CDatagram > others = datagrams;
        datagrams.clear();
        Send( side, CAddress::FromEndpoint( local[ side ] ), CAddress::FromEndpoint( remote[ side ] ), CORE::CDynamicBuffer(), true );
        CDatagram datagram;
        UInt32 receiver = 2;
        bool open = !datagrams.empty() && Arrive( receiver, datagram ) && 1 - side == receiver &&
                    datagram.source == CAddress::FromEndpoint( remote[ receiver ] ) && datagram.destination == CAddress::FromEndpoint( local[ receiver ] );
        datagrams = others;
        return open;
    }

    void TakeProbes( UInt32 side )
    {GUCEF_TRACE;

        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        while ( checkers[ side ].TakeProbe( now, from, to, payload ) )
        {
            ++sent[ side ];
            Send( side, CAddress::FromEndpoint( from ), CAddress::FromEndpoint( to ), payload, false );
        }
        if ( checkers[ side ].GetNextTime() <= now )
            ++tooEarly;
        if ( 0 == finalTime[ side ] && TChecker::STATE_CHECKING != checkers[ side ].GetState() )
            finalTime[ side ] = now;
    }

    void Receive( UInt32 side, CDatagram& datagram )
    {GUCEF_TRACE;

        if ( recording )
            recorded.push_back( datagram );
        bool stolen = random.GetFraction() < diverted;
        if ( stolen )
            ++divertedCount;
        for ( UInt32 i=0; i<earlyCopies; ++i )
            checkers[ side ].OnProbe( now, CAddress( Victim.ip + 1 + lateCopyCount++, Victim.port ).ToEndpoint(), datagram.destination.ToEndpoint(), datagram.payload );
        if ( copies )
            checkers[ side ].OnProbe( now, Victim.ToEndpoint(), datagram.destination.ToEndpoint(), datagram.payload );
        checkers[ side ].OnProbe( now, ( stolen ? Victim : datagram.source ).ToEndpoint(), datagram.destination.ToEndpoint(), datagram.payload );
        for ( UInt32 i=0; i<lateCopies; ++i )
            checkers[ side ].OnProbe( now, CAddress( Victim.ip + 1 + lateCopyCount++, Victim.port ).ToEndpoint(), datagram.destination.ToEndpoint(), datagram.payload );
        for ( UInt32 i=0; i<replays && !recorded.empty(); ++i )
        {
            const CDatagram& old = recorded[ random.GetNext() % recorded.size() ];
            UInt32 target = random.GetNext() % 2;
            if ( !started[ target ] )
                continue;
            // to the one who got it before, and to the one who sent it
            if ( checkers[ target ].OnProbe( now, ( 0 == i % 2 ? Victim : old.source ).ToEndpoint(), hosts[ target ][ 0 ].ToEndpoint(), old.payload ) )
                ++replaysAccepted;
        }
        DRN::CDRNEndpoint local;
        DRN::CDRNEndpoint remote;
        for ( UInt32 i=0; i<2; ++i )
            if ( checkers[ i ].GetBestPair( local, remote ) && CAddress::FromEndpoint( remote ) == Victim )
                ++victimChosen;
    }

    /** Until the time, or until both sides are done */
    void Run( UInt64 until )
    {GUCEF_TRACE;

        while ( now < until && tooEarly < 1000 )
        {
            UInt64 next = until;
            for ( UInt32 i=0; i<2; ++i )
            {
                UInt64 time = started[ i ] ? checkers[ i ].GetNextTime() : setup.start[ i ];
                if ( time < next )
                    next = time;
            }
            for ( UInt32 i=0; i<datagrams.size(); ++i )
                if ( datagrams[ i ].time < next )
                    next = datagrams[ i ].time;
            if ( setup.tickUs > 0 )
                next = ( next + setup.tickUs - 1 ) / setup.tickUs * setup.tickUs;
            if ( next > now )
                now = next;
            for ( UInt32 i=0; i<2; ++i )
            {
                if ( !started[ i ] && now >= setup.start[ i ] )
                {
                    checkers[ i ].Start( now, setup.intervalUs, DurationUs );
                    started[ i ] = true;
                }
            }
            bool arrived = true;
            while ( arrived )
            {
                arrived = false;
                for ( UInt32 i=0; i<datagrams.size() && !arrived; ++i )
                    arrived = datagrams[ i ].time <= now;
                UInt32 side = 0;
                CDatagram datagram;
                if ( arrived && Arrive( side, datagram ) && started[ side ] )
                {
                    Receive( side, datagram );
                    TakeProbes( side );
                }
            }
            for ( UInt32 i=0; i<2; ++i )
                if ( started[ i ] )
                    TakeProbes( i );
            if ( !checked && AreConnected() )
            {
                checked = true;
                pathWorks = IsPathOpen( 0 ) && IsPathOpen( 1 );
            }
            if ( started[ 0 ] && started[ 1 ] && datagrams.empty() && TChecker::STATE_CHECKING != checkers[ 0 ].GetState() &&
                 TChecker::STATE_CHECKING != checkers[ 1 ].GetState() )
                break;
        }
    }

    bool AreConnected( void ) const
    {GUCEF_TRACE;

        return TChecker::STATE_CONNECTED == checkers[ 0 ].GetState() && TChecker::STATE_CONNECTED == checkers[ 1 ].GetState();
    }

    bool HaveFailed( void ) const
    {GUCEF_TRACE;

        return TChecker::STATE_FAILED == checkers[ 0 ].GetState() && TChecker::STATE_FAILED == checkers[ 1 ].GetState();
    }

    /** Both have the same path and it works, or neither has one */
    bool DoAgree( void ) const
    {GUCEF_TRACE;

        return AreConnected() ? pathWorks : HaveFailed();
    }

    bool IsChosen( UInt32 side, const CAddress& local, const CAddress& remote ) const
    {GUCEF_TRACE;

        DRN::CDRNEndpoint chosenLocal;
        DRN::CDRNEndpoint chosenRemote;
        return checkers[ side ].GetBestPair( chosenLocal, chosenRemote ) &&
               chosenLocal == local.ToEndpoint() && chosenRemote == remote.ToEndpoint();
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Which translations a direct path exists through, by what the datagrams do.
 *  - Both mappings the same for everybody: each side opens its filter for the address the other one named.
 *  - One mapping depends on the destination: the port it gets towards the other side is only known from a datagram that
 *    arrives, so the filter of the other side must not ask for the port.
 *  - Both depend on it: one side has to let in everything for the first datagram, the other one must not ask for the
 *    port, and when both get a new port for every port neither ever knows the current one.
 */
static bool
CanConnect( EDependence mappingA, EDependence filterA, EDependence mappingB, EDependence filterB )
{GUCEF_TRACE;

    if ( INDEPENDENT == mappingA && INDEPENDENT == mappingB )
        return true;
    if ( INDEPENDENT == mappingA )
        return ON_ADDRESS_AND_PORT != filterA;
    if ( INDEPENDENT == mappingB )
        return ON_ADDRESS_AND_PORT != filterB;
    if ( ON_ADDRESS_AND_PORT == mappingA && ON_ADDRESS_AND_PORT == mappingB )
        return false;
    return ( INDEPENDENT == filterA && ON_ADDRESS_AND_PORT != filterB ) || ( INDEPENDENT == filterB && ON_ADDRESS_AND_PORT != filterA );
}

/*-------------------------------------------------------------------------*/

/** A probe as the other member, who has the key, can make it */
static void
MakeProbe( UInt8 kind, UInt8 flags, UInt32 number, UInt64 senderId, UInt64 value, CORE::CDynamicBuffer& payload, UInt64 searchId = 0 )
{GUCEF_TRACE;

    static const char info[] = "DRN path probe";
    UInt8 key[ 32 ];
    UInt8 tag[ 32 ];
    UInt8 salt[ 8 ];
    for ( UInt32 i=0; i<8; ++i )
        salt[ i ] = (UInt8) ( searchId >> ( 56 - 8 * i ) );
    CORE::CHkdfSha256::Derive( salt, sizeof( salt ), Key, sizeof( Key ), info, sizeof( info ) - 1, key, sizeof( key ) );
    payload.SetDataSize( 0 );
    DRN::CDRNWireWriter writer( payload );
    writer.WriteUInt8( kind );
    writer.WriteUInt8( flags );
    writer.WriteUInt32( number );
    writer.WriteUInt64( senderId );
    writer.WriteUInt64( value );
    CORE::CHmacSha256::Mac( key, sizeof( key ), payload.GetConstBufferPtr(), writer.GetOffset(), tag );
    writer.WriteBytes( tag, 16 );
}

/*-------------------------------------------------------------------------*/

static bool
ReadProbe( const CORE::CDynamicBuffer& payload, UInt8& kind, UInt8& flags, UInt32& number, UInt64& value )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( payload );
    UInt64 senderId = 0;
    return reader.ReadUInt8( kind ) && reader.ReadUInt8( flags ) && reader.ReadUInt32( number ) && reader.ReadUInt64( senderId ) && reader.ReadUInt64( value );
}

/*-------------------------------------------------------------------------*/

/** How long it took until both sides had the pair */
class CTimes
{
    public:

    CTimes( void ) : m_count( 0 ), m_sum( 0 ), m_max( 0 )
    {GUCEF_TRACE;

        memset( m_steps, 0, sizeof( m_steps ) );
    }

    void Add( const CWorld& world )
    {GUCEF_TRACE;

        UInt64 timeMs = ( world.finalTime[ 0 ] > world.finalTime[ 1 ] ? world.finalTime[ 0 ] : world.finalTime[ 1 ] ) / 1000;
        ++m_count;
        m_sum += timeMs;
        if ( timeMs > m_max )
            m_max = timeMs;
        ++m_steps[ timeMs / 10 < 999 ? timeMs / 10 : 999 ];
    }

    UInt64 GetAverage( void ) const
    {GUCEF_TRACE;

        return m_count > 0 ? m_sum / m_count : 0;
    }

    CORE::CString Describe( void ) const
    {GUCEF_TRACE;

        UInt32 seen = 0;
        UInt32 step = 0;
        while ( step < 999 && ( seen += m_steps[ step ] ) * 100 < m_count * 99 )
            ++step;
        return CORE::ToString( m_count ) + " connections, average " + CORE::ToString( GetAverage() ) + " ms, 99 % within " +
               CORE::ToString( ( step + 1 ) * 10 ) + " ms, longest " + CORE::ToString( m_max ) + " ms";
    }

    private:

    UInt32 m_count;
    UInt64 m_sum;
    UInt64 m_max;
    UInt32 m_steps[ 1000 ];
};

/*-------------------------------------------------------------------------*/

static const char* const DependenceNames[] = { "independent", "address", "address+port" };

}; /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNConnectivityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Connectivity" );

    GUCEF_TESTFW_TESTCASE( "Every combination of address translations connects exactly when a path exists" )
    try
    {
        UInt32 wrong = 0;
        UInt32 disagree = 0;
        UInt32 early = 0;
        CTimes times;
        for ( UInt32 mix=0; mix<81; ++mix )
        {
            EDependence kinds[ 4 ] = { (EDependence) ( mix / 27 ), (EDependence) ( mix / 9 % 3 ), (EDependence) ( mix / 3 % 3 ), (EDependence) ( mix % 3 ) };
            bool expected = CanConnect( kinds[ 0 ], kinds[ 1 ], kinds[ 2 ], kinds[ 3 ] );
            UInt32 connected = 0;
            static const UInt32 runs = 40;
            for ( UInt32 run=0; run<runs; ++run )
            {
                CSetup setup( mix * 1000 + run );
                for ( UInt32 i=0; i<2; ++i )
                {
                    setup.mapping[ i ] = kinds[ i * 2 ];
                    setup.filter[ i ] = kinds[ i * 2 + 1 ];
                    setup.controlling[ i ] = i == run % 2;
                }
                setup.loss = 0.05 * ( run % 3 );
                setup.delayUs = 5000 + ( run % 8 ) * 20000;
                CWorld world( setup );
                world.Run( 2 * DurationUs );
                if ( world.AreConnected() )
                {
                    ++connected;
                    times.Add( world );
                }
                if ( !world.DoAgree() )
                    ++disagree;
                early += world.tooEarly;
            }
            if ( connected != ( expected ? runs : 0 ) )
            {
                ++wrong;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mapping " << DependenceNames[ kinds[ 0 ] ] << " filter " << DependenceNames[ kinds[ 1 ] ] << " with mapping " <<
                                 DependenceNames[ kinds[ 2 ] ] << " filter " << DependenceNames[ kinds[ 3 ] ] << ": " << connected << " of " << runs << " connected" );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Address translations: " << times.Describe() );
        ASSERT_TRUE( 0 == wrong );
        ASSERT_TRUE( 0 == disagree );
        ASSERT_TRUE( 0 == early );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A side on the internet itself is reached through every address translation" )
    try
    {
        for ( UInt32 mix=0; mix<18; ++mix )
        {
            CSetup setup( mix );
            setup.translated[ mix % 2 ] = false;
            setup.mapping[ 1 - mix % 2 ] = (EDependence) ( mix / 6 );
            setup.filter[ 1 - mix % 2 ] = (EDependence) ( mix / 2 % 3 );
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Behind one router the local network is used, otherwise the way back through the router" )
    try
    {
        for ( UInt32 run=0; run<300; ++run )
        {
            CSetup setup( run );
            setup.sameNetwork = true;
            setup.hairpin = true;
            setup.delayUs = 1 + run % 3 * 1000;       // the router answers about as fast as the other side
            setup.loss = 0.1 * ( run % 2 );
            {
                CWorld world( setup );
                world.Run( 2 * DurationUs );
                ASSERT_TRUE( world.AreConnected() && world.pathWorks );
                if ( 0 == run % 2 )
                {
                    ASSERT_TRUE( world.IsChosen( 0, world.hosts[ 0 ][ 0 ], world.hosts[ 1 ][ 0 ] ) );
                    ASSERT_TRUE( world.IsChosen( 1, world.hosts[ 1 ][ 0 ], world.hosts[ 0 ][ 0 ] ) );
                }
            }
            setup.networkBlocked = true;
            {
                CWorld world( setup );
                world.Run( 2 * DurationUs );
                ASSERT_TRUE( world.AreConnected() && world.pathWorks );
            }
            setup.hairpin = false;
            if ( run < 20 )
            {
                CWorld world( setup );
                world.Run( 2 * DurationUs );
                ASSERT_TRUE( world.HaveFailed() );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The local network goes first also when its first probes are lost" )
    try
    {
        // the translated path answers at once; the local one only to the second probe
        TChecker near;
        TChecker far;
        CAddress ends[ 2 ] = { CAddress( 0xC0A80101, 1 ), CAddress( 0xC0A80102, 2 ) };
        CAddress outside( PublicIps[ 0 ], 5 );
        near.Reset( Key, sizeof( Key ), true, 0 );
        far.Reset( Key, sizeof( Key ), false, 0 );
        near.AddLocalCandidate( ends[ 0 ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
        near.AddRemoteCandidate( ends[ 1 ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
        near.AddRemoteCandidate( outside.ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
        far.AddLocalCandidate( ends[ 1 ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
        near.Start( 0, IntervalUs, DurationUs );
        far.Start( 0, IntervalUs, DurationUs );
        bool lost = false;
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        for ( UInt64 time=0; time<1000000; time+=1000 )
        {
            while ( near.TakeProbe( time, from, to, payload ) )
            {
                if ( !lost && to == ends[ 1 ].ToEndpoint() )
                {
                    lost = true;
                    continue;
                }
                far.OnProbe( time, to == outside.ToEndpoint() ? outside.ToEndpoint() : from, ends[ 1 ].ToEndpoint(), payload );
            }
            while ( far.TakeProbe( time, from, to, payload ) )
                near.OnProbe( time + 500, to == outside.ToEndpoint() ? to : from, ends[ 0 ].ToEndpoint(), payload );
        }
        ASSERT_TRUE( lost && near.GetBestPair( from, to ) && to == ends[ 1 ].ToEndpoint() );
        ASSERT_TRUE( far.GetBestPair( from, to ) && to == ends[ 0 ].ToEndpoint() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Of several paths the one with the lowest delay is chosen, soon after the first answer" )
    try
    {
        for ( UInt32 run=0; run<200; ++run )
        {
            CSetup setup( run );
            setup.translated[ 0 ] = false;
            setup.translated[ 1 ] = false;
            setup.interfaces[ 0 ] = 2;
            setup.interfaces[ 1 ] = 2;
            setup.delayUs = 10000 + run * 500;
            UInt32 slow[ 2 ] = { run % 2, run / 2 % 2 };
            for ( UInt32 i=0; i<2; ++i )
            {
                setup.controlling[ i ] = i == run / 4 % 2;
                setup.interfaceDelayUs[ i ][ slow[ i ] ] = setup.delayUs;
            }
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
            for ( UInt32 i=0; i<2; ++i )
            {
                ASSERT_TRUE( world.IsChosen( i, world.hosts[ i ][ 1 - slow[ i ] ], world.hosts[ 1-i ][ 1 - slow[ 1-i ] ] ) );
                UInt32 rtt = world.checkers[ i ].GetBestPairRtt();
                ASSERT_TRUE( rtt >= 2 * setup.delayUs && rtt <= 3 * setup.delayUs );
                // probes for four pairs, the answer, the wait for a better one, telling it and hearing back
                ASSERT_TRUE( world.finalTime[ i ] <= 200000 + 4 * IntervalUs + 9 * (UInt64) setup.delayUs );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Both sides agree with every third datagram lost, whoever starts first" )
    try
    {
        UInt32 connected = 0;
        UInt32 disagree = 0;
        static const UInt32 runs = 4000;
        for ( UInt32 run=0; run<runs; ++run )
        {
            CSetup setup( 100000 + run );
            setup.loss = 0.3;
            setup.delayUs = 1000 + ( run % 10 ) * 15000;
            setup.filter[ 0 ] = (EDependence) ( run % 3 );
            setup.filter[ 1 ] = (EDependence) ( run / 3 % 3 );
            setup.controlling[ 0 ] = 0 == run / 9 % 2;
            setup.controlling[ 1 ] = !setup.controlling[ 0 ];
            setup.start[ run / 18 % 2 ] = ( run % 7 ) * 500000;
            CWorld world( setup );
            world.Run( 3 * DurationUs );
            if ( world.AreConnected() )
                ++connected;
            if ( !world.DoAgree() )
                ++disagree;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "With 30 % loss " << connected << " of " << runs << " connected, " << disagree << " without agreement" );
        ASSERT_TRUE( 0 == disagree );
        ASSERT_TRUE( connected >= runs * 99 / 100 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Both sides agree when the time of one of them ends during the search" )
    try
    {
        UInt32 connected = 0;
        UInt32 failed = 0;
        for ( UInt32 run=0; run<2000; ++run )
        {
            CSetup setup( 200000 + run );
            setup.loss = 0.2;
            setup.delayUs = 1000 + ( run % 10 ) * 15000;
            setup.controlling[ 0 ] = 0 == run % 2;
            setup.controlling[ 1 ] = !setup.controlling[ 0 ];
            setup.start[ run / 2 % 2 ] = DurationUs - 1500000 + run * 800;
            CWorld world( setup );
            world.Run( 3 * DurationUs );
            ASSERT_TRUE( world.DoAgree() );
            if ( world.AreConnected() )
                ++connected;
            else
                ++failed;
        }
        ASSERT_TRUE( connected > 100 && failed > 100 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "When both or neither want to choose their ids decide" )
    try
    {
        for ( UInt32 run=0; run<400; ++run )
        {
            CSetup setup( 300000 + run );
            setup.loss = 0.1 * ( run % 3 );
            setup.controlling[ 0 ] = 0 == run % 2;
            setup.controlling[ 1 ] = setup.controlling[ 0 ];
            setup.mapping[ 0 ] = (EDependence) ( run / 2 % 3 );
            setup.filter[ 1 ] = ON_ADDRESS;
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mappings that end after a short time" )
    try
    {
        UInt32 connected = 0;
        for ( UInt32 run=0; run<300; ++run )
        {
            CSetup setup( 400000 + run );
            setup.timeoutUs = 1000000;
            setup.loss = 0.1;
            setup.filter[ 1 ] = ON_ADDRESS;
            setup.mapping[ 0 ] = (EDependence) ( run % 3 );
            setup.start[ run / 3 % 2 ] = ( run % 5 ) * 200000;
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.DoAgree() );
            if ( world.AreConnected() )
                ++connected;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Mappings of one second: " << connected << " of 300 connected" );
        ASSERT_TRUE( connected >= 295 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A chosen path that stops working before it is confirmed is replaced by another one" )
    try
    {
        for ( UInt32 run=0; run<50; ++run )
        {
            CSetup setup( 500000 + run );
            setup.translated[ 0 ] = false;
            setup.translated[ 1 ] = false;
            setup.interfaces[ 0 ] = 2;
            setup.interfaces[ 1 ] = 2;
            setup.interfaceDelayUs[ 0 ][ 1 ] = 20000;
            setup.interfaceDelayUs[ 1 ][ 1 ] = 20000;
            CWorld world( setup );
            // the fast interface of side 0 loses every datagram that says its pair is chosen
            while ( world.now < 2 * DurationUs && !world.HaveFailed() && !world.AreConnected() )
            {
                for ( UInt32 i=(UInt32) world.datagrams.size(); i>0; --i )
                {
                    UInt8 flags = static_cast< const UInt8* >( world.datagrams[ i-1 ].payload.GetConstBufferPtr() )[ 1 ];
                    if ( 0 != ( flags & FlagChosen ) && world.datagrams[ i-1 ].source == world.hosts[ 0 ][ 0 ] )
                        world.datagrams.erase( world.datagrams.begin() + ( i-1 ) );
                }
                world.Run( world.now + 1000 );
            }
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
            DRN::CDRNEndpoint local;
            DRN::CDRNEndpoint remote;
            ASSERT_TRUE( world.checkers[ 0 ].GetBestPair( local, remote ) && local == world.hosts[ 0 ][ 1 ].ToEndpoint() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without a path it fails when the time is up, for good" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "5.5.5.5:5" ), DRN::DRN_CANDIDATE_REFLEXIVE );
        ASSERT_TRUE( TChecker::STATE_IDLE == checker.GetState() && DRN::DRN_TIME_NEVER == checker.GetNextTime() );
        checker.Start( 1000, IntervalUs, DurationUs );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        UInt64 time = 1000;
        UInt32 probes = 0;
        UInt32 steps = 0;
        while ( DRN::DRN_TIME_NEVER != checker.GetNextTime() && ++steps < 1000 )
        {
            ASSERT_TRUE( checker.GetNextTime() >= time && TChecker::STATE_CHECKING == checker.GetState() );
            time = checker.GetNextTime();
            while ( checker.TakeProbe( time, from, to, payload ) )
                ++probes;
        }
        ASSERT_TRUE( 1000 + (UInt64) DurationUs == time && TChecker::STATE_FAILED == checker.GetState() );
        ASSERT_TRUE( probes >= 20 && probes <= 30 );
        ASSERT_TRUE( !checker.GetBestPair( from, to ) && 0 == checker.GetBestPairRtt() );
        MakeProbe( KindRequest, 0, 1, 77, 0, payload );
        ASSERT_TRUE( !checker.OnProbe( time + 1, to, local, payload ) && !checker.TakeProbe( time + 1, from, to, payload ) );

        // time that passes without a call counts as well
        checker.Reset( Key, sizeof( Key ), true, 0 );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        ASSERT_TRUE( !checker.OnProbe( DurationUs, DRN::CDRNEndpoint( "udp", "5.5.5.5:5" ), local, payload ) );
        ASSERT_TRUE( TChecker::STATE_FAILED == checker.GetState() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without a usable key there is no search" )
    try
    {
        for ( UInt32 size=0; size<=TChecker::MinKeySize; ++size )
        {
            TChecker checker;
            checker.Reset( size > 0 ? Key : GUCEF_NULL, size, true, 0 );
            checker.Start( 0, IntervalUs, DurationUs );
            ASSERT_TRUE( ( size < TChecker::MinKeySize ? TChecker::STATE_FAILED : TChecker::STATE_CHECKING ) == checker.GetState() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The order and the pace of the first probes" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "192.168.1.1:1" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "[2001:db8::1]:1" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "9.9.9.9:1" ), DRN::DRN_CANDIDATE_REFLEXIVE );     // nothing leaves from it
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "5.5.5.5:5" ), DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "5.5.5.5:6" ), DRN::DRN_CANDIDATE_MAPPED );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "192.168.1.5:5" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "10.0.0.5:5" ), DRN::DRN_CANDIDATE_LOCAL );       // another network
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "[2001:db8::5]:5" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "[2001:DB8:0:0::5]:5" ), DRN::DRN_CANDIDATE_LOCAL );     // the same one
        checker.Start( 0, IntervalUs, DurationUs );
        static const char* const expected[] = { "[2001:DB8:0:0::5]:5", "192.168.1.5:5", "5.5.5.5:6", "5.5.5.5:5", "10.0.0.5:5", "[2001:DB8:0:0::5]:5" };
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<6; ++i )
        {
            ASSERT_TRUE( checker.TakeProbe( (UInt64) i * IntervalUs, from, to, payload ) );
            ASSERT_TRUE( to.GetAddress() == expected[ i ] );
            ASSERT_TRUE( from.GetAddress() == ( '[' == expected[ i ][ 0 ] ? "[2001:db8::1]:1" : "192.168.1.1:1" ) );
            ASSERT_TRUE( TChecker::ProbeSize == payload.GetDataSize() );
            ASSERT_TRUE( !checker.TakeProbe( (UInt64) ( i + 1 ) * IntervalUs - 1, from, to, payload ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two members with only IPv6 connect" )
    try
    {
        TChecker ends[ 2 ];
        DRN::CDRNEndpoint addresses[ 2 ] = { DRN::CDRNEndpoint( "udp", "[2001:db8::1]:1" ), DRN::CDRNEndpoint( "udp", "[2001:db8::2]:2" ) };
        DRN::CDRNEndpoint named[ 2 ] = { DRN::CDRNEndpoint( "udp", "[2001:0DB8:0::1]:1" ), DRN::CDRNEndpoint( "udp", "[2001:db8:0:0:0:0:0:2]:2" ) };
        for ( UInt32 i=0; i<2; ++i )
        {
            ends[ i ].Reset( Key, sizeof( Key ), 0 == i, 0 );
            ends[ i ].AddLocalCandidate( addresses[ i ], DRN::DRN_CANDIDATE_LOCAL );
            ends[ i ].AddRemoteCandidate( named[ 1-i ], DRN::DRN_CANDIDATE_LOCAL );
            ends[ i ].Start( 0, IntervalUs, DurationUs );
        }
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        UInt32 probes = 0;
        for ( UInt64 time=0; time<500000; time+=1000 )
            for ( UInt32 i=0; i<2; ++i )
                while ( ends[ i ].TakeProbe( time, from, to, payload ) )
                {
                    ++probes;
                    ends[ 1-i ].OnProbe( time + 500, from, addresses[ 1-i ], payload );
                }
        for ( UInt32 i=0; i<2; ++i )
            ASSERT_TRUE( ends[ i ].GetBestPair( from, to ) && from == addresses[ i ] && to == addresses[ 1-i ] );
        ASSERT_TRUE( probes < 12 );         // it is one pair, however it is written
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Forged and changed probes change nothing" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), false, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        DRN::CDRNEndpoint remote( "udp", "5.5.5.5:5" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        CORE::CDynamicBuffer good;
        MakeProbe( KindRequest, FlagControlling, 1, 77, 0, good );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        for ( UInt32 bit=0; bit<good.GetDataSize() * 8; ++bit )
        {
            payload = good;
            static_cast< UInt8* >( payload.GetBufferPtr() )[ bit / 8 ] ^= (UInt8) ( 1 << ( bit % 8 ) );
            ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        }
        CSimulatedRandom random;
        for ( UInt32 size=0; size<200; ++size )
        {
            payload = good;
            payload.SetDataSize( size );
            for ( UInt32 i=good.GetDataSize(); i<size; ++i )
                static_cast< UInt8* >( payload.GetBufferPtr() )[ i ] = (UInt8) random.GetNext();
            if ( size != good.GetDataSize() )
                ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        }
        ASSERT_TRUE( !checker.TakeProbe( 0, from, to, payload ) );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, DRN::CDRNEndpoint( "udp", "192.168.1.1:2" ), good ) );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, good ) && !checker.OnProbe( 0, remote, local, good ) && 0 == checker.GetNextTime() );
        // it is answered with as many bytes, and an address only known from one request gets one probe besides
        ASSERT_TRUE( checker.TakeProbe( 0, from, to, payload ) && to == remote && good.GetDataSize() == payload.GetDataSize() );
        UInt32 probes = 0;
        for ( UInt64 time=0; time<DurationUs; time+=IntervalUs )
            while ( checker.TakeProbe( time, from, to, payload ) )
                ++probes;
        ASSERT_TRUE( 1 == probes );

        // unknown kinds and an answer nobody asked for
        checker.Reset( Key, sizeof( Key ), false, 0 );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( remote, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        UInt8 kind = 0;
        UInt8 flags = 0;
        UInt32 number = 0;
        UInt64 id = 0;
        ASSERT_TRUE( checker.TakeProbe( 0, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && KindRequest == kind && 0 == flags );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );       // its own one, sent back
        MakeProbe( 3, FlagControlling, 1, 77, id, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindAnswer, FlagControlling, number + 1, 77, id, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindAnswer, FlagControlling, number, 77, id + 1, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindAnswer, FlagControlling, number, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) && !checker.OnProbe( 0, remote, local, payload ) );
        // another one with the same key, and an old number
        MakeProbe( KindRequest, FlagControlling, 1000, 78, id, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 1000, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 900, 77, id, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 990, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) && !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 1010, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 1005, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) && !checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 2000, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 0, remote, local, payload ) );
        MakeProbe( KindRequest, FlagControlling, 1900, 77, id, payload );
        ASSERT_TRUE( !checker.OnProbe( 0, remote, local, payload ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The other side only follows a choice for a path it has checked itself, and never an older one" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), false, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        DRN::CDRNEndpoint remotes[ 2 ] = { DRN::CDRNEndpoint( "udp", "5.5.5.5:5" ), DRN::CDRNEndpoint( "udp", "5.5.5.5:6" ) };
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( remotes[ 0 ], DRN::DRN_CANDIDATE_MAPPED );
        checker.AddRemoteCandidate( remotes[ 1 ], DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.Start( 0, IntervalUs, DurationUs );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        UInt8 kind = 0;
        UInt8 flags = 0;
        UInt32 number = 0;
        UInt64 id = 0;
        ASSERT_TRUE( checker.TakeProbe( 0, from, to, payload ) && to == remotes[ 0 ] && ReadProbe( payload, kind, flags, number, id ) );
        UInt64 value = id;
        CORE::CDynamicBuffer choice;
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 10, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 1000, remotes[ 0 ], local, choice ) && TChecker::STATE_CHECKING == checker.GetState() );
        ASSERT_TRUE( checker.TakeProbe( 1000, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && KindAnswer == kind && 0 == flags );
        MakeProbe( KindAnswer, FlagControlling, 1, 77, value, payload );
        ASSERT_TRUE( checker.OnProbe( 2000, remotes[ 0 ], local, payload ) && TChecker::STATE_CHECKING == checker.GetState() );
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 11, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 3000, remotes[ 0 ], local, choice ) && TChecker::STATE_CONNECTED == checker.GetState() );
        ASSERT_TRUE( checker.TakeProbe( 3000, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && KindAnswer == kind && FlagChosen == flags );
        ASSERT_TRUE( checker.GetBestPair( from, to ) && to == remotes[ 0 ] && 2000 == checker.GetBestPairRtt() );

        // told another one it checks that too, also when it already has a pair
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 20, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 30000, remotes[ 1 ], local, choice ) && checker.GetBestPair( from, to ) && to == remotes[ 0 ] );
        ASSERT_TRUE( checker.TakeProbe( 30000, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && KindAnswer == kind && 0 == flags );
        ASSERT_TRUE( checker.TakeProbe( 30000, from, to, payload ) && to == remotes[ 1 ] && ReadProbe( payload, kind, flags, number, id ) && KindRequest == kind );
        MakeProbe( KindAnswer, FlagControlling, number, 77, id, payload );
        ASSERT_TRUE( checker.OnProbe( 31000, remotes[ 1 ], local, payload ) && checker.GetBestPair( from, to ) && to == remotes[ 0 ] );
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 21, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 31000, remotes[ 1 ], local, choice ) && checker.GetBestPair( from, to ) && to == remotes[ 1 ] );
        ASSERT_TRUE( checker.TakeProbe( 31000, from, to, payload ) );
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 15, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 32000, remotes[ 0 ], local, choice ) && checker.GetBestPair( from, to ) && to == remotes[ 1 ] );
        ASSERT_TRUE( checker.TakeProbe( 32000, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && KindAnswer == kind && 0 == flags );
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 22, 77, id, choice );
        ASSERT_TRUE( checker.OnProbe( 33000, remotes[ 1 ], local, choice ) );
        ASSERT_TRUE( checker.TakeProbe( 33000, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) && FlagChosen == flags );
        ASSERT_TRUE( !checker.TakeProbe( 1000000, from, to, payload ) && DRN::DRN_TIME_NEVER == checker.GetNextTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Recorded probes sent again, of this search and of an earlier one, change nothing" )
    try
    {
        UInt32 before = 0;
        for ( UInt32 run=0; run<300; ++run )
        {
            CSetup setup( 600000 + run );
            setup.loss = 0.1 * ( run % 3 );
            setup.mapping[ 0 ] = (EDependence) ( run % 3 );
            setup.filter[ 1 ] = ON_ADDRESS;
            CWorld first( setup );
            first.recording = true;
            first.Run( 2 * DurationUs );
            before += (UInt32) first.recorded.size();

            // the same key again: everything of the first search, to both sides, before and during the second one
            setup.searchId += 1000000;
            CWorld second( setup );
            second.recorded = first.recorded;
            second.recording = true;
            second.replays = 4;
            second.Run( 2 * DurationUs );
            ASSERT_TRUE( second.AreConnected() && second.pathWorks );
            ASSERT_TRUE( 0 == second.victimChosen );
            ASSERT_TRUE( second.sentToVictim <= second.replaysAccepted );
        }
        ASSERT_TRUE( before > 3000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes sent on from another address neither aim the link nor a flood at it" )
    try
    {
        UInt32 stolen = 0;
        UInt32 connected = 0;
        for ( UInt32 run=0; run<500; ++run )
        {
            CSetup setup( 700000 + run );
            CWorld world( setup );
            world.diverted = 0.4;
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.DoAgree() && 0 == world.victimChosen );
            ASSERT_TRUE( world.sentToVictim <= 2 * world.divertedCount );
            stolen += world.divertedCount;
            if ( world.AreConnected() )
                ++connected;
        }
        ASSERT_TRUE( stolen > 500 && connected >= 495 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Addresses a hostile member names get little, and some nothing" )
    try
    {
        static const char* const refused[] = { "example.com:80", "5.5.5.5", "5.5.5.5:0", "5.5.5.5:70000", "5.5.5.5:5x", "5.5.5:5", "0.0.0.0:5", "0.1.2.3:5", "127.0.0.1:5",
            "169.254.1.1:5", "224.0.0.1:5", "239.255.255.250:1900", "255.255.255.255:5", "[::]:5", "[::1]:5", "[ff02::1]:5", "[fe80::1]:5", "[2001:db8::7%2]:5",
            "[::ffff:127.0.0.1]:5", "[2001:db8::7]", "[2001:db8::7:5", "2001:db8::7:5", ":5", "[]:5", "192.168.1.1:1" };
        TChecker checker;
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "192.168.1.1:1" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "[2001:db8::1]:1" ), DRN::DRN_CANDIDATE_LOCAL );
        for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", refused[ i ] ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "tcp", "5.5.5.5:5" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        for ( UInt64 time=0; time<DurationUs; time+=IntervalUs )
            ASSERT_TRUE( !checker.TakeProbe( time, from, to, payload ) );

        // a name is not looked up, also not when the local end has one
        checker.Reset( Key, sizeof( Key ), true, 0 );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "localhost:1" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( DRN::CDRNEndpoint( "udp", "example.com:80" ), DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        ASSERT_TRUE( !checker.TakeProbe( 0, from, to, payload ) );

        // what can be reached without a router goes first, whenever it was named
        checker.Reset( Key, sizeof( Key ), true, 0 );
        for ( UInt32 i=0; i<TChecker::MaxLocalCandidates; ++i )
            checker.AddLocalCandidate( CAddress( 0xC0A80101 + i, 1 ).ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
        for ( UInt32 i=0; i<TChecker::MaxNamedCandidates; ++i )
            checker.AddRemoteCandidate( CAddress( Victim.ip + i, 1 ).ToEndpoint(), i + 1 < TChecker::MaxNamedCandidates ? DRN::DRN_CANDIDATE_REFLEXIVE : DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        UInt32 toReachable = 0;
        for ( UInt32 i=0; i<2 * TChecker::MaxLocalCandidates; ++i )
            if ( checker.TakeProbe( i * IntervalUs, from, to, payload ) && to == CAddress( Victim.ip + TChecker::MaxNamedCandidates - 1, 1 ).ToEndpoint() )
                ++toReachable;
        ASSERT_TRUE( TChecker::MaxLocalCandidates == toReachable );

        // thousands of ports of one host, then of many hosts
        for ( UInt32 many=0; many<2; ++many )
        {
            checker.Reset( Key, sizeof( Key ), true, 0 );
            for ( UInt32 i=0; i<20; ++i )
                checker.AddLocalCandidate( CAddress( 0xC0A80101 + i, 1 ).ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
            for ( UInt32 i=0; i<5000; ++i )
                checker.AddRemoteCandidate( CAddress( Victim.ip + many * i, (UInt16) ( 1 + i ) ).ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
            checker.Start( 0, IntervalUs, DurationUs );
            UInt32 total = 0;
            UInt32 toVictim = 0;
            UInt32 inFirstSecond = 0;
            TAddressVector targets;
            for ( UInt64 time=0; time<=DurationUs; time+=1000 )
            {
                while ( checker.TakeProbe( time, from, to, payload ) )
                {
                    CAddress target = CAddress::FromEndpoint( to );
                    ++total;
                    if ( Victim.ip == target.ip )
                    {
                        ++toVictim;
                        if ( time < 1000000 )
                            ++inFirstSecond;
                    }
                    bool known = false;
                    for ( UInt32 i=0; i<targets.size() && !known; ++i )
                        known = targets[ i ] == target;
                    if ( !known )
                        targets.push_back( target );
                }
            }
            ASSERT_TRUE( total <= DurationUs / IntervalUs && targets.size() <= TChecker::MaxNamedCandidates && targets.size() > 5 );
            ASSERT_TRUE( toVictim <= TChecker::MaxProbesToSilentHost && inFirstSecond <= 1000000 / IntervalUs + 1 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A hostile member with the key gets no more out of it than it sends" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), false, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        DRN::CDRNEndpoint own( "udp", "5.5.5.5:5" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( own, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        UInt8 kind = 0;
        UInt8 flags = 0;
        UInt32 number = 0;
        UInt64 id = 0;
        ASSERT_TRUE( checker.TakeProbe( 0, from, to, payload ) && ReadProbe( payload, kind, flags, number, id ) );
        // one datagram as if from the victim, and nothing after it
        MakeProbe( KindRequest, FlagControlling | FlagChosen, 1, 77, id, payload );
        CORE::CDynamicBuffer payloadOfVictim = payload;
        ASSERT_TRUE( checker.OnProbe( 0, Victim.ToEndpoint(), local, payload ) );
        UInt32 toVictim = 0;
        for ( UInt64 time=0; time<400000; time+=1000 )
            while ( checker.TakeProbe( time, from, to, payload ) )
                if ( to == Victim.ToEndpoint() )
                    ++toVictim;
        ASSERT_TRUE( 2 == toVictim );
        // the same one again from yet another address
        ASSERT_TRUE( checker.OnProbe( 400000, CAddress( Victim.ip, 9 ).ToEndpoint(), local, payloadOfVictim ) );
        toVictim = 0;
        for ( UInt64 time=400000; time<500000; time+=1000 )
            while ( checker.TakeProbe( time, from, to, payload ) )
                if ( to == CAddress( Victim.ip, 9 ).ToEndpoint() )
                    ++toVictim;
        ASSERT_TRUE( 1 == toVictim );
        // an address that is new takes the place of one that was silent the longest
        for ( UInt32 i=0; i<2 * TChecker::MaxDiscoveredCandidates; ++i )
        {
            UInt64 time = 500000 + i * 4 * IntervalUs;
            DRN::CDRNEndpoint added = CAddress( Victim.ip + 5000 + i, 7 ).ToEndpoint();
            MakeProbe( KindRequest, FlagControlling, 2 + i, 77, id, payload );
            ASSERT_TRUE( checker.OnProbe( time, added, local, payload ) );
            bool probed = false;
            for ( UInt32 step=0; step<8; ++step )
                while ( checker.TakeProbe( time + step * IntervalUs / 2, from, to, payload ) )
                    probed = probed || ( to == added && KindRequest == static_cast< const UInt8* >( payload.GetConstBufferPtr() )[ 0 ] );
            ASSERT_TRUE( probed );
        }
        // a flood from many addresses
        UInt32 total = 0;
        for ( UInt32 i=0; i<100000; ++i )
        {
            UInt64 time = 3500000 + i * 10;
            MakeProbe( KindRequest, FlagControlling | FlagChosen, 100 + i, 77, id, payload );
            ASSERT_TRUE( checker.OnProbe( time, CAddress( Victim.ip + i % 1000, 7 ).ToEndpoint(), local, payload ) );
            while ( checker.TakeProbe( time, from, to, payload ) )
                ++total;
        }
        ASSERT_TRUE( total > 100 && total <= 16 + 200 + 51 + 4 );        // of one second
        ASSERT_TRUE( TChecker::STATE_CHECKING == checker.GetState() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The other member cannot aim the link at an address that does not answer" )
    try
    {
        for ( UInt32 run=0; run<8; ++run )
        {
            bool controlling = 0 != ( run & 1 );
            bool named = 0 != ( run & 2 );
            bool guess = 0 != ( run & 4 );
            TChecker checker;
            checker.Reset( Key, sizeof( Key ), controlling, 0 );
            DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
            DRN::CDRNEndpoint own( "udp", "5.5.5.5:5" );
            checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
            checker.AddRemoteCandidate( own, DRN::DRN_CANDIDATE_LOCAL );
            if ( named )
                checker.AddRemoteCandidate( Victim.ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
            checker.Start( 0, IntervalUs, DurationUs );
            UInt8 role = controlling ? 0 : FlagControlling;
            UInt32 requests = 0;
            UInt32 toVictim = 0;
            UInt32 lastNumber = 0;
            UInt64 lastValue = 0;
            DRN::CDRNEndpoint from;
            DRN::CDRNEndpoint to;
            CORE::CDynamicBuffer payload;
            CORE::CDynamicBuffer forged;
            // it gets every probe to its own address, and claims with it to be at the other one as well
            for ( UInt64 time=0; time<=DurationUs; time+=10000 )
            {
                while ( checker.TakeProbe( time, from, to, payload ) )
                {
                    if ( to == Victim.ToEndpoint() )
                    {
                        ++toVictim;
                        continue;
                    }
                    UInt8 kind = 0;
                    UInt8 flags = 0;
                    UInt32 number = 0;
                    UInt64 value = 0;
                    ASSERT_TRUE( ReadProbe( payload, kind, flags, number, value ) );
                    if ( KindRequest == kind )
                    {
                        lastNumber = number;
                        lastValue = value;
                    }
                }
                for ( UInt32 number=lastNumber > 4 ? lastNumber - 4 : 1; number<=lastNumber + 8; ++number )
                {
                    MakeProbe( KindAnswer, (UInt8) ( role | FlagChosen ), number, 77, lastValue + ( guess ? number - lastNumber : 0 ), forged );
                    ASSERT_TRUE( !checker.OnProbe( time, Victim.ToEndpoint(), local, forged ) );
                }
                if ( time <= 1000000 )
                {
                    MakeProbe( KindRequest, (UInt8) ( role | FlagChosen ), ++requests, 77, 1, forged );
                    checker.OnProbe( time, Victim.ToEndpoint(), local, forged );
                }
                ASSERT_TRUE( TChecker::STATE_CONNECTED != checker.GetState() );
            }
            ASSERT_TRUE( TChecker::STATE_FAILED == checker.GetState() );
            ASSERT_TRUE( toVictim <= 2 * requests + ( named ? TChecker::MaxProbesToSilentHost : 0 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With many network interfaces every combination that has a path connects, however rare the calls are" )
    try
    {
        static const UInt32 ticks[] = { 5000, 16667, 33333, 100000 };
        UInt32 runs = 0;
        UInt32 failed = 0;
        UInt32 oneSided = 0;
        CTimes times[ 8 ];
        for ( UInt32 mix=0; mix<81; ++mix )
        {
            EDependence kinds[ 4 ] = { (EDependence) ( mix / 27 ), (EDependence) ( mix / 9 % 3 ), (EDependence) ( mix / 3 % 3 ), (EDependence) ( mix % 3 ) };
            if ( !CanConnect( kinds[ 0 ], kinds[ 1 ], kinds[ 2 ], kinds[ 3 ] ) )
                continue;
            for ( UInt32 run=0; run<8 * 2 * 4 * 3; ++run )
            {
                UInt32 count = 1 + run % 8;
                UInt32 kind = run / 64;             // all of them usable, some, or one
                CSetup setup( 800000 + mix * 1000 + run );
                CSimulatedRandom random;
                random.Seed( setup.seed );
                setup.tickUs = ticks[ run / 16 % 4 ];
                setup.delayUs = 5000 + random.GetNext() % 60000;
                for ( UInt32 i=0; i<2; ++i )
                {
                    setup.mapping[ i ] = kinds[ i * 2 ];
                    setup.filter[ i ] = kinds[ i * 2 + 1 ];
                    setup.controlling[ i ] = i == run / 8 % 2;
                    setup.interfaces[ i ] = 1 == kind && i == run / 8 % 2 ? 1 + random.GetNext() % 8 : count;
                    UInt32 working = random.GetNext() % setup.interfaces[ i ];
                    for ( UInt32 n=0; n<setup.interfaces[ i ]; ++n )
                        setup.usable[ i ][ n ] = 0 == kind || n == working || ( 1 == kind && 0 == random.GetNext() % 2 );
                }
                CWorld world( setup );
                world.Run( 2 * DurationUs );
                ++runs;
                if ( !world.DoAgree() )
                    ++oneSided;
                if ( world.AreConnected() )
                    times[ count - 1 ].Add( world );
                else
                {
                    ++failed;
                    if ( failed <= 20 )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mapping " << DependenceNames[ kinds[ 0 ] ] << " filter " << DependenceNames[ kinds[ 1 ] ] << " with mapping " <<
                                         DependenceNames[ kinds[ 2 ] ] << " filter " << DependenceNames[ kinds[ 3 ] ] << ": not connected with " << setup.interfaces[ 0 ] << " and " <<
                                         setup.interfaces[ 1 ] << " interfaces, " << kind << ", " << setup.tickUs << " us between calls, side " << run / 8 % 2 << " chooses" );
                }
            }
        }
        // neither addresses of networks this side is not in, nor the limit for silent hosts, take the time of the others
        ASSERT_TRUE( times[ TChecker::MaxLocalCandidates - 1 ].GetAverage() < 800 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Many interfaces: " << failed << " of " << runs << " not connected, " << oneSided << " without agreement" );
        for ( UInt32 i=0; i<8; ++i )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "With " << i + 1 << " interfaces: " << times[ i ].Describe() );
        ASSERT_TRUE( 0 == failed );
        ASSERT_TRUE( 0 == oneSided );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A discovered address keeps its place while its answer can be under way, and not for longer" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), false, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        UInt32 number = 0;
        UInt64 values[ 2 ] = { 0, 0 };
        UInt32 numbers[ 2 ] = { 0, 0 };
        UInt32 round = 0;
        UInt64 sent[ 256 ];
        memset( sent, 0, sizeof( sent ) );
        // more addresses than there are places keep sending
        for ( UInt64 time=0; time<1000000; time+=IntervalUs, ++round )
        {
            UInt32 which = round % ( TChecker::MaxDiscoveredCandidates + 1 );
            MakeProbe( KindRequest, FlagControlling, ++number, 77, 1, payload );
            ASSERT_TRUE( checker.OnProbe( time, CAddress( Victim.ip + which, 7 ).ToEndpoint(), local, payload ) );
            ASSERT_TRUE( 0 == checker.GetNextTime() );      // the answer
            while ( checker.TakeProbe( time, from, to, payload ) )
            {
                UInt8 kind = 0;
                UInt8 flags = 0;
                UInt32 probe = 0;
                UInt64 value = 0;
                ASSERT_TRUE( ReadProbe( payload, kind, flags, probe, value ) );
                if ( KindRequest == kind && probe < 256 )
                    sent[ probe ] = value;
                for ( UInt32 i=0; i<2; ++i )
                {
                    if ( KindRequest == kind && 1 == i && 0 == numbers[ 1 ] && to == CAddress( Victim.ip + TChecker::MaxDiscoveredCandidates, 7 ).ToEndpoint() )
                    {
                        // it took the place of another one, whose probes it cannot answer
                        CORE::CDynamicBuffer answer;
                        for ( UInt32 n=1; n<probe; ++n )
                        {
                            MakeProbe( KindAnswer, 0, n, 77, sent[ n ], answer );
                            ASSERT_TRUE( !checker.OnProbe( time, to, local, answer ) );
                        }
                    }
                    if ( KindRequest == kind && 0 == numbers[ i ] && to == CAddress( Victim.ip + i * TChecker::MaxDiscoveredCandidates, 7 ).ToEndpoint() )
                    {
                        numbers[ i ] = probe;
                        values[ i ] = value;
                    }
                }
            }
            if ( round == TChecker::MaxDiscoveredCandidates )
            {
                ASSERT_TRUE( 0 != numbers[ 0 ] && 0 == numbers[ 1 ] );
                TChecker other;
                other.Reset( Key, sizeof( Key ), false, 0 );
                other.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
                other.AddRemoteCandidate( Victim.ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
                other.Start( 0, IntervalUs, DurationUs );
                UInt8 kind = 0;
                UInt8 flags = 0;
                UInt32 probe = 0;
                UInt64 value = 0;
                ASSERT_TRUE( other.TakeProbe( 0, from, to, payload ) && ReadProbe( payload, kind, flags, probe, value ) );
                ASSERT_TRUE( 1 == probe && 1 == numbers[ 0 ] && value != values[ 0 ] );       // the same number, but nobody can know the value
            }
        }
        ASSERT_TRUE( 0 != numbers[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A confirmation that comes after the next choice makes the first one count again" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        DRN::CDRNEndpoint remotes[ 2 ] = { CAddress( Victim.ip, 7 ).ToEndpoint(), CAddress( Victim.ip + 1, 7 ).ToEndpoint() };
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( remotes[ 0 ], DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.AddRemoteCandidate( remotes[ 1 ], DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.Start( 0, IntervalUs, DurationUs );
        UInt32 first = 2;           // the one that is chosen first
        UInt32 late = 0;
        UInt64 lateValue = 0;
        bool confirmed = false;
        for ( UInt64 time=0; time<DurationUs && TChecker::STATE_CHECKING == checker.GetState(); time+=1000 )
        {
            DRN::CDRNEndpoint from;
            DRN::CDRNEndpoint to;
            CORE::CDynamicBuffer payload;
            while ( checker.TakeProbe( time, from, to, payload ) )
            {
                UInt8 kind = 0;
                UInt8 flags = 0;
                UInt32 number = 0;
                UInt64 value = 0;
                ASSERT_TRUE( ReadProbe( payload, kind, flags, number, value ) && KindRequest == kind );
                UInt32 which = to == remotes[ 0 ] ? 0 : 1;
                if ( 0 == ( flags & FlagChosen ) )
                {
                    MakeProbe( KindAnswer, 0, number, 77, value, payload );
                    ASSERT_TRUE( checker.OnProbe( time + 1, to, local, payload ) );
                    continue;
                }
                if ( 2 == first )
                    first = which;
                if ( !confirmed && which == first )
                {
                    late = number;
                    lateValue = value;
                }
                else
                if ( !confirmed )
                {
                    MakeProbe( KindAnswer, FlagChosen, late, 77, lateValue, payload );
                    ASSERT_TRUE( checker.OnProbe( time + 1, remotes[ first ], local, payload ) );
                    ASSERT_TRUE( TChecker::STATE_CHECKING == checker.GetState() );
                    confirmed = true;
                }
                else
                {
                    ASSERT_TRUE( which == first );
                    MakeProbe( KindAnswer, FlagChosen, number, 77, value, payload );
                    ASSERT_TRUE( checker.OnProbe( time + 1, to, local, payload ) );
                }
            }
        }
        ASSERT_TRUE( confirmed && TChecker::STATE_CONNECTED == checker.GetState() );
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        ASSERT_TRUE( checker.GetBestPair( from, to ) && to == remotes[ first ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nothing is chosen or announced when the other side can no longer confirm it in time" )
    try
    {
        // answers take 400 ms after a second, or begin so late that four round trips do not fit in the rest of the time
        for ( UInt32 late=0; late<2; ++late )
        {
            const UInt64 longDelayUs = 400000;
            TChecker checker;
            checker.Reset( Key, sizeof( Key ), true, 0 );
            DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
            checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
            checker.AddRemoteCandidate( Victim.ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
            checker.Start( 0, IntervalUs, DurationUs );
            CORE::CDynamicBuffer answers[ 512 ];
            UInt64 answerTimes[ 512 ];
            UInt32 answerCount = 0;
            UInt32 nextAnswer = 0;
            UInt64 lastAnnouncement = 0;
            UInt32 past = 0;            // how often there was nothing at the time it named
            for ( UInt64 time=0; time<DurationUs; time+=1000 )
            {
                for ( ; nextAnswer<answerCount && answerTimes[ nextAnswer ] <= time; ++nextAnswer )
                    ASSERT_TRUE( checker.OnProbe( time, Victim.ToEndpoint(), local, answers[ nextAnswer ] ) );
                DRN::CDRNEndpoint from;
                DRN::CDRNEndpoint to;
                CORE::CDynamicBuffer payload;
                while ( checker.TakeProbe( time, from, to, payload ) )
                {
                    UInt8 kind = 0;
                    UInt8 flags = 0;
                    UInt32 number = 0;
                    UInt64 value = 0;
                    ASSERT_TRUE( ReadProbe( payload, kind, flags, number, value ) );
                    if ( 0 != ( flags & FlagChosen ) )
                        lastAnnouncement = time;
                    UInt64 delayUs = 0 == late && time < 1000000 ? 20000 : longDelayUs;
                    if ( answerCount < 512 && time + delayUs >= ( late > 0 ? 3300000 : 0 ) )
                    {
                        MakeProbe( KindAnswer, 0, number, 77, value, answers[ answerCount ] );
                        answerTimes[ answerCount++ ] = time + delayUs;
                    }
                }
                if ( checker.GetNextTime() <= time )
                    ++past;
            }
            ASSERT_TRUE( nextAnswer > 0 && 0 == past );
            if ( late > 0 )
                ASSERT_TRUE( 0 == lastAnnouncement );
            if ( 0 == late )
                ASSERT_TRUE( lastAnnouncement > 3500000 && lastAnnouncement + 2 * longDelayUs <= DurationUs );
            checker.TakeProbe( DurationUs, local, local, answers[ 0 ] );
            ASSERT_TRUE( TChecker::STATE_FAILED == checker.GetState() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Addresses that only sent copies are probed after those the other member named" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        DRN::CDRNEndpoint named = CAddress( Victim.ip - 1, 7 ).ToEndpoint();
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.AddRemoteCandidate( named, DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.Start( 0, IntervalUs, DurationUs );
        CORE::CDynamicBuffer payload;
        MakeProbe( KindRequest, 0, 1, 77, 1, payload );
        for ( UInt32 i=0; i<TChecker::MaxDiscoveredCandidates; ++i )
            ASSERT_TRUE( checker.OnProbe( 0, CAddress( Victim.ip + i, 7 ).ToEndpoint(), local, payload ) );
        UInt32 before = 0;
        bool found = false;
        for ( UInt64 time=0; time<1000000 && !found; time+=1000 )
        {
            DRN::CDRNEndpoint from;
            DRN::CDRNEndpoint to;
            while ( !found && checker.TakeProbe( time, from, to, payload ) )
            {
                UInt8 kind = 0;
                UInt8 flags = 0;
                UInt32 number = 0;
                UInt64 value = 0;
                ASSERT_TRUE( ReadProbe( payload, kind, flags, number, value ) );
                found = to == named;
                if ( !found && KindRequest == kind )
                    ++before;
            }
        }
        ASSERT_TRUE( found && before <= 1 );        // only the address the first one came from
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Both sides agree when the way becomes much longer after the first announcement" )
    try
    {
        static const UInt32 rises[] = { 100000, 300000, 500000, 800000, 1100000 };
        for ( UInt32 rise=0; rise<5; ++rise )
        {
            for ( UInt32 count=2; count<4; ++count )
            {
                UInt32 failed = 0;
                UInt32 tooEarly = 0;
                for ( UInt32 run=0; run<200; ++run )
                {
                    CSetup setup( 700000 + rise * 10000 + count * 1000 + run );
                    setup.filter[ 0 ] = setup.filter[ 1 ] = INDEPENDENT;
                    setup.interfaces[ 0 ] = setup.interfaces[ 1 ] = count;
                    setup.controlling[ 0 ] = 0 == run % 2;
                    setup.controlling[ 1 ] = 0 != run % 2;
                    setup.riseUs = rises[ rise ];
                    CWorld world( setup );
                    world.Run( 2 * DurationUs );
                    if ( !world.AreConnected() || !world.DoAgree() )
                        ++failed;
                    tooEarly += world.tooEarly;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Way longer by " << rises[ rise ] << " us, " << count << " interfaces: " << failed << " of 200 not connected" );
                ASSERT_TRUE( 0 == failed );
                ASSERT_TRUE( 0 == tooEarly );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "After TakeProbe() gave nothing the next time is later, however late the calls are" )
    try
    {
        for ( UInt64 step=3000; step<=130000; step+=7000 )
        {
            TChecker checker;
            checker.Reset( Key, sizeof( Key ), true, 0 );
            DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
            checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
            checker.AddRemoteCandidate( Victim.ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
            checker.Start( 0, IntervalUs, DurationUs );
            UInt32 announced = 0;
            for ( UInt64 time=0; time<DurationUs + 2 * step; time+=step )
            {
                DRN::CDRNEndpoint from;
                DRN::CDRNEndpoint to;
                CORE::CDynamicBuffer payload;
                while ( checker.TakeProbe( time, from, to, payload ) )
                {
                    UInt8 kind = 0;
                    UInt8 flags = 0;
                    UInt32 number = 0;
                    UInt64 value = 0;
                    ASSERT_TRUE( ReadProbe( payload, kind, flags, number, value ) );
                    if ( 0 != ( flags & FlagChosen ) )
                        ++announced;
                    MakeProbe( KindAnswer, 0, number, 77, value, payload );         // never confirms
                    ASSERT_TRUE( checker.OnProbe( time, to, local, payload ) );
                }
                ASSERT_TRUE( checker.GetNextTime() > time );
            }
            ASSERT_TRUE( announced > 0 && TChecker::STATE_FAILED == checker.GetState() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Copies from a few new addresses before every probe stop no search through any translation" )
    try
    {
        for ( UInt32 mix=0; mix<81; ++mix )
        {
            EDependence kinds[ 4 ] = { (EDependence) ( mix / 27 ), (EDependence) ( mix / 9 % 3 ), (EDependence) ( mix / 3 % 3 ), (EDependence) ( mix % 3 ) };
            if ( !CanConnect( kinds[ 0 ], kinds[ 1 ], kinds[ 2 ], kinds[ 3 ] ) )
                continue;
            for ( UInt32 run=0; run<8; ++run )
            {
                CSetup setup( 600000 + mix * 100 + run );
                for ( UInt32 i=0; i<2; ++i )
                {
                    setup.mapping[ i ] = kinds[ i * 2 ];
                    setup.filter[ i ] = kinds[ i * 2 + 1 ];
                    setup.controlling[ i ] = i == run % 2;
                }
                CWorld world( setup );
                world.earlyCopies = run < 4 ? 1 : 4;
                world.Run( 2 * DurationUs );
                ASSERT_TRUE( world.AreConnected() && world.pathWorks );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "More discovered addresses than places, and answers that take most of a second" )
    try
    {
        // one side gets another port for every address it probes
        UInt32 failed = 0;
        for ( UInt32 run=0; run<100; ++run )
        {
            CSetup setup( 5000 + run );
            setup.mapping[ 0 ] = ON_ADDRESS;
            setup.filter[ 0 ] = INDEPENDENT;
            setup.mapping[ 1 ] = ON_ADDRESS_AND_PORT;
            setup.filter[ 1 ] = ON_ADDRESS;
            setup.controlling[ 0 ] = 0 == run % 2;
            setup.controlling[ 1 ] = 0 != run % 2;
            setup.interfaces[ 0 ] = setup.interfaces[ 1 ] = 5;
            setup.delayUs = 300000;
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            if ( !world.AreConnected() || !world.pathWorks )
                ++failed;
        }
        ASSERT_TRUE( 0 == failed );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes are at least the shortest interval apart" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        checker.AddLocalCandidate( DRN::CDRNEndpoint( "udp", "192.168.1.1:1" ), DRN::DRN_CANDIDATE_LOCAL );
        for ( UInt32 i=0; i<TChecker::MaxNamedCandidates; ++i )
            checker.AddRemoteCandidate( CAddress( Victim.ip + i, 7 ).ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
        checker.Start( 0, 1000, DurationUs );
        UInt32 probes = 0;
        for ( UInt64 time=0; time<50000; time+=500 )
        {
            DRN::CDRNEndpoint from;
            DRN::CDRNEndpoint to;
            CORE::CDynamicBuffer payload;
            while ( probes < 1000 && checker.TakeProbe( time, from, to, payload ) )
                ++probes;
        }
        ASSERT_TRUE( 50000 / TChecker::MinProbeIntervalUs == probes );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A discovered address that is named afterwards is not displaced" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        DRN::CDRNEndpoint named = Victim.ToEndpoint();
        CORE::CDynamicBuffer payload;
        MakeProbe( KindRequest, 0, 1, 77, 1, payload );
        ASSERT_TRUE( checker.OnProbe( 0, named, local, payload ) );
        checker.AddRemoteCandidate( named, DRN::DRN_CANDIDATE_REFLEXIVE );
        UInt32 number = 1;
        UInt32 late = 0;
        for ( UInt64 time=0; time<3000000; time+=IntervalUs )
        {
            MakeProbe( KindRequest, 0, ++number, 77, 1, payload );
            ASSERT_TRUE( checker.OnProbe( time, CAddress( Victim.ip + number, 7 ).ToEndpoint(), local, payload ) );
            DRN::CDRNEndpoint from;
            DRN::CDRNEndpoint to;
            while ( checker.TakeProbe( time, from, to, payload ) )
                if ( to == named && time > 2000000 )
                    ++late;
        }
        ASSERT_TRUE( late > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A copy causes one datagram, also to an address that is known already" )
    try
    {
        TChecker checker;
        checker.Reset( Key, sizeof( Key ), true, 0 );
        DRN::CDRNEndpoint local( "udp", "192.168.1.1:1" );
        checker.AddLocalCandidate( local, DRN::DRN_CANDIDATE_LOCAL );
        checker.Start( 0, IntervalUs, DurationUs );
        UInt32 toVictim[ 2 ] = { 0, 0 };
        for ( UInt32 number=1; number<=3; ++number )
        {
            CORE::CDynamicBuffer payload;
            MakeProbe( KindRequest, 0, number, 77, 1, payload );
            UInt64 start = number * 300000;
            // the first is seen from there only, the others come from their own address before
            if ( number > 1 )
                ASSERT_TRUE( checker.OnProbe( start, CAddress( Victim.ip + 1, 7 ).ToEndpoint(), local, payload ) );
            ASSERT_TRUE( checker.OnProbe( start, Victim.ToEndpoint(), local, payload ) );
            for ( UInt64 time=start; time<start+300000; time+=1000 )
            {
                DRN::CDRNEndpoint from;
                DRN::CDRNEndpoint to;
                while ( checker.TakeProbe( time, from, to, payload ) )
                    if ( to == Victim.ToEndpoint() )
                        ++toVictim[ number > 1 ? 1 : 0 ];
            }
        }
        ASSERT_TRUE( 2 == toVictim[ 0 ] );
        ASSERT_TRUE( 2 == toVictim[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Requests of earlier searches, sent again all the time, do not stop a new search" )
    try
    {
        // by several earlier searches with the same key
        GUCEF::vector< CDatagram > recorded;
        for ( UInt32 run=0; run<3; ++run )
        {
            CSetup setup( 900000 + run );
            CWorld world( setup );
            world.recording = true;
            world.Run( 2 * DurationUs );
            UInt32 taken = 0;
            for ( UInt32 i=0; i<world.recorded.size() && taken < 2; ++i )
            {
                if ( KindRequest != static_cast< const UInt8* >( world.recorded[ i ].payload.GetConstBufferPtr() )[ 0 ] )
                    continue;
                recorded.push_back( world.recorded[ i ] );
                ++taken;
            }
        }
        ASSERT_TRUE( 6 == recorded.size() );
        for ( UInt32 run=0; run<50; ++run )
        {
            CSetup setup( 910000 + run );
            CWorld world( setup );
            for ( UInt32 step=0; world.now<2 * DurationUs && !world.AreConnected() && !world.HaveFailed(); ++step )
            {
                world.Run( ( step + 1 ) * 1000 );
                for ( UInt32 i=0; i<2; ++i )
                    ASSERT_TRUE( !world.checkers[ i ].OnProbe( world.now, recorded[ step % 6 ].source.ToEndpoint(), world.hosts[ i ][ 0 ].ToEndpoint(), recorded[ step % 6 ].payload ) );
            }
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Both sides start a new search at different times while the old one of the other still runs" )
    try
    {
        for ( UInt32 run=0; run<200; ++run )
        {
            CSetup setup( 920000 + run );
            setup.delayUs = 1000 + run % 5 * 20000;
            setup.controlling[ 0 ] = 0 == run % 2;
            setup.controlling[ 1 ] = !setup.controlling[ 0 ];
            CWorld world( setup );
            UInt64 restarts[ 2 ] = { 20000 + (UInt64) ( run / 4 % 10 ) * 40000, 0 };
            restarts[ 1 ] = restarts[ 0 ] + ( run % 9 ) * 50000;
            for ( UInt32 n=0; n<2; ++n )
            {
                UInt32 i = ( run / 2 + n ) % 2;
                while ( world.now < restarts[ n ] )
                    world.Run( restarts[ n ] );
                world.checkers[ i ].Reset( Key, sizeof( Key ), setup.controlling[ i ], setup.searchId + 1 );
                world.checkers[ i ].AddLocalCandidate( world.hosts[ i ][ 0 ].ToEndpoint(), DRN::DRN_CANDIDATE_LOCAL );
                world.checkers[ i ].AddRemoteCandidate( world.nats[ 1-i ].Leave( world.now, world.hosts[ 1-i ][ 0 ], StunServer ).ToEndpoint(), DRN::DRN_CANDIDATE_REFLEXIVE );
                world.checkers[ i ].Start( world.now, IntervalUs, DurationUs );
                world.started[ i ] = true;
                world.finalTime[ i ] = 0;
            }
            world.checked = false;
            world.Run( 3 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Copies of everything from another address, which arrive first, do not stop the search" )
    try
    {
        for ( UInt32 run=0; run<200; ++run )
        {
            CSetup setup( 930000 + run );
            setup.controlling[ 0 ] = 0 == run % 2;
            setup.controlling[ 1 ] = !setup.controlling[ 0 ];
            setup.mapping[ 0 ] = (EDependence) ( run / 2 % 3 );
            setup.filter[ 1 ] = ON_ADDRESS;
            CWorld world( setup );
            world.copies = true;
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks && 0 == world.victimChosen );
            ASSERT_TRUE( world.sentToVictim <= 2 * ( world.sent[ 0 ] + world.sent[ 1 ] ) );

            CWorld late( setup );
            late.lateCopies = 20;
            late.Run( 2 * DurationUs );
            ASSERT_TRUE( late.AreConnected() && late.pathWorks );
            // they cost no more than the time of a few probes
            CWorld without( setup );
            without.Run( 2 * DurationUs );
            ASSERT_TRUE( late.finalTime[ 0 ] <= without.finalTime[ 0 ] + 200000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A long way and a short interval" )
    try
    {
        for ( UInt32 run=0; run<50; ++run )
        {
            CSetup setup( 940000 + run );
            setup.intervalUs = 0 == run % 2 ? 1 : 1000;
            setup.delayUs = 250000;
            setup.controlling[ 0 ] = 0 == run / 2 % 2;
            setup.controlling[ 1 ] = !setup.controlling[ 0 ];
            CWorld world( setup );
            world.Run( 2 * DurationUs );
            ASSERT_TRUE( world.AreConnected() && world.pathWorks );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probing allocates nothing once warm" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        TChecker ends[ 2 ];
        CAddress addresses[ 2 ][ 2 ] = { { CAddress( 0xC0A80101, 1 ), CAddress( 0x05050505, 40000 ) }, { CAddress( 0x0A000001, 22 ), CAddress( 0x06060606, 333 ) } };
        DRN::CDRNEndpoint sources[ 2 ][ 2 ];
        for ( UInt32 i=0; i<2; ++i )
        {
            ends[ i ].Reset( Key, sizeof( Key ), 0 == i, 0 );
            for ( UInt32 n=0; n<2; ++n )
            {
                sources[ i ][ n ] = addresses[ i ][ n ].ToEndpoint();
                ends[ i ].AddLocalCandidate( sources[ i ][ n ], DRN::DRN_CANDIDATE_LOCAL );
            }
        }
        ends[ 0 ].AddRemoteCandidate( sources[ 1 ][ 0 ], DRN::DRN_CANDIDATE_LOCAL );
        ends[ 0 ].AddRemoteCandidate( sources[ 1 ][ 1 ], DRN::DRN_CANDIDATE_LOCAL );        // side 1 has to discover those of side 0
        ends[ 0 ].Start( 0, IntervalUs, DurationUs );
        ends[ 1 ].Start( 0, IntervalUs, DurationUs );
        CORE::CDynamicBuffer payload;
        const DRN::CDRNEndpoint* from = GUCEF_NULL;
        const DRN::CDRNEndpoint* to = GUCEF_NULL;
        UInt32 allocations = 0;
        UInt32 probes = 0;
        for ( UInt64 time=0; time<DurationUs-1000000; time+=1000 )
        {
            if ( 1000000 == time )
                StartAllocationCounting();
            for ( UInt32 i=0; i<2; ++i )
            {
                while ( ends[ i ].TakeProbe( time, from, to, payload ) )
                {
                    const UInt8* data = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
                    if ( KindAnswer == data[ 0 ] && 0 != ( data[ 1 ] & FlagChosen ) )
                        continue;       // never confirmed, so that it goes on
                    ++probes;
                    ends[ 1-i ].OnProbe( time, *from, *to, payload );
                }
                ends[ i ].GetNextTime();
            }
        }
        allocations = StopAllocationCounting();
        ASSERT_TRUE( probes > 100 );
        ASSERT_TRUE( 0 == allocations );
        if ( 0 != allocations )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Allocations while probing:\n" << GetCountedAllocationStacks() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
