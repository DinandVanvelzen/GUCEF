/*
 *  speechpluginVOICEPRINT: speech plugin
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

#include <math.h>
#include <string>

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

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#include "gucefWEB_CHttpMultipartFormData.h"
#define GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#endif /* GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H ? */

#include "speechpluginVOICEPRINT_CVoiceprintSpeakerEmbedder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECHPLUGIN {
namespace VOICEPRINT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CVoiceprintSpeakerEmbedder::BackendName = "voiceprint";

static const UInt32 MaxErrorBodyBytes = 300;
static const UInt32 MaxDimension = 4096;
static const UInt32 EngineSampleRate = 16000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Cancels an HTTP request when the speech cancel token is cancelled */
class CCancelQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CCancelQuery( const SPEECH::TSpeechCancelTokenPtr& token ) : m_token( token ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return SPEECH::IsSpeechCancelled( m_token ); }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
};

bool
IsSuccessStatus( int statusCode )
{
    return statusCode >= 200 && statusCode <= 299;
}

CORE::CString
BufferText( const CORE::CDynamicBuffer& buffer, UInt32 maxBytes )
{
    UInt32 size = buffer.GetDataSize();
    if ( size > maxBytes )
        size = maxBytes;
    if ( 0 == size )
        return CORE::CString();
    return CORE::CString( std::string( (const char*) buffer.GetConstBufferPtr(), size ).c_str() );
}

SPEECH::ESpeechError
DescribeHttpFailure( const WEB::CHttpResponseData& response           ,
                     const WEB::CHttpClientTransferInfo& transferInfo ,
                     CORE::CString& error                             )
{
    if ( transferInfo.wasCancelled )
    {
        error = "cancelled";
        return SPEECH::SPEECHERROR_CANCELLED;
    }
    if ( transferInfo.timedOut )
    {
        error = "the voiceprint service took too long: " + transferInfo.errorDescription;
        return 0 == response.statusCode && 0 == transferInfo.bytesSent ? SPEECH::SPEECHERROR_UNREACHABLE : SPEECH::SPEECHERROR_TIMEOUT;
    }
    if ( 0 == response.statusCode )
    {
        error = "the voiceprint service cannot be reached: " + transferInfo.errorDescription;
        return SPEECH::SPEECHERROR_UNREACHABLE;
    }
    if ( IsSuccessStatus( response.statusCode ) )
    {
        error = "the answer of the voiceprint service broke off: " + transferInfo.errorDescription;
        return SPEECH::SPEECHERROR_ENGINE;
    }
    error = "the voiceprint service answered with HTTP status " + CORE::Int32ToString( response.statusCode );
    const CORE::CString text = BufferText( response.content, MaxErrorBodyBytes );
    if ( !text.IsNULLOrEmpty() )
        error += ": " + text;
    if ( 413 == response.statusCode )
        return SPEECH::SPEECHERROR_TOO_LARGE;
    if ( response.statusCode >= 400 && response.statusCode <= 499 )
        return SPEECH::SPEECHERROR_REFUSED;
    return SPEECH::SPEECHERROR_ENGINE;
}

bool
ParseJson( const CORE::CDynamicBuffer& text, CORE::CDataNode& root )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( 0 == text.GetDataSize() || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return false;
    CORE::CDynamicBuffer copy;
    copy.CopyFrom( text, 0 );
    CORE::CDynamicBufferAccess access( copy );
    return codec->BuildDataTree( &root, &access );
}

bool
PrepareRequest( const SPEECH::CSpeechEngineSettings& settings ,
                const CORE::CString& method                   ,
                const CORE::CString& url                      ,
                WEB::CHttpRequestData& request                ,
                WEB::CHttpClientRequestOptions& options       )
{
    request.requestType = method;
    if ( !request.SetUrl( url ) )
        return false;
    if ( !settings.apiKey.IsNULLOrEmpty() )
        request.otherHeaders[ "Authorization" ] = "Bearer " + settings.apiKey;
    options.connectTimeoutInMs = settings.connectTimeoutInMs;
    options.totalTimeoutInMs = settings.timeoutInMs;
    return true;
}

} // anonymous namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVoiceprintSpeakerEmbedder::CVoiceprintSpeakerEmbedder( void )
    : SPEECH::CISpeakerEmbedderBackend()
    , m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVoiceprintSpeakerEmbedder::~CVoiceprintSpeakerEmbedder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CVoiceprintSpeakerEmbedder::GetBackendName( void ) const
{GUCEF_TRACE;

    return BackendName;
}

/*-------------------------------------------------------------------------*/

bool
CVoiceprintSpeakerEmbedder::Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    m_settings = settings;
    std::string url = settings.baseUrl.STL_String();
    while ( !url.empty() && '/' == url[ url.size()-1 ] )
        url.resize( url.size()-1 );
    m_settings.baseUrl = url.c_str();
    WEB::CHttpRequestData request;
    if ( url.empty() || !request.SetUrl( m_settings.baseUrl ) )
    {
        error = "the voiceprint service needs a base URL, such as http://host:38799/v1";
        return false;
    }
    if ( m_settings.apiKey.IsNULLOrEmpty() && !m_settings.apiKeyEnv.IsNULLOrEmpty() )
        m_settings.apiKey = CORE::GetEnv( m_settings.apiKeyEnv );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CVoiceprintSpeakerEmbedder::GetCapabilities( SPEECH::CSpeakerEmbedderCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities = SPEECH::CSpeakerEmbedderCapabilities();
    capabilities.sampleRate = EngineSampleRate;
    capabilities.maxAudioBytes = m_settings.maxAudioBytes;
    capabilities.modelId = m_settings.model;
}

