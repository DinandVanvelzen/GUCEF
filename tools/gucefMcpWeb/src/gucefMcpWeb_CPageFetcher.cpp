/*
 *  gucefMcpWeb: MCP server with tools that search the web and read pages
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

#include <ctype.h>
#include <string>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#include "gucefWEB_CHtmlTextExtractor.h"
#define GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#endif /* GUCEF_WEB_CHTMLTEXTEXTRACTOR_H ? */

#include "gucefMcpWeb_CPageFetcher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const size_t MaxUrlLength = 2000;
const size_t MinMainTextLength = 200;

std::string
ToLower( const std::string& text )
{
    std::string lower( text );
    for ( size_t i=0; i<lower.size(); ++i )
    {
        if ( lower[ i ] >= 'A' && lower[ i ] <= 'Z' )
            lower[ i ] = (char) ( lower[ i ] - 'A' + 'a' );
    }
    return lower;
}

/*-------------------------------------------------------------------------*/

/** The length of the UTF-8 character at 'i'; 0 when it is not one; -1 when the text ends inside it */
int
Utf8Length( const std::string& s, size_t i )
{
    const unsigned char lead = (unsigned char) s[ i ];
    if ( lead < 0x80 )
        return 1;
    int length = 0;
    unsigned char low = 0x80;
    unsigned char high = 0xBF;
    if ( lead >= 0xC2 && lead <= 0xDF )
        length = 2;
    else
    if ( lead >= 0xE0 && lead <= 0xEF )
    {
        length = 3;
        if ( 0xE0 == lead )
            low = 0xA0;
        if ( 0xED == lead )
            high = 0x9F;
    }
    else
    if ( lead >= 0xF0 && lead <= 0xF4 )
    {
        length = 4;
        if ( 0xF0 == lead )
            low = 0x90;
        if ( 0xF4 == lead )
            high = 0x8F;
    }
    else
        return 0;
    for ( int n=1; n<length; ++n )
    {
        if ( i + n >= s.size() )
            return -1;
        const unsigned char c = (unsigned char) s[ i + n ];
        if ( c < ( 1 == n ? low : 0x80 ) || c > ( 1 == n ? high : 0xBF ) )
            return 0;
    }
    return length;
}

/*-------------------------------------------------------------------------*/

