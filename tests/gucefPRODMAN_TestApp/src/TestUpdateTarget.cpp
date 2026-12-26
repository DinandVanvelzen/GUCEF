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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGET_H
#include "gucefPRODMAN_CUpdateTarget.h"
#define GUCEF_PRODMAN_CUPDATETARGET_H
#endif /* GUCEF_PRODMAN_CUPDATETARGET_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestUpdateTarget.h"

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

typedef PATCHER::CProductUpdaterEvents TE;

namespace {

/** 2026-01-01 00:00:00 UTC in milliseconds */
const UInt64 Base2026 = 1767225600000ULL;
const UInt64 MinuteMs = 60000ULL;
const UInt64 HourMs = 60ULL * MinuteMs;

const char* Product = "gucef-mcp";

/*-------------------------------------------------------------------------*/

CUpdateTargetSettings
ValidSettings( void )
{
    CUpdateTargetSettings settings;
    settings.id = "mcp";
    settings.product = Product;
    settings.channel = "stable";
    settings.installRoot = "installs/mcp";
    settings.sources.push_back( "repo/hub" );
    settings.kind = CUpdateTargetSettings::TARGETKIND_SERVICE;
    settings.serviceName = "gucef-mcp.service";
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
IsInvalid( const CUpdateTargetSettings& settings, const char* expectedPart )
{
    CORE::CString reason;
    if ( settings.IsValid( reason ) )
        return false;
    if ( reason.HasSubstr( expectedPart ) < 0 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTargetTest: the reason \"" << reason << "\" does not say \"" << expectedPart << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A standalone target with its install, its source and its fakes */
class CTargetRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CInstallDir install;
    CReleaseSourceDir source;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateTargetSettings settings;
    CUpdateTarget* target;

    explicit CTargetRig( const CORE::CString& name, CUpdateTargetSettings::TTargetKind kind = CUpdateTargetSettings::TARGETKIND_SERVICE )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() )
        , install( name )
        , source( name )
        , services()
        , probes()
        , settings( MakeTarget( "caf\xC3\xA9", Product, install, source, kind ) )
        , target( GUCEF_NULL )
    {
        settings.id = name;
        settings.serviceName = "svc-" + name;
    }

    ~CTargetRig()
    {
        GUCEF_DELETE target;
    }

    CUpdateTarget& Make( void )
    {
        GUCEF_DELETE target;
        target = GUCEF_NEW CUpdateTarget( settings, &services, &probes, pulse );
        return *target;
    }

    bool WaitState( CUpdateTarget::TState state, UInt32 timeoutMs = 60000 )
    {
        CTargetStateIs condition( *target, state );
        if ( PumpTargetUntil( pulse, *target, condition, timeoutMs ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTargetTest: the target is " << CUpdateTarget::StateToString( target->GetState() ) <<
            ( target->IsBusy() ? " and busy" : "" ) << " instead of " << CUpdateTarget::StateToString( state ) << ": " << target->GetStatus().lastError );
        return false;
    }

    /** Publishes the release and installs it with an update */
    bool Install( UInt64 sequence )
    {
        if ( !source.Publish( Product, "stable", sequence, MakeReleaseFiles( sequence ) ) )
            return false;
        if ( GUCEF_NULL == target )
            Make();
        services.SetRunning( settings.serviceName, true );
        if ( !target->UpdateAsync() )
            return false;
        return WaitState( CUpdateTarget::TARGETSTATE_READY ) && sequence == target->GetStatus().installedSequence;
    }

    bool HasRelease( UInt64 sequence )
    {
        CORE::CString difference;
        if ( install.HasRelease( MakeReleaseFiles( sequence ), difference ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTargetTest: " << difference );
        return false;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformSettingsTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateTarget: The settings go through a JSON document and the configuration form unchanged" )
    try
    {
        CUpdateTargetSettings settings = ValidSettings();
        settings.id = "lablink";
        settings.installRoot = "installs/caf\xC3\xA9/lablink";
        settings.sources.push_back( "repo/cdn \xE2\x82\xAC" );
        settings.dependsOn.push_back( "mcp" );
        settings.gracefulStopTimeoutMs = 1234;
        settings.forceAfterTimeout = false;
        settings.startTimeoutMs = 4321;
        settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        settings.healthSettleMs = 500;
        settings.healthTimeoutMs = 9000;
        settings.healthParams[ "url" ] = "http://127.0.0.1:47813/health";
        settings.scheduleCron = "15 3 * * *";
        settings.windowStartUtc = "23:00";
        settings.windowEndUtc = "01:30";
        settings.policy = CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY;
        settings.forcePush = FLEETFORCEPUSH_ACCEPT;
        settings.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
        settings.bandwidthLimitBytesPerSecond = 1000000;
        settings.maxParallelFiles = 7;
        settings.engine.jobThreadPoolName = "service.job";
        CORE::CString reason;
        ASSERT_TRUE( settings.IsValid( reason ) );

        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::ToBytes( settings, JsonCodec, bytes ) );
        CUpdateTargetSettings read;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::FromBytes( bytes, JsonCodec, read ) );
        ASSERT_TRUE( read.id == settings.id && read.installRoot == settings.installRoot && read.sources == settings.sources );
        ASSERT_TRUE( read.dependsOn == settings.dependsOn && read.kind == settings.kind && read.serviceName == settings.serviceName );
        ASSERT_TRUE( read.gracefulStopTimeoutMs == 1234 && !read.forceAfterTimeout && read.startTimeoutMs == 4321 );
        ASSERT_TRUE( read.healthType == settings.healthType && read.healthSettleMs == 500 && read.healthTimeoutMs == 9000 );
        ASSERT_TRUE( read.healthParams == settings.healthParams && read.scheduleCron == settings.scheduleCron );
        ASSERT_TRUE( read.windowStartUtc == "23:00" && read.windowEndUtc == "01:30" && read.policy == settings.policy );
        ASSERT_TRUE( read.forcePush == FLEETFORCEPUSH_ACCEPT && read.applyMode == PATCHER::CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( read.bandwidthLimitBytesPerSecond == 1000000 && read.maxParallelFiles == 7 && read.engine.jobThreadPoolName == "service.job" );

        // the configuration form, and what it gives the engine
        CORE::CDataNode config;
        ASSERT_TRUE( settings.SaveConfig( config ) );
        CUpdateTargetSettings configured;
        ASSERT_TRUE( configured.LoadConfig( config ) );
        ASSERT_TRUE( configured.id == settings.id && configured.sources == settings.sources && configured.policy == settings.policy );
        const PATCHER::CProductUpdaterSettings engine = configured.GetUpdaterSettings();
        ASSERT_TRUE( engine.installRoot == settings.installRoot && engine.sources == settings.sources && engine.product == Product );
        ASSERT_TRUE( engine.maxParallelFiles == 7 && engine.bandwidthLimitBytesPerSecond == 1000000 && engine.healthTimeoutMs == 9000 );
        ASSERT_TRUE( engine.applyMode == PATCHER::CApplyJournal::MODE_IN_PLACE && engine.jobThreadPoolName == "service.job" );

        // the defaults: refuse force push, side by side, automatic
        CUpdateTargetSettings defaults;
        ASSERT_TRUE( FLEETFORCEPUSH_REFUSE == defaults.forcePush && PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE == defaults.applyMode );
        ASSERT_TRUE( CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC == defaults.policy && defaults.forceAfterTimeout );

        // an unknown name is refused
        CORE::CDataNode bad;
        ASSERT_TRUE( settings.SaveConfig( bad ) );
        bad.SetAttribute( "policy", "sometimes" );
        ASSERT_FALSE( configured.LoadConfig( bad ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: Settings that cannot work are refused with a reason" )
    try
    {
        CORE::CString reason;
        ASSERT_TRUE( ValidSettings().IsValid( reason ) && reason.IsNULLOrEmpty() );

        CUpdateTargetSettings s = ValidSettings();
        s.id = "";
        ASSERT_TRUE( IsInvalid( s, "id" ) );
        s.id = "caf\xC3\xA9";
        ASSERT_TRUE( IsInvalid( s, "visible ASCII" ) );
        s = ValidSettings();
        s.product = "";
        ASSERT_TRUE( IsInvalid( s, "no product" ) );
        s = ValidSettings();
        s.sources.clear();
        ASSERT_TRUE( IsInvalid( s, "no source" ) );
        s = ValidSettings();
        s.serviceName = "-rf";
        ASSERT_TRUE( IsInvalid( s, "invalid service name" ) );
        s = ValidSettings();
        s.kind = CUpdateTargetSettings::TARGETKIND_PROCESS;
        ASSERT_TRUE( IsInvalid( s, "process image directory" ) );
        s = ValidSettings();
        s.dependsOn.push_back( "mcp" );
        ASSERT_TRUE( IsInvalid( s, "depends on itself" ) );
        s = ValidSettings();
        s.gracefulStopTimeoutMs = 0;
        ASSERT_TRUE( IsInvalid( s, "timeout" ) );
        s = ValidSettings();
        s.startTimeoutMs = 25 * 60 * 60 * 1000;
        ASSERT_TRUE( IsInvalid( s, "timeout" ) );
        s = ValidSettings();
        s.healthSettleMs = 20000;
        s.healthTimeoutMs = 10000;
        ASSERT_TRUE( IsInvalid( s, "settle" ) );
        s = ValidSettings();
        s.healthType = CUpdateTargetSettings::HEALTHTYPE_FILE;
        ASSERT_TRUE( IsInvalid( s, "relativePath" ) );
        s.healthParams[ "relativePath" ] = "health.ok";
        ASSERT_TRUE( s.IsValid( reason ) );
        s = ValidSettings();
        s.scheduleCron = "61 * * * *";
        ASSERT_TRUE( IsInvalid( s, "cron" ) );
        s.scheduleCron = "*/15 2-4 * * 1-5";
        ASSERT_TRUE( s.IsValid( reason ) );
        s = ValidSettings();
        s.windowStartUtc = "02:00";
        ASSERT_TRUE( IsInvalid( s, "one end" ) );
        s.windowEndUtc = "24:00";
        ASSERT_TRUE( IsInvalid( s, "HH:MM" ) );
        s.windowEndUtc = "02:00";
        ASSERT_TRUE( IsInvalid( s, "no length" ) );
        s.windowEndUtc = "4:30";
        ASSERT_TRUE( s.IsValid( reason ) );

        UInt32 minute = 0;
        ASSERT_TRUE( CUpdateTargetSettings::ParseTimeOfDay( "23:59", minute ) && 23 * 60 + 59 == minute );
        ASSERT_TRUE( CUpdateTargetSettings::ParseTimeOfDay( "0:00", minute ) && 0 == minute );
        ASSERT_FALSE( CUpdateTargetSettings::ParseTimeOfDay( "12:60", minute ) );
        ASSERT_FALSE( CUpdateTargetSettings::ParseTimeOfDay( "1200", minute ) );
        ASSERT_FALSE( CUpdateTargetSettings::ParseTimeOfDay( "\xC3\xA9:00", minute ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: The maintenance window is UTC and wraps over midnight; only AUTOMATIC applies by itself" )
    try
    {
        CUpdateTargetSettings s = ValidSettings();
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 13 * HourMs ) );       // no window: always

        s.windowStartUtc = "02:00";
        s.windowEndUtc = "04:00";
        ASSERT_FALSE( s.IsInMaintenanceWindow( Base2026 + 1 * HourMs + 59 * MinuteMs ) );
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 2 * HourMs ) );
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 3 * HourMs + 59 * MinuteMs ) );
        ASSERT_FALSE( s.IsInMaintenanceWindow( Base2026 + 4 * HourMs ) );

        s.windowStartUtc = "23:30";
        s.windowEndUtc = "01:15";
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 23 * HourMs + 45 * MinuteMs ) );
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 24 * HourMs + 10 * MinuteMs ) );     // the next day, after midnight
        ASSERT_TRUE( s.IsInMaintenanceWindow( Base2026 + 1 * HourMs + 14 * MinuteMs ) );
        ASSERT_FALSE( s.IsInMaintenanceWindow( Base2026 + 1 * HourMs + 15 * MinuteMs ) );
        ASSERT_FALSE( s.IsInMaintenanceWindow( Base2026 + 12 * HourMs ) );
        ASSERT_FALSE( s.IsInMaintenanceWindow( Base2026 + 23 * HourMs + 29 * MinuteMs ) );

        // the policy decides first
        CInstallDir install( "Window" );
        CReleaseSourceDir source( "Window" );
        CFakeServiceControl services;
        CUpdateTargetSettings automatic = MakeTarget( "window", Product, install, source );
        automatic.windowStartUtc = "23:30";
        automatic.windowEndUtc = "01:15";
        CUpdateTarget target( automatic, &services, GUCEF_NULL, CORE::CPulseGenerator::CreateSharedObj() );
        ASSERT_TRUE( target.IsApplyAllowedNow( Base2026 + 24 * HourMs + 30 * MinuteMs ) );
        ASSERT_FALSE( target.IsApplyAllowedNow( Base2026 + 6 * HourMs ) );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_NOT_INSTALLED == target.GetState() );

        CUpdateTargetSettings downloadOnly = automatic;
        downloadOnly.policy = CUpdateTargetSettings::UPDATEPOLICY_DOWNLOAD_ONLY;
        CUpdateTarget other( downloadOnly, &services, GUCEF_NULL, CORE::CPulseGenerator::CreateSharedObj() );
        ASSERT_FALSE( other.IsApplyAllowedNow( Base2026 + 24 * HourMs + 30 * MinuteMs ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformControlTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateTarget: A service stops and starts through the service control; a stop that fails ends the main process by force" )
    try
    {
        CInstallDir install( "Control" );
        CReleaseSourceDir source( "Control" );
        CFakeServiceControl services;
        CUpdateTargetSettings settings = MakeTarget( "control", Product, install, source );
        settings.gracefulStopTimeoutMs = 100;

        CServiceTargetControl control( settings, &services );
        CORE::CString reason;
        services.SetRunning( settings.serviceName, true );
        ASSERT_TRUE( control.StopTarget( reason ) );
        ASSERT_FALSE( services.IsRunning( settings.serviceName ) );
        ASSERT_TRUE( control.StartTarget( reason ) );
        ASSERT_TRUE( services.IsRunning( settings.serviceName ) );
        ASSERT_TRUE( "stop:svc-control,start:svc-control" == services.Calls() );
        ASSERT_TRUE( 0 == control.GetForcedStopCount() );

        // the main process of the service is a real process that the service manager cannot stop
        CORE::CString exe;
        CORE::CProcess::TStringVector args;
        GetSleeperCommand( exe, args );
        CORE::CProcess process;
        ASSERT_TRUE( process.Launch( exe, args ) );
        ASSERT_TRUE( process.IsRunning() );
        services.SetMainProcessId( settings.serviceName, process.GetProcessId() );
        services.SetStopFails( settings.serviceName, true );
        services.ClearCalls();

        ASSERT_TRUE( control.StopTarget( reason ) );
        ASSERT_FALSE( process.IsRunning() );
        ASSERT_TRUE( 1 == control.GetForcedStopCount() );
        ASSERT_TRUE( "stop:svc-control,pid:svc-control,stop:svc-control" == services.Calls() );
        ASSERT_TRUE( control.GetLastOutcome().HasSubstr( "by force" ) >= 0 );

        // without the forced stop the failure is reported, and the process is left alone
        CORE::CProcess second;
        ASSERT_TRUE( second.Launch( exe, args ) );
        services.SetMainProcessId( settings.serviceName, second.GetProcessId() );
        CUpdateTargetSettings polite = settings;
        polite.forceAfterTimeout = false;
        CServiceTargetControl politeControl( polite, &services );
        ASSERT_FALSE( politeControl.StopTarget( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "do not allow a forced stop" ) >= 0 && reason.HasSubstr( "svc-control" ) >= 0 );
        ASSERT_TRUE( second.IsRunning() );
        ASSERT_TRUE( second.Terminate( false ) );

        // a service that does not start says so
        services.SetStopFails( settings.serviceName, false );
        services.FailNextStarts( settings.serviceName, 1 );
        ASSERT_FALSE( control.StartTarget( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "did not start" ) >= 0 );

        // nothing to do for the kinds without a process of the updater's
        CUpdateTargetSettings stdio = settings;
        stdio.kind = CUpdateTargetSettings::TARGETKIND_STDIO_CLIENT;
        CServiceTargetControl stdioControl( stdio, &services );
        services.ClearCalls();
        ASSERT_TRUE( stdioControl.StopTarget( reason ) && stdioControl.StartTarget( reason ) );
        ASSERT_TRUE( services.Calls().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: A process target ends the processes below its directory and starts nothing" )
    try
    {
        // a copy of the sleeper below a directory of its own, with a multi byte name, as a versioned install has
        CORE::CString exe;
        CORE::CProcess::TStringVector args;
        GetSleeperCommand( exe, args );
        CORE::CProcess probe;
        ASSERT_TRUE( probe.Launch( exe, args ) );
        CORE::CString original;
        ASSERT_TRUE( TESTFW::GetChildImagePath( probe.GetProcessId(), original ) );
        ASSERT_TRUE( probe.Terminate( false ) );

        TESTFW::CScopedTestDir scratch( "gucefPRODMAN_TestApp_ProcessTarget" );
        const CORE::CString directory = CORE::CombinePath( CORE::CombinePath( scratch.GetPath(), "versions" ), "caf\xC3\xA9" );
        ASSERT_TRUE( CORE::CreateDirs( directory ) );
        const CORE::CString copyPath = CORE::CombinePath( directory, CORE::ExtractFilename( original ) );
        ASSERT_TRUE( CORE::CopyFile( original, copyPath, true ) );
        CORE::CResourceMetaData asProgram;
        asProgram.hasIsExecutable = true;
        asProgram.isExecutable = true;
        ASSERT_TRUE( CORE::SetFileMetaData( copyPath, asProgram ) );
        ASSERT_TRUE( TESTFW::PrepareProgramCopy( copyPath ) );

        CORE::CProcess first;
        CORE::CProcess second;
        ASSERT_TRUE( first.Launch( copyPath, args ) && second.Launch( copyPath, args ) );
        CORE::CProcess outside;
        ASSERT_TRUE( outside.Launch( exe, args ) );
        // the target is found by image path: every process has to run its own program first
        CORE::CString image;
        ASSERT_TRUE( TESTFW::GetChildImagePath( first.GetProcessId(), image ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( second.GetProcessId(), image ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( outside.GetProcessId(), image ) );

        CInstallDir install( "Process" );
        CReleaseSourceDir source( "Process" );
        CUpdateTargetSettings settings = MakeTarget( "process", Product, install, source, CUpdateTargetSettings::TARGETKIND_PROCESS );
        settings.processImageDirectory = scratch.GetPath();
        settings.gracefulStopTimeoutMs = 2000;
        CServiceTargetControl control( settings, GUCEF_NULL );
        CORE::CString reason;
        ASSERT_TRUE( control.StopTarget( reason ) );
        // a process that is on its way out has no image path any more: it counts as stopped a moment before it can be reaped
        Int32 exitCode = 0;
        ASSERT_TRUE( first.WaitForExit( 2000, exitCode ) );
        ASSERT_TRUE( second.WaitForExit( 2000, exitCode ) );
        ASSERT_TRUE( outside.IsRunning() );     // not below the directory: not the target's
        ASSERT_TRUE( 0 == control.GetForcedStopCount() );

        // the process is started by its owner, not by the updater
        ASSERT_TRUE( control.StartTarget( reason ) );
        CORE::TProcessIdVector found;
        ASSERT_TRUE( CORE::FindProcessesByImagePath( scratch.GetPath(), CORE::PROCESSIMAGEMATCH_UNDER_DIRECTORY, found ) && found.empty() );
        ASSERT_TRUE( outside.Terminate( false ) );

        // no process at all: nothing to stop
        ASSERT_TRUE( control.StopTarget( reason ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

/*-------------------------------------------------------------------------*/

static void
PerformJobTests( void )
{
    GUCEF_TESTFW_TESTCASE( "UpdateTarget: Install, check, prepare while the service runs, then apply around a stop and a start" )
    try
    {
        CTargetRig rig( "Lifecycle" );
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_NOT_INSTALLED == target.GetState() );

        // nothing published yet: no source holds a release
        ASSERT_TRUE( target.CheckAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_UNAVAILABLE ) );

        ASSERT_TRUE( rig.Install( 1 ) );
        ASSERT_TRUE( rig.HasRelease( 1 ) );
        ASSERT_TRUE( "1.0.1" == target.GetStatus().installedVersion );
        ASSERT_TRUE( FLEETFORCEPUSH_ACCEPT != target.GetFleetTarget().forcePush && 1 == target.GetFleetTarget().installedSequence );

        CORE::CString digest;
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ), &digest ) );
        ASSERT_TRUE( target.CheckAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE ) );
        ASSERT_TRUE( 2 == target.GetStatus().availableSequence );

        rig.services.ClearCalls();
        ASSERT_TRUE( target.PrepareAsync( "tag-1" ) );
        ASSERT_FALSE( target.PrepareAsync() );        // one job at a time
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );
        CUpdateTarget::SJobEnd end;
        ASSERT_TRUE( target.GetLastJobEnd( end ) );
        ASSERT_TRUE( CUpdateTarget::TARGETJOB_PREPARE == end.job && "tag-1" == end.tag && end.success && 2 == end.targetSequence );
        ASSERT_TRUE( digest == end.manifestSha256 );
        ASSERT_TRUE( 2 == target.GetStatus().preparedSequence && 1 == target.GetStatus().installedSequence );
        ASSERT_TRUE( target.GetStatus().bytesTotal > 0 && target.GetStatus().bytesDone == target.GetStatus().bytesTotal );
        ASSERT_TRUE( rig.services.Calls().IsNULLOrEmpty() );      // the service kept running
        ASSERT_TRUE( rig.HasRelease( 1 ) );

        ASSERT_TRUE( target.ApplyAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 2 == target.GetStatus().installedSequence && 0 == target.GetStatus().preparedSequence );
        ASSERT_TRUE( rig.HasRelease( 2 ) );
        ASSERT_TRUE( "stop:svc-Lifecycle,start:svc-Lifecycle" == rig.services.Calls() );
        ASSERT_TRUE( rig.services.IsRunning( "svc-Lifecycle" ) );
        ASSERT_TRUE( 2 == target.GetFleetTarget().installedSequence );

        // up to date
        ASSERT_TRUE( target.CheckAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: An apply that fails at any point leaves the old release READY and running" )
    try
    {
        CTargetRig rig( "Failures" );
        rig.settings.forceAfterTimeout = false;
        CUpdateTarget& target = rig.Make();
        ASSERT_TRUE( rig.Install( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );
        const CORE::CString service = "svc-Failures";

        // the stop fails: nothing is switched and the release stays staged; the failure may pass, so the sequence is
        // not recorded bad
        rig.services.SetStopFails( service, true );
        rig.services.ClearCalls();
        ASSERT_TRUE( target.ApplyAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_PREPARED ) );
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence && rig.HasRelease( 1 ) );
        ASSERT_TRUE( target.GetStatus().lastError.HasSubstr( "cannot be stopped" ) >= 0 );
        ASSERT_FALSE( rig.install.LoadState().IsSequenceBad( 2 ) );
        rig.services.SetStopFails( service, false );

        // the start of the new release fails: rolled back, the old one started again, the sequence recorded bad
        rig.services.FailNextStarts( service, 1 );
        rig.services.ClearCalls();
        ASSERT_TRUE( target.ApplyAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 1 == target.GetStatus().installedSequence && rig.HasRelease( 1 ) );
        ASSERT_TRUE( "stop:svc-Failures,start:svc-Failures,stop:svc-Failures,start:svc-Failures" == rig.services.Calls() );
        ASSERT_TRUE( rig.services.IsRunning( service ) );
        ASSERT_TRUE( rig.install.LoadState().IsSequenceBad( 2 ) );
        CUpdateTarget::SJobEnd end;
        ASSERT_TRUE( target.GetLastJobEnd( end ) && !end.success && TE::OUTCOME_ROLLED_BACK == end.outcome );

        // the bad sequence is not tried again: the check says the target is ready
        ASSERT_TRUE( target.CheckAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( target.GetLastJobEnd( end ) && TE::OUTCOME_SEQUENCE_KNOWN_BAD == end.outcome );

        // a crash in the middle of the switch of sequence 3: the journal is left, the target needs a recovery
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 3, MakeReleaseFiles( 3 ) ) );
        // the first steps of the engine come before its journal: the crash that leaves one is looked for
        UInt32 steps = 1;
        for ( ; steps<20; ++steps )
        {
            target.GetUpdater().SetTestApplyCrashAfterSteps( steps );
            ASSERT_TRUE( target.ApplyAsync() );
            CTargetIdle idle( target );
            ASSERT_TRUE( PumpTargetUntil( rig.pulse, target, idle ) );
            if ( CUpdateTarget::TARGETSTATE_FAILED == target.GetState() )
                break;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "UpdateTargetTest: a crash after " << steps << " steps leaves the journal of the apply" );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_FAILED == target.GetState() && rig.install.FileExists( ".patch/journal.json" ) );
        target.GetUpdater().SetTestApplyCrashAfterSteps( 0 );

        // a new target object over the same install, as after a restart: the recovery undoes the switch
        CUpdateTarget& restarted = rig.Make();
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_FAILED == restarted.GetState() );
        rig.services.ClearCalls();
        CORE::CString reason;
        ASSERT_TRUE( restarted.Recover( &reason ) );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_READY == restarted.GetState() );
        ASSERT_TRUE( 1 == restarted.GetStatus().installedSequence && rig.HasRelease( 1 ) );
        ASSERT_TRUE( rig.services.IsRunning( service ) );
        ASSERT_TRUE( restarted.GetLastJobEnd( end ) && CUpdateTarget::TARGETJOB_RECOVER == end.job && end.success );

        // and sequence 3 is applied after all
        ASSERT_TRUE( restarted.ApplyAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 3 == restarted.GetStatus().installedSequence && rig.HasRelease( 3 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UpdateTarget: The health check keeps a healthy release and rolls back one that is not healthy" )
    try
    {
        // a file probe: the service writes its health file when it starts
        CTargetRig rig( "Health" );
        rig.settings.healthType = CUpdateTargetSettings::HEALTHTYPE_FILE;
        rig.settings.healthParams[ "path" ] = rig.install.GetRoot() + "/run/health \xE2\x9C\x93.ok";
        rig.settings.healthTimeoutMs = 1500;
        CUpdateTarget& target = rig.Make();
        const CORE::CString service = "svc-Health";
        rig.services.SetStartWritesFile( service, rig.install.DiskPath( "run/health \xE2\x9C\x93.ok" ) );
        ASSERT_TRUE( rig.Install( 1 ) );

        ASSERT_TRUE( rig.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );
        ASSERT_TRUE( target.UpdateAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 2 == target.GetStatus().installedSequence );

        // a release whose service never writes the file: the gate times out and rolls it back
        rig.services.SetStartWritesFile( service, rig.install.DiskPath( "elsewhere.ok" ) );
        ASSERT_TRUE( rig.source.Publish( Product, "stable", 3, MakeReleaseFiles( 3 ) ) );
        rig.services.ClearCalls();
        ASSERT_TRUE( target.UpdateAsync() );
        ASSERT_TRUE( rig.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 2 == target.GetStatus().installedSequence && rig.HasRelease( 2 ) );
        ASSERT_TRUE( rig.install.LoadState().IsSequenceBad( 3 ) );
        ASSERT_TRUE( "stop:svc-Health,start:svc-Health,stop:svc-Health,start:svc-Health" == rig.services.Calls() );
        ASSERT_TRUE( target.GetStatus().lastError.HasSubstr( "not healthy" ) >= 0 );

        // an external probe that says unhealthy at once
        CTargetRig external( "External" );
        external.settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        CUpdateTarget& other = external.Make();
        ASSERT_TRUE( external.Install( 1 ) );
        ASSERT_TRUE( external.probes.GetCreated() == external.probes.GetDestroyed() && external.probes.GetCreated() >= 1 );
        external.probes.SetUnhealthy( "External", true );
        ASSERT_TRUE( external.source.Publish( Product, "stable", 2, MakeReleaseFiles( 2 ) ) );
        ASSERT_TRUE( other.UpdateAsync() );
        ASSERT_TRUE( external.WaitState( CUpdateTarget::TARGETSTATE_READY ) );
        ASSERT_TRUE( 1 == other.GetStatus().installedSequence && external.HasRelease( 1 ) );
        ASSERT_TRUE( external.install.LoadState().IsSequenceBad( 2 ) );
        ASSERT_TRUE( external.probes.GetCreated() == external.probes.GetDestroyed() );

        // without a factory an external health check cannot be made: the apply does not start
        CTargetRig missing( "NoFactory" );
        missing.settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        CUpdateTarget noFactory( missing.settings, &missing.services, GUCEF_NULL, missing.pulse );
        CORE::CString reason;
        ASSERT_FALSE( noFactory.ApplyAsync( CORE::CString::Empty, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no probe factory" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformUpdateTargetTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Update Target TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "UpdateTarget" );

    if ( !PrepareCodecs() )
        return;
    PerformSettingsTests();
    PerformControlTests();
    PerformJobTests();
}

/*-------------------------------------------------------------------------*/
