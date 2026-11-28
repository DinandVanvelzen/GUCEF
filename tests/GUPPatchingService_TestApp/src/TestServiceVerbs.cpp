/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#include "TestGupFixture.h"
#include "TestServiceVerbs.h"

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
using namespace GupTest;

namespace {

const char* Product = "gup-svc";

/*-------------------------------------------------------------------------*/

/** One service target of the product, its service is gup-svc */
SConfigSpec
OneServiceTarget( const CORE::CString& healthFile = CORE::CString::Empty )
{
    SConfigSpec spec;
    STargetSpec target;
    target.id = "svc";
    target.product = Product;
    target.serviceName = "gup-svc";
    target.healthFile = healthFile;
    spec.targets.push_back( target );
    return spec;
}

/*-------------------------------------------------------------------------*/

/** A world with the service installed at release 1 (not running before, running after) */
bool
InstallFirstRelease( CServiceWorld& world, const SConfigSpec& spec )
{
    SToolRun run;
    return world.IsReady() && world.AddService( "gup-svc", false ) && world.Publish( Product, 1 ) && world.WriteConfig( spec ) &&
           0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 );
}

/*-------------------------------------------------------------------------*/

/** The status of the world, parsed; false when the verb failed or its output is no JSON */
bool
GetStatus( CServiceWorld& world, CORE::CDataNode& status )
{
    SToolRun run;
    return 0 == world.Run( "status", CORE::CString::Empty, run ) && ParseJsonOutput( run.output, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
StatusValue( const CORE::CDataNode& status, const CORE::CString& targetId, const CORE::CString& name )
{
    const CORE::CDataNode* target = FindStatusTarget( status, targetId );
    return GUCEF_NULL == target ? CORE::CString::Empty : target->GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

void
PerformUsageTests( void )
{
    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: usage errors exit 2, help exits 0" )
    try
    {
        SToolRun run;
        CORE::CProcess::TStringVector arguments;
        arguments.push_back( "bogus" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode && run.Has( "is not a verb" ) );

        arguments.clear();
        arguments.push_back( "--nope" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode && run.Has( "--nope" ) );

        arguments.clear();
        arguments.push_back( "update" );
        arguments.push_back( "a" );
        arguments.push_back( "b" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode && run.Has( "too many" ) );

        arguments.clear();
        arguments.push_back( "check" );
        arguments.push_back( "colour=blue" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode && run.Has( "colour" ) );

        arguments.clear();
        arguments.push_back( "validate" );
        arguments.push_back( "svc" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode );

        arguments.clear();
        arguments.push_back( "launch" );
        ASSERT_TRUE( RunTool( arguments, run ) && 2 == run.exitCode && run.Has( "needs a target" ) );

        arguments.clear();
        arguments.push_back( "--help" );
        ASSERT_TRUE( RunTool( arguments, run ) && 0 == run.exitCode && run.Has( "Usage:" ) );

        // a target the settings do not have, and a launch, which this version has no plan for
        CServiceWorld world( "Usage" );
        ASSERT_TRUE( world.IsReady() && world.WriteConfig( OneServiceTarget() ) );
        ASSERT_TRUE( 2 == world.Run( "update", "ghost", run ) && run.Has( "ghost" ) );
        ASSERT_TRUE( 2 == world.Run( "launch", "svc", run ) && run.Has( "no launch plan" ) );
        ASSERT_FALSE( CORE::DirExists( world.GetInstallDir( "ghost" ) ) );

        // a settings file that is not there
        arguments.clear();
        arguments.push_back( "status" );
        arguments.push_back( "configPath=" + CORE::CombinePath( world.GetRoot(), "missing.json" ) );
        ASSERT_TRUE( RunTool( arguments, run ) && 1 == run.exitCode && run.Has( "is not there" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: validate accepts the shipped example settings and refuses broken ones with the reason" )
    try
    {
        SToolRun run;
        CORE::CProcess::TStringVector arguments;
        arguments.push_back( "validate" );
        arguments.push_back( "configPath=" + CORE::CombinePath( CORE::RelativePath( "$MODULEDIR$" ), "GUPPatchingService.example.json" ) );
        ASSERT_TRUE( RunTool( arguments, run ) && 0 == run.exitCode && run.Has( "the settings are valid" ) && run.Has( "start order mcp, lablink" ) );

        // the default settings beside the tool are valid too
        arguments.clear();
        arguments.push_back( "validate" );
        ASSERT_TRUE( RunTool( arguments, run ) && 0 == run.exitCode );

        CServiceWorld world( "Validate" );
        SConfigSpec spec = OneServiceTarget();
        spec.targets[ 0 ].dependsOn.push_back( "nobody" );
        ASSERT_TRUE( world.IsReady() && world.WriteConfig( spec ) );
        ASSERT_TRUE( 1 == world.Run( "validate", CORE::CString::Empty, run ) && run.Has( "nobody" ) );
        // the other verbs refuse the same settings before they touch anything
        ASSERT_TRUE( 1 == world.Run( "update", CORE::CString::Empty, run ) && run.Has( "refused" ) );
        ASSERT_FALSE( CORE::DirExists( world.GetInstallDir( "svc" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformUpdateTests( void )
{
    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: update installs release 1 without stopping a service that does not run, then 2 stopping and starting it" )
    try
    {
        CServiceWorld world( "Update" );
        const SConfigSpec spec = OneServiceTarget();
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) );
        ASSERT_TRUE( world.Publish( Product, 1 ) && world.WriteConfig( spec ) );

        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) );
        ASSERT_TRUE( run.Has( "update svc: installed sequence 1" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        // nothing ran: no stop, the start after the switch
        ASSERT_TRUE( world.GetControlCalls() == "start:gup-svc" );
        ASSERT_TRUE( world.IsServiceRunning( "gup-svc" ) );

        // nothing newer: nothing happens
        world.ClearControlCalls();
        ASSERT_TRUE( 0 == world.Run( "update", CORE::CString::Empty, run ) && run.Has( "up to date at sequence 1" ) );
        ASSERT_TRUE( world.GetControlCalls().IsNULLOrEmpty() );

        // check sees the newer release and changes nothing
        ASSERT_TRUE( world.Publish( Product, 2 ) );
        ASSERT_TRUE( 0 == world.Run( "check", "all", run ) && run.Has( "check svc: an update is available: sequence 2" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && world.GetControlCalls().IsNULLOrEmpty() );

        // the update stops the running service, switches, and starts it
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && run.Has( "installed sequence 2 (version 1.0.2)" ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc" );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) );
        ASSERT_TRUE( world.IsServiceRunning( "gup-svc" ) );
        // the previous release is kept beside it, nothing half done is left
        ASSERT_TRUE( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( world.GetInstallDir( "svc" ), "versions" ), "1" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( world.GetInstallDir( "svc" ), ".patch" ), "journal.json" ) ) );

        CORE::CDataNode status;
        ASSERT_TRUE( GetStatus( world, status ) );
        ASSERT_TRUE( StatusValue( status, "svc", "state" ) == "ready" );
        ASSERT_TRUE( StatusValue( status, "svc", "installedSequence" ) == "2" );
        ASSERT_TRUE( StatusValue( status, "svc", "installedVersion" ) == "1.0.2" );
        ASSERT_TRUE( StatusValue( status, "svc", "product" ) == Product );
        ASSERT_TRUE( StatusValue( status, "svc", "lastError" ).IsNULLOrEmpty() );
        ASSERT_TRUE( StatusValue( status, "svc", "available" ) == "true" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a release whose health check fails is rolled back, the service restarted and the sequence recorded bad" )
    try
    {
        CServiceWorld world( "Rollback" );
        ASSERT_TRUE( InstallFirstRelease( world, OneServiceTarget() ) );
        world.ClearControlCalls();

        // the health file never appears
        ASSERT_TRUE( world.Publish( Product, 2 ) && world.WriteConfig( OneServiceTarget( "run/healthy" ) ) );
        SToolRun run;
        ASSERT_TRUE( 1 == world.Run( "update", "svc", run ) );
        ASSERT_TRUE( run.Has( "update svc: failed" ) && run.Has( "rolled back" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        // stop, switch, start, unhealthy: stop, switch back, start
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc,stop:gup-svc,start:gup-svc" );
        ASSERT_TRUE( world.IsServiceRunning( "gup-svc" ) );

        CORE::CDataNode status;
        ASSERT_TRUE( GetStatus( world, status ) );
        ASSERT_TRUE( StatusValue( status, "svc", "installedSequence" ) == "1" );
        const CORE::CDataNode* target = FindStatusTarget( status, "svc" );
        ASSERT_TRUE( GUCEF_NULL != target );
        CORE::CString::StringVector bad;
        target->GetStringListByName( "badSequences", bad );
        ASSERT_TRUE( 1 == bad.size() && bad[ 0 ] == "2" );

        // the bad release is not tried again
        world.ClearControlCalls();
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && run.Has( "is not tried again" ) );
        ASSERT_TRUE( world.GetControlCalls().IsNULLOrEmpty() && world.HasInstalledRelease( "svc", Product, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: verify finds a damaged file, repair repairs it" )
    try
    {
        CServiceWorld world( "Repair" );
        ASSERT_TRUE( InstallFirstRelease( world, OneServiceTarget() ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "verify", CORE::CString::Empty, run ) && run.Has( "verify svc: intact" ) );

        const CORE::CString damaged = world.GetInstalledFile( "svc", "data/config.txt" );
        ASSERT_TRUE( WriteTextFile( damaged, "not what was released" ) );
        ASSERT_TRUE( 1 == world.Run( "verify", "svc", run ) && run.Has( "verify svc: damaged" ) && run.Has( "data/config.txt" ) );
        // verify changes nothing
        ASSERT_TRUE( ReadTextFile( damaged ) == "not what was released" );

        world.ClearControlCalls();
        ASSERT_TRUE( 0 == world.Run( "repair", "svc", run ) && run.Has( "repair svc: repaired 1 files" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.IsServiceRunning( "gup-svc" ) );
        ASSERT_TRUE( 0 == world.Run( "verify", "svc", run ) && run.Has( "intact" ) );
        ASSERT_TRUE( 0 == world.Run( "repair", "all", run ) && run.Has( "intact" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a repository signed by a key that is not trusted is refused with the reason and changes nothing" )
    try
    {
        CORE::CString otherSeed;
        CORE::CString otherKey;
        ASSERT_TRUE( PATCHER::CReleaseSigningKey::GenerateKeyPair( otherSeed, otherKey ) );

        // an empty install stays empty
        CServiceWorld fresh( "WrongKeyFresh" );
        SConfigSpec spec = OneServiceTarget();
        spec.trustedKey = otherKey;
        ASSERT_TRUE( fresh.IsReady() && fresh.AddService( "gup-svc", false ) && fresh.Publish( Product, 1 ) && fresh.WriteConfig( spec ) );
        SToolRun run;
        ASSERT_TRUE( 1 == fresh.Run( "update", "svc", run ) );
        ASSERT_TRUE( run.Has( "unavailable" ) && run.Has( "cannot be mounted" ) && run.Has( "SIGNATURE" ) );
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( fresh.GetInstallDir( "svc" ), "current" ) ) );
        ASSERT_TRUE( fresh.GetControlCalls().IsNULLOrEmpty() );

        // an install keeps its release
        CServiceWorld installed( "WrongKeyInstalled" );
        ASSERT_TRUE( InstallFirstRelease( installed, OneServiceTarget() ) );
        installed.ClearControlCalls();
        ASSERT_TRUE( installed.Publish( Product, 2 ) );
        spec.trustedKey = otherKey;
        ASSERT_TRUE( installed.WriteConfig( spec ) );
        ASSERT_TRUE( 1 == installed.Run( "update", "svc", run ) && run.Has( "SIGNATURE" ) );
        ASSERT_TRUE( installed.HasInstalledRelease( "svc", Product, 1 ) && installed.GetControlCalls().IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == installed.Run( "check", "svc", run ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: an unreachable repository fails the update without damage and makes the target unavailable" )
    try
    {
        CServiceWorld world( "Unreachable" );
        ASSERT_TRUE( InstallFirstRelease( world, OneServiceTarget() ) );
        world.ClearControlCalls();
        SConfigSpec spec = OneServiceTarget();
        spec.repositoryUri = "file://" + CORE::CombinePath( world.GetRoot(), "no such repository" ) + "/";
        ASSERT_TRUE( world.WriteConfig( spec ) );

        SToolRun run;
        ASSERT_TRUE( 1 == world.Run( "update", "svc", run ) && run.Has( "update svc: failed: unavailable" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && world.GetControlCalls().IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == world.Run( "check", CORE::CString::Empty, run ) );

        // the install itself is fine: verify needs no repository, status tells why the target is unavailable
        ASSERT_TRUE( 0 == world.Run( "verify", CORE::CString::Empty, run ) );
        CORE::CDataNode status;
        ASSERT_TRUE( GetStatus( world, status ) );
        ASSERT_TRUE( StatusValue( status, "svc", "state" ) == "unavailable" );
        ASSERT_TRUE( StatusValue( status, "svc", "available" ) == "false" );
        ASSERT_TRUE( StatusValue( status, "svc", "installedSequence" ) == "1" );
        ASSERT_TRUE( StatusValue( status, "svc", "lastError" ).HasSubstr( "cannot be mounted" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a target that another depends on stops after it and starts before it" )
    try
    {
        CServiceWorld world( "Dependencies" );
        SConfigSpec spec;
        STargetSpec base;
        base.id = "base";
        base.product = "gup-base";
        base.serviceName = "svc-base";
        STargetSpec app;
        app.id = "app";
        app.product = "gup-app";
        app.serviceName = "svc-app";
        app.dependsOn.push_back( "base" );
        // the dependent first in the settings: the order is the coordinator's, not the file's
        spec.targets.push_back( app );
        spec.targets.push_back( base );
        ASSERT_TRUE( world.IsReady() && world.AddService( "svc-base", true ) && world.AddService( "svc-app", true ) );
        ASSERT_TRUE( world.Publish( "gup-base", 1 ) && world.Publish( "gup-app", 1 ) && world.WriteConfig( spec ) );

        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "all", run ) );
        ASSERT_TRUE( world.HasInstalledRelease( "base", "gup-base", 1 ) && world.HasInstalledRelease( "app", "gup-app", 1 ) );
        ASSERT_TRUE( world.IsServiceRunning( "svc-base" ) && world.IsServiceRunning( "svc-app" ) );

        world.ClearControlCalls();
        ASSERT_TRUE( world.Publish( "gup-base", 2 ) );
        ASSERT_TRUE( 0 == world.Run( "update", "base", run ) && run.Has( "update base: installed sequence 2" ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:svc-app,stop:svc-base,start:svc-base,start:svc-app" );
        ASSERT_TRUE( world.HasInstalledRelease( "base", "gup-base", 2 ) && world.HasInstalledRelease( "app", "gup-app", 1 ) );

        // the status lists the targets in the start order
        CORE::CDataNode status;
        ASSERT_TRUE( GetStatus( world, status ) );
        const CORE::CDataNode* targets = status.FindChild( "targets" );
        ASSERT_TRUE( GUCEF_NULL != targets && 2 == targets->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( (*targets->ConstBegin())->GetAttributeValueOrChildValueByName( "id" ).AsString() == "base" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformServiceVerbsTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService verb TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "ServiceVerbs" );

    if ( FindTool().IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "GUPPatchingService: the tool is built beside the test application" )
            ASSERT_TRUE( false );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }
    PerformUsageTests();

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    // the fake systemctl is a POSIX shell script; on Windows the service control manager is not faked
    PerformUpdateTests();
    #endif
}

/*-------------------------------------------------------------------------*/
