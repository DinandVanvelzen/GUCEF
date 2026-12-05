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

#include <map>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefMcpWeb_CPageFetcher.h"
#include "TestAgenticSupport.h"
#include "TestMcpWeb.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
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

/** A resolver that knows the names it is told, each with one or two addresses */
class CFakeResolver : public IHostResolver
{
    public:

    CFakeResolver( void ) : lookups( 0 ), m_names() {}

    void Add( const char* name, const char* address, const char* secondAddress = GUCEF_NULL )
    {
        CORE::CString::StringVector& addresses = m_names[ name ];
        addresses.clear();
        addresses.push_back( address );
        if ( GUCEF_NULL != secondAddress )
            addresses.push_back( secondAddress );
    }

    virtual bool Resolve( const CORE::CString& host, CORE::CString::StringVector& addresses ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++lookups;
        std::map< CORE::CString, CORE::CString::StringVector >::iterator i = m_names.find( host );
        if ( i == m_names.end() )
            return false;
        addresses = (*i).second;
        return true;
    }

    UInt32 lookups;

    private:

    std::map< CORE::CString, CORE::CString::StringVector > m_names;
};

/*-------------------------------------------------------------------------*/

/** A web site with a few pages. Counts what it is asked */
class CFakeSite : public AGENTICTEST::IFakeHttpHandler
{
    public:

    CFakeSite( void ) : requests( 0 ), redirectTo(), lastHost(), lastPath() {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++requests;
        lastHost = request.requestHost;
        lastPath = request.requestUri;
        const std::string& path = request.requestUri.STL_String();
        response.statusCode = 200;
        response.contentType = "text/html; charset=utf-8";
        CORE::CString body;
        if ( "/page" == path )
        {
            body = "<html><head><title>A  page &amp; more</title><script>var hidden=1;</script></head>"
                   "<body><h1>Weather</h1><p>Sunny in Utrecht, 21 degrees. Caf\xc3\xa9.</p><style>p{}</style></body></html>";
        }
        else
        if ( "/article" == path )
        {
            body = "<html><head><title>News</title></head><body><nav><a href=\"/\">Menu entry</a></nav><MAIN class=\"x\"><p>" +
                   CORE::CString( std::string( 300, 'n' ) ) + "</p></MAIN><footer>Footer text</footer></body></html>";
        }
        else
        if ( "/latin1" == path )
        {
            response.contentType = "text/plain";
            body = "Caf\xe9";
        }
        else
        if ( "/redirect" == path )
        {
            response.statusCode = 302;
            response.otherHeaders[ "Location" ] = redirectTo;
        }
        else
        if ( "/loop" == path )
        {
            response.statusCode = 301;
            response.otherHeaders[ "Location" ] = "/loop";
        }
        else
        if ( "/binary" == path )
        {
            response.contentType = "application/octet-stream";
            body = "MZ";
        }
        else
        if ( "/large" == path )
        {
            response.contentType = "text/plain";
            std::string large( 50000, 'x' );
            body = CORE::CString( large );
        }
        else
        if ( "/slow" == path )
        {
            MT::PrecisionDelay( 1500 );
            response.contentType = "text/plain";
            body = "late";
        }
        else
        {
            response.statusCode = 404;
        }
        response.content.Clear( true );
        if ( !body.IsNULLOrEmpty() )
            response.content.CopyFrom( (UInt32) body.STL_String().size(), body.STL_String().data() );
    }

    volatile UInt32 requests;
    CORE::CString redirectTo;
    CORE::CString lastHost;
    CORE::CString lastPath;
};

/*-------------------------------------------------------------------------*/

