/*
 *  gucefCOM_TestApp: GUCEF test application for the COM module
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

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#include "TestMcpSupport.h"
#include "TestMcpClientFixtures.h"
#include "TestMcpClient.h"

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

const char* McpClientTestToken = "client-secret-token-4711";
const char* McpClientTestToken2 = "client-secret-token-4712";

/*-------------------------------------------------------------------------*/

/**
 *  A client transport that hands each request to the real server of a CMcpTestRig on a channel of its own, as the HTTP
 *  transport does per POST, and pumps the server until the response with the id of the request was sent. A request
 *  from another thread than the one that drives the rig (an asynchronous call on a pool) waits until the test
 *  thread serves it in Service(). Other modes stand in for what only a network can do: no connection, a timeout, an
 *  HTTP status, a body that is no response.
 */
class CRigClientTransport : public COM::CIMcpClientTransport
{
    public:

    enum EMode
    {
        MODE_SERVER         ,
        MODE_CONNECT_FAILED ,
        MODE_TIMEOUT        ,
        MODE_STATUS         ,   /**< 'status' with 'statusBody', in which %ID% is the id of the request */
        MODE_MALFORMED      ,
        MODE_WRONG_ID
    };

    CRigClientTransport( CMcpTestRig& testRig )
        : COM::CIMcpClientTransport()
        , rig( testRig )
        , mode( MODE_SERVER )
        , status( 200 )
        , statusBody()
        , requiredToken()
        , configureCount( 0 )
        , requestCount( 0 )
        , lastRequest()
        , m_lock()
        , m_pending()
        , m_driverThread( MT::GetCurrentThreadID() )
    {}

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "rig";
        return name;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CRigClientTransport";
        return name;
    }

    virtual bool Configure( const COM::CMcpClientSettings& settings, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++configureCount;
        return true;
    }

    virtual bool SendRequest( const SRequest& request, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex lock( m_lock );
            lastRequest = request;
            ++requestCount;
        }
        if ( MT::GetCurrentThreadID() == m_driverThread )
            return Serve( request, response );

        SPending pending;
        pending.request = &request;
        pending.response = &response;
        pending.done = false;
        {
            MT::CScopeMutex lock( m_lock );
            m_pending.push_back( &pending );
        }
        while ( true )
        {
            {
                MT::CScopeMutex lock( m_lock );
                if ( pending.done )
                    break;
            }
            MT::ThreadDelay( 1 );
        }
        return SEND_RESPONSE == response.outcome;
    }

    /** Serves the requests of other threads, on the thread that drives the rig */
    void Service( void )
    {
        GUCEF::vector< SPending* > pending;
        {
            MT::CScopeMutex lock( m_lock );
            pending.swap( m_pending );
        }
        for ( size_t i=0; i<pending.size(); ++i )
        {
            Serve( *pending[ i ]->request, *pending[ i ]->response );
            MT::CScopeMutex lock( m_lock );
            pending[ i ]->done = true;
        }
    }

    SRequest GetLastRequest( void )
    {
        MT::CScopeMutex lock( m_lock );
        return lastRequest;
    }

    CMcpTestRig& rig;
    EMode mode;
    Int32 status;
    CORE::CString statusBody;
    CORE::CString requiredToken;
    UInt32 configureCount;
    UInt32 requestCount;
    SRequest lastRequest;

    private:

    struct SPending
    {
        const SRequest* request;
        SResponse* response;
        bool done;
    };

    bool Serve( const SRequest& request, SResponse& response )
    {
        response.Clear();
        switch ( mode )
        {
            case MODE_CONNECT_FAILED:
            {
                response.outcome = SEND_CONNECT_FAILED;
                response.problem = "connection refused";
                return false;
            }
            case MODE_TIMEOUT:
            {
                response.outcome = SEND_TIMED_OUT;
                response.problem = "no answer in time";
                return false;
            }
            case MODE_STATUS:
            {
                response.outcome = SEND_RESPONSE;
                response.httpStatus = status;
                response.messageText = statusBody.ReplaceSubstr( "%ID%", request.requestIdText );
                return true;
            }
            case MODE_MALFORMED:
            {
                response.outcome = SEND_RESPONSE;
                response.httpStatus = 200;
                response.messageText = "{\"jsonrpc\":\"2.0\",\"id\":" + request.requestIdText + ",\"res";
                return true;
            }
            case MODE_WRONG_ID:
            {
                response.outcome = SEND_RESPONSE;
                response.httpStatus = 200;
                response.messageText = "{\"jsonrpc\":\"2.0\",\"id\":987654,\"result\":{}}";
                return true;
            }
            case MODE_SERVER:
            default:
                break;
        }

        if ( !requiredToken.IsNULLOrEmpty() && request.bearerToken != requiredToken )
        {
            response.outcome = SEND_RESPONSE;
            response.httpStatus = 401;
            return true;
        }

        CMcpTestChannel* channel = GUCEF_NEW CMcpTestChannel( COM::CMcpChannel::CHANNEL_EXCHANGE, COM::CMcpPrincipal( "test", "local:client", true ) );
        COM::CMcpChannelPtr channelPtr( channel );
        rig.server->OpenChannel( channelPtr );
        channel->ProcessIncomingMessage( request.messageText );
        bool found = false;
        for ( UInt32 waited=0; !found && waited<10000; ++waited )
        {
            for ( size_t i=0; i<channel->sent.size() && !found; ++i )
            {
                CORE::CDataNode message;
                if ( !McpTestParse( channel->sent[ i ], message ) || GUCEF_NULL != message.GetAttribute( "method" ) )
                    continue;
                if ( McpTestAttr( message, "id" ) == request.requestIdText )
                {
                    response.messageText = channel->sent[ i ];
                    found = true;
                }
            }
            if ( !found )
                rig.Pulse();
        }
        rig.server->CloseChannel( channelPtr );
        if ( !found )
        {
            response.outcome = SEND_TIMED_OUT;
            response.problem = "the server did not answer";
            return false;
        }
        response.outcome = SEND_RESPONSE;
        response.httpStatus = 200;
        return true;
    }

    MT::CMutex m_lock;
    GUCEF::vector< SPending* > m_pending;
    TThreadId m_driverThread;
};

