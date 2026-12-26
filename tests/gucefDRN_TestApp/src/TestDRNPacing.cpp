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

#include "TestDRNPacing.h"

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

static const UInt64 Second = 1000000;
static const UInt32 PacketSize = 1200;
static const UInt32 PulseUs = 5000;

/*-------------------------------------------------------------------------*/

/**
 *  The pacer as its contract reads, credit in millionths of a byte and no care for overflow: only for the rates and times
 *  the random test uses
 */
class CPacerModel
{
    public:

    Int64 credit;
    Int64 flight;
    Int64 packetSize;
    Int64 pulseUs;
    Int64 rate;
    UInt64 time;
    bool unlimited;

    void Reset( UInt64 now, UInt32 size, UInt32 packets, UInt32 pulse )
    {GUCEF_TRACE;

        packetSize = size;
        pulseUs = pulse;
        flight = (Int64) size * packets;
        credit = flight * 1000000;
        rate = 0;
        time = now;
        unlimited = false;
    }

    static Int64 Whole( Int64 millionths )
    {GUCEF_TRACE;

        return millionths >= 0 ? millionths / 1000000 : -( ( -millionths + 999999 ) / 1000000 );
    }

    Int64 GetMaxCredit( void ) const
    {GUCEF_TRACE;

        Int64 pulse = ( rate * pulseUs + 999999 ) / 1000000;
        return pulse > 2 * packetSize ? pulse : 2 * packetSize;
    }

    UInt32 GetCredit( UInt64 now, UInt64 bytesPerSecond )
    {GUCEF_TRACE;

        Int64 elapsed = now > time ? (Int64) ( now - time ) : 0;
        if ( now > time )
            time = now;
        unlimited = DRN::DRN_UNLIMITED == bytesPerSecond;
        if ( unlimited )
        {
            credit = 0;
            flight = 0;
            return GUCEF_UINT32MAX;
        }
        rate = (Int64) bytesPerSecond;
        if ( 0 == rate )
            return 0;
        Int64 maxCredit = GetMaxCredit();
        Int64 highest = flight > maxCredit ? flight : maxCredit;
        if ( Whole( credit ) > highest )
            credit = highest * 1000000;
        Int64 maxOwed = rate > maxCredit ? rate : maxCredit;
        if ( Whole( credit ) < -maxOwed )
            credit = -maxOwed * 1000000 + ( credit - Whole( credit ) * 1000000 );
        if ( Whole( credit ) < maxCredit )
        {
            credit += rate * elapsed;
            if ( Whole( credit ) > maxCredit )
                credit = maxCredit * 1000000;
        }
        return Whole( credit ) > 0 ? (UInt32) Whole( credit ) : 0;
    }

    void Take( UInt32 bytes )
    {GUCEF_TRACE;

        if ( unlimited )
            return;
        flight = flight > bytes ? flight - bytes : 0;
        credit -= (Int64) bytes * 1000000;
    }
};

/*-------------------------------------------------------------------------*/

/** Sends whole packets while there is credit, at passes no further apart than the pulse; returns the bytes sent */
static UInt64
RunPacer( DRN::CDRNPacer& pacer, CSimulatedRandom& random, UInt64 bytesPerSecond, UInt64& now, UInt64 until )
{GUCEF_TRACE;

    UInt64 sent = 0;
    for (;;)
    {
        UInt32 credit = pacer.GetCredit( now, bytesPerSecond );
        while ( 0 != credit )
        {
            pacer.Take( PacketSize );
            sent += PacketSize;
            credit = credit > PacketSize ? credit - PacketSize : 0;
        }
        if ( now >= until )
            return sent;
        now += 1 + random.GetNext() % PulseUs;
        if ( now > until )
            now = until;
    }
}

/*-------------------------------------------------------------------------*/

