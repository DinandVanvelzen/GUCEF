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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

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

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#include "TestGupFixture.h"
#include "TestServiceResident.h"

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

/** Ends a child that is still running when the test leaves its scope, so a failed assertion leaves no process behind */
class CChildGuard
{
    public:
    explicit CChildGuard( CORE::CProcess& child ) : m_child( child ) {}
    ~CChildGuard() { if ( m_child.IsRunning() ) m_child.Terminate( false ); }
    private:
    CChildGuard( const CChildGuard& );
    CChildGuard& operator=( const CChildGuard& );
    CORE::CProcess& m_child;
};

/*-------------------------------------------------------------------------*/

/** A port of the loopback interface that was free a moment ago */
UInt16
FindFreePort( void )
{
    WEB::CHttpServerSettings settings;
    settings.bindAddress = "127.0.0.1";
    WEB::CHTTPServer server( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, &settings );
    if ( !server.ListenOnPort( 0 ) )
        return 0;
    const UInt16 port = server.GetBoundPort();
    server.Close();
    return port;
}

/*-------------------------------------------------------------------------*/

/** The status of a GET of the URL, 0 without an answer */
Int32
HttpStatus( const CORE::CString& url, CORE::CString* body = GUCEF_NULL )
{
    WEB::CHTTPClient client;
    WEB::CHttpRequestData request;
    if ( !request.SetUrl( url ) )
        return 0;
    request.requestType = "GET";
    WEB::CHttpClientRequestOptions options = client.GetDefaultOptions();
    options.connectTimeoutInMs = 3000;
    options.totalTimeoutInMs = 5000;
    WEB::CHttpResponseData response;
    if ( !client.Execute( request, options, response ) )
        return 0;
    if ( GUCEF_NULL != body )
        body->Set( (const char*) response.content.GetConstBufferPtr(), response.content.GetDataSize() );
    return response.statusCode;
}

/*-------------------------------------------------------------------------*/

