/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CIMCPTOOL_H
#include "gucefCOM_CIMcpTool.h"
#define GUCEF_COM_CIMCPTOOL_H
#endif /* GUCEF_COM_CIMCPTOOL_H ? */

#ifndef GUCEF_COM_CMCPTOOLREGISTRY_H
#include "gucefCOM_CMcpToolRegistry.h"
#define GUCEF_COM_CMCPTOOLREGISTRY_H
#endif /* GUCEF_COM_CMCPTOOLREGISTRY_H ? */

#ifndef GUCEF_COM_CMCPTOOLRESULT_H
#include "gucefCOM_CMcpToolResult.h"
#define GUCEF_COM_CMCPTOOLRESULT_H
#endif /* GUCEF_COM_CMCPTOOLRESULT_H ? */

#ifndef GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#include "gucefCOM_CMcpToolDescriptor.h"
#define GUCEF_COM_CMCPTOOLDESCRIPTOR_H
#endif /* GUCEF_COM_CMCPTOOLDESCRIPTOR_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

#include "TestAgenticMcpServer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace AGENTICTEST {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* TestToken = "agentic-test-token-4711";

class CCountingTool : public COM::CIMcpTool
{
    public:

    CCountingTool( const char* name, bool readOnly, const char* answer )
        : calls( 0 ), m_name( name ), m_answer( answer ), m_readOnly( readOnly )
    {
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.description = "A tool of the tests";
        descriptor.SetNoArguments();
        descriptor.effect = m_readOnly ? COM::MCP_TOOLEFFECT_READ_ONLY : COM::MCP_TOOLEFFECT_ADDITIVE;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE { return COM::MCP_EXECUTION_CALLING_THREAD; }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        result.AddText( m_answer );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    volatile UInt32 calls;

    private:

    CORE::CString m_name;
    CORE::CString m_answer;
    bool m_readOnly;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestMcpServer::CTestMcpServer( void )
    : MT::CActiveObject()
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_server( GUCEF_NULL )
    , m_transport()
    , m_status( GUCEF_NULL )
    , m_start( GUCEF_NULL )
    , m_running( false )
{
}

/*-------------------------------------------------------------------------*/

CTestMcpServer::~CTestMcpServer()
{
    if ( m_running )
        Deactivate( false, true );
    if ( GUCEF_NULL != m_server )
    {
        m_server->Stop( false );
        GUCEF_DELETE m_server;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestMcpServer::Start( void )
{
    // registers the transport and the authenticator
    WEB::CWebGlobal::Instance();

    m_server = GUCEF_NEW COM::CMcpServer( m_pulseGenerator );
    CORE::CString error;
    m_status = GUCEF_NEW CCountingTool( "build_status", true, "build 41 of main passed" );
    m_server->GetToolRegistry().Register( COM::CIMcpToolPtr( m_status ), error );
    m_start = GUCEF_NEW CCountingTool( "start_build", false, "started" );
    m_server->GetToolRegistry().Register( COM::CIMcpToolPtr( m_start ), error );

    m_transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
    if ( m_transport.IsNULL() )
        return false;
    WEB::CMcpStreamableHttpTransport* http = static_cast< WEB::CMcpStreamableHttpTransport* >( m_transport.GetPointerAlways() );
    WEB::CIMcpHttpAuthenticatorPtr authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
    WEB::CMcpStaticBearerAuthenticator* bearer = static_cast< WEB::CMcpStaticBearerAuthenticator* >( authenticator.GetPointerAlways() );
    bearer->SetToken( TestToken );
    bearer->SetTokenLabel( "test" );
    http->SetAuthenticator( authenticator );
    m_server->AddTransport( m_transport );
    if ( !m_server->Start() || !http->IsActive() )
        return false;
    m_running = true;
    return Activate( GUCEF_NULL, 1, 1 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestMcpServer::GetUrl( void ) const
{
    const WEB::CMcpStreamableHttpTransport* http = static_cast< const WEB::CMcpStreamableHttpTransport* >( m_transport.GetPointerAlways() );
    return "http://127.0.0.1:" + CORE::UInt16ToString( http->GetBoundPort() ) + "/mcp";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestMcpServer::WriteTokenFile( const char* token ) const
{
    const CORE::CString content( GUCEF_NULL != token ? token : TestToken );
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, GUCEF_NULL != token ? "gucefAGENTIC_TestApp_other.token" : "gucefAGENTIC_TestApp.token" );
    CORE::WriteStringAsTextFile( path, content );
    CORE::SetOwnerOnlyAccess( path );
    return path;
}

/*-------------------------------------------------------------------------*/

COM::CMcpClientPtr
CTestMcpServer::CreateClient( const char* token ) const
{
    COM::CMcpClientSettings settings;
    settings.url = GetUrl();
    settings.tokenFile = WriteTokenFile( token );
    settings.requestTimeoutMs = 10000;
    COM::CMcpClientPtr client = COM::CMcpClient::Create();
    client->SetSettings( settings );
    return client;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMcpServer::GetStatusCalls( void ) const
{
    return GUCEF_NULL != m_status ? m_status->calls : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestMcpServer::GetStartCalls( void ) const
{
    return GUCEF_NULL != m_start ? m_start->calls : 0;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CTestMcpServer::AsLockable( void ) const
{
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CTestMcpServer::OnThreadStart( void* taskdata )
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestMcpServer::OnThreadCycle( void* taskdata )
{
    m_pulseGenerator->ForceDirectPulse();
    MT::PrecisionDelay( 1 );
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTICTEST */

/*-------------------------------------------------------------------------*/
