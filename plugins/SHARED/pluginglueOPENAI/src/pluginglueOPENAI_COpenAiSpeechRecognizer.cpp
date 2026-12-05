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

#ifndef GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#include "gucefWEB_CHttpMultipartFormData.h"
#define GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#endif /* GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H ? */

#ifndef GUCEF_SPEECH_CSPEECHLANGUAGE_H
#include "gucefSPEECH_CSpeechLanguage.h"
#define GUCEF_SPEECH_CSPEECHLANGUAGE_H
#endif /* GUCEF_SPEECH_CSPEECHLANGUAGE_H ? */

#include "pluginglueOPENAI_OpenAiHttp.h"
#include "pluginglueOPENAI_COpenAiSpeechRecognizer.h"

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

const CORE::CString COpenAiSpeechRecognizer::BackendName = "openai";

static const Float64 NoiseSpeechProbability = 0.6;     /**< above it, together with a low log probability, a segment is noise */
static const Float64 NoiseLogProbability = -0.7;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Trimmed( const CORE::CString& text )
{
    const std::string all = text.STL_String();
    const size_t first = all.find_first_not_of( " \t\r\n" );
    if ( std::string::npos == first )
        return CORE::CString();
    return CORE::CString( all.substr( first, all.find_last_not_of( " \t\r\n" ) - first + 1 ).c_str() );
}

/*-------------------------------------------------------------------------*/

static UInt32
SecondsToMs( Float64 seconds )
{
    return seconds > 0.0 ? (UInt32) ( seconds * 1000.0 + 0.5 ) : 0;
}

/*-------------------------------------------------------------------------*/

