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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#include "gucefPRODMAN_CProductLauncher.h"
#define GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#endif /* GUCEF_PRODMAN_CPRODUCTLAUNCHER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestProductLauncher.h"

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

const char* Product = "launch-product";

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
#define ECHO_SCRIPT_NAME "echo.cmd"
#define SLEEP_SCRIPT_NAME "sleep.cmd"
/** Writes what the product was given into files of its working directory, and ends with the code in the environment */
const char* EchoScript = "@echo off\r\necho %* > launched-args.txt\r\necho %GUP_TEST_VALUE% > launched-env.txt\r\ncd > launched-cwd.txt\r\nexit /b %GUP_TEST_EXIT%\r\n";
const char* SleepScript = "@echo off\r\nping -n 60 127.0.0.1 > nul\r\n";
#else
#define ECHO_SCRIPT_NAME "echo.sh"
#define SLEEP_SCRIPT_NAME "sleep.sh"
const char* EchoScript = "#!/bin/sh\necho \"$@\" > launched-args.txt\necho \"$GUP_TEST_VALUE\" > launched-env.txt\npwd > launched-cwd.txt\nexit ${GUP_TEST_EXIT:-0}\n";
const char* SleepScript = "#!/bin/sh\nexec sleep 60\n";
#endif

/*-------------------------------------------------------------------------*/

/** A release with the two scripts of the product in bin/, executable */
TReleaseFileVector
ProductFiles( void )
{
    TReleaseFileVector files;
    files.push_back( SReleaseFile( "bin/" ECHO_SCRIPT_NAME, EchoScript, true ) );
    files.push_back( SReleaseFile( "bin/" SLEEP_SCRIPT_NAME, SleepScript, true ) );
    files.push_back( SReleaseFile( "readme.txt", "not a product" ) );
    return files;
}

/*-------------------------------------------------------------------------*/