/*-------------------------------------------------------------------------*/

/** A rig with the tools the client tests call */
class CClientRig
{
    public:

    CMcpTestRig rig;
    CRigClientTransport* transport;
    COM::CIMcpClientTransportPtr transportPtr;
    COM::CMcpClientPtr client;

    CClientRig( void )
        : rig()
        , transport( GUCEF_NULL )
        , transportPtr()
        , client()
    {
        CORE::CString error;
        rig.server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CMcpTestTool( "echo", CMcpTestTool::ECHO ) ), error );
        rig.server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CMcpTestTool( "add", CMcpTestTool::STRUCTURED ) ), error );
        rig.server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW McpClientTest::CFailTool() ), error );
        rig.server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW McpClientTest::CHeaderParamTool() ), error );

        transport = GUCEF_NEW CRigClientTransport( rig );
        transportPtr = CORE::CTSharedPtr< CRigClientTransport, MT::CMutex >( transport );
        client = COM::CMcpClient::Create();
        client->SetTransport( transportPtr );
    }

    ~CClientRig()
    {
        client.Unlink();
        transportPtr.Unlink();
        rig.server->GetToolRegistry().UnregisterAll();
    }

    static COM::CMcpClientSettings DefaultSettings( void )
    {
        COM::CMcpClientSettings settings;
        settings.url = "http://127.0.0.1:1/mcp";
        settings.requestTimeoutMs = 10000;
        return settings;
    }

    /** Pumps until the future is ready, serving the requests of the pool meanwhile */
    bool WaitFor( const CORE::CFutureResult& future, UInt32 timeoutMs = 20000 )
    {
        for ( UInt32 waited=0; waited<timeoutMs; ++waited )
        {
            if ( future.IsReady() )
                return true;
            transport->Service();
            rig.Pulse();
        }
        return future.IsReady();
    }

    /** Polls the task until it has the status */
    bool WaitForTaskStatus( const CORE::CString& taskId, const CORE::CString& status, COM::CMcpClientToolResult& result, UInt32 timeoutMs = 20000 )
    {
        for ( UInt32 waited=0; waited<timeoutMs; waited+=5 )
        {
            if ( client->GetTask( taskId, result ) && result.taskStatus == status )
                return true;
            rig.Pulse( 5 );
        }
        return false;
    }
};

/*-------------------------------------------------------------------------*/

CORE::CDataNode
Arguments( const char* json )
{
    CORE::CDataNode node;
    McpTestParse( json, node );
    return node;
}

/*-------------------------------------------------------------------------*/

