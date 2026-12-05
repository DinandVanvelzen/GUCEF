/*
 *  pluginglueOPENAI: Speech recognition and synthesis backends for the OpenAI audio API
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "pluginglueOPENAI_OpenAiHttp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OPENAIGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 MaxErrorBodyBytes = 300;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
PrepareEngineSettings( const SPEECH::CSpeechEngineSettings& settings, SPEECH::CSpeechEngineSettings& prepared, CORE::CString& error )
{GUCEF_TRACE;

    prepared = settings;
    std::string url = settings.baseUrl.STL_String();
    while ( !url.empty() && '/' == url[ url.size()-1 ] )
        url.resize( url.size()-1 );
    prepared.baseUrl = url.c_str();
    WEB::CHttpRequestData request;
    if ( url.empty() || !request.SetUrl( prepared.baseUrl ) )
    {
        error = "the speech engine needs a base URL, such as http://host:8000/v1";
        return false;
    }
    if ( prepared.apiKey.IsNULLOrEmpty() && !prepared.apiKeyEnv.IsNULLOrEmpty() )
        prepared.apiKey = CORE::GetEnv( prepared.apiKeyEnv );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
PrepareEngineRequest( const SPEECH::CSpeechEngineSettings& settings ,
                      const CORE::CString& method                   ,
                      const CORE::CString& url                      ,
                      WEB::CHttpRequestData& request                ,
                      WEB::CHttpClientRequestOptions& options       )
{GUCEF_TRACE;

    request.requestType = method;
    if ( !request.SetUrl( url ) )
        return false;
    if ( !settings.apiKey.IsNULLOrEmpty() )
        request.otherHeaders[ "Authorization" ] = "Bearer " + settings.apiKey;
    options.connectTimeoutInMs = settings.connectTimeoutInMs;
    options.totalTimeoutInMs = settings.timeoutInMs;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsSuccessStatus( int statusCode )
{
    return statusCode >= 200 && statusCode <= 299;
}

/*-------------------------------------------------------------------------*/

CORE::CString
BufferText( const CORE::CDynamicBuffer& buffer, UInt32 maxBytes )
{GUCEF_TRACE;

    UInt32 size = buffer.GetDataSize();
    if ( size > maxBytes )
        size = maxBytes;
    if ( 0 == size )
        return CORE::CString();
    return CORE::CString( std::string( (const char*) buffer.GetConstBufferPtr(), size ).c_str() );
}

/*-------------------------------------------------------------------------*/

SPEECH::ESpeechError
DescribeHttpFailure( const WEB::CHttpResponseData& response          ,
                     const WEB::CHttpClientTransferInfo& transferInfo ,
                     const CORE::CDynamicBuffer& body                 ,
                     CORE::CString& error                             )
{GUCEF_TRACE;

    if ( transferInfo.wasCancelled )
    {
        error = "cancelled";
        return SPEECH::SPEECHERROR_CANCELLED;
    }
    if ( transferInfo.timedOut )
    {
        error = "the speech engine took too long: " + transferInfo.errorDescription;
        return 0 == response.statusCode && 0 == transferInfo.bytesSent ? SPEECH::SPEECHERROR_UNREACHABLE : SPEECH::SPEECHERROR_TIMEOUT;
    }
    if ( 0 == response.statusCode )
    {
        error = "the speech engine cannot be reached: " + transferInfo.errorDescription;
        return SPEECH::SPEECHERROR_UNREACHABLE;
    }
    if ( IsSuccessStatus( response.statusCode ) )
    {
        error = "the answer of the speech engine broke off: " + transferInfo.errorDescription;
        return SPEECH::SPEECHERROR_ENGINE;
    }
    error = "the speech engine answered with HTTP status " + CORE::Int32ToString( response.statusCode );
    const CORE::CString text = BufferText( body, MaxErrorBodyBytes );
    if ( !text.IsNULLOrEmpty() )
        error += ": " + text;
    if ( 413 == response.statusCode )
        return SPEECH::SPEECHERROR_TOO_LARGE;
    if ( response.statusCode >= 400 && response.statusCode <= 499 )
        return SPEECH::SPEECHERROR_REFUSED;
    return SPEECH::SPEECHERROR_ENGINE;
}

/*-------------------------------------------------------------------------*/

static bool
GetJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

bool
ParseJson( const CORE::CDynamicBuffer& text, CORE::CDataNode& root )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( 0 == text.GetDataSize() || !GetJsonCodec( codec ) )
        return false;
    CORE::CDynamicBuffer copy;
    copy.CopyFrom( text, 0 );
    CORE::CDynamicBufferAccess access( copy );
    return codec->BuildDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

bool
WriteJson( const CORE::CDataNode& root, CORE::CDynamicBuffer& text )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetJsonCodec( codec ) )
        return false;
    CORE::CDynamicBufferAccess access( text );
    return codec->StoreDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

bool
GetEngineJson( const SPEECH::CSpeechEngineSettings& settings ,
               const CORE::CString& url                      ,
               CORE::CDataNode& answer                       ,
               CORE::CString& error                          )
{GUCEF_TRACE;

    WEB::CHttpRequestData request;
    WEB::CHttpClientRequestOptions options;
    if ( !PrepareEngineRequest( settings, "GET", url, request, options ) )
    {
        error = "the URL of the speech engine is not valid";
        return false;
    }
    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( request, options, response, &transferInfo ) || !IsSuccessStatus( response.statusCode ) )
    {
        DescribeHttpFailure( response, transferInfo, response.content, error );
        return false;
    }
    if ( !ParseJson( response.content, answer ) )
    {
        error = "the answer of the speech engine is not JSON";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ProbeModels( const SPEECH::CSpeechEngineSettings& settings, SPEECH::CSpeechEngineStatus& status )
{GUCEF_TRACE;

    status = SPEECH::CSpeechEngineStatus();
    CORE::CDataNode answer;
    if ( !GetEngineJson( settings, settings.baseUrl + "/models", answer, status.detail ) )
        return false;
    status.reachable = true;
    const CORE::CDataNode* data = answer.FindChild( "data" );
    if ( GUCEF_NULL != data )
    {
        CORE::CDataNode::const_iterator i = data->ConstBegin();
        while ( i != data->ConstEnd() )
        {
            const CORE::CString id = (*i)->GetAttributeValueOrChildValueByName( "id" ).AsString();
            if ( !id.IsNULLOrEmpty() )
                status.models.push_back( id );
            ++i;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OPENAIGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
