/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestUpdateCoordinator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

namespace {

const UInt64 Base2026 = 1767225600000ULL;      /**< 2026-01-01 00:00:00 UTC */
const UInt64 MinuteMs = 60000ULL;
const UInt64 HourMs = 60ULL * MinuteMs;

const char* Product = "gucef-lablink";

/*-------------------------------------------------------------------------*/

CORE::CString
Join( const CORE::CString::StringVector& items )
{
    CORE::CString text;
    for ( size_t i=0; i<items.size(); ++i )
        text += ( 0 == i ? "" : "," ) + items[ i ];
    return text;
}

/*-------------------------------------------------------------------------*/

CUpdateTargetSettings
Plain( const CORE::CString& id, const CORE::CString& dependsOn = CORE::CString::Empty )
{
    CUpdateTargetSettings settings;
    settings.id = id;
    settings.product = Product;
    settings.installRoot = "installs/" + id;
    settings.sources.push_back( "repo" );
    if ( !dependsOn.IsNULLOrEmpty() )
        settings.dependsOn = dependsOn.ParseElements( ',', false );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** A coordinator over targets with installs of their own and one release source */
class CCoordinatorRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CReleaseSourceDir source;
    GUCEF::vector< CInstallDir* > installs;
    TUpdateTargetSettingsVector settings;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateCoordinator* coordinator;

    explicit CCoordinatorRig( const CORE::CString& name )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() ), source( name ), installs(), settings(), services(), probes(), coordinator( GUCEF_NULL )
    {
    }

    ~CCoordinatorRig()
    {
        GUCEF_DELETE coordinator;
        for ( size_t i=0; i<installs.size(); ++i )
            GUCEF_DELETE installs[ i ];
    }

    CUpdateTargetSettings& AddTarget( const CORE::CString& id, const CORE::CString& dependsOn = CORE::CString::Empty )
    {
        CInstallDir* install = GUCEF_NEW CInstallDir( "Coordinator" + id );
        installs.push_back( install );
        settings.push_back( MakeTarget( id, Product, *install, source ) );
        if ( !dependsOn.IsNULLOrEmpty() )
            settings.back().dependsOn = dependsOn.ParseElements( ',', false );
        services.SetRunning( settings.back().serviceName, true );
        return settings.back();
    }

    CInstallDir& Install( const CORE::CString& id )
    {
        for ( size_t i=0; i<settings.size(); ++i )
            if ( settings[ i ].id == id )
                return *installs[ i ];
        return *installs[ 0 ];
    }

