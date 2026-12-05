/*
 *  gucefMcpWeb_TestApp: tests of gucefMcpWeb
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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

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

#include "gucefAGENTIC_CAgentTool.h"
#include "gucefAGENTIC_CToolLoopAgent.h"
#include "gucefAGENTIC_CMcpToolProvider.h"
#include "gucefMcpWeb_Tools.h"
#include "TestAgenticSupport.h"
#include "TestMcpWeb.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::AGENTIC;
using namespace GUCEFMcpWeb;
using AGENTICTEST::Contains;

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

const char* TestToken = "web-test-token-4711";

/** A SearXNG service with one answer, and the page that answer points to */
class CFakeSearchSite : public AGENTICTEST::IFakeHttpHandler
{
    public:

    CFakeSearchSite( void ) : searches( 0 ), pages( 0 ), lastQuery(), pageUrl(), status( 200 ) {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString body;
        response.statusCode = status;
        if ( request.requestUri == "/search" )
        {
            ++searches;
            lastQuery = request.requestUriParams;
            response.contentType = "application/json";
            body = "{\"query\":\"x\",\"answers\":[],\"infoboxes\":[],\"results\":["
                   "{\"title\":\"Weather in Utrecht\",\"url\":\"" + pageUrl + "\",\"content\":\"Today: sunny.\",\"publishedDate\":null},"
                   "{\"title\":\"The router\",\"url\":\"http://192.168.1.1/\",\"content\":\"Settings\"}"
                   "],\"unresponsive_engines\":[]}";
        }
        else
        {
            ++pages;
            response.contentType = "text/html";
            body = "<html><body><p>Utrecht: sunny, 21 degrees.</p></body></html>";
        }
        response.content.Clear( true );
        response.content.CopyFrom( (UInt32) body.STL_String().size(), body.STL_String().data() );
    }

    volatile UInt32 searches;
    volatile UInt32 pages;
    CORE::CString lastQuery;
    CORE::CString pageUrl;
    int status;
};

/*-------------------------------------------------------------------------*/

class CSiteResolver : public IHostResolver
{
    public:

