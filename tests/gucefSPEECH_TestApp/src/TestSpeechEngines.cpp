/*
 *  gucefSPEECH_TestApp: tests of gucefSPEECH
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

#include <string.h>
#include <string>
#include <vector>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#include "gucefWEB_CIHttpServerRequestHandler.h"
#define GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#endif /* GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestSpeech.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static bool
Holds( const std::string& text, const char* part )
{
    return std::string::npos != text.find( part );
}

/*-------------------------------------------------------------------------*/

/** What the fake engine got and what it answers with */
struct SExchange
{
    std::string method;
    std::string path;
    std::string contentType;
    std::string authorization;
    std::string body;
};

class CFakeEngine : public MT::CActiveObject
{
    public:

    CFakeEngine( void )
        : MT::CActiveObject(), lock(), requests(), status( 200 ), answer(), sampleRateHeader(), delayInMs( 0 )
        , speakers(), speakerCalls( 0 ), m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
        , m_server( GUCEF_NULL ), m_factory( GUCEF_NULL )
    {
    }

    virtual ~CFakeEngine()
    {
        if ( GUCEF_NULL != m_server )
        {
            Deactivate( false, true );
            m_server->Close();
            GUCEF_DELETE m_server;
        }
        GUCEF_DELETE m_factory;
    }

    bool Start( void );

    CORE::CString BaseUrl( void ) const
    {
        return "http://127.0.0.1:" + CORE::UInt16ToString( GUCEF_NULL != m_server ? m_server->GetBoundPort() : 0 ) + "/v1";
    }

    void Answer( int answerStatus, const std::string& body, const char* sampleRate = "" )
    {
        MT::CScopeMutex scope( lock );
        status = answerStatus;
        answer = body;
        sampleRateHeader = sampleRate;
    }

    void Delay( UInt32 milliseconds ) { MT::CScopeMutex scope( lock ); delayInMs = milliseconds; }

    size_t Requests( void ) const { MT::CScopeMutex scope( lock ); return requests.size(); }

    SExchange Last( void ) const { MT::CScopeMutex scope( lock ); return requests.empty() ? SExchange() : requests.back(); }

    void Handle( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
    {
        SExchange exchange;
        exchange.method = request.requestType.STL_String();
        exchange.path = request.requestUri.STL_String();
        exchange.contentType = request.contentRepresentation.STL_String();
        WEB::CHttpRequestData::TStringMap::const_iterator h = request.otherHeaders.begin();
        while ( h != request.otherHeaders.end() )
        {
            if ( (*h).first.Lowercase() == "authorization" )
                exchange.authorization = (*h).second.STL_String();
            if ( (*h).first.Lowercase() == "content-type" )
                exchange.contentType = (*h).second.STL_String();
            ++h;
        }
        if ( request.content.GetDataSize() > 0 )
            exchange.body.assign( (const char*) request.content.GetConstBufferPtr(), request.content.GetDataSize() );

        UInt32 delay = 0;
        std::string body;
        std::string rate;
        {
            MT::CScopeMutex scope( lock );
            if ( Holds( exchange.path, "v2/speakers" ) )
            {
                ++speakerCalls;
                requests.push_back( exchange );
                response.statusCode = 200;
                response.contentType = "application/json";
                response.content.CopyFrom( (UInt32) speakers.size(), speakers.c_str() );
                return;
            }
            requests.push_back( exchange );
            delay = delayInMs;
            body = answer;
            rate = sampleRateHeader;
            response.statusCode = status;
        }
        if ( delay > 0 )
            MT::ThreadDelay( delay );
        response.contentType = "application/octet-stream";
        if ( !rate.empty() )
            response.otherHeaders[ "X-Audio-Sample-Rate" ] = rate.c_str();
        if ( !body.empty() )
            response.content.CopyFrom( (UInt32) body.size(), body.data() );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    mutable MT::CMutex lock;
    std::vector< SExchange > requests;
    int status;
    std::string answer;
    std::string sampleRateHeader;
    UInt32 delayInMs;
    std::string speakers;
    UInt32 speakerCalls;

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE { m_pulseGenerator->ForceDirectPulse(); return false; }

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    WEB::CHTTPServer* m_server;
    CORE::CTFactoryBase< WEB::CIHttpServerRequestHandler, MT::CMutex >* m_factory;
};

/*-------------------------------------------------------------------------*/

class CFakeEngineHandler : public WEB::CIHttpServerRequestHandler
{
    public:

    CFakeEngineHandler( void ) : WEB::CIHttpServerRequestHandler(), engine( GUCEF_NULL ) {}

    virtual bool OnRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != engine )
            engine->Handle( request, response );
        return true;
    }

