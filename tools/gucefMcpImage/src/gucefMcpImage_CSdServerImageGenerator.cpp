/*
 *  gucefMcpImage: MCP server with a tool that makes pictures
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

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

#include "gucefMcpImage_CSdServerImageGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpImage {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

// a finished job carries the picture as base64: a few MB for a large PNG
const UInt64 MaxReplyBytes = 96 * 1024 * 1024;
const UInt32 RequestTimeoutInMs = 30000;

/** A string as a JSON string with its quotes */
CORE::CString
JsonString( const CORE::CString& text )
{
    const std::string& in = text.STL_String();
    std::string out = "\"";
    for ( size_t i=0; i<in.size(); ++i )
    {
        const unsigned char c = (unsigned char) in[ i ];
        switch ( c )
        {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
            {
                if ( c < 0x20 )
                {
                    static const char hex[] = "0123456789abcdef";
                    out += "\\u00";
                    out += hex[ c >> 4 ];
                    out += hex[ c & 0xF ];
                }
                else
                    out += (char) c;
            }
        }
    }
    out += "\"";
    return CORE::CString( out );
}

/*-------------------------------------------------------------------------*/

CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    if ( !value.IsInitialized() )
        return CORE::CString::Empty;
    const CORE::CString text = value.AsString();
    return "null" == text ? CORE::CString::Empty : text;
}

/*-------------------------------------------------------------------------*/

/** A seed the generator did not get: different for every call */
Int64
NewSeed( void )
{
    static MT::CMutex lock;
    static UInt64 state = 0;
    MT::CScopeMutex scope( lock );
    if ( 0 == state )
        state = MT::PrecisionTickCount() | 1;
    // xorshift64
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return (Int64) ( state % 2147483647 );
}

/*-------------------------------------------------------------------------*/

