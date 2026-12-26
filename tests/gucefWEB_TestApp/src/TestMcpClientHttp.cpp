/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpClientTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_TLS_SERVER_H
#include "gucef_test_tls_server.h"
#define GUCEF_TEST_TLS_SERVER_H
#endif /* GUCEF_TEST_TLS_SERVER_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_WEB_TESTAPP_TESTHTTPRAWCLIENT_H
#include "TestHttpRawClient.h"
#define GUCEF_WEB_TESTAPP_TESTHTTPRAWCLIENT_H
#endif /* GUCEF_WEB_TESTAPP_TESTHTTPRAWCLIENT_H ? */

#ifndef GUCEF_COM_TESTAPP_TESTMCPSUPPORT_H
#include "../../gucefCOM_TestApp/include/TestMcpSupport.h"
#define GUCEF_COM_TESTAPP_TESTMCPSUPPORT_H
#endif /* GUCEF_COM_TESTAPP_TESTMCPSUPPORT_H ? */

#ifndef GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H
#include "../../gucefCOM_TestApp/include/TestMcpClientFixtures.h"
#define GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H
#endif /* GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H ? */

#include "TestMcpClientHttp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* McpClientHttpToken = "mcp-client-http-token-0815";
const char* McpClientHttpWrongToken = "mcp-client-wrong-token-0916";

/*-------------------------------------------------------------------------*/

/** An MCP server with the Streamable HTTP transport on the application's pulse generator, which the test thread pumps */
class CHttpClientRig
{
    public:

    COM::CMcpServer* server;
    COM::CIMcpTransportPtr transportPtr;
    WEB::CMcpStreamableHttpTransport* transport;
    CMcpTestTool* count;
    McpClientTest::CJobFixture jobs;

    CHttpClientRig( void )
        : server( GUCEF_NULL )
        , transportPtr()
        , transport( GUCEF_NULL )
        , count( GUCEF_NULL )
        , jobs()
    {}

    ~CHttpClientRig()
    {
        jobs.Stop();
        if ( GUCEF_NULL != server )
        {
            server->Stop( false );
            TestHttpPumpFor( 20 );
            GUCEF_DELETE server;
            server = GUCEF_NULL;
        }
    }

    bool Start( const WEB::CMcpHttpTransportSettings* settings = GUCEF_NULL, const char* jobHostName = GUCEF_NULL )
    {
        server = GUCEF_NEW COM::CMcpServer();
        COM::CMcpImplementationInfo info;
        info.name = "client-test-server";
        info.version = "1.0";
        server->SetServerInfo( info );

        CORE::CString error;
        server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CMcpTestTool( "echo", CMcpTestTool::ECHO ) ), error );
        count = GUCEF_NEW CMcpTestTool( "count", CMcpTestTool::COUNT, COM::MCP_EXECUTION_THREAD_POOL );
        count->stepMs = 10;
        server->GetToolRegistry().Register( COM::CIMcpToolPtr( count ), error );
        server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW McpClientTest::CFailTool() ), error );
        server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW McpClientTest::CHeaderParamTool() ), error );

        transportPtr = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
        if ( transportPtr.IsNULL() )
            return false;
        transport = static_cast< WEB::CMcpStreamableHttpTransport* >( transportPtr.GetPointerAlways() );
        if ( GUCEF_NULL != settings )
            transport->SetSettings( *settings );
        WEB::CIMcpHttpAuthenticatorPtr authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
        WEB::CMcpStaticBearerAuthenticator* bearer = static_cast< WEB::CMcpStaticBearerAuthenticator* >( authenticator.GetPointerAlways() );
        bearer->SetToken( McpClientHttpToken );
        bearer->SetTokenLabel( "client" );
        transport->SetAuthenticator( authenticator );
        server->AddTransport( transportPtr );
        if ( !server->Start() || !transport->IsActive() )
            return false;
        if ( GUCEF_NULL != jobHostName )
            return jobs.Start( *server, CORE::CCoreGlobal::Instance()->GetPulseGenerator(), jobHostName, 50 );
        return true;
    }

    CORE::CString Url( const char* scheme = "http", const char* host = "127.0.0.1" ) const
    {
        return CORE::CString( scheme ) + "://" + host + ":" + CORE::ToString( (UInt32) transport->GetBoundPort() ) + "/mcp";
    }
};

