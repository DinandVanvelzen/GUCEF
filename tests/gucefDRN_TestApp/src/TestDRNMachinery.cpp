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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H
#include "TestDRNControlledMachinery.h"
#define GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H
#include "TestDRNMachineryPeer.h"
#define GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#include "TestDRNMachinery.h"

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

static const UInt32 TickUs = 16000;
static const UInt32 KeyCount = 200;
static const UInt32 ReliableKeyCount = 10;
static const char* const MachineryNames[] = { "balanced", "latency", "throughput", "controlled balanced", "controlled latency", "controlled throughput" };
static const UInt32 MachineryCount = 6;
static const UInt32 FirstControlledMachinery = 3;     /**< from here on those of the test application */

/*-------------------------------------------------------------------------*/

/** The plans of a session with the connections "main" and "files"; the rate of both together is fixed */
static bool
MakePlans( const char* mainMachinery, const char* filesMachinery, UInt64 bytesPerSecond, DRN::TDRNLinkPlanVector& links )
{GUCEF_TRACE;

    DRN::CDRNSessionSettings session;
    DRN::CDRNPlanSettings settings;
    settings.m_machinery = mainMachinery;
    settings.m_values.Set( DRN::DRN_PLANVALUE_CONTROLLER, CORE::CString( "fixed" ) );
    settings.m_values.Set( DRN::DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, bytesPerSecond );
    DRN::CDRNConnectionSettings files( "files" );
    files.m_machinery = filesMachinery;
    settings.m_connections.push_back( files );
    settings.m_transfersConnection = "files";
    CORE::CString refusal;
    if ( !DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal ) || 2 != links.size() )
        return false;
    for ( UInt32 i=0; i<links.size(); ++i )
        links[ i ].m_firstSequence = 0xFFFFFF00 + i;      // over the wrap of the sequences
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
MakeGridPlan( const DRN::TDRNLinkPlanVector& links, bool typed, DRN::CDRNGridPlan& plan )
{GUCEF_TRACE;

    DRN::CDRNDataGridSettings grid;
    grid.m_name = "values";
    grid.m_capacity = KeyCount;
    if ( typed )
        grid.m_valueType = CORE::DATATABLE_TYPE_FLOAT32;
    DRN::CDRNGridPlanSettings gridSettings;
    DRN::CDRNPlanSettings settings;
    CORE::CString refusal;
    return DRN::CDRNPlanBuilder::BuildGrid( grid, gridSettings, settings, links, plan, refusal );
}

/*-------------------------------------------------------------------------*/

static DRN::CIDRNGridStorePtr
MakeStore( const DRN::CDRNGridPlan& plan )
{GUCEF_TRACE;

    DRN::CIDRNMachineryPtr machinery( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( plan.m_machinery ) );
    DRN::CIDRNGridStorePtr store = machinery->CreateGridStore( plan );
    store->SetKeyCount( KeyCount );
    DRN::CDRNGridKeySettings reliableKey;
    reliableKey.m_reliable = true;
    for ( UInt32 i=0; i<ReliableKeyCount; ++i )
        store->SetKeySettings( i, reliableKey );
    return store;
}

/*-------------------------------------------------------------------------*/

/** Two members with two connections each over one bottleneck per direction */
class CMachineryRun
{
    public:

    CMachineryPeer left[ 2 ];           /**< by connection */
    CMachineryPeer right[ 2 ];
    CSimulatedBottleneck forward;       /**< left to right */
    CSimulatedBottleneck backward;
    DRN::CDRNPathBudget nearBudget;     /**< what the connections of the left member share */
    DRN::CIDRNGridStorePtr published;
    DRN::CIDRNGridStorePtr replica;
    UInt64 now;
    UInt64 nextTick;
    UInt32 tick;
    UInt32 passes;
    bool changing;                      /**< the grid changes and messages are sent with every tick */

    CMachineryRun( void )
        : now( 1000000 )
        , nextTick( 1000000 )
        , tick( 0 )
        , passes( 0 )
        , changing( true )
    {GUCEF_TRACE;

    }