bool
WriteTokenFile( const CORE::CString& path, const char* token )
{
    CORE::DeleteFile( path );
    CORE::CString problem;
    const CORE::CString content = CORE::CString( token ) + "\n";
    return CORE::CreateOwnerOnlyFile( path, content.C_String(), content.ByteSize() - 1, problem );
}

/*-------------------------------------------------------------------------*/

/** Records what the endpoint writes, for the endpoint test */
class CCaptureTransport : public COM::CIJsonRpcTransport
{
    public:

    CORE::CString last;

    virtual bool SendMessageText( const CORE::CString& messageText ) GUCEF_VIRTUAL_OVERRIDE
    {
        last = messageText;
        return true;
    }
};

}

/*-------------------------------------------------------------------------*/

void
PerformMcpClientTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpClient" );

    if ( !McpTestJsonAvailable() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MCP CLIENT TESTS skipped: the json codec is not available" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "McpClient: a call the endpoint forgets is no longer pending" )
    try
    {
        CCaptureTransport capture;
        COM::CJsonRpcEndpoint endpoint( &capture );
        UInt64 callId = 0;
        ASSERT_TRUE( endpoint.Call( "ping", GUCEF_NULL, callId ) );
        ASSERT_TRUE( 1 == endpoint.GetPendingCallCount() );
        ASSERT_TRUE( endpoint.ForgetCall( callId ) );
        ASSERT_TRUE( 0 == endpoint.GetPendingCallCount() );
        ASSERT_FALSE( endpoint.ForgetCall( callId ) );
        endpoint.SetTransport( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: settings load, save and refuse what cannot work; an unknown transport is refused" )
    try
    {
        CORE::CDataNode cfg;
        cfg.SetAttribute( "url", "https://mcp.example:8443/mcp" );
        cfg.SetAttribute( "caBundlePath", "/etc/lab/ca.crt" );
        cfg.SetAttribute( "tokenFile", "/run/secrets/token" );
        cfg.SetAttribute( "tokenFileMode", "mounted-secret" );
        cfg.SetAttribute( "requestTimeoutMs", 1234 );
        cfg.SetAttribute( "maxResponseBytes", 4096 );
        COM::CMcpClientSettings settings;
        ASSERT_TRUE( settings.LoadConfig( cfg ) );
        ASSERT_TRUE( "https://mcp.example:8443/mcp" == settings.url && "/etc/lab/ca.crt" == settings.caBundlePath );
        ASSERT_TRUE( 1234 == settings.requestTimeoutMs && 4096 == settings.maxResponseBytes && "mounted-secret" == settings.tokenFileMode );
        CORE::CDataNode saved;
        ASSERT_TRUE( settings.SaveConfig( saved ) );
        COM::CMcpClientSettings reloaded;
        ASSERT_TRUE( reloaded.LoadConfig( saved ) );
        ASSERT_TRUE( reloaded.url == settings.url && reloaded.tokenFile == settings.tokenFile && 1048576 == COM::CMcpClientSettings().maxResponseBytes );

        CORE::CDataNode bad;
        bad.SetAttribute( "url", "ftp://host/mcp" );
        ASSERT_FALSE( reloaded.LoadConfig( bad ) );
        ASSERT_TRUE( reloaded.url == settings.url );
        CORE::CDataNode badMode;
        badMode.SetAttribute( "tokenFileMode", "whatever" );
        ASSERT_FALSE( reloaded.LoadConfig( badMode ) );

        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        COM::CMcpClientSettings unknown = CClientRig::DefaultSettings();
        unknown.transportType = "no-such-transport";
        ASSERT_FALSE( client->SetSettings( unknown ) );
        COM::CMcpClientToolResult result;
        CORE::CDataNode tools;
        ASSERT_FALSE( client->ListTools( tools, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == result.errorClass );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: tools/list and tools/call against the server, with _meta, the MCP header values and Mcp-Param arguments" )
    try
    {
        CClientRig fixture;
        ASSERT_TRUE( fixture.client->SetSettings( CClientRig::DefaultSettings() ) );
        ASSERT_TRUE( 1 == fixture.transport->configureCount );

        CORE::CDataNode tools;
        COM::CMcpClientToolResult outcome;
        ASSERT_TRUE( fixture.client->ListTools( tools, outcome ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_NONE == outcome.errorClass );
        ASSERT_TRUE( 4 == McpTestChildCount( &tools ) );
        COM::CIMcpClientTransport::SRequest sent = fixture.transport->GetLastRequest();
        ASSERT_TRUE( "tools/list" == sent.method && !sent.hasName && "2026-07-28" == sent.protocolVersion );
        ASSERT_TRUE( sent.messageText.HasSubstr( "\"io.modelcontextprotocol/protocolVersion\":\"2026-07-28\"" ) >= 0 );
        ASSERT_TRUE( sent.messageText.HasSubstr( "\"io.modelcontextprotocol/tasks\"" ) >= 0 );
        ASSERT_TRUE( sent.messageText.HasSubstr( "\"gucef-mcp-client\"" ) >= 0 );
        ASSERT_TRUE( sent.bearerToken.IsNULLOrEmpty() );

        COM::CMcpClientToolResult echoed;
        ASSERT_TRUE( fixture.client->CallTool( "echo", Arguments( "{\"text\":\"hi there\"}" ), echoed ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_NONE == echoed.errorClass && echoed.hasToolResult && !echoed.isError && !echoed.isTask );
        ASSERT_TRUE( "echo: hi there" == echoed.text );
        sent = fixture.transport->GetLastRequest();
        ASSERT_TRUE( "tools/call" == sent.method && sent.hasName && "echo" == sent.name && sent.paramHeaders.empty() );

        COM::CMcpClientToolResult added;
        ASSERT_TRUE( fixture.client->CallTool( "add", Arguments( "{\"a\":2,\"b\":3}" ), added ) );
        ASSERT_TRUE( added.hasStructuredContent && "5" == McpTestAttr( added.structuredContent, "sum" ) );

        COM::CMcpClientToolResult failed;
        ASSERT_TRUE( fixture.client->CallTool( "fail", Arguments( "{\"text\":\"it broke\"}" ), failed ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TOOL == failed.errorClass && failed.isError && failed.IsSuccess() && !failed.IsTransient() );
        ASSERT_TRUE( "it broke" == failed.text );

        COM::CMcpClientToolResult looked;
        ASSERT_TRUE( fixture.client->CallTool( "lookup", Arguments( "{\"region\":\"eu west\",\"limit\":5,\"dry\":true,\"query\":\"q\"}" ), looked ) );
        sent = fixture.transport->GetLastRequest();
        ASSERT_TRUE( 3 == sent.paramHeaders.size() );
        ASSERT_TRUE( "eu west" == sent.paramHeaders[ "Region" ] && "5" == sent.paramHeaders[ "Limit" ] && "true" == sent.paramHeaders[ "Dry" ] );
        ASSERT_TRUE( "region eu west limit 5" == looked.text );

        // an unknown tool is a JSON-RPC error of the server: a protocol error
        COM::CMcpClientToolResult unknown;
        ASSERT_FALSE( fixture.client->CallTool( "no_such_tool", Arguments( "{}" ), unknown ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == unknown.errorClass && 0 != unknown.rpcErrorCode );
        ASSERT_TRUE( 0 == fixture.client->GetPendingCallCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: a long tools/call becomes a task, working then completed through tasks/get" )
    try
    {
        CClientRig fixture;
        McpClientTest::CJobFixture jobs;
        ASSERT_TRUE( jobs.Start( *fixture.rig.server, fixture.rig.pulseGenerator, "mcpclient-com-flow", 50 ) );
        ASSERT_TRUE( fixture.client->SetSettings( CClientRig::DefaultSettings() ) );
        McpClientTest::JobRelease().Store( 0 );

        COM::CMcpClientToolResult started;
        ASSERT_TRUE( fixture.client->CallTool( "start_job", Arguments( "{\"steps\":3,\"gated\":true}" ), started ) );
        ASSERT_TRUE( started.isTask && "working" == started.taskStatus && 22 == started.taskId.Length() );
        ASSERT_TRUE( 50 == started.pollIntervalMs && started.ttlMs > 0 && !started.IsTaskFinal() && !started.hasToolResult );

        COM::CMcpClientToolResult polled;
        ASSERT_TRUE( fixture.client->GetTask( started.taskId, polled ) );
        ASSERT_TRUE( polled.isTask && "working" == polled.taskStatus && started.taskId == polled.taskId );

        McpClientTest::JobRelease().Store( 100000 );
        COM::CMcpClientToolResult completed;
        ASSERT_TRUE( fixture.WaitForTaskStatus( started.taskId, "completed", completed ) );
        ASSERT_TRUE( completed.IsTaskFinal() && completed.hasToolResult && !completed.isError );
        ASSERT_TRUE( completed.hasStructuredContent && "completed" == McpTestAttr( completed.structuredContent, "state" ) );

        // a task of nobody (or of another principal) is unknown: a JSON-RPC error
        COM::CMcpClientToolResult unknown;
        ASSERT_FALSE( fixture.client->GetTask( "nosuchtask", unknown ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == unknown.errorClass && -32602 == unknown.rpcErrorCode );
        ASSERT_TRUE( 0 == fixture.client->GetPendingCallCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: tasks/cancel stops the task" )
    try
    {
        CClientRig fixture;
        McpClientTest::CJobFixture jobs;
        ASSERT_TRUE( jobs.Start( *fixture.rig.server, fixture.rig.pulseGenerator, "mcpclient-com-cancel", 50 ) );
        ASSERT_TRUE( fixture.client->SetSettings( CClientRig::DefaultSettings() ) );
        McpClientTest::JobRelease().Store( 0 );

        COM::CMcpClientToolResult started;
        ASSERT_TRUE( fixture.client->CallTool( "start_job", Arguments( "{\"steps\":3,\"gated\":true}" ), started ) );
        ASSERT_TRUE( started.isTask && "working" == started.taskStatus );

        COM::CMcpClientToolResult cancel;
        ASSERT_TRUE( fixture.client->CancelTask( started.taskId, cancel ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_NONE == cancel.errorClass && cancel.taskId == started.taskId );
        COM::CMcpClientToolResult cancelled;
        ASSERT_TRUE( fixture.WaitForTaskStatus( started.taskId, "cancelled", cancelled ) );
        ASSERT_TRUE( cancelled.IsTaskFinal() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: error classes: transport (connect, timeout, 5xx, 429, busy), auth (401, 403), protocol (malformed, wrong id, JSON-RPC error)" )
    try
    {
        CClientRig fixture;
        ASSERT_TRUE( fixture.client->SetSettings( CClientRig::DefaultSettings() ) );
        const CORE::CDataNode arguments = Arguments( "{\"text\":\"x\"}" );

        COM::CMcpClientToolResult result;
        fixture.transport->mode = CRigClientTransport::MODE_CONNECT_FAILED;
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == result.errorClass && result.IsTransient() && !result.IsSuccess() );

        fixture.transport->mode = CRigClientTransport::MODE_TIMEOUT;
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == result.errorClass && result.IsTransient() );

        fixture.transport->mode = CRigClientTransport::MODE_STATUS;
        fixture.transport->status = 503;
        fixture.transport->statusBody.Clear();
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == result.errorClass && 503 == result.httpStatus );

        fixture.transport->status = 429;
        fixture.transport->statusBody = "{\"jsonrpc\":\"2.0\",\"id\":%ID%,\"error\":{\"code\":-31001,\"message\":\"rate limited\"}}";
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == result.errorClass && -31001 == result.rpcErrorCode );

        fixture.transport->status = 200;
        fixture.transport->statusBody = "{\"jsonrpc\":\"2.0\",\"id\":%ID%,\"error\":{\"code\":-31002,\"message\":\"busy\"}}";
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_TRANSPORT == result.errorClass && -31002 == result.rpcErrorCode && "busy" == result.errorMessage );

        fixture.transport->status = 401;
        fixture.transport->statusBody.Clear();
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass && !result.IsTransient() );

        fixture.transport->status = 403;
        fixture.transport->statusBody = "{\"jsonrpc\":\"2.0\",\"id\":null,\"error\":{\"code\":-31003,\"message\":\"Forbidden: the Host is not allowed\"}}";
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass && result.errorMessage.HasSubstr( "Host is not allowed" ) >= 0 );

        fixture.transport->status = 400;
        fixture.transport->statusBody = "{\"jsonrpc\":\"2.0\",\"id\":%ID%,\"error\":{\"code\":-32602,\"message\":\"Invalid params\"}}";
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == result.errorClass && -32602 == result.rpcErrorCode );

        fixture.transport->mode = CRigClientTransport::MODE_MALFORMED;
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == result.errorClass );

        fixture.transport->mode = CRigClientTransport::MODE_WRONG_ID;
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_PROTOCOL == result.errorClass );

        // after all of that nothing is left waiting, and the next call works
        ASSERT_TRUE( 0 == fixture.client->GetPendingCallCount() );
        fixture.transport->mode = CRigClientTransport::MODE_SERVER;
        ASSERT_TRUE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( "echo: x" == result.text );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: the token file is read when it changed, a missing or unusable one is an auth error, and no token reaches the log" )
    try
    {
        TESTFW::CLogTextCapture capture;
        const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "gucefCOM_TestApp_McpClientToken" );
        ASSERT_TRUE( CORE::CreateDirs( dir ) );
        const CORE::CString tokenFile = CORE::CombinePath( dir, "caller.token" );
        ASSERT_TRUE( WriteTokenFile( tokenFile, McpClientTestToken ) );

        CClientRig fixture;
        COM::CMcpClientSettings settings = CClientRig::DefaultSettings();
        settings.tokenFile = tokenFile;
        ASSERT_TRUE( fixture.client->SetSettings( settings ) );
        fixture.transport->requiredToken = McpClientTestToken;
        const CORE::CDataNode arguments = Arguments( "{\"text\":\"t\"}" );

        COM::CMcpClientToolResult result;
        ASSERT_TRUE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( McpClientTestToken == fixture.transport->GetLastRequest().bearerToken );

        // the server takes another token now: the old one is refused
        fixture.transport->requiredToken = McpClientTestToken2;
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass );

        // the token file changes: the next call uses the new token
        ASSERT_TRUE( WriteTokenFile( tokenFile, McpClientTestToken2 ) );
        ASSERT_TRUE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( McpClientTestToken2 == fixture.transport->GetLastRequest().bearerToken );

        // a token that cannot be a bearer token, or no file at all: refused before anything is sent
        const UInt32 sentBefore = fixture.transport->requestCount;
        ASSERT_TRUE( WriteTokenFile( tokenFile, "two words" ) );
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass );
        CORE::DeleteFile( tokenFile );
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass && result.errorMessage.HasSubstr( "does not exist" ) >= 0 );
        ASSERT_TRUE( sentBefore == fixture.transport->requestCount );

        // a file that others can read is refused
        ASSERT_TRUE( WriteTokenFile( tokenFile, McpClientTestToken ) );
        #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
        CORE::DeleteFile( tokenFile );
        ASSERT_TRUE( CORE::WriteStringAsTextFile( tokenFile, McpClientTestToken ) );
        ASSERT_FALSE( fixture.client->CallTool( "echo", arguments, result ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_AUTH == result.errorClass );
        #endif

        CORE::DeleteFile( tokenFile );
        ASSERT_FALSE( capture.Contains( "client-secret-token-47" ) );
        ASSERT_TRUE( capture.Contains( "McpClient" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "McpClient: asynchronous calls run on the pool of the settings and give their outcome through the future" )
    try
    {
        CClientRig fixture;
        COM::CMcpClientSettings settings = CClientRig::DefaultSettings();
        settings.threadPoolName = "test.mcpclient.async";
        ASSERT_TRUE( fixture.client->SetSettings( settings ) );

        CORE::CFutureResult listed = fixture.client->ListToolsAsync();
        ASSERT_TRUE( listed.HasAFuture() );
        ASSERT_TRUE( fixture.WaitFor( listed ) );
        COM::CMcpClientToolResult listOutcome;
        CORE::CDataNode tools;
        ASSERT_TRUE( COM::CMcpClient::TryGetAsyncResult( listed, listOutcome, &tools ) );
        ASSERT_TRUE( COM::MCPCLIENT_ERROR_NONE == listOutcome.errorClass && 4 == McpTestChildCount( &tools ) );

        // the task holds the client: the caller may let go of it
        CORE::CFutureResult called = fixture.client->CallToolAsync( "echo", Arguments( "{\"text\":\"later\"}" ) );
        COM::CMcpClientPtr released = fixture.client;
        fixture.client.Unlink();
        released.Unlink();
        ASSERT_TRUE( fixture.WaitFor( called ) );
        COM::CMcpClientToolResult echoed;
        ASSERT_TRUE( COM::CMcpClient::TryGetAsyncResult( called, echoed ) );
        ASSERT_TRUE( "echo: later" == echoed.text );

        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool( "test.mcpclient.async" );
        ASSERT_FALSE( pool.IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    McpClientTest::UnregisterJobTypes();
}

/*-------------------------------------------------------------------------*/