/*-------------------------------------------------------------------------*/

/** Wraps the HTTP client transport and keeps the media type of the last response */
class CRecordingTransport : public COM::CIMcpClientTransport
{
    public:

    CRecordingTransport( void ) : COM::CIMcpClientTransport(), inner(), m_lock(), m_lastContentType() {}

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE { return inner.GetTransportName(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CRecordingTransport";
        return name;
    }

    virtual bool Configure( const COM::CMcpClientSettings& settings, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        return inner.Configure( settings, problem );
    }

    virtual bool SendRequest( const SRequest& request, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        const bool answered = inner.SendRequest( request, response );
        MT::CScopeMutex lock( m_lock );
        m_lastContentType = response.contentType;
        return answered;
    }

    CORE::CString GetLastContentType( void )
    {
        MT::CScopeMutex lock( m_lock );
        return m_lastContentType;
    }

    WEB::CMcpStreamableHttpClientTransport inner;

    private:

    MT::CMutex m_lock;
    CORE::CString m_lastContentType;
};

/*-------------------------------------------------------------------------*/

bool
WriteClientTokenFile( const CORE::CString& path, const char* token )
{
    CORE::DeleteFile( path );
    CORE::CString problem;
    const CORE::CString content = CORE::CString( token ) + "\n";
    return CORE::CreateOwnerOnlyFile( path, content.C_String(), content.ByteSize() - 1, problem );
}

/*-------------------------------------------------------------------------*/

/** The token file of the tests, with the token of the server */
CORE::CString
ClientTokenFile( const char* token = McpClientHttpToken )
{
    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefWEB_TestApp_McpClientHttp" );
    CORE::CreateDirs( dir );
    const CORE::CString path = CORE::CombinePath( dir, "caller.token" );
    WriteClientTokenFile( path, token );
    return path;
}

/*-------------------------------------------------------------------------*/

COM::CMcpClientSettings
ClientSettings( const CORE::CString& url, const CORE::CString& tokenFile )
{
    COM::CMcpClientSettings settings;
    settings.url = url;
    settings.tokenFile = tokenFile;
    settings.connectTimeoutMs = 5000;
    settings.requestTimeoutMs = 10000;
    settings.threadPoolName = "test.mcpclient.http";
    return settings;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
Arguments( const char* json )
{
    CORE::CDataNode node;
    McpTestParse( json, node );
    return node;
}

/*-------------------------------------------------------------------------*/

/** The server runs on the thread that waits here: the client calls go to the pool, and the test pumps meanwhile */
bool
Await( const CORE::CFutureResult& future, COM::CMcpClientToolResult& result, CORE::CDataNode* tools = GUCEF_NULL, UInt32 timeoutMs = 20000 )
{
    for ( UInt32 waited=0; waited<timeoutMs && !future.IsReady(); ++waited )
        TestHttpPumpFor( 1 );
    if ( !COM::CMcpClient::TryGetAsyncResult( future, result, tools ) )
    {
        result.SetError( COM::MCPCLIENT_ERROR_PROTOCOL, "the call did not end in time" );
        return false;
    }
    return true;
}

bool
CallTool( COM::CMcpClientPtr& client, const CORE::CString& name, const char* argumentsJson, COM::CMcpClientToolResult& result )
{
    return Await( client->CallToolAsync( name, Arguments( argumentsJson ) ), result ) && result.IsSuccess();
}

bool
ListTools( COM::CMcpClientPtr& client, CORE::CDataNode& tools, COM::CMcpClientToolResult& result )
{
    return Await( client->ListToolsAsync(), result, &tools ) && result.IsSuccess();
}

bool
WaitForTaskStatus( COM::CMcpClientPtr& client, const CORE::CString& taskId, const CORE::CString& status, COM::CMcpClientToolResult& result )
{
    for ( UInt32 attempt=0; attempt<400; ++attempt )
    {
        if ( Await( client->GetTaskAsync( taskId ), result ) && result.IsSuccess() && result.taskStatus == status )
            return true;
        TestHttpPumpFor( 25 );
    }
    return false;
}

}

/*-------------------------------------------------------------------------*/

void
PerformMcpClientHttpTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING MCP CLIENT HTTP TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "McpClientHttp" );

    if ( !McpTestJsonAvailable() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MCP CLIENT HTTP TESTS skipped: the json codec is not available" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: gucefWEB registers streamable-http as a client transport; header values, event streams and the plain HTTP rule" )
        try
        {
            COM::CIMcpClientTransportPtr made = COM::CComGlobal::Instance()->GetMcpClientTransportFactory().Create( COM::CIMcpClientTransport::StreamableHttpTransportName );
            ASSERT_FALSE( made.IsNULL() );
            ASSERT_TRUE( !made.IsNULL() && "streamable-http" == made->GetTransportName() );

            ASSERT_TRUE( "plain value" == WEB::CMcpStreamableHttpClientTransport::EncodeHeaderValue( "plain value" ) );
            ASSERT_TRUE( "=?base64?WsO8cmljaA==?=" == WEB::CMcpStreamableHttpClientTransport::EncodeHeaderValue( "Z\xC3\xBCrich" ) );
            ASSERT_TRUE( 0 == WEB::CMcpStreamableHttpClientTransport::EncodeHeaderValue( " padded" ).HasSubstr( "=?base64?" ) );
            ASSERT_TRUE( 0 == WEB::CMcpStreamableHttpClientTransport::EncodeHeaderValue( "=?base64?abc?=" ).HasSubstr( "=?base64?" ) );
            ASSERT_TRUE( "=?base64?YWJj?=" != WEB::CMcpStreamableHttpClientTransport::EncodeHeaderValue( "=?base64?abc?=" ) );

            const char stream[] = ": keep-alive\n\nevent: message\ndata: {\"jsonrpc\":\"2.0\",\"method\":\"notifications/progress\",\"params\":{\"progress\":1}}\n\n"
                                  "data: {\"jsonrpc\":\"2.0\",\"id\":6,\"result\":{}}\n\ndata: {\"jsonrpc\":\"2.0\",\"id\":7,\"result\":{\"a\":1}}";
            CORE::CString message;
            ASSERT_TRUE( WEB::CMcpStreamableHttpClientTransport::FindResponseInEventStream( stream, (UInt32) sizeof( stream ) - 1, "7", 4096, message ) );
            ASSERT_TRUE( "{\"jsonrpc\":\"2.0\",\"id\":7,\"result\":{\"a\":1}}" == message );
            ASSERT_FALSE( WEB::CMcpStreamableHttpClientTransport::FindResponseInEventStream( stream, (UInt32) sizeof( stream ) - 1, "8", 4096, message ) );

            COM::CMcpClientSettings settings = ClientSettings( "http://192.0.2.10:8080/mcp", CORE::CString::Empty );
            CORE::CString problem;
            WEB::CMcpStreamableHttpClientTransport transport;
            ASSERT_FALSE( transport.Configure( settings, problem ) );
            settings.url = "http://localhost:8080/mcp";
            ASSERT_TRUE( transport.Configure( settings, problem ) );
            settings.url = "https://192.0.2.10:8443/mcp";
            ASSERT_TRUE( transport.Configure( settings, problem ) );

            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_FALSE( client->SetSettings( ClientSettings( "http://192.0.2.10:8080/mcp", CORE::CString::Empty ) ) );
            ASSERT_TRUE( client->SetSettings( ClientSettings( "http://127.0.0.1:8080/mcp", CORE::CString::Empty ) ) );
            ASSERT_TRUE( !client->GetTransport().IsNULL() && "streamable-http" == client->GetTransport()->GetTransportName() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: over plain HTTP on loopback: tools/list, tools/call, a tool error, Mcp-Param headers the server checks" )
        try
        {
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start() );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( rig.Url(), ClientTokenFile() ) ) );

            // the tool with header parameters first, before the tools are known: the server asks for the headers
            // and the client learns them from tools/list; a value that is no plain ASCII goes base64 encoded
            COM::CMcpClientToolResult looked;
            ASSERT_TRUE( CallTool( client, "lookup", "{\"region\":\"Z\xC3\xBCrich\",\"limit\":7,\"dry\":false,\"query\":\"q\"}", looked ) );
            ASSERT_TRUE( "region Z\xC3\xBCrich limit 7" == looked.text );

            CORE::CDataNode tools;
            COM::CMcpClientToolResult listed;
            ASSERT_TRUE( ListTools( client, tools, listed ) );
            ASSERT_TRUE( 4 == McpTestChildCount( &tools ) && 200 == listed.httpStatus );

            COM::CMcpClientToolResult echoed;
            ASSERT_TRUE( CallTool( client, "echo", "{\"text\":\"over http\"}", echoed ) );
            ASSERT_TRUE( "echo: over http" == echoed.text && COM::MCPCLIENT_ERROR_NONE == echoed.errorClass );

            COM::CMcpClientToolResult failed;
            ASSERT_TRUE( CallTool( client, "fail", "{\"text\":\"no luck\"}", failed ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_TOOL == failed.errorClass && failed.isError && "no luck" == failed.text );

            COM::CMcpClientToolResult unknown;
            ASSERT_FALSE( CallTool( client, "no_such_tool", "{}", unknown ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == unknown.errorClass );
            ASSERT_TRUE( 0 == client->GetPendingCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: a server that has the handshake only is used through it, over HTTP" )
        try
        {
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start() );
            COM::CMcpServerSettings serverSettings = rig.server->GetSettings();
            serverSettings.m_protocolRevisions[ "2026-07-28" ] = false;
            ASSERT_TRUE( rig.server->SetSettings( serverSettings ) );

            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( rig.Url(), ClientTokenFile() ) ) );
            CORE::CDataNode tools;
            COM::CMcpClientToolResult result;
            ASSERT_TRUE( ListTools( client, tools, result ) );
            ASSERT_TRUE( "2025-11-25" == client->GetProtocolVersion() );
            ASSERT_TRUE( tools.ConstBegin() != tools.ConstEnd() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: a task over HTTP: working, then completed through tasks/get; a second one cancelled" )
        try
        {
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start( GUCEF_NULL, "mcpclient-http-tasks" ) );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( rig.Url(), ClientTokenFile() ) ) );
            McpClientTest::JobRelease().Store( 0 );

            COM::CMcpClientToolResult started;
            ASSERT_TRUE( CallTool( client, "start_job", "{\"steps\":3,\"gated\":true}", started ) );
            ASSERT_TRUE( started.isTask && "working" == started.taskStatus && 22 == started.taskId.Length() && 50 == started.pollIntervalMs );

            COM::CMcpClientToolResult polled;
            ASSERT_TRUE( Await( client->GetTaskAsync( started.taskId ), polled ) && polled.IsSuccess() );
            ASSERT_TRUE( "working" == polled.taskStatus );

            McpClientTest::JobRelease().Store( 100000 );
            COM::CMcpClientToolResult completed;
            ASSERT_TRUE( WaitForTaskStatus( client, started.taskId, "completed", completed ) );
            ASSERT_TRUE( completed.hasToolResult && !completed.isError && completed.hasStructuredContent );

            McpClientTest::JobRelease().Store( 0 );
            COM::CMcpClientToolResult second;
            ASSERT_TRUE( CallTool( client, "start_job", "{\"steps\":3,\"gated\":true}", second ) );
            ASSERT_TRUE( second.isTask && "working" == second.taskStatus );
            COM::CMcpClientToolResult cancel;
            ASSERT_TRUE( Await( client->CancelTaskAsync( second.taskId ), cancel ) && COM::MCPCLIENT_ERROR_NONE == cancel.errorClass );
            COM::CMcpClientToolResult cancelled;
            ASSERT_TRUE( WaitForTaskStatus( client, second.taskId, "cancelled", cancelled ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: a wrong token is an auth error (401), a new token file is picked up, no token reaches the log" )
        try
        {
            TESTFW::CLogTextCapture capture;
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start() );
            const CORE::CString tokenFile = ClientTokenFile( McpClientHttpWrongToken );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( rig.Url(), tokenFile ) ) );

            COM::CMcpClientToolResult refused;
            ASSERT_FALSE( CallTool( client, "echo", "{\"text\":\"a\"}", refused ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == refused.errorClass && 401 == refused.httpStatus && !refused.IsTransient() );

            ASSERT_TRUE( WriteClientTokenFile( tokenFile, McpClientHttpToken ) );
            COM::CMcpClientToolResult accepted;
            ASSERT_TRUE( CallTool( client, "echo", "{\"text\":\"b\"}", accepted ) );
            ASSERT_TRUE( "echo: b" == accepted.text );

            // no token file at all: refused before anything is sent
            CORE::DeleteFile( tokenFile );
            COM::CMcpClientToolResult missing;
            ASSERT_FALSE( CallTool( client, "echo", "{\"text\":\"c\"}", missing ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == missing.errorClass && 0 == missing.httpStatus );

            ASSERT_FALSE( capture.Contains( McpClientHttpToken ) );
            ASSERT_FALSE( capture.Contains( McpClientHttpWrongToken ) );
            ASSERT_TRUE( capture.Contains( "McpClient" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: transport errors: no server, the deadline; a response over the size limit is a protocol error" )
        try
        {
            UInt16 closedPort = 0;
            {
                CHttpClientRig gone;
                ASSERT_TRUE( gone.Start() );
                closedPort = gone.transport->GetBoundPort();
            }
            COM::CMcpClientPtr nobody = COM::CMcpClient::Create();
            ASSERT_TRUE( nobody->SetSettings( ClientSettings( "http://127.0.0.1:" + CORE::ToString( (UInt32) closedPort ) + "/mcp", ClientTokenFile() ) ) );
            COM::CMcpClientToolResult noServer;
            ASSERT_FALSE( CallTool( nobody, "echo", "{\"text\":\"a\"}", noServer ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == noServer.errorClass && noServer.IsTransient() );

            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start() );
            COM::CMcpClientSettings slowSettings = ClientSettings( rig.Url(), ClientTokenFile() );
            slowSettings.requestTimeoutMs = 300;
            COM::CMcpClientPtr impatient = COM::CMcpClient::Create();
            ASSERT_TRUE( impatient->SetSettings( slowSettings ) );
            COM::CMcpClientToolResult late;
            ASSERT_FALSE( CallTool( impatient, "count", "{\"steps\":200}", late ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == late.errorClass && late.errorMessage.HasSubstr( "timed-out" ) >= 0 );

            COM::CMcpClientSettings smallSettings = ClientSettings( rig.Url(), ClientTokenFile() );
            smallSettings.maxResponseBytes = 64;
            COM::CMcpClientPtr small = COM::CMcpClient::Create();
            ASSERT_TRUE( small->SetSettings( smallSettings ) );
            CORE::CDataNode tools;
            COM::CMcpClientToolResult tooLarge;
            ASSERT_FALSE( ListTools( small, tools, tooLarge ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == tooLarge.errorClass && tooLarge.errorMessage.HasSubstr( "too-large" ) >= 0 );
            ASSERT_TRUE( 0 == small->GetPendingCallCount() && 0 == impatient->GetPendingCallCount() );
            TestHttpPumpFor( 200 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: with progress requested the answer is an event stream, read up to the response" )
        try
        {
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start() );
            COM::CMcpClientSettings settings = ClientSettings( rig.Url(), ClientTokenFile() );
            settings.requestProgress = true;
            CRecordingTransport* recording = GUCEF_NEW CRecordingTransport();
            COM::CIMcpClientTransportPtr recordingPtr = CORE::CTSharedPtr< CRecordingTransport, MT::CMutex >( recording );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetTransport( recordingPtr ) );
            ASSERT_TRUE( client->SetSettings( settings ) );

            COM::CMcpClientToolResult counted;
            ASSERT_TRUE( CallTool( client, "count", "{\"steps\":5}", counted ) );
            ASSERT_TRUE( "counted" == counted.text );
            ASSERT_TRUE( recording->GetLastContentType().Lowercase().StartsWith( "text/event-stream" ) );

            // without progress the same call is answered with JSON
            settings.requestProgress = false;
            ASSERT_TRUE( client->SetSettings( settings ) );
            ASSERT_TRUE( CallTool( client, "count", "{\"steps\":2}", counted ) );
            ASSERT_TRUE( recording->GetLastContentType().Lowercase().StartsWith( "application/json" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "McpClientHttp: over HTTPS the pinned authority is trusted and another refused; limits and event streams hold over TLS" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !TESTFW::CTlsTestCerts::IsToolAvailable(), "the openssl command line tool is not available" );
            CORE::CString whyNoTls;
            GUCEF_TESTFW_SKIP_IF( !COMCORE::CComCoreGlobal::Instance()->GetTlsProviderRegistry().IsAnyAvailable( whyNoTls ), "this system has no TLS provider" );
            TESTFW::CTlsTestCerts certs;
            GUCEF_TESTFW_SKIP_IF( !certs.IsReady(), "the test certificates could not be made" );

            WEB::CMcpHttpTransportSettings tlsSettings;
            tlsSettings.tls.SetCertificateChainPath( certs.GetPath( "good.crt" ) );
            tlsSettings.tls.SetPrivateKeyPath( certs.GetPath( "good.key" ) );
            CHttpClientRig rig;
            ASSERT_TRUE( rig.Start( &tlsSettings, "mcpclient-https-tasks" ) );
            const CORE::CString url = rig.Url( "https", "localhost" );

            COM::CMcpClientSettings pinned = ClientSettings( url, ClientTokenFile() );
            pinned.caBundlePath = certs.GetPath( "ca.crt" );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( pinned ) );
            CORE::CDataNode tools;
            COM::CMcpClientToolResult listed;
            ASSERT_TRUE( ListTools( client, tools, listed ) );
            ASSERT_TRUE( 5 == McpTestChildCount( &tools ) );
            COM::CMcpClientToolResult echoed;
            ASSERT_TRUE( CallTool( client, "echo", "{\"text\":\"over tls\"}", echoed ) );
            ASSERT_TRUE( "echo: over tls" == echoed.text );

            // the flow of the first user: a task, polled until completed
            McpClientTest::JobRelease().Store( 100000 );
            COM::CMcpClientToolResult started;
            ASSERT_TRUE( CallTool( client, "start_job", "{\"steps\":2,\"gated\":true}", started ) );
            COM::CMcpClientToolResult completed;
            if ( started.isTask )
            {
                ASSERT_TRUE( WaitForTaskStatus( client, started.taskId, "completed", completed ) );
            }
            else
            {
                // the job ended before the call returned: the call has its result right away
                ASSERT_TRUE( started.hasToolResult && !started.isError );
            }

            // an event stream over TLS
            pinned.requestProgress = true;
            ASSERT_TRUE( client->SetSettings( pinned ) );
            COM::CMcpClientToolResult counted;
            ASSERT_TRUE( CallTool( client, "count", "{\"steps\":4}", counted ) );
            ASSERT_TRUE( "counted" == counted.text );

            // another authority: the server is not trusted
            COM::CMcpClientSettings otherCa = ClientSettings( url, ClientTokenFile() );
            otherCa.caBundlePath = certs.GetPath( "other_ca.crt" );
            COM::CMcpClientPtr untrusting = COM::CMcpClient::Create();
            ASSERT_TRUE( untrusting->SetSettings( otherCa ) );
            COM::CMcpClientToolResult refused;
            ASSERT_FALSE( CallTool( untrusting, "echo", "{\"text\":\"x\"}", refused ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == refused.errorClass && refused.errorMessage.HasSubstr( "tls" ) >= 0 );

            // the size limit over TLS
            COM::CMcpClientSettings small = pinned;
            small.maxResponseBytes = 64;
            COM::CMcpClientPtr smallClient = COM::CMcpClient::Create();
            ASSERT_TRUE( smallClient->SetSettings( small ) );
            COM::CMcpClientToolResult tooLarge;
            ASSERT_FALSE( ListTools( smallClient, tools, tooLarge ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == tooLarge.errorClass );

            // the deadline over TLS
            COM::CMcpClientSettings slow = pinned;
            slow.requestTimeoutMs = 300;
            COM::CMcpClientPtr slowClient = COM::CMcpClient::Create();
            ASSERT_TRUE( slowClient->SetSettings( slow ) );
            COM::CMcpClientToolResult late;
            ASSERT_FALSE( CallTool( slowClient, "count", "{\"steps\":200}", late ) );
            ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == late.errorClass );
            TestHttpPumpFor( 200 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    McpClientTest::UnregisterJobTypes();
}

/*-------------------------------------------------------------------------*/
