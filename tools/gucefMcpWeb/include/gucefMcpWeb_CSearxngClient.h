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

#ifndef GUCEF_MCPWEB_CSEARXNGCLIENT_H
#define GUCEF_MCPWEB_CSEARXNGCLIENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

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

struct SSearchHit
{
    GUCEF::CORE::CString title;
    GUCEF::CORE::CString url;
    GUCEF::CORE::CString snippet;
    GUCEF::CORE::CString published;     /**< empty: unknown */
};

/*-------------------------------------------------------------------------*/

struct SSearchResults
{
    GUCEF::CORE::CString::StringVector answers;     /**< what the service answers directly */
    std::vector< SSearchHit > hits;
    GUCEF::CORE::CString::StringVector unavailable; /**< search engines that did not answer */
};

/*-------------------------------------------------------------------------*/

/**
 *  Searches through a SearXNG service (https://docs.searxng.org) with the JSON format switched on. Its address is
 *  configuration, not something a caller chooses, so it can be one of the own network.
 *
 *  Thread safe once configured.
 */
class CSearxngClient
{
    public:

    /**
     *  @param baseUrl      "http://127.0.0.1:8080"
     *  @param safeSearch   0 off, 1 moderate, 2 strict
     */
    CSearxngClient( const GUCEF::CORE::CString& baseUrl, GUCEF::UInt32 safeSearch = 1, GUCEF::UInt32 timeoutInMs = 20000 );

    /**
     *  @param language     "en", "nl-NL"; empty: the service decides
     *  @param maxHits      how many results are kept
     */
    bool Search( const GUCEF::CORE::CString& query                     ,
                 const GUCEF::CORE::CString& language                  ,
                 GUCEF::UInt32 maxHits                                 ,
                 const GUCEF::WEB::CIHttpClientCancelQuery* cancel     ,
                 SSearchResults& results                               ,
                 GUCEF::CORE::CString& error                           ) const;

    private:

    GUCEF::CORE::CString m_baseUrl;
    GUCEF::UInt32 m_safeSearch;
    GUCEF::UInt32 m_timeoutInMs;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPWEB_CSEARXNGCLIENT_H ? */
