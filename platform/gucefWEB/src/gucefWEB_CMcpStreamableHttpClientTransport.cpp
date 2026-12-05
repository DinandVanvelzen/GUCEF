/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPTCPTRANSPORT_H
#include "gucefCOM_CMcpTcpTransport.h"
#define GUCEF_COM_CMCPTCPTRANSPORT_H
#endif /* GUCEF_COM_CMCPTCPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CSSEEVENTREADER_H
#include "gucefWEB_CSseEventReader.h"
#define GUCEF_WEB_CSSEEVENTREADER_H
#endif /* GUCEF_WEB_CSSEEVENTREADER_H ? */

#include "gucefWEB_CMcpStreamableHttpClientTransport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Stops at the event that holds the JSON-RPC response with the id; notifications and other events are passed */
class CResponseEventFinder : public ISseEventHandler
{
    public:

    CResponseEventFinder( const CORE::CString& idText )
        : ISseEventHandler()
        , m_idText( idText )
        , found( false )
        , messageText()
    {}

    virtual bool OnSseEvent( const CORE::CString& eventName, const CORE::CString& data ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CDataNode message;
        if ( !COM::CJsonRpcEndpoint::ParseJsonText( data, message ) || GUCEF_DATATYPE_OBJECT != message.GetNodeType() )
            return true;
        if ( GUCEF_NULL != message.GetAttribute( "method" ) )
            return true;
        const CORE::CDataNode::TKeyValuePair* id = message.GetAttribute( "id" );
        if ( GUCEF_NULL == id || (*id).second.AsString() != m_idText )
            return true;
        found = true;
        messageText = data;
        return false;
    }

    private:

    CORE::CString m_idText;

    public:

    bool found;
    CORE::CString messageText;
};

/*-------------------------------------------------------------------------*/