    bool Start( const DRN::TDRNLinkPlanVector& nearPlans, const DRN::TDRNLinkPlanVector& farPlans, DRN::TDRNGridFormat format, bool typed )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<2; ++i )
            if ( !left[ i ].Start( now, nearPlans[ i ], forward, i ) || !right[ i ].Start( now, farPlans[ i ], backward, i ) )
                return false;

        DRN::CIDRNCongestionControllerPtr controller( DRN::CDRNGlobal::Instance()->GetCongestionControllerFactory().Create( nearPlans[ 0 ].m_controller ) );
        if ( controller.IsNULL() )
            return false;
        controller->Start( now, nearPlans[ 0 ] );
        nearBudget.Reset( controller );
        for ( UInt32 i=0; i<2; ++i )
            left[ i ].GetSender().SetPathBudget( &nearBudget, nearBudget.AddConnection( nearPlans[ i ].m_priority, nearPlans[ i ].m_maxBytesPerSecond, nearPlans[ i ].m_allowedQueueUs, true ) );

        DRN::CDRNGridPlan plan;
        if ( !MakeGridPlan( nearPlans, typed, plan ) )
            return false;
        published = MakeStore( plan );
        plan.m_machinery = farPlans[ 0 ].m_machinery;
        replica = MakeStore( plan );
        left[ 0 ].Publish( published, format );
        right[ 0 ].Subscribe( replica, format );
        return true;
    }

    void Change( void )
    {GUCEF_TRACE;

        ++tick;
        for ( UInt32 i=0; i<KeyCount; ++i )
        {
            if ( i < ReliableKeyCount && 0 != ( tick + i ) % 16 )
                continue;
            published->SetValue( i, CORE::CVariant( (Float32) ( tick * 1000 + i ) * 0.25f ), 1 );
        }
        left[ 0 ].SendNumbered( now, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_SENDCLASS_INTERACTIVE, 4 + tick % 60 );
        if ( 0 == tick % 4 )
            left[ 1 ].SendNumbered( now, DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_SENDCLASS_BACKGROUND, 1000 );
        right[ 0 ].SendNumbered( now, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_SENDCLASS_INTERACTIVE, 20 );
    }

    void RunUntil( UInt64 end )
    {GUCEF_TRACE;

        while ( now < end )
        {
            UInt64 next = end < nextTick ? end : nextTick;
            for ( UInt32 i=0; i<2; ++i )
            {
                UInt64 time = left[ i ].GetNextTime( now );
                next = time < next ? time : next;
                time = right[ i ].GetNextTime( now );
                next = time < next ? time : next;
            }
            next = forward.GetNextTime() < next ? forward.GetNextTime() : next;
            next = backward.GetNextTime() < next ? backward.GetNextTime() : next;
            now = next > now ? next : now + 1;      // a part that is due and does nothing costs passes, see the check of their number
            ++passes;

            const CSimulatedPacket* packet = GUCEF_NULL;
            while ( GUCEF_NULL != ( packet = forward.Receive( now ) ) )
                right[ packet->flow ].Receive( now, *packet );
            while ( GUCEF_NULL != ( packet = backward.Receive( now ) ) )
                left[ packet->flow ].Receive( now, *packet );
            if ( now >= nextTick )
            {
                nextTick += TickUs;
                if ( changing )
                    Change();
            }
            for ( UInt32 i=0; i<2; ++i )
            {
                left[ i ].Pass( now );
                right[ i ].Pass( now );
            }
        }
    }

    bool IsQuiet( void ) const
    {GUCEF_TRACE;

        return left[ 0 ].IsQuiet() && left[ 1 ].IsQuiet() && right[ 0 ].IsQuiet() && right[ 1 ].IsQuiet();
    }

    /** Until everything arrived, at most this long */
    bool Settle( UInt64 maxTime )
    {GUCEF_TRACE;

        changing = false;
        UInt64 end = now + maxTime;
        while ( now < end && !IsQuiet() )
            RunUntil( now + 10000 );
        return IsQuiet();
    }

    UInt32 CountDifferences( void ) const
    {GUCEF_TRACE;

        UInt32 differences = 0;
        for ( UInt32 i=0; i<KeyCount; ++i )
        {
            CORE::CVariant sent;
            CORE::CVariant received;
            if ( !published->GetValue( i, sent ) || !replica->GetValue( i, received ) || !( sent == received ) )
                ++differences;
        }
        return differences;
    }

    /** What went wrong first at any end, empty = nothing */
    CORE::CString GetError( void ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<2; ++i )
        {
            if ( 0 != left[ i ].GetError()[ 0 ] )
                return left[ i ].GetError();
            if ( 0 != right[ i ].GetError()[ 0 ] )
                return right[ i ].GetError();
        }
        return CORE::CString();
    }

    private:

    CMachineryRun( const CMachineryRun& src );
    CMachineryRun& operator=( const CMachineryRun& src );
};

/*-------------------------------------------------------------------------*/

/** Everything that has to be right after a run that settled */
static bool
CheckRun( CMachineryRun& run )
{GUCEF_TRACE;

    CORE::CString error = run.GetError();
    if ( !error.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Machinery run: " << error );
        return false;
    }
    UInt32 differences = run.CountDifferences();
    UInt32 ordered = run.right[ 0 ].GetReceivedCount( DRN::DRN_LANE_RELIABLE_ORDERED );
    UInt32 unordered = run.right[ 1 ].GetReceivedCount( DRN::DRN_LANE_RELIABLE_UNORDERED );
    UInt32 back = run.left[ 0 ].GetReceivedCount( DRN::DRN_LANE_RELIABLE_ORDERED );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Machinery run: " << run.tick << " ticks, " << run.passes << " passes, " << ordered << " + " << unordered << " + " << back << " messages, " <<
               run.left[ 0 ].GetDeltasSent() << " deltas, " << run.left[ 0 ].GetDeltasLost() << " of them lost, " << differences << " keys differ" );
    return 0 == differences && run.tick == ordered && run.tick / 4 == unordered && run.tick == back;
}