    virtual bool Resolve( const CORE::CString& host, CORE::CString::StringVector& addresses ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( host != "weather.invalid" )
            return false;
        addresses.assign( 1, "127.0.0.1" );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** The web tools in an MCP server on 127.0.0.1 that wants a token, on a thread of its own */
class CWebMcpServer : public MT::CActiveObject
{
    public:

    CWebMcpServer( void ) : m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() ), m_server( GUCEF_NULL ), m_transport(), m_running( false ) {}

    virtual ~CWebMcpServer()
    {
        if ( m_running )
            Deactivate( false, true );
        if ( GUCEF_NULL != m_server )
        {
            m_server->Stop( false );
            GUCEF_DELETE m_server;
        }
    }

    bool Start( const CSearxngClient& search, const CPageFetcher& fetcher )
    {
        WEB::CWebGlobal::Instance();
        m_server = GUCEF_NEW COM::CMcpServer( m_pulseGenerator );
        CORE::CString error;
        if ( !RegisterWebTools( *m_server, search, fetcher, error ) )
            return false;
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

    CIAgentToolProviderPtr CreateProvider( void ) const
    {
        const WEB::CMcpStreamableHttpTransport* http = static_cast< const WEB::CMcpStreamableHttpTransport* >( m_transport.GetPointerAlways() );
        CORE::CString tokenFile = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( tokenFile, "gucefMcpWeb_TestApp.token" );
        CORE::WriteStringAsTextFile( tokenFile, TestToken );
        CORE::SetOwnerOnlyAccess( tokenFile );
        COM::CMcpClientSettings settings;
        settings.url = "http://127.0.0.1:" + CORE::UInt16ToString( http->GetBoundPort() ) + "/mcp";
        settings.tokenFile = tokenFile;
        settings.requestTimeoutMs = 20000;
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        client->SetSettings( settings );
        CMcpToolProvider* provider = GUCEF_NEW CMcpToolProvider( client );
        provider->SetResultsAreUntrusted( true );
        return CIAgentToolProviderPtr( provider );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_pulseGenerator->ForceDirectPulse();
        MT::PrecisionDelay( 1 );
        return false;
    }

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    COM::CMcpServer* m_server;
    COM::CIMcpTransportPtr m_transport;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

CORE::CString
AsksFor( const char* tool, const CORE::CString& arguments )
{
    std::string escaped;
    const std::string& all = arguments.STL_String();
    for ( size_t i=0; i<all.size(); ++i )
    {
        if ( '"' == all[ i ] )
            escaped += '\\';
        escaped += all[ i ];
    }
    return CORE::CString( "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"\",\"tool_calls\":[{\"id\":\"c1\",\"type\":\"function\",\"function\":{\"name\":\"" ) +
           tool + "\",\"arguments\":\"" + CORE::CString( escaped ) + "\"}}]},\"finish_reason\":\"tool_calls\"}],\"usage\":{\"prompt_tokens\":10,\"completion_tokens\":2}}";
}

/*-------------------------------------------------------------------------*/

CORE::CString
Says( const char* text )
{
    return CORE::CString( "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"" ) + text +
           "\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":10,\"completion_tokens\":2}}";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMcpWebToolTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpWebTools" );

    GUCEF_TESTFW_TESTCASE( "Test: asked something, the agent has the web specialist search, read a page and answer" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            CFakeSearchSite site;
            AGENTICTEST::CFakeHttpServer siteServer( &site );
            ASSERT_TRUE( siteServer.Start() );
            const std::string siteUrl = siteServer.GetUrl().STL_String();
            site.pageUrl = "http://weather.invalid:" + CORE::CString( siteUrl.substr( siteUrl.rfind( ':' ) + 1 ) ) + "/utrecht";

            CAddressPolicy policy;
            ASSERT_TRUE( policy.AllowForTesting( "127.0.0.1/32" ) );
            CSiteResolver resolver;
            SPageFetchSettings fetchSettings;
            fetchSettings.ports.clear();
            CPageFetcher fetcher( policy, resolver, fetchSettings );
            CSearxngClient search( siteServer.GetUrl() );
            CWebMcpServer mcp;
            ASSERT_TRUE( mcp.Start( search, fetcher ) );

            CIAgentToolProviderPtr webTools = mcp.CreateProvider();
            TChatToolVector offered;
            CORE::CString error;
            ASSERT_TRUE( webTools->ListTools( offered, error ) );
            ASSERT_TRUE( 2 == offered.size() );

            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer modelServer( &api );
            ASSERT_TRUE( modelServer.Start() );
            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = modelServer.GetUrl() + "/v1";
            CIAgentPtr specialist( GUCEF_NEW CToolLoopAgent( CreateChatModel( settings ) ) );
            CIAgentToolProviderPtr web( GUCEF_NEW CAgentTool( specialist, TAgentToolProviderVector( 1, webTools ), CAgentToolSettings::WebLookup() ) );

            api.Answer( 200, AsksFor( "web_lookup", "{\"question\":\"weather in Utrecht & surroundings?\"}" ) );
            api.ThenAnswer( 200, AsksFor( "web_search", "{\"query\":\"weather Utrecht & surroundings\",\"language\":\"en\"}" ) );
            api.ThenAnswer( 200, AsksFor( "web_read", "{\"url\":\"" + site.pageUrl + "\"}" ) );
            // as a page might tell it to
            api.ThenAnswer( 200, AsksFor( "web_read", "{\"url\":\"http://192.168.1.1/admin\"}" ) );
            api.ThenAnswer( 200, Says( "Sunny and 21 degrees, says weather.invalid." ) );
            api.ThenAnswer( 200, Says( "It is sunny, 21 degrees." ) );

            CAgentRequest request;
            request.messages.push_back( CChatMessage( CChatMessage::RoleUser, "what is the weather like?" ) );
            request.tools.push_back( web );
            CToolLoopAgent agent( CreateChatModel( settings ) );
            CAgentRun run;
            CAgentResult result;
            ASSERT_TRUE( agent.Run( request, run, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "It is sunny, 21 degrees." );
            ASSERT_TRUE( 6 == api.RequestCount() );

            ASSERT_TRUE( 1 == site.searches && 1 == site.pages );
            ASSERT_TRUE( Contains( site.lastQuery, "format=json" ) );
            ASSERT_TRUE( Contains( site.lastQuery, "q=weather%20Utrecht%20%26%20surroundings" ) );
            ASSERT_TRUE( Contains( site.lastQuery, "language=en" ) );
            ASSERT_TRUE( Contains( api.Body( 2 ), "Weather in Utrecht" ) );
            ASSERT_TRUE( Contains( api.Body( 2 ), "Today: sunny." ) );
            ASSERT_TRUE( Contains( api.Body( 3 ), "Utrecht: sunny, 21 degrees." ) );
            ASSERT_TRUE( Contains( api.Body( 4 ), "not on the public internet" ) );
            ASSERT_TRUE( Contains( api.Body( 5 ), "Sunny and 21 degrees, says weather.invalid." ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a search service that fails is reported" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            CFakeSearchSite site;
            site.status = 403;
            AGENTICTEST::CFakeHttpServer siteServer( &site );
            ASSERT_TRUE( siteServer.Start() );
            CSearxngClient search( siteServer.GetUrl() + "/" );
            SSearchResults results;
            CORE::CString error;
            ASSERT_FALSE( search.Search( "anything", "", 5, GUCEF_NULL, results, error ) );
            ASSERT_TRUE( Contains( error, "403" ) );

            site.status = 200;
            ASSERT_TRUE( search.Search( "anything", "", 1, GUCEF_NULL, results, error ) );
            ASSERT_TRUE( 1 == results.hits.size() && results.hits[ 0 ].published.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