bool
WaitFor( CProductLauncher& launcher, UInt32 timeoutMs )
{
    const UInt64 end = NowUtcMs() + timeoutMs;
    while ( launcher.IsBusy() )
    {
        if ( NowUtcMs() > end )
            return false;
        MT::PrecisionDelay( 2 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Trimmed( const CORE::CString& text )
{
    CORE::CString result = text;
    while ( !result.IsNULLOrEmpty() && ( result.EndsWith( "\n" ) || result.EndsWith( "\r" ) || result.EndsWith( " " ) ) )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

/** Waits until the file of the install has content (the product writes it after it started), up to the time given */
bool
WaitForFile( const CInstallDir& install, const CORE::CString& relativePath, CORE::CString& content, UInt32 timeoutMs = 10000 )
{
    const UInt64 end = NowUtcMs() + timeoutMs;
    while ( NowUtcMs() < end )
    {
        if ( install.FileExists( relativePath ) && install.ReadFile( relativePath, content ) && !Trimmed( content ).IsNULLOrEmpty() )
            return true;
        MT::PrecisionDelay( 5 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** An install of the product made by the engine, so the scripts have the executable bit the manifest gives them */
class CProductInstall
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CReleaseSourceDir source;
    CInstallDir install;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateTargetSettings settings;
    CUpdateCoordinator* coordinator;

    explicit CProductInstall( const CORE::CString& name )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() ), source( name ), install( name ), services(), probes()
        , settings( MakeTarget( "product", Product, install, source, CUpdateTargetSettings::TARGETKIND_NONE ) )
        , coordinator( GUCEF_NEW CUpdateCoordinator( pulse, &services, &probes ) )
    {
    }

    ~CProductInstall()
    {
        GUCEF_DELETE coordinator;
    }

    /** Publishes the release and installs it */
    bool Install( void )
    {
        CORE::CString error;
        if ( !coordinator->SetTargets( TUpdateTargetSettingsVector( 1, settings ), error ) )
            return false;
        if ( !source.Publish( Product, "stable", 1, ProductFiles() ) )
            return false;
        if ( !coordinator->RequestUpdate( "product", CORE::CString::Empty, true ) )
            return false;
        CCoordinatorIdle idle( *coordinator );
        return PumpCoordinatorUntil( pulse, *coordinator, idle ) && 1 == coordinator->FindTarget( "product" )->GetStatus().installedSequence;
    }

    /** A plan that runs the echo script */
    CLaunchDescriptor EchoPlan( void ) const
    {
        CLaunchDescriptor plan;
        plan.executable = "bin/" ECHO_SCRIPT_NAME;
        plan.workingDirectory = "bin";
        return plan;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformDescriptorTests( void )
{
    GUCEF_TESTFW_TESTCASE( "LaunchDescriptor: the paths of a plan stay below the content root of the install, the entries are checked as the plan is" )
    try
    {
        CORE::CString reason;
        CLaunchDescriptor none;
        ASSERT_TRUE( none.IsEmpty() && none.IsValid( reason ) );

        CLaunchDescriptor plan;
        plan.executable = "bin/app";
        ASSERT_TRUE( !plan.IsEmpty() && plan.IsValid( reason ) );
        plan.workingDirectory = "bin/caf\xC3\xA9";
        ASSERT_TRUE( plan.IsValid( reason ) );

        const char* escapes[] = { "/bin/app", "\\bin\\app", "C:/bin/app", "..", "../app", "bin/../../app", "bin\\..\\app", "bin/app/..", "bin/\x01" "app" };
        for ( UInt32 i=0; i<sizeof( escapes ) / sizeof( escapes[ 0 ] ); ++i )
        {
            CLaunchDescriptor escaping = plan;
            escaping.executable = escapes[ i ];
            ASSERT_FALSE( escaping.IsValid( reason ) );
            ASSERT_TRUE( reason.HasSubstr( "executable" ) >= 0 );
            CLaunchDescriptor escapingDirectory = plan;
            escapingDirectory.workingDirectory = escapes[ i ];
            ASSERT_FALSE( escapingDirectory.IsValid( reason ) );
            ASSERT_TRUE( reason.HasSubstr( "working directory" ) >= 0 );
        }
        ASSERT_TRUE( CLaunchDescriptor::IsRelativePathBelowRoot( "bin/..hidden/app" ) && CLaunchDescriptor::IsRelativePathBelowRoot( "a.b/c" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsRelativePathBelowRoot( CORE::CString::Empty ) );

        CLaunchDescriptor badEnvironment = plan;
        badEnvironment.environment[ "A=B" ] = "x";
        ASSERT_FALSE( badEnvironment.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "A=B" ) >= 0 );
        badEnvironment.environment.clear();
        badEnvironment.environment[ "" ] = "x";
        ASSERT_FALSE( badEnvironment.IsValid( reason ) );

        CLaunchDescriptor slow = plan;
        slow.exitTimeoutMs = CLaunchDescriptor::MaxExitTimeoutMs + 1;
        ASSERT_FALSE( slow.IsValid( reason ) );

        // no executable anywhere
        CLaunchDescriptor noExecutable;
        noExecutable.arguments.push_back( "--x" );
        ASSERT_TRUE( noExecutable.IsEmpty() );
        ASSERT_FALSE( noExecutable.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no executable" ) >= 0 );

        // platform keys
        ASSERT_TRUE( CLaunchDescriptor::IsValidPlatformKey( "linux" ) && CLaunchDescriptor::IsValidPlatformKey( "linux-x86_64" ) && CLaunchDescriptor::IsValidPlatformKey( "windows-arm64" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsValidPlatformKey( "Linux" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsValidPlatformKey( "linux-" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsValidPlatformKey( "-arm64" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsValidPlatformKey( "linux-arm64-x" ) );
        ASSERT_FALSE( CLaunchDescriptor::IsValidPlatformKey( CORE::CString::Empty ) );
        CLaunchDescriptor badKey = plan;
        badKey.platforms[ "Not A Key" ].executable = "bin/x";
        ASSERT_FALSE( badKey.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "Not A Key" ) >= 0 );
        CLaunchDescriptor escapingEntry = plan;
        escapingEntry.platforms[ "linux" ].executable = "../x";
        ASSERT_FALSE( escapingEntry.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "linux" ) >= 0 );

        // a plan whose own executable is empty is valid when a platform gives one
        CLaunchDescriptor onlyWindows;
        onlyWindows.platforms[ "windows" ].executable = "bin/app.exe";
        ASSERT_TRUE( !onlyWindows.IsEmpty() && onlyWindows.IsValid( reason ) );
        CLaunchDescriptor::SPlan resolved;
        ASSERT_FALSE( onlyWindows.Resolve( "linux", "arm64", resolved, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "linux-arm64" ) >= 0 );
        ASSERT_TRUE( onlyWindows.Resolve( "windows", "x86_64", resolved, reason ) && "bin/app.exe" == resolved.executable );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LaunchDescriptor: the entry of a platform and then the entry of the platform with the architecture change the plan; what they do not give stays" )
    try
    {
        CLaunchDescriptor plan;
        plan.executable = "bin/app";
        plan.arguments.push_back( "--serve" );
        plan.arguments.push_back( "--quiet" );
        plan.workingDirectory = "bin";
        plan.environment[ "MODE" ] = "prod";
        plan.environment[ "KEEP" ] = "yes";
        plan.waitForExit = false;
        plan.detach = true;
        plan.exitTimeoutMs = 4000;

        CLaunchDescriptor::SOverride& windows = plan.platforms[ "windows" ];
        windows.executable = "bin/app.exe";
        windows.environment[ "MODE" ] = "windows";
        CLaunchDescriptor::SOverride& arm = plan.platforms[ "linux-arm64" ];
        arm.hasArguments = true;                    // an empty list that is given replaces the arguments
        arm.hasWaitForExit = true;
        arm.waitForExit = true;
        arm.hasDetach = true;
        arm.detach = false;
        arm.environment[ "EXTRA" ] = "arm";
        CLaunchDescriptor::SOverride& onLinux = plan.platforms[ "linux" ];
        onLinux.workingDirectory = "bin/linux";
        onLinux.arguments.push_back( "--linux" );
        onLinux.hasArguments = true;
        CORE::CString reason;
        ASSERT_TRUE( plan.IsValid( reason ) );

        CLaunchDescriptor::SPlan resolved;
        CORE::CString error;
        ASSERT_TRUE( plan.Resolve( "macos", "arm64", resolved, error ) );
        ASSERT_TRUE( "bin/app" == resolved.executable && 2 == resolved.arguments.size() && "bin" == resolved.workingDirectory );
        ASSERT_TRUE( "prod" == resolved.environment[ "MODE" ] && !resolved.waitForExit && resolved.detach && 4000 == resolved.exitTimeoutMs );

        ASSERT_TRUE( plan.Resolve( "windows", "x86_64", resolved, error ) );
        ASSERT_TRUE( "bin/app.exe" == resolved.executable && 2 == resolved.arguments.size() && "windows" == resolved.environment[ "MODE" ] && "yes" == resolved.environment[ "KEEP" ] );

        // linux, then linux-arm64 on top of it
        ASSERT_TRUE( plan.Resolve( "linux", "x86_64", resolved, error ) );
        ASSERT_TRUE( "bin/app" == resolved.executable && 1 == resolved.arguments.size() && "--linux" == resolved.arguments[ 0 ] && "bin/linux" == resolved.workingDirectory );
        ASSERT_TRUE( !resolved.waitForExit && resolved.environment.find( "EXTRA" ) == resolved.environment.end() );
        ASSERT_TRUE( plan.Resolve( "linux", "arm64", resolved, error ) );
        ASSERT_TRUE( resolved.arguments.empty() && "bin/linux" == resolved.workingDirectory && resolved.waitForExit && !resolved.detach );
        ASSERT_TRUE( "arm" == resolved.environment[ "EXTRA" ] && "prod" == resolved.environment[ "MODE" ] );

        // the names are what CORE says of this machine
        ASSERT_TRUE( plan.Resolve( resolved, error ) && !resolved.executable.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LaunchDescriptor: the plan is part of the settings of a target and of a service: it survives the document, an invalid plan makes the target invalid" )
    try
    {
        CUpdateTargetSettings target;
        target.id = "app";
        target.product = Product;
        target.installRoot = "installs/app";
        target.sources.push_back( "repo" );
        CORE::CString reason;
        ASSERT_TRUE( target.IsValid( reason ) );
        ASSERT_TRUE( target.launch.IsEmpty() );

        // a target without a plan writes none
        CORE::CDataNode plain;
        ASSERT_TRUE( target.SaveConfig( plain ) && GUCEF_NULL == plain.FindChild( "launch" ) );

        target.launch.executable = "bin/app";
        target.launch.arguments.push_back( "one two" );
        target.launch.arguments.push_back( "caf\xC3\xA9" );
        target.launch.workingDirectory = "bin";
        target.launch.environment[ "MODE" ] = "prod";
        target.launch.waitForExit = true;
        target.launch.detach = false;
        target.launch.exitTimeoutMs = 9000;
        target.launch.platforms[ "windows" ].executable = "bin/app.exe";
        CLaunchDescriptor::SOverride& arm = target.launch.platforms[ "linux-arm64" ];
        arm.hasArguments = true;
        arm.hasDetach = true;
        arm.detach = true;
        ASSERT_TRUE( target.IsValid( reason ) );

        CORE::CDataNode node;
        ASSERT_TRUE( target.SaveConfig( node ) && GUCEF_NULL != node.FindChild( "launch" ) );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::NodeToBytes( node, JsonCodec, bytes ) );
        CORE::CDataNode reread;
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::BytesToNode( bytes, JsonCodec, reread ) );
        CUpdateTargetSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( reread ) );
        ASSERT_TRUE( target.launch == loaded.launch );
        ASSERT_TRUE( loaded.launch.platforms[ "linux-arm64" ].hasArguments && loaded.launch.platforms[ "linux-arm64" ].arguments.empty() );
        ASSERT_FALSE( loaded.launch.platforms[ "windows" ].hasArguments && loaded.launch.platforms[ "windows" ].hasDetach );
        ASSERT_TRUE( "caf\xC3\xA9" == loaded.launch.arguments[ 1 ] );

        // as written in a settings file
        CUpdateTargetSettings fromText;
        CORE::CDataNode textNode;
        const CORE::CString json = "{ \"id\": \"app\", \"product\": \"p\", \"installRoot\": \"installs/app\", \"sources\": [ \"repo\" ],"
                                   "  \"launch\": { \"executable\": \"bin/run\", \"arguments\": [ \"-x\" ], \"waitForExit\": true,"
                                   "                \"platforms\": { \"windows\": { \"executable\": \"bin/run.exe\", \"detach\": false } } } }";
        CORE::CDynamicBuffer jsonBytes;
        jsonBytes.Append( json.C_String(), json.ByteSize() - 1 );
        ASSERT_TRUE( PATCHER::CVfsDocumentFile::BytesToNode( jsonBytes, JsonCodec, textNode ) );
        ASSERT_TRUE( fromText.LoadConfig( textNode ) && fromText.IsValid( reason ) );
        ASSERT_TRUE( "bin/run" == fromText.launch.executable && fromText.launch.waitForExit && fromText.launch.detach );
        ASSERT_TRUE( fromText.launch.platforms[ "windows" ].hasDetach && !fromText.launch.platforms[ "windows" ].detach );

        // a plan that is not valid makes the target invalid, with the reason, and the set of targets
        target.launch.workingDirectory = "../outside";
        ASSERT_FALSE( target.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "launch plan" ) >= 0 && reason.HasSubstr( "../outside" ) >= 0 );
        CORE::CString setError;
        TUpdateTargetSettingsVector set( 1, target );
        ASSERT_FALSE( CUpdateCoordinator::ValidateTargets( set, setError ) );
        ASSERT_TRUE( setError.HasSubstr( "launch plan" ) >= 0 );

        // and in the settings of the service, whose targets carry the plan in their document
        CUpdateServiceSettings service;
        CUpdateServiceTargetSettings serviceTarget;
        serviceTarget.target = target;
        serviceTarget.target.launch.workingDirectory = "bin";
        serviceTarget.installPath = "/opt/app";
        service.targets.push_back( serviceTarget );
        CORE::CDataNode serviceNode;
        ASSERT_TRUE( service.SaveConfig( serviceNode ) );
        CUpdateServiceSettings serviceLoaded;
        ASSERT_TRUE( serviceLoaded.Load( serviceNode, setError ) || setError.HasSubstr( "repository" ) >= 0 || setError.HasSubstr( "source" ) >= 0 );
        ASSERT_TRUE( 1 == serviceLoaded.targets.size() && serviceTarget.target.launch == serviceLoaded.targets[ 0 ].target.launch );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformLaunchTests( void )
{
    GUCEF_TESTFW_TESTCASE( "ProductLauncher: a product that is not waited for is started from the install with its arguments, environment and working directory" )
    try
    {
        CProductInstall product( "LaunchStart" );
        ASSERT_TRUE( product.Install() );
        CLaunchDescriptor plan = product.EchoPlan();
        plan.arguments.push_back( "first" );
        plan.arguments.push_back( "second arg" );
        plan.environment[ "GUP_TEST_VALUE" ] = "from the plan";
        plan.platforms[ "othersystem" ].executable = "bin/never";      // an entry of another platform changes nothing
        CUpdateTargetSettings target = product.settings;
        target.launch = plan;

        // what a plan resolves to: native paths of the file system archive of the install
        CProductLauncher::SResolved resolved;
        CORE::CString error;
        ASSERT_TRUE( CProductLauncher::Resolve( target, resolved, error ) );
        ASSERT_TRUE( resolved.contentRoot == product.install.GetRoot() + "/current" );
        ASSERT_TRUE( resolved.executable == product.install.DiskPath( "current/bin/" ECHO_SCRIPT_NAME ) );
        ASSERT_TRUE( resolved.workingDirectory == product.install.DiskPath( "current/bin" ) );
        ASSERT_TRUE( 2 == resolved.arguments.size() && !resolved.waitForExit && resolved.detach );

        CProductLauncher launcher;
        CORE::CString reason;
        CORE::CFutureResult future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( reason.IsNULLOrEmpty() && future.HasAFuture() );
        ASSERT_TRUE( WaitFor( launcher, 20000 ) );
        CProductLauncher::SResult result;
        ASSERT_TRUE( launcher.GetLastResult( result ) );
        ASSERT_TRUE( result.started && result.processId > 0 && !result.exited && result.error.IsNULLOrEmpty() );
        ASSERT_TRUE( result.executable == resolved.executable && launcher.GetProcessId() == result.processId );

        CORE::CString content;
        ASSERT_TRUE( WaitForFile( product.install, "current/bin/launched-args.txt", content ) );
        ASSERT_TRUE( "first second arg" == Trimmed( content ) );
        ASSERT_TRUE( WaitForFile( product.install, "current/bin/launched-env.txt", content ) && "from the plan" == Trimmed( content ) );
        ASSERT_TRUE( WaitForFile( product.install, "current/bin/launched-cwd.txt", content ) );
        ASSERT_TRUE( Trimmed( content ).HasSubstr( "current" ) >= 0 );

        // the future ended, successfully
        const UInt64 end = NowUtcMs() + 10000;
        while ( !future.IsReady() && NowUtcMs() < end )
            MT::PrecisionDelay( 2 );
        ASSERT_TRUE( future.IsReady() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProductLauncher: a plan that waits for the exit reports the exit code, the one of a product that fails too" )
    try
    {
        CProductInstall product( "LaunchWait" );
        ASSERT_TRUE( product.Install() );
        CUpdateTargetSettings target = product.settings;
        target.launch = product.EchoPlan();
        target.launch.waitForExit = true;
        target.launch.detach = false;
        target.launch.environment[ "GUP_TEST_EXIT" ] = "7";
        target.launch.environment[ "GUP_TEST_VALUE" ] = "waited";

        CProductLauncher launcher;
        CORE::CFutureResult future = launcher.LaunchAsync( target );
        ASSERT_TRUE( future.HasAFuture() && WaitFor( launcher, 30000 ) );
        CProductLauncher::SResult result;
        ASSERT_TRUE( launcher.GetLastResult( result ) );
        ASSERT_TRUE( result.started && result.exited && 7 == result.exitCode && !result.timedOut && result.error.IsNULLOrEmpty() );
        CORE::CString content;
        ASSERT_TRUE( product.install.ReadFile( "current/bin/launched-env.txt", content ) && "waited" == Trimmed( content ) );
        ASSERT_FALSE( launcher.IsRunning() );

        // the same launcher launches again, now a product that succeeds
        target.launch.environment[ "GUP_TEST_EXIT" ] = "0";
        future = launcher.LaunchAsync( target );
        ASSERT_TRUE( future.HasAFuture() && WaitFor( launcher, 30000 ) );
        ASSERT_TRUE( launcher.GetLastResult( result ) && result.exited && 0 == result.exitCode );

        // an entry for this platform decides which file runs
        CUpdateTargetSettings byPlatform = target;
        byPlatform.launch.executable = "bin/does-not-exist";
        byPlatform.launch.platforms[ CORE::GetPlatformName() ].executable = "bin/" ECHO_SCRIPT_NAME;
        CProductLauncher::SResolved resolved;
        CORE::CString error;
        ASSERT_TRUE( CProductLauncher::Resolve( byPlatform, resolved, error ) );
        ASSERT_TRUE( resolved.executable == product.install.DiskPath( "current/bin/" ECHO_SCRIPT_NAME ) );
        // the entry of another platform leaves the missing file of the plan: the plan cannot be resolved
        byPlatform.launch.platforms.clear();
        byPlatform.launch.platforms[ "othersystem" ].executable = "bin/" ECHO_SCRIPT_NAME;
        ASSERT_FALSE( CProductLauncher::Resolve( byPlatform, resolved, error ) );
        ASSERT_TRUE( error.HasSubstr( "does-not-exist" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProductLauncher: a wait that passes its time limit ends the product, a cancellation does the same" )
    try
    {
        CProductInstall product( "LaunchLimits" );
        ASSERT_TRUE( product.Install() );
        CUpdateTargetSettings target = product.settings;
        target.launch.executable = "bin/" SLEEP_SCRIPT_NAME;
        target.launch.workingDirectory = "bin";
        target.launch.waitForExit = true;
        target.launch.detach = false;
        target.launch.exitTimeoutMs = 400;

        CProductLauncher launcher;
        const UInt64 start = NowUtcMs();
        CORE::CFutureResult future = launcher.LaunchAsync( target );
        ASSERT_TRUE( future.HasAFuture() && WaitFor( launcher, 30000 ) );
        CProductLauncher::SResult result;
        ASSERT_TRUE( launcher.GetLastResult( result ) );
        ASSERT_TRUE( result.started && result.timedOut && result.exited && !result.error.IsNULLOrEmpty() );
        ASSERT_TRUE( NowUtcMs() - start < 30000 && !launcher.IsRunning() );

        // no limit: the wait goes on until it is cancelled. The id of the first process stays until the second one is started
        const UInt32 firstPid = result.processId;
        target.launch.exitTimeoutMs = 0;
        future = launcher.LaunchAsync( target );
        ASSERT_TRUE( future.HasAFuture() );
        const UInt64 end = NowUtcMs() + 20000;
        while ( firstPid == launcher.GetProcessId() && NowUtcMs() < end )
            MT::PrecisionDelay( 2 );
        UInt32 pid = launcher.GetProcessId();
        ASSERT_TRUE( 0 != pid && firstPid != pid && launcher.IsBusy() );

        // the task that waits for the exit does not keep the process from the other users of the launcher
        const UInt64 queriesStart = NowUtcMs();
        bool answered = true;
        for ( UInt32 i=0; i<200; ++i )
            answered = launcher.IsRunning() && pid == launcher.GetProcessId() && answered;
        ASSERT_TRUE( answered && NowUtcMs() - queriesStart < 5000 && launcher.IsBusy() );

        // one launch at a time per launcher: the second is refused with the reason, the first goes on
        CORE::CString reason;
        CORE::CFutureResult refused = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( refused.HasNoFuture() && !reason.IsNULLOrEmpty() && launcher.IsBusy() );

        launcher.RequestCancellation();
        ASSERT_TRUE( WaitFor( launcher, 30000 ) );
        ASSERT_TRUE( launcher.GetLastResult( result ) && result.cancelled && result.exited && result.started );
        ASSERT_FALSE( launcher.IsRunning() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProductLauncher: a plan that cannot be launched ends with the reason: no plan, an executable that is not there, an install that is not a directory, a file that cannot be started" )
    try
    {
        CProductInstall product( "LaunchFails" );
        ASSERT_TRUE( product.Install() );
        CProductLauncher launcher;
        CProductLauncher::SResult result;
        CORE::CString reason;

        // no plan
        CUpdateTargetSettings target = product.settings;
        CProductLauncher::SResolved resolved;
        CORE::CString error;
        ASSERT_FALSE( CProductLauncher::Resolve( target, resolved, error ) );
        ASSERT_TRUE( error.HasSubstr( "no launch plan" ) >= 0 );
        CORE::CFutureResult future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( future.HasNoFuture() || future.IsReady() );
        ASSERT_TRUE( WaitFor( launcher, 5000 ) && launcher.GetLastResult( result ) && !result.started && result.error.HasSubstr( "no launch plan" ) >= 0 );

        // an executable that the install does not have
        target.launch.executable = "bin/missing.sh";
        ASSERT_TRUE( WaitFor( launcher, 5000 ) );
        future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( WaitFor( launcher, 5000 ) && launcher.GetLastResult( result ) && !result.started && 0 == result.processId );
        ASSERT_TRUE( result.error.HasSubstr( "missing.sh" ) >= 0 );

        // a working directory that is not there
        target.launch.executable = "bin/" ECHO_SCRIPT_NAME;
        target.launch.workingDirectory = "no/such/dir";
        future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( WaitFor( launcher, 5000 ) && launcher.GetLastResult( result ) && !result.started && result.error.HasSubstr( "no/such/dir" ) >= 0 );

        // a plan that is invalid is not launched
        target.launch.workingDirectory = "../outside";
        future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( WaitFor( launcher, 5000 ) && launcher.GetLastResult( result ) && !result.started && result.error.HasSubstr( "invalid launch plan" ) >= 0 );

        // a file that is not a program: the file is there, the system cannot start it
        target.launch.workingDirectory = CORE::CString::Empty;
        target.launch.executable = "readme.txt";
        future = launcher.LaunchAsync( target, &reason );
        ASSERT_TRUE( WaitFor( launcher, 10000 ) && launcher.GetLastResult( result ) && !result.started );
        ASSERT_TRUE( result.error.HasSubstr( "cannot be started" ) >= 0 );

        // an install that is not a directory of the file system has no native path to start from
        CUpdateTargetSettings elsewhere = product.settings;
        elsewhere.installRoot = "not-mounted/anywhere";
        elsewhere.launch.executable = "bin/" ECHO_SCRIPT_NAME;
        ASSERT_FALSE( CProductLauncher::Resolve( elsewhere, resolved, error ) );
        ASSERT_TRUE( error.HasSubstr( "not a directory of the file system" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformProductLauncherTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Product Launcher TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ProductLauncher" );

    if ( !PrepareCodecs() )
        return;
    PerformDescriptorTests();
    PerformLaunchTests();
}

/*-------------------------------------------------------------------------*/
