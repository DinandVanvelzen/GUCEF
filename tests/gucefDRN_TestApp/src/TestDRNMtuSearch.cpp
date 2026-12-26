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

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_CDRNPATHMTUSEARCH_H
#include "gucefDRN_CDRNPathMtuSearch.h"
#define GUCEF_DRN_CDRNPATHMTUSEARCH_H
#endif /* GUCEF_DRN_CDRNPATHMTUSEARCH_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

#include "TestDRNMtuSearch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------*/

const UInt64 Ms = 1000;
const UInt64 Second = 1000000;
const UInt64 Minute = 60 * Second;
const UInt32 SmallPacket = 100;

const UInt32 LimitCount = 8;
const UInt32 Limits[ LimitCount ] = { 1200, 1280, 1400, 1452, 1472, 1500, 8900, 65507 };

/*-------------------------------------------------------------------------*/

/** The largest size the search may stop short of a limit */
UInt32
Margin( UInt32 size )
{GUCEF_TRACE;

    UInt32 gain = size >> 7;
    return gain < 16 ? 16 : gain;
}

/*-------------------------------------------------------------------------*/

bool
IsFound( UInt32 size, UInt32 limit )
{GUCEF_TRACE;

    return size <= limit && size + Margin( size ) >= limit;
}

/*-------------------------------------------------------------------------*/

class CMtuEvent
{
    public:

    UInt64 time;
    UInt32 size;
    bool isTest;
    bool arrived;
};

/*-------------------------------------------------------------------------*/

/**
 *  A path with a limit, loss, delay and reordering, a sender that reports what became of each packet, and ordinary traffic
 *  that alternates between packets of the size that works and small ones
 */
class CMtuSimulation
{
    public:

    DRN::CDRNPathMtuSearch search;
    DRNTEST::CSimulatedRandom random;
    GUCEF::vector< CMtuEvent > events;
    UInt64 now;
    UInt32 limit;
    Float64 loss;                   /**< of each packet on its own */
    Float64 burstStart;             /**< chance per packet that everything is lost from there on ... */
    Float64 burstEnd;               /**< ... and that this ends */
    bool inBurst;
    bool isDown;                    /**< everything is lost */
    bool reportsTestLoss;           /**< false: a lost test is never reported */
    UInt64 rtt;
    UInt64 jitter;
    UInt64 trafficInterval;         /**< 0 = no ordinary traffic */
    UInt64 nextTraffic;
    UInt32 trafficCount;
    UInt32 testCount;
    UInt32 dropCount;               /**< times the size went down by a packet result */
    UInt64 lastDropTime;
    UInt32 largestSize;             /**< of all GetSize() results */

    CMtuSimulation( UInt32 seed, UInt32 pathLimit, UInt32 maxSize )
        : now( 0 )
        , limit( pathLimit )
        , loss( 0 )
        , burstStart( 0 )
        , burstEnd( 1 )
        , inBurst( false )
        , isDown( false )
        , reportsTestLoss( true )
        , rtt( 50 * Ms )
        , jitter( 0 )
        , trafficInterval( 0 )
        , nextTraffic( 0 )
        , trafficCount( 0 )
        , testCount( 0 )
        , dropCount( 0 )
        , lastDropTime( 0 )
        , largestSize( 0 )
    {GUCEF_TRACE;

        random.Seed( seed );
        search.Reset( 0, maxSize );
    }

    bool Carries( UInt32 size )
    {GUCEF_TRACE;

        if ( inBurst )
            inBurst = random.GetFraction() >= burstEnd;
        else
            inBurst = burstStart > 0 && random.GetFraction() < burstStart;
        bool isLost = loss > 0 && random.GetFraction() < loss;
        return !isDown && !inBurst && !isLost && size <= limit;
    }