CORE::CString
PortOf( const AGENTICTEST::CFakeHttpServer& server )
{
    const std::string url = server.GetUrl().STL_String();
    return CORE::CString( url.substr( url.rfind( ':' ) + 1 ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMcpWebFetchTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpWebFetch" );

    GUCEF_TESTFW_TESTCASE( "Test: only addresses of the public internet are allowed" )
        try
        {
            CAddressPolicy policy;
            CORE::CString reason;
            const char* refused[] = { "127.0.0.1", "127.255.255.254", "0.0.0.0", "0.1.2.3", "10.0.0.1", "10.42.0.17", "10.43.0.1",
                                      "10.255.255.255", "172.16.0.1", "172.31.255.255", "192.168.0.1", "192.168.255.255",
                                      "169.254.169.254", "169.254.0.1", "100.64.0.1", "100.127.255.255", "192.0.0.1",
                                      "192.0.2.5", "198.18.0.1", "198.19.255.255", "198.51.100.7", "203.0.113.9", "224.0.0.1",
                                      "239.255.255.250", "240.0.0.1", "255.255.255.255" };
            for ( size_t i=0; i<sizeof(refused)/sizeof(refused[0]); ++i )
                ASSERT_FALSE( policy.IsAllowed( refused[ i ], reason ) );
            const char* allowed[] = { "8.8.8.8", "1.1.1.1", "93.184.216.34", "9.255.255.255", "11.0.0.1", "100.63.255.255",
                                      "100.128.0.1", "172.15.255.255", "172.32.0.1", "192.167.255.255", "192.169.0.1",
                                      "169.253.0.1", "126.255.255.255", "128.0.0.1", "223.255.255.255" };
            for ( size_t i=0; i<sizeof(allowed)/sizeof(allowed[0]); ++i )
                ASSERT_TRUE( policy.IsAllowed( allowed[ i ], reason ) );

            // what is not a plain dotted address is refused rather than guessed at
            const char* notAddresses[] = { "", "1.2.3", "1.2.3.4.5", "256.1.1.1", "010.0.0.1", "0x7f.0.0.1", "2130706433", "::1", "1.2.3.4 " };
            for ( size_t i=0; i<sizeof(notAddresses)/sizeof(notAddresses[0]); ++i )
                ASSERT_FALSE( policy.IsAllowed( notAddresses[ i ], reason ) );

            ASSERT_TRUE( policy.Deny( "93.184.216.0/24" ) );
            ASSERT_FALSE( policy.IsAllowed( "93.184.216.34", reason ) );
            ASSERT_FALSE( policy.Deny( "93.184.216.0/33" ) );
            ASSERT_FALSE( policy.Deny( "example.org" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: addresses that are not plain web addresses are refused" )
        try
        {
            SWebAddress address;
            CORE::CString error;
            const char* refused[] = { "", "example.org", "file:///etc/passwd", "ftp://example.org/", "gopher://example.org/",
                                      "http://", "http:///path", "http://user@example.org/", "http://example.org@127.0.0.1/",
                                      "http://[::1]/", "http://[::ffff:127.0.0.1]/", "http://exa mple.org/", "http://example.org/a b",
                                      "http://example.org\\@127.0.0.1/", "http://127.0.0.1%2f@example.org/", "http://%31%32%37.0.0.1/",
                                      "http://$ENVVAR:HOME$.example.org/", "http://example.org:0/", "http://example.org:99999/",
                                      "http://example.org:8o/", "http://example.org/\r\nHost: evil" };
            for ( size_t i=0; i<sizeof(refused)/sizeof(refused[0]); ++i )
                ASSERT_FALSE( CPageFetcher::ParseAddress( refused[ i ], address, error ) );

            ASSERT_TRUE( CPageFetcher::ParseAddress( "HTTPS://Example.ORG:443/Path?q=1&r=caf\xc3\xa9#part", address, error ) );
            ASSERT_TRUE( address.scheme == "https" && address.host == "example.org" && 443 == address.port );
            ASSERT_TRUE( address.url == "https://example.org/Path?q=1&r=caf%C3%A9" );
            ASSERT_TRUE( CPageFetcher::ParseAddress( "http://example.org?x=@y", address, error ) );
            ASSERT_TRUE( address.url == "http://example.org/?x=@y" && 80 == address.port );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: nothing of this host or the private network is fetched, however it is written or resolved" )
        try
        {
            CFakeSite site;
            AGENTICTEST::CFakeHttpServer server( &site );
            ASSERT_TRUE( server.Start() );
            const CORE::CString port = PortOf( server );
            SPageFetchSettings settings;
            settings.ports.clear();             // the fake site is not on port 80
            settings.totalTimeoutInMs = 5000;
            const CAddressPolicy policy;
            SPage page;
            CORE::CString error;

            // the system resolver, which also reads the other ways of writing an address
            CDnsHostResolver dns;
            CPageFetcher fetcher( policy, dns, settings );
            ASSERT_FALSE( fetcher.Fetch( "http://127.0.0.1:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "not on the public internet" ) );
            ASSERT_FALSE( fetcher.Fetch( "http://localhost:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "http://127.1:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "http://2130706433:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "http://0x7f000001:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "http://0.0.0.0:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "http://169.254.169.254/latest/meta-data/", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( fetcher.Fetch( "https://10.43.0.1/api/v1/secrets", GUCEF_NULL, page, error ) );

            // names that resolve to the inside, also next to an address of the outside
            CFakeResolver resolver;
            resolver.Add( "inside.example", "127.0.0.1" );
            resolver.Add( "kubernetes.default.svc.cluster.local", "10.43.0.1" );
            resolver.Add( "both.example", "93.184.216.34", "192.168.1.1" );
            CPageFetcher named( policy, resolver, settings );
            ASSERT_FALSE( named.Fetch( "http://inside.example:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( named.Fetch( "https://kubernetes.default.svc.cluster.local/", GUCEF_NULL, page, error ) );
            ASSERT_FALSE( named.Fetch( "http://both.example/", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "not on the public internet" ) );
            ASSERT_FALSE( named.Fetch( "http://unknown.example/", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( 0 == site.requests );

            // ports of other services are left alone by default
            CPageFetcher usual( policy, resolver );
            ASSERT_FALSE( usual.Fetch( "http://both.example:22/", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "Port 22" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a page is fetched from the address that was checked, as text" )
        try
        {
            CFakeSite site;
            AGENTICTEST::CFakeHttpServer server( &site );
            ASSERT_TRUE( server.Start() );
            const CORE::CString port = PortOf( server );
            SPageFetchSettings settings;
            settings.ports.clear();
            settings.totalTimeoutInMs = 10000;
            // the fake site stands for a public one
            CAddressPolicy policy;
            ASSERT_TRUE( policy.AllowForTesting( "127.0.0.1/32" ) );
            CFakeResolver resolver;
            resolver.Add( "site.invalid", "127.0.0.1" );
            CPageFetcher fetcher( policy, resolver, settings );

            // the name exists only in the resolver of the test: the connection is made to the address it gave, with one
            // look up, so the name cannot lead elsewhere after the check
            SPage page;
            CORE::CString error;
            ASSERT_TRUE( fetcher.Fetch( "http://site.invalid:" + port + "/page", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( 1 == resolver.lookups && 1 == site.requests );
            ASSERT_TRUE( site.lastHost == "site.invalid:" + port );
            ASSERT_TRUE( page.title == "A page & more" );
            ASSERT_TRUE( Contains( page.text, "Sunny in Utrecht, 21 degrees. Caf\xc3\xa9." ) );
            ASSERT_FALSE( Contains( page.text, "hidden" ) );
            ASSERT_FALSE( Contains( page.text, "<p>" ) );
            ASSERT_FALSE( page.truncated );

            ASSERT_TRUE( fetcher.Fetch( "http://site.invalid:" + port + "/article", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( page.title == "News" );
            ASSERT_TRUE( Contains( page.text, "nnnnnnnn" ) );
            ASSERT_FALSE( Contains( page.text, "Menu entry" ) );
            ASSERT_FALSE( Contains( page.text, "Footer text" ) );

            ASSERT_TRUE( fetcher.Fetch( "http://site.invalid:" + port + "/latin1", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( page.text == "Caf\xc3\xa9" );

            ASSERT_FALSE( fetcher.Fetch( "http://site.invalid:" + port + "/binary", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "not a text page" ) );
            ASSERT_FALSE( fetcher.Fetch( "http://site.invalid:" + port + "/missing", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "404" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: every redirect is checked like the address asked for" )
        try
        {
            CFakeSite site;
            AGENTICTEST::CFakeHttpServer server( &site );
            ASSERT_TRUE( server.Start() );
            const CORE::CString port = PortOf( server );
            SPageFetchSettings settings;
            settings.ports.clear();
            settings.totalTimeoutInMs = 10000;
            CAddressPolicy policy;
            ASSERT_TRUE( policy.AllowForTesting( "127.0.0.1/32" ) );
            CFakeResolver resolver;
            resolver.Add( "site.invalid", "127.0.0.1" );
            resolver.Add( "other.invalid", "127.0.0.1" );
            resolver.Add( "inside.invalid", "10.0.0.7" );
            CPageFetcher fetcher( policy, resolver, settings );
            const CORE::CString redirect = "http://site.invalid:" + port + "/redirect";
            SPage page;
            CORE::CString error;

            site.redirectTo = "http://other.invalid:" + port + "/page";
            ASSERT_TRUE( fetcher.Fetch( redirect, GUCEF_NULL, page, error ) );
            ASSERT_TRUE( page.url == site.redirectTo );
            ASSERT_TRUE( Contains( page.text, "Sunny" ) );
            site.redirectTo = "/page";
            ASSERT_TRUE( fetcher.Fetch( redirect, GUCEF_NULL, page, error ) );
            ASSERT_TRUE( page.url == "http://site.invalid:" + port + "/page" );

            const CORE::CString forbidden[] = { "http://127.0.0.2:" + port + "/page", "http://169.254.169.254/latest/", "https://192.168.1.1/",
                                                "http://inside.invalid/", "//10.43.0.1/", "file:///etc/passwd", "http://[::1]/" };
            for ( size_t i=0; i<sizeof(forbidden)/sizeof(forbidden[0]); ++i )
            {
                const UInt32 before = site.requests;
                site.redirectTo = forbidden[ i ];
                ASSERT_FALSE( fetcher.Fetch( redirect, GUCEF_NULL, page, error ) );
                ASSERT_TRUE( before + 1 == site.requests );
                ASSERT_TRUE( page.text.IsNULLOrEmpty() );
            }

            const UInt32 before = site.requests;
            ASSERT_FALSE( fetcher.Fetch( "http://site.invalid:" + port + "/loop", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( Contains( error, "redirects too often" ) );
            ASSERT_TRUE( before + 1 + settings.maxRedirects == site.requests );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: size and time of a page are bounded" )
        try
        {
            CFakeSite site;
            AGENTICTEST::CFakeHttpServer server( &site );
            ASSERT_TRUE( server.Start() );
            const CORE::CString port = PortOf( server );
            SPageFetchSettings settings;
            settings.ports.clear();
            settings.maxBytes = 1000;
            settings.totalTimeoutInMs = 500;
            CAddressPolicy policy;
            ASSERT_TRUE( policy.AllowForTesting( "127.0.0.1/32" ) );
            CFakeResolver resolver;
            resolver.Add( "site.invalid", "127.0.0.1" );
            CPageFetcher fetcher( policy, resolver, settings );
            SPage page;
            CORE::CString error;

            // the server announces the size, so the page is refused or cut off: never more than the bound
            const bool read = fetcher.Fetch( "http://site.invalid:" + port + "/large", GUCEF_NULL, page, error );
            ASSERT_TRUE( page.text.STL_String().size() <= settings.maxBytes );
            ASSERT_TRUE( read ? page.truncated : Contains( error, "too large" ) );

            const UInt64 startedAt = MT::PrecisionTickCount();
            ASSERT_FALSE( fetcher.Fetch( "http://site.invalid:" + port + "/slow", GUCEF_NULL, page, error ) );
            ASSERT_TRUE( ( MT::PrecisionTickCount() - startedAt ) / ( MT::PrecisionTimerResolution() / 1000.0 ) < 1400 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
