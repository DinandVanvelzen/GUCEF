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

#include <stdlib.h>
#include <string.h>
#include <vector>

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFORMAT_H
#include "gucefAUDIO_CAudioFormat.h"
#define GUCEF_AUDIO_CAUDIOFORMAT_H
#endif /* GUCEF_AUDIO_CAUDIOFORMAT_H ? */

#ifndef GUCEF_SPEECH_CSPEECHLANGUAGE_H
#include "gucefSPEECH_CSpeechLanguage.h"
#define GUCEF_SPEECH_CSPEECHLANGUAGE_H
#endif /* GUCEF_SPEECH_CSPEECHLANGUAGE_H ? */

#include "pluginglueOPENAI_OpenAiHttp.h"
#include "pluginglueOPENAI_COpenAiSpeechSynthesizer.h"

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

const CORE::CString COpenAiSpeechSynthesizer::BackendName = "openai";

static const UInt32 DefaultSampleRate = 24000;
static const UInt32 MaxErrorBytesKept = 2048;
static const UInt32 MaxTextBytes = 4096;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

/** A field of the settings with the JSON type its text reads as: a number, true or false, else a string */
static void
SetTypedAttribute( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    if ( value == "true" || value == "false" )
    {
        node.SetAttribute( name, CORE::CVariant( value == "true" ) );
        return;
    }
    const char* text = value.C_String();
    if ( !value.IsNULLOrEmpty() && ( '-' == text[ 0 ] || ( text[ 0 ] >= '0' && text[ 0 ] <= '9' ) ) )
    {
        char* end = GUCEF_NULL;
        const Float64 number = strtod( text, &end );
        if ( GUCEF_NULL != end && '\0' == *end )
        {
            if ( GUCEF_NULL == strpbrk( text, ".eEnN" ) )
                node.SetAttribute( name, CORE::CVariant( (Int64) number ) );
            else
                node.SetAttribute( name, CORE::CVariant( number ) );
            return;
        }
    }
    node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reads the format of the speech from the header of an answer */
class CIStreamFormatReader
{
    public:

    virtual ~CIStreamFormatReader() {}

    virtual bool ReadFormat( const WEB::CHttpResponseData& response, SPEECH::CSpeechPcmFormat& format ) const = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Takes the body of the answer as it arrives. The status and the header fields of the response are there before its
 *  first block: a successful answer goes to the speech sink in whole frames, any other is kept for the error text.
 *  A write that takes nothing ends the request.
 */
class CSpeechBodySink : public CORE::CIOAccess
{
    public:

    CSpeechBodySink( const CIStreamFormatReader& formatReader   ,
                     const WEB::CHttpResponseData& response     ,
                     SPEECH::ISpeechPcmSink& sink               ,
                     const SPEECH::TSpeechCancelTokenPtr& cancel )
        : CORE::CIOAccess()
        , m_formatReader( formatReader ), m_response( response ), m_sink( sink ), m_cancel( cancel )
        , m_format(), m_pending(), m_errorBody(), m_frames( 0 ), m_frameBytes( 0 ), m_received( 0 )
        , m_startedAtMs( NowInMs() ), m_firstBlockInMs( 0 ), m_error( SPEECH::SPEECHERROR_NONE )
    {
    }

    virtual UInt32 Write( const void* srcdata, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 size = esize * elements;
        if ( 0 == size )
            return elements;
        if ( !IsSuccessStatus( m_response.statusCode ) )
        {
            const UInt32 room = MaxErrorBytesKept - m_errorBody.GetDataSize();
            const UInt32 taken = size < room ? size : room;
            if ( taken > 0 )
                m_errorBody.CopyFrom( m_errorBody.GetDataSize(), taken, srcdata );
            m_received += size;
            return elements;
        }
        if ( SPEECH::SPEECHERROR_NONE != m_error )
            return 0;
        if ( SPEECH::IsSpeechCancelled( m_cancel ) )
        {
            m_error = SPEECH::SPEECHERROR_CANCELLED;
            return 0;
        }
        if ( 0 == m_frameBytes )
        {
            if ( !m_formatReader.ReadFormat( m_response, m_format ) || !m_format.IsValid() || !m_sink.OnSpeechFormat( m_format ) )
            {
                m_error = SPEECH::SPEECHERROR_UNSUPPORTED;
                return 0;
            }
            m_frameBytes = AUDIO::CAudioFormat( m_format.sampleRate, m_format.channels, m_format.sampleType ).GetBytesPerFrame();
            if ( 0 == m_frameBytes )
            {
                m_error = SPEECH::SPEECHERROR_UNSUPPORTED;
                return 0;
            }
            m_firstBlockInMs = (UInt32) ( NowInMs() - m_startedAtMs );
        }
        m_received += size;
        const char* bytes = static_cast< const char* >( srcdata );
        m_pending.insert( m_pending.end(), bytes, bytes + size );
        const UInt32 frames = (UInt32) ( m_pending.size() / m_frameBytes );
        if ( frames > 0 )
        {
            if ( !m_sink.OnSpeechPcm( &m_pending[ 0 ], frames ) )
            {
                m_error = SPEECH::SPEECHERROR_CANCELLED;
                return 0;
            }
            m_frames += frames;
            m_pending.erase( m_pending.begin(), m_pending.begin() + ( (size_t) frames * m_frameBytes ) );
        }
        return elements;
    }

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 Read( void*, UInt32, UInt32 ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_received; }
    virtual Int32 Seek( Int64, Int32 ) GUCEF_VIRTUAL_OVERRIDE { return -1; }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    const SPEECH::CSpeechPcmFormat& GetFormat( void ) const { return m_format; }
    const CORE::CDynamicBuffer& GetErrorBody( void ) const { return m_errorBody; }
    UInt64 GetFrames( void ) const { return m_frames; }
    UInt32 GetFirstBlockInMs( void ) const { return m_firstBlockInMs; }
    SPEECH::ESpeechError GetError( void ) const { return m_error; }

    private:

    const CIStreamFormatReader& m_formatReader;
    const WEB::CHttpResponseData& m_response;
    SPEECH::ISpeechPcmSink& m_sink;
    SPEECH::TSpeechCancelTokenPtr m_cancel;
    SPEECH::CSpeechPcmFormat m_format;
    std::vector< char > m_pending;          /**< a frame that is not complete yet */
    CORE::CDynamicBuffer m_errorBody;
    UInt64 m_frames;
    UInt32 m_frameBytes;
    UInt64 m_received;
    UInt64 m_startedAtMs;
    UInt32 m_firstBlockInMs;
    SPEECH::ESpeechError m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COpenAiSpeechSynthesizer::COpenAiSpeechSynthesizer( void )
    : SPEECH::CISpeechSynthesizerBackend()
    , m_settings()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

COpenAiSpeechSynthesizer::~COpenAiSpeechSynthesizer()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COpenAiSpeechSynthesizer::GetBackendName( void ) const
{GUCEF_TRACE;

    return BackendName;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    return PrepareEngineSettings( settings, m_settings, error );
}

/*-------------------------------------------------------------------------*/

void
COpenAiSpeechSynthesizer::GetCapabilities( SPEECH::CSpeechSynthesizerCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities.streaming = true;
    capabilities.clonedVoices = false;
    capabilities.maxTextBytes = MaxTextBytes;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::Probe( SPEECH::CSpeechEngineStatus& status )
{GUCEF_TRACE;

    return ProbeModels( m_settings, status );
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::ListVoices( const CORE::CString& language, SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error )
{GUCEF_TRACE;

    voices.clear();
    SPEECH::TSpeechVoiceInfoVector all;
    if ( !FetchVoices( all, error ) )
        return false;
    const CORE::CString wanted = SPEECH::CSpeechLanguage::Normalise( language );
    for ( size_t i=0; i<all.size(); ++i )
    {
        bool speaks = wanted.IsNULLOrEmpty() || all[ i ].languages.empty();
        for ( size_t n=0; n<all[ i ].languages.size() && !speaks; ++n )
            speaks = SPEECH::CSpeechLanguage::Normalise( all[ i ].languages[ n ] ) == wanted;
        if ( speaks )
            voices.push_back( all[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COpenAiSpeechSynthesizer::BuildRequest( const SPEECH::CSpeechSynthesisRequest& request, CORE::CDataNode& body ) const
{GUCEF_TRACE;

    if ( !m_settings.model.IsNULLOrEmpty() )
        body.SetAttribute( "model", m_settings.model );
    body.SetAttribute( "input", request.text );
    const CORE::CString voice = ResolveVoice( request.voice );
    if ( !voice.IsNULLOrEmpty() )
        body.SetAttribute( "voice", voice );
    body.SetAttribute( "response_format", CORE::CString( "pcm" ) );
    const CORE::CValueList::TStringVector extra = m_settings.extra.GetKeysWithWildcardKeyMatch( "*" );
    for ( size_t i=0; i<extra.size(); ++i )
        SetTypedAttribute( body, extra[ i ], m_settings.extra.GetValueAlways( extra[ i ] ).AsString() );
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::ReadStreamFormat( const WEB::CHttpResponseData& response, SPEECH::CSpeechPcmFormat& format ) const
{GUCEF_TRACE;

    format.sampleRate = DefaultSampleRate;
    format.channels = 1;
    format.sampleType = AUDIO::SAMPLETYPE_INT16;
    WEB::CHttpResponseData::TStringMap::const_iterator i = response.otherHeaders.begin();
    while ( i != response.otherHeaders.end() )
    {
        const CORE::CString name = (*i).first.Lowercase();
        if ( name == "x-audio-sample-rate" )
            format.sampleRate = (UInt32) strtoul( (*i).second.C_String(), GUCEF_NULL, 10 );
        else
        if ( name == "x-audio-format" && std::string::npos != (*i).second.Lowercase().STL_String().find( "float32" ) )
            format.sampleType = AUDIO::SAMPLETYPE_FLOAT32;
        ++i;
    }
    return format.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::FetchVoices( SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error )
{GUCEF_TRACE;

    static const char* const names[] = { "alloy", "ash", "ballad", "coral", "echo", "fable", "nova", "onyx", "sage", "shimmer", "verse" };
    voices.clear();
    for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        SPEECH::CSpeechVoiceInfo voice;
        voice.name = names[ i ];
        voice.id = names[ i ];
        voice.kind = "builtin";
        voice.isDefault = 0 == i;
        voices.push_back( voice );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COpenAiSpeechSynthesizer::ResolveVoice( const CORE::CString& asked ) const
{GUCEF_TRACE;

    return asked.IsNULLOrEmpty() ? CORE::CString( "alloy" ) : asked;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::GetJson( const CORE::CString& path, CORE::CDataNode& answer, CORE::CString& error ) const
{GUCEF_TRACE;

    const std::string asked = path.STL_String();
    const bool whole = 0 == asked.compare( 0, 7, "http://" ) || 0 == asked.compare( 0, 8, "https://" );
    return GetEngineJson( m_settings, whole ? path : m_settings.baseUrl + path, answer, error );
}

/*-------------------------------------------------------------------------*/

const SPEECH::CSpeechEngineSettings&
COpenAiSpeechSynthesizer::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiSpeechSynthesizer::Synthesize( const SPEECH::CSpeechSynthesisRequest& request ,
                                      SPEECH::ISpeechPcmSink& sink                   ,
                                      const SPEECH::TSpeechCancelTokenPtr& cancel    ,
                                      SPEECH::CSpeechSynthesisResult& result         )
{GUCEF_TRACE;

    result.Clear();
    if ( request.text.IsNULLOrEmpty() )
        return result.Fail( SPEECH::SPEECHERROR_REFUSED, "there is nothing to say" );
    if ( request.text.ByteSize() > MaxTextBytes + 1 )
        return result.Fail( SPEECH::SPEECHERROR_TOO_LARGE, "the text is longer than " + CORE::UInt32ToString( MaxTextBytes ) + " bytes" );
    if ( SPEECH::IsSpeechCancelled( cancel ) )
        return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "cancelled" );

    CORE::CDataNode body;
    BuildRequest( request, body );
    result.voiceUsed = body.GetAttributeValue( "voice" ).AsString();

    WEB::CHttpRequestData httpRequest;
    WEB::CHttpClientRequestOptions options;
    if ( !PrepareEngineRequest( m_settings, "POST", m_settings.baseUrl + "/audio/speech", httpRequest, options ) )
        return result.Fail( SPEECH::SPEECHERROR_UNREACHABLE, "the URL of the speech engine is not valid" );
    if ( !WriteJson( body, httpRequest.content ) )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the request could not be written as JSON" );
    httpRequest.contentRepresentation = "application/json";

    // the format of the answer is read from within the request, by the method of the synthesizer
    class CReader : public CIStreamFormatReader
    {
        public:

        typedef bool ( COpenAiSpeechSynthesizer::*TMethod )( const WEB::CHttpResponseData&, SPEECH::CSpeechPcmFormat& ) const;

        CReader( const COpenAiSpeechSynthesizer& synthesizer, TMethod method ) : m_synthesizer( synthesizer ), m_method( method ) {}

        virtual bool ReadFormat( const WEB::CHttpResponseData& response, SPEECH::CSpeechPcmFormat& format ) const GUCEF_VIRTUAL_OVERRIDE
        {
            return ( m_synthesizer.*m_method )( response, format );
        }

        private:

        const COpenAiSpeechSynthesizer& m_synthesizer;
        TMethod m_method;
    };
    const CReader reader( *this, &COpenAiSpeechSynthesizer::ReadStreamFormat );

    WEB::CHttpResponseData response;
    CORE::CTSharedPtr< CSpeechBodySink, MT::CMutex > bodySink( GUCEF_NEW CSpeechBodySink( reader, response, sink, cancel ) );
    options.responseBodySink = bodySink;
    const CSpeechHttpCancel cancelQuery( cancel );
    options.cancelQuery = &cancelQuery;

    WEB::CHTTPClient client;
    WEB::CHttpClientTransferInfo transferInfo;
    const bool executed = client.Execute( httpRequest, options, response, &transferInfo );

    result.format = bodySink->GetFormat();
    result.frames = bodySink->GetFrames();
    result.firstBlockInMs = bodySink->GetFirstBlockInMs();
    if ( SPEECH::SPEECHERROR_CANCELLED == bodySink->GetError() || SPEECH::IsSpeechCancelled( cancel ) )
        return result.Fail( SPEECH::SPEECHERROR_CANCELLED, "cancelled" );
    if ( SPEECH::SPEECHERROR_UNSUPPORTED == bodySink->GetError() )
        return result.Fail( SPEECH::SPEECHERROR_UNSUPPORTED, "the format of the speech is not supported" );
    if ( !executed || !IsSuccessStatus( response.statusCode ) )
    {
        CORE::CString error;
        const SPEECH::ESpeechError kind = DescribeHttpFailure( response, transferInfo, bodySink->GetErrorBody(), error );
        return result.Fail( kind, error );
    }
    if ( 0 == result.frames )
        return result.Fail( SPEECH::SPEECHERROR_ENGINE, "the speech engine sent no audio" );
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