/** The segments of a verbose answer: the noise is left out of the text, the rest gives the confidence */
static void
ReadSegments( const CORE::CDataNode& segments, bool wantSegments, SPEECH::CSpeechRecognitionResult& result )
{GUCEF_TRACE;

    std::string kept;
    bool dropped = false;
    Float64 weighted = 0.0;
    Float64 weight = 0.0;
    CORE::CDataNode::const_iterator i = segments.ConstBegin();
    while ( i != segments.ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        ++i;
        const CORE::CString text = node.GetAttributeValueOrChildValueByName( "text" ).AsString();
        const Float64 start = node.GetAttributeValueOrChildValueByName( "start" ).AsFloat64();
        const Float64 end = node.GetAttributeValueOrChildValueByName( "end" ).AsFloat64();
        const CORE::CString logProbability = node.GetAttributeValueOrChildValueByName( "avg_logprob" ).AsString();
        const Float64 confidence = node.GetAttributeValueOrChildValueByName( "avg_logprob" ).AsFloat64();
        const Float64 noSpeech = node.GetAttributeValueOrChildValueByName( "no_speech_prob" ).AsFloat64();
        if ( noSpeech > NoiseSpeechProbability && !logProbability.IsNULLOrEmpty() && confidence < NoiseLogProbability )
        {
            dropped = true;
            continue;
        }
        kept += text.STL_String();
        if ( !logProbability.IsNULLOrEmpty() )
        {
            const Float64 length = end > start ? end - start : 0.01;
            weighted += confidence * length;
            weight += length;
        }
        if ( wantSegments )
        {
            SPEECH::CSpeechSegment segment;
            segment.startInMs = SecondsToMs( start );
            segment.endInMs = SecondsToMs( end );
            segment.text = Trimmed( text );
            if ( !logProbability.IsNULLOrEmpty() )
                segment.confidence = (Float32) confidence;
            result.segments.push_back( segment );
        }
    }
    if ( dropped )
        result.text = Trimmed( CORE::CString( kept.c_str() ) );
    if ( weight > 0.0 )
        result.confidence = (Float32) ( weighted / weight );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COpenAiSpeechRecognizer::COpenAiSpeechRecognizer( void )
    : SPEECH::CISpeechRecognizerBackend()
    , m_settings()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

COpenAiSpeechRecognizer::~COpenAiSpeechRecognizer()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COpenAiSpeechRecognizer::GetBackendName( void ) const
{GUCEF_TRACE;

    return BackendName;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechRecognizer::Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    return PrepareEngineSettings( settings, m_settings, error );
}

/*-------------------------------------------------------------------------*/

void
COpenAiSpeechRecognizer::GetCapabilities( SPEECH::CSpeechRecognizerCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities.maxAudioBytes = m_settings.maxAudioBytes;
    capabilities.segments = true;
    capabilities.prompt = true;
    capabilities.languageDetection = true;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechRecognizer::Probe( SPEECH::CSpeechEngineStatus& status )
{GUCEF_TRACE;

    return ProbeModels( m_settings, status );
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechRecognizer::Transcribe( const SPEECH::CSpeechRecognitionRequest& request ,
                                     const SPEECH::TSpeechCancelTokenPtr& cancel      ,
                                     SPEECH::CSpeechRecognitionResult& result         )
{GUCEF_TRACE;

    result.Clear();
    if ( 0 == request.audio.GetDataSize() )
        return result.Fail( SPEECH::SPEECHERROR_REFUSED, "the recording is empty" );
    if ( m_settings.maxAudioBytes > 0 && request.audio.GetDataSize() > m_settings.maxAudioBytes )
        return result.Fail( SPEECH::SPEECHERROR_TOO_LARGE, "the recording is larger than " + CORE::UInt32ToString( m_settings.maxAudioBytes ) + " bytes" );
    if ( SPEECH::IsSpeechCancelled( cancel ) )
        return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "cancelled" );

    // an extra field of the settings replaces the field of the same name
    CORE::CString::StringMap fields;
    fields[ "response_format" ] = "verbose_json";
    fields[ "temperature" ] = "0";
    const CORE::CString model = request.model.IsNULLOrEmpty() ? m_settings.model : request.model;
    if ( !model.IsNULLOrEmpty() )
        fields[ "model" ] = model;
    if ( !request.language.IsNULLOrEmpty() )
        fields[ "language" ] = request.language;
    if ( !request.prompt.IsNULLOrEmpty() )
        fields[ "prompt" ] = request.prompt;
    const CORE::CValueList::TStringVector extra = m_settings.extra.GetKeysWithWildcardKeyMatch( "*" );
    for ( size_t i=0; i<extra.size(); ++i )
        fields[ extra[ i ] ] = m_settings.extra.GetValueAlways( extra[ i ] ).AsString();

    WEB::CHttpMultipartFormData form;
    CORE::CString::StringMap::const_iterator f = fields.begin();
    while ( f != fields.end() )
    {
        form.AddField( (*f).first, (*f).second );
        ++f;
    }
    form.AddFile( "file", request.fileName.IsNULLOrEmpty() ? CORE::CString( "audio.wav" ) : request.fileName, request.mimeType, request.audio );

    WEB::CHttpRequestData httpRequest;
    WEB::CHttpClientRequestOptions options;
    if ( !PrepareEngineRequest( m_settings, "POST", m_settings.baseUrl + "/audio/transcriptions", httpRequest, options ) )
        return result.Fail( SPEECH::SPEECHERROR_UNREACHABLE, "the URL of the speech engine is not valid" );
    form.Build( httpRequest.content );
    httpRequest.contentRepresentation = form.GetContentType();
    const CSpeechHttpCancel cancelQuery( cancel );
    options.cancelQuery = &cancelQuery;

    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    WEB::CHttpClientTransferInfo transferInfo;
    if ( !client.Execute( httpRequest, options, response, &transferInfo ) || !IsSuccessStatus( response.statusCode ) )
    {
        CORE::CString error;
        const SPEECH::ESpeechError kind = DescribeHttpFailure( response, transferInfo, response.content, error );
        return result.Fail( kind, error );
    }

    CORE::CDataNode answer;
    if ( !ParseJson( response.content, answer ) )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the answer of the speech engine is not JSON" );
    result.text = Trimmed( answer.GetAttributeValueOrChildValueByName( "text" ).AsString() );
    result.language = SPEECH::CSpeechLanguage::Normalise( answer.GetAttributeValueOrChildValueByName( "language" ).AsString() );
    result.durationInMs = SecondsToMs( answer.GetAttributeValueOrChildValueByName( "duration" ).AsFloat64() );
    const CORE::CDataNode* segments = answer.FindChild( "segments" );
    if ( GUCEF_NULL != segments )
        ReadSegments( *segments, request.wantSegments, result );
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