    void Send( UInt32 size, bool isTest )
    {GUCEF_TRACE;

        CMtuEvent event;
        event.size = size;
        event.isTest = isTest;
        event.arrived = Carries( size );
        if ( isTest && !event.arrived && !reportsTestLoss )
            return;
        event.time = now + ( event.arrived ? rtt : rtt + rtt / 2 );
        if ( jitter > 0 )
            event.time += random.GetBelow( (UInt32) jitter );
        events.push_back( event );
    }

    /** Runs up to the given time, or up to the end of the first search when asked to */
    void Run( UInt64 until, bool stopWhenSearched = false )
    {GUCEF_TRACE;

        UInt32 standstill = 0;
        while ( true )
        {
            UInt64 stepStart = now;
            UInt32 size = 0;
            if ( search.TakeTest( now, size ) )
            {
                ++testCount;
                Send( size, true );
            }
            if ( trafficInterval > 0 && now >= nextTraffic )
            {
                ++trafficCount;
                bool isSmall = 0 == ( trafficCount & 1 ) || search.WantsSmallPacket();
                Send( isSmall ? SmallPacket : search.GetSize(), false );
                nextTraffic = now + trafficInterval;
            }

            // a search that ended has its next time far away, or none
            if ( stopWhenSearched && search.GetNextTime() > now + 2 * DRN::CDRNPathMtuSearch::ResultTimeoutUs )
                return;

            UInt64 next = search.GetNextTime();
            if ( trafficInterval > 0 && nextTraffic < next )
                next = nextTraffic;
            for ( UInt32 i=0; i<(UInt32) events.size(); ++i )
                if ( events[ i ].time < next )
                    next = events[ i ].time;
            if ( next > until )
            {
                now = until;
                return;
            }
            if ( next > now )
                now = next;

            // a next time that stays in the past would let a caller that sleeps until then spin
            standstill = now == stepStart && events.empty() ? standstill + 1 : 0;
            if ( standstill > 100 )
            {
                ASSERT_TRUE( standstill <= 100 );
                now = until;
                return;
            }

            UInt32 i = 0;
            while ( i < (UInt32) events.size() )
            {
                if ( events[ i ].time > now )
                {
                    ++i;
                    continue;
                }
                CMtuEvent event = events[ i ];
                events[ i ] = events[ events.size() - 1 ];
                events.pop_back();

                UInt32 before = search.GetSize();
                if ( event.isTest )
                {
                    search.OnTestResult( now, event.size, event.arrived );
                }
                else
                {
                    search.OnPacketResult( now, event.size, event.arrived );
                    if ( search.GetSize() < before )
                    {
                        ++dropCount;
                        lastDropTime = now;
                    }
                }
                if ( search.GetSize() > largestSize )
                    largestSize = search.GetSize();
            }
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Takes the test that is due and says it arrived or not, without a path */
bool
TakeAndReport( DRN::CDRNPathMtuSearch& search, UInt64& now, UInt32 expectedSize, bool arrived )
{GUCEF_TRACE;

    if ( search.GetNextTime() > now )
        now = search.GetNextTime();
    UInt32 size = 0;
    if ( !search.TakeTest( now, size ) || size != expectedSize )
        return false;
    now += 10 * Ms;
    search.OnTestResult( now, size, arrived );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A search that found the given size, on a path without loss */
void
Settle( CMtuSimulation& path )
{GUCEF_TRACE;

    path.Run( path.now + 5 * Minute, true );
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNMtuSearchTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.MtuSearch" );

    GUCEF_TESTFW_TESTCASE( "Any limit of the interface is safe, at or below the base size there is nothing to test" )
        try
        {
            const UInt32 maxSizes[] = { 0, 1, 2, 600, 1199, 1200, 1201, 1216, 1217, 1399, 1400, 1401, 9000, 65507, GUCEF_UINT32MAX };
            for ( UInt32 i=0; i<sizeof( maxSizes ) / sizeof( maxSizes[ 0 ] ); ++i )
            {
                UInt32 maxSize = maxSizes[ i ];
                CMtuSimulation path( i + 1, GUCEF_UINT32MAX, maxSize );
                ASSERT_TRUE( path.search.GetSize() == ( maxSize < 1200 ? maxSize : 1200 ) );
                ASSERT_TRUE( ( maxSize <= 1200 ) == ( DRN::DRN_TIME_NEVER == path.search.GetNextTime() ) );
                Settle( path );
                ASSERT_TRUE( path.search.GetSize() == maxSize || ( maxSize > 1200 && IsFound( path.search.GetSize(), maxSize ) ) );
                ASSERT_TRUE( path.testCount <= 60 );
            }
            DRN::CDRNPathMtuSearch untouched;
            UInt32 size = 0;
            ASSERT_TRUE( 1200 == untouched.GetSize() && !untouched.TakeTest( 100 * Minute, size ) );
            untouched.OnPathChanged( 1 );
            ASSERT_TRUE( 1200 == untouched.GetSize() && DRN::DRN_TIME_NEVER == untouched.GetNextTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The order of the tests is the base size, 1400, the limit of the interface and then halves" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            ASSERT_TRUE( 1200 == search.GetSize() );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            ASSERT_TRUE( 1400 == search.GetSize() );
            for ( UInt32 i=0; i<4; ++i )
            {
                ASSERT_TRUE( TakeAndReport( search, now, 1500, false ) );
            }
            ASSERT_TRUE( TakeAndReport( search, now, 1450, true ) );
            ASSERT_TRUE( 1450 == search.GetSize() );
            ASSERT_TRUE( TakeAndReport( search, now, 1475, true ) );
            ASSERT_TRUE( TakeAndReport( search, now, 1487, true ) );
            ASSERT_TRUE( 1487 == search.GetSize() );
            ASSERT_TRUE( now + 600 * Second == search.GetNextTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A size fails after four lost tests, not after three" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( TakeAndReport( search, now, 1400, false ) );
            }
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            ASSERT_TRUE( 1400 == search.GetSize() );
            // the count begins again for the next size
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( TakeAndReport( search, now, 1500, false ) );
            }
            ASSERT_TRUE( TakeAndReport( search, now, 1500, true ) );
            ASSERT_TRUE( 1500 == search.GetSize() && DRN::DRN_TIME_NEVER == search.GetNextTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every limit is found, in few tests" )
        try
        {
            for ( UInt32 i=0; i<LimitCount; ++i )
            {
                for ( UInt32 atLimit=0; atLimit<2; ++atLimit )
                {
                    UInt32 maxSize = 0 != atLimit ? Limits[ i ] : 65507;
                    CMtuSimulation path( 7, Limits[ i ], maxSize );
                    UInt64 foundTime = 0;
                    while ( path.now < 5 * Minute && !IsFound( path.search.GetSize(), Limits[ i ] ) )
                    {
                        path.Run( path.now + Ms );
                        foundTime = path.now;
                    }
                    UInt32 testsToFind = path.testCount;
                    Settle( path );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MtuSearch: limit " << Limits[ i ] << " of an interface of " << maxSize << ", rtt 50 ms: size " <<
                        path.search.GetSize() << ", within the margin after " << testsToFind << " tests and " << foundTime / Ms << " ms, search ended after " <<
                        path.testCount << " tests and " << path.now / Ms << " ms" );
                    ASSERT_TRUE( IsFound( path.search.GetSize(), Limits[ i ] ) );
                    ASSERT_TRUE( path.largestSize <= Limits[ i ] );
                    ASSERT_TRUE( path.testCount <= ( 65507 == maxSize ? 40u : 25u ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With loss, delay and reordering the size never passes the limit and is found" )
        try
        {
            const UInt32 lossPercent[] = { 0, 5, 20, 30 };
            const UInt32 seedCount = 200;
            for ( UInt32 n=0; n<4; ++n )
            {
                for ( UInt32 i=0; i<LimitCount; ++i )
                {
                    UInt32 foundFirst = 0;
                    UInt32 foundLater = 0;
                    UInt64 totalTime = 0;
                    UInt32 totalTests = 0;
                    for ( UInt32 seed=1; seed<=seedCount; ++seed )
                    {
                        UInt32 maxSize = Limits[ i ] <= 1500 ? 1500 : ( 8900 == Limits[ i ] ? 9000 : 65507 );
                        CMtuSimulation path( seed * 31 + n, Limits[ i ], maxSize );
                        path.loss = lossPercent[ n ] / 100.0;
                        path.jitter = 400 * Ms;
                        Settle( path );
                        ASSERT_TRUE( path.largestSize <= Limits[ i ] );
                        totalTime += path.now;
                        totalTests += path.testCount;
                        if ( IsFound( path.search.GetSize(), Limits[ i ] ) )
                            ++foundFirst;
                        path.Run( path.now + 60 * Minute );
                        ASSERT_TRUE( path.largestSize <= Limits[ i ] );
                        if ( IsFound( path.search.GetSize(), Limits[ i ] ) )
                            ++foundLater;
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MtuSearch: loss " << lossPercent[ n ] << " %, limit " << Limits[ i ] << ": found by the first search " <<
                        foundFirst << " of " << seedCount << ", an hour later " << foundLater << ", first search " << totalTests / seedCount << " tests and " <<
                        totalTime / seedCount / Ms << " ms on average" );
                    ASSERT_TRUE( foundFirst >= ( lossPercent[ n ] <= 5 ? seedCount - 1 : seedCount * 92 / 100 ) );
                    ASSERT_TRUE( foundLater >= seedCount - 1 );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A test of which nothing is ever heard does not stop the search" )
        try
        {
            CMtuSimulation path( 3, 1452, 1500 );
            path.reportsTestLoss = false;
            Settle( path );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 1452 ) );

            CMtuSimulation silent( 4, 1452, 65507 );
            silent.isDown = true;
            silent.reportsTestLoss = false;
            Settle( silent );
            ASSERT_TRUE( 1200 == silent.search.GetSize() && silent.now < 10 * Minute );
            ASSERT_TRUE( silent.search.GetNextTime() > silent.now && silent.search.GetNextTime() <= silent.now + 600 * Second );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Results that are late, double or about a size that was not asked for do no harm" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            // before any test is taken, and for other sizes
            search.OnTestResult( now, 1400, true );
            search.OnTestResult( now, 0, true );
            ASSERT_TRUE( 1200 == search.GetSize() );
            UInt32 size = 0;
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size );
            search.OnTestResult( now, 1500, true );
            search.OnTestResult( now, 9000, true );
            for ( UInt32 i=0; i<10; ++i )
                search.OnTestResult( now, 1300, false );
            ASSERT_TRUE( 1200 == search.GetSize() );
            // the same loss reported again and again counts once
            for ( UInt32 i=0; i<10; ++i )
                search.OnTestResult( now, 1400, false );
            ASSERT_TRUE( now + 100 * Ms == search.GetNextTime() );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, false ) );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, false ) );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            ASSERT_TRUE( 1400 == search.GetSize() );
            search.OnTestResult( now, 1400, true );
            search.OnTestResult( now, 1400, false );
            ASSERT_TRUE( 1400 == search.GetSize() );

            // a test that timed out and is reported as lost after all is not counted twice
            ASSERT_TRUE( search.TakeTest( now, size ) && 1500 == size );
            now = search.GetNextTime();
            ASSERT_TRUE( search.TakeTest( now, size ) && 1500 == size );
            search.OnTestResult( now, 1500, false );
            ASSERT_TRUE( now + 5 * Second == search.GetNextTime() );
            search.OnTestResult( now, 1500, false );
            ASSERT_TRUE( TakeAndReport( search, now, 1500, false ) );
            ASSERT_TRUE( TakeAndReport( search, now, 1500, true ) );
            ASSERT_TRUE( 1500 == search.GetSize() );

            // one that arrives after it was given up still shows that the size works
            search.Reset( now, 1500 );
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size );
            now = search.GetNextTime();
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size );
            search.OnTestResult( now, 1400, false );
            search.OnTestResult( now, 1400, true );
            ASSERT_TRUE( 1400 == search.GetSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A path that stops carrying large packets brings the size back to the base" )
        try
        {
            const UInt64 intervals[] = { Ms, 10 * Ms, 100 * Ms, Second };
            for ( UInt32 n=0; n<4; ++n )
            {
                CMtuSimulation path( 11 + n, 1472, 1500 );
                Settle( path );
                ASSERT_TRUE( IsFound( path.search.GetSize(), 1472 ) );
                path.trafficInterval = intervals[ n ];
                path.Run( path.now + 30 * Second );
                ASSERT_TRUE( 0 == path.dropCount );

                UInt64 changed = path.now;
                path.limit = 1300;
                while ( 0 == path.dropCount && path.now < changed + 2 * Minute )
                    path.Run( path.now + Ms );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MtuSearch: black hole with a packet every " << intervals[ n ] / Ms << " ms, every other one large: size dropped after " <<
                    ( path.lastDropTime - changed ) / Ms << " ms" );
                ASSERT_TRUE( 1 == path.dropCount && 1200 == path.search.GetSize() );
                ASSERT_TRUE( path.lastDropTime - changed <= ( Second + 2 * path.rtt > 25 * intervals[ n ] ? Second + 6 * path.rtt : 25 * intervals[ n ] ) );
                ASSERT_TRUE( path.search.GetNextTime() == path.lastDropTime + 30 * Second );

                path.Run( path.now + 5 * Minute );
                ASSERT_TRUE( IsFound( path.search.GetSize(), 1300 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A black hole is seen when smaller large packets still get through" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            ASSERT_TRUE( TakeAndReport( search, now, 1500, true ) );
            for ( UInt32 i=0; i<30; ++i )
            {
                now += 100 * Ms;
                search.OnPacketResult( now, 1300, true );
                search.OnPacketResult( now, 1500, false );
                search.OnPacketResult( now, SmallPacket, true );
            }
            ASSERT_TRUE( 1200 == search.GetSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A small packet is asked for when large ones are lost and nothing else is known" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            ASSERT_TRUE( !search.WantsSmallPacket() );
            search.OnPacketResult( now, 1400, false );
            ASSERT_TRUE( search.WantsSmallPacket() );
            for ( UInt32 i=0; i<3; ++i )
                search.OnPacketResult( now, SmallPacket, true );
            ASSERT_TRUE( !search.WantsSmallPacket() );
            search.OnPacketResult( now, 1400, true );
            search.OnPacketResult( now, 1400, false );
            ASSERT_TRUE( search.WantsSmallPacket() );

            // large ones only: no drop however many are lost, one small packet after the other ends that
            for ( UInt32 i=0; i<100; ++i )
                search.OnPacketResult( now += Second, 1400, false );
            ASSERT_TRUE( 1400 == search.GetSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What was lost before anything arrived, or is larger than the present size, is no black hole" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            search.Reset( now, 1500 );
            ASSERT_TRUE( TakeAndReport( search, now, 1400, true ) );
            // an outage: many large ones lost, then small ones arrive and one more large loss is reported much later
            for ( UInt32 i=0; i<20; ++i )
                search.OnPacketResult( now, 1400, false );
            for ( UInt32 i=0; i<3; ++i )
                search.OnPacketResult( now, SmallPacket, true );
            search.OnPacketResult( now += 2 * Second, 1400, false );
            ASSERT_TRUE( 1400 == search.GetSize() );

            // left over from a larger size
            search.OnPacketResult( now, 1400, true );
            for ( UInt32 i=0; i<30; ++i )
            {
                search.OnPacketResult( now += 100 * Ms, 1500, false );
                search.OnPacketResult( now, SmallPacket, true );
            }
            ASSERT_TRUE( 1400 == search.GetSize() && !search.WantsSmallPacket() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A path that loses everything for a while causes no drop" )
        try
        {
            const UInt64 intervals[] = { Ms, 20 * Ms, 200 * Ms, Second };
            const UInt64 outages[] = { 200 * Ms, 2 * Second, 30 * Second };
            for ( UInt32 n=0; n<4; ++n )
            {
                for ( UInt32 m=0; m<3; ++m )
                {
                    CMtuSimulation path( 100 + n, 1472, 1472 );
                    Settle( path );
                    path.trafficInterval = intervals[ n ];
                    path.Run( path.now + 30 * Second );
                    path.isDown = true;
                    path.Run( path.now + outages[ m ] );
                    path.isDown = false;
                    path.Run( path.now + 60 * Second );
                    ASSERT_TRUE( 0 == path.dropCount && 1472 == path.search.GetSize() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Random loss and burst loss rarely cause a drop" )
        try
        {
            const UInt32 lossPercent[] = { 5, 20, 30 };
            const UInt64 intervals[] = { Ms, 10 * Ms, 50 * Ms, 100 * Ms, 500 * Ms };
            const UInt64 duration = 60 * Minute;
            const UInt32 seedCount = 4;
            for ( UInt32 n=0; n<3; ++n )
            {
                for ( UInt32 m=0; m<5; ++m )
                {
                    UInt32 drops = 0;
                    for ( UInt32 seed=1; seed<=seedCount; ++seed )
                    {
                        CMtuSimulation path( seed * 101 + m, 1472, 1472 );
                        Settle( path );
                        path.loss = lossPercent[ n ] / 100.0;
                        path.trafficInterval = intervals[ m ];
                        path.Run( path.now + duration );
                        drops += path.dropCount;
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MtuSearch: random loss " << lossPercent[ n ] << " %, a packet every " << intervals[ m ] / Ms << " ms: " <<
                        drops << " needless drops in " << seedCount << " hours" );
                    ASSERT_TRUE( drops <= ( lossPercent[ n ] <= 20 ? 0u : 1u ) );
                }
            }

            // bursts in which everything is lost, of 20 packets on average, one in 500 packets
            for ( UInt32 m=0; m<5; ++m )
            {
                CMtuSimulation path( 900 + m, 1472, 1472 );
                Settle( path );
                path.burstStart = 0.002;
                path.burstEnd = 0.05;
                path.trafficInterval = intervals[ m ];
                path.Run( path.now + duration );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MtuSearch: burst loss, a packet every " << intervals[ m ] / Ms << " ms: " << path.dropCount << " needless drops in an hour" );
                ASSERT_TRUE( 0 == path.dropCount );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A path that gets better is found within ten minutes" )
        try
        {
            CMtuSimulation path( 5, 1280, 9000 );
            Settle( path );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 1280 ) );
            UInt64 ended = path.now;
            path.limit = 8900;
            path.Run( ended + 599 * Second );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 1280 ) );
            path.Run( ended + 11 * Minute );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 8900 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A size that the channel refuses is out at once, and all above it" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt64 now = 0;
            UInt32 size = 0;
            search.Reset( now, 9000 );
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size );
            search.OnTooLarge( now, 0 );
            search.OnTooLarge( now, 20000 );
            search.OnTooLarge( now, 5000 );     // above the test that is on its way: that one stays
            search.OnTestResult( now, 1400, true );
            ASSERT_TRUE( 1400 == search.GetSize() );

            // 9000 is above what was refused: halves below 5000 follow
            ASSERT_TRUE( search.TakeTest( now, size ) && 2800 == size );
            search.OnTooLarge( now, 2800 );     // the test itself
            ASSERT_TRUE( 1400 == search.GetSize() );
            ASSERT_TRUE( search.TakeTest( now, size ) && 2100 == size );
            search.OnTestResult( now, 2800, true );
            search.OnTestResult( now, 2100, true );
            ASSERT_TRUE( 2100 == search.GetSize() );

            // the present size
            search.OnTooLarge( now, 2100 );
            ASSERT_TRUE( 1200 == search.GetSize() );
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size );
            // below the present size, after the search
            search.OnTooLarge( now, 1201 );
            ASSERT_TRUE( 1200 == search.GetSize() && !search.TakeTest( now, size ) );
            search.OnTooLarge( now, 1200 );
            ASSERT_TRUE( 1199 == search.GetSize() && !search.TakeTest( now, size ) );
            search.OnTooLarge( now, 500 );
            ASSERT_TRUE( 499 == search.GetSize() );

            // the next search tries again
            ASSERT_TRUE( TakeAndReport( search, now, 1200, true ) );
            ASSERT_TRUE( 1200 == search.GetSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Another path begins again at the base size" )
        try
        {
            CMtuSimulation path( 6, 8900, 9000 );
            Settle( path );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 8900 ) );
            path.limit = 1400;
            path.search.OnPathChanged( path.now );
            ASSERT_TRUE( 1200 == path.search.GetSize() && path.now == path.search.GetNextTime() );
            Settle( path );
            ASSERT_TRUE( IsFound( path.search.GetSize(), 1400 ) );

            // also while a test is on its way
            DRN::CDRNPathMtuSearch search;
            UInt32 size = 0;
            search.Reset( 0, 1500 );
            ASSERT_TRUE( search.TakeTest( 0, size ) );
            search.OnPathChanged( 1 );
            search.OnTestResult( 2, size, true );
            ASSERT_TRUE( 1200 == search.GetSize() && search.TakeTest( 2, size ) && 1400 == size );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The next time is exact, and times that repeat or jump are safe" )
        try
        {
            DRN::CDRNPathMtuSearch search;
            UInt32 size = 0;
            search.Reset( 1000, 1500 );
            ASSERT_TRUE( 1000 == search.GetNextTime() && !search.TakeTest( 999, size ) );
            ASSERT_TRUE( search.TakeTest( 1000, size ) && !search.TakeTest( 1000, size ) );
            ASSERT_TRUE( 1000 + 5 * Second == search.GetNextTime() );
            ASSERT_TRUE( !search.TakeTest( search.GetNextTime() - 1, size ) );
            // a jump of a day counts one test as lost, not all of them
            UInt64 now = 86400 * Second;
            ASSERT_TRUE( search.TakeTest( now, size ) && 1400 == size && !search.TakeTest( now, size ) );
            search.OnTestResult( now, 1400, false );     // of the first one
            search.OnTestResult( now, 1400, false );
            ASSERT_TRUE( now + 100 * Ms == search.GetNextTime() );
            ASSERT_TRUE( !search.TakeTest( now + 100 * Ms - 1, size ) && search.TakeTest( now + 100 * Ms, size ) );
            // a clock that steps back changes nothing
            ASSERT_TRUE( !search.TakeTest( 5, size ) );
            search.OnTestResult( 5, 1400, true );
            ASSERT_TRUE( 1400 == search.GetSize() && 5 == search.GetNextTime() );

            // at the end of time the next time never turns into never
            const UInt64 late = DRN::DRN_TIME_NEVER - 2;
            search.Reset( late, 1500 );
            ASSERT_TRUE( search.TakeTest( late, size ) && DRN::DRN_TIME_NEVER - 1 == search.GetNextTime() );
            search.OnTestResult( late, size, false );
            ASSERT_TRUE( DRN::DRN_TIME_NEVER - 1 == search.GetNextTime() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
