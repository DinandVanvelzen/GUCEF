/*
 *  gucefMcpLocalLlm_TestApp: tests of the gucefMcpLocalLlm MCP server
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

#include <algorithm>
#include <fstream>
#include <stdio.h>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#ifndef GUCEF_TEST_TLS_SERVER_H
#include "gucef_test_tls_server.h"
#define GUCEF_TEST_TLS_SERVER_H
#endif /* GUCEF_TEST_TLS_SERVER_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#include "TestMcpSupport.h"
#include "TestMcpClientSupport.h"
#include "TestMcpLocalLlm.h"

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#include "gucefWEB_CIHttpServerRequestHandler.h"
#define GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#endif /* GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

namespace {

const UInt32 QuickTimeoutInMs = 30000;
const UInt32 LlmTimeoutInMs = 900000;

/*-------------------------------------------------------------------------*/

CORE::CString
FindServer( void )
{
    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const char* names[] = { "gucefMcpLocalLlm.exe", "gucefMcpLocalLlm_d.exe" };
    #else
    const char* names[] = { "gucefMcpLocalLlm", "gucefMcpLocalLlm_d" };
    #endif
    for ( int i=0; i<2; ++i )
    {
        CORE::CString candidate = CORE::CombinePath( dir, names[ i ] );
        if ( CORE::FileExists( candidate ) )
            return candidate;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
LlmUrl( void )
{
    CORE::CString url = CORE::GetEnv( "LOCAL_LLM_URL" );
    return url.IsNULLOrEmpty() ? CORE::CString( "http://localhost:8080" ) : url;
}

/*-------------------------------------------------------------------------*/

CORE::CString
AgentScript( void )
{
    CORE::CString script = CORE::GetEnv( "LOCAL_AGENT_SCRIPT" );
    if ( script.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        script = CORE::RelativePath( "$MODULEDIR$/local-agent.ps1" );
        #else
        script = CORE::RelativePath( "$MODULEDIR$/local-agent.sh" );
        #endif
    }
    return script;
}

/*-------------------------------------------------------------------------*/

/** One MCP POST over HTTP(S) as a 2025-11-25 client sends it: @return the status, 0 when no response came */
Int32
McpHttpPost( const CORE::CString& url, const CORE::CString& token, const CORE::CString& body, const CORE::CString& caBundle, CORE::CString& responseText )
{
    WEB::CHTTPClient client;
    WEB::CHttpRequestData request;
    if ( !request.SetUrl( url ) )
        return 0;
    request.requestType = "POST";
    request.contentRepresentation = "application/json";
    request.resourceRepresentations.push_back( "application/json" );
    request.resourceRepresentations.push_back( "text/event-stream" );
    if ( !token.IsNULLOrEmpty() )
        request.otherHeaders[ "Authorization" ] = "Bearer " + token;
    request.otherHeaders[ "MCP-Protocol-Version" ] = "2025-11-25";
    request.content.CopyFrom( body.Length(), body.C_String() );
    WEB::CHttpClientRequestOptions options;
    options.caBundlePath = caBundle;
    WEB::CHttpResponseData response;
    if ( !client.Execute( request, options, response ) )
        return 0;
    responseText = CORE::CString( static_cast< const char* >( response.content.GetConstBufferPtr() ), response.content.GetDataSize() );
    return response.statusCode;
}

/*-------------------------------------------------------------------------*/

CORE::CProcess::TStringMap
ChildEnvironment( void )
{
    // the log of the child goes to its standard error, never to a window, and its exit code is its own
    CORE::CProcess::TStringMap environment;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
    // the model tools only with the files the tests give: never a real catalogue or switch command
    environment[ "LOCAL_LLM_CATALOGUE_FILE" ] = "";
    environment[ "LOCAL_LLM_SWITCH_COMMAND" ] = "";
    // the second agent and its settings only as the tests give them
    environment[ "LOCAL_OPENHARNESS_SCRIPT" ] = "";
    environment[ "OPENHARNESS_ALLOW_SHELL" ] = "";
    environment[ "LOCAL_TRUEFORGE_SCRIPT" ] = "";
    environment[ "TRUEFORGE_ALLOW_SHELL" ] = "";
    environment[ "LOCAL_AGENT_DEFAULT" ] = "";
    TESTFW::KeepChildExitCodeUnderSanitizers( environment );
    return environment;
}

/*-------------------------------------------------------------------------*/

/** A JSON string literal */
CORE::CString
Json( const CORE::CString& text )
{
    CORE::CString result = "\"";
    const char* c = text.C_String();
    for ( UInt32 i=0; i<text.Length(); ++i )
    {
        if ( '"' == c[ i ] || '\\' == c[ i ] )
            result += '\\';
        if ( '\n' == c[ i ] )
        {
            result += "\\n";
            continue;
        }
        result += c[ i ];
    }
    return result + "\"";
}

/*-------------------------------------------------------------------------*/

bool
WriteFile( const CORE::CString& path, const CORE::CString& content )
{
    std::ofstream file( path.C_String(), std::ios::out | std::ios::binary );
    if ( !file )
        return false;
    file << content.C_String();
    return file.good();
}

/*-------------------------------------------------------------------------*/

bool
ReadFile( const CORE::CString& path, CORE::CString& content )
{
    std::ifstream file( path.C_String(), std::ios::in | std::ios::binary );
    if ( !file )
        return false;
    std::string text( ( std::istreambuf_iterator< char >( file ) ), std::istreambuf_iterator< char >() );
    content = text;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Runs a command to the end. @return its exit code, -1 when it did not start */
Int32
RunCommand( const CORE::CString& exe, const CORE::CProcess::TStringVector& args, const CORE::CString& workingDir )
{
    CORE::CProcess process;
    if ( !process.Launch( exe, args, workingDir ) )
        return -1;
    Int32 exitCode = -1;
    if ( !process.WaitForExit( 60000, exitCode ) )
    {
        process.Terminate( false, 0 );
        return -1;
    }
    return exitCode;
}

/*-------------------------------------------------------------------------*/

Int32
Git( const CORE::CString& repoDir, const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "-C" );
    args.push_back( repoDir );
    const char* parts[] = { a, b, c, d };
    for ( int i=0; i<4; ++i )
        if ( GUCEF_NULL != parts[ i ] )
            args.push_back( parts[ i ] );
    return RunCommand( "git", args, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

/** A git repository with the files added; CommitAll() commits them */
bool
MakeRepo( const CORE::CString& dir, const CORE::CString::StringVector& names, const CORE::CString::StringVector& contents )
{
    CORE::CreateDirs( dir );
    for ( size_t i=0; i<names.size(); ++i )
        if ( !WriteFile( CORE::CombinePath( dir, names[ i ] ), contents[ i ] ) )
            return false;
    return 0 == Git( dir, "init", "-q" ) && 0 == Git( dir, "add", "." );
}

/*-------------------------------------------------------------------------*/

bool
CommitAll( const CORE::CString& dir )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "-C" );
    args.push_back( dir );
    args.push_back( "-c" );
    args.push_back( "user.name=test" );
    args.push_back( "-c" );
    args.push_back( "user.email=test@example.com" );
    args.push_back( "commit" );
    args.push_back( "-q" );
    args.push_back( "-m" );
    args.push_back( "fixture" );
    return 0 == RunCommand( "git", args, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

/** The params of an initialize request, as a 2025-11-25 client writes them */
const char* const LegacyInitializeParams = "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},"
                                           "\"clientInfo\":{\"name\":\"legacy-client\",\"version\":\"0.9\"}";

/*-------------------------------------------------------------------------*/

/** The client capabilities of a 2026-07-28 client that takes the extension for tasks */
const char* const TasksCapabilities = "{\"extensions\":{\"io.modelcontextprotocol/tasks\":{}}}";

/*-------------------------------------------------------------------------*/

/** The server as a child process, talked to over its standard input and output */
class CServer
{
    public:

    CServer( void ) : m_client(), m_nextId( 1 ), m_started( false ), m_legacy( false ) {}

    /** @param environment  variables for the server on top of ChildEnvironment()
     *  @param legacy       talk the 2025-11-25 way, opening the session with initialize */
    bool Start( const CORE::CProcess::TStringVector& args, const CORE::CProcess::TStringMap& environment = CORE::CProcess::TStringMap(), bool legacy = false )
    {
        const CORE::CString exe = FindServer();
        CORE::CProcess::TStringMap childEnvironment = ChildEnvironment();
        for ( CORE::CProcess::TStringMap::const_iterator i = environment.begin(); i != environment.end(); ++i )
            childEnvironment[ (*i).first ] = (*i).second;
        m_legacy = legacy;
        m_started = !exe.IsNULLOrEmpty() && m_client.Launch( exe, args, childEnvironment );
        if ( m_started && m_legacy )
            m_started = Handshake();
        return m_started;
    }

    /** Calls a tool. @return false when no response came */
    bool Call( const CORE::CString& tool, const CORE::CString& argumentsJson, CORE::CString& text, bool& isError, UInt32 timeoutInMs = QuickTimeoutInMs )
    {
        CORE::CString id;
        return Send( tool, argumentsJson, id ) && Receive( id, text, isError, timeoutInMs );
    }

    /** Sends a tool call without waiting for its response */
    bool Send( const CORE::CString& tool, const CORE::CString& argumentsJson, CORE::CString& id )
    {
        id = CORE::UInt32ToString( m_nextId++ );
        const CORE::CString params = "\"name\":" + Json( tool ) + ",\"arguments\":" + argumentsJson;
        return m_client.SendLine( m_legacy ? McpTestLegacyRequest( id, "tools/call", params )
                                           : McpTestRequest( id, "tools/call", params ) );
    }

    /** Sends a tool call that asks for progress notifications, without waiting for its response */
    bool SendWithProgress( const CORE::CString& tool, const CORE::CString& argumentsJson, const CORE::CString& progressToken, CORE::CString& id )
    {
        id = CORE::UInt32ToString( m_nextId++ );
        const CORE::CString params = "\"name\":" + Json( tool ) + ",\"arguments\":" + argumentsJson;
        if ( m_legacy )
            return m_client.SendLine( McpTestLegacyRequest( id, "tools/call", "\"_meta\":{\"progressToken\":" + progressToken + "}," + params ) );
        return m_client.SendLine( McpTestRequest( id, "tools/call", params, "{}", "\"progressToken\":" + progressToken ) );
    }

    /** Tells the server that the request with the id is no longer wanted */
    bool Cancel( const CORE::CString& id )
    {
        return m_client.SendLine( McpTestNotification( "notifications/cancelled", "\"requestId\":" + id ) );
    }

    /** The response of a call Send() sent */
    bool Receive( const CORE::CString& id, CORE::CString& text, bool& isError, UInt32 timeoutInMs = QuickTimeoutInMs )
    {
        CORE::CDataNode response;
        GUCEF::vector< CORE::CDataNode > others;
        if ( !m_client.ReadResponse( id, response, others, timeoutInMs ) )
            return false;
        text = McpTestFirstText( response.FindChild( "result" ) );
        isError = McpTestResultAttr( response, "isError" ) == "true" || GUCEF_NULL != response.FindChild( "error" );
        return true;
    }

    /** The response of a call Send() sent, and the other messages that came meanwhile as one JSON text */
    bool Receive( const CORE::CString& id, CORE::CString& text, bool& isError, CORE::CString& others, UInt32 timeoutInMs = QuickTimeoutInMs )
    {
        CORE::CDataNode response;
        GUCEF::vector< CORE::CDataNode > otherMessages;
        if ( !m_client.ReadResponse( id, response, otherMessages, timeoutInMs ) )
            return false;
        text = McpTestFirstText( response.FindChild( "result" ) );
        isError = McpTestResultAttr( response, "isError" ) == "true" || GUCEF_NULL != response.FindChild( "error" );
        others = CORE::CString::Empty;
        for ( size_t i=0; i<otherMessages.size(); ++i )
            others += McpTestToJson( otherMessages[ i ] ) + "\n";
        return true;
    }

    /** The names of the tools, comma separated, in the order of the list */
    CORE::CString ToolNames( void )
    {
        const CORE::CString id = CORE::UInt32ToString( m_nextId++ );
        CORE::CDataNode response;
        GUCEF::vector< CORE::CDataNode > others;
        if ( !m_client.SendLine( m_legacy ? McpTestLegacyRequest( id, "tools/list" ) : McpTestRequest( id, "tools/list" ) ) ||
             !m_client.ReadResponse( id, response, others, QuickTimeoutInMs ) )
            return CORE::CString::Empty;
        CORE::CString names;
        const CORE::CDataNode* tools = McpTestResultChild( response, "tools" );
        if ( GUCEF_NULL != tools )
            for ( CORE::CDataNode::const_iterator i = tools->ConstBegin(); i != tools->ConstEnd(); ++i )
                names += McpTestAttr( *(*i), "name" ) + ",";
        return names;
    }

    /** Sends a 2026-07-28 request of any method with the given params and client capabilities, and waits for its answer.
     *  @return false when no response came; response holds the whole response node  */
    bool Request( const CORE::CString& method, const CORE::CString& params, CORE::CDataNode& response,
                  const CORE::CString& capabilities = "{}", UInt32 timeoutInMs = QuickTimeoutInMs )
    {
        const CORE::CString id = CORE::UInt32ToString( m_nextId++ );
        GUCEF::vector< CORE::CDataNode > others;
        return m_client.SendLine( McpTestRequest( id, method, params, capabilities ) ) &&
               m_client.ReadResponse( id, response, others, timeoutInMs );
    }

    bool Stop( void )
    {
        if ( !m_started )
            return true;
        m_client.CloseInput();
        Int32 exitCode = -1;
        return m_client.WaitForExit( 30000, exitCode ) && 0 == exitCode;
    }

    private:

    /** Opens a 2025-11-25 session: initialize, waiting for its answer, then notifications/initialized */
    bool Handshake( void )
    {
        const CORE::CString id = CORE::UInt32ToString( m_nextId++ );
        CORE::CDataNode response;
        GUCEF::vector< CORE::CDataNode > others;
        if ( !m_client.SendLine( McpTestLegacyRequest( id, "initialize", LegacyInitializeParams ) ) ||
             !m_client.ReadResponse( id, response, others, QuickTimeoutInMs ) )
            return false;
        return m_client.SendLine( McpTestNotification( "notifications/initialized" ) );
    }

    CMcpSubprocessClient m_client;
    UInt32 m_nextId;
    bool m_started;
    bool m_legacy;
};

/*-------------------------------------------------------------------------*/

class CFakeLlamaServer;

/** Passes the requests of the HTTP server to a CFakeLlamaServer */
class CFakeLlamaHandler : public WEB::CIHttpServerRequestHandler
{
    public:

    CFakeLlamaHandler( void ) : WEB::CIHttpServerRequestHandler(), m_server( GUCEF_NULL ) {}
    virtual ~CFakeLlamaHandler() {}

    void SetServer( CFakeLlamaServer* server ) { m_server = server; }

    virtual bool OnRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnRead( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE { return OnRequest( request, response ); }
    virtual bool OnReadMetaData( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnUpdate( const WEB::CHttpRequestData&, bool, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnCreate( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnDelete( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetRouterController( WEB::CIHTTPServerRouterController* ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual WEB::CIHTTPServerRouterController* GetRouterController( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CFakeLlamaServer* m_server;
};

/*-------------------------------------------------------------------------*/

class CFakeLlamaHandlerFactory : public CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeLlamaHandler, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeLlamaHandler, MT::CMutex > TBase;

    explicit CFakeLlamaHandlerFactory( CFakeLlamaServer* server ) : TBase(), m_server( server ) {}
    virtual ~CFakeLlamaHandlerFactory() {}

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        TProductPtr product = TBase::Create();
        CFakeLlamaHandler* handler = static_cast< CFakeLlamaHandler* >( product.GetPointerAlways() );
        if ( GUCEF_NULL != handler )
            handler->SetServer( m_server );
        return product;
    }

    private:

    CFakeLlamaServer* m_server;
};

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for llama.cpp llama-server on 127.0.0.1 that runs the given model: /health, /props, /slots and
 *  /v1/chat/completions, which answers "answer from <model>". A streaming request is answered as an agent needs it:
 *  first a call of the tool write_file that makes made.txt, then, with the result of a tool in the messages, a final
 *  text. Records the model each completion request names.
 *
 *  A completion request is read as strictly as the Basalt engine reads it: bytes after the JSON object (a null
 *  terminator included) are refused with 400.
 */
class CFakeLlamaServer : public MT::CActiveObject
{
    public:

    explicit CFakeLlamaServer( const CORE::CString& model )
        : MT::CActiveObject()
        , m_model( model )
        , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
        , m_server( GUCEF_NULL )
        , m_factory( GUCEF_NULL )
        , m_running( false )
        , m_lock()
        , m_requestedModels()
        , m_busy( false )
        , m_refusal()
    {
    }

    virtual ~CFakeLlamaServer()
    {
        Stop();
    }

    bool Start( void )
    {
        m_factory = GUCEF_NEW CFakeLlamaHandlerFactory( this );
        WEB::CHttpServerSettings settings;
        settings.bindAddress = "127.0.0.1";
        settings.keepAliveConnections = false;
        settings.processRequestsAsync = false;
        settings.allowWebSocketUpgrades = false;
        m_server = GUCEF_NEW WEB::CHTTPServer( m_pulseGenerator, m_factory, &settings );
        if ( !m_server->ListenOnPort( 0 ) )
            return false;
        m_running = true;
        return Activate( GUCEF_NULL, 1, 1 );
    }

    void Stop( void )
    {
        if ( !m_running )
            return;
        m_running = false;
        Deactivate( false, true );
        m_server->Close();
        GUCEF_DELETE m_server;
        m_server = GUCEF_NULL;
        GUCEF_DELETE m_factory;
        m_factory = GUCEF_NULL;
    }

    CORE::CString GetUrl( void ) const
    {
        return "http://127.0.0.1:" + CORE::UInt16ToString( GUCEF_NULL != m_server ? m_server->GetBoundPort() : 0 );
    }

    /** The model names the completion requests gave, comma separated */
    CORE::CString GetRequestedModels( void ) const
    {
        MT::CScopeMutex lock( m_lock );
        return m_requestedModels;
    }

    /** Every completion request is answered with 400 and this body from here on; empty: answered again */
    void SetRefusal( const CORE::CString& body )
    {
        MT::CScopeMutex lock( m_lock );
        m_refusal = body;
    }

    /** Whether /slots reports the slot as processing */
    void SetBusy( bool busy )
    {
        MT::CScopeMutex lock( m_lock );
        m_busy = busy;
    }

    void Handle( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
    {
        std::string body;
        const char* contentType = "application/json";
        const CORE::CString& path = request.requestUri;
        if ( path == "/health" )
            body = "{\"status\":\"ok\"}";
        else
        if ( path == "/props" )
            body = "{\"model_alias\":\"" + m_model.STL_String() + "\",\"total_slots\":1,\"default_generation_settings\":{\"n_ctx\":131072}}";
        else
        if ( path == "/slots" )
        {
            MT::CScopeMutex lock( m_lock );
            body = std::string( "[{\"id\":0,\"is_processing\":" ) + ( m_busy ? "true" : "false" ) + "}]";
        }
        else
        if ( path == "/v1/chat/completions" )
        {
            const std::string content( (const char*) request.content.GetConstBufferPtr(), request.content.GetDataSize() );
            std::string refusal;
            {
                MT::CScopeMutex lock( m_lock );
                refusal = m_refusal.STL_String();
            }
            const size_t last = content.find_last_not_of( " \t\r\n" );
            if ( refusal.empty() && ( std::string::npos != content.find( '\0' ) || std::string::npos == last || '}' != content[ last ] ) )
                refusal = "{\"error\":{\"type\":\"invalid_request_error\",\"message\":\"Extra data after the JSON object\"}}";
            if ( !refusal.empty() )
            {
                response.statusCode = 400;
                response.contentType = "application/json";
                response.content.Clear( true );
                response.content.CopyFrom( (UInt32) refusal.size(), refusal.c_str() );
                return;
            }
            std::string model;
            const size_t key = content.find( "\"model\"" );
            if ( std::string::npos != key )
            {
                const size_t start = content.find( '"', content.find( ':', key ) ) + 1;
                model = content.substr( start, content.find( '"', start ) - start );
            }
            {
                MT::CScopeMutex lock( m_lock );
                m_requestedModels += CORE::CString( model ) + ",";
            }
            if ( std::string::npos != content.find( "\"stream\": true" ) || std::string::npos != content.find( "\"stream\":true" ) )
            {
                const bool toolDone = std::string::npos != content.find( "\"role\": \"tool\"" ) || std::string::npos != content.find( "\"role\":\"tool\"" );
                const std::string delta = toolDone
                    ? "{\"role\":\"assistant\",\"content\":\"made.txt is written\"}"
                    : "{\"role\":\"assistant\",\"tool_calls\":[{\"index\":0,\"id\":\"call_1\",\"type\":\"function\",\"function\":{\"name\":\"write_file\","
                      "\"arguments\":\"{\\\"path\\\":\\\"made.txt\\\",\\\"content\\\":\\\"made in the sandbox\\\\n\\\"}\"}}]}";
                const std::string chunk = "data: {\"id\":\"x\",\"object\":\"chat.completion.chunk\",\"created\":0,\"model\":\"" + m_model.STL_String() + "\",\"choices\":[{\"index\":0,";
                body = chunk + "\"delta\":" + delta + ",\"finish_reason\":null}]}\n\n" +
                       chunk + "\"delta\":{},\"finish_reason\":\"" + ( toolDone ? "stop" : "tool_calls" ) + "\"}]}\n\ndata: [DONE]\n\n";
                contentType = "text/event-stream";
            }
            else
            {
                body = "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"answer from " + m_model.STL_String() +
                       "\"},\"finish_reason\":\"stop\"}]}";
            }
        }
        else
        {
            response.statusCode = 404;
            return;
        }
        response.statusCode = 200;
        response.contentType = contentType;
        response.content.Clear( true );
        response.content.CopyFrom( (UInt32) body.size(), body.c_str() );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF_NULL;
    }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_pulseGenerator->ForceDirectPulse();
        return false;
    }

    private:

    CORE::CString m_model;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    WEB::CHTTPServer* m_server;
    CFakeLlamaHandlerFactory* m_factory;
    bool m_running;
    MT::CMutex m_lock;
    CORE::CString m_requestedModels;
    bool m_busy;
    CORE::CString m_refusal;
};

/*-------------------------------------------------------------------------*/

bool
CFakeLlamaHandler::OnRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
{
    if ( GUCEF_NULL == m_server )
    {
        response.statusCode = 503;
        return true;
    }
    m_server->Handle( request, response );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Server arguments: the LLM server, the agent (AgentScript() when empty) and, for run_and_digest, the fixture script */
CORE::CProcess::TStringVector
ServerArgs( const CORE::CString& logDir, bool allowFixtureCommand, const CORE::CString& agentScript = CORE::CString::Empty )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "--endpoint" );
    args.push_back( LlmUrl() );
    args.push_back( "--agent-script" );
    args.push_back( agentScript.IsNULLOrEmpty() ? AgentScript() : agentScript );
    if ( allowFixtureCommand )
    {
        args.push_back( "--allow-command" );
        args.push_back( "bash *print-log.sh *" );
    }
    if ( !logDir.IsNULLOrEmpty() )
    {
        args.push_back( "--log-dir" );
        args.push_back( logDir );
    }
    return args;
}

/*-------------------------------------------------------------------------*/

/** A script that prints a log file and exits with the given code: the stand-in for builds and test runs */
CORE::CString
WritePrintLogScript( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "print-log.sh" );
    WriteFile( path, "#!/bin/bash\ncat \"$1\"\nexit \"${2:-0}\"\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/** run_and_digest on a fixture log */
bool
Digest( CServer& server, const CORE::CString& dir, const CORE::CString& script, const CORE::CString& logName, const CORE::CString& log,
        const char* exitCode, CORE::CString& text, bool& isError, const CORE::CString& workingDir = CORE::CString::Empty )
{
    const CORE::CString logPath = CORE::CombinePath( dir, logName );
    if ( !WriteFile( logPath, log ) )
        return false;
    const CORE::CString command = "bash " + script + " " + logPath + " " + exitCode;
    const CORE::CString runDir = workingDir.IsNULLOrEmpty() ? dir : workingDir;
    return server.Call( "run_and_digest", "{\"command\":" + Json( command ) + ",\"working_dir\":" + Json( runDir ) + "}", text, isError );
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString& text, const CORE::CString& part )
{
    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** The stand-in for llm/model.sh: records its arguments next to itself; the profile decides what it does */
CORE::CString
WriteSwitchScript( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "model.sh" );
    WriteFile( path, "#!/bin/bash\n"
                     "dir=\"$(dirname \"$0\")\"\n"
                     "echo \"$*\" >> \"$dir/calls\"\n"
                     "case \"$2\" in\n"
                     "    broken) for i in $(seq 1 60); do echo \"progress line $i\"; done; echo \"ERROR: llama-server did not become ready.\" >&2; exit 1 ;;\n"
                     "    slow) for i in $(seq 1 300); do [ -e \"$dir/release\" ] && break; sleep 0.1; done; echo \"slow done\" ;;\n"
                     "    hang) echo \"downloading\"; exec sleep 20 ;;\n"
                     "    *) echo \"LLM server ready.\" ;;\n"
                     "esac\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CatalogueProfile( const char* name, bool fits, const char* reason, bool downloaded )
{
    return CORE::CString( "{\"name\":\"" ) + name + "\",\"description\":\"the " + name + " model\",\"alias\":\"alias-" + name +
           "\",\"engine\":\"llama.cpp\",\"fits\":" + ( fits ? "true" : "false" ) + ",\"reason\":\"" + reason +
           "\",\"downloaded\":" + ( downloaded ? "true" : "false" ) + ",\"downloadedEvidence\":\"" + ( downloaded ? "served 2020-01-01T00:00:00Z" : "" ) +
           "\",\"downloadGB\":112}";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CatalogueMeasurement( const char* profile, const char* engine, const char* model, const char* promptRate, const char* generationRate )
{
    return CORE::CString( "{\"date\":\"2020-01-02T03:04:05Z\",\"profile\":\"" ) + profile + "\",\"engine\":\"" + engine + "\",\"model\":\"" + model +
           "\",\"promptPerSecond\":" + promptRate + ",\"generationPerSecond\":" + generationRate +
           ",\"promptTokens\":4012,\"generatedTokens\":256,\"build\":\"b1234\"}";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CatalogueInstance( const char* name, const char* node, const CORE::CString& url, const char* activeProfile, const char* activeModel,
                   const char* replicas, const char* switchBlocker, const CORE::CString& profiles, const CORE::CString& measurements )
{
    return CORE::CString( "{\"instance\":\"" ) + name + "\",\"node\":\"" + node + "\",\"url\":" + Json( url ) + ",\"activeProfile\":\"" + activeProfile +
           "\",\"activeEngine\":\"llama.cpp\",\"activeModel\":\"" + activeModel + "\",\"replicas\":" + replicas + ",\"readyReplicas\":" + replicas +
           ",\"gpus\":2,\"vramMiB\":48000,\"memoryLimitMiB\":64000,\"nodeReady\":true,\"switchBlocker\":\"" + switchBlocker +
           "\",\"profiles\":[" + profiles + "],\"measurements\":[" + measurements + "]}";
}

/*-------------------------------------------------------------------------*/

/**
 *  A model catalogue with the main instance on the server at 'url' and instances that are unreachable, switched off
 *  and not switchable
 */
bool
WriteCatalogue( const CORE::CString& path, const CORE::CString& url )
{
    const CORE::CString profiles = CatalogueProfile( "small", true, "", true ) + "," + CatalogueProfile( "big", true, "", false ) + "," +
                                   CatalogueProfile( "broken", true, "", true ) + "," + CatalogueProfile( "slow", true, "", true ) + "," +
                                   CatalogueProfile( "hang", true, "", true ) + "," + CatalogueProfile( "bad;name", true, "", true ) + "," +
                                   CatalogueProfile( "huge", false, "needs 90000 MiB VRAM, has 48000", false );
    const CORE::CString measurements = CatalogueMeasurement( "small", "llama.cpp", "model-a", "1234.5", "56.7" ) + "," +
                                       CatalogueMeasurement( "big", "basalt", "alias-big", "999.0", "11.0" );
    const CORE::CString other = CatalogueProfile( "small", true, "", true );
    return WriteFile( path, "{\"generated\":\"2020-01-03T00:00:00Z\",\"switchNodes\":[\"node-a\"],\"instances\":[" +
                            CatalogueInstance( "llama-server", "node-a", url, "small", "model-a", "1", "", profiles, measurements ) + "," +
                            CatalogueInstance( "llama-server-box", "box", "http://127.0.0.1:9", "", "model-b", "1", "", other, "" ) + "," +
                            CatalogueInstance( "llama-server-off", "off", "http://127.0.0.1:9", "", "", "0", "", other, "" ) + "," +
                            CatalogueInstance( "llama-server-stuck", "stuck", url, "", "", "1", "setup.sh would move it", other, "" ) + "]}" );
}

/*-------------------------------------------------------------------------*/

/** Arguments of a server with a model catalogue; an empty switch command: none */
CORE::CProcess::TStringVector
CatalogueServerArgs( const CORE::CString& url, const CORE::CString& catalogue, const CORE::CString& switchCommand, const CORE::CString& logDir )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "--endpoint" );
    args.push_back( url );
    args.push_back( "--agent-script" );
    args.push_back( CORE::CombinePath( logDir, "missing.sh" ) );
    args.push_back( "--catalogue-file" );
    args.push_back( catalogue );
    args.push_back( "--log-dir" );
    args.push_back( logDir );
    if ( !switchCommand.IsNULLOrEmpty() )
    {
        args.push_back( "--switch-command" );
        args.push_back( switchCommand );
    }
    return args;
}

/*-------------------------------------------------------------------------*/

CORE::CString
SwitchArgs( const char* instance, const char* profile, const char* extra = "" )
{
    return CORE::CString( "{\"instance\":" ) + Json( instance ) + ",\"profile\":" + Json( profile ) + extra + "}";
}

/*-------------------------------------------------------------------------*/

/** A stand-in for local-agent.sh: writes its name into note.txt of the directory it is given */
CORE::CString
WriteFakeClaudeAgent( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "claude-agent.sh" );
    WriteFile( path, "#!/bin/bash\necho claude-code > \"$2/note.txt\"\necho \"claude fake done\"\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for openharness-agent.sh. --check answers as 'check' says. A task writes the agent name, the call
 *  timeout and the LLM server into note.txt, or with the task "hang" waits until it is stopped, which it reports.
 */
CORE::CString
WriteFakeOpenHarnessAgent( const CORE::CString& dir, const char* name, const char* check )
{
    const CORE::CString path = CORE::CombinePath( dir, name );
    WriteFile( path, CORE::CString( "#!/bin/bash\n"
                     "if [ \"$1\" = \"--check\" ]; then " ) + check + "; fi\n"
                     "if [ \"$3\" = \"hang\" ]; then\n"
                     "    trap 'echo \"SECURITY: reported while stopping\"; kill $!; exit 143' TERM\n"
                     "    sleep 30 > /dev/null 2>&1 &\n"
                     "    wait\n"
                     "fi\n"
                     "echo \"openharness $OPENHARNESS_CALL_TIMEOUT $LOCAL_LLM_URL\" > \"$2/note.txt\"\n"
                     "echo \"openharness fake done\"\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for docker, for openharness-agent.sh: records the arguments of "run" next to itself and runs the file
 *  "actions" there in the directory given with --workdir, in place of the agent in its container
 */
CORE::CString
WriteFakeDocker( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "docker" );
    WriteFile( path, "#!/bin/bash\n"
                     "here=\"$(cd \"$(dirname \"$0\")\" && pwd)\"\n"
                     "case \"$1\" in\n"
                     "    info) echo '[\"name=seccomp\"]' ;;\n"
                     "    run)\n"
                     "        printf '%s\\n' \"$@\" > \"$here/run-args\"\n"
                     "        while [ $# -gt 0 ]; do [ \"$1\" = \"--workdir\" ] && cd \"$2\"; shift; done\n"
                     "        . \"$here/actions\" ;;\n"
                     "esac\n"
                     "exit 0\n" );
    CORE::CProcess::TStringVector args;
    args.push_back( "755" );
    args.push_back( path );
    RunCommand( "chmod", args, CORE::CString::Empty );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for trueforge-agent.sh. --check answers as 'check' says. A task writes the agent name, the call timeout
 *  and the LLM server into note.txt. The tasks "fail", "turns" and "unclean" end with the exit codes of the script for
 *  a failure, the turn limit and a directory that needs a check
 */
CORE::CString
WriteFakeTrueForgeAgent( const CORE::CString& dir, const char* check )
{
    const CORE::CString path = CORE::CombinePath( dir, "trueforge-agent.sh" );
    WriteFile( path, CORE::CString( "#!/bin/bash\n"
                     "if [ \"$1\" = \"--check\" ]; then " ) + check + "; fi\n"
                     "echo \"$3\" >> \"$(dirname \"$0\")/calls\"\n"
                     "case \"$3\" in\n"
                     "    fail) echo 'TrueForge failed: boom'; exit 1 ;;\n"
                     "    turns) echo 'TrueForge stopped at the turn limit'; exit 2 ;;\n"
                     "    unclean) echo 'SECURITY: something appeared'; exit 4 ;;\n"
                     "esac\n"
                     "echo \"trueforge $TRUEFORGE_CALL_TIMEOUT $LOCAL_LLM_URL\" > \"$2/note.txt\"\n"
                     "echo \"trueforge fake done\"\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for trueforge-agent.sh whose --check says 'check'. A task runs the shell text of the file 'actions' next
 *  to the script in the directory; --run runs its command in the directory
 */
CORE::CString
WriteScriptedTrueForgeAgent( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "trueforge-agent.sh" );
    WriteFile( path, "#!/bin/bash\n"
                     "if [ \"$1\" = \"--check\" ]; then echo 'ready: image test, shell enabled, question mode'; exit 0; fi\n"
                     "here=\"$(dirname \"$0\")\"\n"
                     "cd \"$2\" || exit 1\n"
                     "if [ \"$3\" = \"--run\" ]; then eval \"$4\"; exit $?; fi\n"
                     "printf '%s\\n===END===\\n' \"$3\" >> \"$here/tasks\"\n"
                     "echo '> edit_file x: ok'\n"
                     ". \"$here/actions\"\n"
                     "echo 'scripted agent done'\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for trueforge-agent.sh that answers as the first word of its question says. --check answers as 'check'
 *  says, a call appends its question to "calls" next to itself. "fail" ends as a run the turn limit stopped,
 *  "nomarker" says something without a marker, "long" prints many tool lines and an answer of 5000 characters,
 *  "slow" is busy 4 seconds before answering; otherwise the answer is short
 */
CORE::CString
WriteFakeQuestionAgent( const CORE::CString& dir, const char* check )
{
    const CORE::CString path = CORE::CombinePath( dir, "trueforge-agent.sh" );
    WriteFile( path, CORE::CString( "#!/bin/bash\n"
                     "if [ \"$1\" = \"--check\" ]; then " ) + check + "; fi\n"
                     "echo \"$4\" >> \"$(dirname \"$0\")/calls\"\n"
                     "read -r word rest <<< \"$4\"\n"
                     "case \"$word\" in\n"
                     "    fail) echo '> grep x: ok'; echo 'TrueForge stopped at the turn limit before it was done (1 tool calls).'; exit 2 ;;\n"
                     "    nomarker) echo 'text'; exit 0 ;;\n"
                     "    long)\n"
                     "        for i in {1..20}; do echo '> read_file f: ok'; done\n"
                     "        echo '=== ANSWER ==='\n"
                     "        printf 'START-OF-ANSWER'; printf 'x%.0s' {1..4972}; printf 'END-OF-ANSWER\\n'\n"
                     "        exit 0 ;;\n"
                     "    slow) sleep 4 ;;\n"
                     "esac\n"
                     "echo '> glob *: ok'\n"
                     "echo ''\n"
                     "echo '=== ANSWER ==='\n"
                     "echo 'agent answer'\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for docker, for trueforge-ui.sh. Its "run" is the container: it serves the unix socket of the UI, asks
 *  what a container may ask on the LLM socket, then, as a browser, sends requests to the port of the script, and last
 *  replaces the UI socket by a link to a socket outside, as a hostile container could. What happened is written to
 *  "results" next to it; then the container ends
 */
CORE::CString
WriteFakeUiDocker( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "docker" );
    WriteFile( path,
        "#!/usr/bin/env python3\n"
        "import http.client, json, os, socket, socketserver, sys, threading, time\n"
        "from http.server import BaseHTTPRequestHandler\n"
        "here = os.path.dirname(os.path.abspath(__file__))\n"
        "if sys.argv[1] == 'info':\n"
        "    print('[\"name=seccomp\"]'); sys.exit(0)\n"
        "if sys.argv[1] != 'run':\n"
        "    sys.exit(0)\n"
        "arguments = sys.argv[2:]\n"
        "open(os.path.join(here, 'run-args'), 'w').write('\\n'.join(arguments) + '\\n')\n"
        "volumes = {}\n"
        "environment = {}\n"
        "for index, value in enumerate(arguments):\n"
        "    if value == '--volume':\n"
        "        parts = arguments[index + 1].split(':'); volumes[parts[1]] = parts[0]\n"
        "    if value == '--env':\n"
        "        key, _, item = arguments[index + 1].partition('='); environment[key] = item\n"
        "results = open(os.path.join(here, 'results'), 'w')\n"
        "class Server(socketserver.ThreadingMixIn, socketserver.UnixStreamServer):\n"
        "    daemon_threads = True\n"
        "def serve(path, name):\n"
        "    class Handler(BaseHTTPRequestHandler):\n"
        "        def log_message(self, *a): pass\n"
        "        def do_GET(self):\n"
        "            body = (name + ' ' + self.path).encode()\n"
        "            self.send_response(200); self.send_header('Content-Length', str(len(body))); self.end_headers(); self.wfile.write(body)\n"
        "    server = Server(path, Handler)\n"
        "    threading.Thread(target=server.serve_forever, daemon=True).start()\n"
        "ui = os.path.join(volumes['/run/ui'], 'ui.sock')\n"
        "serve(ui, 'ui')\n"
        "class Unix(http.client.HTTPConnection):\n"
        "    def connect(self):\n"
        "        self.sock = socket.socket(socket.AF_UNIX); self.sock.connect(os.path.join(volumes['/run/llm'], 'llm.sock'))\n"
        "def llm(method, path, body=None):\n"
        "    c = Unix('x', timeout=20); c.request(method, path, body=body); r = c.getresponse()\n"
        "    return '%d %s' % (r.status, r.read().decode().replace(chr(10), ' '))\n"
        "results.write('model: ' + llm('GET', '/model') + chr(10))\n"
        "results.write('props: ' + llm('GET', '/props') + chr(10))\n"
        "results.write('chat: ' + llm('POST', '/v1/chat/completions', json.dumps({'model': 'm', 'messages': []})) + chr(10))\n"
        "results.write('other: ' + llm('POST', '/v1/files', '{}') + chr(10))\n"
        "gate = os.path.join(volumes['/run/llm'], 'mcp.sock')\n"
        "results.write('mcp socket: %s %s' % (os.path.exists(gate), environment.get('TF_MCP_SOCKET')) + chr(10))\n"
        "def mcp(method, path, body=None):\n"
        "    c = http.client.HTTPConnection('x', timeout=60); c.sock = socket.socket(socket.AF_UNIX); c.sock.connect(gate)\n"
        "    c.request(method, path, body=body, headers={'Content-Type': 'application/json', 'MCP-Protocol-Version': '2025-11-25'})\n"
        "    r = c.getresponse(); return '%d %s' % (r.status, r.read().decode().replace(chr(10), ' '))\n"
        "def tool(name, arguments):\n"
        "    return mcp('POST', '/llm/mcp', json.dumps({'jsonrpc': '2.0', 'id': 1, 'method': 'tools/call', 'params': {'name': name, 'arguments': arguments}}))\n"
        "if os.path.exists(gate):\n"
        "    results.write('mcp servers: ' + mcp('GET', '/servers') + chr(10))\n"
        "    results.write('mcp status: ' + tool('local_llm_status', {}) + chr(10))\n"
        "    results.write('mcp run: ' + tool('run_and_digest', {'command': 'make', 'working_dir': '/'}) + chr(10))\n"
        "    results.write('mcp read: ' + tool('ask_local_llm', {'question': 'q', 'paths': ['/etc/passwd']}) + chr(10))\n"
        "port = int(environment['TF_UI_PORT'])\n"
        "def browser(label, headers, method='GET'):\n"
        "    for attempt in range(50):\n"
        "        try:\n"
        "            c = http.client.HTTPConnection('127.0.0.1', port, timeout=10); c.request(method, '/page', headers=headers); r = c.getresponse()\n"
        "            results.write('%s: %d %s | %s' % (label, r.status, r.read().decode().strip(), r.getheader('Content-Security-Policy')) + chr(10))\n"
        "            return\n"
        "        except ConnectionRefusedError:\n"
        "            time.sleep(0.1)\n"
        "browser('own', {})\n"
        "browser('same origin', {'Origin': 'http://localhost:%d' % port, 'Host': 'localhost:%d' % port})\n"
        "browser('other host', {'Host': 'attacker.example:%d' % port})\n"
        "browser('other origin', {'Origin': 'http://attacker.example'}, 'POST')\n"
        "outside = os.path.join(here, 'outside.sock')\n"
        "serve(outside, 'OUTSIDE')\n"
        "os.unlink(ui); os.symlink(outside, ui)\n"
        "browser('link', {})\n"
        "results.close()\n" );
    CORE::CProcess::TStringVector args;
    args.push_back( "755" );
    args.push_back( path );
    RunCommand( "chmod", args, CORE::CString::Empty );
    return path;
}

/*-------------------------------------------------------------------------*/

/** A script of llm/clients/, empty when the test application is not told where trueforge-agent.sh is */
CORE::CString
TrueForgeScript( const char* name = "trueforge-agent.sh" )
{
    const CORE::CString script = CORE::GetEnv( "LOCAL_TRUEFORGE_SCRIPT" );
    if ( script.IsNULLOrEmpty() || !CORE::FileExists( script ) )
        return CORE::CString::Empty;
    const CORE::CString path = script.ReplaceSubstr( "trueforge-agent.sh", name );
    return CORE::FileExists( path ) ? path : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** A script of tests/gucefMcpLocalLlm_TestApp/scripts/ of the checkout TrueForgeScript() is in, empty when not there */
CORE::CString
McpTestScript( const char* name )
{
    const CORE::CString path = TrueForgeScript().ReplaceSubstr( "infra/k3s/llm/clients/trueforge-agent.sh",
                                                                CORE::CString( "tests/gucefMcpLocalLlm_TestApp/scripts/" ) + name );
    return !path.IsNULLOrEmpty() && CORE::FileExists( path ) ? path : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Runs python3 -I with the arguments, each quoted, its output to 'outputFile' which is logged on failure. @return its exit code */
Int32
RunPython( const CORE::CString::StringVector& arguments, const CORE::CString& outputFile )
{
    CORE::CString command = "timeout 55 python3 -I";
    for ( size_t i=0; i<arguments.size(); ++i )
        command += " '" + arguments[ i ] + "'";
    CORE::CProcess::TStringVector args;
    args.push_back( "-c" );
    args.push_back( command + " > '" + outputFile + "' 2>&1" );
    const Int32 exitCode = RunCommand( "bash", args, CORE::CString::Empty );
    if ( 0 != exitCode )
    {
        CORE::CString output;
        ReadFile( outputFile, output );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "python3 " + command + " failed: " + output );
    }
    return exitCode;
}

/*-------------------------------------------------------------------------*/

/** The server over HTTP on a free port of 127.0.0.1 with every tool: a pool, agents, a command and a catalogue */
bool
StartHttpServerWithAllTools( CORE::CProcess& process, const CORE::CString& dir, const CORE::CString& llmUrl, CORE::CString& url, CORE::CString& tokenFile )
{
    const UInt16 port = TESTFW::CTlsTestServer::FindFreePort();
    url = "http://127.0.0.1:" + CORE::UInt16ToString( port ) + "/mcp";
    tokenFile = CORE::CombinePath( dir, "mcp-token" );
    const CORE::CString catalogue = CORE::CombinePath( dir, "model-catalogue.json" );
    const CORE::CString agent = WriteFakeTrueForgeAgent( dir, "echo 'ready: image test, shell disabled'; exit 0" );
    if ( !WriteFile( catalogue, "{\"instances\":[]}\n" ) )
        return false;
    CORE::CProcess::TStringVector args;
    args.push_back( "--listen" ); args.push_back( "127.0.0.1:" + CORE::UInt16ToString( port ) );
    args.push_back( "--token-file" ); args.push_back( tokenFile );
    args.push_back( "--endpoint" ); args.push_back( llmUrl );
    args.push_back( "--agent-script" ); args.push_back( CORE::CombinePath( dir, "missing.sh" ) );
    args.push_back( "--trueforge-script" ); args.push_back( agent );
    args.push_back( "--allow-command" ); args.push_back( "make *" );
    args.push_back( "--catalogue-file" ); args.push_back( catalogue );
    process.SetIsolateFromParent( true );
    if ( !process.Launch( FindServer(), args, CORE::CString::Empty, ChildEnvironment() ) )
        return false;
    for ( int i=0; i<500; ++i )
    {
        if ( TESTFW::CTlsTestServer::CanConnect( port ) && CORE::FileExists( tokenFile ) )
            return true;
        MT::ThreadDelay( 20 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Runs a script with bash and waits for it; its output goes to 'outputFile'. @return its exit code */
Int32
RunScript( const CORE::CString& script, const CORE::CString& arguments, const CORE::CString& environment, const CORE::CString& outputFile )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "-c" );
    args.push_back( environment + " timeout 50 bash '" + script + "' " + arguments + " > '" + outputFile + "' 2>&1" );
    return RunCommand( "bash", args, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

/** openharness-agent.sh, empty when the test application is not told where it is */
CORE::CString
OpenHarnessScript( void )
{
    const CORE::CString script = CORE::GetEnv( "LOCAL_OPENHARNESS_SCRIPT" );
    return !script.IsNULLOrEmpty() && CORE::FileExists( script ) ? script : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
PythonAvailable( void )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "--version" );
    return 0 == RunCommand( "python3", args, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

/** Server arguments: one LLM server and the agents; an empty claude script: one that does not exist */
CORE::CProcess::TStringVector
AgentServerArgs( const CORE::CString& dir, const CORE::CString& url, const CORE::CString& claudeScript, const CORE::CString& openHarnessScript )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "--endpoint" );
    args.push_back( url );
    args.push_back( "--agent-script" );
    args.push_back( claudeScript.IsNULLOrEmpty() ? CORE::CombinePath( dir, "missing.sh" ) : claudeScript );
    if ( !openHarnessScript.IsNULLOrEmpty() )
    {
        args.push_back( "--openharness-script" );
        args.push_back( openHarnessScript );
    }
    return args;
}

/*-------------------------------------------------------------------------*/

/** A repository in dir/repo with note.txt committed */
CORE::CString
MakeNoteRepo( const CORE::CString& dir )
{
    const CORE::CString repo = CORE::CombinePath( dir, "repo" );
    CORE::CString::StringVector names, contents;
    names.push_back( "note.txt" );
    contents.push_back( "nobody\n" );
    return MakeRepo( repo, names, contents ) && CommitAll( repo ) ? repo : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
DelegateArgs( const CORE::CString& repo, const char* task, const char* agent = GUCEF_NULL )
{
    CORE::CString json = "{\"repo_dir\":" + Json( repo ) + ",\"task\":" + Json( task );
    if ( GUCEF_NULL != agent )
        json += ",\"agent\":" + Json( agent );
    return json + "}";
}

/*-------------------------------------------------------------------------*/

/** What the actions file of a scripted agent does with a task: a slowjob is busy 60 s, any other task changes a file */
const char* const ScriptedAgentActions = "case \"$3\" in\n"
                                         "    *slowjob*) sleep 60; echo x >> \"$here/finished\" ;;\n"
                                         "    *) sleep 2; echo changed >> note.txt ;;\n"
                                         "esac\n";

/*-------------------------------------------------------------------------*/

/** Server arguments with a scripted agent and a log dir, so that its tasks are kept over a restart */
CORE::CProcess::TStringVector
TaskServerArgs( const CORE::CString& dir, const CORE::CString& url, const char* agentSessions = "1" )
{
    CORE::CProcess::TStringVector args = AgentServerArgs( dir, url, CORE::CString::Empty, CORE::CString::Empty );
    args.push_back( "--trueforge-script" );
    args.push_back( WriteScriptedTrueForgeAgent( dir ) );
    args.push_back( "--log-dir" );
    args.push_back( CORE::CombinePath( dir, "logs" ) );
    args.push_back( "--agent-sessions" );
    args.push_back( agentSessions );
    return args;
}

/*-------------------------------------------------------------------------*/

/** Calls a tool as a client that takes the extension for tasks, and waits for the response of the call */
bool
CallAsTask( CServer& server, const CORE::CString& tool, const CORE::CString& argumentsJson, CORE::CDataNode& response )
{
    return server.Request( "tools/call", "\"name\":" + Json( tool ) + ",\"arguments\":" + argumentsJson,
                           response, TasksCapabilities );
}

/*-------------------------------------------------------------------------*/

/** What tasks/get says about the task; @return false when no response came */
bool
GetTask( CServer& server, const CORE::CString& taskId, CORE::CDataNode& task )
{
    return server.Request( "tasks/get", "\"taskId\":" + Json( taskId ), task, TasksCapabilities );
}

/*-------------------------------------------------------------------------*/

/**
 *  Waits until tasks/get says the task is in the state or names it while it works; up to 30 s.
 *  A state the task ends in is completed, cancelled or failed; text it reports while it works is what it waits for
 */
bool
WaitForTaskState( CServer& server, const CORE::CString& taskId, const char* state, CORE::CDataNode& task )
{
    for ( int i=0; i<120; ++i )      // up to 30 s
    {
        if ( !GetTask( server, taskId, task ) )
            return false;
        if ( state == McpTestResultAttr( task, "status" ) || Contains( McpTestResultAttr( task, "statusMessage" ), state ) )
            return true;
        MT::PrecisionDelay( 250 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the file came to hold the text, within 30 s of the call */
bool
WaitForFileText( const CORE::CString& path, const CORE::CString& wanted )
{
    CORE::CString log;
    for ( int i=0; i<600; ++i )      // up to 30 s
    {
        ReadFile( path, log );
        if ( Contains( log, wanted ) )
            return true;
        MT::PrecisionDelay( 50 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the LLM server answers; the tests that need it are skipped otherwise */
bool
LlmAvailable( CServer& server )
{
    CORE::CString text;
    bool isError = true;
    return server.Call( "local_llm_status", "{}", text, isError ) && !isError;
}

/*-------------------------------------------------------------------------*/

bool
AgentAvailable( void )
{
    return CORE::FileExists( AgentScript() );
}

/*-------------------------------------------------------------------------*/

bool
GitAvailable( void )
{
    CORE::CProcess::TStringVector args;
    args.push_back( "--version" );
    return 0 == RunCommand( "git", args, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

/**
 *  A stand-in for trueforge-agent.sh with --profile: it prints what the script prints (tool call lines, the final
 *  answer, the MCP CALLS line, PROFILE UNAVAILABLE) and exits with its exit codes, as the first word of the last line of
 *  the task says (the lines before it are the note of the server about the copies of sources).
 *  Each run appends to "calls" next to it: the profile, TRUEFORGE_TIME_LIMIT, TRUEFORGE_CALL_TIMEOUT,
 *  LOCAL_LLM_PROFILES_DIR, the scratch directory, the number of entries it held at the start, the task file and its
 *  mode. The task comes as --task-file <path>, never as an argument
 */
CORE::CString
WriteProfileTrueForgeAgent( const CORE::CString& dir )
{
    const CORE::CString path = CORE::CombinePath( dir, "trueforge-agent.sh" );
    WriteFile( path, "#!/bin/bash\n"
                     "if [ \"$1\" = \"--check\" ]; then echo 'ready: image test, shell disabled'; exit 0; fi\n"
                     "here=\"$(dirname \"$0\")\"\n"
                     "work=\"$2\"\n"
                     "[ \"$3\" = \"--profile\" ] || { echo 'not a profile task'; exit 1; }\n"
                     "[ \"$5\" = \"--task-file\" ] && [ $# -eq 6 ] || { echo 'no task file'; exit 1; }\n"
                     "echo \"$4|$TRUEFORGE_TIME_LIMIT|$TRUEFORGE_CALL_TIMEOUT|$LOCAL_LLM_PROFILES_DIR|$work|$(ls -A \"$work\" | wc -l | tr -d ' ')|$6|$(stat -c %a \"$6\" 2>/dev/null || stat -f %Lp \"$6\")\" >> \"$here/calls\"\n"
                     "read -r word rest < <(tail -n 1 \"$6\")\n"
                     "calls() { echo \"MCP CALLS: $1\"; }\n"
                     "case \"$word\" in\n"
                     "    report)\n"
                     "        echo 'MCP server profile: get_portfolio get_quote'\n"
                     "        echo '> get_portfolio {}: ok'\n"
                     "        echo 'MCP profile: call get_quote, 12 bytes'\n"
                     "        echo '> get_quote {}: ok'\n"
                     "        printf '# Report\\nresult \\xc3\\xbc\\n' > \"$work/report.md\"\n"
                     "        mkdir -p \"$work/sub\"; echo x > \"$work/sub/left\"\n"
                     "        echo ''; echo 'summary of the report'\n"
                     "        calls '{\"calls\":{\"get_portfolio\":2,\"get_quote\":1},\"refused\":0,\"limit\":false}'; exit 0 ;;\n"
                     "    answer)\n"
                     "        echo '> get_quote {}: ok'\n"
                     "        echo ''; echo 'first line of the answer'; echo ''; echo 'second line'\n"
                     "        calls '{\"calls\":{\"get_quote\":1},\"refused\":0,\"limit\":false}'; exit 0 ;;\n"
                     "    fail) echo 'TrueForge failed: boom'; calls '{\"calls\":{},\"refused\":0,\"limit\":false}'; exit 1 ;;\n"
                     "    limit)\n"
                     "        echo '> get_quote {}: ok'; echo 'partial' > \"$work/report.md\"\n"
                     "        calls '{\"calls\":{\"get_quote\":3},\"refused\":1,\"limit\":true}'; exit 0 ;;\n"
                     "    turns) echo '> get_quote {}: ok'; echo 'TrueForge stopped at the turn limit before it was done (1 tool calls).'\n"
                     "        calls '{\"calls\":{\"get_quote\":1},\"refused\":0,\"limit\":false}'; exit 2 ;;\n"
                     "    unavailable) echo 'PROFILE UNAVAILABLE: the MCP server of the profile offers none of its tools'; exit 3 ;;\n"
                     "    slow) sleep \"$TRUEFORGE_TIME_LIMIT\"; echo \"Stopped at the time limit of $TRUEFORGE_TIME_LIMIT s.\"\n"
                     "        calls '{\"calls\":{},\"refused\":0,\"limit\":false}'; exit 124 ;;\n"
                     "    hang)\n"
                     "        trap 'echo stopped >> \"$here/stopped\"; kill $!; exit 143' TERM\n"
                     "        sleep 60 > /dev/null 2>&1 &\n"
                     "        wait ;;\n"
                     "    change)\n"
                     "        ls -A \"$work/repo\" | tr '\\n' ' ' > \"$here/copied\"; head -c 300 \"$6\" > \"$here/task-start\"\n"
                     "        echo changed > \"$work/repo/a.txt\"; echo fresh > \"$work/repo/new.txt\"\n"
                     "        printf '* filter=evil diff=evil\\n' > \"$work/repo/.gitattributes\"; printf 'new.txt\\n' > \"$work/repo/.gitignore\"\n"
                     "        echo 'what I did' > \"$work/report.md\"; exit 0 ;;\n"
                     "    big) { printf 'x%.0s' {1..63}; printf '\\xc3\\xa9tail'; } > \"$work/report.md\"; exit 0 ;;\n"
                     "    badutf8) printf 'bad \\xff\\xfe report' > \"$work/report.md\"; echo ''; echo 'answer instead of the file'; exit 0 ;;\n"
                     "    link) ln -s /etc/hosts \"$work/report.md\"; echo ''; echo 'answer instead of the link'; exit 0 ;;\n"
                     "esac\n"
                     "echo ''\n"
                     "echo 'plain answer'\n" );
    return path;
}

/*-------------------------------------------------------------------------*/

/** A profile file in profiles/<name>/ with the members the server reads, and 'extra' members */
bool
WriteProfile( const CORE::CString& profilesDir, const char* name, const char* timeLimit, const char* reportBytes, const char* extra = "" )
{
    const CORE::CString dir = CORE::CombinePath( profilesDir, name );
    CORE::CreateDirs( dir );
    return WriteFile( CORE::CombinePath( dir, "profile.json" ),
                      CORE::CString( "{\"format\":\"GUCEF.McpAgentProfile\",\"version\":1,\"name\":\"" ) + name + "\","
                      "\"upstream\":{\"url\":\"https://127.0.0.1:9/mcp\",\"caFile\":\"/nonexistent/ca.crt\",\"tokenFile\":\"upstream-token\"},"
                      "\"tools\":{\"get_quote\":{\"maxCalls\":3}},\"maxCalls\":10,\"timeLimitSeconds\":" + timeLimit +
                      ",\"maxReportBytes\":" + reportBytes + extra + "}\n" );
}

/*-------------------------------------------------------------------------*/

/** The profiles of the agent task tests: research (60 s, 65536 bytes), small (60 s, 64 bytes) and broken */
CORE::CString
WriteProfiles( const CORE::CString& dir )
{
    const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
    WriteProfile( profiles, "research", "60", "65536" );
    WriteProfile( profiles, "small", "60", "64" );
    WriteProfile( profiles, "broken", "60", "10" );
    return profiles;
}

/*-------------------------------------------------------------------------*/

/** Server arguments with the stand-in agent of profile tasks, the profiles and a log dir */
CORE::CProcess::TStringVector
AgentTaskServerArgs( const CORE::CString& dir, const CORE::CString& url, const CORE::CString& profiles )
{
    CORE::CProcess::TStringVector args = AgentServerArgs( dir, url, CORE::CString::Empty, CORE::CString::Empty );
    args.push_back( "--trueforge-script" );
    args.push_back( WriteProfileTrueForgeAgent( dir ) );
    args.push_back( "--log-dir" );
    args.push_back( CORE::CombinePath( dir, "logs" ) );
    args.push_back( "--profiles-dir" );
    args.push_back( profiles );
    args.push_back( "--agent-sessions" );
    args.push_back( "1" );
    return args;
}

/*-------------------------------------------------------------------------*/

CORE::CString
AgentTaskArgs( const char* profile, const CORE::CString& task, const CORE::CString& extra = CORE::CString::Empty )
{
    return "{\"profile\":" + Json( profile ) + ",\"task\":" + Json( task ) + extra + "}";
}

/*-------------------------------------------------------------------------*/

/** Calls run_agent_task and waits for its response; 'structured' is its structuredContent, empty when it has none */
bool
CallAgentTask( CServer& server, const CORE::CString& argumentsJson, CORE::CString& text, bool& isError, CORE::CDataNode& structured )
{
    CORE::CDataNode response;
    if ( !server.Request( "tools/call", "\"name\":\"run_agent_task\",\"arguments\":" + argumentsJson, response, "{}", 180000 ) )
        return false;
    text = McpTestFirstText( response.FindChild( "result" ) );
    isError = McpTestResultAttr( response, "isError" ) == "true" || GUCEF_NULL != response.FindChild( "error" );
    const CORE::CDataNode* content = McpTestResultChild( response, "structuredContent" );
    structured = GUCEF_NULL != content ? *content : CORE::CDataNode();
    return true;
}

/*-------------------------------------------------------------------------*/

/** The last line of the "calls" file of the stand-in agent, split at | */
CORE::CString::StringVector
LastAgentCall( const CORE::CString& dir )
{
    CORE::CString calls;
    ReadFile( CORE::CombinePath( dir, "calls" ), calls );
    CORE::CString::StringVector lines = calls.Trim( false ).ParseElements( '\n', false );
    return lines.empty() ? CORE::CString::StringVector() : lines[ lines.size()-1 ].ParseElements( '|', true );
}

/*-------------------------------------------------------------------------*/

/** The task directories below logs/agent-tasks */
CORE::CString::StringVector
AgentTaskDirs( const CORE::CString& dir )
{
    CORE::CString::StringVector names;
    CORE::CFileSystemIterator iterator;
    const CORE::CString root = CORE::CombinePath( CORE::CombinePath( dir, "logs" ), "agent-tasks" );
    if ( iterator.FindFirst( root ) )
    {
        do
        {
            const CORE::CString name = iterator.GetResourceName();
            if ( iterator.IsADirectory() && name != "." && name != ".." )
                names.push_back( name );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    std::sort( names.begin(), names.end() );
    return names;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Manual checks with a real model, which no test here has (a server with --trueforge-script, base_dir the repository):
 *
 *    - "Which classes derive from CILogger?" without "agentic": CMultiLogger, CUserActionLogger, CStdLogger,
 *      CIConsoleLogger, CAndroidSystemLogger, CLoggingTask and AssetWorkbenchLib CReportLogger are all named with
 *      file:line, the result is under 3000 characters and comes within 90 s
 *    - the same with "agentic": false and paths "platform/\*\*\/include/\*.h": the result states that files were not shown
 *    - "Map the tools of this file, their parameters and slot handling" on gucefMcpLocalLlm_Tools.cpp, with and without
 *      "agentic": false: compare time, correctness and result size. The direct answer is several times faster
 */
void
PerformMcpLocalLlmTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpLocalLlm" );

    // the responses of the server are parsed with the JSON codec
    const bool hasServer = !FindServer().IsNULLOrEmpty() && McpTestJsonAvailable();
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const bool hasBash = false;
    #else
    const bool hasBash = true;
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: The tool list: the delegate tools only with an agent script, run_and_digest only when commands are allowed" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Tools" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString agent = CORE::CombinePath( dir, "agent.sh" );      // only has to exist
            ASSERT_TRUE( WriteFile( agent, "#!/bin/bash\n" ) );
            {
                CServer server;
                ASSERT_TRUE( server.Start( ServerArgs( CORE::CString::Empty, false, CORE::CombinePath( dir, "missing.sh" ) ) ) );
                ASSERT_TRUE( server.ToolNames() == "ask_local_llm,local_llm_status," );
                ASSERT_TRUE( server.Stop() );
            }
            {
                CServer server;
                ASSERT_TRUE( server.Start( ServerArgs( CORE::CString::Empty, false, agent ) ) );
                ASSERT_TRUE( server.ToolNames() == "ask_local_llm,delegate_batch,delegate_to_local_llm,local_llm_status," );
                ASSERT_TRUE( server.Stop() );
            }
            {
                CServer server;
                ASSERT_TRUE( server.Start( ServerArgs( CORE::CString::Empty, true, agent ) ) );
                ASSERT_TRUE( server.ToolNames() == "ask_local_llm,delegate_batch,delegate_to_local_llm,local_llm_status,run_and_digest," );
                ASSERT_TRUE( server.Stop() );
            }
            {
                // no LLM server configured: only what works without one
                CServer server;
                CORE::CProcess::TStringVector args;
                args.push_back( "--agent-script" );
                args.push_back( agent );
                args.push_back( "--allow-command" );
                args.push_back( "true" );
                CORE::CProcess::TStringMap environment;
                environment[ "LOCAL_LLM_URL" ] = "";
                environment[ "LOCAL_LLM_URLS" ] = "";
                environment[ "LOCAL_LLM_EPHEMERAL_URLS" ] = "";
                ASSERT_TRUE( server.Start( args, environment ) );
                ASSERT_TRUE( server.ToolNames() == "local_llm_status,run_and_digest," );
                CORE::CString text;
                bool isError = false;
                ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "No LLM server is configured" ) );
                ASSERT_TRUE( server.Stop() );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: GCC and Clang errors are counted once, with fatal errors, failed targets and warnings" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Gcc" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CombinePath( dir, "logs" ), true ) ) );
            const CORE::CString log =
                "[1/3] Building CXX object src/a.cpp.o\n"
                "FAILED: src/CMakeFiles/app.dir/a.cpp.o\n" +
                dir + "/src/a.cpp:10:5: error: 'foo' was not declared in this scope\n" +
                dir + "/src/a.cpp:10:5: error: 'foo' was not declared in this scope\n" +
                dir + "/src/b.cpp:3:1: warning: unused variable 'x' [-Wunused-variable]\n"
                "In file included from /elsewhere/c.cpp:1:\n"
                "/elsewhere/c.h:7:12: fatal error: missing.h: No such file or directory\n"
                "\x1b[1;31mclang: error: linker command failed with exit code 1\x1b[0m\n"
                "ninja: build stopped: subcommand failed.\n";
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( Digest( server, dir, script, "gcc.log", log, "1", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "Failed (exit 1" ) );
            ASSERT_TRUE( Contains( text, "Errors: 4 (3 distinct)" ) );
            ASSERT_TRUE( Contains( text, "  src/a.cpp:10:5: 'foo' was not declared in this scope [x2]" ) );     // relative to working_dir
            ASSERT_TRUE( Contains( text, "/elsewhere/c.h:7:12: fatal: missing.h: No such file or directory" ) );
            ASSERT_TRUE( Contains( text, "clang: error: linker command failed with exit code 1" ) );             // colour codes removed
            ASSERT_TRUE( Contains( text, "Failed targets (1):\n  src/CMakeFiles/app.dir/a.cpp.o" ) );
            ASSERT_TRUE( Contains( text, "Warnings: 1 (1 distinct)\n  src/b.cpp:3:1: unused variable 'x' [-Wunused-variable]" ) );
            ASSERT_FALSE( Contains( text, "In file included from" ) );

            // run in a build directory: the sources next to it are shown as ../
            const CORE::CString buildDir = CORE::CombinePath( dir, "build" );
            CORE::CreateDirs( buildDir );
            ASSERT_TRUE( Digest( server, dir, script, "build.log", dir + "/src/a.cpp:4:2: error: expected ';'\n", "1", text, isError, buildDir ) );
            ASSERT_TRUE( Contains( text, "  ../src/a.cpp:4:2: expected ';'" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: MSVC compiler and linker errors, MSBuild project suffixes" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Msvc" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CombinePath( dir, "logs" ), true ) ) );
            const CORE::CString log =
                "C:\\src\\app\\main.cpp(12,7): error C2065: 'count': undeclared identifier [C:\\src\\app\\app.vcxproj]\n"
                "C:\\src\\app\\main.cpp(12,7): error C2065: 'count': undeclared identifier [C:\\src\\app\\app.vcxproj]\n"
                "C:\\src\\app\\util.h(40): warning C4996: 'strcpy': This function may be unsafe. [C:\\src\\app\\app.vcxproj]\n"
                "C:\\src\\app\\gen.cpp(1): fatal error C1083: Cannot open include file: 'gen.h': No such file or directory\n"
                "main.obj : error LNK2019: unresolved external symbol \"void __cdecl run(void)\" referenced in function main\n"
                "LINK : fatal error LNK1120: 1 unresolved externals\n";
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( Digest( server, dir, script, "msvc.log", log, "1", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "Errors: 5 (4 distinct)" ) );
            ASSERT_TRUE( Contains( text, "C:\\src\\app\\main.cpp:12:7: C2065: 'count': undeclared identifier [x2]" ) );
            ASSERT_TRUE( Contains( text, "C:\\src\\app\\gen.cpp:1: fatal C1083: Cannot open include file" ) );
            ASSERT_TRUE( Contains( text, "main.obj: error LNK2019: unresolved external symbol" ) );
            ASSERT_TRUE( Contains( text, "LINK: fatal error LNK1120: 1 unresolved externals" ) );
            ASSERT_TRUE( Contains( text, "C:\\src\\app\\util.h:40: C4996: 'strcpy': This function may be unsafe." ) );
            ASSERT_FALSE( Contains( text, "vcxproj" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: CMake messages, GNU ld, make, exceptions" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_CMake" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CombinePath( dir, "logs" ), true ) ) );
            const CORE::CString log =
                "-- Configuring incomplete, errors occurred!\n"
                "CMake Error at CMakeLists.txt:12 (add_executable):\n"
                "  Cannot find source file:\n"
                "\n"
                "    src/missing.cpp\n"
                "\n"
                "CMake Warning (dev) at cmake/deps.cmake:3 (message):\n"
                "  Policy CMP0048 is not set\n"
                "\n"
                "/usr/bin/ld: obj/a.o: in function `main':\n"
                "a.cpp:(.text+0x1f): undefined reference to `helper()'\n"
                "/usr/bin/ld: cannot find -lfoo: No such file or directory\n"
                "make[2]: *** [CMakeFiles/app.dir/build.make:97: app] Error 1\n"
                "ModuleNotFoundError: No module named 'yaml'\n"
                "java.lang.IllegalStateException: not ready\n";
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( Digest( server, dir, script, "cmake.log", log, "2", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "CMakeLists.txt:12: Cannot find source file: src/missing.cpp" ) );
            ASSERT_TRUE( Contains( text, "cmake/deps.cmake:3: Policy CMP0048 is not set" ) );
            ASSERT_TRUE( Contains( text, "a.cpp: undefined reference to `helper()'" ) );
            ASSERT_TRUE( Contains( text, "/usr/bin/ld: cannot find -lfoo" ) );
            ASSERT_TRUE( Contains( text, "Failed targets (1):\n  CMakeFiles/app.dir/build.make:97: app" ) );
            ASSERT_TRUE( Contains( text, "ModuleNotFoundError: No module named 'yaml'" ) );
            ASSERT_TRUE( Contains( text, "java.lang.IllegalStateException: not ready" ) );
            ASSERT_FALSE( Contains( text, "Configuring incomplete" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: CTest and GUCEF test framework failures, test summary" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Tests" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CombinePath( dir, "logs" ), true ) ) );
            const CORE::CString log =
                "Test project /work/build\n"
                "    Start 1: core\n"
                "1/3 Test #1: core .............................   Passed    0.10 sec\n"
                "2026-11-11T08:00:00.000Z|1|ERROR|NORMAL|    ASSERTION FAILED: value == 3 at /work/tests/TestCore.cpp:88\n"
                "2026-11-11T08:00:00.000Z|1|WARNING|NORMAL|  Test END: Test: core values - FAILED (1 failures)\n"
                "67% tests passed, 1 tests failed out of 3\n"
                "\n"
                "Total Test time (real) =   0.35 sec\n"
                "\n"
                "The following tests FAILED:\n"
                "\t  2 - net (Failed)\n"
                "Errors while running CTest\n";
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( Digest( server, dir, script, "ctest.log", log, "8", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "/work/tests/TestCore.cpp:88: ASSERTION FAILED: value == 3" ) );
            ASSERT_TRUE( Contains( text, "Failed tests (2):\n  Test: core values - FAILED (1 failures)\n  2 - net (Failed)" ) );
            ASSERT_TRUE( Contains( text, "Tests: 67% tests passed, 1 tests failed out of 3" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: success, the full log is kept, refused commands do not run" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Run" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );
            const CORE::CString logDir = CORE::CombinePath( dir, "logs" );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( logDir, true ) ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( Digest( server, dir, script, "ok.log", "[2/2] Linking CXX executable app\nall good\n", "0", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "Succeeded (exit 0" ) );
            ASSERT_TRUE( Contains( text, "2 lines of output" ) );
            ASSERT_FALSE( Contains( text, "Errors" ) );

            // the full output is in the log that the result names
            const std::string result = text.STL_String();
            const size_t logAt = result.find( "full log: " );
            ASSERT_TRUE( std::string::npos != logAt );
            const size_t logEnd = result.find( ')', logAt );
            const CORE::CString logPath = result.substr( logAt + 10, logEnd - logAt - 10 );
            CORE::CString logContent;
            ASSERT_TRUE( ReadFile( logPath, logContent ) );
            ASSERT_TRUE( Contains( logContent, "all good" ) && Contains( logContent, "$ bash " ) );

            // not run: neither the wrong program nor the allowed program with a shell around it
            const CORE::CString marker = CORE::CombinePath( dir, "marker" );
            ASSERT_TRUE( server.Call( "run_and_digest", "{\"command\":" + Json( "touch " + marker ) + ",\"working_dir\":" + Json( dir ) + "}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "not allowed" ) );
            ASSERT_TRUE( server.Call( "run_and_digest", "{\"command\":" + Json( "sh -c 'bash x/print-log.sh y; touch " + marker + "'" ) + ",\"working_dir\":" + Json( dir ) + "}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "not allowed" ) );
            ASSERT_FALSE( CORE::FileExists( marker ) );

            // the pattern allows bash with the script; the rest is passed as arguments, never to a shell
            ASSERT_TRUE( server.Call( "run_and_digest", "{\"command\":" + Json( "bash " + script + " " + CORE::CombinePath( dir, "ok.log" ) + " 0 ; touch " + marker ) + ",\"working_dir\":" + Json( dir ) + "}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_FALSE( CORE::FileExists( marker ) );

            ASSERT_TRUE( server.Call( "run_and_digest", "{\"command\":\"bash x/print-log.sh\",\"working_dir\":\"/nonexistent/dir\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "working_dir" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Invalid arguments are refused before any LLM is used" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Invalid" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );

            const CORE::CString agent = CORE::CombinePath( dir, "agent.sh" );      // only has to exist
            ASSERT_TRUE( WriteFile( agent, "#!/bin/bash\n" ) );
            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--endpoint" );
            args.push_back( "http://127.0.0.1:9" );     // nothing listens there
            args.push_back( "--agent-script" );
            args.push_back( agent );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":\"/nonexistent/dir\",\"task\":\"x\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "repo_dir" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( dir ) + ",\"task\":\"   \"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "task is empty" ) );
            ASSERT_TRUE( server.Call( "delegate_batch", "{\"repo_dir\":" + Json( dir ) + ",\"tasks\":[\"a\",\"\"]}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "task 2 is empty" ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\" \",\"paths\":[\"a\"]}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "question is empty" ) );

            // a valid request with no usable server says so, so the caller does the work itself
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( dir ) + ",\"task\":\"x\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "No local LLM server is usable" ) && Contains( text, "http://127.0.0.1:9 (this machine): not reachable" ) );
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "Delegation is not available" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Endpoint order: this machine, then the others, then ephemeral ones of other machines; unreachable ones are not checked again at once" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Endpoints" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "a.txt" ), "text\n" ) );

            // documentation address ranges (RFC 5737): never this machine, nothing answers there
            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--ephemeral-endpoint" );
            args.push_back( "http://192.0.2.1:8080" );
            args.push_back( "--endpoint" );
            args.push_back( "http://198.51.100.1:8080" );
            args.push_back( "--endpoint" );
            args.push_back( "http://127.0.0.1:9" );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "1. http://127.0.0.1:9 (this machine): not reachable" ) );
            ASSERT_TRUE( Contains( text, "2. http://198.51.100.1:8080: not reachable" ) );
            ASSERT_TRUE( Contains( text, "3. http://192.0.2.1:8080 (ephemeral: not always on): not reachable" ) );

            // just checked: the next request does not wait for them again
            const UInt64 start = MT::PrecisionTickCount();
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"q\",\"paths\":[\"a.txt\"],\"base_dir\":" + Json( dir ) + "}", text, isError ) );
            const UInt64 elapsedMs = ( MT::PrecisionTickCount() - start ) * 1000 / MT::PrecisionTimerResolution();
            ASSERT_TRUE( isError && Contains( text, "No local LLM server is usable" ) );
            ASSERT_TRUE( Contains( text, "2. http://198.51.100.1:8080: not reachable" ) && Contains( text, "s ago" ) );
            ASSERT_TRUE( elapsedMs < 2000 );
            ASSERT_TRUE( server.Stop() );

            // on the ephemeral machine itself its endpoint is this machine's, and comes first
            CServer onEphemeral;
            args.clear();
            args.push_back( "--endpoint" );
            args.push_back( "http://198.51.100.1:8080" );
            args.push_back( "--ephemeral-endpoint" );
            args.push_back( "http://127.0.0.1:9" );
            ASSERT_TRUE( onEphemeral.Start( args ) );
            ASSERT_TRUE( onEphemeral.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "1. http://127.0.0.1:9 (this machine): not reachable" ) );
            ASSERT_TRUE( Contains( text, "2. http://198.51.100.1:8080: not reachable" ) );
            ASSERT_FALSE( Contains( text, "ephemeral" ) );
            ASSERT_TRUE( onEphemeral.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Model routing: a call naming a model goes to a server running it, the configured model is preferred, unknown models are refused" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Models" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "a.txt" ), "text\n" ) );
            const CORE::CString ask = "{\"question\":\"q\",\"paths\":[\"a.txt\"],\"base_dir\":" + Json( dir );

            CFakeLlamaServer serverA( "model-a" );
            CFakeLlamaServer serverB( "Model-B" );
            ASSERT_TRUE( serverA.Start() );
            ASSERT_TRUE( serverB.Start() );

            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--endpoint" );
            args.push_back( serverA.GetUrl() );
            args.push_back( "--endpoint" );
            args.push_back( serverB.GetUrl() );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "Models: model-a (1 server, 1 idle slot), Model-B (1 server, 1 idle slot)" ) );

            // named: only that server, the name is matched without case; each request names the model of its server
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"model\":\"model-b\"}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "answer from Model-B" ) && Contains( text, "(direct, 1 file, " ) );
            ASSERT_TRUE( serverB.GetRequestedModels() == "Model-B," );
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"model\":\"MODEL-A\"}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) );

            // not named: the first server
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + "}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) );
            ASSERT_TRUE( serverA.GetRequestedModels() == "model-a,model-a," );

            // a model no server runs: refused, with the models there are
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"model\":\"model-c\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "No reachable LLM server runs model 'model-c'" ) );
            ASSERT_TRUE( Contains( text, "Reachable models: model-a (1 server, 1 idle slot), Model-B (1 server, 1 idle slot)" ) );

            // the server of a model is gone: its model is refused, the other still works
            serverB.Stop();
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"model\":\"model-b\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "No reachable LLM server runs model 'model-b'" ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", ask + "}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) );
            ASSERT_TRUE( server.Stop() );
            ASSERT_TRUE( serverB.Start() );

            // --model: preferred when a call names none; any other when no server runs it
            CServer preferring;
            args.push_back( "--model" );
            args.push_back( "model-b" );
            CORE::CProcess::TStringVector argsB = args;
            argsB[ 3 ] = serverB.GetUrl();
            ASSERT_TRUE( preferring.Start( argsB ) );
            ASSERT_TRUE( preferring.Call( "ask_local_llm", ask + "}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from Model-B" ) );
            ASSERT_TRUE( preferring.Stop() );
            CServer fallback;
            argsB[ 5 ] = "model-x";
            ASSERT_TRUE( fallback.Start( argsB ) );
            ASSERT_TRUE( fallback.Call( "ask_local_llm", ask + "}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) );
            ASSERT_TRUE( fallback.Stop() );

            #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
            // the agent of a delegation gets the server and the model of that server
            const CORE::CString agent = CORE::CombinePath( dir, "agent.sh" );
            ASSERT_TRUE( WriteFile( agent, "#!/bin/bash\necho \"agent url=$LOCAL_LLM_URL model=$LOCAL_LLM_MODEL\"\n" ) );
            CServer delegating;
            argsB.resize( 4 );
            argsB.push_back( "--agent-script" );
            argsB.push_back( agent );
            ASSERT_TRUE( delegating.Start( argsB ) );
            ASSERT_TRUE( delegating.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( dir ) + ",\"task\":\"t\",\"model\":\"model-b\"}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent url=" + serverB.GetUrl() + " model=Model-B" ) );
            ASSERT_TRUE( delegating.Call( "delegate_batch", "{\"repo_dir\":" + Json( dir ) + ",\"tasks\":[\"t1\",\"t2\"],\"model\":\"model-a\"}", text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "2 of 2 tasks succeeded" ) );
            ASSERT_TRUE( Contains( text, "[1] ok (" + serverA.GetUrl() ) && Contains( text, "[2] ok (" + serverA.GetUrl() ) );
            ASSERT_FALSE( Contains( text, "model=Model-B" ) );
            ASSERT_TRUE( delegating.Stop() );
            #endif
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A direct question is sent as exactly one JSON object; a server that refuses a request is quoted with its reason" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Refusal" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "a.txt" ), "text\n" ) );
            const CORE::CString ask = "{\"question\":\"q\",\"paths\":[\"a.txt\"],\"base_dir\":" + Json( dir ) + "}";

            CFakeLlamaServer strict( "model-a" );
            ASSERT_TRUE( strict.Start() );
            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--endpoint" );
            args.push_back( strict.GetUrl() );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = true;
            // the request holds a number with a fraction (temperature): the text ends with the object all the same
            ASSERT_TRUE( server.Call( "ask_local_llm", ask, text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) );

            strict.SetRefusal( "{\"error\":{\"type\":\"invalid_request_error\",\"message\":\"Extra data: line 1 column 606\\nmore\"}}" );
            ASSERT_TRUE( server.Call( "ask_local_llm", ask, text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "(HTTP status 400: Extra data: line 1 column 606 more)" ) );

            // a body that is not JSON is quoted as it is, a long one is cut
            std::string longBody = "the request is refused ";
            longBody.append( 2000, 'x' );
            strict.SetRefusal( CORE::CString( longBody ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", ask, text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "HTTP status 400: the request is refused xxx" ) );
            ASSERT_TRUE( text.Length() < 600 );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The endpoints file is read again when it changes: servers come and go without a restart" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_EndpointsFile" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString file = CORE::CombinePath( dir, "endpoints" );

            CFakeLlamaServer serverA( "model-a" );
            CFakeLlamaServer serverB( "model-b" );
            ASSERT_TRUE( serverA.Start() );
            ASSERT_TRUE( serverB.Start() );
            ASSERT_TRUE( WriteFile( file, "# the servers\n" + serverA.GetUrl() + "\n" ) );

            // only the servers of the file: not those the environment of the tests names
            CORE::CProcess::TStringMap environment;
            environment[ "LOCAL_LLM_URL" ] = "";
            environment[ "LOCAL_LLM_URLS" ] = "";
            environment[ "LOCAL_LLM_EPHEMERAL_URLS" ] = "";
            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--endpoints-file" );
            args.push_back( file );
            ASSERT_TRUE( server.Start( args, environment ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "model-a" ) && !Contains( text, "model-b" ) );

            // another size, so the change shows also within the resolution of the file time
            MT::ThreadDelay( 20 );
            ASSERT_TRUE( WriteFile( file, serverB.GetUrl() + "/\n  ephemeral " + serverA.GetUrl() + "   # a workstation\n" ) );
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            // both are on this machine, in the order of the file; an ephemeral server on this machine counts as this machine's
            ASSERT_TRUE( Contains( text, CORE::CString( "1. " ) + serverB.GetUrl() + " (this machine)" ) );
            ASSERT_TRUE( Contains( text, CORE::CString( "2. " ) + serverA.GetUrl() + " (this machine)" ) );

            // a file that is gone lists no server
            ASSERT_TRUE( CORE::DeleteFile( file ) );
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( Contains( text, "model-a" ) || Contains( text, "model-b" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Serving HTTP and HTTPS: clients with the token are served on both, without it refused; SIGTERM stops the server" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            GUCEF_TESTFW_SKIP_IF( !TESTFW::CTlsTestCerts::IsToolAvailable(), "the openssl command line tool is not available" );
            TESTFW::CTlsTestCerts certs;
            GUCEF_TESTFW_SKIP_IF( !certs.IsReady(), "the test certificates could not be made" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Http" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString tokenFile = CORE::CombinePath( dir, "token" );

            CFakeLlamaServer llama( "model-a" );
            ASSERT_TRUE( llama.Start() );

            const UInt16 plainPort = TESTFW::CTlsTestServer::FindFreePort();
            UInt16 tlsPort = TESTFW::CTlsTestServer::FindFreePort();
            for ( int i=0; i<10 && tlsPort == plainPort; ++i )
                tlsPort = TESTFW::CTlsTestServer::FindFreePort();
            CORE::CProcess::TStringVector args;
            args.push_back( "--listen" ); args.push_back( "127.0.0.1:" + CORE::UInt16ToString( plainPort ) );
            args.push_back( "--listen-tls" ); args.push_back( "127.0.0.1:" + CORE::UInt16ToString( tlsPort ) );
            args.push_back( "--tls-cert" ); args.push_back( certs.GetPath( "good.crt" ) );
            args.push_back( "--tls-key" ); args.push_back( certs.GetPath( "good.key" ) );
            args.push_back( "--token-file" ); args.push_back( tokenFile );
            args.push_back( "--endpoint" ); args.push_back( llama.GetUrl() );
            CORE::CProcess process;
            process.SetIsolateFromParent( true );
            ASSERT_TRUE( process.Launch( FindServer(), args, CORE::CString::Empty, ChildEnvironment() ) );
            bool listening = false;
            for ( int i=0; i<500 && !listening; ++i )
            {
                listening = TESTFW::CTlsTestServer::CanConnect( plainPort ) && TESTFW::CTlsTestServer::CanConnect( tlsPort );
                if ( !listening )
                    MT::ThreadDelay( 20 );
            }
            ASSERT_TRUE( listening );

            // the token file was made for the owner only
            CORE::CString token;
            ASSERT_TRUE( ReadFile( tokenFile, token ) );
            token = token.Trim( true ).Trim( false );
            ASSERT_TRUE( token.Length() >= 32 );

            const CORE::CString initialize = "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"initialize\",\"params\":{\"protocolVersion\":\"2025-11-25\","
                                             "\"capabilities\":{},\"clientInfo\":{\"name\":\"test\",\"version\":\"1\"}}}";
            const CORE::CString status = "{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"tools/call\",\"params\":{\"name\":\"local_llm_status\",\"arguments\":{}}}";
            const CORE::CString urls[] = { "http://127.0.0.1:" + CORE::UInt16ToString( plainPort ) + "/mcp", "https://localhost:" + CORE::UInt16ToString( tlsPort ) + "/mcp" };
            for ( int u=0; u<2; ++u )
            {
                CORE::CString text;
                ASSERT_TRUE( 200 == McpHttpPost( urls[ u ], token, initialize, certs.GetPath( "ca.crt" ), text ) );
                ASSERT_TRUE( Contains( text, "They run on the machine " ) );
                ASSERT_TRUE( 200 == McpHttpPost( urls[ u ], token, status, certs.GetPath( "ca.crt" ), text ) );
                ASSERT_TRUE( Contains( text, "model-a" ) );
                ASSERT_TRUE( 401 == McpHttpPost( urls[ u ], "wrong", status, certs.GetPath( "ca.crt" ), text ) );
            }

            // a client that does not trust the certificate gets no answer over HTTPS
            CORE::CString text;
            ASSERT_TRUE( 200 != McpHttpPost( urls[ 1 ], token, status, certs.GetPath( "other_ca.crt" ), text ) );

            ASSERT_TRUE( process.Terminate( true, 15000 ) );
            ASSERT_FALSE( process.IsRunning() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Serving options that do not fit together are refused at start" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            const char* sets[][ 4 ] = { { "--listen", "127.0.0.1:1", GUCEF_NULL, GUCEF_NULL },
                                        { "--listen-tls", "127.0.0.1:1", "--token-file", "/nonexistent/token" },
                                        { "--listen", "nowhere", "--token-file", "/nonexistent/token" } };
            for ( int i=0; i<3; ++i )
            {
                CORE::CProcess::TStringVector args;
                for ( int a=0; a<4 && GUCEF_NULL != sets[ i ][ a ]; ++a )
                    args.push_back( sets[ i ][ a ] );
                CORE::CProcess process;
                process.SetIsolateFromParent( true );
                ASSERT_TRUE( process.Launch( FindServer(), args, CORE::CString::Empty, ChildEnvironment() ) );
                Int32 exitCode = 0;
                ASSERT_TRUE( process.WaitForExit( 30000, exitCode ) );
                ASSERT_TRUE( 0 != exitCode );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: list_local_models and local_llm_status report the model catalogue and its measured rates; without a switch command nothing is switched" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Catalogue" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString catalogue = CORE::CombinePath( dir, "model-catalogue.json" );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );

            CServer server;
            ASSERT_TRUE( server.Start( CatalogueServerArgs( llm.GetUrl(), catalogue, CORE::CString::Empty, dir ) ) );
            ASSERT_TRUE( server.ToolNames() == "ask_local_llm,list_local_models,local_llm_status,switch_local_model," );

            // no catalogue yet: said so, and status works without it
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( server.Call( "list_local_models", "{}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "is not available" ) );
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( isError || Contains( text, "Measured token rates" ) );

            ASSERT_TRUE( WriteCatalogue( catalogue, llm.GetUrl() ) );
            ASSERT_TRUE( server.Call( "list_local_models", "{}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "This MCP server cannot switch models. The MCP service of these nodes can: node-a" ) );
            ASSERT_TRUE( Contains( text, "instance llama-server on node node-a: 2 GPU(s), 48000 MiB VRAM" ) );
            ASSERT_TRUE( Contains( text, "loaded per catalogue: profile small, model model-a, engine llama.cpp, 1 of 1 replicas ready" ) );
            ASSERT_TRUE( Contains( text, "now (" + llm.GetUrl() + "): model model-a, 0 of 1 slots busy" ) );
            ASSERT_TRUE( Contains( text, "small [loaded]: the small model" ) );
            ASSERT_TRUE( Contains( text, "read 1234.5 tok/s, generate 56.7 tok/s (llama.cpp, 4012 prompt and 256 generated tokens, measured 2020-01-02T03:04:05Z, build b1234)" ) );
            // a measurement with another engine is shown as that, and does not stand in
            ASSERT_TRUE( Contains( text, "read 999.0 tok/s, generate 11.0 tok/s (basalt" ) );
            ASSERT_TRUE( Contains( text, "not measured with llama.cpp on this instance" ) );
            ASSERT_TRUE( Contains( text, "not known to be downloaded (112 GB, needs allow_download)" ) );
            ASSERT_TRUE( Contains( text, "profiles that do not fit:\n    huge: needs 90000 MiB VRAM, has 48000" ) );
            ASSERT_TRUE( Contains( text, "instance llama-server-off on node off" ) && Contains( text, "(switched off)" ) );
            ASSERT_TRUE( Contains( text, "cannot be switched: setup.sh would move it" ) );
            // the other instances have no measurements of their own
            ASSERT_TRUE( Contains( text, "without a profile:\n    not measured with llama.cpp on this instance" ) );

            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "Measured token rates:\n  " + llm.GetUrl() + " (llama-server on node-a): read 1234.5 tok/s, generate 56.7 tok/s" ) );

            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "This MCP server cannot switch models" ) && Contains( text, "node-a" ) );
            ASSERT_TRUE( server.Stop() );

            // a switch command without a catalogue is refused at start
            CORE::CProcess::TStringVector args;
            args.push_back( "--switch-command" );
            args.push_back( CORE::CombinePath( dir, "model.sh" ) );
            CServer refused;
            ASSERT_TRUE( refused.Start( args, CORE::CProcess::TStringMap() ) );
            ASSERT_FALSE( refused.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: switch_local_model passes only catalogue names to the switch command and refuses unfit, undownloaded, busy and unknown cases" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Switch" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString catalogue = CORE::CombinePath( dir, "model-catalogue.json" );
            const CORE::CString script = WriteSwitchScript( dir );
            const CORE::CString calls = CORE::CombinePath( dir, "calls" );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            ASSERT_TRUE( WriteCatalogue( catalogue, llm.GetUrl() ) );

            CServer server;
            ASSERT_TRUE( server.Start( CatalogueServerArgs( llm.GetUrl(), catalogue, script, dir ) ) );
            CORE::CString text;
            bool isError = false;

            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server-nope", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "There is no instance 'llama-server-nope'. Instances: llama-server, llama-server-box" ) );
            const char* unknown[] = { "nope", "small; touch pwned", "--help", "$(id)", "auto", "" };
            for ( int i=0; i<6; ++i )
            {
                ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", unknown[ i ] ), text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "There is no model profile" ) );
            }
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "huge", ",\"force\":true,\"allow_download\":true" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "Profile huge does not fit llama-server: needs 90000 MiB VRAM" ) );
            // not even a name the catalogue lists, when it is not safe as an argument
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "bad;name" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "cannot be passed on" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "big" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "not known to be downloaded" ) && Contains( text, "allow_download=true" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server-stuck", "small", ",\"force\":true" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "cannot be switched: setup.sh would move it" ) );

            llm.SetBusy( true );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "it is busy: 1 of 1 request slots are processing" ) && Contains( text, "force=true" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server-box", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "whether it is busy cannot be told: it is not reachable" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server-off", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "it is switched off" ) );
            ASSERT_FALSE( CORE::FileExists( calls ) );          // nothing ran so far

            // forced, and the instance and node go along for an instance that is not the main one
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "small", ",\"force\":true" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "The switch command finished: llama-server on node-a to profile small (exit 0" ) );
            ASSERT_TRUE( Contains( text, "The server answers now, model model-a." ) && Contains( text, "LLM server ready." ) );
            llm.SetBusy( false );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server-box", "small", ",\"force\":true" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "The server does not answer at this moment" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "big", ",\"allow_download\":true" ), text, isError ) );
            ASSERT_FALSE( isError );
            CORE::CString content;
            ASSERT_TRUE( ReadFile( calls, content ) );
            ASSERT_TRUE( content == "use small\nuse small --instance box --node box\nuse big\n" );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "pwned" ) ) );

            // the catalogue is older than the switch: its rates are not those of the server
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "does not have its present model yet" ) && !Contains( text, "1234.5" ) );
            ASSERT_TRUE( server.Call( "list_local_models", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "This MCP server can switch models" ) && Contains( text, "switched by this server after the catalogue was written" ) );

            // a failure shows the end of the output of the script
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "broken" ), text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "Switching llama-server on node-a to profile broken failed (exit 1" ) );
            ASSERT_TRUE( Contains( text, "ERROR: llama-server did not become ready." ) && Contains( text, "progress line 60" ) );
            ASSERT_FALSE( Contains( text, "progress line 5\n" ) );
            ASSERT_TRUE( Contains( text, "To go back, switch to profile small" ) );

            // one switch at a time
            ASSERT_TRUE( CORE::DeleteFile( calls ) );
            CORE::CString slowId;
            ASSERT_TRUE( server.Send( "switch_local_model", SwitchArgs( "llama-server", "slow" ), slowId ) );
            for ( int i=0; i<200 && !CORE::FileExists( calls ); ++i )
                MT::ThreadDelay( 50 );
            ASSERT_TRUE( CORE::FileExists( calls ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "small" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "A model switch is running already (llama-server to slow)" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "release" ), "go\n" ) );
            ASSERT_TRUE( server.Receive( slowId, text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "slow done" ) );
            ASSERT_TRUE( server.Call( "switch_local_model", SwitchArgs( "llama-server", "small" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( server.Stop() );

            // a switch that takes too long is stopped
            CServer impatient;
            CORE::CProcess::TStringVector args = CatalogueServerArgs( llm.GetUrl(), catalogue, script, dir );
            args.push_back( "--switch-timeout" );
            args.push_back( "1" );
            ASSERT_TRUE( impatient.Start( args ) );
            ASSERT_TRUE( impatient.Call( "switch_local_model", SwitchArgs( "llama-server", "hang" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "was stopped after the timeout of 1s" ) && Contains( text, "downloading" ) );
            ASSERT_TRUE( impatient.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The agent of a delegated task: claude-code by default, openharness by name; local_llm_status reports both" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Agents" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString claude = WriteFakeClaudeAgent( dir );
            const CORE::CString openHarness = WriteFakeOpenHarnessAgent( dir, "openharness-agent.sh", "echo 'ready: image test, shell enabled'; exit 0" );

            CServer server;
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), claude, openHarness );
            args.push_back( "--timeout" );
            args.push_back( "77" );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "Agents for delegation: claude-code (default; reads and edits files), openharness (ready: image test, shell enabled)" ) );

            CORE::CString content;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "agent=claude-code" ) && Contains( text, "server: " + llm.GetUrl() ) && Contains( text, "claude fake done" ) && Contains( text, "+claude-code" ) );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );

            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "openharness" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "agent=openharness" ) && Contains( text, "server: " + llm.GetUrl() ) && Contains( text, "openharness fake done" ) );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "note.txt" ), content ) && content == "openharness 77 " + llm.GetUrl() + "\n" );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );

            ASSERT_TRUE( server.Call( "delegate_batch", "{\"repo_dir\":" + Json( repo ) + ",\"tasks\":[\"one\",\"two\"],\"agent\":\"openharness\"}", text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "2 of 2 tasks succeeded" ) && Contains( text, "agent openharness." ) && Contains( text, "openharness fake done" ) );
            ASSERT_FALSE( Contains( text, "claude fake done" ) );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );

            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "other" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "There is no agent 'other'. Agents: claude-code, openharness, trueforge." ) );
            ASSERT_TRUE( server.Call( "delegate_batch", "{\"repo_dir\":" + Json( repo ) + ",\"tasks\":[\"one\"],\"agent\":\"other\"}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "There is no agent 'other'" ) );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "note.txt" ), content ) && content == "nobody\n" );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: openharness is refused when not installed, is the default when it is the only agent, and a failed check is reported" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_OneAgent" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CORE::CString text;
            bool isError = false;

            CServer claudeOnly;
            ASSERT_TRUE( claudeOnly.Start( AgentServerArgs( dir, llm.GetUrl(), WriteFakeClaudeAgent( dir ), CORE::CString::Empty ) ) );
            ASSERT_TRUE( claudeOnly.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "openharness" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "The agent openharness is not installed on this MCP server" ) && Contains( text, "Use agent=claude-code" ) );
            ASSERT_TRUE( claudeOnly.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "openharness (not installed)" ) );
            ASSERT_TRUE( claudeOnly.Stop() );

            const CORE::CString broken = WriteFakeOpenHarnessAgent( dir, "broken-agent.sh", "echo 'ERROR: the image x is not there'; exit 1" );
            CServer openHarnessOnly;
            ASSERT_TRUE( openHarnessOnly.Start( AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, broken ) ) );
            ASSERT_TRUE( Contains( openHarnessOnly.ToolNames(), "delegate_batch,delegate_to_local_llm," ) );
            ASSERT_TRUE( openHarnessOnly.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "claude-code (not installed), openharness (not usable: ERROR: the image x is not there)" ) );
            ASSERT_TRUE( openHarnessOnly.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent=openharness" ) );
            ASSERT_TRUE( openHarnessOnly.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "claude-code" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "The agent claude-code is not installed" ) );
            ASSERT_TRUE( openHarnessOnly.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: What an agent reports while it is stopped at the timeout is part of the result" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTimeout" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, WriteFakeOpenHarnessAgent( dir, "openharness-agent.sh", "exit 0" ) );
            args.push_back( "--timeout" );
            args.push_back( "2" );
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "hang" ), text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "ended by: time limit" ) && Contains( text, "SECURITY: reported while stopping" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: openharness-agent.sh isolates the container, protects what the machine would run and renames what appears (fake docker)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            GUCEF_TESTFW_SKIP_IF( OpenHarnessScript().IsNULLOrEmpty(), "set LOCAL_OPENHARNESS_SCRIPT to llm/clients/openharness-agent.sh" );
            GUCEF_TESTFW_SKIP_IF( !PythonAvailable(), "python3 is not available" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Sandbox" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CORE::CreateDirs( CORE::CombinePath( repo, ".vscode" ) );
            CORE::CreateDirs( CORE::CombinePath( repo, "hooks" ) );
            ASSERT_TRUE( 0 == Git( repo, "config", "core.hooksPath", "hooks" ) );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString actions = CORE::CombinePath( dir, "actions" );

            CORE::CProcess::TStringMap environment;
            environment[ "OPENHARNESS_DOCKER" ] = WriteFakeDocker( dir );
            environment[ "LOCAL_LLM_API_KEY" ] = "key-that-stays-outside";
            environment[ "HOME" ] = CORE::CombinePath( dir, "home" );
            CORE::CreateDirs( CORE::CombinePath( dir, "home" ) );
            CServer server;
            ASSERT_TRUE( server.Start( AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, OpenHarnessScript() ), environment ) );
            CORE::CString text;
            bool isError = true;

            // a task that only edits; the directories OpenHarness makes in every directory are removed again
            ASSERT_TRUE( WriteFile( actions, "mkdir -p .openharness/plugins .openharness/autopilot\necho sandboxed > note.txt\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "+sandboxed" ) );
            ASSERT_FALSE( Contains( text, "SECURITY" ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( repo, ".openharness" ) ) );

            CORE::CString runArgs;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "run-args" ), runArgs ) );
            ASSERT_TRUE( Contains( runArgs, "--network\nnone\n" ) && Contains( runArgs, "--cap-drop\nALL\n" ) && Contains( runArgs, "no-new-privileges\n" ) );
            ASSERT_TRUE( Contains( runArgs, "--read-only\n" ) && Contains( runArgs, "--memory\n" ) && Contains( runArgs, "--pids-limit\n" ) && Contains( runArgs, "--user\n" ) );
            ASSERT_TRUE( Contains( runArgs, "/repo:rw\n" ) );
            ASSERT_TRUE( Contains( runArgs, "/.git:ro\n" ) && Contains( runArgs, "/.vscode:ro\n" ) && Contains( runArgs, "/hooks:ro\n" ) );
            ASSERT_TRUE( Contains( runArgs, "OH_ALLOW_SHELL=false\n" ) );
            ASSERT_FALSE( Contains( runArgs, "key-that-stays-outside" ) );
            ASSERT_FALSE( Contains( runArgs, "docker.sock" ) );
            ASSERT_FALSE( Contains( runArgs, CORE::CombinePath( dir, "home" ) + ":" ) );

            // repositories and settings that appear during a task are renamed, and the task fails
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );
            ASSERT_TRUE( WriteFile( actions, "mkdir -p nested/.git bare/objects bare/refs .claude\necho '[core]' > nested/.git/config\necho ref > bare/HEAD\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "plant things" ), text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "ended by: security check" ) && Contains( text, "SECURITY: nested/.git appeared during the task and was renamed to .git.quarantined-" ) );
            ASSERT_TRUE( Contains( text, "SECURITY: bare/HEAD appeared" ) && Contains( text, "SECURITY: .claude appeared" ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( repo, "nested/.git" ) ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( repo, ".claude" ) ) );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( repo, "bare/HEAD" ) ) );

            // a git directory is never the directory of a task
            ASSERT_TRUE( WriteFile( actions, "echo never > note.txt\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( CORE::CombinePath( repo, ".git" ), "write the note" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "is inside a git directory" ) );

            // a directory that holds the home directory of the user is not handed to the agent
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( dir, "write the note" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "holds a home directory" ) );
            CORE::CString note;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "note.txt" ), note ) && note == "nobody\n" );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: openharness edits a file from inside its container (needs docker and the image OPENHARNESS_TEST_IMAGE)" )
        try
        {
            const CORE::CString image = CORE::GetEnv( "OPENHARNESS_TEST_IMAGE" );
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            GUCEF_TESTFW_SKIP_IF( image.IsNULLOrEmpty() || OpenHarnessScript().IsNULLOrEmpty(), "set OPENHARNESS_TEST_IMAGE and LOCAL_OPENHARNESS_SCRIPT" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Container" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CORE::CProcess::TStringMap environment;
            environment[ "OPENHARNESS_IMAGE" ] = image;
            CServer server;
            ASSERT_TRUE( server.Start( AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, OpenHarnessScript() ), environment ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "openharness (ready: image " + image + ", shell disabled; default)" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "make made.txt" ), text, isError, 180000 ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "AGENT SAYS (1 tool calls, 0 failed)" ) && Contains( text, "made.txt is written" ) && Contains( text, "made.txt +1 -0" ) );
            CORE::CString content;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "made.txt" ), content ) && content == "made in the sandbox\n" );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "made.txt" ), "the user can change it\n" ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( repo, ".openharness" ) ) );
            ASSERT_TRUE( llm.GetRequestedModels() == "model-a,model-a," );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: trueforge is the default agent when installed; the others stay selectable; its exit codes decide the result" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TrueForge" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString claude = WriteFakeOpenHarnessAgent( dir, "claude.sh", "exit 0" );
            const CORE::CString trueForge = WriteFakeTrueForgeAgent( dir, "echo 'ready: image test, shell disabled'; exit 0" );
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), claude, CORE::CString::Empty );
            args.push_back( "--trueforge-script" );
            args.push_back( trueForge );
            args.push_back( "--timeout" );
            args.push_back( "77" );
            CServer server;
            ASSERT_TRUE( server.Start( args ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "Agents for delegation: claude-code (reads and edits files), openharness (not installed), trueforge (ready: image test, shell disabled; default)" ) );

            CORE::CString content;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent=trueforge" ) && Contains( text, "server: " + llm.GetUrl() ) && Contains( text, "trueforge fake done" ) );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "note.txt" ), content ) && content == "trueforge 77 " + llm.GetUrl() + "\n" );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );

            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "claude-code" ), text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent=claude-code" ) && Contains( text, "server: " + llm.GetUrl() ) );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "note.txt" ), content ) && content.HasSubstr( "openharness" ) >= 0 );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );

            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "fail" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "exit 1" ) && Contains( text, "TrueForge failed: boom" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "turns" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "ended by: turn limit" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "unclean" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "ended by: security check" ) && Contains( text, "SECURITY: something appeared" ) );
            ASSERT_TRUE( server.Call( "delegate_batch", "{\"repo_dir\":" + Json( repo ) + ",\"tasks\":[\"one\",\"fail\"]}", text, isError ) );
            ASSERT_TRUE( Contains( text, "1 of 2 tasks succeeded" ) && Contains( text, "agent trueforge." ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A delegated change is reported against the state before it, with verify, scope flags and bounded attempts (both protocol versions)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_ChangeReport" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CORE::CProcess::TStringMap environment;
            environment[ "TRUEFORGE_ALLOW_SHELL" ] = "true";     // so that verify may run its checks in the sandbox

            for ( int pass = 0; pass < 2; ++pass )
            {
                const bool legacy = ( 1 == pass );                // once a 2025-11-25 client, once a 2026-07-28 one
                const CORE::CString passDir = CORE::CombinePath( dir, legacy ? "legacy" : "current" );
                CORE::CreateDirs( passDir );
                const CORE::CString repo = CORE::CombinePath( passDir, "repo" );
                CORE::CreateDirs( CORE::CombinePath( repo, "test" ) );
                CORE::CString::StringVector names, contents;
                names.push_back( "note.txt" );
                contents.push_back( "nobody\n" );
                names.push_back( "test/TestX.cpp" );
                contents.push_back( "ASSERT_TRUE( x );\nint y;\n" );
                ASSERT_TRUE( MakeRepo( repo, names, contents ) );
                ASSERT_TRUE( CommitAll( repo ) );
                ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "note.txt" ), "nobody\nleft uncommitted\n" ) );
                ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "mine.txt" ), "mine\n" ) );

                CORE::CProcess::TStringVector args = AgentServerArgs( passDir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( WriteScriptedTrueForgeAgent( passDir ) );
                const CORE::CString actions = CORE::CombinePath( passDir, "actions" );
                const CORE::CString tasks = CORE::CombinePath( passDir, "tasks" );
                CServer server;
                ASSERT_TRUE( server.Start( args, environment, legacy ) );
                CORE::CString text;
                bool isError = true;

                // what was changed before the call stays out of the report of the change
                ASSERT_TRUE( WriteFile( actions, "echo new > new.txt\n" ) );
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "add a file" ), text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "done  agent=trueforge" ) && Contains( text, "attempts=1" ) && Contains( text, "ended by: success" ) );
                ASSERT_TRUE( Contains( text, "CHANGES: 1 file, +1 -0" ) && Contains( text, "new.txt" ) && Contains( text, "FLAGS: none" ) );
                ASSERT_TRUE( Contains( text, "scripted agent done" ) && Contains( text, "VERIFY: none asked" ) );
                ASSERT_FALSE( Contains( text, "mine.txt" ) || Contains( text, "note.txt" ) );

                // a file the scope does not allow, and an assertion that left a test
                ASSERT_TRUE( WriteFile( actions, "echo changed > note.txt\nprintf 'int y;\\n' > test/TestX.cpp\n" ) );
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( repo ) + ",\"task\":" + Json( "tidy up" ) +
                                                                    ",\"scope\":[\"test/**\"]}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "outside scope: note.txt\n" ) );        // test/TestX.cpp is inside
                ASSERT_TRUE( Contains( text, "assertions or try/catch lines removed or changed in test code: test/TestX.cpp (1 line)" ) );
                ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "." ) );

                // a check that never becomes green: the task runs again until the attempt limit
                ASSERT_TRUE( WriteFile( actions, "echo x >> grow.txt\n" ) );
                ASSERT_TRUE( CORE::DeleteFile( tasks ) );
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( repo ) + ",\"task\":" + Json( "grow a file" ) +
                                                                    ",\"verify\":[\"cat grow.txt; echo broken $(wc -l < grow.txt) tries; exit 1\"],\"max_attempts\":2}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "failed  agent=trueforge" ) && Contains( text, "attempts=2" ) && Contains( text, "ended by: attempt limit" ) );
                ASSERT_TRUE( Contains( text, "VERIFY: " ) && Contains( text, "broken 2 tries" ) );
                CORE::CString taskLog;
                ASSERT_TRUE( ReadFile( tasks, taskLog ) );
                const std::string asked = taskLog.STL_String();
                const size_t firstTask = asked.find( "===END===" );
                const size_t secondTask = ( std::string::npos == firstTask ) ? std::string::npos : asked.find( "===END===", firstTask + 9 );
                ASSERT_TRUE( std::string::npos != firstTask && std::string::npos != secondTask );
                ASSERT_TRUE( std::string::npos == asked.find( "===END===", secondTask + 9 ) );
                const std::string retry = asked.substr( firstTask + 9, secondTask - firstTask );
                ASSERT_TRUE( std::string::npos != retry.find( "this check fails" ) && std::string::npos != retry.find( "broken 1 tries" ) );

                // a check that fails the same way twice ends the task before the attempt limit
                ASSERT_TRUE( CORE::DeleteFile( CORE::CombinePath( repo, "grow.txt" ) ) );
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( repo ) + ",\"task\":" + Json( "grow it again" ) +
                                                                    ",\"verify\":[\"echo same; exit 1\"],\"max_attempts\":5}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "attempts=2" ) && Contains( text, "ended by: repeated failure" ) );

                // the second attempt makes the check pass
                ASSERT_TRUE( WriteFile( actions, "if [ -f first ]; then echo ok > fixed; else echo 1 > first; fi\n" ) );
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( repo ) + ",\"task\":" + Json( "make it pass" ) +
                                                                    ",\"verify\":[\"test -f fixed\"]}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "done  agent=trueforge" ) && Contains( text, "attempts=2" ) );
                ASSERT_TRUE( Contains( text, "VERIFY: test -f fixed -> ok" ) );
                ASSERT_TRUE( server.Stop() );
            }

            const CORE::CString onceDir = CORE::CombinePath( dir, "once" );
            CORE::CreateDirs( onceDir );
            const CORE::CString onceRepo = MakeNoteRepo( onceDir );
            ASSERT_FALSE( onceRepo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( onceDir, "actions" ), "echo noted > note.txt\n" ) );
            CORE::CProcess::TStringVector args = AgentServerArgs( onceDir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
            args.push_back( "--trueforge-script" );
            args.push_back( WriteScriptedTrueForgeAgent( onceDir ) );
            CORE::CString text;
            bool isError = false;

            // a server without the shell setting cannot run the checks of verify
            CServer withoutShell;
            ASSERT_TRUE( withoutShell.Start( args ) );
            ASSERT_TRUE( withoutShell.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( onceRepo ) + ",\"task\":" + Json( "write the note" ) +
                                                                      ",\"verify\":[\"test -f note.txt\"]}", text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "verify needs an agent sandbox with a shell" ) );
            ASSERT_TRUE( withoutShell.Stop() );

            // the conventions of the server stand before every task the agent is given
            const CORE::CString conventions = CORE::CombinePath( onceDir, "conventions.txt" );
            ASSERT_TRUE( WriteFile( conventions, "RULE-ONE\n" ) );
            args.push_back( "--conventions" );
            args.push_back( conventions );
            CServer briefed;
            ASSERT_TRUE( briefed.Start( args, environment ) );
            ASSERT_TRUE( briefed.Call( "delegate_to_local_llm", DelegateArgs( onceRepo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError );
            CORE::CString askedTasks;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( onceDir, "tasks" ), askedTasks ) );
            ASSERT_TRUE( askedTasks.StartsWith( "Conventions that apply to every task:" ) );
            ASSERT_TRUE( Contains( askedTasks, "RULE-ONE" ) && Contains( askedTasks, "The task:" ) );
            ASSERT_TRUE( briefed.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Tasks: without the extension a delegated task blocks and returns its result (both protocol versions)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TasksPlain" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );

            for ( int pass = 0; pass < 2; ++pass )
            {
                const bool legacy = ( 1 == pass );        // once a 2025-11-25 client, once a 2026-07-28 one
                const CORE::CString passDir = CORE::CombinePath( dir, legacy ? "legacy" : "current" );
                CORE::CreateDirs( passDir );
                const CORE::CString repo = MakeNoteRepo( passDir );
                ASSERT_FALSE( repo.IsNULLOrEmpty() );
                ASSERT_TRUE( WriteFile( CORE::CombinePath( passDir, "actions" ), ScriptedAgentActions ) );
                CServer server;
                ASSERT_TRUE( server.Start( TaskServerArgs( passDir, llm.GetUrl() ), CORE::CProcess::TStringMap(), legacy ) );
                CORE::CString text;
                bool isError = true;

                // a client that does not take the extension for tasks waits for the run and gets its result
                ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
                ASSERT_TRUE( !isError && text.StartsWith( "done" ) && Contains( text, "CHANGES: 1 file" ) );

                if ( !legacy )
                {
                    // the same 2026-07-28 client without the extension: still no task, so no task id either
                    CORE::CDataNode response;
                    ASSERT_TRUE( server.Request( "tools/call", "\"name\":\"delegate_to_local_llm\",\"arguments\":" +
                                                 DelegateArgs( repo, "write the note again" ), response ) );
                    ASSERT_TRUE( McpTestResultAttr( response, "resultType" ) == "complete" );
                    ASSERT_TRUE( McpTestResultAttr( response, "isError" ) != "true" );
                    ASSERT_TRUE( Contains( McpTestFirstText( response.FindChild( "result" ) ), "done  agent=trueforge" ) );
                    ASSERT_FALSE( Contains( McpTestToJson( response ), "taskId" ) );
                }
                ASSERT_TRUE( server.Stop() );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Tasks: a client with the extension gets a task at once and fetches its result" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TaskResult" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "actions" ), ScriptedAgentActions ) );
            CServer server;
            ASSERT_TRUE( server.Start( TaskServerArgs( dir, llm.GetUrl() ) ) );

            // the call of a client that takes the extension comes back as a task while the agent is at work
            CORE::CDataNode response;
            ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), response ) );
            ASSERT_TRUE( "task" == McpTestResultAttr( response, "resultType" ) );
            ASSERT_TRUE( "working" == McpTestResultAttr( response, "status" ) );
            const CORE::CString taskId = McpTestResultAttr( response, "taskId" );
            ASSERT_FALSE( taskId.IsNULLOrEmpty() );

            // the first ask says the same: the run has its 2 seconds of work still ahead
            CORE::CDataNode task;
            ASSERT_TRUE( GetTask( server, taskId, task ) );
            ASSERT_TRUE( "working" == McpTestResultAttr( task, "status" ) );

            // once the run is through, tasks/get hands out its result
            ASSERT_TRUE( WaitForTaskState( server, taskId, "completed", task ) );
            const CORE::CString text = McpTestFirstText( McpTestResultChild( task, "result" ) );
            ASSERT_TRUE( text.StartsWith( "done" ) && Contains( text, "CHANGES: 1 file" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Tasks: tasks/cancel stops the agent and frees its slot" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TaskCancel" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "actions" ), ScriptedAgentActions ) );
            CServer server;
            ASSERT_TRUE( server.Start( TaskServerArgs( dir, llm.GetUrl() ) ) );

            // a run that would go on for a minute: cancelling its task stops the agent with it
            CORE::CDataNode response;
            ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, "slowjob that goes on" ), response ) );
            const CORE::CString taskId = McpTestResultAttr( response, "taskId" );
            ASSERT_FALSE( taskId.IsNULLOrEmpty() );
            ASSERT_TRUE( WaitForFileText( CORE::CombinePath( dir, "tasks" ), "slowjob" ) );
            CORE::CDataNode answer;
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( taskId ), answer, TasksCapabilities ) );
            CORE::CDataNode task;
            ASSERT_TRUE( WaitForTaskState( server, taskId, "cancelled", task ) );
            MT::PrecisionDelay( 1000 );         // the agent that was stopped cannot say what follows its sleep
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( dir, "finished" ) ) );

            // what the cancelled run held of the LLM server is free for a run that waits for its end
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError && text.StartsWith( "done" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Tasks: the outcome of a task can be fetched after a server restart" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TaskRestart" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "actions" ), ScriptedAgentActions ) );
            const CORE::CProcess::TStringVector args = TaskServerArgs( dir, llm.GetUrl() );
            CORE::CString doneTaskId, runningTaskId, doneText;
            {
                CServer server;
                ASSERT_TRUE( server.Start( args ) );
                CORE::CDataNode response, task;
                ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), response ) );
                doneTaskId = McpTestResultAttr( response, "taskId" );
                ASSERT_TRUE( WaitForTaskState( server, doneTaskId, "completed", task ) );
                doneText = McpTestFirstText( McpTestResultChild( task, "result" ) );
                ASSERT_FALSE( doneText.IsNULLOrEmpty() );

                // a second run is still busy when the server is told to stop
                ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, "slowjob that goes on" ), response ) );
                runningTaskId = McpTestResultAttr( response, "taskId" );
                ASSERT_TRUE( WaitForFileText( CORE::CombinePath( dir, "tasks" ), "slowjob" ) );
                ASSERT_TRUE( server.Stop() );
            }

            // its successor knows both tasks: the one that ended, and the one its process left behind
            CServer again;
            ASSERT_TRUE( again.Start( args ) );
            CORE::CDataNode task;
            ASSERT_TRUE( GetTask( again, doneTaskId, task ) );
            ASSERT_TRUE( "completed" == McpTestResultAttr( task, "status" ) );
            ASSERT_TRUE( McpTestFirstText( McpTestResultChild( task, "result" ) ) == doneText );
            ASSERT_TRUE( GetTask( again, runningTaskId, task ) );
            ASSERT_TRUE( "failed" == McpTestResultAttr( task, "status" ) );
            ASSERT_TRUE( Contains( McpTestResultAttr( task, "statusMessage" ), "restarted" ) );
            ASSERT_TRUE( again.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Tasks: agent runs beyond the session limit queue in order, local_llm_status shows the queue" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TaskQueue" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "actions" ), ScriptedAgentActions ) );
            CServer server;
            ASSERT_TRUE( server.Start( TaskServerArgs( dir, llm.GetUrl(), "2" ) ) );
            const CORE::CString started = CORE::CombinePath( dir, "tasks" );

            // two runs share the one request slot of the LLM server, the third and fourth wait in the order they came
            CORE::CString ids[ 4 ];
            const char* const jobs[ 4 ] = { "slowjob one", "slowjob two", "slowjob three", "slowjob four" };
            const char* const waits[ 4 ] = { "", "", "position 1 of 1", "position 2 of 2" };
            CORE::CDataNode response, task;
            for ( int i=0; i<4; ++i )
            {
                ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, jobs[ i ] ), response ) );
                ids[ i ] = McpTestResultAttr( response, "taskId" );
                ASSERT_FALSE( ids[ i ].IsNULLOrEmpty() );
                if ( i < 2 )
                {
                    ASSERT_TRUE( WaitForFileText( started, jobs[ i ] ) );
                }
                else
                {
                    ASSERT_TRUE( WaitForTaskState( server, ids[ i ], waits[ i ], task ) );
                }
            }
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "at most 2 at once" ) );
            ASSERT_TRUE( Contains( text, "2 running, limit 2, request slots 1" ) );
            ASSERT_TRUE( Contains( text, "Queue: 2 waiting" ) );

            // a free session goes to the run that waits longest
            CORE::CDataNode answer;
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( ids[ 0 ] ), answer, TasksCapabilities ) );
            ASSERT_TRUE( WaitForFileText( started, jobs[ 2 ] ) );
            ASSERT_TRUE( WaitForTaskState( server, ids[ 3 ], "position 1 of 1", task ) );
            CORE::CString log;
            ASSERT_TRUE( ReadFile( started, log ) );
            ASSERT_FALSE( Contains( log, jobs[ 3 ] ) );

            // leaving the queue empties it
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( ids[ 3 ] ), answer, TasksCapabilities ) );
            ASSERT_TRUE( WaitForTaskState( server, ids[ 3 ], "cancelled", task ) );
            for ( int i=1; i<3; ++i )
            {
                ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( ids[ i ] ), answer, TasksCapabilities ) );
                ASSERT_TRUE( WaitForTaskState( server, ids[ i ], "cancelled", task ) );
            }
            bool drained = false;
            for ( int i=0; i<60 && !drained; ++i )      // up to 15 s
            {
                ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
                drained = Contains( text, "0 running, limit 2" ) && Contains( text, "Queue: empty" );
                if ( !drained )
                    MT::PrecisionDelay( 250 );
            }
            ASSERT_TRUE( drained );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Tasks: a task waiting for the slot says so, a direct question never becomes a task" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TaskSlot" );
            const CORE::CString dir = scratch.GetPath();
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "facts.txt" ), "first line\nsecond line\n" ) );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "actions" ), ScriptedAgentActions ) );
            CServer server;
            ASSERT_TRUE( server.Start( TaskServerArgs( dir, llm.GetUrl() ) ) );

            // the agent run of a task has to wait for the slot the first run holds, and says what it waits for
            CORE::CDataNode response;
            ASSERT_TRUE( CallAsTask( server, "delegate_to_local_llm", DelegateArgs( repo, "slowjob that goes on" ), response ) );
            const CORE::CString slowId = McpTestResultAttr( response, "taskId" );
            ASSERT_TRUE( WaitForFileText( CORE::CombinePath( dir, "tasks" ), "slowjob" ) );
            ASSERT_TRUE( CallAsTask( server, "ask_local_llm", "{\"question\":\"q\",\"base_dir\":" + Json( dir ) + "}", response ) );
            ASSERT_TRUE( "task" == McpTestResultAttr( response, "resultType" ) );
            const CORE::CString askId = McpTestResultAttr( response, "taskId" );
            CORE::CDataNode task;
            ASSERT_TRUE( WaitForTaskState( server, askId, "waiting for the slot", task ) );

            // what goes straight to an LLM server is answered by the call itself, extension or no extension
            CORE::CDataNode direct;
            const CORE::CString directAsk = "{\"question\":\"q\",\"paths\":[" + Json( CORE::CombinePath( dir, "facts.txt" ) ) +
                                            "],\"agentic\":false}";
            ASSERT_TRUE( server.Request( "tools/call", "\"name\":\"ask_local_llm\",\"arguments\":" + directAsk,
                                         direct, TasksCapabilities ) );
            ASSERT_TRUE( McpTestResultAttr( direct, "resultType" ) == "complete" );
            ASSERT_TRUE( Contains( McpTestFirstText( direct.FindChild( "result" ) ), "answer from model-a" ) );

            CORE::CDataNode answer;
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( askId ), answer, TasksCapabilities ) );
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( slowId ), answer, TasksCapabilities ) );
            ASSERT_TRUE( WaitForTaskState( server, slowId, "cancelled", task ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The configured default agent is used when installed, else trueforge; a missing trueforge names its setting" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_DefaultAgent" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString claude = WriteFakeOpenHarnessAgent( dir, "claude.sh", "exit 0" );
            const CORE::CString trueForge = WriteFakeTrueForgeAgent( dir, "echo 'ERROR: the image x is not there'; exit 1" );
            CORE::CString text;
            bool isError = false;

            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), claude, CORE::CString::Empty );
            args.push_back( "--default-agent" );
            args.push_back( "claude-code" );
            CORE::CProcess::TStringMap environment;
            environment[ "LOCAL_TRUEFORGE_SCRIPT" ] = trueForge;
            CServer configured;
            ASSERT_TRUE( configured.Start( args, environment ) );
            ASSERT_TRUE( configured.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "claude-code (default; reads and edits files)" ) && Contains( text, "trueforge (not usable: ERROR: the image x is not there)" ) );
            ASSERT_TRUE( configured.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent=claude-code" ) );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );
            ASSERT_TRUE( configured.Stop() );

            // a default that is not installed
            args = AgentServerArgs( dir, llm.GetUrl(), claude, CORE::CString::Empty );
            environment[ "LOCAL_AGENT_DEFAULT" ] = "openharness";
            CServer fallback;
            ASSERT_TRUE( fallback.Start( args, environment ) );
            ASSERT_TRUE( fallback.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_TRUE( !isError && Contains( text, "agent=trueforge" ) );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );
            ASSERT_TRUE( fallback.Stop() );

            CServer without;
            ASSERT_TRUE( without.Start( AgentServerArgs( dir, llm.GetUrl(), claude, CORE::CString::Empty ) ) );
            ASSERT_TRUE( without.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note", "trueforge" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "The agent trueforge is not installed on this MCP server" ) &&
                         Contains( text, "MCP_TRUEFORGE=true" ) && Contains( text, "Use agent=claude-code" ) );
            ASSERT_TRUE( without.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: trueforge-agent.sh isolates the container, keeps the key out, protects the repository and passes on the exit code (fake docker)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            GUCEF_TESTFW_SKIP_IF( TrueForgeScript().IsNULLOrEmpty(), "set LOCAL_TRUEFORGE_SCRIPT to llm/clients/trueforge-agent.sh" );
            GUCEF_TESTFW_SKIP_IF( !PythonAvailable(), "python3 is not available" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TrueForgeSandbox" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString actions = CORE::CombinePath( dir, "actions" );

            CORE::CProcess::TStringMap environment;
            environment[ "TRUEFORGE_DOCKER" ] = WriteFakeDocker( dir );
            environment[ "LOCAL_LLM_API_KEY" ] = "key-that-stays-outside";
            environment[ "HOME" ] = CORE::CombinePath( dir, "home" );
            CORE::CreateDirs( CORE::CombinePath( dir, "home" ) );
            CServer server;
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
            args.push_back( "--trueforge-script" );
            args.push_back( TrueForgeScript() );
            ASSERT_TRUE( server.Start( args, environment ) );
            CORE::CString text;
            bool isError = true;

            ASSERT_TRUE( WriteFile( actions, "echo sandboxed > note.txt\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "write the note" ), text, isError ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "agent=trueforge" ) && Contains( text, "+sandboxed" ) );
            CORE::CString runArgs;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "run-args" ), runArgs ) );
            ASSERT_TRUE( Contains( runArgs, "--network\nnone\n" ) && Contains( runArgs, "--cap-drop\nALL\n" ) && Contains( runArgs, "no-new-privileges\n" ) );
            ASSERT_TRUE( Contains( runArgs, "--read-only\n" ) && Contains( runArgs, "--user\n" ) && Contains( runArgs, "/repo:rw\n" ) && Contains( runArgs, "/.git:ro\n" ) );
            ASSERT_TRUE( Contains( runArgs, "TF_ALLOW_SHELL=false\n" ) && Contains( runArgs, "TF_MODEL=model-a\n" ) && Contains( runArgs, "TF_CONTEXT=131072\n" ) );
            ASSERT_TRUE( Contains( runArgs, "gucef-trueforge-agent:local\n--task-file\n/run/llm/task\n" ) );
            ASSERT_FALSE( Contains( runArgs, "write the note" ) );      // the task is a file of the run, no argument
            ASSERT_FALSE( Contains( runArgs, "key-that-stays-outside" ) );
            ASSERT_FALSE( Contains( runArgs, "docker.sock" ) );

            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "note.txt" ) );
            ASSERT_TRUE( WriteFile( actions, "exit 2\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "too long" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "ended by: turn limit" ) );
            ASSERT_TRUE( WriteFile( actions, "mkdir -p nested/.git\necho '[core]' > nested/.git/config\n" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "plant things" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "ended by: security check" ) && Contains( text, "SECURITY: nested/.git appeared during the task and was renamed" ) );
            ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( repo, "nested/.git" ) ) );

            // a question runs in the same container but with the repository read-only, and with the settings of a question
            ASSERT_TRUE( WriteFile( actions, "true\n" ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"what\",\"base_dir\":" + Json( repo ) + "}", text, isError ) );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "run-args" ), runArgs ) );
            ASSERT_TRUE( Contains( runArgs, "/repo:ro\n" ) && Contains( runArgs, "TF_MODE=question\n" ) );
            ASSERT_TRUE( Contains( runArgs, "TF_ALLOW_SHELL=false\n" ) && Contains( runArgs, "TF_MAX_TURNS=30\n" ) );
            ASSERT_FALSE( Contains( runArgs, "/repo:rw\n" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: ask_local_llm: agentic decides between the agent and a direct answer" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Agentic" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "facts.txt" ), "first line\nsecond line\n" ) );
            const CORE::CString readyDir = CORE::CombinePath( dir, "ready" );
            const CORE::CString goneDir = CORE::CombinePath( dir, "gone" );
            CORE::CreateDirs( readyDir );
            CORE::CreateDirs( goneDir );
            const CORE::CString readyAgent = WriteFakeQuestionAgent( readyDir, "echo 'ready: image test, shell disabled, question mode'; exit 0" );
            const CORE::CString goneAgent = WriteFakeQuestionAgent( goneDir, "echo 'ERROR: the image x is not there'; exit 1" );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );

            const CORE::CString ask = "{\"question\":\"q\",\"paths\":[\"facts.txt\"],\"base_dir\":" + Json( dir );
            const CORE::CString askWithoutBaseDir = "{\"question\":\"q\",\"paths\":[" + Json( CORE::CombinePath( dir, "facts.txt" ) ) + "]";
            const CORE::CString directFooter = "(direct, 1 file, 2 lines, ";

            for ( int pass = 0; pass < 2; ++pass )
            {
                const bool legacy = ( 1 == pass );        // once a 2025-11-25 client, once a 2026-07-28 one

                // the agent is ready: left out and true let it answer, false goes straight to an LLM server
                CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( readyAgent );
                CServer server;
                ASSERT_TRUE( server.Start( args, CORE::CProcess::TStringMap(), legacy ) );
                CORE::CString text;
                bool isError = true;
                ASSERT_TRUE( server.Call( "ask_local_llm", ask + "}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "agent answer" ) && Contains( text, "(agent trueforge, read-only, " ) );
                ASSERT_FALSE( Contains( text, "(direct," ) );
                ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"agentic\":true}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "agent answer" ) && Contains( text, "(agent trueforge, read-only, " ) );
                ASSERT_TRUE( server.Call( "ask_local_llm", ask + ",\"agentic\":false}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) && Contains( text, directFooter ) );
                ASSERT_FALSE( Contains( text, "(agent trueforge" ) );

                // no base_dir to run an agent in: left out goes direct and says why, true is refused
                ASSERT_TRUE( server.Call( "ask_local_llm", askWithoutBaseDir + "}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, directFooter ) && Contains( text, ": no base_dir for an agent" ) );
                ASSERT_TRUE( server.Call( "ask_local_llm", askWithoutBaseDir + ",\"agentic\":true}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "needs base_dir" ) );
                ASSERT_TRUE( server.Stop() );

                // the agent is not ready: left out goes direct and says why, true is refused, false says nothing
                args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( goneAgent );
                CServer withoutAgent;
                ASSERT_TRUE( withoutAgent.Start( args, CORE::CProcess::TStringMap(), legacy ) );
                ASSERT_TRUE( withoutAgent.Call( "ask_local_llm", ask + "}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) && Contains( text, directFooter ) &&
                             Contains( text, ": no agent is ready (" ) );
                ASSERT_TRUE( withoutAgent.Call( "ask_local_llm", ask + ",\"agentic\":true}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "agentic: true, but no agent is ready" ) );
                ASSERT_TRUE( withoutAgent.Call( "ask_local_llm", ask + ",\"agentic\":false}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, directFooter ) );
                ASSERT_FALSE( Contains( text, "no agent is ready" ) );
                ASSERT_TRUE( withoutAgent.Stop() );

                // a server whose default for agentic is false: left out goes direct and says nothing about an agent
                args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( readyAgent );
                args.push_back( "--agentic-default" );
                args.push_back( "false" );
                CServer directByDefault;
                ASSERT_TRUE( directByDefault.Start( args, CORE::CProcess::TStringMap(), legacy ) );
                ASSERT_TRUE( directByDefault.Call( "ask_local_llm", ask + "}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "answer from model-a" ) && Contains( text, directFooter ) );
                ASSERT_FALSE( Contains( text, "no agent is ready" ) || Contains( text, "no base_dir" ) );
                ASSERT_TRUE( directByDefault.Call( "ask_local_llm", ask + ",\"agentic\":true}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "agent answer" ) && Contains( text, "(agent trueforge, read-only, " ) );
                ASSERT_TRUE( directByDefault.Stop() );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: ask_local_llm: the whole answer of the agent comes back without its progress lines; a failed run is an error" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentAnswer" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "facts.txt" ), "first line\nsecond line\n" ) );
            const CORE::CString readyAgent = WriteFakeQuestionAgent( dir, "echo 'ready: image test, shell disabled, question mode'; exit 0" );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );

            for ( int pass = 0; pass < 2; ++pass )
            {
                const bool legacy = ( 1 == pass );        // once a 2025-11-25 client, once a 2026-07-28 one
                CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( readyAgent );
                CServer server;
                ASSERT_TRUE( server.Start( args, CORE::CProcess::TStringMap(), legacy ) );
                CORE::CString text;
                bool isError = true;

                // a long answer behind many tool lines: all of the answer comes back, none of the progress lines
                ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"long\",\"paths\":[\"facts.txt\"],\"base_dir\":" + Json( dir ) + "}", text, isError ) );
                ASSERT_TRUE( !isError && Contains( text, "START-OF-ANSWER" ) && Contains( text, "END-OF-ANSWER" ) );
                ASSERT_TRUE( Contains( text, "(agent trueforge, read-only, 20 tool calls, " ) );
                ASSERT_FALSE( Contains( text, "> read_file" ) );

                // a run the turn limit stopped: an error that says so
                ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"fail\",\"paths\":[\"facts.txt\"],\"base_dir\":" + Json( dir ) + "}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "The agent gave no answer (exit 2)" ) );

                // a run that ends without a marker: an error that says so too
                ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"nomarker\",\"paths\":[\"facts.txt\"],\"base_dir\":" + Json( dir ) + "}", text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "marked no answer" ) );
                ASSERT_TRUE( server.Stop() );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: ask_local_llm: agent runs wait for the one request slot, report it and can be cancelled while they wait" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentSlot" );
            const CORE::CString dir = scratch.GetPath();
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );

            for ( int pass = 0; pass < 2; ++pass )
            {
                const bool legacy = ( 1 == pass );        // once a 2025-11-25 client, once a 2026-07-28 one
                const CORE::CString runDir = CORE::CombinePath( dir, legacy ? "legacy" : "modern" );
                CORE::CreateDirs( runDir );
                const CORE::CString readyAgent = WriteFakeQuestionAgent( runDir, "echo 'ready: image test, shell disabled, question mode'; exit 0" );
                CORE::CProcess::TStringVector args = AgentServerArgs( runDir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
                args.push_back( "--trueforge-script" );
                args.push_back( readyAgent );
                args.push_back( "--agent-sessions" );
                args.push_back( "1" );
                CServer server;
                ASSERT_TRUE( server.Start( args, CORE::CProcess::TStringMap(), legacy ) );
                const CORE::CString calls = CORE::CombinePath( runDir, "calls" );
                CORE::CString text;
                bool isError = true;

                // an agent run holds the only request slot of the LLM server for as long as it takes
                CORE::CString slowId;
                ASSERT_TRUE( server.Send( "ask_local_llm", "{\"question\":\"slow one\",\"base_dir\":" + Json( runDir ) + "}", slowId ) );
                bool running = false;
                CORE::CString log;
                for ( int i=0; i<400 && !running; ++i )      // up to 20 s
                {
                    ReadFile( calls, log );
                    running = Contains( log, "slow one" );
                    if ( !running )
                        MT::PrecisionDelay( 50 );
                }
                ASSERT_TRUE( running );

                // the next run waits for that slot and says so while it waits
                CORE::CString secondId;
                ASSERT_TRUE( server.SendWithProgress( "ask_local_llm", "{\"question\":\"second\",\"base_dir\":" + Json( runDir ) + "}", "1", secondId ) );
                CORE::CString slowText;
                CORE::CString slowOthers;
                bool slowIsError = true;
                CORE::CString secondText;
                CORE::CString secondOthers;
                bool secondIsError = true;
                ASSERT_TRUE( server.Receive( slowId, slowText, slowIsError, slowOthers, QuickTimeoutInMs ) );
                ASSERT_TRUE( server.Receive( secondId, secondText, secondIsError, secondOthers, QuickTimeoutInMs ) );
                ASSERT_TRUE( Contains( secondText, "after waiting" ) );
                ASSERT_TRUE( Contains( slowOthers + secondOthers, "waiting for the slot" ) );

                // a run that waits can be cancelled before it reaches the agent at all
                CORE::CString slowTwoId;
                ASSERT_TRUE( server.Send( "ask_local_llm", "{\"question\":\"slow two\",\"base_dir\":" + Json( runDir ) + "}", slowTwoId ) );
                running = false;
                for ( int i=0; i<400 && !running; ++i )      // up to 20 s
                {
                    ReadFile( calls, log );
                    running = Contains( log, "slow two" );
                    if ( !running )
                        MT::PrecisionDelay( 50 );
                }
                ASSERT_TRUE( running );
                CORE::CString cancelledId;
                ASSERT_TRUE( server.Send( "ask_local_llm", "{\"question\":\"cancelled\",\"base_dir\":" + Json( runDir ) + "}", cancelledId ) );
                MT::PrecisionDelay( 500 );
                ASSERT_TRUE( server.Cancel( cancelledId ) );
                ASSERT_TRUE( server.Receive( slowTwoId, text, isError, QuickTimeoutInMs ) );
                ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"last\",\"base_dir\":" + Json( runDir ) + "}", text, isError ) );
                ASSERT_TRUE( !isError );
                ASSERT_TRUE( ReadFile( calls, log ) );
                ASSERT_FALSE( Contains( log, "cancelled" ) );
                ASSERT_TRUE( server.Stop() );
            }
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: trueforge-ui.sh: no login means loopback only; the UI is served with Host and Origin checks from a container without network (fake docker)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasBash, "needs bash" );
            GUCEF_TESTFW_SKIP_IF( TrueForgeScript( "trueforge-ui.sh" ).IsNULLOrEmpty(), "set LOCAL_TRUEFORGE_SCRIPT to llm/clients/trueforge-agent.sh" );
            GUCEF_TESTFW_SKIP_IF( !PythonAvailable(), "python3 is not available" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TrueForgeUi" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const CORE::CString ui = TrueForgeScript( "trueforge-ui.sh" );
            const CORE::CString output = CORE::CombinePath( dir, "output" );
            const CORE::CString port = CORE::UInt16ToString( TESTFW::FindFreeTcpPort( 38797 ) );
            const CORE::CString environment = "TRUEFORGE_DOCKER='" + WriteFakeUiDocker( dir ) + "' TRUEFORGE_UI_DATA_DIR='" +
                                              CORE::CombinePath( dir, "state" ) + "' TRUEFORGE_UI_PORT=" + port + " LOCAL_LLM_URL='" + llm.GetUrl() +
                                              "' LOCAL_LLM_API_KEY=key-that-stays-outside TRUEFORGE_UI_BIND= TRUEFORGE_UI_NETWORK= TRUEFORGE_UI_ALLOW_SHELL= "
                                              "TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN= TRUEFORGE_UI_ALLOWED_HOSTS= TRUEFORGE_UI_MCP_LLM_URL= TRUEFORGE_UI_MCP_CI_URL= "
                                              "TRUEFORGE_UI_MCP_CI_ENV= TRUEFORGE_UI_MCP_ENABLE= TRUEFORGE_UI_MCP_DIRS=";
            CORE::CString text;

            ASSERT_TRUE( 0 == RunScript( ui, "--check", environment, output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "127.0.0.1 port " + port + ", network none, shell disabled" ) );
            ASSERT_TRUE( 1 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_BIND=0.0.0.0", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "TrueForge has no login" ) );
            ASSERT_TRUE( 0 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_BIND=0.0.0.0 TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN=true", output ) );
            ASSERT_TRUE( 1 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_ALLOW_SHELL=true TRUEFORGE_UI_NETWORK=bridge", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "only without network" ) );
            ASSERT_TRUE( 1 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_NETWORK=host", output ) );

            RunScript( ui, "", environment, output );
            CORE::CString results;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "results" ), results ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "It has NO LOGIN" ) );
            ASSERT_TRUE( Contains( results, "model: 200 {\"model\": \"model-a\", \"context\": 131072}" ) );
            ASSERT_TRUE( Contains( results, "props: 403" ) && Contains( results, "chat: 200 {\"choices\"" ) && Contains( results, "other: 403" ) );
            ASSERT_TRUE( Contains( results, "own: 200 ui /page | default-src 'self'" ) && Contains( results, "same origin: 200 ui /page" ) );
            ASSERT_TRUE( Contains( results, "other host: 403" ) && Contains( results, "other origin: 403" ) );
            ASSERT_TRUE( Contains( results, "link: 502" ) );
            ASSERT_FALSE( Contains( results, "OUTSIDE" ) );

            CORE::CString runArgs;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "run-args" ), runArgs ) );
            ASSERT_TRUE( Contains( runArgs, "--network\nnone\n" ) && Contains( runArgs, "--cap-drop\nALL\n" ) && Contains( runArgs, "--read-only\n" ) );
            ASSERT_TRUE( Contains( runArgs, "/state/data:/data:rw\n" ) && Contains( runArgs, "/state/workspace:/workspace:rw\n" ) );
            ASSERT_TRUE( Contains( runArgs, "TF_ALLOW_SHELL=false\n" ) );
            ASSERT_FALSE( Contains( runArgs, "--publish" ) );
            ASSERT_FALSE( Contains( runArgs, "key-that-stays-outside" ) );
            ASSERT_FALSE( Contains( runArgs, "docker.sock" ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the MCP gate of TrueForge: tools offered, approval marks, paths, tokens, delegated tasks (fake MCP servers)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasBash, "needs bash" );
            GUCEF_TESTFW_SKIP_IF( McpTestScript( "test_mcpgate.py" ).IsNULLOrEmpty(), "set LOCAL_TRUEFORGE_SCRIPT to llm/clients/trueforge-agent.sh of a checkout" );
            GUCEF_TESTFW_SKIP_IF( !PythonAvailable(), "python3 is not available" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_McpGate" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            CORE::CString::StringVector arguments;
            arguments.push_back( McpTestScript( "test_mcpgate.py" ) );
            arguments.push_back( TrueForgeScript().ReplaceSubstr( "trueforge-agent.sh", "sandbox/mcpgate.py" ) );
            ASSERT_TRUE( 0 == RunPython( arguments, CORE::CombinePath( dir, "output" ) ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the MCP gate knows every tool of this server; trueforge-ui.sh offers the read-only ones to its container (fake docker)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            GUCEF_TESTFW_SKIP_IF( McpTestScript( "test_mcpgate.py" ).IsNULLOrEmpty() || TrueForgeScript( "trueforge-ui.sh" ).IsNULLOrEmpty(),
                                  "set LOCAL_TRUEFORGE_SCRIPT to llm/clients/trueforge-agent.sh of a checkout" );
            GUCEF_TESTFW_SKIP_IF( !PythonAvailable(), "python3 is not available" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_McpUi" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = CORE::CombinePath( dir, "repo" );
            CORE::CreateDirs( repo );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CORE::CProcess process;
            CORE::CString url;
            CORE::CString tokenFile;
            ASSERT_TRUE( StartHttpServerWithAllTools( process, dir, llm.GetUrl(), url, tokenFile ) );

            CORE::CString::StringVector arguments;
            arguments.push_back( McpTestScript( "test_mcpgate.py" ) );
            arguments.push_back( TrueForgeScript().ReplaceSubstr( "trueforge-agent.sh", "sandbox/mcpgate.py" ) );
            arguments.push_back( "--real" );
            arguments.push_back( "llm" );
            arguments.push_back( url );
            arguments.push_back( tokenFile );
            ASSERT_TRUE( 0 == RunPython( arguments, CORE::CombinePath( dir, "gate-output" ) ) );

            const CORE::CString ui = TrueForgeScript( "trueforge-ui.sh" );
            const CORE::CString output = CORE::CombinePath( dir, "output" );
            const CORE::CString port = CORE::UInt16ToString( TESTFW::FindFreeTcpPort( 38807 ) );
            const CORE::CString environment = "TRUEFORGE_DOCKER='" + WriteFakeUiDocker( dir ) + "' TRUEFORGE_UI_DATA_DIR='" +
                                              CORE::CombinePath( dir, "state" ) + "' TRUEFORGE_UI_PORT=" + port + " LOCAL_LLM_URL='" + llm.GetUrl() +
                                              "' TRUEFORGE_UI_BIND= TRUEFORGE_UI_NETWORK= TRUEFORGE_UI_ALLOW_SHELL= TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN= "
                                              "TRUEFORGE_UI_ALLOWED_HOSTS= TRUEFORGE_UI_MCP_CI_URL= TRUEFORGE_UI_MCP_CI_ENV= TRUEFORGE_UI_MCP_ENABLE= "
                                              "TRUEFORGE_UI_MCP_LLM_URL='" + url + "' TRUEFORGE_UI_MCP_LLM_TOKEN_FILES='" + tokenFile +
                                              "' TRUEFORGE_UI_MCP_DIRS='" + repo + "'";
            CORE::CString text;

            // what changes something is off unless named; an unknown name and a directory with the token are refused
            ASSERT_TRUE( 0 == RunScript( ui, "--check", environment, output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "llm: read-only ask_local_llm list_local_models local_llm_status; with approval none" ) );
            ASSERT_TRUE( 0 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_MCP_ENABLE=switch_local_model", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "with approval switch_local_model" ) && Contains( text, "the UI has no login" ) );
            ASSERT_TRUE( 0 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_MCP_ENABLE=run_and_digest TRUEFORGE_UI_ALLOW_SHELL=true", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "with approval none" ) && Contains( text, "run_and_digest is not offered" ) );
            ASSERT_TRUE( 1 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_MCP_ENABLE=everything", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "unknown MCP tool(s) to enable: everything" ) );
            ASSERT_TRUE( 1 == RunScript( ui, "--check", environment + " TRUEFORGE_UI_MCP_DIRS='" + dir + "'", output ) );
            ASSERT_TRUE( ReadFile( output, text ) && Contains( text, "holds a token file" ) );

            RunScript( ui, "", environment, output );
            CORE::CString results;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "results" ), results ) );
            ASSERT_TRUE( Contains( results, "mcp socket: True /run/llm/mcp.sock" ) );
            ASSERT_TRUE( Contains( results, "mcp servers: 200 {\"servers\": [{\"name\": \"llm\", \"tools\": [" ) && Contains( results, "\"approval\": []" ) );
            ASSERT_TRUE( Contains( results, "mcp status: 200 " ) && Contains( results, "model-a" ) );
            ASSERT_TRUE( Contains( results, "is not offered to TrueForge" ) && Contains( results, "not below an allowed directory" ) );

            CORE::CString token;
            ASSERT_TRUE( ReadFile( tokenFile, token ) );
            token = token.Trim( true ).Trim( false );
            CORE::CString runArgs;
            ASSERT_TRUE( token.Length() >= 32 && ReadFile( CORE::CombinePath( dir, "run-args" ), runArgs ) );
            ASSERT_FALSE( Contains( runArgs, token ) || Contains( results, token ) || Contains( runArgs, "mcp-token" ) );
            ASSERT_TRUE( Contains( runArgs, "--network\nnone\n" ) );
            ASSERT_TRUE( process.Terminate( true, 15000 ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: TrueForge in its container uses the MCP servers of the host, approval gates what changes something (needs docker and TRUEFORGE_TEST_IMAGE)" )
        try
        {
            const CORE::CString image = CORE::GetEnv( "TRUEFORGE_TEST_IMAGE" );
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !PythonAvailable(), "needs tools/gucefMcpLocalLlm, bash and python3" );
            GUCEF_TESTFW_SKIP_IF( image.IsNULLOrEmpty() || McpTestScript( "e2e_trueforge_mcp.py" ).IsNULLOrEmpty(), "set TRUEFORGE_TEST_IMAGE and LOCAL_TRUEFORGE_SCRIPT" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_McpContainer" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString output = CORE::CombinePath( dir, "output" );
            CORE::CProcess::TStringVector args;
            args.push_back( "-c" );
            args.push_back( "timeout 600 python3 -I '" + McpTestScript( "e2e_trueforge_mcp.py" ) + "' '" +
                            TrueForgeScript().ReplaceSubstr( "/trueforge-agent.sh", "" ) + "' '" + image + "' '" + FindServer() + "' > '" + output + "' 2>&1" );
            CORE::CProcess process;
            Int32 exitCode = -1;
            ASSERT_TRUE( process.Launch( "bash", args, CORE::CString::Empty, ChildEnvironment() ) );
            ASSERT_TRUE( process.WaitForExit( 630000, exitCode ) );
            CORE::CString text;
            ReadFile( output, text );
            if ( 0 != exitCode )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, text );
            ASSERT_TRUE( 0 == exitCode && Contains( text, "PASSED" ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: trueforge edits a file from inside its container (needs docker and the image TRUEFORGE_TEST_IMAGE)" )
        try
        {
            const CORE::CString image = CORE::GetEnv( "TRUEFORGE_TEST_IMAGE" );
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            GUCEF_TESTFW_SKIP_IF( image.IsNULLOrEmpty() || TrueForgeScript().IsNULLOrEmpty(), "set TRUEFORGE_TEST_IMAGE and LOCAL_TRUEFORGE_SCRIPT" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_TrueForgeContainer" );
            const CORE::CString dir = scratch.GetPath();
            const CORE::CString repo = MakeNoteRepo( dir );
            ASSERT_FALSE( repo.IsNULLOrEmpty() );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CORE::CProcess::TStringMap environment;
            environment[ "TRUEFORGE_IMAGE" ] = image;
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
            args.push_back( "--trueforge-script" );
            args.push_back( TrueForgeScript() );
            CServer server;
            ASSERT_TRUE( server.Start( args, environment ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "trueforge (ready: image " + image + ", shell disabled, question mode; default)" ) );
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", DelegateArgs( repo, "make made.txt" ), text, isError, 180000 ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "AGENT SAYS (1 tool calls, 0 failed)" ) && Contains( text, "made.txt is written" ) && Contains( text, "made.txt +1 -0" ) );
            CORE::CString content;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "made.txt" ), content ) && content == "made in the sandbox\n" );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "made.txt" ), "the user can change it\n" ) );
            ASSERT_TRUE( llm.GetRequestedModels() == "model-a,model-a," );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: local_llm_status and ask_local_llm: answers from the files with citations (needs an LLM server)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer, "tools/gucefMcpLocalLlm is not next to the test application" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Ask" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );

            CServer server;
            CORE::CProcess::TStringVector args;
            args.push_back( "--endpoint" );
            args.push_back( "http://127.0.0.1:9" );     // unreachable, listed first: the next one is used
            args.push_back( "--endpoint" );
            args.push_back( LlmUrl() );
            args.push_back( "--agent-script" );
            args.push_back( AgentScript() );
            ASSERT_TRUE( server.Start( args ) );
            GUCEF_TESTFW_SKIP_IF( !LlmAvailable( server ), "no LLM server at LOCAL_LLM_URL" );

            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_FALSE( isError );
            // both may be this machine; then they keep the order given
            ASSERT_TRUE( Contains( text, "1. http://127.0.0.1:9 (this machine): not reachable" ) && Contains( text, "2. " + LlmUrl() ) );
            ASSERT_TRUE( Contains( text, ": reachable, model" ) );

            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "facts.txt" ), "first line\nsecond line\nThe frobnicator listens on port 7431.\nlast line\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "other.txt" ), "The frobnicator was written in 2019.\n" ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"Which port does the frobnicator listen on?\",\"paths\":[\"facts.txt\",\"other.txt\",\"missing.txt\"],\"base_dir\":" + Json( dir ) + "}", text, isError, LlmTimeoutInMs ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "7431" ) );
            ASSERT_TRUE( Contains( text, "facts.txt:3" ) );
            ASSERT_TRUE( Contains( text, "(direct, 2 files, 5 lines, " ) );
            ASSERT_TRUE( Contains( text, "Not read:\n  missing.txt: cannot be read" ) );

            // a line range: only line 1 to 2 is read, which does not hold the port
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"Which port does the frobnicator listen on? Answer UNKNOWN if the files do not say.\",\"paths\":[\"facts.txt:1-2\"],\"base_dir\":" + Json( dir ) + "}", text, isError, LlmTimeoutInMs ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "(direct, 1 file, 2 lines, " ) );
            ASSERT_FALSE( Contains( text, "7431" ) );

            // wildcards: ** across directories, * within one; hidden directories are not searched
            CORE::CreateDirs( CORE::CombinePath( dir, "src/net" ) );
            CORE::CreateDirs( CORE::CombinePath( dir, "src/core/deep" ) );
            CORE::CreateDirs( CORE::CombinePath( dir, "src/.hidden" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "src/net/socket.cpp" ), "// opens sockets\nint OpenSocket( void ) { return 7; }\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "src/core/deep/timer.cpp" ), "// timers\nint StartTimer( void ) { return 9; }\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "src/core/notes.txt" ), "not code\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( dir, "src/.hidden/secret.cpp" ), "int Hidden( void );\n" ) );
            ASSERT_TRUE( server.Call( "ask_local_llm", "{\"question\":\"List the names of the functions defined in these files.\",\"paths\":[\"src/**/*.cpp\",\"src/*.h\"],\"base_dir\":" + Json( dir ) + "}", text, isError, LlmTimeoutInMs ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "(direct, 2 files, 4 lines, " ) );
            ASSERT_TRUE( Contains( text, "OpenSocket" ) && Contains( text, "StartTimer" ) );
            ASSERT_FALSE( Contains( text, "Hidden" ) );
            ASSERT_TRUE( Contains( text, "src/*.h: matches no files" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_and_digest: a failure in an unknown format is explained by the LLM (needs an LLM server)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Explain" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString script = WritePrintLogScript( dir );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CombinePath( dir, "logs" ), true ) ) );
            GUCEF_TESTFW_SKIP_IF( !LlmAvailable( server ), "no LLM server at LOCAL_LLM_URL" );
            CORE::CString text;
            bool isError = false;
            ASSERT_TRUE( Digest( server, dir, script, "odd.log", "step 1 done\nstep 2 done\ncould not open the database file data/app.db: permission denied\naborting\n", "3", text, isError ) );
            ASSERT_TRUE( isError );
            ASSERT_TRUE( Contains( text, "Failed (exit 3" ) );
            ASSERT_TRUE( Contains( text, "The local LLM read the end of the output" ) );
            ASSERT_TRUE( Contains( text, "permission" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: delegate_to_local_llm edits a file and returns the diff (needs an LLM server and the agent)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !GitAvailable(), "needs tools/gucefMcpLocalLlm and git" );
            GUCEF_TESTFW_SKIP_IF( !AgentAvailable(), "no agent script: set LOCAL_AGENT_SCRIPT" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Delegate" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CString::StringVector names, contents;
            names.push_back( "greet.txt" );
            contents.push_back( "hello world\n" );
            ASSERT_TRUE( MakeRepo( dir, names, contents ) && CommitAll( dir ) );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CString::Empty, false ) ) );
            GUCEF_TESTFW_SKIP_IF( !LlmAvailable( server ), "no LLM server at LOCAL_LLM_URL" );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "delegate_to_local_llm", "{\"repo_dir\":" + Json( dir ) + ",\"task\":\"In greet.txt replace the word world with the word GUCEF. Change nothing else.\"}", text, isError, LlmTimeoutInMs ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "agent=claude-code" ) && Contains( text, "ended by: success" ) );
            ASSERT_TRUE( Contains( text, "diff:" ) && Contains( text, "+hello GUCEF" ) );   // a small diff is part of the result
            ASSERT_FALSE( Contains( text, "claude.ai connectors" ) );                           // local setup noise is filtered
            CORE::CString content;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "greet.txt" ), content ) && content == "hello GUCEF\n" );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: delegate_batch runs the tasks and reports each, then the combined change (needs an LLM server and the agent)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !GitAvailable(), "needs tools/gucefMcpLocalLlm and git" );
            GUCEF_TESTFW_SKIP_IF( !AgentAvailable(), "no agent script: set LOCAL_AGENT_SCRIPT" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_Batch" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CString::StringVector names, contents;
            names.push_back( "one.txt" );
            contents.push_back( "colour: red\n" );
            names.push_back( "two.txt" );
            contents.push_back( "colour: blue\n" );
            ASSERT_TRUE( MakeRepo( dir, names, contents ) && CommitAll( dir ) );

            CServer server;
            ASSERT_TRUE( server.Start( ServerArgs( CORE::CString::Empty, false ) ) );
            GUCEF_TESTFW_SKIP_IF( !LlmAvailable( server ), "no LLM server at LOCAL_LLM_URL" );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "delegate_batch", "{\"repo_dir\":" + Json( dir ) + ",\"tasks\":["
                                      "\"In one.txt replace red with green. Change nothing else and no other file.\","
                                      "\"In two.txt replace blue with yellow. Change nothing else and no other file.\"]}", text, isError, 2 * LlmTimeoutInMs ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( Contains( text, "2 of 2 tasks succeeded" ) );
            ASSERT_TRUE( Contains( text, "[1] ok (" ) && Contains( text, "[2] ok (" ) );
            ASSERT_TRUE( Contains( text, "+colour: green" ) && Contains( text, "+colour: yellow" ) );
            CORE::CString content;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "one.txt" ), content ) && content == "colour: green\n" );
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "two.txt" ), content ) && content == "colour: yellow\n" );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformMcpLocalLlmAgentTaskTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpLocalLlmAgentTasks" );

    const bool hasServer = !FindServer().IsNULLOrEmpty() && McpTestJsonAvailable();
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const bool hasBash = false;
    #else
    const bool hasBash = true;
    #endif

    GUCEF_TESTFW_LONG_TESTCASE( "Test: run_agent_task: the outcomes of the agent script, the report from report.md or the answer, the calls per tool; the scratch directory is empty at the start and removed after" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskOutcomes" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString profiles = WriteProfiles( dir );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            ASSERT_TRUE( server.Start( AgentTaskServerArgs( dir, llm.GetUrl(), profiles ) ) );
            ASSERT_TRUE( Contains( server.ToolNames(), "run_agent_task," ) );

            // done with report.md: the file is the report, the answer is not; the calls per tool from the MCP CALLS line
            CORE::CString text;
            bool isError = true;
            CORE::CDataNode structured;
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "report SECRET-TASK-TEXT" ), text, isError, structured ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( text.StartsWith( "done" ) && Contains( text, "result \xc3\xbc" ) && Contains( text, "get_portfolio 2" ) );
            ASSERT_TRUE( "done" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( "success" == McpTestAttr( structured, "endedBy" ) );
            ASSERT_TRUE( "trueforge" == McpTestAttr( structured, "agent" ) );
            ASSERT_TRUE( "model-a" == McpTestAttr( structured, "model" ) );
            ASSERT_TRUE( "file" == McpTestAttr( structured, "reportSource" ) );
            ASSERT_TRUE( "# Report\nresult \xc3\xbc\n" == McpTestAttr( structured, "report" ) );
            ASSERT_TRUE( "false" == McpTestAttr( structured, "reportTruncated" ) );
            ASSERT_TRUE( "0" == McpTestAttr( structured, "refusedCalls" ) );
            const CORE::CDataNode* toolCalls = structured.FindChild( "toolCalls" );
            ASSERT_TRUE( GUCEF_NULL != toolCalls );
            ASSERT_TRUE( "2" == McpTestAttr( *toolCalls, "get_portfolio" ) && "1" == McpTestAttr( *toolCalls, "get_quote" ) );

            // the script got the profile, the time limit of the profile and the profiles directory; the scratch
            // directory was empty, and is gone with what the agent left in it; the run log stays, without the task
            CORE::CString::StringVector call = LastAgentCall( dir );
            ASSERT_TRUE( call.size() == 8 );
            ASSERT_TRUE( call[ 0 ] == "research" && call[ 1 ] == "60" && call[ 2 ] == "60" && call[ 3 ] == profiles && call[ 5 ] == "0" );
            const CORE::CString work = call[ 4 ];
            ASSERT_TRUE( work.EndsWith( "/work" ) && Contains( work, "/logs/agent-tasks/" ) );
            ASSERT_FALSE( CORE::DirExists( work ) );
            // the task came in a file of the owner only, outside the scratch directory, which is gone after the run
            const CORE::CString taskFile = call[ 6 ];
            ASSERT_TRUE( call[ 7 ] == "600" && !taskFile.IsNULLOrEmpty() && !taskFile.StartsWith( work ) );
            ASSERT_TRUE( CORE::StripLastSubDir( taskFile ) == CORE::StripLastSubDir( work ) );
            ASSERT_FALSE( CORE::FileExists( taskFile ) );
            const CORE::CString runLog = CORE::CombinePath( CORE::StripLastSubDir( work ), "run.log" );
            CORE::CString log;
            ASSERT_TRUE( ReadFile( runLog, log ) );
            ASSERT_TRUE( Contains( log, "profile research" ) && Contains( log, "outcome: done" ) && Contains( log, "MCP CALLS:" ) );
            ASSERT_FALSE( Contains( log, "SECRET-TASK-TEXT" ) );

            // done without report.md: the final answer, without the tool call and gate lines
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "answer" ), text, isError, structured ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( "answer" == McpTestAttr( structured, "reportSource" ) );
            ASSERT_TRUE( "first line of the answer\n\nsecond line" == McpTestAttr( structured, "report" ) );

            // failed, the turn limit, the call limit, an unavailable profile upstream, the time limit
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "fail" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "failed" == McpTestAttr( structured, "outcome" ) && Contains( McpTestAttr( structured, "endedBy" ), "exit 1" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "turns" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "turn_limit" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "limit" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "call_limit" == McpTestAttr( structured, "outcome" ) && "1" == McpTestAttr( structured, "refusedCalls" ) );
            ASSERT_TRUE( "file" == McpTestAttr( structured, "reportSource" ) && "partial\n" == McpTestAttr( structured, "report" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "unavailable" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "unavailable" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( "profile unavailable: the MCP server of the profile offers none of its tools" == McpTestAttr( structured, "endedBy" ) );
            ASSERT_TRUE( "none" == McpTestAttr( structured, "reportSource" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "slow", ",\"time_limit_seconds\":1" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "time_limit" == McpTestAttr( structured, "outcome" ) );
            call = LastAgentCall( dir );
            ASSERT_TRUE( call.size() == 8 && call[ 1 ] == "1" && call[ 2 ] == "1" );

            // a profile that is not valid ends as unavailable before the agent runs
            const UInt32 runs = (UInt32) AgentTaskDirs( dir ).size();
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "broken", "answer" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "unavailable" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( Contains( McpTestAttr( structured, "endedBy" ), "profile unavailable: maxReportBytes is a whole number from 64" ) );
            ASSERT_TRUE( Contains( text, "profile unavailable: " ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "missing", "answer" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "unavailable" == McpTestAttr( structured, "outcome" ) && "profile unavailable: there is no profile missing" == McpTestAttr( structured, "endedBy" ) );
            ASSERT_TRUE( runs == (UInt32) AgentTaskDirs( dir ).size() );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_agent_task: the report is cut at maxReportBytes before a UTF-8 sequence; a report.md that is not UTF-8 or no regular file is not used" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskReport" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString profiles = WriteProfiles( dir );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            ASSERT_TRUE( server.Start( AgentTaskServerArgs( dir, llm.GetUrl(), profiles ) ) );

            // 63 bytes and a 2-byte character over the limit of 64: the cut comes before the character
            CORE::CString text;
            bool isError = true;
            CORE::CDataNode structured;
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "small", "big" ), text, isError, structured ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( "file" == McpTestAttr( structured, "reportSource" ) && "true" == McpTestAttr( structured, "reportTruncated" ) );
            const CORE::CString report = McpTestAttr( structured, "report" );
            ASSERT_TRUE( 64 == report.ByteSize() && report.EndsWith( "x" ) );
            ASSERT_TRUE( Contains( text, "truncated at 64 bytes" ) );

            // invalid UTF-8 and a symbolic link: the answer instead, with a note
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "badutf8" ), text, isError, structured ) );
            ASSERT_TRUE( !isError && "answer" == McpTestAttr( structured, "reportSource" ) && "answer instead of the file" == McpTestAttr( structured, "report" ) );
            ASSERT_TRUE( Contains( text, "report.md is not UTF-8 text" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "link" ), text, isError, structured ) );
            ASSERT_TRUE( !isError && "answer" == McpTestAttr( structured, "reportSource" ) && "answer instead of the link" == McpTestAttr( structured, "report" ) );
            ASSERT_TRUE( Contains( text, "report.md is no regular file" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: run_agent_task: arguments are refused before a profile or a slot is used" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskArgs" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString profiles = WriteProfiles( dir );
            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            ASSERT_TRUE( server.Start( AgentTaskServerArgs( dir, llm.GetUrl(), profiles ) ) );

            CORE::CString text;
            bool isError = false;
            CORE::CString longTask = "answer ";
            for ( UInt32 i=0; i<32 * 1024; ++i )
                longTask += 'x';
            ASSERT_TRUE( server.Call( "run_agent_task", AgentTaskArgs( "research", longTask ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "task is larger than 32768 bytes" ) );
            const char* badNames[] = { "../research", "a/b", ".hidden", "research/../small", "" };
            for ( size_t i=0; i<sizeof( badNames ) / sizeof( badNames[ 0 ] ); ++i )
            {
                isError = false;
                ASSERT_TRUE( server.Call( "run_agent_task", AgentTaskArgs( badNames[ i ], "answer" ), text, isError ) );
                ASSERT_TRUE( isError && Contains( text, "profile is not a profile name" ) );
            }
            isError = false;
            ASSERT_TRUE( server.Call( "run_agent_task", AgentTaskArgs( "research", "  " ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "task is empty" ) );
            isError = false;
            ASSERT_TRUE( server.Call( "run_agent_task", AgentTaskArgs( "research", "answer", ",\"time_limit_seconds\":61" ), text, isError ) );
            ASSERT_TRUE( isError && Contains( text, "time_limit_seconds is at most 60" ) );
            isError = false;
            ASSERT_TRUE( server.Call( "run_agent_task", AgentTaskArgs( "research", "answer", ",\"agent\":\"claude-code\"" ), text, isError ) );
            ASSERT_TRUE( isError );
            CORE::CString calls;
            ASSERT_FALSE( ReadFile( CORE::CombinePath( dir, "calls" ), calls ) );
            ASSERT_TRUE( AgentTaskDirs( dir ).empty() );

            // local_llm_status names the profiles, valid or not and why
            isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "Profiles for run_agent_task: broken (invalid: maxReportBytes is a whole number from 64 to 1048576), research (valid), small (valid)" ) );
            ASSERT_TRUE( server.Stop() );

            // without a profiles directory the tool is not offered
            CORE::CProcess::TStringVector args = AgentServerArgs( dir, llm.GetUrl(), CORE::CString::Empty, CORE::CString::Empty );
            args.push_back( "--trueforge-script" );
            args.push_back( WriteProfileTrueForgeAgent( dir ) );
            CServer plain;
            ASSERT_TRUE( plain.Start( args ) );
            ASSERT_FALSE( Contains( plain.ToolNames(), "run_agent_task" ) );
            ASSERT_TRUE( plain.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_agent_task: through the MCP tasks flow with its structured result; tasks/cancel stops the agent; the newest 50 task directories are kept" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskFlow" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString profiles = WriteProfiles( dir );

            // task directories of earlier runs, older than any new one; some with a scratch directory a stop left
            const CORE::CString root = CORE::CombinePath( CORE::CombinePath( dir, "logs" ), "agent-tasks" );
            for ( UInt32 i=1; i<=55; ++i )
            {
                char name[ 64 ];
                sprintf( name, "20000101T000000Z-%06u", (unsigned int) i );
                const CORE::CString taskDir = CORE::CombinePath( root, name );
                CORE::CreateDirs( CORE::CombinePath( taskDir, "work" ) );
                ASSERT_TRUE( WriteFile( CORE::CombinePath( taskDir, "run.log" ), "old\n" ) );
            }

            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            ASSERT_TRUE( server.Start( AgentTaskServerArgs( dir, llm.GetUrl(), profiles ) ) );

            CORE::CDataNode response;
            ASSERT_TRUE( CallAsTask( server, "run_agent_task", AgentTaskArgs( "research", "report" ), response ) );
            ASSERT_TRUE( "task" == McpTestResultAttr( response, "resultType" ) );
            const CORE::CString taskId = McpTestResultAttr( response, "taskId" );
            ASSERT_FALSE( taskId.IsNULLOrEmpty() );
            CORE::CDataNode task;
            ASSERT_TRUE( WaitForTaskState( server, taskId, "completed", task ) );
            const CORE::CDataNode* result = McpTestResultChild( task, "result" );
            ASSERT_TRUE( GUCEF_NULL != result );
            ASSERT_TRUE( McpTestFirstText( result ).StartsWith( "done" ) );
            const CORE::CDataNode* structured = result->FindChild( "structuredContent" );
            ASSERT_TRUE( GUCEF_NULL != structured );
            ASSERT_TRUE( "done" == McpTestAttr( *structured, "outcome" ) && "file" == McpTestAttr( *structured, "reportSource" ) );
            ASSERT_TRUE( "# Report\nresult \xc3\xbc\n" == McpTestAttr( *structured, "report" ) );
            const CORE::CDataNode* toolCalls = structured->FindChild( "toolCalls" );
            ASSERT_TRUE( GUCEF_NULL != toolCalls && "2" == McpTestAttr( *toolCalls, "get_portfolio" ) );

            // 55 old ones and the new one: the 6 oldest are gone, the scratch directories the others held too
            CORE::CString::StringVector dirs = AgentTaskDirs( dir );
            ASSERT_TRUE( 50 == dirs.size() );
            ASSERT_TRUE( "20000101T000000Z-000007" == dirs[ 0 ] );
            ASSERT_FALSE( dirs[ 49 ].StartsWith( "2000" ) );
            for ( size_t i=0; i<dirs.size(); ++i )
                ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( root, dirs[ i ] ), "work" ) ) );

            // a run that would go on for a minute: cancelling its task stops the agent, its scratch directory goes
            ASSERT_TRUE( CallAsTask( server, "run_agent_task", AgentTaskArgs( "research", "hang" ), response ) );
            const CORE::CString hangId = McpTestResultAttr( response, "taskId" );
            ASSERT_FALSE( hangId.IsNULLOrEmpty() );
            const CORE::CString reportWork = LastAgentCall( dir )[ 4 ];
            CORE::CString hangWork = reportWork;
            for ( int i=0; i<600 && hangWork == reportWork; ++i )
            {
                MT::PrecisionDelay( 50 );
                const CORE::CString::StringVector call = LastAgentCall( dir );
                if ( call.size() == 8 )
                    hangWork = call[ 4 ];
            }
            ASSERT_TRUE( hangWork != reportWork && CORE::DirExists( hangWork ) );
            CORE::CDataNode answer;
            ASSERT_TRUE( server.Request( "tasks/cancel", "\"taskId\":" + Json( hangId ), answer, TasksCapabilities ) );
            ASSERT_TRUE( WaitForTaskState( server, hangId, "cancelled", task ) );
            ASSERT_TRUE( WaitForFileText( CORE::CombinePath( dir, "stopped" ), "stopped" ) );
            bool removed = false;
            for ( int i=0; i<600 && !removed; ++i )
            {
                removed = !CORE::DirExists( hangWork );
                if ( !removed )
                    MT::PrecisionDelay( 50 );
            }
            ASSERT_TRUE( removed );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: run_agent_task over HTTP: the caller token of a profile sees and calls run_agent_task for its own profile only; the lab token keeps every tool" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskHttp" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            const CORE::CString profiles = WriteProfiles( dir );
            const CORE::CString callerToken = "research-caller-token-0123456789abcdefghijklmnop";
            CORE::CString problem;
            ASSERT_TRUE( CORE::CreateOwnerOnlyFile( CORE::CombinePath( CORE::CombinePath( profiles, "research" ), "caller-token" ),
                                                    callerToken.C_String(), callerToken.ByteSize() - 1, problem ) );

            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            const UInt16 port = TESTFW::CTlsTestServer::FindFreePort();
            const CORE::CString url = "http://127.0.0.1:" + CORE::UInt16ToString( port ) + "/mcp";
            const CORE::CString tokenFile = CORE::CombinePath( dir, "mcp-token" );
            CORE::CProcess::TStringVector args = AgentTaskServerArgs( dir, llm.GetUrl(), profiles );
            args.push_back( "--listen" ); args.push_back( "127.0.0.1:" + CORE::UInt16ToString( port ) );
            args.push_back( "--token-file" ); args.push_back( tokenFile );
            args.push_back( "--token-set-dir" ); args.push_back( profiles );
            CORE::CProcess process;
            process.SetIsolateFromParent( true );
            ASSERT_TRUE( process.Launch( FindServer(), args, CORE::CString::Empty, ChildEnvironment() ) );
            bool listening = false;
            for ( int i=0; i<500 && !listening; ++i )
            {
                listening = TESTFW::CTlsTestServer::CanConnect( port ) && CORE::FileExists( tokenFile );
                if ( !listening )
                    MT::ThreadDelay( 20 );
            }
            ASSERT_TRUE( listening );
            CORE::CString labToken;
            ASSERT_TRUE( ReadFile( tokenFile, labToken ) );
            labToken = labToken.Trim( true ).Trim( false );

            const CORE::CString list = "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"tools/list\",\"params\":{}}";
            const CORE::CString status = "{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"tools/call\",\"params\":{\"name\":\"local_llm_status\",\"arguments\":{}}}";
            const CORE::CString own = "{\"jsonrpc\":\"2.0\",\"id\":3,\"method\":\"tools/call\",\"params\":{\"name\":\"run_agent_task\",\"arguments\":" +
                                      AgentTaskArgs( "research", "answer" ) + "}}";
            const CORE::CString other = "{\"jsonrpc\":\"2.0\",\"id\":4,\"method\":\"tools/call\",\"params\":{\"name\":\"run_agent_task\",\"arguments\":" +
                                        AgentTaskArgs( "small", "answer" ) + "}}";

            // the caller token of the profile: run_agent_task only, for its own profile
            CORE::CString text;
            ASSERT_TRUE( 200 == McpHttpPost( url, callerToken, list, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "\"run_agent_task\"" ) );
            ASSERT_FALSE( Contains( text, "\"local_llm_status\"" ) || Contains( text, "\"delegate_to_local_llm\"" ) || Contains( text, "\"ask_local_llm\"" ) );
            McpHttpPost( url, callerToken, status, CORE::CString::Empty, text );
            ASSERT_FALSE( Contains( text, "model-a" ) );
            ASSERT_TRUE( Contains( text, "error" ) || Contains( text, "\"isError\":true" ) );
            ASSERT_TRUE( 200 == McpHttpPost( url, callerToken, other, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "own profile only" ) && Contains( text, "\"isError\":true" ) );
            ASSERT_TRUE( 200 == McpHttpPost( url, callerToken, own, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "\"outcome\":\"done\"" ) && Contains( text, "first line of the answer" ) );
            ASSERT_TRUE( 401 == McpHttpPost( url, "not-a-token", list, CORE::CString::Empty, text ) );

            // one task at a time per profile caller: a second call while one runs ends as no_slot at once
            const CORE::CString slow = "{\"jsonrpc\":\"2.0\",\"id\":5,\"method\":\"tools/call\",\"params\":{\"name\":\"run_agent_task\",\"arguments\":" +
                                       AgentTaskArgs( "research", "slow", ",\"time_limit_seconds\":4" ) + "}}";
            const CORE::CString before = LastAgentCall( dir )[ 4 ];
            CORE::CProcess first;
            CORE::CProcess::TStringVector curlArgs;
            curlArgs.push_back( "-s" ); curlArgs.push_back( "-o" ); curlArgs.push_back( "/dev/null" );
            curlArgs.push_back( "-H" ); curlArgs.push_back( "Authorization: Bearer " + callerToken );
            curlArgs.push_back( "-H" ); curlArgs.push_back( "Content-Type: application/json" );
            curlArgs.push_back( "-H" ); curlArgs.push_back( "Accept: application/json, text/event-stream" );
            curlArgs.push_back( "-H" ); curlArgs.push_back( "MCP-Protocol-Version: 2025-11-25" );
            curlArgs.push_back( "--data-binary" ); curlArgs.push_back( slow );
            curlArgs.push_back( url );
            ASSERT_TRUE( first.Launch( "curl", curlArgs, CORE::CString::Empty ) );
            bool running = false;
            for ( int i=0; i<200 && !running; ++i )
            {
                MT::PrecisionDelay( 50 );
                const CORE::CString::StringVector call = LastAgentCall( dir );
                running = call.size() == 8 && call[ 4 ] != before;
            }
            ASSERT_TRUE( running );
            ASSERT_TRUE( 200 == McpHttpPost( url, callerToken, own, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "no_slot" ) && Contains( text, "one at a time" ) );
            Int32 curlExit = -1;
            ASSERT_TRUE( first.WaitForExit( 60000, curlExit ) && 0 == curlExit );
            ASSERT_TRUE( 200 == McpHttpPost( url, callerToken, own, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "first line of the answer" ) );

            // the lab token: every tool, any profile
            ASSERT_TRUE( 200 == McpHttpPost( url, labToken, list, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "\"run_agent_task\"" ) && Contains( text, "\"local_llm_status\"" ) && Contains( text, "\"delegate_to_local_llm\"" ) );
            ASSERT_TRUE( 200 == McpHttpPost( url, labToken, status, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "model-a" ) );
            ASSERT_TRUE( 200 == McpHttpPost( url, labToken, other, CORE::CString::Empty, text ) );
            ASSERT_TRUE( Contains( text, "\"outcome\":\"done\"" ) );

            ASSERT_TRUE( process.Terminate( true, 15000 ) );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: run_agent_task: the gate next to the agent script checks the profile strictly (needs LOCAL_TRUEFORGE_SCRIPT and python3)" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash, "needs tools/gucefMcpLocalLlm and bash" );
            const CORE::CString realScript = TrueForgeScript();
            const CORE::CString realGate = realScript.IsNULLOrEmpty() ? CORE::CString::Empty
                                           : CORE::CombinePath( CORE::CombinePath( CORE::StripFilename( realScript ), "sandbox" ), "mcpgate.py" );
            GUCEF_TESTFW_SKIP_IF( realGate.IsNULLOrEmpty() || !CORE::FileExists( realGate ) || !PythonAvailable(), "needs LOCAL_TRUEFORGE_SCRIPT next to sandbox/mcpgate.py and python3" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskGate" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( CORE::CombinePath( dir, "sandbox" ) );
            ASSERT_TRUE( CORE::CreateSymbolicLink( CORE::CombinePath( CORE::CombinePath( dir, "sandbox" ), "mcpgate.py" ), realGate, false ) );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            ASSERT_TRUE( WriteProfile( profiles, "research", "60", "65536" ) );
            ASSERT_TRUE( WriteProfile( profiles, "extra", "60", "65536", ",\"unexpected\":1" ) );

            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            ASSERT_TRUE( server.Start( AgentTaskServerArgs( dir, llm.GetUrl(), profiles ) ) );
            CORE::CString text;
            bool isError = true;
            ASSERT_TRUE( server.Call( "local_llm_status", "{}", text, isError ) );
            ASSERT_TRUE( Contains( text, "extra (invalid: unknown key(s) in the profile" ) && Contains( text, "research (valid)" ) );
            CORE::CDataNode structured;
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "extra", "answer" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "unavailable" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( Contains( McpTestAttr( structured, "endedBy" ), "profile unavailable: unknown key(s) in the profile" ) );
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "research", "answer" ), text, isError, structured ) );
            ASSERT_TRUE( !isError && "done" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: run_agent_task with sources: a copy of the committed files only, the change kept as a patch that applies, an unknown source makes the profile unavailable" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !hasServer || !hasBash || !GitAvailable(), "needs tools/gucefMcpLocalLlm, bash and git" );
            TESTFW::CScopedTestDir scratch( "gucefMcpLocalLlm_TestApp_AgentTaskSources" );
            const CORE::CString dir = scratch.GetPath();
            CORE::CreateDirs( dir );
            // the repository: a.txt and b.txt committed, then an uncommitted change, an untracked and an ignored file
            const CORE::CString repo = CORE::CombinePath( dir, "repo" );
            CORE::CString::StringVector names;
            CORE::CString::StringVector contents;
            names.push_back( "a.txt" ); contents.push_back( "one\n" );
            names.push_back( "b.txt" ); contents.push_back( "two\n" );
            names.push_back( ".gitignore" ); contents.push_back( "secret.env\n" );
            ASSERT_TRUE( MakeRepo( repo, names, contents ) && CommitAll( repo ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "a.txt" ), "UNCOMMITTED\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "untracked.txt" ), "x\n" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( repo, "secret.env" ), "TOKEN=1\n" ) );

            const CORE::CString sourcesFile = CORE::CombinePath( dir, "sources.json" );
            ASSERT_TRUE( WriteFile( sourcesFile, "{\"format\":\"GUCEF.AgentTaskSources\",\"version\":1,\"sources\":[{\"name\":\"repo\",\"repo\":" +
                                                 Json( repo.C_String() ) + "}]}" ) );
            const CORE::CString profiles = CORE::CombinePath( dir, "profiles" );
            CORE::CreateDirs( CORE::CombinePath( profiles, "coding" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( CORE::CombinePath( profiles, "coding" ), "profile.json" ),
                                    "{\"format\":\"GUCEF.McpAgentProfile\",\"version\":1,\"name\":\"coding\",\"sources\":[\"repo\"],\"timeLimitSeconds\":60}" ) );
            CORE::CreateDirs( CORE::CombinePath( profiles, "other" ) );
            ASSERT_TRUE( WriteFile( CORE::CombinePath( CORE::CombinePath( profiles, "other" ), "profile.json" ),
                                    "{\"format\":\"GUCEF.McpAgentProfile\",\"version\":1,\"name\":\"other\",\"sources\":[\"elsewhere\"]}" ) );

            CFakeLlamaServer llm( "model-a" );
            ASSERT_TRUE( llm.Start() );
            CServer server;
            CORE::CProcess::TStringVector args = AgentTaskServerArgs( dir, llm.GetUrl(), profiles );
            args.push_back( "--sources-file" );
            args.push_back( sourcesFile );
            ASSERT_TRUE( server.Start( args ) );

            CORE::CString text;
            bool isError = true;
            CORE::CDataNode structured;
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "coding", "change it" ), text, isError, structured ) );
            ASSERT_FALSE( isError );
            ASSERT_TRUE( "what I did\n" == McpTestAttr( structured, "report" ) );
            // the copy held the committed files only; the agent was told about it in front of the task
            CORE::CString copied;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "copied" ), copied ) );
            ASSERT_TRUE( Contains( copied, ".gitignore " ) && Contains( copied, "a.txt " ) && Contains( copied, "b.txt " ) );
            ASSERT_FALSE( Contains( copied, "untracked" ) || Contains( copied, "secret" ) || Contains( copied, ".git " ) );
            CORE::CString taskStart;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( dir, "task-start" ), taskStart ) );
            ASSERT_TRUE( taskStart.StartsWith( "Your working directory holds copies of these repositories" ) && Contains( taskStart, "repo/ (commit " ) );
            ASSERT_FALSE( Contains( taskStart, repo ) );

            // the change: a.txt, new.txt (despite the .gitignore of the agent), .gitattributes and .gitignore
            const CORE::CDataNode* changes = structured.FindChild( "changes" );
            ASSERT_TRUE( GUCEF_NULL != changes && 1 == changes->GetNrOfChildNodes() );
            const CORE::CDataNode& change = *(*changes->ConstBegin());
            ASSERT_TRUE( "repo" == McpTestAttr( change, "source" ) );
            ASSERT_TRUE( "4" == McpTestAttr( change, "files" ) );
            const CORE::CString patchName = McpTestAttr( change, "patch" );
            ASSERT_TRUE( patchName.EndsWith( "-repo.patch" ) && Contains( text, "kept for review as " + patchName ) );
            const CORE::CString patchFile = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( dir, "logs" ), "agent-reviews" ), patchName );
            CORE::CString patch;
            ASSERT_TRUE( ReadFile( patchFile, patch ) && Contains( patch, "+changed" ) && Contains( patch, "+fresh" ) );

            // the repository itself is untouched, and the patch applies to its commit
            CORE::CString a;
            ASSERT_TRUE( ReadFile( CORE::CombinePath( repo, "a.txt" ), a ) && a == "UNCOMMITTED\n" );
            ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( repo, "new.txt" ) ) );
            ASSERT_TRUE( 0 == Git( repo, "checkout", "-q", "--", "a.txt" ) );
            ASSERT_TRUE( 0 == Git( repo, "apply", "--check", patchFile.C_String() ) );

            // a profile with a source the server does not have is unavailable
            ASSERT_TRUE( CallAgentTask( server, AgentTaskArgs( "other", "change it" ), text, isError, structured ) );
            ASSERT_TRUE( isError && "unavailable" == McpTestAttr( structured, "outcome" ) );
            ASSERT_TRUE( Contains( McpTestAttr( structured, "endedBy" ), "has no source elsewhere" ) );
            ASSERT_TRUE( server.Stop() );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