bool
IsPlainHeaderText( const CORE::CString& value )
{GUCEF_TRACE;

    const char* text = value.C_String();
    const UInt32 size = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
    if ( 0 == size )
        return true;
    // white space at either end does not survive a header field
    if ( ' ' == text[ 0 ] || '\t' == text[ 0 ] || ' ' == text[ size-1 ] || '\t' == text[ size-1 ] )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( !( ( c >= 0x21 && c <= 0x7E ) || ' ' == c || '\t' == c ) )
            return false;
    }
    // a value that looks like the encoded form is sent encoded, so it is not decoded on arrival
    return !( value.StartsWith( "=?base64?" ) && value.EndsWith( "?=" ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpStreamableHttpClientTransport::CMcpStreamableHttpClientTransport( void )
    : COM::CIMcpClientTransport()
    , m_lock()
    , m_settings()
    , m_configured( false )
    , m_httpClient()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMcpStreamableHttpClientTransport::~CMcpStreamableHttpClientTransport()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpStreamableHttpClientTransport::GetTransportName( void ) const
{GUCEF_TRACE;

    return StreamableHttpTransportName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpStreamableHttpClientTransport::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::WEB::CMcpStreamableHttpClientTransport";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStreamableHttpClientTransport::IsLoopbackHost( const CORE::CString& hostName )
{GUCEF_TRACE;

    const CORE::CString host = hostName.Lowercase();
    return "localhost" == host || "::1" == host || "[::1]" == host || COM::CMcpTcpTransport::IsLoopbackAddress( host );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMcpStreamableHttpClientTransport::EncodeHeaderValue( const CORE::CString& value )
{GUCEF_TRACE;

    if ( IsPlainHeaderText( value ) )
        return value;
    const UInt32 size = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
    return "=?base64?" + CORE::Base64Encode( value.C_String(), size ) + "?=";
}

/*-------------------------------------------------------------------------*/

bool
CMcpStreamableHttpClientTransport::FindResponseInEventStream( const void* data           ,
                                                              UInt32 dataSize            ,
                                                              const CORE::CString& idText,
                                                              UInt32 maxEventBytes       ,
                                                              CORE::CString& messageText )
{GUCEF_TRACE;

    CResponseEventFinder finder( idText );
    CSseEventReader reader( &finder, maxEventBytes > 0 ? maxEventBytes : 1048576 );
    if ( GUCEF_NULL != data && dataSize > 0 )
        reader.Feed( data, dataSize );
    if ( !finder.found )
    {
        // an event at the very end of the stream may lack its closing empty line
        static const char eventEnd[] = "\n\n";
        reader.Feed( eventEnd, 2 );
    }
    if ( !finder.found )
        return false;
    messageText = finder.messageText;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStreamableHttpClientTransport::Configure( const COM::CMcpClientSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !settings.IsUsable( problem ) )
        return false;

    CHttpRequestData request;
    if ( !request.SetUrl( settings.url ) )
    {
        problem = "the url \"" + settings.url + "\" cannot be used";
        return false;
    }
    const bool https = settings.url.Lowercase().StartsWith( "https://" );
    if ( !https && !settings.allowPlainHttp && !IsLoopbackHost( request.GetHostName() ) )
    {
        problem = "plain http:// to \"" + request.GetHostName() + "\", which is not this computer, would send the token unencrypted: use https:// or allowPlainHttp";
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    m_settings = settings;
    m_configured = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpStreamableHttpClientTransport::SendRequest( const SRequest& request, SResponse& response )
{GUCEF_TRACE;

    response.Clear();

    COM::CMcpClientSettings settings;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_configured )
        {
            response.outcome = SEND_REFUSED;
            response.problem = "the transport has no settings";
            return false;
        }
        settings = m_settings;
    }

    CHttpRequestData httpRequest;
    if ( !httpRequest.SetUrl( settings.url ) )
    {
        response.outcome = SEND_REFUSED;
        response.problem = "the url cannot be used";
        return false;
    }
    httpRequest.requestType = "POST";
    httpRequest.contentRepresentation = "application/json";
    httpRequest.resourceRepresentations.push_back( "application/json" );
    httpRequest.resourceRepresentations.push_back( "text/event-stream" );
    if ( !request.bearerToken.IsNULLOrEmpty() )
        httpRequest.otherHeaders[ "Authorization" ] = "Bearer " + request.bearerToken;
    httpRequest.otherHeaders[ "MCP-Protocol-Version" ] = request.protocolVersion;
    if ( request.routingHeaders )
    {
        httpRequest.otherHeaders[ "Mcp-Method" ] = request.method;
        if ( request.hasName )
            httpRequest.otherHeaders[ "Mcp-Name" ] = EncodeHeaderValue( request.name );
        for ( CORE::CString::StringMap::const_iterator i = request.paramHeaders.begin(); i != request.paramHeaders.end(); ++i )
            httpRequest.otherHeaders[ "Mcp-Param-" + (*i).first ] = EncodeHeaderValue( (*i).second );
    }
    if ( !request.sessionId.IsNULLOrEmpty() )
        httpRequest.otherHeaders[ "Mcp-Session-Id" ] = request.sessionId;
    const UInt32 bodySize = request.messageText.ByteSize() > 0 ? request.messageText.ByteSize() - 1 : 0;
    httpRequest.content.CopyFrom( bodySize, request.messageText.C_String() );

    CHttpClientRequestOptions options;
    options.verifyPeer = true;
    options.caBundlePath = settings.caBundlePath;
    options.connectTimeoutInMs = settings.connectTimeoutMs;
    options.totalTimeoutInMs = ( request.timeoutInMs > 0 && request.timeoutInMs < settings.requestTimeoutMs ) ? request.timeoutInMs : settings.requestTimeoutMs;
    options.maxResponseBodySize = settings.maxResponseBytes;
    options.followRedirects = false;
    options.userAgent = settings.clientName + "/" + settings.clientVersion;

    CHttpResponseData httpResponse;
    CHttpClientTransferInfo info;
    const bool answered = m_httpClient.Execute( httpRequest, options, httpResponse, &info );
    httpRequest.otherHeaders.clear();

    if ( info.responseBodyTooLarge )
    {
        response.outcome = SEND_TOO_LARGE;
        response.httpStatus = httpResponse.statusCode;
        response.problem = "the response is larger than " + CORE::ToString( settings.maxResponseBytes ) + " bytes";
        return false;
    }
    if ( !answered )
    {
        if ( info.timedOut || HTTPERRORCLASS_TIMEOUT == info.errorClass )
            response.outcome = SEND_TIMED_OUT;
        else
        if ( HTTPERRORCLASS_TLS == info.errorClass )
            response.outcome = SEND_TLS_FAILED;
        else
        if ( HTTPERRORCLASS_CONNECT == info.errorClass || HTTPERRORCLASS_DNS == info.errorClass )
            response.outcome = SEND_CONNECT_FAILED;
        else
            response.outcome = SEND_FAILED;
        response.problem = CORE::CString( HttpTransferErrorClassToString( info.errorClass ) ) + ": " + info.errorDescription;
        return false;
    }

    response.outcome = SEND_RESPONSE;
    response.httpStatus = httpResponse.statusCode;
    response.contentType = httpResponse.contentType;
    for ( CHttpResponseData::TStringMap::const_iterator i = httpResponse.otherHeaders.begin(); i != httpResponse.otherHeaders.end(); ++i )
        if ( (*i).first.Lowercase() == "mcp-session-id" )
            response.sessionId = (*i).second;
    if ( request.isNotification )
    {
        // a notification is accepted without an answer
        if ( httpResponse.statusCode < 200 || httpResponse.statusCode >= 300 )
        {
            response.outcome = SEND_FAILED;
            response.problem = "the notification was refused with HTTP " + CORE::ToString( httpResponse.statusCode );
            return false;
        }
        return true;
    }
    const char* body = static_cast< const char* >( httpResponse.content.GetConstBufferPtr() );
    const UInt32 size = httpResponse.content.GetDataSize();
    if ( httpResponse.contentType.Lowercase().StartsWith( "text/event-stream" ) )
    {
        if ( !FindResponseInEventStream( body, size, request.requestIdText, settings.maxResponseBytes, response.messageText ) )
            response.problem = "the event stream ended without the response to the request";
    }
    else
    if ( size > 0 )
    {
        response.messageText = CORE::CString( body, size );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