/*-------------------------------------------------------------------------*/

}; /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNMachineryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Machinery" );
    RegisterControlledMachineries();

    GUCEF_TESTFW_TESTCASE( "The factories make every machinery and congestion controller under its own name" )
    try
    {
        for ( UInt32 i=0; i<MachineryCount; ++i )
        {
            DRN::CIDRNMachineryPtr machinery( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( MachineryNames[ i ] ) );
            ASSERT_TRUE( !machinery.IsNULL() && machinery->GetMachineryName() == MachineryNames[ i ] );
        }
        static const char* const controllerNames[] = { "model", "fixed", "transport", "none" };
        for ( UInt32 i=0; i<4; ++i )
        {
            DRN::CIDRNCongestionControllerPtr controller( DRN::CDRNGlobal::Instance()->GetCongestionControllerFactory().Create( controllerNames[ i ] ) );
            ASSERT_TRUE( !controller.IsNULL() && controller->GetControllerName() == controllerNames[ i ] );
        }
        DRN::CIDRNMachineryPtr unknown( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( "unknown" ) );
        ASSERT_TRUE( unknown.IsNULL() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link uses the features that both sides announce, and none with a node before them" )
    try
    {
        ASSERT_TRUE( DRN::DRN_PROTOCOL_VERSION_MINOR >= DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES );
        DRN::CDRNLinkPlan plan;
        DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION, DRN::DRN_FEATURE_ACK_RANGES, plan );
        ASSERT_TRUE( !plan.HasFeature( DRN::DRN_FEATURE_ACK_RANGES ) );
        DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES, DRN::DRN_FEATURE_ACK_RANGES | DRN::DRN_FEATURE_REPEAT, plan );
        ASSERT_TRUE( plan.HasFeature( DRN::DRN_FEATURE_ACK_RANGES ) && !plan.HasFeature( DRN::DRN_FEATURE_REPEAT ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every pair of machineries carries messages, files and a grid over a line that loses packets" )
    try
    {
        for ( UInt32 n=0; n<MachineryCount; ++n )
        {
            for ( UInt32 f=0; f<MachineryCount; ++f )
            {
                // of the pairs that mix those of the module and those of the test application one each is enough
                bool isControlled = n >= FirstControlledMachinery && f >= FirstControlledMachinery;
                if ( !isControlled && ( n >= FirstControlledMachinery || f >= FirstControlledMachinery ) && n % 3 != f % 3 )
                    continue;
                DRN::TDRNLinkPlanVector nearPlans;
                DRN::TDRNLinkPlanVector farPlans;
                ASSERT_TRUE( MakePlans( MachineryNames[ n ], MachineryNames[ f ], 250000, nearPlans ) );
                ASSERT_TRUE( MakePlans( MachineryNames[ f ], MachineryNames[ n ], 250000, farPlans ) );
                bool features = isControlled && 0 == ( n + f ) % 2;    // those of the module have none
                bool typed = 0 == ( n + f ) % 2;
                for ( UInt32 i=0; i<2 && features; ++i )
                {
                    DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES, DRN::DRN_FEATURE_ACK_RANGES, nearPlans[ i ] );
                    DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES, DRN::DRN_FEATURE_ACK_RANGES, farPlans[ i ] );
                }
                CMachineryRun run;
                run.forward.Configure( 500000, 20000, 64000, 0.02 );
                run.forward.SetSeed( 10 * n + f );
                run.backward.Configure( 500000, 20000, 64000, 0.02 );
                run.backward.SetSeed( 100 + 10 * n + f );
                ASSERT_TRUE( run.Start( nearPlans, farPlans, typed ? DRN::DRN_GRIDFORMAT_RUNS : DRN::DRN_GRIDFORMAT_VALUES, typed ) );
                run.RunUntil( run.now + 6000000 );
                ASSERT_TRUE( run.Settle( 5000000 ) );
                ASSERT_TRUE( CheckRun( run ) );
                ASSERT_TRUE( 0 != run.forward.GetStats( 0 ).packetsLost && 0 != run.left[ 0 ].GetDeltasLost() );
                ASSERT_TRUE( run.passes < 60000 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two connections keep to the rate they share, and to less than the changes would need" )
    try
    {
        static const UInt64 rates[] = { 250000, 50000 };
        for ( UInt32 r=0; r<2; ++r )
        {
            DRN::TDRNLinkPlanVector nearPlans;
            DRN::TDRNLinkPlanVector farPlans;
            ASSERT_TRUE( MakePlans( "controlled latency", "controlled throughput", rates[ r ], nearPlans ) );
            ASSERT_TRUE( MakePlans( "controlled latency", "controlled throughput", 250000, farPlans ) );
            CMachineryRun run;
            run.forward.Configure( rates[ r ] * 11 / 10, 20000, 0, 0 );
            run.backward.Configure( 500000, 20000, 0, 0 );
            ASSERT_TRUE( run.Start( nearPlans, farPlans, DRN::DRN_GRIDFORMAT_VALUES, false ) );
            UInt64 start = run.now;
            run.RunUntil( start + 6000000 );       // what left before the rate was known has gone through the queue
            UInt64 before = run.forward.GetStats( 0 ).bytesSent + run.forward.GetStats( 1 ).bytesSent;
            run.forward.TakeMaxQueueDelay();
            run.RunUntil( start + 10000000 );
            UInt64 bytes = run.forward.GetStats( 0 ).bytesSent + run.forward.GetStats( 1 ).bytesSent - before;
            UInt32 queueUs = run.forward.TakeMaxQueueDelay();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Machinery run: " << bytes / 4 << " bytes per second of " << rates[ r ] << ", longest queue " << queueUs << " us, " << run.left[ 0 ].GetDeltasSent() << " deltas" );
            ASSERT_TRUE( bytes / 4 <= rates[ r ] * 105 / 100 );
            if ( 1 == r )
            {
                ASSERT_TRUE( bytes / 4 >= rates[ r ] * 90 / 100 );     // more waits than fits
            }
            ASSERT_TRUE( queueUs < 60000 );
            ASSERT_TRUE( run.Settle( 20000000 ) );
            ASSERT_TRUE( CheckRun( run ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A line that is dead for a while does not lose anything reliable" )
    try
    {
        DRN::TDRNLinkPlanVector plans;
        ASSERT_TRUE( MakePlans( "controlled balanced", "controlled balanced", 250000, plans ) );
        CMachineryRun run;
        run.forward.Configure( 500000, 20000, 0, 0 );
        run.backward.Configure( 500000, 20000, 0, 0 );
        ASSERT_TRUE( run.Start( plans, plans, DRN::DRN_GRIDFORMAT_RUNS, true ) );
        run.RunUntil( run.now + 1000000 );
        run.forward.Configure( 500000, 20000, 0, 1.0 );
        run.backward.Configure( 500000, 20000, 0, 1.0 );
        run.RunUntil( run.now + 1000000 );
        run.forward.Configure( 500000, 20000, 0, 0 );
        run.backward.Configure( 500000, 20000, 0, 0 );
        run.RunUntil( run.now + 1000000 );
        ASSERT_TRUE( run.Settle( 10000000 ) );
        ASSERT_TRUE( CheckRun( run ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nothing allocates once all parts are warm" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        DRN::TDRNLinkPlanVector plans;
        ASSERT_TRUE( MakePlans( "controlled balanced", "controlled balanced", 250000, plans ) );
        CMachineryRun run;
        run.forward.Configure( 500000, 20000, 0, 0.02 );
        run.backward.Configure( 500000, 20000, 0, 0.02 );
        ASSERT_TRUE( run.Start( plans, plans, DRN::DRN_GRIDFORMAT_RUNS, true ) );
        run.RunUntil( run.now + 40000000 );
        StartAllocationCounting();
        run.RunUntil( run.now + 5000000 );
        UInt32 allocations = StopAllocationCounting();
        if ( 0 != allocations )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Machinery run: " << allocations << " allocations, from:\n" << GetCountedAllocationStacks() );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings that exclude each other are refused with both names" )
    try
    {
        DRN::CDRNSessionSettings session;
        DRN::TDRNLinkPlanVector links;
        CORE::CString refusal;
        {
            DRN::CDRNPlanSettings settings;
            ASSERT_TRUE( DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal ) );
            ASSERT_TRUE( 1 == links.size() && links[ 0 ].m_name == "main" && links[ 0 ].m_machinery == "balanced" && 0 == links[ 0 ].m_priority );
        }
        {
            DRN::CDRNPlanSettings settings;
            settings.m_machinery = "unknown";
            ASSERT_TRUE( !DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal ) );
            ASSERT_TRUE( links.empty() && refusal.HasSubstr( "unknown" ) >= 0 );
        }
        {
            DRN::CDRNPlanSettings settings;
            DRN::CDRNConnectionSettings first( "first" );
            first.m_yieldTo.clear();
            first.m_yieldTo.push_back( "second" );
            DRN::CDRNConnectionSettings second( "second" );
            second.m_yieldTo.clear();
            second.m_yieldTo.push_back( "first" );
            settings.m_connections.push_back( first );
            settings.m_connections.push_back( second );
            ASSERT_TRUE( !DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "first" ) >= 0 && refusal.HasSubstr( "second" ) >= 0 );
        }
        {
            DRN::CDRNPlanSettings settings;
            DRN::CDRNConnectionSettings direct( "voice" );
            direct.m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT;
            settings.m_connections.push_back( direct );
            ASSERT_TRUE( DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal ) );
            ASSERT_TRUE( 2 == links.size() && 1 == links[ 1 ].m_priority );
            DRN::CDRNSessionSettings relayed;
            relayed.m_securityPolicy.m_relayOnly = true;
            ASSERT_TRUE( !DRN::CDRNPlanBuilder::BuildLinks( relayed, settings, links, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "relayOnly" ) >= 0 && refusal.HasSubstr( "voice" ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Values go from machinery over preset and session to connection, and through a configuration" )
    try
    {
        DRN::CDRNSessionSettings session;
        DRN::CDRNPlanSettings settings;
        settings.m_preset = "datacenter";
        settings.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 700 );
        DRN::CDRNConnectionSettings files( "files" );
        files.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 900 );
        settings.m_connections.push_back( files );

        CORE::CDataNode node;
        ASSERT_TRUE( settings.SaveConfig( node ) );
        DRN::CDRNPlanSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( node ) );
        DRN::TDRNLinkPlanVector links;
        CORE::CString refusal;
        ASSERT_TRUE( DRN::CDRNPlanBuilder::BuildLinks( session, loaded, links, refusal ) );
        ASSERT_TRUE( 2 == links.size() && links[ 0 ].m_machinery == "throughput" && links[ 0 ].m_controller == "fixed" );
        ASSERT_TRUE( 700 == links[ 0 ].m_ackDelayUs && 900 == links[ 1 ].m_ackDelayUs && 64 == links[ 0 ].m_ackEveryPackets );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_PRESET == links[ 0 ].m_values.GetOrigin( DRN::DRN_PLANVALUE_CONTROLLER ) );
        CORE::CString text = DRN::CDRNPlanBuilder::DescribePlan( links, DRN::TDRNGridPlanVector() );
        ASSERT_TRUE( text.HasSubstr( "files" ) >= 0 && text.HasSubstr( "ackDelayUs" ) >= 0 );

        UInt8 hash[ DRN::DRN_HANDSHAKE_HASH_SIZE ];
        UInt8 otherHash[ DRN::DRN_HANDSHAKE_HASH_SIZE ];
        DRN::CDRNPlanBuilder::GetAgreementHash( links, hash );
        links[ 1 ].m_machinery = "latency";
        DRN::CDRNPlanBuilder::GetAgreementHash( links, otherHash );
        ASSERT_TRUE( 0 == memcmp( hash, otherHash, sizeof( hash ) ) );
        links[ 1 ].m_name = "other";
        DRN::CDRNPlanBuilder::GetAgreementHash( links, otherHash );
        ASSERT_TRUE( 0 != memcmp( hash, otherHash, sizeof( hash ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ranges of acknowledgements come back as they were written, and nothing malformed is taken" )
    try
    {
        DRN::CDRNAckRanges ranges;
        for ( UInt32 i=0; i<100; ++i )
            if ( 0 != i % 5 )
                ranges.Insert( 0xFFFFFFD0 + i + ( 0xFFFFFFD0 + i < 100 ? 1 : 0 ) );
        ranges.SetAckDelay( 1234 );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        ASSERT_TRUE( ranges.Write( writer ) && ranges.GetEncodedSize() == writer.GetOffset() );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
        DRN::CDRNAckRanges read;
        ASSERT_TRUE( read.Read( reader ) && read.GetRangeCount() == ranges.GetRangeCount() && 1234 == read.GetAckDelay() );
        for ( UInt32 i=0; i<ranges.GetRangeCount(); ++i )
            ASSERT_TRUE( read.GetRange( i ).newest == ranges.GetRange( i ).newest && read.GetRange( i ).length == ranges.GetRange( i ).length );
        for ( UInt32 size=0; size<writer.GetOffset(); ++size )
        {
            DRN::CDRNWireReader cut( buffer.GetConstBufferPtr(), size );
            ASSERT_TRUE( !read.Read( cut ) && read.IsEmpty() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A sender refuses the acknowledgement of a packet it never sent, a receiver what is malformed" )
    try
    {
        DRN::TDRNLinkPlanVector plans;
        ASSERT_TRUE( MakePlans( "controlled balanced", "controlled balanced", 250000, plans ) );
        CSimulatedBottleneck path;
        CMachineryPeer peer;
        ASSERT_TRUE( peer.Start( 1000, plans[ 0 ], path, 0 ) );
        DRN::CDRNAckRanges ranges;
        ranges.Insert( plans[ 0 ].m_firstSequence );
        DRN::CDRNPacketHeader header;
        ASSERT_TRUE( !peer.GetSender().OnAcknowledged( 2000, header, &ranges ) );
        header.ackSequence = plans[ 0 ].m_firstSequence;
        ASSERT_TRUE( !peer.GetSender().OnAcknowledged( 2000, header, GUCEF_NULL ) );

        CMachineryPeer other;
        ASSERT_TRUE( other.Start( 1000, plans[ 0 ], path, 1 ) );
        ASSERT_TRUE( peer.SendNumbered( 2000, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_SENDCLASS_INTERACTIVE, 50 ) );
        peer.Pass( 2000 );
        const CSimulatedPacket* packet = path.Receive( 2000 );
        ASSERT_TRUE( GUCEF_NULL != packet );
        for ( UInt32 size=0; GUCEF_NULL != packet && size<packet->GetSize(); ++size )
        {
            CMachineryPeer target;
            ASSERT_TRUE( target.Start( 1000, plans[ 0 ], path, 2 ) );
            DRN::CDRNPacketHeader header;
            UInt32 lostBefore = 0;
            UInt32 refused = 0;
            DRN::CDRNLinkReliability::TPacketResult result = target.GetReceiver().ProcessPacket( 2000, packet->GetData(), size, DRN::DRN_PACKETKIND_AEAD, target, header, lostBefore, refused );
            // cut right behind the header it is a packet without messages
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_MALFORMED == result || ( DRN::CDRNLinkReliability::PACKET_ACCEPTED == result && 0 == target.GetReceivedCount( 0 ) ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Damaged packets, deltas and acknowledgements are refused or taken, and do no harm" )
    try
    {
        DRN::TDRNLinkPlanVector plans;
        ASSERT_TRUE( MakePlans( "controlled balanced", "controlled balanced", 250000, plans ) );
        CSimulatedRandom random;
        random.Seed( 77 );
        for ( UInt32 f=0; f<2; ++f )
        {
            DRN::TDRNGridFormat format = 0 == f ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CDRNGridPlan plan;
            ASSERT_TRUE( MakeGridPlan( plans, 1 == f, plan ) );
            DRN::CIDRNGridStorePtr store = MakeStore( plan );
            for ( UInt32 i=0; i<KeyCount; ++i )
                store->SetValue( i, CORE::CVariant( (Float32) i ), 1 );
            store->RemoveValue( 50, 1 );
            UInt32 subscriber = store->AddSubscriber( format );
            CORE::CDynamicBuffer body;
            DRN::CDRNWireWriter writer( body );
            ASSERT_TRUE( 0 != store->WriteChanges( subscriber, 0, 1, false, 400, writer ) );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan );
            CORE::CDynamicBuffer damaged;
            GUCEF::vector< UInt32 > changed;
            UInt32 refused = 0;
            for ( UInt32 n=0; n<20000; ++n )
            {
                damaged.CopyFrom( writer.GetOffset(), body.GetConstBufferPtr() );
                UInt8* bytes = static_cast< UInt8* >( damaged.GetBufferPtr() );
                for ( UInt32 i=0; i<1 + n % 4; ++i )
                    bytes[ random.GetNext() % ( 0 == n % 2 ? 12 : writer.GetOffset() ) ] = (UInt8) random.GetNext();
                DRN::CDRNWireReader reader( damaged.GetConstBufferPtr(), 0 == n % 3 ? random.GetNext() % writer.GetOffset() : writer.GetOffset() );
                changed.clear();
                if ( !replica->ReadChanges( reader, format, n + 1, false, DRN::DRN_GRIDREVISIONS_NONE, 1, changed ) )
                    ++refused;
                for ( size_t i=0; i<changed.size(); ++i )
                    if ( changed[ i ] >= KeyCount || changed[ i ] < ReliableKeyCount )
                        throw std::exception();
            }
            ASSERT_TRUE( refused > 1000 );
        }

        CSimulatedBottleneck path;
        DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES, DRN::DRN_FEATURE_ACK_RANGES, plans[ 0 ] );
        CMachineryPeer target;
        ASSERT_TRUE( target.Start( 1000, plans[ 0 ], path, 1 ) );
        for ( UInt32 n=0; n<20000; ++n )
        {
            UInt64 now = 2000 + (UInt64) n * 1000;
            CORE::CDynamicBuffer packet;
            DRN::CDRNWireWriter writer( packet );
            DRN::CDRNPacketHeader header;
            header.sequence = plans[ 0 ].m_firstSequence + n;
            DRN::CDRNPacketCodec::WriteHeader( writer, header );
            UInt32 bodyStart = writer.GetOffset();
            UInt8 payload[ 40 ];
            for ( UInt32 i=0; i<sizeof( payload ); ++i )
                payload[ i ] = (UInt8) ( random.GetNext() % 40 );
            static const UInt32 opcodes[] = { DRN::DRN_LINK_ACK_RANGES, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LINK_ECHO, DRN::DRN_LINK_REPEAT };
            DRN::CDRNPacketCodec::WriteMessage( writer, 0 == n % 5 ? DRN::DRN_MSGCLASS_APP : DRN::DRN_MSGCLASS_LINK, opcodes[ n % 4 ], (UInt8) ( n % 4 ), random.GetNext() % 3000, payload, random.GetNext() % sizeof( payload ) );
            if ( 0 == n % 3 )
                static_cast< UInt8* >( packet.GetBufferPtr() )[ bodyStart + random.GetNext() % ( writer.GetOffset() - bodyStart ) ] = (UInt8) random.GetNext();
            UInt32 lostBefore = 0;
            UInt32 refusedMessages = 0;
            target.GetReceiver().ProcessPacket( now, static_cast< const UInt8* >( packet.GetConstBufferPtr() ), writer.GetOffset(), DRN::DRN_PACKETKIND_AEAD, target, header, lostBefore, refusedMessages );
        }
        DRN::CDRNLinkStats stats;
        target.GetReceiver().AddStats( stats );
        ASSERT_TRUE( stats.m_packetsReceived > 1000 && stats.m_packetsReceived < 20000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The simulated bottleneck keeps rate, delay, queue and loss, and repeats itself" )
    try
    {
        CSimulatedBottleneck path;
        path.Configure( 1000000, 10000, 5000, 0 );
        UInt8 data[ 1000 ];
        memset( data, 7, sizeof( data ) );
        for ( UInt32 i=0; i<10; ++i )
            path.Send( 0, i % 2, data, sizeof( data ) );
        ASSERT_TRUE( 5 == path.GetStats( 0 ).packetsDropped + path.GetStats( 1 ).packetsDropped && 5000 == path.GetQueueDelay( 0 ) );
        for ( UInt32 i=0; i<5; ++i )
        {
            ASSERT_TRUE( 11000 + i * 1000 == path.GetNextTime() );
            ASSERT_TRUE( GUCEF_NULL == path.Receive( 10999 + i * 1000 ) );
            ASSERT_TRUE( GUCEF_NULL != path.Receive( 11000 + i * 1000 ) );
        }
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == path.GetNextTime() );

        UInt64 lost[ 2 ];
        for ( UInt32 n=0; n<2; ++n )
        {
            CSimulatedBottleneck lossy;
            lossy.Configure( 0, 0, 0, 0.1 );
            lossy.SetSeed( 5 );
            for ( UInt32 i=0; i<10000; ++i )
                lossy.Send( i, 0, data, 100 );
            lost[ n ] = lossy.GetStats( 0 ).packetsLost;
        }
        ASSERT_TRUE( lost[ 0 ] == lost[ 1 ] && lost[ 0 ] > 850 && lost[ 0 ] < 1150 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two members find the addresses they reach each other at" )
    try
    {
        static const UInt8 key[ 16 ] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
        DRN::CDRNEndpoint nearEnd( "udp", "10.0.0.1:1000" );
        DRN::CDRNEndpoint farEnd( "udp", "10.0.0.2:2000" );
        DRN::CDRNEndpoint farDead( "udp", "10.0.0.3:3000" );
        DRN::CDRNConnectivityChecker ends[ 2 ];
        ends[ 0 ].Reset( key, sizeof( key ), true, 1 );
        ends[ 1 ].Reset( key, sizeof( key ), false, 1 );
        ends[ 0 ].AddLocalCandidate( nearEnd, DRN::DRN_CANDIDATE_LOCAL );
        ends[ 0 ].AddRemoteCandidate( farDead, DRN::DRN_CANDIDATE_LOCAL );
        ends[ 0 ].AddRemoteCandidate( farEnd, DRN::DRN_CANDIDATE_REFLEXIVE );
        ends[ 1 ].AddLocalCandidate( farEnd, DRN::DRN_CANDIDATE_LOCAL );        // learns the other one from its probe
        ends[ 0 ].Start( 0, DRN::CDRNConnectivityChecker::DefaultProbeIntervalUs, DRN::CDRNConnectivityChecker::DefaultDurationUs );
        ends[ 1 ].Start( 0, DRN::CDRNConnectivityChecker::DefaultProbeIntervalUs, DRN::CDRNConnectivityChecker::DefaultDurationUs );
        for ( UInt64 now=0; now<1000000; now+=1000 )
        {
            for ( UInt32 i=0; i<2; ++i )
            {
                DRN::CDRNEndpoint from;
                DRN::CDRNEndpoint to;
                CORE::CDynamicBuffer payload;
                while ( ends[ i ].TakeProbe( now, from, to, payload ) )
                {
                    if ( to == farDead )
                        continue;
                    ASSERT_TRUE( ends[ 1 - i ].OnProbe( now, from, to, payload ) );
                    ASSERT_TRUE( !ends[ i ].OnProbe( now, to, from, payload ) );        // sent back by someone
                    static_cast< UInt8* >( payload.GetBufferPtr() )[ 1 ] ^= 2;
                    ASSERT_TRUE( !ends[ 1 - i ].OnProbe( now, from, to, payload ) );
                }
            }
        }
        DRN::CDRNEndpoint local;
        DRN::CDRNEndpoint remote;
        ASSERT_TRUE( ends[ 0 ].GetBestPair( local, remote ) && local == nearEnd && remote == farEnd );
        ASSERT_TRUE( ends[ 1 ].GetBestPair( local, remote ) && local == farEnd && remote == nearEnd );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link moves to another address only after its challenge was answered from there" )
    try
    {
        static const UInt8 token[ DRN::CDRNLinkMove::TokenSize ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        static const UInt8 challenge[ DRN::CDRNLinkMove::ChallengeSize ] = { 9, 8, 7, 6, 5, 4, 3, 2 };
        DRN::CDRNEndpoint oldAddress( "udp", "10.0.0.1:1000" );
        DRN::CDRNEndpoint newAddress( "udp", "10.0.0.1:1001" );
        DRN::CDRNEndpoint strange( "udp", "10.0.0.9:1001" );
        DRN::CDRNLinkMove accepting;
        DRN::CDRNLinkMove connecting;
        accepting.SetIssuedToken( token );
        ASSERT_TRUE( connecting.SetReceivedToken( 1, token ) );

        UInt8 retry[ DRN::DRN_UDP_COOKIE_SIZE ];
        memset( retry, 5, sizeof( retry ) );
        retry[ 0 ] = DRN::DRN_UDP_HELLO_RETRY;
        retry[ 1 ] = DRN::DRN_UDP_COOKIE_VERSION;
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        ASSERT_TRUE( connecting.OnHelloRetry( 0, retry, sizeof( retry ) ) );
        for ( UInt32 i=0; i<DRN::CDRNLinkMove::MinOverduePackets; ++i )
            connecting.OnPacketSent( i * 50000, i );
        ASSERT_TRUE( !connecting.WritePathMoved( 110000, writer ) && connecting.WritePathMoved( 1000000, writer ) );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
        const UInt8* cookie = GUCEF_NULL;
        const UInt8* readToken = GUCEF_NULL;
        const UInt8* tag = GUCEF_NULL;
        ASSERT_TRUE( DRN::CDRNLinkMove::ReadPathMoved( reader, cookie, readToken, tag ) && 0 == reader.GetRemaining() );
        ASSERT_TRUE( 0 == memcmp( cookie, retry + 2, sizeof( retry ) - 2 ) && accepting.CheckPathMoved( cookie, readToken, tag ) );

        ASSERT_TRUE( !accepting.StartChallenge( 0, oldAddress, oldAddress, readToken, challenge, 100 ) );
        ASSERT_TRUE( accepting.StartChallenge( 0, oldAddress, newAddress, readToken, challenge, 100 ) );
        ASSERT_TRUE( accepting.TakePendingAllowance( newAddress, 300 ) && !accepting.TakePendingAllowance( newAddress, 1 ) );
        DRN::CDRNEndpoint result;
        ASSERT_TRUE( !accepting.OnResponse( 1000, strange, challenge, result ) );
        ASSERT_TRUE( !accepting.OnResponse( 1000, newAddress, token, result ) );
        ASSERT_TRUE( accepting.OnResponse( 1000, newAddress, challenge, result ) && result == newAddress );
        ASSERT_TRUE( accepting.IsIssuedToken( readToken ) && !accepting.IsChallenging( 1000 ) );
        ASSERT_TRUE( accepting.SetIssuedToken( challenge ) );
        accepting.OnTokenAcknowledged( 2 );
        ASSERT_TRUE( !accepting.IsIssuedToken( readToken ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The parts that no link uses keep to their contract" )
    try
    {
        DRN::CDRNUpstreamBudget upstream;
        UInt32 first = upstream.AddLink( 1 );
        UInt32 second = upstream.AddLink( 3 );
        ASSERT_TRUE( DRN::DRN_UNLIMITED == upstream.GetSendRate( first, 0 ) );
        upstream.SetLimit( 1000 );
        upstream.SetActive( first, 0, true );
        ASSERT_TRUE( 1000 == upstream.GetSendRate( first, 0 ) );
        upstream.SetActive( second, 0, true );
        ASSERT_TRUE( 250 == upstream.GetSendRate( first, 0 ) && 750 == upstream.GetSendRate( second, 0 ) );

        DRN::CDRNPathMemory memory;
        memory.SetLimits( 2, 1000 );
        UInt64 rate = 0;
        UInt32 delay = 0;
        memory.Remember( 0, "a", 1000, 10 );
        memory.Remember( 1, "b", 2000, 20 );
        memory.Remember( 2, "c", 4000, 30 );
        ASSERT_TRUE( 2 == memory.GetEntryCount() && !memory.Recall( 3, "a", rate, delay ) );
        ASSERT_TRUE( memory.Recall( 3, "c", rate, delay ) && 2000 == rate && 30 == delay );
        ASSERT_TRUE( !memory.Recall( 1000003, "c", rate, delay ) );

        DRN::CDRNPathMtuSearch search;
        search.Reset( 0, 9000 );
        ASSERT_TRUE( DRN::CDRNPathMtuSearch::BaseSize == search.GetSize() && 0 == search.GetNextTime() );
        search.Reset( 0, 600 );
        ASSERT_TRUE( 600 == search.GetSize() );

        DRN::CDRNMessageRepeater repeater;
        CORE::CDynamicBuffer buffer;
        for ( UInt32 sequence=5; sequence<7; ++sequence )
        {
            for ( UInt32 n=0; n<2; ++n )
            {
                DRN::CDRNWireWriter writer( buffer );
                writer.WriteVarUInt32( sequence );
                writer.WriteUInt8( 1 );
                writer.WriteUInt8( DRN::DRN_LANE_UNRELIABLE );
                writer.WriteUInt8( DRN::DRN_MSGCLASS_APP );
                writer.WriteVarUInt32( DRN::DRN_APP_MESSAGE );
                writer.WriteUInt32( 99 );
                DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
                DRN::CDRNMessageView message;
                bool isNew = false;
                ASSERT_TRUE( repeater.Read( reader, isNew, message ) && 4 == message.payloadSize );
                ASSERT_TRUE( isNew == ( 5 == sequence && 0 == n ) );        // once, and never when its packet arrived
            }
            repeater.OnPacketReceived( 6 );
        }

        DRN::CDRNReceiveGroups groups;
        groups.Reset( 8, 2, 100 );
        UInt8 payload[ 60 ];
        memset( payload, 1, sizeof( payload ) );
        DRN::CDRNMessageView message;
        message.payload = payload;
        message.payloadSize = sizeof( payload );
        message.laneSequence = 1;
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_HELD == groups.Take( 1, message ) && DRN::CDRNReceiveGroups::RESULT_DUPLICATE == groups.Take( 1, message ) );
        message.laneSequence = 2;
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_LIMIT == groups.Take( 1, message ) );
        message.laneSequence = 8;
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_WINDOW_FULL == groups.Take( 1, message ) );
        message.laneSequence = 0;
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_DELIVER == groups.Take( 2, message ) );      // another group does not wait
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_LIMIT == groups.Take( 3, message ) );
        ASSERT_TRUE( DRN::CDRNReceiveGroups::RESULT_DELIVER == groups.Take( 1, message ) );
        DRN::CDRNMessageView held;
        ASSERT_TRUE( groups.TakeNext( 1, held ) && 1 == held.laneSequence && !groups.TakeNext( 1, held ) && 0 == groups.GetHeldBytes() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A member does not get the keys that are not relevant to it, and learns when a key was removed" )
    try
    {
        DRN::TDRNLinkPlanVector links;
        ASSERT_TRUE( MakePlans( "balanced", "balanced", 250000, links ) );
        DRN::CDRNGridPlan plan;
        ASSERT_TRUE( MakeGridPlan( links, true, plan ) );
        plan.m_relevance = true;
        DRN::CIDRNGridStorePtr store = MakeStore( plan );
        DRN::CIDRNGridStorePtr replica = MakeStore( plan );
        UInt32 subscriber = store->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        GUCEF::vector< UInt32 > keys( 1, 20 );
        DRN::TDRNRelevanceVector relevance( 1, 0.0f );
        CORE::CDynamicBuffer body;
        GUCEF::vector< UInt32 > changed;
        for ( UInt32 step=0; step<4; ++step )
        {
            if ( 0 == step )
            {
                store->SetValue( 20, CORE::CVariant( (Float32) 1.5f ), 1 );
                store->SetValue( 21, CORE::CVariant( (Float32) 2.5f ), 1 );
            }
            if ( 1 == step )
                store->SetRelevance( subscriber, keys, relevance );
            if ( 2 == step )
            {
                relevance[ 0 ] = 1.0f;
                store->SetRelevance( subscriber, keys, relevance );
            }
            if ( 3 == step )
                store->RemoveValue( 20, 1 );
            DRN::CDRNWireWriter writer( body );
            ASSERT_TRUE( ( 0 == step ? 2 : 1 ) == store->WriteChanges( subscriber, 0, step + 1, false, 1000, writer ) );
            store->OnDelta( subscriber, step + 1, true );
            DRN::CDRNWireReader reader( body.GetConstBufferPtr(), writer.GetOffset() );
            ASSERT_TRUE( replica->ReadChanges( reader, DRN::DRN_GRIDFORMAT_RUNS, step + 1, false, DRN::DRN_GRIDREVISIONS_NONE, 1, changed ) );
            ASSERT_TRUE( replica->HasValue( 20 ) == ( 0 == step || 2 == step ) && replica->HasValue( 21 ) );
            ASSERT_TRUE( replica->IsNotVisible( 20 ) == ( 1 == step ) && replica->IsRemoved( 20 ) == ( 3 == step ) );
        }
        ASSERT_TRUE( !store->HasChanges( subscriber, false ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A delta that is lost goes again with the newest value, and one that comes late changes nothing" )
    try
    {
        DRN::TDRNLinkPlanVector links;
        ASSERT_TRUE( MakePlans( "balanced", "balanced", 250000, links ) );
        for ( UInt32 f=0; f<2; ++f )
        {
            DRN::TDRNGridFormat format = 0 == f ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CDRNGridPlan plan;
            ASSERT_TRUE( MakeGridPlan( links, 1 == f, plan ) );
            DRN::CIDRNGridStorePtr store = MakeStore( plan );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan );
            UInt32 subscriber = store->AddSubscriber( format );
            CORE::CDynamicBuffer bodies[ 3 ];
            UInt32 sizes[ 3 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                store->SetValue( 30 + i, CORE::CVariant( (Float32) 1.0f ), 1 );     // key 30 is in the first delta only
                store->SetValue( 40, CORE::CVariant( (Float32) ( i + 1 ) ), 1 );
                DRN::CDRNWireWriter writer( bodies[ i ] );
                ASSERT_TRUE( 2 == store->WriteChanges( subscriber, 0, i + 1, false, 1000, writer ) );
                sizes[ i ] = writer.GetOffset();
            }
            store->OnDelta( subscriber, 2, true );
            ASSERT_TRUE( !store->HasChanges( subscriber, false ) );
            store->OnDelta( subscriber, 1, false );
            DRN::CDRNWireWriter writer( bodies[ 2 ] );
            ASSERT_TRUE( 1 == store->WriteChanges( subscriber, 0, 3, false, 1000, writer ) );       // the second delta has the other key
            sizes[ 2 ] = writer.GetOffset();

            GUCEF::vector< UInt32 > changed;
            for ( UInt32 i=3; i>0; --i )
            {
                DRN::CDRNWireReader reader( bodies[ i - 1 ].GetConstBufferPtr(), sizes[ i - 1 ] );
                ASSERT_TRUE( replica->ReadChanges( reader, format, i, false, DRN::DRN_GRIDREVISIONS_NONE, 1, changed ) );
            }
            CORE::CVariant value;
            ASSERT_TRUE( 3 == changed.size() && replica->HasValue( 30 ) && replica->HasValue( 31 ) );
            ASSERT_TRUE( replica->GetValue( 40, value ) && 2.0f == value.AsFloat32() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Connections open when they are wanted and close when they are idle" )
    try
    {
        DRN::TDRNLinkPlanVector links;
        ASSERT_TRUE( MakePlans( "balanced", "throughput", 250000, links ) );
        DRN::CDRNConnectionSet connections;
        connections.Reset( 0, links );
        connections.SetSupported( true );
        UInt32 index = 0;
        ASSERT_TRUE( !connections.TakeOpen( 0, index ) && DRN::DRN_TIME_NEVER == connections.GetNextTime() );
        connections.OnWanted( 1, 1000 );
        ASSERT_TRUE( 0 == connections.GetCarrier( 1 ) );
        ASSERT_TRUE( connections.TakeOpen( 1000, index ) && 1 == index && !connections.TakeOpen( 1000, index ) );
        connections.OnClosed( 1, 2000, true );
        ASSERT_TRUE( !connections.TakeOpen( 2000, index ) && connections.TakeOpen( connections.GetNextTime(), index ) );
        connections.OnOpened( 1, 2000000 );
        ASSERT_TRUE( 1 == connections.GetCarrier( 1 ) );
        UInt64 closeTime = 2000000 + links[ 1 ].m_closeAfterIdleUs;
        ASSERT_TRUE( connections.GetNextTime() == closeTime && !connections.TakeClose( closeTime - 1, index ) && connections.TakeClose( closeTime, index ) );
        ASSERT_TRUE( DRN::CDRNConnectionSet::STATE_CLOSED == connections.GetState( 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