/** Fills packets as a sender does: each class has a queue that never ends, with messages of one size */
static void
FillPackets( DRN::CDRNSendScheduler& scheduler, const UInt32* sizes, UInt32 packets )
{GUCEF_TRACE;

    for ( UInt32 p=0; p<packets; ++p )
    {
        UInt32 room = PacketSize;
        UInt32 sendClass = 0;
        for ( UInt32 i=0; i<DRN::DRN_SENDCLASS_COUNT; ++i )
            scheduler.SetWaiting( i, sizes[ i ] );
        while ( scheduler.SelectNext( room, sendClass ) && sizes[ sendClass ] <= room )
        {
            scheduler.OnSent( sendClass, sizes[ sendClass ] );
            room -= sizes[ sendClass ];
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The largest difference between two classes of the bytes sent since base, per unit of weight */
static Float64
GetShareSpread( const DRN::CDRNSendScheduler& scheduler, const UInt64* base, const UInt32* sizes )
{GUCEF_TRACE;

    Float64 lowest = 0;
    Float64 highest = 0;
    bool first = true;
    for ( UInt32 i=DRN::DRN_SENDCLASS_INTERACTIVE; i<DRN::DRN_SENDCLASS_COUNT; ++i )
    {
        if ( 0 == sizes[ i ] )
            continue;
        Float64 served = (Float64) ( scheduler.GetBytesSent( i ) - base[ i ] ) / scheduler.GetWeight( i );
        if ( first || served < lowest )
            lowest = served;
        if ( first || served > highest )
            highest = served;
        first = false;
    }
    return highest - lowest;
}

/*-------------------------------------------------------------------------*/

static void
SetDefaultWeights( DRN::CDRNSendScheduler& scheduler )
{GUCEF_TRACE;

    scheduler.SetWeight( DRN::DRN_SENDCLASS_INTERACTIVE, 4 );
    scheduler.SetWeight( DRN::DRN_SENDCLASS_STATE, 8 );
    scheduler.SetWeight( DRN::DRN_SENDCLASS_BACKGROUND, 1 );
}

/*-------------------------------------------------------------------------*/

/** The rules of the scheduler with plain fractions, exact for weights that are powers of two */
class CSchedulerModel
{
    public:

    Float64 served[ DRN::DRN_SENDCLASS_COUNT ];
    UInt32 weights[ DRN::DRN_SENDCLASS_COUNT ];
    UInt32 waiting[ DRN::DRN_SENDCLASS_COUNT ];
    Float64 position;
    UInt32 packetRoom;

    CSchedulerModel( void )
        : position( 0 )
        , packetRoom( 0 )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<DRN::DRN_SENDCLASS_COUNT; ++i )
        {
            served[ i ] = 0;
            weights[ i ] = 1;
            waiting[ i ] = 0;
        }
    }

    void SetWaiting( UInt32 c, UInt32 bytes )
    {GUCEF_TRACE;

        Float64 least = position - (Float64) packetRoom / weights[ c ];
        if ( 0 == waiting[ c ] && 0 != bytes && served[ c ] < least )
            served[ c ] = least;
        waiting[ c ] = bytes;
    }

    Int32 SelectNext( UInt32 maxBytes )
    {GUCEF_TRACE;

        if ( maxBytes > packetRoom )
            packetRoom = maxBytes;
        Int32 best = -1;
        for ( Int32 i=DRN::DRN_SENDCLASS_COUNT-1; i>=0; --i )
        {
            if ( 0 == waiting[ i ] || waiting[ i ] > maxBytes )
                continue;
            if ( 0 == i )
                return 0;
            if ( best < 0 || served[ i ] <= served[ best ] )
                best = i;
        }
        return best;
    }

    void OnSent( UInt32 c, UInt32 bytes )
    {GUCEF_TRACE;

        if ( 0 == c )
            return;
        Float64 behind = -1;
        for ( UInt32 i=1; i<DRN::DRN_SENDCLASS_COUNT; ++i )
            if ( i != c && 0 != waiting[ i ] && ( behind < 0 || served[ i ] < behind ) )
                behind = served[ i ];
        const bool filled = behind >= 0 && served[ c ] > behind;
        const Float64 least = filled ? behind : served[ c ];
        if ( least > position )
            position = least;
        const Float64 whole = served[ c ] + (Float64) bytes / weights[ c ];
        const Float64 most = behind + 2 * (Float64) packetRoom / weights[ c ];
        if ( !filled || whole <= most )
            served[ c ] = whole;
        else
        if ( most > served[ c ] )
            served[ c ] = most;
    }
};

/*-------------------------------------------------------------------------*/

/** A link of the reference for the upstream budget */
class CUpstreamModelLink
{
    public:

    bool used;
    bool active;
    UInt32 weight;
    UInt64 maxRate;
    bool fixedShare;

    CUpstreamModelLink( void )
        : used( false )
        , active( false )
        , weight( 0 )
        , maxRate( DRN::DRN_UNLIMITED )
        , fixedShare( false )
    {GUCEF_TRACE;

    }
};

/*-------------------------------------------------------------------------*/

/** Takes links that can not use their share out of the division, one after another, until none is left */
static UInt64
GetModelShare( GUCEF::vector< CUpstreamModelLink >& links, UInt32 link, UInt64 limit )
{GUCEF_TRACE;

    UInt64 weights = 0;
    UInt64 rest = limit;
    for ( UInt32 i=0; i<links.size(); ++i )
    {
        links[ i ].fixedShare = false;
        if ( links[ i ].used && ( links[ i ].active || i == link ) )
            weights += links[ i ].weight;
    }
    bool changed = true;
    while ( changed )
    {
        changed = false;
        for ( UInt32 i=0; i<links.size(); ++i )
        {
            CUpstreamModelLink& other = links[ i ];
            if ( other.used && other.active && !other.fixedShare && DRN::DRN_UNLIMITED != other.maxRate &&
                 other.maxRate <= rest && other.maxRate * weights <= rest * other.weight )
            {
                other.fixedShare = true;
                rest -= other.maxRate;
                weights -= other.weight;
                changed = true;
            }
        }
    }
    const CUpstreamModelLink& entry = links[ link ];
    UInt64 share = entry.maxRate;
    if ( !entry.fixedShare )
    {
        UInt64 byWeight = rest * entry.weight / weights;
        if ( byWeight < share )
            share = byWeight;
    }
    return 0 == share && 0 != entry.maxRate && 0 != limit ? 1 : share;
}

/*-------------------------------------------------------------------------*/

/** Ticks for the passes of a node: every link says what it has and is told its share */
static UInt64
TimePasses( UInt32 linkCount, UInt32 operations )
{GUCEF_TRACE;

    DRN::CDRNUpstreamBudget budget;
    budget.SetLimit( 100000000 );
    for ( UInt32 i=0; i<linkCount; ++i )
    {
        UInt32 link = budget.AddLink( 1 + i % 3 );
        budget.SetActive( link, 0, true );
        budget.SetMaxRate( link, 1000 + i * 7 % 100000 );
    }
    UInt64 best = GUCEF_UINT64MAX;
    UInt64 sum = 0;
    for ( UInt32 attempt=0; attempt<3; ++attempt )
    {
        UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 n=0; n<operations; ++n )
        {
            UInt32 link = ( n * 7919 ) % linkCount;
            budget.SetActive( link, n, 0 != n % 5 );
            budget.SetMaxRate( link, 1000 + n % 90000 );
            sum += budget.GetSendRate( link, n );
        }
        UInt64 ticks = MT::PrecisionTickCount() - start;
        if ( ticks < best )
            best = ticks;
    }
    return 0 != sum ? best : 0;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNPacingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Pacing" );

    GUCEF_TESTFW_TESTCASE( "Over hours the pacer lets exactly its rate through, from 1 kB/s to 10 Gbit/s" )
    try
    {
        static const UInt64 rates[] = { 1000, 12345, 333333, 1000003, 125000000, 1250000000 };
        CSimulatedRandom random;
        random.Seed( 11 );
        for ( UInt32 r=0; r<6; ++r )
        {
            DRN::CDRNPacer pacer;
            UInt64 now = 1000;
            pacer.Reset( now, PacketSize, 10, PulseUs );
            UInt64 sent = RunPacer( pacer, random, rates[ r ], now, now + 7200 * Second );
            UInt64 due = 10 * PacketSize + rates[ r ] * 7200;
            ASSERT_TRUE( sent >= due && sent < due + PacketSize );
        }

        // a caller that wakes at the time it is told, with passes of exactly the pulse at a rate with a fraction
        DRN::CDRNPacer pacer;
        pacer.Reset( 0, PacketSize, 0, PulseUs );
        UInt64 now = 0;
        UInt64 sent = 0;
        while ( now < 3600 * Second )
        {
            if ( pacer.GetCredit( now, 1234567 ) >= PacketSize )
            {
                pacer.Take( PacketSize );
                sent += PacketSize;
            }
            else
                now = pacer.GetNextTime( PacketSize );
        }
        UInt64 due = (UInt64) 1234567 * 3600;
        ASSERT_TRUE( sent <= due + PacketSize && sent + PacketSize >= due );

        pacer.Reset( 0, PacketSize, 0, PulseUs );
        sent = 0;
        for ( now=0; now<=3600*Second; now+=PulseUs )
        {
            UInt32 credit = pacer.GetCredit( now, 1234567 );
            pacer.Take( credit );
            sent += credit;
        }
        ASSERT_TRUE( sent == due );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A pause, a lower rate or a clock that steps back does not become a burst" )
    try
    {
        DRN::CDRNPacer pacer;
        pacer.Reset( 0, PacketSize, 10, PulseUs );
        ASSERT_TRUE( 12000 == pacer.GetCredit( 0, 100000 ) );          // the first flight
        pacer.Take( 12000 );
        ASSERT_TRUE( 2400 == pacer.GetCredit( 3600 * Second, 100000 ) );   // two packets, not the flight again
        ASSERT_TRUE( 2400 == pacer.GetCredit( 100000 * Second, 100000 ) );
        ASSERT_TRUE( 6250000 == pacer.GetCredit( 200000 * Second, 1250000000 ) );   // one pulse
        ASSERT_TRUE( 5000 == pacer.GetCredit( 200000 * Second, 1000000 ) );         // at once less at a lower rate
        pacer.Take( 5000 );
        ASSERT_TRUE( 1000 == pacer.GetCredit( 200000 * Second + 1000, 1000000 ) );
        ASSERT_TRUE( 1000 == pacer.GetCredit( 200000 * Second, 1000000 ) );
        ASSERT_TRUE( 1000 == pacer.GetCredit( 200000 * Second + 1000, 1000000 ) );  // not earned a second time
        ASSERT_TRUE( GUCEF_UINT32MAX == pacer.GetCredit( GUCEF_UINT64MAX - 1, (UInt64) 1 << 40 ) );

        // the whole flight stays usable over several passes
        pacer.Reset( 0, PacketSize, 10, PulseUs );
        ASSERT_TRUE( 12000 == pacer.GetCredit( 0, 1000 ) );
        pacer.Take( 1200 );
        ASSERT_TRUE( 10800 == pacer.GetCredit( 100, 1000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What had to go without credit is paid later; a rate of 0 and no limit" )
    try
    {
        DRN::CDRNPacer pacer;
        pacer.Reset( 0, PacketSize, 2, PulseUs );
        pacer.Take( 3000 );                                             // before the first pass, too
        ASSERT_TRUE( 0 == pacer.GetCredit( 0, 1000 ) );
        ASSERT_TRUE( 601000 == pacer.GetNextTime( 1 ) );
        ASSERT_TRUE( 0 == pacer.GetCredit( 600999, 1000 ) && 1 == pacer.GetCredit( 601000, 1000 ) );
        ASSERT_TRUE( 2400 * 1000 + 600000 == pacer.GetNextTime( 100000 ) );       // no more than credit can grow to

        pacer.Take( 1000000 );                                          // far more than a second of the rate
        ASSERT_TRUE( 0 == pacer.GetCredit( Second, 1000 ) );
        ASSERT_TRUE( pacer.GetNextTime( 1 ) <= Second + 2401000 );
        ASSERT_TRUE( 0 != pacer.GetCredit( Second + 2401000, 1000 ) );

        UInt32 kept = pacer.GetCredit( 4 * Second, 1000 );
        ASSERT_TRUE( 0 != kept && 0 == pacer.GetCredit( 4 * Second, 0 ) && DRN::DRN_TIME_NEVER == pacer.GetNextTime( 1 ) );
        ASSERT_TRUE( 0 == pacer.GetCredit( 20 * Second, 0 ) );
        ASSERT_TRUE( kept == pacer.GetCredit( 20 * Second, 1000 ) );     // nothing was earned at a rate of 0

        ASSERT_TRUE( GUCEF_UINT32MAX == pacer.GetCredit( 30 * Second, DRN::DRN_UNLIMITED ) );
        pacer.Take( GUCEF_UINT32MAX );
        pacer.Take( GUCEF_UINT32MAX );
        ASSERT_TRUE( 30 * Second == pacer.GetNextTime( GUCEF_UINT32MAX ) );
        ASSERT_TRUE( 1000 == pacer.GetCredit( 30 * Second + 1000, 1000000 ) );  // nothing owed from the time without a limit

        // extreme values stay in range
        pacer.Reset( 0, GUCEF_UINT32MAX, GUCEF_UINT32MAX, GUCEF_UINT32MAX );
        for ( UInt32 i=0; i<2000; ++i )
            pacer.Take( GUCEF_UINT32MAX );
        ASSERT_TRUE( 0 == pacer.GetCredit( 1, (UInt64) 1 << 40 ) );
        ASSERT_TRUE( 0 != pacer.GetCredit( GUCEF_UINT64MAX - 1, (UInt64) 1 << 40 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The pacer does what a plain calculation does, over random calls" )
    try
    {
        static const UInt64 rates[] = { 0, 1, 999, 1000, 37501, 1000000, 999999937, DRN::DRN_UNLIMITED };
        CSimulatedRandom random;
        random.Seed( 23 );
        DRN::CDRNPacer pacer;
        CPacerModel model;
        UInt64 now = 0;
        pacer.Reset( now, PacketSize, 10, PulseUs );
        model.Reset( now, PacketSize, 10, PulseUs );
        UInt64 rate = 1000;
        UInt32 wrong = 0;
        for ( UInt32 step=0; step<300000; ++step )
        {
            UInt32 choice = random.GetNext() % 100;
            if ( choice < 2 )
                rate = rates[ random.GetNext() % 8 ];
            else
            if ( choice < 3 )
            {
                UInt32 size = 500 + random.GetNext() % 9000;
                UInt32 packets = random.GetNext() % 12;
                pacer.Reset( now, size, packets, PulseUs );
                model.Reset( now, size, packets, PulseUs );
            }
            else
            if ( choice < 40 )
            {
                UInt32 bytes = random.GetNext() % ( 0 == choice % 7 ? 200000 : 3000 );
                pacer.Take( bytes );
                model.Take( bytes );
            }
            else
            {
                now += random.GetNext() % ( 0 == choice % 11 ? 5000000 : 6000 );
                UInt32 credit = pacer.GetCredit( now, rate );
                wrong += credit != model.GetCredit( now, rate ) ? 1 : 0;

                // at the time it names there is credit, a microsecond earlier not yet
                UInt32 bytes = 1 + random.GetNext() % 1000;     // credit can always grow to two packets of 500
                UInt64 next = pacer.GetNextTime( bytes );
                if ( 0 != rate && DRN::DRN_UNLIMITED != rate && next > now && next - now < 10 * Second )
                {
                    DRN::CDRNPacer early( pacer );
                    DRN::CDRNPacer onTime( pacer );
                    UInt32 before = early.GetCredit( next - 1, rate );
                    wrong += before >= bytes || onTime.GetCredit( next, rate ) < bytes ? 1 : 0;
                }
                else
                    wrong += 0 != rate && next <= now && DRN::DRN_UNLIMITED != rate && credit < bytes ? 1 : 0;
            }
        }
        ASSERT_TRUE( 0 == wrong );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Control goes first, and a message that does not fit holds nothing up" )
    try
    {
        DRN::CDRNSendScheduler scheduler;
        SetDefaultWeights( scheduler );
        UInt32 sendClass = 99;
        ASSERT_TRUE( !scheduler.HasWaiting() && !scheduler.SelectNext( PacketSize, sendClass ) && 99 == sendClass );
        for ( UInt32 i=0; i<DRN::DRN_SENDCLASS_COUNT; ++i )
            scheduler.SetWaiting( i, 100 );
        for ( UInt32 n=0; n<50; ++n )
        {
            ASSERT_TRUE( scheduler.SelectNext( PacketSize, sendClass ) && DRN::DRN_SENDCLASS_CONTROL == sendClass );
            scheduler.OnSent( sendClass, 100 );
        }
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_CONTROL, 600 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_INTERACTIVE, 1100 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_STATE, 0 );
        ASSERT_TRUE( scheduler.SelectNext( 500, sendClass ) && DRN::DRN_SENDCLASS_BACKGROUND == sendClass );
        ASSERT_TRUE( scheduler.SelectNext( 600, sendClass ) && DRN::DRN_SENDCLASS_CONTROL == sendClass );
        ASSERT_TRUE( !scheduler.SelectNext( 99, sendClass ) && scheduler.HasWaiting() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "On a full link the classes share by weight at every moment, whatever the sizes" )
    try
    {
        static const UInt32 sizes[][ 4 ] = { { 0, 1200, 17, 600 }, { 0, 40, 1200, 1199 }, { 0, 700, 700, 1200 }, { 0, 1, 900, 500 } };
        for ( UInt32 s=0; s<4; ++s )
        {
            DRN::CDRNSendScheduler scheduler;
            SetDefaultWeights( scheduler );
            UInt64 base[ 4 ] = { 0, 0, 0, 0 };
            Float64 worst = 0;
            for ( UInt32 n=0; n<4000; ++n )
            {
                FillPackets( scheduler, sizes[ s ], 1 );
                Float64 spread = GetShareSpread( scheduler, base, sizes[ s ] );
                if ( spread > worst )
                    worst = spread;
            }
            // never further apart than a packet of each of two classes
            ASSERT_TRUE( worst <= 1200.0 + 1200.0 );
            UInt64 total = scheduler.GetBytesSent( 1 ) + scheduler.GetBytesSent( 2 ) + scheduler.GetBytesSent( 3 );
            ASSERT_TRUE( total > 4000 * 600 );
            ASSERT_TRUE( scheduler.GetBytesSent( DRN::DRN_SENDCLASS_BACKGROUND ) > total / 14 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A class that was quiet saves up no share" )
    try
    {
        DRN::CDRNSendScheduler scheduler;
        SetDefaultWeights( scheduler );
        const UInt32 alone[ 4 ] = { 0, 0, 100, 0 };
        const UInt32 all[ 4 ] = { 0, 100, 100, 100 };
        FillPackets( scheduler, all, 10 );
        FillPackets( scheduler, alone, 10000 );
        UInt64 base[ 4 ] = { 0, scheduler.GetBytesSent( 1 ), scheduler.GetBytesSent( 2 ), scheduler.GetBytesSent( 3 ) };
        FillPackets( scheduler, all, 13 );
        UInt64 interactive = scheduler.GetBytesSent( 1 ) - base[ 1 ];
        UInt64 state = scheduler.GetBytesSent( 2 ) - base[ 2 ];
        UInt64 background = scheduler.GetBytesSent( 3 ) - base[ 3 ];
        // 13 packets of 1200 bytes shared 4 : 8 : 1, the ones that return at most a packet ahead each
        ASSERT_TRUE( interactive >= 4800 && interactive <= 4800 + PacketSize );
        ASSERT_TRUE( state >= 9600 - 2 * PacketSize );
        ASSERT_TRUE( background >= 1100 && background <= 1200 + PacketSize );

        // and the class that had the link alone is not held back for it
        UInt32 sendClass = 0;
        FillPackets( scheduler, alone, 10000 );
        UInt64 before = scheduler.GetBytesSent( 2 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_INTERACTIVE, 100 );
        for ( UInt32 n=0; n<120; ++n )
        {
            ASSERT_TRUE( scheduler.SelectNext( PacketSize, sendClass ) );
            scheduler.OnSent( sendClass, 100 );
        }
        ASSERT_TRUE( scheduler.GetBytesSent( 2 ) - before >= 120 * 100 * 8 / 12 - PacketSize );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Small messages in the ends of packets put no class back" )
    try
    {
        // state fills most of every packet, only the small background messages fit in what is left
        const UInt32 filled[ 4 ] = { 0, 0, 1000, 60 };
        DRN::CDRNSendScheduler scheduler;
        SetDefaultWeights( scheduler );
        FillPackets( scheduler, filled, 100000 );

        // a class that was quiet has its turn within a few packets, again and again
        UInt32 longest = 0;
        for ( UInt32 n=0; n<50; ++n )
        {
            const UInt32 withEvent[ 4 ] = { 0, 900, 1000, 60 };
            const UInt64 before = scheduler.GetBytesSent( DRN::DRN_SENDCLASS_INTERACTIVE );
            UInt32 packets = 0;
            while ( before == scheduler.GetBytesSent( DRN::DRN_SENDCLASS_INTERACTIVE ) && packets < 100000 )
            {
                FillPackets( scheduler, withEvent, 1 );
                ++packets;
            }
            if ( packets > longest )
                longest = packets;
            FillPackets( scheduler, filled, 1000 );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "An event waits for at most " << longest << " packets" );
        ASSERT_TRUE( longest <= 3 );

        // and so has the class of the small messages itself, when it gets a large one
        const UInt32 withLarge[ 4 ] = { 0, 0, 1000, 1000 };
        const UInt64 before = scheduler.GetBytesSent( DRN::DRN_SENDCLASS_BACKGROUND );
        UInt32 packets = 0;
        while ( before == scheduler.GetBytesSent( DRN::DRN_SENDCLASS_BACKGROUND ) && packets < 100000 )
        {
            FillPackets( scheduler, withLarge, 1 );
            ++packets;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "A large message behind small ones waits for " << packets << " packets" );
        ASSERT_TRUE( packets <= 25 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The shares hold after any number of bytes" )
    try
    {
        DRN::CDRNSendScheduler scheduler;
        SetDefaultWeights( scheduler );
        scheduler.SetWeight( DRN::DRN_SENDCLASS_BACKGROUND, 1 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_BACKGROUND, 100 );
        scheduler.OnSent( DRN::DRN_SENDCLASS_BACKGROUND, 100 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_BACKGROUND, 0 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_INTERACTIVE, 100 );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_STATE, 100 );
        UInt32 sendClass = 0;
        UInt32 counts[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 n=0; n<30000; ++n )
        {
            ASSERT_TRUE( scheduler.SelectNext( PacketSize, sendClass ) );
            ++counts[ sendClass ];
            scheduler.OnSent( sendClass, 0x80000000u );
        }
        ASSERT_TRUE( 10000 == counts[ 1 ] && 20000 == counts[ 2 ] );
        scheduler.SetWaiting( DRN::DRN_SENDCLASS_BACKGROUND, 100 );
        ASSERT_TRUE( scheduler.SelectNext( PacketSize, sendClass ) && DRN::DRN_SENDCLASS_BACKGROUND == sendClass );
        scheduler.OnSent( sendClass, 0x80000000u );
        ASSERT_TRUE( scheduler.SelectNext( PacketSize, sendClass ) && DRN::DRN_SENDCLASS_BACKGROUND != sendClass );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The scheduler does what a plain calculation does, over random queues" )
    try
    {
        CSimulatedRandom random;
        random.Seed( 37 );
        DRN::CDRNSendScheduler scheduler;
        CSchedulerModel model;
        UInt32 wrong = 0;
        for ( UInt32 step=0; step<200000; ++step )
        {
            UInt32 choice = random.GetNext() % 100;
            UInt32 c = random.GetNext() % DRN::DRN_SENDCLASS_COUNT;
            if ( choice < 1 )
            {
                UInt32 weight = 1u << ( random.GetNext() % 4 );
                scheduler.SetWeight( c, weight );
                model.weights[ c ] = weight;
            }
            else
            if ( choice < 40 )
            {
                UInt32 bytes = 0 == random.GetNext() % 3 ? 0 : 1 + random.GetNext() % 1500;
                scheduler.SetWaiting( c, bytes );
                model.SetWaiting( c, bytes );
            }
            else
            {
                UInt32 room = random.GetNext() % 1401;
                UInt32 sendClass = 99;
                bool any = scheduler.SelectNext( room, sendClass );
                Int32 expected = model.SelectNext( room );
                wrong += any != ( expected >= 0 ) || ( any && (Int32) sendClass != expected ) ? 1 : 0;
                if ( any )
                {
                    // what was written may differ from what was announced
                    UInt32 bytes = 1 + random.GetNext() % 1500;
                    scheduler.OnSent( sendClass, bytes );
                    model.OnSent( sendClass, bytes );
                }
            }
        }
        ASSERT_TRUE( 0 == wrong );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The line of a node is shared by weight, and what one link does not use goes to the others" )
    try
    {
        DRN::CDRNUpstreamBudget budget;
        UInt32 game = budget.AddLink( 1 );
        UInt32 files = budget.AddLink( 3 );
        UInt32 other = budget.AddLink( 1 );
        ASSERT_TRUE( DRN::DRN_UNLIMITED == budget.GetSendRate( game, 0 ) );
        budget.SetLimit( 1000000 );
        ASSERT_TRUE( 1000000 == budget.GetSendRate( game, 0 ) );       // nobody else has anything
        budget.SetActive( game, 0, true );
        budget.SetActive( files, 0, true );
        budget.SetActive( other, 0, true );
        ASSERT_TRUE( 200000 == budget.GetSendRate( game, 0 ) && 600000 == budget.GetSendRate( files, 0 ) );

        budget.SetMaxRate( game, 20000 );                              // can not use its share
        ASSERT_TRUE( 20000 == budget.GetSendRate( game, 0 ) );
        ASSERT_TRUE( 735000 == budget.GetSendRate( files, 0 ) && 245000 == budget.GetSendRate( other, 0 ) );
        budget.SetMaxRate( files, 100000 );
        ASSERT_TRUE( 100000 == budget.GetSendRate( files, 0 ) && 880000 == budget.GetSendRate( other, 0 ) );
        budget.SetActive( other, 0, false );                           // has nothing
        ASSERT_TRUE( 20000 == budget.GetSendRate( game, 0 ) && 100000 == budget.GetSendRate( files, 0 ) );
        ASSERT_TRUE( 880000 == budget.GetSendRate( other, 0 ) );       // what it would get
        budget.SetMaxRate( files, DRN::DRN_UNLIMITED );
        ASSERT_TRUE( 980000 == budget.GetSendRate( files, 0 ) );
        budget.SetMaxRate( files, 0 );
        ASSERT_TRUE( 0 == budget.GetSendRate( files, 0 ) );

        budget.RemoveLink( files );
        budget.RemoveLink( files );
        UInt32 again = budget.AddLink( 0 );
        ASSERT_TRUE( again == files );
        budget.SetActive( again, 0, true );
        ASSERT_TRUE( 20000 == budget.GetSendRate( game, 0 ) && 980000 == budget.GetSendRate( again, 0 ) );

        budget.SetLimit( 1 );
        budget.SetMaxRate( game, DRN::DRN_UNLIMITED );
        ASSERT_TRUE( 1 == budget.GetSendRate( game, 0 ) );             // nobody is shut out
        budget.SetLimit( 0 );
        ASSERT_TRUE( 0 == budget.GetSendRate( game, 0 ) );
        budget.SetLimit( DRN::DRN_UNLIMITED );
        ASSERT_TRUE( DRN::DRN_UNLIMITED == budget.GetSendRate( game, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The upstream budget does what a plain calculation does, over random links" )
    try
    {
        CSimulatedRandom random;
        random.Seed( 41 );
        DRN::CDRNUpstreamBudget budget;
        GUCEF::vector< CUpstreamModelLink > model;
        UInt64 limit = 10000000;
        budget.SetLimit( limit );
        UInt32 wrong = 0;
        for ( UInt32 step=0; step<60000; ++step )
        {
            UInt32 choice = random.GetNext() % 100;
            UInt32 link = model.empty() ? 0 : random.GetNext() % (UInt32) model.size();
            if ( model.empty() || ( choice < 8 && model.size() < 80 ) )
            {
                UInt32 weight = 1 + random.GetNext() % ( 0 == choice % 2 ? 4 : 1000 );
                link = budget.AddLink( weight );
                if ( link >= model.size() )
                    model.resize( link + 1 );
                wrong += model[ link ].used ? 1 : 0;
                model[ link ] = CUpstreamModelLink();
                model[ link ].used = true;
                model[ link ].weight = weight;
            }
            else
            if ( !model[ link ].used )
                continue;
            else
            if ( choice < 12 )
            {
                budget.RemoveLink( link );
                model[ link ].used = false;
                continue;
            }
            else
            if ( choice < 40 )
            {
                model[ link ].active = 0 != random.GetNext() % 3;
                budget.SetActive( link, step, model[ link ].active );
            }
            else
            if ( choice < 70 )
            {
                model[ link ].maxRate = 0 == random.GetNext() % 4 ? DRN::DRN_UNLIMITED : (UInt64) ( random.GetNext() % ( 0 == choice % 2 ? 1000000 : 1000 ) );
                budget.SetMaxRate( link, model[ link ].maxRate );
            }
            else
            if ( choice < 71 )
            {
                limit = random.GetNext() % ( 0 == choice % 3 ? 100 : 40000000 );
                budget.SetLimit( limit );
            }

            link = random.GetNext() % (UInt32) model.size();
            if ( model[ link ].used )
                wrong += budget.GetSendRate( link, step ) != GetModelShare( model, link, limit ) ? 1 : 0;
            if ( 0 == step % 100 && limit > 10000 )
            {
                UInt64 total = 0;
                for ( UInt32 i=0; i<model.size(); ++i )
                    if ( model[ i ].used && model[ i ].active )
                        total += budget.GetSendRate( i, step );
                wrong += total > limit + model.size() ? 1 : 0;
            }
        }
        ASSERT_TRUE( 0 == wrong );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A share costs little more with a hundred times as many links" )
    GUCEF_TESTFW_SKIP_IF( IsSanitizerBuild(), "timings say nothing in a sanitizer build" );
    try
    {
        UInt64 few = TimePasses( 100, 200000 );
        UInt64 many = TimePasses( 10000, 200000 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Upstream budget, 200000 shares: " << MT::PrecisionTimerTicksToMs( few ) << " ms with 100 links, "
                                          << MT::PrecisionTimerTicksToMs( many ) << " ms with 10000" );
        ASSERT_TRUE( many < 12 * few );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pacing, scheduling and sharing allocate nothing once warm" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        DRN::CDRNPacer pacer;
        pacer.Reset( 0, PacketSize, 10, PulseUs );
        DRN::CDRNSendScheduler scheduler;
        DRN::CDRNUpstreamBudget budget;
        budget.SetLimit( 1000000 );
        for ( UInt32 i=0; i<1000; ++i )
            budget.AddLink( 1 );

        StartAllocationCounting();
        for ( UInt32 n=0; n<20000; ++n )
        {
            pacer.Take( pacer.GetCredit( n * 1000, 1000000 ) );
            scheduler.SetWaiting( n % 4, 100 );
            UInt32 sendClass = 0;
            if ( scheduler.SelectNext( PacketSize, sendClass ) )
                scheduler.OnSent( sendClass, 100 );
            UInt32 link = n % 1000;
            budget.SetActive( link, n, 0 != n % 3 );
            budget.SetMaxRate( link, n % 5000 );
            budget.GetSendRate( link, n );
            if ( 0 == n % 50 )
            {
                budget.RemoveLink( link );
                budget.AddLink( 2 );
            }
        }
        UInt32 allocations = StopAllocationCounting();
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