    bool Make( void )
    {
        GUCEF_DELETE coordinator;
        coordinator = GUCEF_NEW CUpdateCoordinator( pulse, &services, &probes );
        CORE::CString error;
        if ( !coordinator->SetTargets( settings, error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinatorTest: " << error );
            return false;
        }
        return true;
    }

    CUpdateTarget& Target( const CORE::CString& id )
    {
        return *coordinator->FindTarget( id );
    }

    bool WaitIdle( UInt32 timeoutMs = 60000, UInt64 fixedNowUtcMs = 0 )
    {
        CCoordinatorIdle idle( *coordinator );
        return PumpCoordinatorUntil( pulse, *coordinator, idle, timeoutMs, fixedNowUtcMs );
    }

    /** Publishes the release and updates every target to it, forced */
    bool InstallAll( UInt64 sequence )
    {
        if ( !source.Publish( Product, "stable", sequence, MakeReleaseFiles( sequence ) ) )
            return false;
        for ( size_t i=0; i<settings.size(); ++i )
            if ( !coordinator->RequestUpdate( settings[ i ].id, CORE::CString::Empty, true ) )
                return false;
        if ( !WaitIdle() )
            return false;
        for ( size_t i=0; i<settings.size(); ++i )
        {
            const CUpdateTarget::SStatus status = Target( settings[ i ].id ).GetStatus();
            if ( sequence != status.installedSequence || CUpdateTarget::TARGETSTATE_READY != status.state )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinatorTest: \"" << settings[ i ].id << "\" is " << CUpdateTarget::StateToString( status.state ) <<
                    " at " << status.installedSequence << ": " << status.lastError );
                return false;
            }
        }
        return true;
    }

    UInt64 Installed( const CORE::CString& id )
    {
        return Target( id ).GetStatus().installedSequence;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformOrderTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: A set of targets needs unique ids, known dependencies and no cycle; the cycle is named" )
    try
    {
        CORE::CString error;
        TUpdateTargetSettingsVector set;
        set.push_back( Plain( "a", "b" ) );
        set.push_back( Plain( "b", "c" ) );
        set.push_back( Plain( "c" ) );
        ASSERT_TRUE( CUpdateCoordinator::ValidateTargets( set, error ) );

        TUpdateTargetSettingsVector duplicate = set;
        duplicate.push_back( Plain( "b" ) );
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( duplicate, error ) );
        ASSERT_TRUE( error.HasSubstr( "\"b\" is used by more than one target" ) >= 0 );

        TUpdateTargetSettingsVector unknown = set;
        unknown.push_back( Plain( "d", "caf\xC3\xA9" ) );
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( unknown, error ) );

        TUpdateTargetSettingsVector missing = set;
        missing.push_back( Plain( "d", "mcp" ) );
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( missing, error ) );
        ASSERT_TRUE( error.HasSubstr( "\"d\" depends on \"mcp\", which is not a target" ) >= 0 );

        TUpdateTargetSettingsVector cycle;
        cycle.push_back( Plain( "a", "b" ) );
        cycle.push_back( Plain( "b", "c" ) );
        cycle.push_back( Plain( "c", "a" ) );
        cycle.push_back( Plain( "d" ) );
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( cycle, error ) );
        ASSERT_TRUE( error.HasSubstr( "a -> b -> c -> a" ) >= 0 );
        CORE::CString::StringVector stopOrder;
        CORE::CString::StringVector startOrder;
        ASSERT_FALSE( CUpdateCoordinator::ComputeOrders( cycle, stopOrder, startOrder, error ) );

        // a target that is not valid on its own spoils the set
        TUpdateTargetSettingsVector invalid = set;
        invalid[ 2 ].scheduleCron = "not cron";
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( invalid, error ) );
        ASSERT_TRUE( error.HasSubstr( "cron" ) >= 0 );

        // the coordinator refuses what does not validate and keeps nothing of it
        CUpdateCoordinator coordinator( CORE::CPulseGenerator::CreateSharedObj(), GUCEF_NULL, GUCEF_NULL );
        ASSERT_FALSE( coordinator.SetTargets( cycle, error ) );
        ASSERT_TRUE( 0 == coordinator.GetTargetCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: Dependents stop first and dependencies start first, in orders that are the same every time" )
    try
    {
        CORE::CString error;
        TUpdateTargetSettingsVector set;
        set.push_back( Plain( "d" ) );
        set.push_back( Plain( "a", "b" ) );
        set.push_back( Plain( "c" ) );
        set.push_back( Plain( "b", "c" ) );
        CORE::CString::StringVector stopOrder;
        CORE::CString::StringVector startOrder;
        ASSERT_TRUE( CUpdateCoordinator::ComputeOrders( set, stopOrder, startOrder, error ) );
        ASSERT_TRUE( "c,b,a,d" == Join( startOrder ) );
        ASSERT_TRUE( "a,b,c,d" == Join( stopOrder ) );

        // the same set in another order gives the same orders
        TUpdateTargetSettingsVector shuffled;
        shuffled.push_back( set[ 3 ] );
        shuffled.push_back( set[ 2 ] );
        shuffled.push_back( set[ 0 ] );
        shuffled.push_back( set[ 1 ] );
        CORE::CString::StringVector stop2;
        CORE::CString::StringVector start2;
        ASSERT_TRUE( CUpdateCoordinator::ComputeOrders( shuffled, stop2, start2, error ) );
        ASSERT_TRUE( stop2 == stopOrder && start2 == startOrder );

        // a target that two others need
        TUpdateTargetSettingsVector diamond;
        diamond.push_back( Plain( "top", "left,right" ) );
        diamond.push_back( Plain( "left", "base" ) );
        diamond.push_back( Plain( "right", "base" ) );
        diamond.push_back( Plain( "base" ) );
        ASSERT_TRUE( CUpdateCoordinator::ComputeOrders( diamond, stopOrder, startOrder, error ) );
        ASSERT_TRUE( "base,left,right,top" == Join( startOrder ) );
        ASSERT_TRUE( "top,left,right,base" == Join( stopOrder ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: An apply of the end of a chain of three stops and starts the chain in order, also when it rolls back" )
    try
    {
        CCoordinatorRig rig( "Chain" );
        rig.AddTarget( "a", "b" );
        rig.AddTarget( "b", "c" );
        rig.AddTarget( "c" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( "c,b,a" == Join( rig.coordinator->GetStartOrder() ) && "a,b,c" == Join( rig.coordinator->GetStopOrder() ) );
        ASSERT_TRUE( rig.coordinator->AreRelated( "a", "c" ) && rig.coordinator->AreRelated( "c", "a" ) );
        ASSERT_TRUE( 2 == rig.Target( "c" ).GetDependents().size() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );

        // the apply of c stops a, b, c and starts c, b, a
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );
        rig.services.ClearCalls();
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "c", "chain", true ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( "stop:svc-a,stop:svc-b,stop:svc-c,start:svc-c,start:svc-b,start:svc-a" == rig.services.StopsAndStarts() );
        ASSERT_TRUE( 2 == rig.Installed( "c" ) && 1 == rig.Installed( "b" ) && 1 == rig.Installed( "a" ) );

        // the new release of c does not start: rolled back, and the chain is started again in order
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 3, MakeReleaseFiles( 3 ) ) );
        rig.services.FailNextStarts( "svc-c", 1 );
        rig.services.ClearCalls();
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "c", "chain", true ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( "stop:svc-a,stop:svc-b,stop:svc-c,start:svc-c,stop:svc-a,stop:svc-b,stop:svc-c,start:svc-c,start:svc-b,start:svc-a" ==
                     rig.services.StopsAndStarts() );
        ASSERT_TRUE( 2 == rig.Installed( "c" ) && CUpdateTarget::TARGETSTATE_READY == rig.Target( "c" ).GetState() );
        ASSERT_TRUE( rig.Install( "c" ).LoadState().IsSequenceBad( 3 ) );
        ASSERT_TRUE( rig.services.IsRunning( "svc-a" ) && rig.services.IsRunning( "svc-b" ) && rig.services.IsRunning( "svc-c" ) );

        // a dependent that does not stop: nothing is switched and what was stopped runs again
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 4, MakeReleaseFiles( 4 ) ) );
        rig.services.SetStopFails( "svc-b", true );
        rig.services.ClearCalls();
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "c", "chain", true ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( "stop:svc-a,stop:svc-b,start:svc-a" == rig.services.StopsAndStarts() );
        ASSERT_TRUE( 2 == rig.Installed( "c" ) && rig.services.IsRunning( "svc-a" ) );
        ASSERT_TRUE( rig.Target( "c" ).GetStatus().lastError.HasSubstr( "\"b\", which depends on \"c\", does not stop" ) >= 0 );
        rig.services.SetStopFails( "svc-b", false );

        // every job end is in the journal, in order
        CUpdateCoordinator::TJobEndVector ends;
        ASSERT_TRUE( rig.coordinator->GetJobEndsSince( 0, ends ) > 0 );
        for ( size_t i=1; i<ends.size(); ++i )
            ASSERT_TRUE( ends[ i ].serial > ends[ i - 1 ].serial );
        ASSERT_TRUE( 0 == rig.coordinator->GetRelatedApplyOverlapCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformScheduleTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: A schedule fires on the time given and coalesces the occurrences it missed into one run" )
    try
    {
        CCoordinatorRig rig( "Schedule" );
        CUpdateTargetSettings& target = rig.AddTarget( "manual" );
        target.policy = CUpdateTargetSettings::UPDATEPOLICY_MANUAL;
        target.scheduleCron = "0 * * * *";
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );

        const UInt64 start = Base2026 + 10 * MinuteMs;
        rig.coordinator->Update( start );
        CUpdateCoordinator::SScheduleInfo info;
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "manual", info ) && info.hasSchedule );
        ASSERT_TRUE( Base2026 + HourMs == info.nextDueUtcMs && 0 == info.runs );

        // not due yet
        rig.coordinator->Update( start + 30 * MinuteMs );
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "manual", info ) && 0 == info.runs );

        // five hours later: the occurrences of 01:00 to 05:00 give one run, four of them coalesced
        const UInt64 later = Base2026 + 5 * HourMs + 1 * MinuteMs;
        rig.coordinator->Update( later );
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "manual", info ) );
        ASSERT_TRUE( 1 == info.runs && 4 == info.coalesced && Base2026 + 5 * HourMs == info.lastOccurrenceUtcMs );
        ASSERT_TRUE( Base2026 + 6 * HourMs == info.nextDueUtcMs );

        // a MANUAL target only checks
        ASSERT_TRUE( rig.WaitIdle( 60000, later ) );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == rig.Target( "manual" ).GetState() );
        ASSERT_TRUE( 1 == rig.Installed( "manual" ) && 0 == rig.Target( "manual" ).GetStatus().preparedSequence );

        // the same time again does nothing; the next hour does
        rig.coordinator->Update( later );
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "manual", info ) && 1 == info.runs );
        rig.coordinator->Update( Base2026 + 6 * HourMs );
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "manual", info ) && 2 == info.runs && 4 == info.coalesced );
        ASSERT_TRUE( rig.WaitIdle( 60000, Base2026 + 6 * HourMs ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: DOWNLOAD_ONLY prepares by schedule but never applies" )
    try
    {
        CCoordinatorRig rig( "DownloadOnly" );
        CUpdateTargetSettings& target = rig.AddTarget( "download" );
        target.policy = CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY;
        target.scheduleCron = "*/5 * * * *";
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );

        rig.coordinator->Update( Base2026 );
        rig.services.ClearCalls();
        UInt64 now = Base2026 + 5 * MinuteMs;
        ASSERT_TRUE( rig.WaitIdle( 60000, now ) );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_PREPARED == rig.Target( "download" ).GetState() );
        ASSERT_TRUE( 2 == rig.Target( "download" ).GetStatus().preparedSequence );

        // more occurrences: prepared again, never applied
        for ( UInt32 i=0; i<3; ++i )
        {
            now += 5 * MinuteMs;
            rig.coordinator->Update( now );
            ASSERT_TRUE( rig.WaitIdle( 60000, now ) );
        }
        CUpdateCoordinator::SScheduleInfo info;
        ASSERT_TRUE( rig.coordinator->GetScheduleInfo( "download", info ) && info.runs >= 3 );
        ASSERT_TRUE( 1 == rig.Installed( "download" ) && CUpdateTarget::TARGETSTATE_PREPARED == rig.Target( "download" ).GetState() );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: AUTOMATIC waits outside its window, also one over midnight, and applies inside it" )
    try
    {
        CCoordinatorRig rig( "Window" );
        CUpdateTargetSettings& target = rig.AddTarget( "automatic" );
        target.policy = CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC;
        target.scheduleCron = "30 21 * * *";
        target.windowStartUtc = "23:00";
        target.windowEndUtc = "01:00";
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );

        rig.coordinator->Update( Base2026 + 20 * HourMs );
        rig.services.ClearCalls();

        // 21:30: the schedule prepares; the apply waits for the window
        const UInt64 evening = Base2026 + 21 * HourMs + 31 * MinuteMs;
        CTargetStateIs prepared( rig.Target( "automatic" ), CUpdateTarget::TARGETSTATE_PREPARED );
        ASSERT_TRUE( PumpCoordinatorUntil( rig.pulse, *rig.coordinator, prepared, 60000, evening ) );
        PumpCoordinatorFor( rig.pulse, *rig.coordinator, 200, Base2026 + 22 * HourMs + 59 * MinuteMs );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_PREPARED == rig.Target( "automatic" ).GetState() );
        ASSERT_TRUE( rig.coordinator->HasPendingRequest( "automatic" ) );
        ASSERT_TRUE( 1 == rig.Installed( "automatic" ) && rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // 00:20 the next day, inside the window that wraps over midnight
        const UInt64 night = Base2026 + 24 * HourMs + 20 * MinuteMs;
        ASSERT_TRUE( rig.WaitIdle( 60000, night ) );
        ASSERT_TRUE( 2 == rig.Installed( "automatic" ) && CUpdateTarget::TARGETSTATE_READY == rig.Target( "automatic" ).GetState() );
        ASSERT_TRUE( "stop:svc-automatic,start:svc-automatic" == rig.services.StopsAndStarts() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformConcurrencyTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: No more prepares run at once than the cap allows" )
    try
    {
        CCoordinatorRig rig( "Cap" );
        const char* ids[] = { "p0", "p1", "p2", "p3", "p4" };
        for ( UInt32 i=0; i<5; ++i )
            rig.AddTarget( ids[ i ] );
        ASSERT_TRUE( rig.Make() );
        rig.coordinator->SetMaxParallelPrepares( 2 );
        CSlowReadHook hook( 15 );
        for ( UInt32 i=0; i<5; ++i )
            rig.Target( ids[ i ] ).GetUpdater().SetReadHook( &hook );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 1, MakeReleaseFiles( 1, 12, 512 ) ) );

        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( rig.coordinator->RequestPrepare( ids[ i ] ) );
        UInt32 most = 0;
        CCoordinatorIdle idle( *rig.coordinator );
        const UInt64 end = NowUtcMs() + 60000;
        while ( !idle.IsMet() && NowUtcMs() < end )
        {
            rig.pulse->ForceDirectPulse();
            rig.coordinator->Update( NowUtcMs() );
            const UInt32 running = rig.coordinator->GetRunningPrepareCount();
            most = running > most ? running : most;
            MT::PrecisionDelay( 1 );
        }
        ASSERT_TRUE( idle.IsMet() );
        ASSERT_TRUE( 2 == most && 2 == rig.coordinator->GetPeakParallelPrepares() );
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( CUpdateTarget::TARGETSTATE_PREPARED == rig.Target( ids[ i ] ).GetState() );
        for ( UInt32 i=0; i<5; ++i )
            rig.Target( ids[ i ] ).GetUpdater().SetReadHook( GUCEF_NULL );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: Two targets of which one depends on the other never apply at the same time" )
    try
    {
        CCoordinatorRig rig( "Related" );
        rig.AddTarget( "lablink", "mcp" );
        rig.AddTarget( "mcp" );
        rig.AddTarget( "other" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );
        rig.services.SetCallDelayMs( 40 );
        rig.services.ClearCalls();

        ASSERT_TRUE( rig.coordinator->RequestUpdate( "lablink", "x", true ) );
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "mcp", "x", true ) );
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "other", "x", true ) );
        bool bothApplied = false;
        bool unrelatedAtOnce = false;
        CCoordinatorIdle idle( *rig.coordinator );
        const UInt64 end = NowUtcMs() + 60000;
        while ( !idle.IsMet() && NowUtcMs() < end )
        {
            rig.pulse->ForceDirectPulse();
            rig.coordinator->Update( NowUtcMs() );
            const CUpdateTarget::SStatus lablink = rig.Target( "lablink" ).GetStatus();
            const CUpdateTarget::SStatus mcp = rig.Target( "mcp" ).GetStatus();
            const CUpdateTarget::SStatus other = rig.Target( "other" ).GetStatus();
            if ( lablink.busy && mcp.busy && CUpdateTarget::TARGETJOB_APPLY == lablink.job && CUpdateTarget::TARGETJOB_APPLY == mcp.job )
                bothApplied = true;
            if ( other.busy && CUpdateTarget::TARGETJOB_APPLY == other.job &&
                 ( ( lablink.busy && CUpdateTarget::TARGETJOB_APPLY == lablink.job ) || ( mcp.busy && CUpdateTarget::TARGETJOB_APPLY == mcp.job ) ) )
                unrelatedAtOnce = true;
            MT::PrecisionDelay( 1 );
        }
        rig.services.SetCallDelayMs( 0 );
        ASSERT_TRUE( idle.IsMet() );
        ASSERT_FALSE( bothApplied );
        ASSERT_TRUE( 0 == rig.coordinator->GetRelatedApplyOverlapCount() );
        ASSERT_TRUE( 2 == rig.Installed( "lablink" ) && 2 == rig.Installed( "mcp" ) && 2 == rig.Installed( "other" ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateCoordinatorTest: an unrelated target applied beside a related one: " << ( unrelatedAtOnce ? "yes" : "no" ) );

        // the stops and starts of the two did not interleave: each apply is one block, the apply of mcp stops lablink first
        const CORE::CString::StringVector all = rig.services.StopsAndStarts().ParseElements( ',', false );
        CORE::CString::StringVector related;
        for ( size_t i=0; i<all.size(); ++i )
            if ( all[ i ].HasSubstr( "svc-other" ) < 0 )
                related.push_back( all[ i ] );
        const CORE::CString calls = Join( related );
        const CORE::CString lablinkBlock = "stop:svc-lablink,start:svc-lablink";
        const CORE::CString mcpBlock = "stop:svc-lablink,stop:svc-mcp,start:svc-mcp,start:svc-lablink";
        ASSERT_TRUE( calls == lablinkBlock + "," + mcpBlock || calls == mcpBlock + "," + lablinkBlock );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: A shutdown in the middle of a prepare cancels it and leaves no partial files" )
    try
    {
        CCoordinatorRig rig( "Shutdown" );
        rig.AddTarget( "slow" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2, 40, 4096 ) ) );
        CSlowReadHook hook( 40 );
        CUpdateTarget& target = rig.Target( "slow" );
        target.GetUpdater().SetReadHook( &hook );
        ASSERT_TRUE( rig.coordinator->RequestPrepare( "slow", "cut" ) );

        const UInt64 end = NowUtcMs() + 30000;
        while ( hook.GetReads() < 3 && NowUtcMs() < end )
        {
            rig.pulse->ForceDirectPulse();
            rig.coordinator->Update( NowUtcMs() );
            MT::PrecisionDelay( 2 );
        }
        ASSERT_TRUE( hook.GetReads() >= 3 && target.IsBusy() );

        rig.coordinator->Shutdown( 1000 );
        ASSERT_TRUE( rig.coordinator->IsShutDown() && !target.IsBusy() );
        ASSERT_FALSE( rig.Install( "slow" ).HasFileWithSuffix( ".patch", PATCHER::CTransferStage::PartSuffix ) );
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence && CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == target.GetState() );
        CUpdateTarget::SJobEnd jobEnd;
        ASSERT_TRUE( target.GetLastJobEnd( jobEnd ) && jobEnd.cancelled && "cut" == jobEnd.tag );
        ASSERT_FALSE( rig.coordinator->RequestPrepare( "slow" ) );
        target.GetUpdater().SetReadHook( GUCEF_NULL );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: Recover() at the start finishes what an interrupted apply left and starts the chain again" )
    try
    {
        CCoordinatorRig rig( "Recover" );
        rig.AddTarget( "agent", "core" );
        rig.AddTarget( "core" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );

        // the apply of core dies in the middle, as a process that is killed
        // the second change of the engine comes after its journal is stored (see the UpdateTarget tests)
        rig.Target( "core" ).GetUpdater().SetTestApplyCrashAfterSteps( 2 );
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "core", CORE::CString::Empty, true ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_FAILED == rig.Target( "core" ).GetState() );
        ASSERT_FALSE( rig.services.IsRunning( "svc-core" ) || rig.services.IsRunning( "svc-agent" ) );

        // a new coordinator over the same installs, as the next start of the service
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_FAILED == rig.Target( "core" ).GetState() );
        rig.services.ClearCalls();
        CORE::CString::StringVector errors;
        ASSERT_TRUE( rig.coordinator->Recover( &errors ) && errors.empty() );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_READY == rig.Target( "core" ).GetState() && 1 == rig.Installed( "core" ) );
        ASSERT_TRUE( rig.services.IsRunning( "svc-core" ) && rig.services.IsRunning( "svc-agent" ) );
        ASSERT_TRUE( "start:svc-core,start:svc-agent" == rig.services.StopsAndStarts() );
        CORE::CString difference;
        ASSERT_TRUE( rig.Install( "core" ).HasRelease( MakeReleaseFiles( 1 ), difference ) );
        ASSERT_TRUE( rig.coordinator->GetLastJobEndSerial() >= 2 );

        // and it goes on with the update
        ASSERT_TRUE( rig.coordinator->RequestUpdate( "core", CORE::CString::Empty, true ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 2 == rig.Installed( "core" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformScanTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: A verify finds the damage and changes nothing, a repair restores it with the chain stopped and started around it, the job ends say what was found" )
    try
    {
        CCoordinatorRig rig( "Scans" );
        rig.AddTarget( "agent", "core" );
        rig.AddTarget( "core" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        rig.services.ClearCalls();
        UInt64 serial = rig.coordinator->GetLastJobEndSerial();

        // an install that is intact
        ASSERT_TRUE( rig.coordinator->RequestVerify( "core", "v1" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        CUpdateCoordinator::TJobEndVector ends;
        ASSERT_TRUE( 1 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        ASSERT_TRUE( "core" == ends[ 0 ].targetId && CUpdateTarget::TARGETJOB_VERIFY == ends[ 0 ].job && "v1" == ends[ 0 ].tag );
        ASSERT_TRUE( ends[ 0 ].success && PATCHER::CProductUpdaterEvents::OUTCOME_VERIFIED_INTACT == ends[ 0 ].outcome && 0 == ends[ 0 ].damagedFileCount );
        ASSERT_TRUE( 1 == ends[ 0 ].installedSequence && CUpdateTarget::TARGETSTATE_READY == ends[ 0 ].state );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // a file that differs from the release: found, named, and left as it is; nothing is stopped
        serial = rig.coordinator->GetLastJobEndSerial();
        ASSERT_TRUE( rig.Install( "core" ).WriteFile( "current/data/config.txt", "tampered with" ) );
        ASSERT_TRUE( rig.coordinator->RequestVerify( "core", "v2" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 1 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        ASSERT_TRUE( ends[ 0 ].success && PATCHER::CProductUpdaterEvents::OUTCOME_VERIFIED_DAMAGED == ends[ 0 ].outcome );
        ASSERT_TRUE( 1 == ends[ 0 ].damagedFileCount && 1 == ends[ 0 ].damagedFiles.size() && "data/config.txt" == ends[ 0 ].damagedFiles[ 0 ] );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_READY == rig.Target( "core" ).GetState() );
        CORE::CString content;
        ASSERT_TRUE( rig.Install( "core" ).ReadFile( "current/data/config.txt", content ) && "tampered with" == content );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // the repair of the damage: the dependents stop first, the chain starts again in order, the files are the release's
        serial = rig.coordinator->GetLastJobEndSerial();
        ASSERT_TRUE( rig.coordinator->RequestRepair( "core", "r1" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 1 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        ASSERT_TRUE( CUpdateTarget::TARGETJOB_REPAIR == ends[ 0 ].job && "r1" == ends[ 0 ].tag );
        ASSERT_TRUE( ends[ 0 ].success && PATCHER::CProductUpdaterEvents::OUTCOME_REPAIRED == ends[ 0 ].outcome && 1 == ends[ 0 ].damagedFileCount );
        ASSERT_TRUE( "stop:svc-agent,stop:svc-core,start:svc-core,start:svc-agent" == rig.services.StopsAndStarts() );
        CORE::CString difference;
        ASSERT_TRUE( rig.Install( "core" ).HasRelease( MakeReleaseFiles( 1 ), difference ) );
        ASSERT_TRUE( rig.Install( "core" ).ReadFile( "current/data/config.txt", content ) && "configuration of release 1" == content );
        ASSERT_TRUE( 1 == rig.Installed( "core" ) && CUpdateTarget::TARGETSTATE_READY == rig.Target( "core" ).GetState() );
        ASSERT_TRUE( rig.services.IsRunning( "svc-core" ) && rig.services.IsRunning( "svc-agent" ) );

        // an install that is intact needs no repair: nothing is stopped
        rig.services.ClearCalls();
        serial = rig.coordinator->GetLastJobEndSerial();
        ASSERT_TRUE( rig.coordinator->RequestRepair( "core", "r2" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 1 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        ASSERT_TRUE( ends[ 0 ].success && PATCHER::CProductUpdaterEvents::OUTCOME_VERIFIED_INTACT == ends[ 0 ].outcome );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // a target that is not there, and a coordinator that is shut down, take no request
        CORE::CString reason;
        ASSERT_FALSE( rig.coordinator->RequestVerify( "nobody", "x", &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "nobody" ) >= 0 );
        ASSERT_FALSE( rig.coordinator->RequestRepair( "nobody" ) );
        rig.coordinator->Shutdown( 1000 );
        ASSERT_FALSE( rig.coordinator->RequestVerify( "core" ) || rig.coordinator->RequestRepair( "core" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateCoordinator: Scans run under a cap, a repair never runs beside a related target, and the service itself is not repaired while it runs" )
    try
    {
        CCoordinatorRig rig( "ScanCaps" );
        rig.AddTarget( "s0" );
        rig.AddTarget( "s1" );
        rig.AddTarget( "s2" );
        rig.AddTarget( "front", "back" );
        rig.AddTarget( "back" );
        CUpdateTargetSettings& self = rig.AddTarget( "self" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallAll( 1 ) );
        ASSERT_TRUE( 2 == rig.coordinator->GetMaxParallelScans() );
        rig.coordinator->SetMaxParallelScans( 1 );
        ASSERT_TRUE( 1 == rig.coordinator->GetMaxParallelScans() );
        rig.coordinator->SetMaxParallelScans( 0 );
        ASSERT_TRUE( 1 == rig.coordinator->GetMaxParallelScans() );

        // five verifies at once under a cap of one: never two of them run together, all of them end
        const char* ids[] = { "s0", "s1", "s2", "front", "back" };
        UInt64 serial = rig.coordinator->GetLastJobEndSerial();
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( rig.coordinator->RequestVerify( ids[ i ], "cap" ) );
        UInt32 most = 0;
        CCoordinatorIdle idle( *rig.coordinator );
        UInt64 end = NowUtcMs() + 60000;
        while ( !idle.IsMet() && NowUtcMs() < end )
        {
            rig.pulse->ForceDirectPulse();
            rig.coordinator->Update( NowUtcMs() );
            UInt32 running = 0;
            for ( UInt32 i=0; i<5; ++i )
            {
                const CUpdateTarget::SStatus status = rig.Target( ids[ i ] ).GetStatus();
                if ( status.busy && CUpdateTarget::TARGETJOB_VERIFY == status.job )
                    ++running;
            }
            most = running > most ? running : most;
            MT::PrecisionDelay( 1 );
        }
        ASSERT_TRUE( idle.IsMet() && most <= 1 );
        CUpdateCoordinator::TJobEndVector ends;
        ASSERT_TRUE( 5 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        for ( size_t i=0; i<ends.size(); ++i )
            ASSERT_TRUE( ends[ i ].success && CUpdateTarget::TARGETJOB_VERIFY == ends[ i ].job );

        // two repairs of related targets: one block of stops and starts after the other, never mixed
        rig.coordinator->SetMaxParallelScans( 4 );
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( rig.Install( ids[ i ] ).WriteFile( "current/data/config.txt", "damaged " + CORE::CString( ids[ i ] ) ) );
        rig.services.SetCallDelayMs( 40 );
        rig.services.ClearCalls();
        ASSERT_TRUE( rig.coordinator->RequestRepair( "front", "pair" ) );
        ASSERT_TRUE( rig.coordinator->RequestRepair( "back", "pair" ) );
        bool bothRepairing = false;
        end = NowUtcMs() + 60000;
        while ( !idle.IsMet() && NowUtcMs() < end )
        {
            rig.pulse->ForceDirectPulse();
            rig.coordinator->Update( NowUtcMs() );
            if ( rig.Target( "front" ).IsBusy() && rig.Target( "back" ).IsBusy() )
                bothRepairing = true;
            MT::PrecisionDelay( 1 );
        }
        rig.services.SetCallDelayMs( 0 );
        ASSERT_TRUE( idle.IsMet() && !bothRepairing );
        const CORE::CString calls = rig.services.StopsAndStarts();
        const CORE::CString frontBlock = "stop:svc-front,start:svc-front";
        const CORE::CString backBlock = "stop:svc-front,stop:svc-back,start:svc-back,start:svc-front";
        ASSERT_TRUE( calls == frontBlock + "," + backBlock || calls == backBlock + "," + frontBlock );
        CORE::CString content;
        ASSERT_TRUE( rig.Install( "front" ).ReadFile( "current/data/config.txt", content ) && "configuration of release 1" == content );
        ASSERT_TRUE( rig.Install( "back" ).ReadFile( "current/data/config.txt", content ) && "configuration of release 1" == content );
        ASSERT_TRUE( 0 == rig.coordinator->GetRelatedApplyOverlapCount() );

        // the update service itself is repaired by a verb beside it, not by a request of the service that runs
        self.selfUpdate = true;
        ASSERT_TRUE( rig.Make() );
        serial = rig.coordinator->GetLastJobEndSerial();
        ASSERT_TRUE( rig.coordinator->RequestRepair( "self", "me" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 1 == rig.coordinator->GetJobEndsSince( serial, ends ) );
        ASSERT_TRUE( !ends[ 0 ].success && CUpdateTarget::TARGETJOB_REPAIR == ends[ 0 ].job && ends[ 0 ].error.HasSubstr( "update service itself" ) >= 0 );
        ASSERT_TRUE( rig.coordinator->RequestVerify( "self", "me" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_TRUE( 2 == rig.coordinator->GetJobEndsSince( serial, ends ) && ends[ 1 ].success );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformUpdateCoordinatorTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Update Coordinator TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "UpdateCoordinator" );

    if ( !PrepareCodecs() )
        return;
    PerformOrderTests();
    PerformScheduleTests();
    PerformConcurrencyTests();
    PerformScanTests();
}

/*-------------------------------------------------------------------------*/
