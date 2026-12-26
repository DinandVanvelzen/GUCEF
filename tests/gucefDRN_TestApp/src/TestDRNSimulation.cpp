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

#include <math.h>
#include <string.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H
#include "TestDRNSimulatedBurstLoss.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H
#include "TestDRNSimulatedCubicFlow.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H
#include "TestDRNSimulatedDatagramLimit.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H
#include "TestDRNSimulatedDuplicator.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H ? */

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

#include "TestDRNSimulation.h"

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

static UInt8 Payload[ 9000 ];

/*-------------------------------------------------------------------------*/

/** A packet that starts with a number */
static void
SendNumber( CSimulatedBottleneck& line, UInt64 now, UInt32 flow, UInt32 number, UInt32 size, UInt64 from = 0, UInt64 to = 0 )
{GUCEF_TRACE;

    memcpy( Payload, &number, sizeof( number ) );
    line.Send( now, flow, Payload, size, DRN::DRN_PACKETKIND_AEAD, from, to );
}

/*-------------------------------------------------------------------------*/

static UInt32
GetNumber( const CSimulatedPacket& packet )
{GUCEF_TRACE;

    UInt32 number = 0;
    memcpy( &number, packet.GetData(), sizeof( number ) );
    return number;
}

/*-------------------------------------------------------------------------*/