/** The message of an error object of the server ({"code": ..., "message": ...}), else the start of the text */
CORE::CString
ErrorOf( const CORE::CDataNode& root )
{
    const CORE::CDataNode* error = root.FindChild( "error" );
    if ( GUCEF_NULL == error )
        return CORE::CString::Empty;
    const CORE::CString message = Text( *error, "message" );
    return message.IsNULLOrEmpty() ? error->GetValue().AsString() : message;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SSdServerSettings::SSdServerSettings( void )
    : baseUrl( "http://127.0.0.1:1234" )
    , steps( 8 )
    , cfgScale( 1.0f )
    , sampleMethod()
    , scheduler()
    , flowShift( 0.0f )
    , outputFormat( "png" )
    , outputQuality( 95 )
    , timeoutInMs( 600000 )
    , pollIntervalInMs( 500 )
{
}

/*-------------------------------------------------------------------------*/

CSdServerImageGenerator::CSdServerImageGenerator( const SSdServerSettings& settings )
    : CIImageGenerator()
    , m_settings( settings )
{
    const std::string& url = settings.baseUrl.STL_String();
    if ( !url.empty() && '/' == url[ url.size()-1 ] )
        m_settings.baseUrl = CORE::CString( url.substr( 0, url.size()-1 ) );
    if ( 0 == m_settings.pollIntervalInMs )
        m_settings.pollIntervalInMs = 500;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSdServerImageGenerator::JobJson( const SImageRequest& request ) const
{GUCEF_TRACE;

    CORE::CString sample = "\"sample_steps\":" + CORE::UInt32ToString( m_settings.steps );
    if ( !m_settings.sampleMethod.IsNULLOrEmpty() )
        sample += ",\"sample_method\":" + JsonString( m_settings.sampleMethod );
    if ( !m_settings.scheduler.IsNULLOrEmpty() )
        sample += ",\"scheduler\":" + JsonString( m_settings.scheduler );
    if ( m_settings.flowShift > 0.0f )
        sample += ",\"flow_shift\":" + CORE::FloatToString( m_settings.flowShift );
    sample += ",\"guidance\":{\"txt_cfg\":" + CORE::FloatToString( m_settings.cfgScale ) + "}";

    // the prompt stays out of the file: the picture is shared, what was asked need not be
    return "{\"prompt\":" + JsonString( request.prompt ) + ",\"negative_prompt\":\"\"" +
           ",\"width\":" + CORE::UInt32ToString( request.width ) + ",\"height\":" + CORE::UInt32ToString( request.height ) +
           ",\"seed\":" + CORE::Int64ToString( request.seed ) + ",\"batch_count\":1,\"embed_image_metadata\":false" +
           ",\"sample_params\":{" + sample + "}" +
           ",\"output_format\":" + JsonString( m_settings.outputFormat ) +
           ",\"output_compression\":" + CORE::UInt32ToString( m_settings.outputQuality > 100 ? 100 : m_settings.outputQuality ) + "}";
}

/*-------------------------------------------------------------------------*/

bool
CSdServerImageGenerator::Exchange( const CORE::CString& method       ,
                                   const CORE::CString& path         ,
                                   const CORE::CString& body         ,
                                   Int32& status                     ,
                                   CORE::CDataNode& root             ,
                                   CORE::CString& error              ) const
{GUCEF_TRACE;

    status = 0;
    WEB::CHttpRequestData request;
    request.requestType = method;
    if ( !request.SetUrl( m_settings.baseUrl + path ) )
    {
        error = "The address of the picture service is not valid";
        return false;
    }
    request.otherHeaders[ "Accept" ] = "application/json";
    request.otherHeaders[ "Accept-Encoding" ] = "identity";
    if ( "POST" == method )
    {
        request.content.CopyFrom( (UInt32) body.STL_String().size(), body.STL_String().data() );
        request.contentRepresentation = "application/json";
    }

    WEB::CHttpClientRequestOptions options;
    options.connectTimeoutInMs = 5000;
    options.totalTimeoutInMs = RequestTimeoutInMs;
    options.maxResponseBodySize = MaxReplyBytes;
    options.useEnvironmentProxy = false;
    options.followRedirects = false;

    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( request, options, response, &transferInfo ) && 0 == response.statusCode )
    {
        error = "The picture service cannot be reached: " + transferInfo.errorDescription;
        return false;
    }
    status = response.statusCode;
    root.Clear();
    const std::string text( response.content.GetDataSize() > 0 ? (const char*) response.content.GetConstBufferPtr() : "", response.content.GetDataSize() );
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( CORE::CString( text ), root ) )
    {
        error = "The picture service answered with status " + CORE::Int32ToString( status ) + " and no JSON";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSdServerImageGenerator::Cancel( const CORE::CString& jobId ) const
{GUCEF_TRACE;

    Int32 status = 0;
    CORE::CDataNode ignored;
    CORE::CString error;
    Exchange( "POST", "/sdcpp/v1/jobs/" + jobId + "/cancel", CORE::CString::Empty, status, ignored, error );
}

/*-------------------------------------------------------------------------*/

bool
CSdServerImageGenerator::Generate( const SImageRequest& request             ,
                                   const WEB::CIHttpClientCancelQuery* cancel ,
                                   SImageResult& result                      ,
                                   CORE::CString& error                      )
{GUCEF_TRACE;

    result = SImageResult();
    SImageRequest job( request );
    if ( job.seed < 0 )
        job.seed = NewSeed();

    Int32 status = 0;
    CORE::CDataNode root;
    if ( !Exchange( "POST", "/sdcpp/v1/img_gen", JobJson( job ), status, root, error ) )
        return false;
    if ( 429 == status )
    {
        error = "The picture service is busy with other pictures: try again in a few minutes";
        return false;
    }
    if ( 202 != status && 200 != status )
    {
        const CORE::CString reason = ErrorOf( root );
        error = "The picture service refused the job (status " + CORE::Int32ToString( status ) + ")" + ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason );
        return false;
    }
    const CORE::CString jobId = Text( root, "id" );
    CORE::CString encodedId;
    CORE::CUrlEncoder::Encode( jobId, encodedId );
    if ( jobId.IsNULLOrEmpty() )
    {
        error = "The picture service did not say which job it made";
        return false;
    }

    const UInt64 startedAt = MT::PrecisionTickCount();
    const Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
    while ( true )
    {
        if ( GUCEF_NULL != cancel && cancel->IsCancelRequested() )
        {
            Cancel( encodedId );
            error = "The picture was cancelled";
            return false;
        }
        if ( ( MT::PrecisionTickCount() - startedAt ) / ticksPerMs >= m_settings.timeoutInMs )
        {
            Cancel( encodedId );
            error = "The picture took too long";
            return false;
        }
        MT::PrecisionDelay( m_settings.pollIntervalInMs );

        if ( !Exchange( "GET", "/sdcpp/v1/jobs/" + encodedId, CORE::CString::Empty, status, root, error ) )
            return false;
        if ( 200 != status )
        {
            error = "The picture service lost the job (status " + CORE::Int32ToString( status ) + ")";
            return false;
        }
        const CORE::CString state = Text( root, "status" );
        if ( "queued" == state || "generating" == state )
            continue;
        if ( "completed" != state )
        {
            const CORE::CString reason = ErrorOf( root );
            error = "The picture " + ( "cancelled" == state ? CORE::CString( "was cancelled" ) : CORE::CString( "failed" ) ) +
                    ( reason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + reason );
            return false;
        }

        const CORE::CDataNode* outcome = root.FindChild( "result" );
        const CORE::CDataNode* images = GUCEF_NULL != outcome ? outcome->FindChild( "images" ) : GUCEF_NULL;
        const CORE::CDataNode* image = GUCEF_NULL != images ? images->GetFirstChild() : GUCEF_NULL;
        const CORE::CString data = GUCEF_NULL != image ? Text( *image, "b64_json" ) : CORE::CString::Empty;
        if ( data.IsNULLOrEmpty() || 0 == result.bytes.CopyAndDecodeBase64From( data, 0 ) )
        {
            error = "The picture service finished without a picture";
            return false;
        }
        const CORE::CString format = Text( *outcome, "output_format" ).Lowercase();
        result.mimeType = "jpeg" == format || "jpg" == format ? "image/jpeg" : ( "webp" == format ? "image/webp" : "image/png" );
        result.seed = job.seed;
        const Int64 started = root.GetAttributeValue( "started" ).AsInt64( 0 );
        const Int64 completed = root.GetAttributeValue( "completed" ).AsInt64( 0 );
        result.millisecondsTaken = started > 0 && completed >= started ? (UInt32) ( completed - started ) : 0;
        return true;
    }
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpImage */

/*-------------------------------------------------------------------------*/
