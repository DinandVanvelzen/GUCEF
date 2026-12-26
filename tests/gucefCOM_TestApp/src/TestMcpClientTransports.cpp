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

#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H

#include "TestMcpSupport.h"
#include "TestMcpClientTransports.h"

#include "DVCPPOSWRAP.h"
#include "gucefCOM_CComGlobal.h"
#include "gucefCOM_CMcpClient.h"
#include "gucefCOM_CMcpTcpTransport.h"
#include "gucefCOM_CMcpRpcTransport.h"
#include "gucefCOM_CRpcTcpTransportListener.h"
#include "gucefCOMCORE_CComCoreGlobal.h"
#include "gucefCOMCORE_CRpcHost.h"
#include "gucefCOMCORE_CRpcContractRegistry.h"
#include "gucefCOMCORE_CTlsProviderRegistry.h"
#include "gucef_test_tls_server.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

/** A server with a tool on the pulse generator of the test thread, which drives it while a client waits */
struct SServerFixture
{
    CMcpTestRig rig;
    COM::CMcpTcpTransport* tcp;
    COM::CIMcpTransportPtr tcpPtr;

    SServerFixture( void ) : rig(), tcp( GUCEF_NULL ), tcpPtr()
    {
        CORE::CString error;
        rig.server->GetToolRegistry().Register( COM::CIMcpToolPtr( GUCEF_NEW CMcpTestTool( "echo", CMcpTestTool::ECHO ) ), error );
    }

    bool ServeTcp( UInt16 port = 0 )
    {
        tcpPtr = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( "tcp" );
        CORE::CDataNode config( GUCEF_DATATYPE_OBJECT );
        config.SetAttribute( "port", (UInt32) port );
        config.SetAttribute( "requireToken", false );
        if ( tcpPtr.IsNULL() || !tcpPtr->LoadConfig( config ) || !rig.server->AddTransport( tcpPtr ) || !rig.server->Start() )
            return false;
        tcp = static_cast< COM::CMcpTcpTransport* >( tcpPtr.GetPointerAlways() );
        return tcp->GetBoundPort() > 0;
    }

    /** TCP with a token file the server makes, and TLS when certificates are given */
    bool ServeProtectedTcp( const CORE::CString& tokenFile, const CORE::CString& certificate, const CORE::CString& key )
    {
        tcpPtr = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( "tcp" );
        CORE::CDataNode config( GUCEF_DATATYPE_OBJECT );
        config.SetAttribute( "port", (UInt32) 0 );
        config.SetAttribute( "tokenFile", CORE::CVariant( tokenFile ) );
        if ( !certificate.IsNULLOrEmpty() )
        {
            config.SetAttribute( "certificateChainPath", CORE::CVariant( certificate ) );
            config.SetAttribute( "privateKeyPath", CORE::CVariant( key ) );
        }
        if ( tcpPtr.IsNULL() || !tcpPtr->LoadConfig( config ) || !rig.server->AddTransport( tcpPtr ) || !rig.server->Start() )
            return false;
        tcp = static_cast< COM::CMcpTcpTransport* >( tcpPtr.GetPointerAlways() );
        return tcp->GetBoundPort() > 0;
    }

    void OnlyRevision( const char* off )
    {
        COM::CMcpServerSettings settings = rig.server->GetSettings();
        settings.m_protocolRevisions[ off ] = false;
        rig.SetSettings( settings );
    }

    /** Pulses the server until the asynchronous call of the client has its result */
    bool Wait( const CORE::CFutureResult& future, COM::CMcpClientToolResult& result, CORE::CDataNode* tools = GUCEF_NULL )
    {
        for ( UInt32 i=0; i<15000; ++i )
        {
            if ( COM::CMcpClient::TryGetAsyncResult( future, result, tools ) )
                return true;
            rig.Pulse();
        }
        return false;
    }
};

COM::CMcpClientSettings
ClientSettings( const CORE::CString& transport, const CORE::CString& url )
{
    COM::CMcpClientSettings settings;
    settings.transportType = transport;
    settings.url = url;
    settings.requestTimeoutMs = 10000;
    return settings;
}

CORE::CDataNode
EchoArguments( void )
{
    CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "text", CORE::CVariant( "hello" ) );
    return arguments;
}

