/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
 *  implementations for standardized protocols.
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#define GUCEF_TESTFW_IMPL

#include <string.h>

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_COM_H
#include "gucefCOM.h"
#define GUCEF_COM_H
#endif /* GUCEF_COM_H ? */

#ifndef GUCEF_WEB_H
#include "gucefWEB.h"
#define GUCEF_WEB_H
#endif /* GUCEF_WEB_H ? */

#ifndef TESTCODE_CHTTPCLIENT_H
#include "TestCode_CHTTPClient.h"
#define TESTCODE_CHTTPCLIENT_H
#endif /* TESTCODE_CHTTPCLIENT_H ? */

#ifndef TESTCODE_CHTTPSERVER_H
#include "TestCode_CHTTPServer.h"
#define TESTCODE_CHTTPSERVER_H
#endif /* TESTCODE_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTWEBSOCKETCODEC_H
#include "TestWebSocketCodec.h"
#define GUCEF_WEB_TESTAPP_TESTWEBSOCKETCODEC_H
#endif /* GUCEF_WEB_TESTAPP_TESTWEBSOCKETCODEC_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTWEBSOCKET_H
#include "TestWebSocket.h"
#define GUCEF_WEB_TESTAPP_TESTWEBSOCKET_H
#endif /* GUCEF_WEB_TESTAPP_TESTWEBSOCKET_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTJSONRPCWEBSOCKET_H
#include "TestJsonRpcWebSocket.h"
#define GUCEF_WEB_TESTAPP_TESTJSONRPCWEBSOCKET_H
#endif /* GUCEF_WEB_TESTAPP_TESTJSONRPCWEBSOCKET_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTCHROMEDEVTOOLS_H
#include "TestChromeDevTools.h"
#define GUCEF_WEB_TESTAPP_TESTCHROMEDEVTOOLS_H
#endif /* GUCEF_WEB_TESTAPP_TESTCHROMEDEVTOOLS_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTSITEDISCOVERY_H
#include "TestSiteDiscovery.h"
#define GUCEF_WEB_TESTAPP_TESTSITEDISCOVERY_H
#endif /* GUCEF_WEB_TESTAPP_TESTSITEDISCOVERY_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTBROWSERAUTOMATION_H
#include "TestBrowserAutomation.h"
#define GUCEF_WEB_TESTAPP_TESTBROWSERAUTOMATION_H
#endif /* GUCEF_WEB_TESTAPP_TESTBROWSERAUTOMATION_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTREALBROWSER_H
#include "TestRealBrowser.h"
#define GUCEF_WEB_TESTAPP_TESTREALBROWSER_H
#endif /* GUCEF_WEB_TESTAPP_TESTREALBROWSER_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTWRITEREQUESTGUARD_H
#include "TestWriteRequestGuard.h"
#define GUCEF_WEB_TESTAPP_TESTWRITEREQUESTGUARD_H
#endif /* GUCEF_WEB_TESTAPP_TESTWRITEREQUESTGUARD_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPCLIENT_H
#include "TestHttpClient.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPCLIENT_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPCLIENT_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPHEADERPARSING_H
#include "TestHttpHeaderParsing.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPHEADERPARSING_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPHEADERPARSING_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPLOGREDACTION_H
#include "TestHttpLogRedaction.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPLOGREDACTION_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPLOGREDACTION_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPREDACTION_H
#include "TestHttpRedaction.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPREDACTION_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPREDACTION_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPSERVERBIND_H
#include "TestHttpServerBind.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPSERVERBIND_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPSERVERBIND_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPSERVERBODY_H
#include "TestHttpServerBody.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPSERVERBODY_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPSERVERBODY_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPRESPONSESIZES_H
#include "TestHttpResponseSizes.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPRESPONSESIZES_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPRESPONSESIZES_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTMCPSTREAMABLEHTTP_H
#include "TestMcpStreamableHttp.h"
#define GUCEF_WEB_TESTAPP_TESTMCPSTREAMABLEHTTP_H
#endif /* GUCEF_WEB_TESTAPP_TESTMCPSTREAMABLEHTTP_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H
#include "TestMcpBearerSet.h"
#define GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H
#endif /* GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H
#include "TestMcpClientHttp.h"
#define GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H
#endif /* GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H ? */