/** When the next packet arrives, by going from event to event; 0 = nothing arrives anymore */
static UInt64
TakeNextArrival( CSimulatedBottleneck& line, UInt32& number )
{GUCEF_TRACE;

    while ( DRN::DRN_TIME_NEVER != line.GetNextTime() )
    {
        const CSimulatedPacket* packet = line.Receive( line.GetNextTime() );
        if ( GUCEF_NULL != packet )
        {
            number = GetNumber( *packet );
            return packet->arrivalTime;
        }
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

static bool
ArrivesAt( CSimulatedBottleneck& line, UInt32 number, UInt64 time )
{GUCEF_TRACE;

    UInt32 found = 0;
    UInt64 arrival = TakeNextArrival( line, found );
    if ( found == number && arrival == time )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Simulation: expected packet " << number << " at " << time << ", got " << found << " at " << arrival );
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
IsWithin( Float64 value, Float64 low, Float64 high, const char* what )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simulation: " << what << " = " << value << ", expected " << low << " to " << high );
    return value >= low && value <= high;
}

/*-------------------------------------------------------------------------*/

/** Also of a negative number */
static Float64
CubeRoot( Float64 value )
{GUCEF_TRACE;

    return value < 0 ? -pow( -value, 1.0 / 3.0 ) : pow( value, 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------*/

/** CUBIC flows over one line, and optionally packets at a fixed rate beside them */
class CFlowRun
{
    public:

    static const UInt32 ConstantFlow = 2;

    CSimulatedBottleneck line;
    CSimulatedCubicFlow cubic[ 2 ];
    UInt32 cubicCount;
    UInt32 constantIntervalUs;      /**< 0 = no constant flow */
    UInt32 packetSize;
    UInt64 now;
    UInt64 nextConstant;

    CFlowRun( void )
        : cubicCount( 0 )
        , constantIntervalUs( 0 )
        , packetSize( 1250 )
        , now( 1000000 )
        , nextConstant( 1000000 )
    {GUCEF_TRACE;

    }

    void AddCubic( UInt32 ackDelayUs )
    {GUCEF_TRACE;

        cubic[ cubicCount ].Start( now, line, cubicCount, packetSize, ackDelayUs );
        ++cubicCount;
    }

    void RunUntil( UInt64 end )
    {GUCEF_TRACE;

        while ( now < end )
        {
            UInt64 next = line.GetNextTime() < end ? line.GetNextTime() : end;
            for ( UInt32 i=0; i<cubicCount; ++i )
                next = cubic[ i ].GetNextTime() < next ? cubic[ i ].GetNextTime() : next;
            if ( 0 != constantIntervalUs && nextConstant < next )
                next = nextConstant;
            now = next > now ? next : now;
            const CSimulatedPacket* packet = GUCEF_NULL;
            while ( GUCEF_NULL != ( packet = line.Receive( now ) ) )
                if ( packet->flow < cubicCount )
                    cubic[ packet->flow ].OnDelivered( *packet );
            if ( 0 != constantIntervalUs && now >= nextConstant )
            {
                SendNumber( line, now, ConstantFlow, 0, packetSize );
                nextConstant += constantIntervalUs;
            }
            for ( UInt32 i=0; i<cubicCount; ++i )
                cubic[ i ].Pass( now );
        }
    }

    private:

    CFlowRun( const CFlowRun& src );
    CFlowRun& operator=( const CFlowRun& src );
};

/*-------------------------------------------------------------------------*/

/** A simulated network with routers, one packet at a time */
class CNatRun
{
    public:

    CSimulatedBottleneck line;
    CSimulatedNatNetwork network;
    CSimulatedNat natA;             /**< public host 100, inside 10 and 11 */
    CSimulatedNat natB;             /**< public host 200, inside 20 */
    UInt64 now;
    UInt64 seenFrom;                /**< of the last packet that arrived */
    UInt64 seenTo;

    CNatRun( void )
        : now( 1000000 )
        , seenFrom( 0 )
        , seenTo( 0 )
    {GUCEF_TRACE;

        natA.SetPublicHost( 100 );
        natA.AddInsideHost( 10 );
        natA.AddInsideHost( 11 );
        natB.SetPublicHost( 200 );
        natB.AddInsideHost( 20 );
        network.AddNat( natA );
        network.AddNat( natB );
        line.Configure( 0, 10000, 0, 0 );
        line.AddFilter( network );
    }

    bool Send( UInt64 from, UInt64 to )
    {GUCEF_TRACE;

        SendNumber( line, now, 0, 0, 100, from, to );
        now += 10000;
        const CSimulatedPacket* packet = line.Receive( now );
        if ( GUCEF_NULL == packet )
            return false;
        seenFrom = packet->from;
        seenTo = packet->to;
        return true;
    }

    private:

    CNatRun( const CNatRun& src );
    CNatRun& operator=( const CNatRun& src );
};

/*-------------------------------------------------------------------------*/

static UInt64
Address( UInt32 host, UInt16 port )
{GUCEF_TRACE;

    return CSimulatedNat::MakeAddress( host, port );
}

/*-------------------------------------------------------------------------*/

/** Both members learn their public address from a server and then probe each other; a probe that arrives is answered to where it came from */
static bool
CanPunch( TSimulatedNatBehaviour mappingA, TSimulatedNatBehaviour filteringA, TSimulatedNatBehaviour mappingB, TSimulatedNatBehaviour filteringB )
{GUCEF_TRACE;

    CNatRun run;
    run.natA.SetBehaviour( mappingA, filteringA );
    run.natB.SetBehaviour( mappingB, filteringB );
    UInt64 a = Address( 10, 5000 );
    UInt64 b = Address( 20, 5000 );
    UInt64 server = Address( 1, 3478 );
    if ( !run.Send( a, server ) )
        return false;
    UInt64 toA = run.seenFrom;
    if ( !run.Send( b, server ) )
        return false;
    UInt64 toB = run.seenFrom;
    bool aHeard = false;
    bool bHeard = false;
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( run.Send( a, toB ) )
        {
            toA = run.seenFrom;
            bHeard = true;
        }
        if ( run.Send( b, toA ) )
        {
            toB = run.seenFrom;
            aHeard = true;
        }
    }
    return aHeard && bHeard;
}

/*-------------------------------------------------------------------------*/

}; /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNSimulationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Simulation" );

    GUCEF_TESTFW_TESTCASE( "A line sends at its rate, delays, and drops what does not fit in its queue" )
    try
    {
        CSimulatedBottleneck line;
        line.Configure( 1000000, 20000, 10000, 0 );
        for ( UInt32 i=0; i<15; ++i )
            SendNumber( line, 0, 0, i, 1000 );
        ASSERT_TRUE( 10000 == line.GetQueueDelay( 0 ) && 9000 == line.TakeMaxQueueDelay() );
        ASSERT_TRUE( 5 == line.GetStats( 0 ).packetsDropped );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, ( i + 1 ) * 1000 + 20000 ) );
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == line.GetNextTime() && 10 == line.GetStats( 0 ).packetsReceived );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Flows that send twice what the line takes share it" )
    try
    {
        CSimulatedBottleneck line;
        line.Configure( 1000000, 5000, 20000, 0 );
        CSimulatedRandom order;
        for ( UInt64 now=0; now<20000000; now+=1000 )
        {
            UInt32 first = order.GetBelow( 2 );
            SendNumber( line, now, first, 0, 1000 );
            SendNumber( line, now, 1 - first, 0, 1000 );
            while ( GUCEF_NULL != line.Receive( now ) )
                ;
        }
        Float64 one = (Float64) line.GetStats( 0 ).bytesReceived;
        Float64 other = (Float64) line.GetStats( 1 ).bytesReceived;
        ASSERT_TRUE( IsWithin( ( one + other ) / 20.0, 990000, 1001000, "bytes per second of both" ) );
        ASSERT_TRUE( IsWithin( one / ( one + other ), 0.47, 0.53, "share of the first flow" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loss in bursts has the calculated rate and burst length" )
    try
    {
        CSimulatedBurstLoss burst;
        burst.Configure( 0.01, 0.25 );
        CSimulatedBottleneck line;
        line.AddFilter( burst );
        const UInt32 count = 400000;
        UInt32 lost = 0;
        UInt32 bursts = 0;
        bool wasLost = false;
        for ( UInt32 i=0; i<count; ++i )
        {
            SendNumber( line, i, 0, i, 100 );
            bool isLost = GUCEF_NULL == line.Receive( i );
            lost += isLost ? 1 : 0;
            bursts += isLost && !wasLost ? 1 : 0;
            wasLost = isLost;
        }
        ASSERT_TRUE( lost == burst.GetPacketsLost() && lost == line.GetStats( 0 ).packetsFiltered && 0 != bursts );
        ASSERT_TRUE( IsWithin( (Float64) lost / count, 0.01 / 0.26 * 0.93, 0.01 / 0.26 * 1.07, "loss rate" ) );
        ASSERT_TRUE( IsWithin( (Float64) lost / bursts, 3.7, 4.3, "packets per burst" ) );

        // a bad state that loses only some
        burst.Configure( 0.02, 0.1, 0.001, 0.5 );
        UInt64 before = burst.GetPacketsLost();
        for ( UInt32 i=0; i<count; ++i )
            SendNumber( line, count + i, 0, i, 100 );
        Float64 expected = ( 0.1 * 0.001 + 0.02 * 0.5 ) / 0.12;
        ASSERT_TRUE( IsWithin( (Float64) ( burst.GetPacketsLost() - before ) / count, expected * 0.93, expected * 1.07, "loss rate with two lossy states" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A varying delay keeps the order or reorders, as set" )
    try
    {
        for ( UInt32 keep=0; keep<2; ++keep )
        {
            CSimulatedJitter jitter;
            jitter.Configure( 10000, 0 != keep );
            CSimulatedBottleneck line;
            line.Configure( 0, 20000, 0, 0 );
            line.AddFilter( jitter );
            const UInt32 count = 20000;
            GUCEF::vector< UInt64 > arrivals;
            arrivals.resize( count, 0 );
            for ( UInt32 i=0; i<count; ++i )
                SendNumber( line, (UInt64) i * 1000, 0, i, 100 );
            Float64 total = 0;
            UInt64 longest = 0;
            UInt32 number = 0;
            for ( UInt32 i=0; i<count; ++i )
            {
                UInt64 arrival = TakeNextArrival( line, number );
                ASSERT_TRUE( 0 != arrival && number < count && arrival >= (UInt64) number * 1000 + 20000 && arrival <= (UInt64) number * 1000 + 30000 );
                arrivals[ number ] = arrival;
                total += (Float64) ( arrival - (UInt64) number * 1000 );
            }
            UInt32 overtaken = 0;
            for ( UInt32 i=1; i<count; ++i )
                overtaken += arrivals[ i ] < arrivals[ i - 1 ] ? 1 : 0;
            if ( 0 != keep )
            {
                ASSERT_TRUE( 0 == overtaken );
                ASSERT_TRUE( IsWithin( total / count, 25000, 30000, "mean delay with the order kept" ) );
            }
            else
            {
                // packets 1 ms apart and 0 to 10 ms extra: the later one is first in 9 * 9 / 2 of 100 cases
                ASSERT_TRUE( IsWithin( (Float64) overtaken / count, 0.385, 0.425, "packets overtaken by the next one" ) );
                ASSERT_TRUE( IsWithin( total / count, 24800, 25200, "mean delay" ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Some packets arrive twice" )
    try
    {
        CSimulatedDuplicator duplicator;
        duplicator.Configure( 0.1, 3000 );
        CSimulatedBottleneck line;
        line.Configure( 0, 10000, 0, 0 );
        line.AddFilter( duplicator );
        GUCEF::vector< UInt32 > copies;
        copies.resize( 10000, 0 );
        for ( UInt32 i=0; i<10000; ++i )
            SendNumber( line, (UInt64) i * 1000, 0, i, 100 );
        UInt32 number = 0;
        UInt64 arrival = 0;
        while ( 0 != ( arrival = TakeNextArrival( line, number ) ) )
        {
            ASSERT_TRUE( arrival == (UInt64) number * 1000 + 10000 + copies[ number ] * 3000 );
            ++copies[ number ];
        }
        UInt32 twice = 0;
        for ( UInt32 i=0; i<10000; ++i )
        {
            ASSERT_TRUE( 1 == copies[ i ] || 2 == copies[ i ] );
            twice += copies[ i ] - 1;
        }
        ASSERT_TRUE( IsWithin( twice, 900, 1100, "packets that arrived twice" ) );
        ASSERT_TRUE( twice == line.GetStats( 0 ).packetsDuplicated && 10000 + twice == line.GetStats( 0 ).packetsReceived );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rate, delay and loss change on a schedule, and the queue goes on at the new rate" )
    try
    {
        CSimulatedBottleneck line;
        line.Configure( 1000000, 10000, 0, 0 );
        line.AddChange( 50000, 500000, 10000, 0, 0 );
        line.AddChange( 200000, 500000, 50000, 0, 0 );
        line.AddChange( 300000, 500000, 50000, 0, 1.0 );
        line.AddChange( 400000, 1000000, 10000, 3000, 0 );
        for ( UInt32 i=0; i<100; ++i )
            SendNumber( line, 0, 0, i, 1000 );
        for ( UInt32 i=0; i<50; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, ( i + 1 ) * 1000 + 10000 ) );
        for ( UInt32 i=50; i<100; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, 50000 + ( i - 49 ) * 2000 + 10000 ) );
        SendNumber( line, 200000, 0, 100, 1000 );
        ASSERT_TRUE( ArrivesAt( line, 100, 252000 ) );
        SendNumber( line, 300000, 0, 101, 1000 );
        ASSERT_TRUE( 1 == line.GetStats( 0 ).packetsLost && DRN::DRN_TIME_NEVER == line.GetNextTime() );
        for ( UInt32 i=0; i<5; ++i )
            SendNumber( line, 400000, 0, 102 + i, 1000 );
        ASSERT_TRUE( 2 == line.GetStats( 0 ).packetsDropped );
        ASSERT_TRUE( ArrivesAt( line, 102, 411000 ) );

        // a queue that drains faster
        CSimulatedBottleneck faster;
        faster.Configure( 500000, 0, 0, 0 );
        faster.AddChange( 10000, 1000000, 0, 0, 0 );
        for ( UInt32 i=0; i<10; ++i )
            SendNumber( faster, 0, 0, i, 1000 );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( ArrivesAt( faster, i, i < 5 ? ( i + 1 ) * 2000 : 10000 + ( i - 4 ) * 1000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An interruption holds what waits or loses what comes" )
    try
    {
        CSimulatedBottleneck line;
        line.Configure( 1000000, 10000, 10000, 0 );
        line.AddInterruption( 3000, 100000, true );
        line.AddInterruption( 200000, 50000, false );
        for ( UInt32 i=0; i<10; ++i )
            SendNumber( line, 0, 0, i, 1000 );
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, ( i + 1 ) * 1000 + 10000 ) );
        // 7 wait, so 3 more fit in the queue, however long the line holds them
        for ( UInt32 i=10; i<15; ++i )
            SendNumber( line, 50000, 0, i, 1000 );
        ASSERT_TRUE( 2 == line.GetStats( 0 ).packetsDropped );
        for ( UInt32 i=3; i<13; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, 100000 + ( i + 1 ) * 1000 + 10000 ) );
        SendNumber( line, 210000, 0, 20, 1000 );
        SendNumber( line, 260000, 0, 21, 1000 );
        ASSERT_TRUE( 1 == line.GetStats( 0 ).packetsInterrupted );
        ASSERT_TRUE( ArrivesAt( line, 21, 271000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Senders with a line of their own queue there and share the line to the receiver" )
    try
    {
        CSimulatedBottleneck line;
        line.Configure( 2000000, 20000, 0, 0 );
        for ( UInt32 i=0; i<4; ++i )
            line.SetAccessLine( i, 1000000, 5000, 0 );
        for ( UInt32 i=0; i<4; ++i )
            SendNumber( line, 0, i, i, 1000 );
        ASSERT_TRUE( 6000 == line.GetNextTime() );
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( ArrivesAt( line, i, 26500 + i * 500 ) );

        // a slow sender fills its own queue only
        line.SetAccessLine( 0, 100000, 5000, 5000 );
        for ( UInt32 i=0; i<10; ++i )
            SendNumber( line, 100000, 0, i, 1000 );
        SendNumber( line, 100000, 1, 100, 1000 );
        ASSERT_TRUE( 5 == line.GetStats( 0 ).packetsDroppedOwnLine && 5 == line.GetStats( 0 ).packetsDropped );
        ASSERT_TRUE( ArrivesAt( line, 100, 126500 ) );
        ASSERT_TRUE( ArrivesAt( line, 0, 135500 ) );

        // four that send 1 MB/s each into 2 MB/s
        CSimulatedBottleneck shared;
        shared.Configure( 2000000, 20000, 40000, 0 );
        for ( UInt32 i=0; i<4; ++i )
            shared.SetAccessLine( i, 1250000, 1000 + i * 100, 20000 );
        CSimulatedRandom order;
        for ( UInt64 now=0; now<20000000; now+=1000 )
        {
            UInt32 first = order.GetBelow( 4 );
            for ( UInt32 i=0; i<4; ++i )
                SendNumber( shared, now, ( first + i ) % 4, 0, 1000 );
            while ( GUCEF_NULL != shared.Receive( now ) )
                ;
        }
        UInt64 total = 0;
        for ( UInt32 i=0; i<4; ++i )
            total += shared.GetStats( i ).bytesReceived;
        ASSERT_TRUE( IsWithin( (Float64) total / 20.0, 1970000, 2001000, "bytes per second of four senders" ) );
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( 0 != shared.GetStats( i ).bytesReceived );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A path loses datagrams above its size, which can change" )
    try
    {
        CSimulatedDatagramLimit limit;
        limit.SetMaxSize( 1300 );
        limit.AddChange( 1000000, 1100 );
        limit.AddChange( 2000000, 0 );
        CSimulatedBottleneck line;
        line.AddFilter( limit );
        SendNumber( line, 0, 0, 1, 1300 );
        SendNumber( line, 0, 0, 2, 1301 );
        ASSERT_TRUE( ArrivesAt( line, 1, 0 ) || 1 == limit.GetPacketsLost() );
        ASSERT_TRUE( 1 == limit.GetPacketsLost() && 1 == line.GetStats( 0 ).packetsReceived );
        SendNumber( line, 1000000, 0, 3, 1200 );
        ASSERT_TRUE( 2 == limit.GetPacketsLost() && 1100 == limit.GetMaxSize() );
        SendNumber( line, 2000000, 0, 4, 9000 );
        ASSERT_TRUE( ArrivesAt( line, 4, 2000000 ) && 2 == limit.GetPacketsLost() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every kind of mapping and filtering gives and lets through what it should" )
    try
    {
        for ( UInt32 m=0; m<3; ++m )
        {
            for ( UInt32 f=0; f<3; ++f )
            {
                CNatRun run;
                run.natA.SetBehaviour( (TSimulatedNatBehaviour) m, (TSimulatedNatBehaviour) f );
                UInt64 inside = Address( 10, 5000 );
                ASSERT_TRUE( run.Send( inside, Address( 1, 1 ) ) );
                UInt64 first = run.seenFrom;
                ASSERT_TRUE( 100 == CSimulatedNat::GetHost( first ) && Address( 1, 1 ) == run.seenTo );

                // who may send to the mapping of the first destination
                ASSERT_TRUE( run.Send( Address( 1, 1 ), first ) && inside == run.seenTo && Address( 1, 1 ) == run.seenFrom );
                ASSERT_TRUE( run.Send( Address( 1, 2 ), first ) == ( f != SIMNAT_ADDRESS_AND_PORT_DEPENDENT ) );
                ASSERT_TRUE( run.Send( Address( 2, 1 ), first ) == ( f == SIMNAT_ENDPOINT_INDEPENDENT ) );
                ASSERT_TRUE( !run.Send( Address( 1, 1 ), Address( 100, 1 ) ) );

                // which destinations share the mapping
                ASSERT_TRUE( run.Send( inside, Address( 1, 2 ) ) );
                ASSERT_TRUE( ( run.seenFrom == first ) == ( m != SIMNAT_ADDRESS_AND_PORT_DEPENDENT ) );
                ASSERT_TRUE( run.Send( inside, Address( 2, 1 ) ) );
                ASSERT_TRUE( ( run.seenFrom == first ) == ( m == SIMNAT_ENDPOINT_INDEPENDENT ) );
                ASSERT_TRUE( ( SIMNAT_ENDPOINT_INDEPENDENT == m ? 1U : SIMNAT_ADDRESS_DEPENDENT == m ? 2U : 3U ) == run.natA.GetMappingCount( run.now ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Private addresses, hairpin, filtering at arrival, timeout and rebinding of a mapping" )
    try
    {
        CNatRun run;
        UInt64 one = Address( 10, 5000 );
        UInt64 neighbour = Address( 11, 5000 );
        UInt64 server = Address( 1, 3478 );
        ASSERT_TRUE( !run.Send( server, one ) && !run.Send( Address( 20, 5000 ), one ) );
        ASSERT_TRUE( run.Send( one, neighbour ) && one == run.seenFrom && neighbour == run.seenTo );

        ASSERT_TRUE( run.Send( neighbour, server ) );
        UInt64 neighbourPublic = run.seenFrom;
        ASSERT_TRUE( !run.Send( one, neighbourPublic ) );
        run.natA.SetHairpin( true );
        ASSERT_TRUE( !run.Send( one, neighbourPublic ) );      // the neighbour has not sent there
        run.natA.SetBehaviour( SIMNAT_ENDPOINT_INDEPENDENT, SIMNAT_ENDPOINT_INDEPENDENT );
        run.natA.SetHairpin( false );
        ASSERT_TRUE( !run.Send( one, neighbourPublic ) );
        run.natA.SetHairpin( true );
        ASSERT_TRUE( run.Send( one, neighbourPublic ) && neighbour == run.seenTo && 100 == CSimulatedNat::GetHost( run.seenFrom ) );

        // what is on its way in passes when the inside sends before it arrives
        run.natA.SetBehaviour( SIMNAT_ENDPOINT_INDEPENDENT, SIMNAT_ADDRESS_AND_PORT_DEPENDENT );
        UInt64 other = Address( 2, 2 );
        SendNumber( run.line, run.now, 0, 0, 100, other, neighbourPublic );
        SendNumber( run.line, run.now + 2000, 0, 1, 100, neighbour, other );
        UInt32 number = 0;
        ASSERT_TRUE( 0 != TakeNextArrival( run.line, number ) && 0 == number );
        ASSERT_TRUE( 0 != TakeNextArrival( run.line, number ) && 1 == number );
        run.now += 20000;

        CNatRun timed;
        timed.natA.SetMappingTimeout( 30000000 );
        ASSERT_TRUE( timed.Send( one, server ) );
        UInt64 mapped = timed.seenFrom;
        timed.now = 21000000;
        ASSERT_TRUE( timed.Send( server, mapped ) );
        timed.now = 32000000;                                   // what came in did not keep it alive
        ASSERT_TRUE( !timed.Send( server, mapped ) && 0 == timed.natA.GetMappingCount( timed.now ) );
        ASSERT_TRUE( timed.Send( one, server ) && mapped != timed.seenFrom );
        ASSERT_TRUE( 1 == timed.natA.GetPacketsRefused() );

        CNatRun rebound;
        rebound.natA.AddRebind( 2000000 );
        ASSERT_TRUE( rebound.Send( one, server ) );
        mapped = rebound.seenFrom;
        rebound.now = 1900000;
        ASSERT_TRUE( rebound.Send( one, server ) && mapped == rebound.seenFrom );
        rebound.now = 2000000;
        ASSERT_TRUE( !rebound.Send( server, mapped ) );
        ASSERT_TRUE( rebound.Send( one, server ) && mapped != rebound.seenFrom );
        ASSERT_TRUE( rebound.Send( server, rebound.seenFrom ) && one == rebound.seenTo );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes get through two routers unless the addresses they learned do not hold" )
    try
    {
        const TSimulatedNatBehaviour ei = SIMNAT_ENDPOINT_INDEPENDENT;
        const TSimulatedNatBehaviour ad = SIMNAT_ADDRESS_DEPENDENT;
        const TSimulatedNatBehaviour apd = SIMNAT_ADDRESS_AND_PORT_DEPENDENT;
        ASSERT_TRUE( CanPunch( ei, ei, ei, ei ) );
        ASSERT_TRUE( CanPunch( ei, apd, ei, apd ) );
        ASSERT_TRUE( CanPunch( apd, apd, ei, ei ) );
        ASSERT_TRUE( CanPunch( apd, apd, ei, ad ) );
        ASSERT_TRUE( !CanPunch( apd, apd, ei, apd ) );
        ASSERT_TRUE( !CanPunch( ei, apd, apd, apd ) );
        ASSERT_TRUE( !CanPunch( apd, apd, apd, apd ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A loss based flow draws the sawtooth of CUBIC" )
    try
    {
        // 100 Mbit/s, 100 ms there and back, a queue of 100 ms: the window can reach 2.5 MB
        CFlowRun run;
        run.line.Configure( 12500000, 50000, 1250000, 0 );
        run.AddCubic( 50000 );
        CSimulatedCubicFlow& flow = run.cubic[ 0 ];

        // the curve is defined by the window at the loss; a loss below the last one lowers the plateau to 0.85 of it (fast convergence)
        Float64 plateau = 0;
        UInt32 cuts = 0;
        while ( cuts < 4 && run.now < 100000000 )
        {
            run.RunUntil( run.now + 10000 );
            if ( flow.GetCongestionEvents() != cuts )
            {
                cuts = flow.GetCongestionEvents();
                Float64 peak = (Float64) flow.GetLastCutWindow() / 1250.0;
                plateau = peak < plateau ? 0.85 * peak : peak;
            }
        }
        UInt64 ackedBefore = flow.GetBytesAcknowledged();
        UInt64 start = run.now;
        UInt32 lowered = 0;
        for ( UInt32 cycle=0; cycle<4; ++cycle )
        {
            UInt64 cutTime = flow.GetLastCutTime();
            Float64 peak = (Float64) flow.GetLastCutWindow() / 1250.0;          // in packets
            ASSERT_TRUE( IsWithin( peak, 1970, 2060, "window at the loss, packets" ) );
            lowered += plateau < peak ? 1 : 0;

            // W(t) = 0.4 (t-K)^3 + plateau, K = the cube root of ( plateau - 0.7 peak ) / 0.4
            Float64 k = CubeRoot( ( plateau - 0.7 * peak ) / 0.4 );
            for ( UInt32 i=0; i<4; ++i )
            {
                Float64 t = 0.3 + 2.0 * i;
                run.RunUntil( cutTime + (UInt64) ( t * 1000000 ) );
                Float64 expected = plateau + 0.4 * ( t - k ) * ( t - k ) * ( t - k );
                ASSERT_TRUE( IsWithin( (Float64) flow.GetCongestionWindow() / 1250.0 / expected, 0.97, 1.02, "window compared with the curve" ) );
            }
            while ( flow.GetCongestionEvents() == cuts && run.now < cutTime + 30000000 )
                run.RunUntil( run.now + 10000 );
            cuts = flow.GetCongestionEvents();
            Float64 next = (Float64) flow.GetLastCutWindow() / 1250.0;
            Float64 expectedSeconds = k + CubeRoot( ( next - plateau ) / 0.4 );
            ASSERT_TRUE( IsWithin( (Float64) ( flow.GetLastCutTime() - cutTime ) / 1000000.0 / expectedSeconds, 0.93, 1.07, "time to the next loss compared with the curve" ) );
            plateau = next < plateau ? 0.85 * next : next;
        }
        ASSERT_TRUE( 0 != lowered && lowered < 4 );
        ASSERT_TRUE( 0 == flow.GetTimeouts() );
        ASSERT_TRUE( IsWithin( (Float64) ( flow.GetBytesAcknowledged() - ackedBefore ) * 1000000.0 / (Float64) ( run.now - start ) / 12500000.0, 0.95, 1.01, "part of the line used" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "On a short path the loss based flow grows at least as fast as an additive increase" )
    try
    {
        // 10 Mbit/s, 10 ms: the window is around 21 packets; the curve alone would take seconds after each cut
        CFlowRun run;
        run.line.Configure( 1250000, 5000, 12500, 0 );
        run.AddCubic( 5000 );
        run.RunUntil( run.now + 20000000 );
        ASSERT_TRUE( IsWithin( run.cubic[ 0 ].GetCongestionEvents(), 40, 200, "cuts in 20 s" ) );
        ASSERT_TRUE( IsWithin( (Float64) run.cubic[ 0 ].GetBytesAcknowledged() / 20.0 / 1250000.0, 0.95, 1.01, "part of the line used" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Loss based flows share a line with each other and with a flow of a fixed rate" )
    try
    {
        CFlowRun two;
        two.line.Configure( 1250000, 20000, 50000, 0 );
        two.AddCubic( 20000 );
        two.RunUntil( two.now + 2000000 );
        two.AddCubic( 20000 );
        two.RunUntil( two.now + 60000000 );
        Float64 one = (Float64) two.cubic[ 0 ].GetBytesAcknowledged();
        Float64 other = (Float64) two.cubic[ 1 ].GetBytesAcknowledged();
        ASSERT_TRUE( IsWithin( other / ( one + other ), 0.35, 0.60, "share of the flow that came later" ) );
        ASSERT_TRUE( IsWithin( ( one + other ) / 62.0 / 1250000.0, 0.95, 1.01, "part of the line used" ) );

        CFlowRun mixed;
        mixed.line.Configure( 1250000, 20000, 50000, 0 );
        mixed.constantIntervalUs = 2000;        // half of the line
        mixed.AddCubic( 20000 );
        mixed.RunUntil( mixed.now + 30000000 );
        ASSERT_TRUE( IsWithin( (Float64) mixed.cubic[ 0 ].GetBytesAcknowledged() / 30.0 / 1250000.0, 0.40, 0.55, "part of the line for the loss based flow" ) );
        ASSERT_TRUE( IsWithin( (Float64) mixed.line.GetStats( CFlowRun::ConstantFlow ).bytesReceived / 30.0 / 1250000.0, 0.45, 0.51, "part of the line for the fixed one" ) );

        // it stops when told, and finds its way again after an interruption
        mixed.line.AddInterruption( mixed.now + 1000000, 3000000, false );
        mixed.RunUntil( mixed.now + 6000000 );
        ASSERT_TRUE( 0 != mixed.cubic[ 0 ].GetTimeouts() );
        UInt64 acked = mixed.cubic[ 0 ].GetBytesAcknowledged();
        mixed.RunUntil( mixed.now + 5000000 );
        ASSERT_TRUE( mixed.cubic[ 0 ].GetBytesAcknowledged() > acked + 1000000 );
        mixed.cubic[ 0 ].Stop();
        mixed.RunUntil( mixed.now + 1000000 );
        ASSERT_TRUE( 0 == mixed.cubic[ 0 ].GetBytesInFlight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The same seed gives the same run, another one another" )
    try
    {
        UInt64 results[ 3 ][ 4 ];
        for ( UInt32 r=0; r<3; ++r )
        {
            UInt32 seed = 2 == r ? 8 : 7;
            CSimulatedBurstLoss burst;
            burst.Configure( 0.005, 0.3 );
            burst.SetSeed( seed );
            CSimulatedJitter jitter;
            jitter.Configure( 5000, false );
            jitter.SetSeed( seed );
            CSimulatedDuplicator duplicator;
            duplicator.Configure( 0.01, 100 );
            duplicator.SetSeed( seed );
            CFlowRun run;
            run.line.Configure( 1250000, 20000, 50000, 0.001 );
            run.line.SetSeed( seed );
            run.line.AddFilter( burst );
            run.line.AddFilter( jitter );
            run.line.AddFilter( duplicator );
            run.AddCubic( 20000 );
            run.RunUntil( run.now + 20000000 );
            const CSimulatedBottleneck::CFlowStats& stats = run.line.GetStats( 0 );
            results[ r ][ 0 ] = stats.packetsSent;
            results[ r ][ 1 ] = stats.packetsReceived;
            results[ r ][ 2 ] = stats.packetsLost + 1000 * stats.packetsFiltered + 1000000 * stats.packetsDuplicated;
            results[ r ][ 3 ] = run.cubic[ 0 ].GetBytesAcknowledged();
        }
        ASSERT_TRUE( 0 == memcmp( results[ 0 ], results[ 1 ], sizeof( results[ 0 ] ) ) );
        ASSERT_TRUE( 0 != memcmp( results[ 0 ], results[ 2 ], sizeof( results[ 0 ] ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A minute of 100 Mbit/s simulates fast and without allocations once warm" )
    try
    {
        CSimulatedJitter jitter;
        jitter.Configure( 2000, true );
        CFlowRun run;
        run.line.Configure( 12500000, 10000, 250000, 0 );
        run.line.AddFilter( jitter );
        run.line.SetAccessLine( 0, 25000000, 1000, 0 );
        run.AddCubic( 10000 );
        UInt64 ticks = MT::PrecisionTickCount();
        run.RunUntil( run.now + 20000000 );
        StartAllocationCounting();
        run.RunUntil( run.now + 40000000 );
        UInt32 allocations = StopAllocationCounting();
        UInt64 milliseconds = ( MT::PrecisionTickCount() - ticks ) * 1000 / MT::PrecisionTimerResolution();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simulation: 60 s with " << run.line.GetStats( 0 ).packetsSent << " packets took " << milliseconds << " ms, " << allocations << " allocations once warm" );
        ASSERT_TRUE( run.line.GetStats( 0 ).bytesReceived > 700000000 );
        ASSERT_TRUE( !IsAllocationCountingAvailable() || 0 == allocations );
        ASSERT_TRUE( IsSanitizerBuild() || milliseconds < 3000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
