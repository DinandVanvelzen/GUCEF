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

#include <string>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CURLENCODER_H
#include "gucefCORE_CUrlEncoder.h"
#define GUCEF_CORE_CURLENCODER_H
#endif /* GUCEF_CORE_CURLENCODER_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#include "gucefMcpWeb_CSearxngClient.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

using namespace GUCEF;

static const UInt32 MaxReplyBytes = 4 * 1024 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    if ( !value.IsInitialized() )
        return CORE::CString::Empty;
    const CORE::CString text = value.AsString();
    return "null" == text ? CORE::CString::Empty : text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSearxngClient::CSearxngClient( const CORE::CString& baseUrl, UInt32 safeSearch, UInt32 timeoutInMs )
    : m_baseUrl( baseUrl )
    , m_safeSearch( safeSearch > 2 ? 2 : safeSearch )
    , m_timeoutInMs( timeoutInMs )
{
    const std::string& url = baseUrl.STL_String();
    if ( !url.empty() && '/' == url[ url.size()-1 ] )
        m_baseUrl = CORE::CString( url.substr( 0, url.size()-1 ) );
}

/*-------------------------------------------------------------------------*/

bool
CSearxngClient::Search( const CORE::CString& query                     ,
                        const CORE::CString& language                  ,
                        UInt32 maxHits                                 ,
                        const WEB::CIHttpClientCancelQuery* cancel     ,
                        SSearchResults& results                        ,
                        CORE::CString& error                           ) const
{GUCEF_TRACE;

    results = SSearchResults();
    CORE::CString encodedQuery;
    CORE::CUrlEncoder::Encode( query, encodedQuery );
    CORE::CString url = m_baseUrl + "/search?format=json&safesearch=" + CORE::UInt32ToString( m_safeSearch ) + "&q=" + encodedQuery;
    if ( !language.IsNULLOrEmpty() )
    {
        CORE::CString encodedLanguage;
        CORE::CUrlEncoder::Encode( language, encodedLanguage );
        url += "&language=" + encodedLanguage;
    }

    WEB::CHttpRequestData request;
    request.requestType = "GET";
    if ( !request.SetUrl( url ) )
    {
        error = "The address of the search service is not valid";
        return false;
    }
    request.otherHeaders[ "Accept" ] = "application/json";
    request.otherHeaders[ "Accept-Encoding" ] = "identity";

    WEB::CHttpClientRequestOptions options;
    options.connectTimeoutInMs = 5000;
    options.totalTimeoutInMs = m_timeoutInMs;
    options.maxResponseBodySize = MaxReplyBytes;
    options.useEnvironmentProxy = false;
    options.followRedirects = false;
    options.cancelQuery = cancel;

    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( request, options, response, &transferInfo ) )
    {
        error = "The search service cannot be reached: " + transferInfo.errorDescription;
        return false;
    }
    if ( 200 != response.statusCode )
    {
        error = "The search service answered with status " + CORE::Int32ToString( response.statusCode ) +
                ( 403 == response.statusCode ? CORE::CString( " (is the json format switched on in its settings?)" ) : CORE::CString::Empty );
        return false;
    }

    CORE::CDataNode root( GUCEF_DATATYPE_OBJECT );
    const std::string body( response.content.GetDataSize() > 0 ? (const char*) response.content.GetConstBufferPtr() : "", response.content.GetDataSize() );
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( CORE::CString( body ), root ) || GUCEF_NULL == root.FindChild( "results" ) )
    {
        error = "The search service did not answer with search results";
        return false;
    }

    // an answer is a string, or an object with an "answer"
    const CORE::CDataNode* list = root.FindChild( "answers" );
    const CORE::CDataNode* entry = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != entry && results.answers.size() < 3 )
    {
        CORE::CString answer = Text( *entry, "answer" );
        if ( answer.IsNULLOrEmpty() && GUCEF_DATATYPE_STRING == entry->GetValue().GetTypeId() )
            answer = entry->GetValue().AsString();
        if ( !answer.IsNULLOrEmpty() )
            results.answers.push_back( answer );
        entry = entry->GetNext();
    }
    list = root.FindChild( "infoboxes" );
    entry = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    if ( GUCEF_NULL != entry && !Text( *entry, "content" ).IsNULLOrEmpty() )
        results.answers.push_back( Text( *entry, "infobox" ) + ": " + Text( *entry, "content" ) );

    list = root.FindChild( "results" );
    entry = list->GetFirstChild();
    while ( GUCEF_NULL != entry && results.hits.size() < maxHits )
    {
        SSearchHit hit;
        hit.title = Text( *entry, "title" );
        hit.url = Text( *entry, "url" );
        hit.snippet = Text( *entry, "content" );
        hit.published = Text( *entry, "publishedDate" );
        entry = entry->GetNext();
        if ( !hit.url.IsNULLOrEmpty() )
            results.hits.push_back( hit );
    }

    // [ [ "engine", "why" ], ... ]
    list = root.FindChild( "unresponsive_engines" );
    entry = GUCEF_NULL != list ? list->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != entry )
    {
        const CORE::CDataNode* name = entry->GetFirstChild();
        if ( GUCEF_NULL != name )
            results.unavailable.push_back( name->GetValue().AsString() );
        entry = entry->GetNext();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/
