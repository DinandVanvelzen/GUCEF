/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_HttpJson.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {


/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 ConnectTimeoutInMs = 10000;
static const UInt32 MaxErrorBodyLength = 300;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SHttpReply::SHttpReply( void )
    : statusCode( 0 )
    , body()
    , error()
{
}

/*-------------------------------------------------------------------------*/

static bool
GetJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
BufferAsText( const CORE::CDynamicBuffer& buffer, UInt32 maxLength )
{
    UInt32 length = buffer.GetDataSize();
    if ( 0 == length )
        return CORE::CString::Empty;
    if ( length > maxLength )
        length = maxLength;
    return CORE::CString( std::string( (const char*) buffer.GetConstBufferPtr(), length ) );
}

/*-------------------------------------------------------------------------*/

bool
JsonToText( const CORE::CDataNode& node, CORE::CString& text )
{GUCEF_TRACE;

    return COM::CJsonRpcEndpoint::ToJsonText( node, text );
}

/*-------------------------------------------------------------------------*/

bool
HttpExchange( const CORE::CString& method              ,
              const CORE::CString& url                 ,
              const CORE::CString::StringMap& headers  ,
              const CORE::CDynamicBuffer* body         ,
              const CORE::CString& contentType         ,
              UInt32 timeoutInMs                       ,
              SHttpReply& reply                        ,
              bool followRedirects                     )
{GUCEF_TRACE;

    WEB::CHttpRequestData request;
    request.requestType = method;
    if ( !request.SetUrl( url ) )
    {
        reply.error = "invalid URL " + url;
        return false;
    }
    if ( GUCEF_NULL != body )
    {
        request.content.CopyFrom( *body, 0 );
        request.contentRepresentation = contentType;
    }
    CORE::CString::StringMap::const_iterator h = headers.begin();
    while ( h != headers.end() )
    {
        request.otherHeaders[ (*h).first ] = (*h).second;
        ++h;
    }

    WEB::CHttpClientRequestOptions options;
    options.connectTimeoutInMs = ConnectTimeoutInMs;
    options.totalTimeoutInMs = timeoutInMs;
    options.followRedirects = followRedirects;

    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    const bool executed = client.Execute( request, options, response, &transferInfo );
    if ( !executed && 0 == response.statusCode )
    {
        reply.error = transferInfo.errorDescription.IsNULLOrEmpty() ? CORE::CString( "no response" ) : transferInfo.errorDescription;
        return false;
    }
    reply.statusCode = response.statusCode;
    reply.body.CopyFrom( response.content, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
JsonExchange( const CORE::CString& method              ,
              const CORE::CString& url                 ,
              const CORE::CString::StringMap& headers  ,
              const CORE::CDataNode* body              ,
              UInt32 timeoutInMs                       ,
              CORE::CDataNode& root                    ,
              CORE::CString& error                     ,
              Int32* statusCode                        ,
              bool followRedirects                     )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetJsonCodec( codec ) )
    {
        error = "the JSON codec is not available";
        return false;
    }

    CORE::CDynamicBuffer requestBody;
    if ( GUCEF_NULL != body )
    {
        CORE::CString json;
        if ( !JsonToText( *body, json ) )
        {
            error = "the request could not be written as JSON";
            return false;
        }
        requestBody.CopyFrom( json.ByteSize() > 0 ? json.ByteSize() - 1 : 0, json.C_String() );
    }

    SHttpReply reply;
    if ( !HttpExchange( method, url, headers, GUCEF_NULL != body ? &requestBody : GUCEF_NULL, "application/json", timeoutInMs, reply, followRedirects ) )
    {
        error = reply.error;
        return false;
    }
    if ( GUCEF_NULL != statusCode )
        *statusCode = reply.statusCode;

    CORE::CDynamicBufferAccess access( reply.body );
    const bool isJson = reply.body.GetDataSize() > 0 && codec->BuildDataTree( &root, &access );
    if ( reply.statusCode < 200 || reply.statusCode > 299 )
    {
        error = "HTTP status " + CORE::Int32ToString( reply.statusCode );
        CORE::CString message;
        if ( isJson )
        {
            const CORE::CDataNode* errorNode = root.FindChild( "error" );
            if ( GUCEF_NULL != errorNode )
                message = errorNode->GetAttributeValue( "message" ).AsString();
            else
                message = root.GetAttributeValue( "error" ).AsString();
        }
        if ( message.IsNULLOrEmpty() )
            message = BufferAsText( reply.body, MaxErrorBodyLength );
        if ( !message.IsNULLOrEmpty() )
            error += ": " + message;
        return false;
    }
    if ( !isJson )
    {
        error = "the response is not JSON";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