/*-------------------------------------------------------------------------*/

bool
CVoiceprintSpeakerEmbedder::Probe( SPEECH::CSpeechEngineStatus& status )
{GUCEF_TRACE;

    status = SPEECH::CSpeechEngineStatus();
    WEB::CHttpRequestData request;
    WEB::CHttpClientRequestOptions options;
    if ( !PrepareRequest( m_settings, "GET", m_settings.baseUrl + "/models", request, options ) )
    {
        status.detail = "the URL of the voiceprint service is not valid";
        return false;
    }
    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( request, options, response, &transferInfo ) || !IsSuccessStatus( response.statusCode ) )
    {
        DescribeHttpFailure( response, transferInfo, status.detail );
        return false;
    }
    status.reachable = true;
    CORE::CDataNode answer;
    if ( !ParseJson( response.content, answer ) )
        return true;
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

/*-------------------------------------------------------------------------*/

bool
CVoiceprintSpeakerEmbedder::Embed( const SPEECH::CSpeakerEmbeddingRequest& request ,
                                   const SPEECH::TSpeechCancelTokenPtr& cancel      ,
                                   SPEECH::CSpeakerEmbeddingResult& result          )
{GUCEF_TRACE;

    result.Clear();
    if ( 0 == request.audio.GetDataSize() )
        return result.Fail( SPEECH::SPEECHERROR_REFUSED, "the recording is empty" );
    if ( m_settings.maxAudioBytes > 0 && request.audio.GetDataSize() > m_settings.maxAudioBytes )
        return result.Fail( SPEECH::SPEECHERROR_TOO_LARGE, "the recording is larger than " + CORE::UInt32ToString( m_settings.maxAudioBytes ) + " bytes" );
    if ( SPEECH::IsSpeechCancelled( cancel ) )
        return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "cancelled" );

    WEB::CHttpMultipartFormData form;
    if ( !m_settings.model.IsNULLOrEmpty() )
        form.AddField( "model", m_settings.model );
    const CORE::CValueList::TStringVector extra = m_settings.extra.GetKeysWithWildcardKeyMatch( "*" );
    for ( size_t i=0; i<extra.size(); ++i )
        form.AddField( extra[ i ], m_settings.extra.GetValueAlways( extra[ i ] ).AsString() );
    form.AddFile( "file", request.fileName.IsNULLOrEmpty() ? CORE::CString( "audio.wav" ) : request.fileName, request.mimeType, request.audio );

    WEB::CHttpRequestData httpRequest;
    WEB::CHttpClientRequestOptions options;
    if ( !PrepareRequest( m_settings, "POST", m_settings.baseUrl + "/audio/embeddings", httpRequest, options ) )
        return result.Fail( SPEECH::SPEECHERROR_UNREACHABLE, "the URL of the voiceprint service is not valid" );
    form.Build( httpRequest.content );
    httpRequest.contentRepresentation = form.GetContentType();
    const CCancelQuery cancelQuery( cancel );
    options.cancelQuery = &cancelQuery;

    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( httpRequest, options, response, &transferInfo ) || !IsSuccessStatus( response.statusCode ) )
    {
        CORE::CString error;
        const SPEECH::ESpeechError kind = DescribeHttpFailure( response, transferInfo, error );
        return result.Fail( kind, error );
    }

    CORE::CDataNode answer;
    if ( !ParseJson( response.content, answer ) )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the answer of the voiceprint service is not JSON" );
    const CORE::CString modelId = answer.GetAttributeValueOrChildValueByName( "model" ).AsString();
    const UInt32 dimension = answer.GetAttributeValueOrChildValueByName( "dimension" ).AsUInt32();
    const UInt32 speechMs = answer.GetAttributeValueOrChildValueByName( "speech_ms" ).AsUInt32();
    const CORE::CDataNode* numbers = answer.FindChild( "embedding" );
    if ( modelId.IsNULLOrEmpty() || 0 == dimension || dimension > MaxDimension || GUCEF_NULL == numbers )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the answer of the voiceprint service holds no embedding" );

    SPEECH::TSpeakerEmbedding embedding;
    embedding.reserve( dimension );
    double sum = 0.0;
    CORE::CDataNode::const_iterator n = numbers->ConstBegin();
    while ( n != numbers->ConstEnd() && embedding.size() <= MaxDimension )
    {
        const double x = (*n)->GetValue().AsFloat64();
        if ( !( x == x ) || x > 1e12 || x < -1e12 )
            return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the embedding of the voiceprint service holds a number that is not valid" );
        embedding.push_back( (Float32) x );
        sum += x * x;
        ++n;
    }
    if ( embedding.size() != dimension || !( sum > 0.0 ) )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the embedding of the voiceprint service does not have the size it says or has no length" );

    // the verification compares unit vectors; the service is not trusted to have scaled them
    const double length = sqrt( sum );
    for ( size_t i=0; i<embedding.size(); ++i )
        embedding[ i ] = (Float32) ( embedding[ i ] / length );
    result.embedding.swap( embedding );
    result.modelId = modelId;
    result.speechMs = speechMs;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VOICEPRINT */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