/** tools/list and a tool call of a connected client; the version the two agreed on */
bool
UseTheServer( SServerFixture& server, COM::CMcpClientPtr client, const char* expectedVersion )
{
    COM::CMcpClientToolResult result;
    CORE::CDataNode tools;
    if ( !server.Wait( client->ListToolsAsync(), result, &tools ) || result.errorClass != COM::MCPCLIENT_ERROR_NONE || 1 != McpTestChildCount( &tools ) )
        return false;
    if ( client->GetProtocolVersion() != expectedVersion )
        return false;
    return server.Wait( client->CallToolAsync( "echo", EchoArguments() ), result ) && result.errorClass == COM::MCPCLIENT_ERROR_NONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
TestTcpClient( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A client over TCP agrees on the newest version both speak" )
        try
        {
            SServerFixture server;
            ASSERT_TRUE( server.ServeTcp() );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( "tcp", "tcp://127.0.0.1:" + CORE::ToString( server.tcp->GetBoundPort() ) ) ) );
            ASSERT_TRUE( client->GetProtocolVersion().IsNULLOrEmpty() );
            ASSERT_TRUE( UseTheServer( server, client, "2026-07-28" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A client makes the handshake with a server that has only that, and again after the server was restarted" )
        try
        {
            SServerFixture server;
            server.OnlyRevision( "2026-07-28" );
            ASSERT_TRUE( server.ServeTcp() );
            const UInt16 port = server.tcp->GetBoundPort();
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( ClientSettings( "tcp", "tcp://127.0.0.1:" + CORE::ToString( port ) ) ) );
            ASSERT_TRUE( UseTheServer( server, client, "2025-11-25" ) );

            // tasks are no part of that version: refused by the client, not sent
            COM::CMcpClientToolResult result;
            ASSERT_TRUE( server.Wait( client->GetTaskAsync( "1" ), result ) && result.errorClass == COM::MCPCLIENT_ERROR_PROTOCOL );

            // the connection and with it the session are gone: the client agrees again by itself
            server.tcp->Stop( false );
            server.rig.Pulse( 20 );
            CORE::CDataNode samePort( GUCEF_DATATYPE_OBJECT );
            samePort.SetAttribute( "port", (UInt32) port );
            samePort.SetAttribute( "requireToken", false );
            ASSERT_TRUE( server.tcp->LoadConfig( samePort ) && server.tcp->Start( *server.rig.server ) );
            ASSERT_TRUE( server.tcp->GetBoundPort() == port );
            server.rig.Pulse( 20 );
            ASSERT_TRUE( UseTheServer( server, client, "2025-11-25" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A client limited to one version, a server without it, and an unusable url" )
        try
        {
            SServerFixture server;
            server.OnlyRevision( "2025-11-25" );
            ASSERT_TRUE( server.ServeTcp() );
            COM::CMcpClientSettings settings = ClientSettings( "tcp", "tcp://127.0.0.1:" + CORE::ToString( server.tcp->GetBoundPort() ) );
            settings.protocolVersions.push_back( "2025-11-25" );
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( settings ) );
            COM::CMcpClientToolResult result;
            ASSERT_TRUE( server.Wait( client->ListToolsAsync(), result ) && result.errorClass != COM::MCPCLIENT_ERROR_NONE );
            ASSERT_TRUE( client->GetProtocolVersion().IsNULLOrEmpty() );

            ASSERT_FALSE( client->SetSettings( ClientSettings( "tcp", "http://127.0.0.1:1/mcp" ) ) );
            // plain TCP stays on this computer
            ASSERT_FALSE( client->SetSettings( ClientSettings( "tcp", "tcp://10.1.2.3:4000" ) ) );
            ASSERT_FALSE( client->SetSettings( ClientSettings( "stdio", CORE::CString::Empty ) ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestProtectedClients( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A client over TCP gives the token of its token file, over TLS to the authority it trusts" )
        CORE::CString whyNot;
        GUCEF_TESTFW_SKIP_IF( !TESTFW::CTlsTestCerts::IsToolAvailable(), "the openssl command line tool is not available" );
        GUCEF_TESTFW_SKIP_IF( !COMCORE::CComCoreGlobal::Instance()->GetTlsProviderRegistry().IsAnyAvailable( whyNot ), "this system has no TLS provider" );
        try
        {
            TESTFW::CTlsTestCerts certs;
            ASSERT_TRUE( certs.IsReady() );
            const CORE::CString tokenFile = certs.GetPath( "client_transport.token" );
            SServerFixture server;
            ASSERT_TRUE( server.ServeProtectedTcp( tokenFile, certs.GetPath( "good.crt" ), certs.GetPath( "good.key" ) ) );
            const CORE::CString url = "tls://127.0.0.1:" + CORE::ToString( server.tcp->GetBoundPort() );

            COM::CMcpClientSettings settings = ClientSettings( "tcp", url );
            settings.caBundlePath = certs.GetPath( "ca.crt" );
            settings.tokenFile = tokenFile;
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            ASSERT_TRUE( client->SetSettings( settings ) );
            ASSERT_TRUE( UseTheServer( server, client, "2026-07-28" ) );

            // without the token nothing is served, and an authority that is not the pinned one is not trusted
            COM::CMcpClientToolResult result;
            COM::CMcpClientSettings noToken = settings;
            noToken.tokenFile.Clear();
            ASSERT_TRUE( client->SetSettings( noToken ) );
            ASSERT_TRUE( server.Wait( client->ListToolsAsync(), result ) && result.errorClass != COM::MCPCLIENT_ERROR_NONE );
            COM::CMcpClientSettings otherAuthority = settings;
            otherAuthority.caBundlePath = certs.GetPath( "other_ca.crt" );
            ASSERT_TRUE( client->SetSettings( otherAuthority ) );
            ASSERT_TRUE( server.Wait( client->ListToolsAsync(), result ) && result.errorClass == COM::MCPCLIENT_ERROR_TRANSPORT );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestRpcClient( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A client over RPC uses a server that offers MCP on an RPC host" )
        try
        {
            SServerFixture server;
            COMCORE::CRpcContractRegistry serverContracts;
            serverContracts.SetCacheDirectory( CORE::CString::Empty );
            COMCORE::CRpcHostSettings hostSettings;
            hostSettings.endpointSettings.contractRegistry = &serverContracts;
            COMCORE::CRpcHost host( server.rig.pulseGenerator, hostSettings );
            COM::CIMcpTransportPtr rpc = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( "rpc" );
            ASSERT_TRUE( !rpc.IsNULL() );
            static_cast< COM::CMcpRpcTransport* >( rpc.GetPointerAlways() )->SetServiceSet( host.GetServiceSet() );
            ASSERT_TRUE( server.rig.server->AddTransport( rpc ) && server.rig.server->Start() );
            ASSERT_TRUE( host.Start() );
            COMCORE::CIRpcTransportListenerPtr listener = COMCORE::CComCoreGlobal::Instance()->GetRpcTransportListenerFactory().Create( "tcp" );
            ASSERT_TRUE( !listener.IsNULL() && listener->SetPulseGenerator( server.rig.pulseGenerator ) && listener->Listen( CORE::CUri( "tcp://127.0.0.1:0" ) ) );
            ASSERT_TRUE( host.AddListener( listener ) );
            {
                COM::CMcpClientPtr client = COM::CMcpClient::Create();
                ASSERT_TRUE( client->SetSettings( ClientSettings( "rpc", "rpc://127.0.0.1:" + listener->GetListenUri().GetAuthorityPort() ) ) );
                ASSERT_TRUE( UseTheServer( server, client, "2026-07-28" ) );
            }
            listener->StopListening();
            server.rig.Pulse( 20 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestRpcTlsClient( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "Test: A client over RPC with TLS trusts the pinned authority only" )
        CORE::CString whyNot;
        GUCEF_TESTFW_SKIP_IF( !TESTFW::CTlsTestCerts::IsToolAvailable(), "the openssl command line tool is not available" );
        GUCEF_TESTFW_SKIP_IF( !COMCORE::CComCoreGlobal::Instance()->GetTlsProviderRegistry().IsAnyAvailable( whyNot ), "this system has no TLS provider" );
        try
        {
            TESTFW::CTlsTestCerts certs;
            ASSERT_TRUE( certs.IsReady() );
            SServerFixture server;
            COMCORE::CRpcContractRegistry serverContracts;
            serverContracts.SetCacheDirectory( CORE::CString::Empty );
            COMCORE::CRpcHostSettings hostSettings;
            hostSettings.endpointSettings.contractRegistry = &serverContracts;
            COMCORE::CRpcHost host( server.rig.pulseGenerator, hostSettings );
            COM::CIMcpTransportPtr rpc = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( "rpc" );
            ASSERT_TRUE( !rpc.IsNULL() );
            static_cast< COM::CMcpRpcTransport* >( rpc.GetPointerAlways() )->SetServiceSet( host.GetServiceSet() );
            ASSERT_TRUE( server.rig.server->AddTransport( rpc ) && server.rig.server->Start() && host.Start() );

            COMCORE::CTlsServerSettings tls;
            tls.SetCertificateChainPath( certs.GetPath( "good.crt" ) );
            tls.SetPrivateKeyPath( certs.GetPath( "good.key" ) );
            COMCORE::CIRpcTransportListenerPtr listener = COMCORE::CComCoreGlobal::Instance()->GetRpcTransportListenerFactory().Create( "tcp" );
            ASSERT_TRUE( !listener.IsNULL() );
            static_cast< COM::CRpcTcpTransportListener* >( listener.GetPointerAlways() )->SetTlsSettings( tls );
            ASSERT_TRUE( listener->SetPulseGenerator( server.rig.pulseGenerator ) && listener->Listen( CORE::CUri( "tcp://127.0.0.1:0" ) ) && host.AddListener( listener ) );
            {
                COM::CMcpClientSettings settings = ClientSettings( "rpc", "rpcs://127.0.0.1:" + listener->GetListenUri().GetAuthorityPort() );
                settings.caBundlePath = certs.GetPath( "ca.crt" );
                COM::CMcpClientPtr client = COM::CMcpClient::Create();
                ASSERT_TRUE( client->SetSettings( settings ) );
                ASSERT_TRUE( UseTheServer( server, client, "2026-07-28" ) );

                settings.caBundlePath = certs.GetPath( "other_ca.crt" );
                ASSERT_TRUE( client->SetSettings( settings ) );
                COM::CMcpClientToolResult result;
                ASSERT_TRUE( server.Wait( client->ListToolsAsync(), result ) && result.errorClass != COM::MCPCLIENT_ERROR_NONE );
            }
            listener->StopListening();
            server.rig.Pulse( 20 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestStdioClient( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A client starts a server program and uses it over stdio (GUCEF_TEST_MCPECHO_EXE)" )
        const CORE::CString echo = CORE::GetEnv( "GUCEF_TEST_MCPECHO_EXE" );
        if ( echo.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_MCPECHO_EXE is not set" );
        try
        {
            for ( int run=0; run<2; ++run )
            {
                COM::CMcpClientSettings settings = ClientSettings( "stdio", CORE::CString::Empty );
                settings.command = echo;
                settings.commandArguments.push_back( "--transport" );
                settings.commandArguments.push_back( "stdio" );
                settings.commandArguments.push_back( "--log-file" );
                settings.commandArguments.push_back( "mcpecho_stdio_client.log" );
                if ( 1 == run )
                    settings.protocolVersions.push_back( "2025-11-25" );
                COM::CMcpClientPtr client = COM::CMcpClient::Create();
                ASSERT_TRUE( client->SetSettings( settings ) );
                CORE::CDataNode tools;
                COM::CMcpClientToolResult result;
                ASSERT_TRUE( client->ListTools( tools, result ) );
                ASSERT_TRUE( McpTestChildCount( &tools ) > 0 );
                ASSERT_TRUE( client->GetProtocolVersion() == ( 0 == run ? "2026-07-28" : "2025-11-25" ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformMcpClientTransportTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefCOM.McpClientTransports" );

    if ( !McpTestJsonAvailable() )
        return;
    TestTcpClient();
    TestProtectedClients();
    TestRpcClient();
    TestRpcTlsClient();
    TestStdioClient();
}

/*-------------------------------------------------------------------------*/