/** Waits until the install of the target holds the release, the child still running; false at the time out */
bool
WaitForRelease( CServiceWorld& world, CORE::CProcess& child, UInt64 sequence, UInt32 timeoutMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( ReadTextFile( world.GetInstalledFile( "svc", "data/config.txt" ) ) == CServiceWorld::ConfigTextOf( Product, sequence ) )
            return world.HasInstalledRelease( "svc", Product, sequence );
        if ( !child.IsRunning() )
            return false;
        MT::PrecisionDelay( 50 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Waits until the fake systemctl got exactly these stops and starts: the files of a release are in place before its service starts */
bool
WaitForControlCalls( CServiceWorld& world, const CORE::CString& expected, UInt32 timeoutMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( world.GetControlCalls() == expected )
            return true;
        MT::PrecisionDelay( 20 );
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: the calls of the fake systemctl are \"" << world.GetControlCalls() << "\", not \"" << expected << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** Waits until the status of the URL is the one given; false at the time out */
bool
WaitForHttpStatus( const CORE::CString& url, Int32 expected, UInt32 timeoutMs, CORE::CString* body = GUCEF_NULL )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( expected == HttpStatus( url, body ) )
            return true;
        MT::PrecisionDelay( 50 );
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformServiceResidentTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService resident TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "ServiceResident" );

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: the resident service updates at its start and on a newer release, answers its health, and stops on SIGTERM" )
    try
    {
        CServiceWorld world( "Resident" );
        SConfigSpec spec;
        STargetSpec target;
        target.id = "svc";
        target.product = Product;
        target.serviceName = "gup-svc";
        target.updateOnStart = true;
        spec.targets.push_back( target );
        spec.refreshIntervalMs = 300;
        spec.healthHttp = true;
        spec.healthPort = FindFreePort();
        ASSERT_TRUE( 0 != spec.healthPort );

        // release 1 installed by a verb, release 2 published before the service starts
        SToolRun run;
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) && world.Publish( Product, 1 ) && world.WriteConfig( spec ) );
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.Publish( Product, 2 ) );
        world.ClearControlCalls();

        // the service, quiet: its log goes to its file
        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess::TStringVector arguments = world.Arguments( "" );
        arguments.push_back( "--console" );
        CORE::CProcess child;
        ASSERT_TRUE( child.Launch( FindTool(), arguments, CORE::CString(), environment ) );
        CChildGuard guard( child );

        // updateOnStart: release 2 without being asked
        ASSERT_TRUE( WaitForRelease( world, child, 2, 60000 ) );
        ASSERT_TRUE( WaitForControlCalls( world, "stop:gup-svc,start:gup-svc", 10000 ) );

        // the health endpoints on the loopback interface
        const CORE::CString base = "http://127.0.0.1:" + CORE::ToString( (UInt32) spec.healthPort );
        CORE::CString body;
        ASSERT_TRUE( WaitForHttpStatus( base + "/health/live", 200, 10000 ) );
        ASSERT_TRUE( WaitForHttpStatus( base + "/health/ready", 200, 10000, &body ) );
        ASSERT_TRUE( body.HasSubstr( "\"name\":\"recovery\"" ) >= 0 && body.HasSubstr( "\"name\":\"target:svc\"" ) >= 0 );
        ASSERT_TRUE( 200 == HttpStatus( base + "/health/started" ) );
        ASSERT_TRUE( 200 == HttpStatus( base + "/info", &body ) && body.HasSubstr( "GUPPatchingService" ) >= 0 );

        // a release published while it runs: the refresh of the repository notices it
        world.ClearControlCalls();
        ASSERT_TRUE( world.Publish( Product, 3 ) );
        ASSERT_TRUE( WaitForRelease( world, child, 3, 60000 ) );
        ASSERT_TRUE( WaitForControlCalls( world, "stop:gup-svc,start:gup-svc", 10000 ) );
        ASSERT_TRUE( world.IsServiceRunning( "gup-svc" ) );

        // SIGTERM: an orderly stop, exit code 0, nothing half done left behind
        ASSERT_TRUE( CORE::RequestProcessGracefulStop( (CORE::TProcessId) child.GetProcessId() ) );
        Int32 exitCode = -1;
        ASSERT_TRUE( child.WaitForExit( 60000, exitCode ) );
        ASSERT_TRUE( 0 == exitCode );
        const CORE::CString patchDir = CORE::CombinePath( world.GetInstallDir( "svc" ), ".patch" );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( patchDir, "journal.json" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( patchDir, "journal.progress.json" ) ) );
        ASSERT_FALSE( HasFileEndingWith( world.GetInstallDir( "svc" ), ".part" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 3 ) );
        // the health endpoints are gone with it
        ASSERT_TRUE( 0 == HttpStatus( base + "/health/live" ) );

        // and status agrees
        CORE::CDataNode status;
        ASSERT_TRUE( 0 == world.Run( "status", CORE::CString::Empty, run ) && ParseJsonOutput( run.output, status ) );
        const CORE::CDataNode* svc = FindStatusTarget( status, "svc" );
        ASSERT_TRUE( GUCEF_NULL != svc && svc->GetAttributeValueOrChildValueByName( "installedSequence" ).AsString() == "3" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a resident service whose repository is away starts degraded and updates once it comes" )
    try
    {
        CServiceWorld world( "ResidentOffline" );
        SConfigSpec spec;
        STargetSpec target;
        target.id = "svc";
        target.product = Product;
        target.serviceName = "gup-svc";
        target.updateOnStart = true;
        spec.targets.push_back( target );
        spec.retryInitialMs = 200;
        spec.healthHttp = true;
        spec.healthPort = FindFreePort();
        ASSERT_TRUE( 0 != spec.healthPort );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) && world.WriteConfig( spec ) );

        // nothing is published: the pointer is not there, so the repository cannot be mounted
        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess::TStringVector arguments = world.Arguments( "" );
        arguments.push_back( "--console" );
        CORE::CProcess child;
        ASSERT_TRUE( child.Launch( FindTool(), arguments, CORE::CString(), environment ) );
        CChildGuard guard( child );

        // ready, degraded: the target check warns
        const CORE::CString base = "http://127.0.0.1:" + CORE::ToString( (UInt32) spec.healthPort );
        CORE::CString body;
        ASSERT_TRUE( WaitForHttpStatus( base + "/health/ready", 200, 10000, &body ) );
        ASSERT_TRUE( body.HasSubstr( "\"status\":\"warn\"" ) >= 0 && body.HasSubstr( "unavailable" ) >= 0 );

        // the release comes: the retry mounts the repository and the target is updated
        ASSERT_TRUE( world.Publish( Product, 1 ) );
        ASSERT_TRUE( WaitForRelease( world, child, 1, 60000 ) );
        ASSERT_TRUE( WaitForHttpStatus( base + "/health/ready", 200, 10000, &body ) );
        const UInt64 start = MT::PrecisionTickCount();
        while ( body.HasSubstr( "\"status\":\"warn\"" ) >= 0 && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 10000 )
        {
            MT::PrecisionDelay( 100 );
            HttpStatus( base + "/health/ready", &body );
        }
        ASSERT_TRUE( body.HasSubstr( "\"status\":\"pass\"" ) >= 0 );

        ASSERT_TRUE( CORE::RequestProcessGracefulStop( (CORE::TProcessId) child.GetProcessId() ) );
        Int32 exitCode = -1;
        ASSERT_TRUE( child.WaitForExit( 60000, exitCode ) && 0 == exitCode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

/*-------------------------------------------------------------------------*/