#ifndef GUCEF_WEB_TESTIRCWEBSOCKET_H
#include "TestIrcWebSocket.h"
#define GUCEF_WEB_TESTIRCWEBSOCKET_H
#endif /* GUCEF_WEB_TESTIRCWEBSOCKET_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTSERVICEHEALTHHTTPENDPOINTS_H
#include "TestServiceHealthHttpEndpoints.h"
#define GUCEF_WEB_TESTAPP_TESTSERVICEHEALTHHTTPENDPOINTS_H
#endif /* GUCEF_WEB_TESTAPP_TESTSERVICEHEALTHHTTPENDPOINTS_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTWEBLOGINSCRIPT_H
#include "TestWebLoginScript.h"
#define GUCEF_WEB_TESTAPP_TESTWEBLOGINSCRIPT_H
#endif /* GUCEF_WEB_TESTAPP_TESTWEBLOGINSCRIPT_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTREACTFLIGHTPAYLOAD_H
#include "TestReactFlightPayload.h"
#define GUCEF_WEB_TESTAPP_TESTREACTFLIGHTPAYLOAD_H
#endif /* GUCEF_WEB_TESTAPP_TESTREACTFLIGHTPAYLOAD_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTWEBRTC_H
#include "TestWebRtc.h"
#define GUCEF_WEB_TESTAPP_TESTWEBRTC_H
#endif /* GUCEF_WEB_TESTAPP_TESTWEBRTC_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTMLTEXTEXTRACTOR_H
#include "TestHtmlTextExtractor.h"
#define GUCEF_WEB_TESTAPP_TESTHTMLTEXTEXTRACTOR_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTMLTEXTEXTRACTOR_H ? */

#ifndef GUCEF_WEBVIEWTEST_TESTWEBVIEWSUITES_H
#include "TestWebViewSuites.h"
#define GUCEF_WEBVIEWTEST_TESTWEBVIEWSUITES_H
#endif /* GUCEF_WEBVIEWTEST_TESTWEBVIEWSUITES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      PROTOTYPES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the multipart form building and event stream reading tests, which have no header of their own */
void PerformHttpFormAndEventsTests( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The original interactive scenarios: a HTTP client GET against a public site and a HTTP server which
 *  keeps running on a port for use with browsers and other tools. Not part of the automated test run,
 *  start the application with -manual to use them.
 */
static int
RunManualTests( int argc, char** argv )
{GUCEF_TRACE;

    using namespace GUCEF;

    SetupHTTPClientTest();
    RunHTTPServerTest( argc, argv );
    return 1;
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin from the directory of the test app, the debug or release build of it; an absent plugin is no failure */
static bool
LoadTestPlugin( const char* moduleName, const char* pluginGroup )
{GUCEF_TRACE;

    GUCEF::CORE::CString release = GUCEF::CORE::CString( "$MODULEDIR$/" ) + moduleName;
    GUCEF::CORE::CString debug = release + "_d";
    #ifdef GUCEF_DEBUG_MODE
    const GUCEF::CORE::CString& first = debug;
    const GUCEF::CORE::CString& second = release;
    #else
    const GUCEF::CORE::CString& first = release;
    const GUCEF::CORE::CString& second = debug;
    #endif
    GUCEF::CORE::CPluginControl& pluginControl = GUCEF::CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, pluginGroup, true ) || pluginControl.AddPluginFromDir( second, pluginGroup, true );
}

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        for ( int i=1; i<argc; ++i )
        {
            if ( 0 == strcmp( argv[ i ], "-manual" ) )
                return RunManualTests( argc, argv );
        }

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefWEB_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the module, as every application using gucefWEB has to do
        WEB::CWebGlobal::Instance();

        GUCEF_TESTFW_INIT( "gucefWEB_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        PerformWebSocketCodecTests();
        PerformWebSocketTests();
        PerformJsonRpcWebSocketTests();
        PerformChromeDevToolsTests();
        PerformSiteDiscoveryTests();
        PerformBrowserAutomationTests();
        PerformWriteRequestGuardTests();
        PerformRealBrowserTests();
        PerformHttpRedactionTests();
        PerformHttpLogRedactionTests();
        PerformHttpClientTests();
        PerformHttpServerBindTests();
        PerformHttpServerBodyTests();
        PerformHttpResponseSizeTests();
        PerformMcpStreamableHttpTests();
        PerformMcpBearerSetTests();
        PerformMcpClientHttpTests();
        PerformHttpHeaderParsingTests();
        PerformIrcWebSocketTests();
        PerformServiceHealthHttpEndpointsTests();
        PerformWebLoginScriptTests();
        PerformReactFlightPayloadTests();
        PerformHtmlTextExtractorTests();
        PerformWebRtcTests();
        PerformWebRtcSendTests();
        PerformHttpFormAndEventsTests();

        // the web views: the engines of the bootstrap of a real application, each allowed to be absent
        WEB::CWebViewGlobal::Instance()->SetApplicationName( "gucefWEB_TestApp" );
        if ( !LoadTestPlugin( "webviewpluginNULL", "webview" ) )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "gucefWEB_TestApp: the plugin webviewpluginNULL is not there, its web view engine is skipped" );
        PerformWebViewTypeTests();
        PerformWebViewFrameExchangeTests();
        PerformWebViewEngineHostTests();
        PerformWebViewConformanceTests();
        WEB::CWebViewGlobal::Instance()->Shutdown();

        // The threads of the pools end here, not at the end of the process: what a TLS library keeps per thread is released when they do
        CORE::CCoreGlobal::Instance()->GetTaskManager().RequestAllThreadsToStop( true, false, 5000 );

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefWEB_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