    virtual bool OnRead( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE { return OnRequest( request, response ); }
    virtual bool OnReadMetaData( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnUpdate( const WEB::CHttpRequestData&, bool, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnCreate( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnDelete( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetRouterController( WEB::CIHTTPServerRouterController* ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual WEB::CIHTTPServerRouterController* GetRouterController( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    CFakeEngine* engine;
};

/*-------------------------------------------------------------------------*/

class CFakeEngineHandlerFactory : public CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeEngineHandler, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeEngineHandler, MT::CMutex > TBase;

    explicit CFakeEngineHandlerFactory( CFakeEngine* engine ) : TBase(), m_engine( engine ) {}

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        TProductPtr product = TBase::Create();
        CFakeEngineHandler* handler = static_cast< CFakeEngineHandler* >( product.GetPointerAlways() );
        if ( GUCEF_NULL != handler )
            handler->engine = m_engine;
        return product;
    }

    private:

    CFakeEngine* m_engine;
};

/*-------------------------------------------------------------------------*/

bool
CFakeEngine::Start( void )
{
    m_factory = GUCEF_NEW CFakeEngineHandlerFactory( this );
    WEB::CHttpServerSettings settings;
    settings.bindAddress = "127.0.0.1";
    settings.keepAliveConnections = false;
    settings.processRequestsAsync = false;
    settings.allowWebSocketUpgrades = false;
    m_server = GUCEF_NEW WEB::CHTTPServer( m_pulseGenerator, m_factory, &settings );
    return m_server->ListenOnPort( 0 ) && Activate( GUCEF_NULL, 1, 1 );
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin that was built next to the test application */
static bool
LoadPlugin( const CORE::CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + name + "_d";
    const CORE::CString second = "$MODULEDIR$/" + name;
    #else
    const CORE::CString first = "$MODULEDIR$/" + name;
    const CORE::CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, "gucefSPEECH_TestApp", true ) ||
           pluginControl.AddPluginFromDir( second, "gucefSPEECH_TestApp", true );
}

/*-------------------------------------------------------------------------*/

static bool
EnsurePlugins( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        LoadPlugin( "dstorepluginJSONPARSER" );
    SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
    if ( !speech->GetRecognizerBackendFactory().IsConstructible( "openai" ) )
        LoadPlugin( "speechpluginOPENAI" );
    if ( !speech->GetSynthesizerBackendFactory().IsConstructible( "zonos" ) )
        LoadPlugin( "speechpluginZONOS" );
    if ( !speech->GetSpeakerEmbedderBackendFactory().IsConstructible( "voiceprint" ) )
        LoadPlugin( "speechpluginVOICEPRINT" );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) &&
           speech->GetRecognizerBackendFactory().IsConstructible( "openai" ) &&
           speech->GetSynthesizerBackendFactory().IsConstructible( "openai" ) &&
           speech->GetSynthesizerBackendFactory().IsConstructible( "zonos" ) &&
           speech->GetSpeakerEmbedderBackendFactory().IsConstructible( "voiceprint" );
}

/*-------------------------------------------------------------------------*/

/** Collects the speech of a synthesis */
class CCollectingPcm : public SPEECH::ISpeechPcmSink
{
    public:

    CCollectingPcm( void ) : format(), bytes(), blocks( 0 ), stopAfter( 0 ) {}

    virtual bool OnSpeechFormat( const SPEECH::CSpeechPcmFormat& pcm ) GUCEF_VIRTUAL_OVERRIDE { format = pcm; return true; }

    virtual bool OnSpeechPcm( const void* interleaved, UInt32 frameCount ) GUCEF_VIRTUAL_OVERRIDE
    {
        const size_t frameBytes = AUDIO::SAMPLETYPE_FLOAT32 == format.sampleType ? 4 : 2;
        bytes.append( static_cast< const char* >( interleaved ), frameCount * frameBytes );
        ++blocks;
        return 0 == stopAfter || blocks < stopAfter;
    }

    SPEECH::CSpeechPcmFormat format;
    std::string bytes;
    UInt32 blocks;
    UInt32 stopAfter;
};

/*-------------------------------------------------------------------------*/

/** Cancels a token after a while, from a thread of its own */
class CDelayedCancel : public MT::CActiveObject
{
    public:

    CDelayedCancel( const SPEECH::TSpeechCancelTokenPtr& token, UInt32 afterInMs ) : MT::CActiveObject(), m_token( token ), m_afterInMs( afterInMs )
    {
        Activate( GUCEF_NULL, 1, 1 );
    }

    virtual ~CDelayedCancel() { Deactivate( false, true ); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE { MT::ThreadDelay( m_afterInMs ); m_token->Cancel(); return true; }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
    UInt32 m_afterInMs;
};

/*-------------------------------------------------------------------------*/

static UInt64
NowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

static std::string
Pattern( size_t size )
{
    std::string bytes( size, '\0' );
    for ( size_t i=0; i<size; ++i )
        bytes[ i ] = (char) ( ( i * 7 + i / 251 ) & 0xFF );
    return bytes;
}

/*-------------------------------------------------------------------------*/

static SPEECH::CSpeechEngineSettings
SettingsFor( const char* backend, const CFakeEngine& engine )
{
    SPEECH::CSpeechEngineSettings settings;
    settings.backend = backend;
    settings.baseUrl = engine.BaseUrl() + "/";
    settings.timeoutInMs = 5000;
    return settings;
}

static SPEECH::CSpeechRecognitionRequest
Recording( void )
{
    SPEECH::CSpeechRecognitionRequest request;
    request.audio.CopyFrom( 14, "RIFF-the-audio" );
    request.fileName = "utterance.wav";
    request.mimeType = "audio/wav";
    return request;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpeechEngineTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Speech engine TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefSPEECH.Engines" );

    bool havePlugins = false;

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: The speech plugins register their backends, which need a base URL" )
        try
        {
            havePlugins = EnsurePlugins();
            ASSERT_TRUE( havePlugins );
            SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
            SPEECH::CSpeechEngineSettings settings;
            settings.backend = "zonos";
            SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
            CORE::CString error;
            ASSERT_FALSE( speech->CreateSynthesizer( settings, synthesizer, error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );
            settings.baseUrl = "http://127.0.0.1:1/v1";
            ASSERT_TRUE( speech->CreateSynthesizer( settings, synthesizer, error ) );
            ASSERT_TRUE( !synthesizer.IsNULL() && synthesizer->GetBackendName() == "zonos" );
            if ( !synthesizer.IsNULL() )
            {
                SPEECH::CSpeechSynthesizerCapabilities capabilities;
                synthesizer->GetCapabilities( capabilities );
                ASSERT_TRUE( capabilities.streaming && capabilities.clonedVoices );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: A transcription is an upload with the fields of the API; noise segments are left out of the text" )
        try
        {
            CFakeEngine engine;
            ASSERT_TRUE( engine.Start() );
            SPEECH::CSpeechEngineSettings settings = SettingsFor( "openai", engine );
            settings.model = "whisper-small";
            settings.apiKey = "the-key";
            settings.extra.Set( "vad_filter", CORE::CString( "true" ) );
            SPEECH::CISpeechRecognizerBackendPtr recognizer;
            CORE::CString error;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateRecognizer( settings, recognizer, error ) );
            if ( recognizer.IsNULL() )
                throw 1;

            engine.Answer( 200, "{\"text\":\" Hello there. Thanks for watching.\",\"language\":\"english\",\"duration\":4.5,\"segments\":["
                                "{\"start\":0.0,\"end\":2.0,\"text\":\" Hello there.\",\"avg_logprob\":-0.2,\"no_speech_prob\":0.01},"
                                "{\"start\":2.0,\"end\":4.0,\"text\":\" Thanks for watching.\",\"avg_logprob\":-1.1,\"no_speech_prob\":0.9}]}" );
            SPEECH::CSpeechRecognitionRequest request = Recording();
            request.language = "en";
            request.prompt = "Jarvis";
            request.wantSegments = true;
            SPEECH::CSpeechRecognitionResult result;
            ASSERT_TRUE( recognizer->Transcribe( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( result.text == "Hello there." );
            ASSERT_TRUE( result.language == "en" && 4500 == result.durationInMs );
            ASSERT_TRUE( result.confidence < -0.19f && result.confidence > -0.21f );
            ASSERT_TRUE( 1 == result.segments.size() );
            if ( 1 == result.segments.size() )
                ASSERT_TRUE( 0 == result.segments[ 0 ].startInMs && 2000 == result.segments[ 0 ].endInMs && result.segments[ 0 ].text == "Hello there." );

            const SExchange sent = engine.Last();
            ASSERT_TRUE( "POST" == sent.method && Holds( sent.path, "v1/audio/transcriptions" ) && !Holds( sent.path, "//" ) );
            ASSERT_TRUE( "Bearer the-key" == sent.authorization );
            ASSERT_TRUE( Holds( sent.contentType, "multipart/form-data; boundary=" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"model\"\r\n\r\nwhisper-small\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"language\"\r\n\r\nen\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"prompt\"\r\n\r\nJarvis\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"response_format\"\r\n\r\nverbose_json\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"temperature\"\r\n\r\n0\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"vad_filter\"\r\n\r\ntrue\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"file\"; filename=\"utterance.wav\"\r\nContent-Type: audio/wav\r\n\r\nRIFF-the-audio\r\n" ) );

            // without noise the text is as the engine wrote it; silence is a success without text
            engine.Answer( 200, "{\"text\":\" Good morning. \",\"language\":\"nl\"}" );
            ASSERT_TRUE( recognizer->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( result.text == "Good morning." && result.language == "nl" && SPEECH::UnknownSpeechConfidence == result.confidence );
            engine.Answer( 200, "{\"text\":\"\"}" );
            ASSERT_TRUE( recognizer->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( result.text.IsNULLOrEmpty() );

            engine.Answer( 200, "{\"data\":[{\"id\":\"whisper-small\"},{\"id\":\"whisper-large\"}]}" );
            SPEECH::CSpeechEngineStatus status;
            ASSERT_TRUE( recognizer->Probe( status ) );
            ASSERT_TRUE( status.reachable && 2 == status.models.size() && Holds( engine.Last().path, "v1/models" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: A transcription fails with the kind of the failure; a cancel ends a request that waits" )
        try
        {
            CFakeEngine engine;
            ASSERT_TRUE( engine.Start() );
            SPEECH::CSpeechEngineSettings settings = SettingsFor( "openai", engine );
            settings.maxAudioBytes = 1000;
            SPEECH::CISpeechRecognizerBackendPtr recognizer;
            CORE::CString error;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateRecognizer( settings, recognizer, error ) );
            if ( recognizer.IsNULL() )
                throw 1;
            SPEECH::CSpeechRecognitionResult result;

            engine.Answer( 500, "{\"detail\":\"the model is not loaded\"}" );
            ASSERT_FALSE( recognizer->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind && Holds( result.error.STL_String(), "500" ) && Holds( result.error.STL_String(), "not loaded" ) );
            engine.Answer( 401, "{}" );
            ASSERT_FALSE( recognizer->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_REFUSED == result.errorKind );
            engine.Answer( 200, "this is no JSON" );
            ASSERT_FALSE( recognizer->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind );

            const size_t before = engine.Requests();
            SPEECH::CSpeechRecognitionRequest large = Recording();
            const std::string bytes = Pattern( 1001 );
            large.audio.CopyFrom( 0, (UInt32) bytes.size(), bytes.data() );
            ASSERT_FALSE( recognizer->Transcribe( large, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_TOO_LARGE == result.errorKind && before == engine.Requests() );

            engine.Answer( 200, "{\"text\":\"late\"}" );
            engine.Delay( 1500 );
            SPEECH::TSpeechCancelTokenPtr cancel = SPEECH::MakeSpeechCancelToken();
            const UInt64 started = NowInMs();
            {
                CDelayedCancel later( cancel, 200 );
                ASSERT_FALSE( recognizer->Transcribe( Recording(), cancel, result ) );
                ASSERT_TRUE( NowInMs() - started < 1000 );
            }
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == result.errorKind );

            engine.Delay( 0 );
            settings.baseUrl = "http://127.0.0.1:1/v1";
            SPEECH::CISpeechRecognizerBackendPtr away;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateRecognizer( settings, away, error ) );
            if ( away.IsNULL() )
                throw 1;
            ASSERT_FALSE( away->Transcribe( Recording(), SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_UNREACHABLE == result.errorKind );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: Speech arrives in whole frames in the announced format; an answer that is no success never reaches the sink" )
        try
        {
            CFakeEngine engine;
            ASSERT_TRUE( engine.Start() );
            SPEECH::CSpeechEngineSettings settings = SettingsFor( "openai", engine );
            settings.model = "tts-1";
            settings.extra.Set( "seed", CORE::CString( "42" ) );
            SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
            CORE::CString error;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateSynthesizer( settings, synthesizer, error ) );
            if ( synthesizer.IsNULL() )
                throw 1;

            // an odd number of bytes: the half sample at the end is no frame
            const std::string pcm = Pattern( 400001 );
            engine.Answer( 200, pcm );
            SPEECH::CSpeechSynthesisRequest request;
            request.text = "Hello \"there\".";
            CCollectingPcm sink;
            SPEECH::CSpeechSynthesisResult result;
            ASSERT_TRUE( synthesizer->Synthesize( request, sink, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( 24000 == sink.format.sampleRate && 1 == sink.format.channels && AUDIO::SAMPLETYPE_INT16 == sink.format.sampleType );
            ASSERT_TRUE( 200000 == result.frames && 400000 == sink.bytes.size() && 0 == pcm.compare( 0, 400000, sink.bytes ) );
            ASSERT_TRUE( result.voiceUsed == "alloy" );
            const SExchange sent = engine.Last();
            ASSERT_TRUE( Holds( sent.path, "v1/audio/speech" ) && Holds( sent.contentType, "application/json" ) );
            ASSERT_TRUE( Holds( sent.body, "tts-1" ) && Holds( sent.body, "Hello \\\"there\\\"." ) && Holds( sent.body, "alloy" ) && Holds( sent.body, "pcm" ) );
            ASSERT_TRUE( Holds( sent.body, "\"seed\":42" ) || Holds( sent.body, "\"seed\": 42" ) || Holds( sent.body, "\"seed\" : 42" ) );

            engine.Answer( 200, pcm, "22050" );
            CCollectingPcm stopping;
            stopping.stopAfter = 1;
            ASSERT_FALSE( synthesizer->Synthesize( request, stopping, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == result.errorKind && 1 == stopping.blocks && 22050 == stopping.format.sampleRate );

            engine.Answer( 404, "{\"detail\":\"unknown voice\"}" );
            CCollectingPcm refused;
            ASSERT_FALSE( synthesizer->Synthesize( request, refused, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_REFUSED == result.errorKind && Holds( result.error.STL_String(), "unknown voice" ) );
            ASSERT_TRUE( 0 == refused.blocks && 0 == refused.format.sampleRate && 0 == result.frames );

            engine.Answer( 200, "" );
            ASSERT_FALSE( synthesizer->Synthesize( request, refused, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind );

            engine.Answer( 200, pcm );
            engine.Delay( 1500 );
            SPEECH::TSpeechCancelTokenPtr cancel = SPEECH::MakeSpeechCancelToken();
            const UInt64 started = NowInMs();
            {
                CDelayedCancel later( cancel, 200 );
                ASSERT_FALSE( synthesizer->Synthesize( request, refused, cancel, result ) );
                ASSERT_TRUE( NowInMs() - started < 1000 );
            }
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == result.errorKind && 0 == refused.blocks );

            SPEECH::TSpeechVoiceInfoVector voices;
            ASSERT_TRUE( synthesizer->ListVoices( "en", voices, error ) );
            ASSERT_TRUE( voices.size() > 5 && voices[ 0 ].name == "alloy" && voices[ 0 ].isDefault );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: ZONOS speaks float PCM with a voice of its list, in its language codes" )
        try
        {
            CFakeEngine engine;
            engine.speakers = "{\"speakers\":[{\"label\":\"Anna de Vries\",\"id\":\"spk-anna\",\"scope\":\"user\",\"is_default\":true,\"languages\":[\"nl\"]},"
                              "{\"label\":\"Rupert Original\",\"id\":\"spk-rupert-original\",\"scope\":\"user\",\"is_default\":false,\"languages\":[\"en\"]},"
                              "{\"label\":\"Rupert\",\"id\":\"piper:rupert\",\"scope\":\"piper\",\"is_default\":false,\"languages\":[\"en\"]}]}";
            ASSERT_TRUE( engine.Start() );
            SPEECH::CSpeechEngineSettings settings = SettingsFor( "zonos", engine );
            SPEECH::CISpeechSynthesizerBackendPtr synthesizer;
            CORE::CString error;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateSynthesizer( settings, synthesizer, error ) );
            if ( synthesizer.IsNULL() )
                throw 1;

            SPEECH::TSpeechVoiceInfoVector voices;
            ASSERT_TRUE( synthesizer->ListVoices( "", voices, error ) );
            ASSERT_TRUE( 3 == voices.size() && 1 == engine.speakerCalls );
            ASSERT_TRUE( !Holds( engine.Last().path, "v1" ) && Holds( engine.Last().path, "v2/speakers" ) );
            if ( 3 == voices.size() )
            {
                ASSERT_TRUE( voices[ 0 ].name == "Anna de Vries" && voices[ 0 ].id == "spk-anna" && voices[ 0 ].isDefault && voices[ 0 ].kind == "cloned" );
                ASSERT_TRUE( voices[ 2 ].kind == "trained" && 1 == voices[ 2 ].languages.size() && voices[ 2 ].languages[ 0 ] == "en" );
            }
            ASSERT_TRUE( synthesizer->ListVoices( "nl", voices, error ) );
            ASSERT_TRUE( 1 == voices.size() && voices[ 0 ].id == "spk-anna" );

            const std::string pcm = Pattern( 80002 );
            engine.Answer( 200, pcm );
            struct SCase { const char* asked; const char* sent; const char* language; const char* engineLanguage; };
            const SCase cases[] = { { "Rupert", "piper:rupert", "en-GB", "en_gb" },
                                    { "rupert-orig", "spk-rupert-original", "en", "en_us" },
                                    { "anna-de-vries", "spk-anna", "nl_NL", "nl" },
                                    { "", "spk-anna", "en-US", "en_us" } };
            const UInt32 speakerCallsBefore = engine.speakerCalls;
            for ( int i=0; i<4; ++i )
            {
                SPEECH::CSpeechSynthesisRequest request;
                request.text = "Hello.";
                request.voice = cases[ i ].asked;
                request.language = cases[ i ].language;
                CCollectingPcm sink;
                SPEECH::CSpeechSynthesisResult result;
                ASSERT_TRUE( synthesizer->Synthesize( request, sink, SPEECH::TSpeechCancelTokenPtr(), result ) );
                ASSERT_TRUE( 44100 == sink.format.sampleRate && AUDIO::SAMPLETYPE_FLOAT32 == sink.format.sampleType );
                ASSERT_TRUE( 20000 == result.frames && 80000 == sink.bytes.size() && 0 == pcm.compare( 0, 80000, sink.bytes ) );
                ASSERT_TRUE( result.voiceUsed == cases[ i ].sent );
                const SExchange sent = engine.Last();
                ASSERT_TRUE( Holds( sent.body, "zonos3" ) && Holds( sent.body, cases[ i ].sent ) && Holds( sent.body, cases[ i ].engineLanguage ) );
            }
            // the list read before serves the voices it has
            ASSERT_TRUE( speakerCallsBefore == engine.speakerCalls );

            engine.Answer( 200, pcm, "22050" );
            SPEECH::CSpeechSynthesisRequest request;
            request.text = "Hello.";
            request.voice = "Nobody";
            CCollectingPcm sink;
            SPEECH::CSpeechSynthesisResult result;
            ASSERT_TRUE( synthesizer->Synthesize( request, sink, SPEECH::TSpeechCancelTokenPtr(), result ) );
            // an unknown voice has the list read again and is then left to the engine
            ASSERT_TRUE( speakerCallsBefore + 1 == engine.speakerCalls && result.voiceUsed == "Nobody" && 22050 == sink.format.sampleRate );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpeechEngines: The voiceprint plugin uploads the recording, reads the embedding, scales it to unit length and tells failures apart" )
        try
        {
            ASSERT_TRUE( havePlugins );
            CFakeEngine engine;
            ASSERT_TRUE( engine.Start() );
            SPEECH::CSpeechEngineSettings settings = SettingsFor( "voiceprint", engine );
            settings.model = "wespeaker-test";
            settings.apiKey = "the-key";
            SPEECH::CISpeakerEmbedderBackendPtr embedder;
            CORE::CString error;
            SPEECH::CSpeechEngineSettings noUrl;
            noUrl.backend = "voiceprint";
            ASSERT_FALSE( SPEECH::CSpeechGlobal::Instance()->CreateSpeakerEmbedder( noUrl, embedder, error ) );
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateSpeakerEmbedder( settings, embedder, error ) );
            ASSERT_TRUE( !embedder.IsNULL() && embedder->GetBackendName() == "voiceprint" );
            if ( embedder.IsNULL() )
                throw 1;

            SPEECH::CSpeakerEmbeddingRequest request;
            request.audio.CopyFrom( 14, "RIFF-the-audio" );
            request.fileName = "utterance.wav";
            request.mimeType = "audio/wav";

            // not unit length on purpose: the plugin scales it
            engine.Answer( 200, "{\"model\":\"wespeaker-test\",\"dimension\":4,\"embedding\":[3.0,0.0,4.0,0.0],\"speech_ms\":2500}" );
            SPEECH::CSpeakerEmbeddingResult result;
            ASSERT_TRUE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( result.modelId == "wespeaker-test" && 2500 == result.speechMs && 4 == result.embedding.size() );
            if ( 4 == result.embedding.size() )
                ASSERT_TRUE( result.embedding[ 0 ] > 0.59f && result.embedding[ 0 ] < 0.61f && result.embedding[ 2 ] > 0.79f && result.embedding[ 2 ] < 0.81f );
            const SExchange sent = engine.Last();
            ASSERT_TRUE( "POST" == sent.method && Holds( sent.path, "v1/audio/embeddings" ) && !Holds( sent.path, "//" ) );
            ASSERT_TRUE( "Bearer the-key" == sent.authorization );
            ASSERT_TRUE( Holds( sent.contentType, "multipart/form-data; boundary=" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"model\"\r\n\r\nwespeaker-test\r\n" ) );
            ASSERT_TRUE( Holds( sent.body, "name=\"file\"; filename=\"utterance.wav\"\r\nContent-Type: audio/wav\r\n\r\nRIFF-the-audio\r\n" ) );

            // a failure carries no embedding and the kind of the failure
            engine.Answer( 401, "{\"detail\":\"bad token\"}" );
            ASSERT_FALSE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_REFUSED == result.errorKind && result.embedding.empty() );
            engine.Answer( 500, "oops" );
            ASSERT_FALSE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind );
            engine.Answer( 200, "not json" );
            ASSERT_FALSE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind );
            // an answer that says one size and has another, or no length, is no embedding
            engine.Answer( 200, "{\"model\":\"m\",\"dimension\":4,\"embedding\":[1.0,0.0],\"speech_ms\":900}" );
            ASSERT_FALSE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_ENGINE == result.errorKind );
            engine.Answer( 200, "{\"model\":\"m\",\"dimension\":2,\"embedding\":[0.0,0.0],\"speech_ms\":900}" );
            ASSERT_FALSE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            engine.Answer( 200, "{\"model\":\"m\",\"dimension\":2,\"embedding\":[0.0,1.0]}" );
            ASSERT_TRUE( embedder->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) && 0 == result.speechMs );
            // an empty recording is not sent
            const size_t requestsBefore = engine.Requests();
            SPEECH::CSpeakerEmbeddingRequest empty;
            ASSERT_FALSE( embedder->Embed( empty, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( requestsBefore == engine.Requests() );
            // a cancelled request is not sent either
            SPEECH::TSpeechCancelTokenPtr cancel = SPEECH::MakeSpeechCancelToken();
            cancel->Cancel();
            ASSERT_FALSE( embedder->Embed( request, cancel, result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_CANCELLED == result.errorKind && requestsBefore == engine.Requests() );

            engine.Answer( 200, "{\"data\":[{\"id\":\"wespeaker-test\"}]}" );
            SPEECH::CSpeechEngineStatus status;
            ASSERT_TRUE( embedder->Probe( status ) );
            ASSERT_TRUE( status.reachable && 1 == status.models.size() && Holds( engine.Last().path, "v1/models" ) );

            // nobody there
            SPEECH::CSpeechEngineSettings away = settings;
            away.baseUrl = "http://127.0.0.1:1/v1";
            away.connectTimeoutInMs = 500;
            SPEECH::CISpeakerEmbedderBackendPtr gone;
            ASSERT_TRUE( SPEECH::CSpeechGlobal::Instance()->CreateSpeakerEmbedder( away, gone, error ) );
            if ( gone.IsNULL() )
                throw 1;
            ASSERT_FALSE( gone->Embed( request, SPEECH::TSpeechCancelTokenPtr(), result ) );
            ASSERT_TRUE( SPEECH::SPEECHERROR_UNREACHABLE == result.errorKind );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/
