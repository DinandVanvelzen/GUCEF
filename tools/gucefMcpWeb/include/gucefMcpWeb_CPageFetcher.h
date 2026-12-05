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

#ifndef GUCEF_MCPWEB_CPAGEFETCHER_H
#define GUCEF_MCPWEB_CPAGEFETCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <set>

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

#include "gucefMcpWeb_CAddressPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The bounds of fetching one page */
struct SPageFetchSettings
{
    GUCEF::UInt32 maxBytes;                 /**< default 4000000: of a longer page only the start is read, one that says it is longer is refused */
    GUCEF::UInt32 totalTimeoutInMs;         /**< default 20000: for the whole page, redirects included */
    GUCEF::UInt32 connectTimeoutInMs;       /**< default 8000 */
    GUCEF::UInt32 maxRedirects;             /**< default 5 */
    std::set< GUCEF::UInt16 > ports;        /**< default 80 and 443; empty: any */

    SPageFetchSettings( void ) : maxBytes( 4000000 ), totalTimeoutInMs( 20000 ), connectTimeoutInMs( 8000 ), maxRedirects( 5 ), ports()
    {
        ports.insert( 80 );
        ports.insert( 443 );
    }
};

/*-------------------------------------------------------------------------*/

/** A page as text */
struct SPage
{
    GUCEF::CORE::CString url;               /**< after redirects */
    GUCEF::CORE::CString title;             /**< empty: it has none */
    GUCEF::CORE::CString text;              /**< valid UTF-8 */
    bool truncated;                         /**< the page is longer than was read */

    SPage( void ) : url(), title(), text(), truncated( false ) {}
};

/*-------------------------------------------------------------------------*/

/** The parts of a web address that is safe to ask for */
struct SWebAddress
{
    GUCEF::CORE::CString url;               /**< cleaned: lower case scheme and host, no fragment, non ASCII percent encoded */
    GUCEF::CORE::CString scheme;            /**< "http" or "https" */
    GUCEF::CORE::CString host;
    GUCEF::UInt16 port;

    SWebAddress( void ) : url(), scheme(), host(), port( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  Fetches pages from the public internet, for addresses that cannot be trusted.
 *
 *  For the address asked for and for every redirect: only http and https, no user name in the address, only the allowed
 *  ports; the host is resolved, every address it has must pass the address policy, and the connection is made to one of
 *  the addresses that were checked, so a name cannot resolve to something else in between. No proxy, no cookies, no
 *  credentials. Size and time are bounded. Only text is read.
 *
 *  Thread safe.
 */
class CPageFetcher
{
    public:

    /** The policy and the resolver have to outlive the fetcher */
    CPageFetcher( const CAddressPolicy& policy, IHostResolver& resolver, const SPageFetchSettings& settings = SPageFetchSettings() );

    /** False with the reason, which is meant for whoever asked */
    bool Fetch( const GUCEF::CORE::CString& url                          ,
                const GUCEF::WEB::CIHttpClientCancelQuery* cancel        ,
                SPage& page                                              ,
                GUCEF::CORE::CString& error                              ) const;

    /** Takes an address apart. False with the reason when it is not one that may be asked for, whatever it resolves to */
    static bool ParseAddress( const GUCEF::CORE::CString& url, SWebAddress& address, GUCEF::CORE::CString& error );

    private:

    const CAddressPolicy& m_policy;
    IHostResolver& m_resolver;
    SPageFetchSettings m_settings;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPWEB_CPAGEFETCHER_H ? */