/** The bytes of a page as valid UTF-8 without control characters; a page that is not UTF-8 is read as Latin-1 */
std::string
ToCleanUtf8( const std::string& bytes, bool truncated )
{
    std::string text( bytes );
    bool utf8 = true;
    for ( size_t i=0; i<text.size() && utf8; )
    {
        const int length = Utf8Length( text, i );
        if ( length < 0 && truncated )
        {
            text.erase( i );
            break;
        }
        utf8 = length > 0;
        i += utf8 ? length : 1;
    }

    std::string clean;
    clean.reserve( text.size() );
    for ( size_t i=0; i<text.size(); ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( c < 0x20 && '\n' != c && '\t' != c )
            clean += ' ';
        else
        if ( c >= 0x80 && !utf8 )
        {
            clean += (char) ( 0xC0 | ( c >> 6 ) );
            clean += (char) ( 0x80 | ( c & 0x3F ) );
        }
        else
        if ( 0x7F != c )
            clean += (char) c;
    }
    return clean;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindTitle( const std::string& html )
{
    const std::string lower = ToLower( html );
    const size_t tag = lower.find( "<title" );
    if ( std::string::npos == tag )
        return CORE::CString::Empty;
    const size_t start = lower.find( '>', tag );
    if ( std::string::npos == start )
        return CORE::CString::Empty;
    const size_t end = lower.find( "</title", start );
    if ( std::string::npos == end )
        return CORE::CString::Empty;
    std::string title;
    for ( size_t i=start+1; i<end && title.size()<300; ++i )
    {
        const char c = html[ i ];
        if ( ' ' == c || '\n' == c || '\t' == c )
        {
            if ( !title.empty() && ' ' != title[ title.size()-1 ] )
                title += ' ';
        }
        else
            title += c;
    }
    return WEB::CHtmlTextExtractor::DecodeCharacterReferences( CORE::CString( ToCleanUtf8( title, true ) ) );
}

/*-------------------------------------------------------------------------*/

/** What is in the main element of a page, without the menus around it; empty when the page has none */
std::string
FindMainContent( const std::string& html )
{
    std::string lower( html );
    for ( size_t i=0; i<lower.size(); ++i )
    {
        if ( lower[ i ] >= 'A' && lower[ i ] <= 'Z' )
            lower[ i ] = (char) ( lower[ i ] - 'A' + 'a' );
    }
    size_t start = lower.find( "<main" );
    while ( std::string::npos != start && start + 5 < lower.size() && '>' != lower[ start+5 ] && !isspace( (unsigned char) lower[ start+5 ] ) )
        start = lower.find( "<main", start + 5 );
    if ( std::string::npos == start )
        return std::string();
    const size_t end = lower.rfind( "</main>" );
    if ( std::string::npos == end || end <= start )
        return std::string();
    return html.substr( start, end + 7 - start );
}

/*-------------------------------------------------------------------------*/

bool
IsReadableType( const std::string& type )
{
    return type.empty() ||
           0 == type.compare( 0, 5, "text/" ) ||
           std::string::npos != type.find( "json" ) ||
           std::string::npos != type.find( "xml" );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPageFetcher::CPageFetcher( const CAddressPolicy& policy, IHostResolver& resolver, const SPageFetchSettings& settings )
    : m_policy( policy )
    , m_resolver( resolver )
    , m_settings( settings )
{
}

/*-------------------------------------------------------------------------*/

bool
CPageFetcher::ParseAddress( const CORE::CString& url, SWebAddress& address, CORE::CString& error )
{GUCEF_TRACE;

    const std::string& all = url.STL_String();
    if ( all.empty() || all.size() > MaxUrlLength )
    {
        error = "The address is empty or too long";
        return false;
    }
    for ( size_t i=0; i<all.size(); ++i )
    {
        const unsigned char c = (unsigned char) all[ i ];
        if ( c <= 0x20 || 0x7F == c || '\\' == c )
        {
            error = "The address holds a space, a backslash or a control character";
            return false;
        }
    }
    const size_t schemeEnd = all.find( "://" );
    const std::string scheme = std::string::npos == schemeEnd ? std::string() : ToLower( all.substr( 0, schemeEnd ) );
    if ( "http" != scheme && "https" != scheme )
    {
        error = "Only http:// and https:// addresses can be read";
        return false;
    }
    const size_t authorityStart = schemeEnd + 3;
    size_t authorityEnd = all.find_first_of( "/?#", authorityStart );
    if ( std::string::npos == authorityEnd )
        authorityEnd = all.size();
    std::string host = all.substr( authorityStart, authorityEnd - authorityStart );
    if ( std::string::npos != host.find( '@' ) )
    {
        error = "An address with a user name is not read";
        return false;
    }

    UInt32 port = "https" == scheme ? 443 : 80;
    const size_t colon = host.find( ':' );
    if ( std::string::npos != colon )
    {
        const std::string digits = host.substr( colon + 1 );
        host.erase( colon );
        if ( digits.empty() || digits.size() > 5 || std::string::npos != digits.find_first_not_of( "0123456789" ) )
        {
            error = "The port of the address is not a number";
            return false;
        }
        port = 0;
        for ( size_t i=0; i<digits.size(); ++i )
            port = port * 10 + ( digits[ i ] - '0' );
        if ( 0 == port || port > 65535 )
        {
            error = "The port of the address is out of range";
            return false;
        }
    }
    host = ToLower( host );
    // nothing else than a host name or an IPv4 address: no IPv6, no encoded characters, nothing that could be expanded
    if ( host.empty() || host.size() > 253 || std::string::npos != host.find_first_not_of( "abcdefghijklmnopqrstuvwxyz0123456789.-_" ) )
    {
        error = "The address does not name a host that can be read (international names in their xn-- form, no IPv6)";
        return false;
    }

    std::string rest = all.substr( authorityEnd );
    const size_t fragment = rest.find( '#' );
    if ( std::string::npos != fragment )
        rest.erase( fragment );
    if ( rest.empty() || '/' != rest[ 0 ] )
        rest = "/" + rest;
    static const char Hex[] = "0123456789ABCDEF";
    std::string encoded;
    for ( size_t i=0; i<rest.size(); ++i )
    {
        const unsigned char c = (unsigned char) rest[ i ];
        if ( c >= 0x80 || '"' == c || '<' == c || '>' == c )
        {
            encoded += '%';
            encoded += Hex[ c >> 4 ];
            encoded += Hex[ c & 15 ];
        }
        else
            encoded += (char) c;
    }

    address.scheme = CORE::CString( scheme );
    address.host = CORE::CString( host );
    address.port = (UInt16) port;
    std::string authority = host;
    if ( port != ( "https" == scheme ? 443u : 80u ) )
        authority += ":" + CORE::UInt16ToString( (UInt16) port ).STL_String();
    address.url = CORE::CString( scheme + "://" + authority + encoded );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPageFetcher::Fetch( const CORE::CString& url                          ,
                     const WEB::CIHttpClientCancelQuery* cancel        ,
                     SPage& page                                       ,
                     CORE::CString& error                              ) const
{GUCEF_TRACE;

    page = SPage();
    const UInt64 startedAt = MT::PrecisionTickCount();
    const Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
    CORE::CString next = url;

    for ( UInt32 redirects=0; ; ++redirects )
    {
        SWebAddress address;
        if ( !ParseAddress( next, address, error ) )
            return false;
        if ( !m_settings.ports.empty() && m_settings.ports.end() == m_settings.ports.find( address.port ) )
        {
            error = "Port " + CORE::UInt16ToString( address.port ) + " is not one of a web server";
            return false;
        }

        // every address of the host has to be public, and the connection goes to one that was checked
        CORE::CString::StringVector addresses;
        UInt32 literal = 0;
        if ( CAddressPolicy::ParseIPv4( address.host, literal ) )
            addresses.push_back( address.host );
        else
        if ( !m_resolver.Resolve( address.host, addresses ) || addresses.empty() )
        {
            error = "The host " + address.host + " cannot be found";
            return false;
        }
        for ( size_t i=0; i<addresses.size(); ++i )
        {
            CORE::CString reason;
            if ( !m_policy.IsAllowed( addresses[ i ], reason ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpWeb: Refused to fetch from " + address.host + ": " + reason );
                error = "Refused: " + address.host + " is not on the public internet";
                return false;
            }
        }

        const UInt64 elapsed = (UInt64) ( ( MT::PrecisionTickCount() - startedAt ) / ticksPerMs );
        if ( elapsed >= m_settings.totalTimeoutInMs )
        {
            error = "Reading the page took too long";
            return false;
        }

        WEB::CHttpRequestData request;
        request.requestType = "GET";
        if ( !request.SetUrl( address.url ) )
        {
            error = "The address cannot be read";
            return false;
        }
        request.otherHeaders[ "Accept" ] = "text/html,application/xhtml+xml,text/plain;q=0.9,application/json;q=0.8,*/*;q=0.1";
        request.otherHeaders[ "Accept-Encoding" ] = "identity";

        WEB::CHttpClientRequestOptions options;
        options.connectAddress = addresses[ 0 ];
        options.followRedirects = false;
        options.useEnvironmentProxy = false;
        options.connectTimeoutInMs = m_settings.connectTimeoutInMs;
        options.totalTimeoutInMs = m_settings.totalTimeoutInMs - (UInt32) elapsed;
        options.maxResponseBodySize = m_settings.maxBytes;
        options.cancelQuery = cancel;
        options.userAgent = "gucefMcpWeb/1.0";

        WEB::CHTTPClient client;
        CORE::CString::StringVector backends;
        backends.push_back( "native" );
        client.SetPreferredBackends( backends );
        WEB::CHttpResponseData response;
        WEB::CHttpClientTransferInfo transferInfo;
        const bool executed = client.Execute( request, options, response, &transferInfo );
        if ( transferInfo.responseBodyTooLarge )
        {
            page.truncated = true;
            if ( 0 == response.content.GetDataSize() )
            {
                error = "The page is too large to read";
                return false;
            }
        }
        else
        if ( !executed )
        {
            error = "The page could not be read: " + ( transferInfo.errorDescription.IsNULLOrEmpty() ? CORE::CString( "no response" ) : transferInfo.errorDescription );
            return false;
        }

        const int status = response.statusCode;
        if ( ( 301 == status || 302 == status || 303 == status || 307 == status || 308 == status ) && !response.location.IsNULLOrEmpty() )
        {
            if ( redirects >= m_settings.maxRedirects )
            {
                error = "The page redirects too often";
                return false;
            }
            const std::string& location = response.location.STL_String();
            if ( std::string::npos != location.find( "://" ) && location.find( "://" ) < location.find_first_of( "/?#" ) )
                next = response.location;
            else
            if ( 0 == location.compare( 0, 2, "//" ) )
                next = address.scheme + ":" + response.location;
            else
            {
                CORE::CUri base( address.url );
                CORE::CUri resolved;
                if ( !base.ResolveReference( response.location, resolved ) )
                {
                    error = "The page redirects to an address that cannot be read";
                    return false;
                }
                next = resolved.ToUriInStringForm();
            }
            continue;
        }
        if ( status < 200 || status > 299 )
        {
            error = "The web server answered with status " + CORE::Int32ToString( status );
            return false;
        }

        const std::string encoding = ToLower( response.contentEncoding.STL_String() );
        if ( !encoding.empty() && "identity" != encoding )
        {
            error = "The page is compressed in a way that cannot be read";
            return false;
        }
        const std::string type = ToLower( response.contentType.STL_String() );
        const std::string mimeType = type.substr( 0, type.find_first_of( "; " ) );
        if ( !IsReadableType( mimeType ) )
        {
            error = "This is not a text page but " + CORE::CString( mimeType.substr( 0, 100 ) );
            return false;
        }

        std::string bytes;
        if ( response.content.GetDataSize() > 0 )
        {
            UInt32 size = response.content.GetDataSize();
            if ( size > m_settings.maxBytes )
                size = m_settings.maxBytes;
            bytes.assign( (const char*) response.content.GetConstBufferPtr(), size );
        }
        const std::string clean = ToCleanUtf8( bytes, page.truncated );
        const CORE::CString content( clean );
        page.url = address.url;
        if ( std::string::npos != mimeType.find( "html" ) || ( mimeType.empty() && WEB::CHtmlTextExtractor::LooksLikeHtml( content ) ) )
        {
            const CORE::CUri base( address.url );
            page.title = FindTitle( clean );
            const std::string main = FindMainContent( clean );
            if ( !main.empty() )
                page.text = WEB::CHtmlTextExtractor::ToPlainText( CORE::CString( main ), GUCEF_NULL, false, &base );
            // a main element with next to nothing in it is filled in by scripts, or is not where the page has its text
            if ( page.text.STL_String().size() < MinMainTextLength )
                page.text = WEB::CHtmlTextExtractor::ToPlainText( content, GUCEF_NULL, false, &base );
        }
        else
            page.text = content;
        return true;
    }
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/
