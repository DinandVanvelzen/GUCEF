/*
 *  gucefChatHub_TestApp: tests of the gucefChatHub chat hub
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
#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBSOCKETCLIENT_H
#include "gucefWEB_CWebSocketClient.h"
#define GUCEF_WEB_CWEBSOCKETCLIENT_H
#endif /* GUCEF_WEB_CWEBSOCKETCLIENT_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefChatHub_LlmBot.h"
#include "gucefChatHub_CAudioCallServer.h"
#include "TestChatHubSupport.h"
#include "TestChatHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFChatHub;
using namespace CHATHUBTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* ThreadPoolName = "gucefChatHubAudioCallTest";
static const char* TestToken = "audio-call-test-token-0123456789";

/** The model, speech to text and speech synthesis services on one fake server; the model asks for the tool named by toolToCall first */
class CFakeServices : public IFakeHttpHandler
{
    public:

    CFakeServices( void ) : lock(), modelBodies(), speechText( " what is the weather " ), modelCalls( 0 ), spokenTexts( 0 ), speechSeconds( 1 ), nextAnswer(), toolToCall() {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex l( lock );
        if ( Contains( request.requestUri, "/v1/chat/completions" ) )
        {
            ++modelCalls;
            modelBodies.push_back( BodyOf( request ) );
            const CORE::CString answer = nextAnswer.IsNULLOrEmpty() ? "answer " + CORE::UInt32ToString( modelCalls ) : nextAnswer;
            if ( !toolToCall.IsNULLOrEmpty() && Contains( modelBodies.back(), "\"" + toolToCall + "\"" ) && !Contains( modelBodies.back(), "tool_call_id" ) )
            {
                const CORE::CString call = "\"tool_calls\":[{\"index\":0,\"id\":\"c1\",\"type\":\"function\",\"function\":{\"name\":\"" + toolToCall + "\",\"arguments\":\"{}\"}}]";
                if ( Contains( modelBodies.back(), "stream_options" ) )
                    RespondBytes( response, 200, "text/event-stream", "data: {\"choices\":[{\"delta\":{" + call + "},\"finish_reason\":\"tool_calls\"}]}\n\ndata: [DONE]\n\n" );
                else
                    RespondJson( response, 200, "{\"choices\":[{\"message\":{\"role\":\"assistant\"," + call + "},\"finish_reason\":\"tool_calls\"}]}" );
                return;
            }
            if ( Contains( modelBodies.back(), "stream_options" ) )
            {
                RespondBytes( response, 200, "text/event-stream",
                              "data: {\"model\":\"fake-model\",\"choices\":[{\"delta\":{\"content\":\"" + answer + "\"}}]}\n\n"
                              "data: {\"model\":\"fake-model\",\"choices\":[{\"delta\":{},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}\n\n"
                              "data: [DONE]\n\n" );
                return;
            }
            RespondJson( response, 200, "{\"model\":\"fake-model\",\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"" + answer +
                         "\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}" );
            return;
        }
        if ( Contains( request.requestUri, "/v1/audio/transcriptions" ) )
        {
            RespondJson( response, 200, "{\"text\":\"" + speechText + "\",\"language\":\"en\"}" );
            return;
        }
        if ( Contains( request.requestUri, "/v1/audio/speech" ) )
        {
            ++spokenTexts;
            std::vector< Int16 > pcm( 24000 * speechSeconds );
            for ( size_t i=0; i<pcm.size(); ++i )
                pcm[ i ] = (Int16) ( 8000.0 * sin( 6.283185307179586 * 440.0 * i / 24000.0 ) );
            response.statusCode = 200;
            response.content.Clear( true );
            response.contentType = "audio/pcm";
            response.content.CopyFrom( (UInt32) ( pcm.size() * sizeof( Int16 ) ), &pcm[ 0 ] );
            return;
        }
        RespondJson( response, 404, "{\"error\":\"unknown\"}" );
    }

    CORE::CString LastModelBody( void ) { MT::CScopeMutex l( lock ); return modelBodies.empty() ? CORE::CString::Empty : modelBodies.back(); }
    UInt32 ModelCalls( void ) { MT::CScopeMutex l( lock ); return modelCalls; }
    void SetToolToCall( const CORE::CString& name ) { MT::CScopeMutex l( lock ); toolToCall = name; }
    void SetAnswer( const CORE::CString& text ) { MT::CScopeMutex l( lock ); nextAnswer = text; }
    void SetSpeechSeconds( UInt32 seconds ) { MT::CScopeMutex l( lock ); speechSeconds = seconds; }

    MT::CMutex lock;
    std::vector< CORE::CString > modelBodies;
    CORE::CString speechText;
    UInt32 modelCalls;
    UInt32 spokenTexts;
    UInt32 speechSeconds;
    CORE::CString nextAnswer;
    CORE::CString toolToCall;
};

/*-------------------------------------------------------------------------*/

/** A tool that answers with a fixed text and counts how often it was asked */
class CFakeStatusTool : public GUCEF::AGENTIC::CIAgentToolProvider
{
    public:

    CFakeStatusTool( const CORE::CString& toolName ) : calls( 0 ), name( toolName ) {}

    virtual bool ListTools( GUCEF::AGENTIC::TChatToolVector& tools, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::AGENTIC::CChatTool tool;
        tool.name = name;
        tool.description = "The state of something";
        tool.inputSchema.SetAttribute( "type", CORE::CString( "object" ) );
        tools.push_back( tool );
        return true;
    }

    virtual bool CallTool( const GUCEF::AGENTIC::CToolCall& call, const WEB::CIHttpClientCancelQuery* cancel, CORE::CString& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        result = name + " is fine";
        return true;
    }

    volatile UInt32 calls;
    CORE::CString name;
};

/*-------------------------------------------------------------------------*/

/** Gives a bot a tool source for alice; the tool stays alive as long as the settings or the bot */
CFakeStatusTool*
AddTool( SBotSettings& settings, const char* toolName, bool needsVoice, bool privateResults )
{
    CFakeStatusTool* tool = GUCEF_NEW CFakeStatusTool( toolName );
    SBotToolSource source;
    source.name = toolName;
    source.provider = GUCEF::AGENTIC::CIAgentToolProviderPtr( tool );
    source.users.push_back( "alice" );
    source.needsVoice = needsVoice;
    source.privateResults = privateResults;
    settings.toolSources.push_back( source );
    return tool;
}

/*-------------------------------------------------------------------------*/

/** A chat backend that takes calls on paper only: what the bot does about the call at the chat server is counted */
class CCountingBackend : public CFakeBackend
{
    public:

    CCountingBackend( void ) : CFakeBackend(), answered( 0 ), ended( 0 ) {}
    virtual bool SupportsCalls( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void AnswerCall( const SChatCall& call, const CORE::CString& sdp ) GUCEF_VIRTUAL_OVERRIDE { ++answered; }
    virtual void EndCall( const SChatCall& call, bool wasAnswered, const CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE { ++ended; }
    volatile UInt32 answered;
    volatile UInt32 ended;
};

/*-------------------------------------------------------------------------*/

SBotSettings
SpokenBot( const CORE::CString& llmUrl )
{
    SBotSettings bot;
    bot.nick = "jarvis";
    bot.password = "pw";
    bot.displayName = "Jarvis";
    bot.room = "jarvisroom";
    bot.llm.vendor = "llamacpp";
    bot.llm.timeoutInMs = 10000;
    bot.llm.baseUrl = llmUrl;
    bot.hearVoice = true;
    bot.voice.speak = true;
    bot.voice.callTranscript = true;
    return bot;
}

/*-------------------------------------------------------------------------*/

SSpeechSettings
FakeSpeech( const CORE::CString& url )
{
    SSpeechSettings speech;
    speech.stt.backend = "openai";
    speech.stt.baseUrl = url;
    speech.stt.model = "small";
    speech.stt.timeoutInMs = 10000;
    STtsEngineSettings tts;
    tts.name = "cluster";
    tts.engine.backend = "openai";
    tts.engine.baseUrl = url;
    tts.engine.timeoutInMs = 10000;
    speech.ttsEngines.push_back( tts );
    return speech;
}

/*-------------------------------------------------------------------------*/

SChatMessage
Typed( const CORE::CString& text )
{
    SChatMessage m;
    m.text = text;
    m.senderName = "alice";
    m.accountId = "alice";
    m.accountVerified = true;
    m.scope = CHATSCOPE_PRIVATE;
    m.replyTarget = "!dm:test.local";
    m.conversationKey = "private:alice";
    return m;
}

/*-------------------------------------------------------------------------*/

void
Pump( UInt32 durationInMs )
{
    for ( UInt32 waitedInMs=0; waitedInMs<durationInMs; waitedInMs+=20 )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        MT::ThreadDelay( 20 );
    }
}

/** Pumps until the condition holds or the time is up */
#define WAIT_FOR( condition, timeoutInMs ) \
    for ( UInt32 waitedInMs=0; waitedInMs<(timeoutInMs) && !(condition); waitedInMs+=20 ) { Pump( 20 ); }

/*-------------------------------------------------------------------------*/

/** The messages of the hub on the client side of the audio socket */
class CAudioClient : public CORE::CObserver
{
    public:

    WEB::CWebSocketClient client;
    UInt32 connects;
    UInt32 closes;
    UInt32 errors;
    UInt16 closeCode;
    std::vector< CORE::CString > texts;
    UInt32 audioBytes;
    Int32 peak;

    CAudioClient( void ) : CORE::CObserver(), client(), connects( 0 ), closes( 0 ), errors( 0 ), closeCode( 0 ), texts(), audioBytes( 0 ), peak( 0 )
    {
        SubscribeTo( &client );
    }

    virtual ~CAudioClient() GUCEF_VIRTUAL_OVERRIDE { UnsubscribeAllFromObserver(); client.Disconnect(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CHATHUBTEST::CAudioClient";
        return name;
    }

    bool Connect( UInt16 port, const CORE::CString& token, bool offerSubProtocol = true, const CORE::CString& query = CORE::CString::Empty )
    {
        WEB::CWebSocketClient::TStringVector protocols;
        if ( offerSubProtocol )
            protocols.push_back( CAudioCallServer::SubProtocol );
        WEB::CWebSocketClient::TStringMap headers;
        if ( !token.IsNULLOrEmpty() )
            headers[ "Authorization" ] = "Bearer " + token;
        return client.Connect( "ws://127.0.0.1:" + CORE::UInt32ToString( port ) + "/call" + query, protocols, headers );
    }

    void SendStart( const CORE::CString& bot, const CORE::CString& callId = CORE::CString::Empty, const CORE::CString& user = "@Alice:test.local" )
    {
        client.SendText( "{\"type\":\"start\",\"bot\":\"" + bot + "\",\"user\":\"" + user + "\",\"room\":\"!dm:test.local\",\"sampleRate\":16000" +
                         ( callId.IsNULLOrEmpty() ? CORE::CString::Empty : ",\"call\":\"" + callId + "\"" ) + "}" );
    }

    /** The number of messages of that type */
    UInt32 Count( const CORE::CString& type ) const
    {
        UInt32 count = 0;
        for ( size_t i=0; i<texts.size(); ++i )
        {
            if ( TypeOf( texts[ i ] ) == type )
                ++count;
        }
        return count;
    }

    /** The last message of that type, parsed; false when there is none */
    bool Last( const CORE::CString& type, CORE::CDataNode& message ) const
    {
        for ( size_t i=texts.size(); i>0; --i )
        {
            if ( TypeOf( texts[ i - 1 ] ) == type )
                return COM::CJsonRpcEndpoint::ParseJsonText( texts[ i - 1 ], message );
        }
        return false;
    }

    /** Whether the last "speaking" message said so */
    bool IsSpeaking( void ) const
    {
        CORE::CDataNode message;
        return Last( "speaking", message ) && message.GetAttributeValue( "active" ).AsBool( false );
    }

    CORE::CString ErrorCode( void ) const
    {
        CORE::CDataNode message;
        return Last( "error", message ) ? message.GetAttributeValue( "code" ).AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
    }

    /** Sends audio of a stream as 20 ms messages in real time, while the application pulses */
    void Feed( const std::vector< Float32 >& samples )
    {
        for ( size_t pos=0; pos+320<=samples.size(); pos+=320 )
        {
            UInt8 bytes[ 640 ];
            for ( UInt32 n=0; n<320; ++n )
            {
                const Int16 value = (Int16) ( samples[ pos + n ] * 32767.0f );
                bytes[ n * 2 ] = (UInt8) ( (UInt16) value & 0xFF );
                bytes[ n * 2 + 1 ] = (UInt8) ( (UInt16) value >> 8 );
            }
            client.SendBinary( bytes, 640 );
            Pump( 20 );
        }
    }

    /** Half a second of silence, a sentence, and a pause that ends it */
    void SaySomething( void )
    {
        std::vector< Float32 > samples;
        Add( samples, 0.5f, 0.0f );
        Add( samples, 1.5f, 0.3f );
        Add( samples, 1.5f, 0.0f );
        Feed( samples );
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( WEB::CWebSocketClient::ConnectedEvent == eventId )
        {
            ++connects;
        }
        else
        if ( WEB::CWebSocketClient::ClosedEvent == eventId )
        {
            ++closes;
            closeCode = static_cast< WEB::TWebSocketClosedEventData* >( eventData )->GetData().closeCode;
        }
        else
        if ( WEB::CWebSocketClient::ErrorEvent == eventId )
        {
            ++errors;
        }
        else
        if ( WEB::CWebSocketClient::TextMessageEvent == eventId )
        {
            texts.push_back( static_cast< WEB::TWebSocketTextMessageEventData* >( eventData )->GetData().text );
        }
        else
        if ( WEB::CWebSocketClient::BinaryMessageEvent == eventId )
        {
            const CORE::CDynamicBuffer& data = static_cast< WEB::TWebSocketBinaryMessageEventData* >( eventData )->GetData().data;
            audioBytes += data.GetDataSize();
            const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );
            for ( UInt32 n=0; n+1<data.GetDataSize(); n+=2 )
            {
                const Int32 value = abs( (Int32) (Int16) ( (UInt16) bytes[ n ] | ( (UInt16) bytes[ n + 1 ] << 8 ) ) );
                if ( value > peak )
                    peak = value;
            }
        }
    }

    private:

    static CORE::CString TypeOf( const CORE::CString& text )
    {
        CORE::CDataNode message;
        return COM::CJsonRpcEndpoint::ParseJsonText( text, message ) ? message.GetAttributeValue( "type" ).AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
    }

    static void Add( std::vector< Float32 >& samples, Float32 seconds, Float32 amplitude )
    {
        static double phase = 0.0;
        for ( UInt32 i=0; i<(UInt32) ( seconds * 16000 ); ++i )
        {
            phase += 6.283185307179586 * 220.0 / 16000;
            samples.push_back( amplitude * (Float32) sin( phase ) );
        }
    }
};

/*-------------------------------------------------------------------------*/

/** What a case needs: services, a bot and the server of the audio socket */
struct SCase
{
    CFakeServices services;
    CFakeHttpServer http;
    CCountingBackend* backend;
    CLlmBot* bot;
    CAudioCallServer* server;
    bool ready;

    SCase( const SBotSettings& tools, UInt16 port, UInt32 startTimeoutInMs = 10000, const CORE::CString::StringVector& otherScopes = CORE::CString::StringVector() )
        : services(), http( &services ), backend( GUCEF_NULL ), bot( GUCEF_NULL ), server( GUCEF_NULL ), ready( false )
    {
        if ( !http.Start() )
            return;
        SBotSettings settings = tools;
        settings.llm.baseUrl = http.GetUrl() + "/v1";
        backend = GUCEF_NEW CCountingBackend();
        bot = GUCEF_NEW CLlmBot( settings, backend, FakeSpeech( http.GetUrl() + "/v1" ), ThreadPoolName );
        if ( !bot->Start() )
            return;
        SAudioCallSettings audio;
        audio.port = port;
        audio.token = TestToken;
        audio.serverName = "test.local";
        audio.startTimeoutInMs = startTimeoutInMs;
        audio.otherScopes = otherScopes;
        server = GUCEF_NEW CAudioCallServer( audio );
        server->AddBot( bot );
        CORE::CString error;
        ready = server->Open( error );
    }

    ~SCase()
    {
        if ( GUCEF_NULL != server )
            server->Close();
        if ( GUCEF_NULL != bot )
            bot->Stop( 5000 );
        GUCEF_DELETE server;
        GUCEF_DELETE bot;
        http.Stop();
    }
};

/** A speaker embedder with no engine: answers the scripted voices in order, one per utterance */
class CScriptedEmbedder : public GUCEF::SPEECH::CISpeakerEmbedderBackend
{
    public:

    CScriptedEmbedder( void ) : m_lock(), m_script(), m_name( "scripted" ) {}

    /** who: 0 the enrolled person, 1 somebody else */
    static GUCEF::SPEECH::TSpeakerEmbedding Voice( UInt32 who, UInt32 variant )
    {
        GUCEF::SPEECH::TSpeakerEmbedding v( 8, 0.0f );
        v[ who ] = 1.0f;
        v[ 2 + variant % 5 ] += 0.3f;
        GUCEF::SPEECH::CSpeakerVerifier::Normalise( v );
        return v;
    }

    void Expect( UInt32 who, UInt32 variant, UInt32 speechMs )
    {
        MT::CScopeMutex scope( m_lock );
        GUCEF::SPEECH::CSpeakerEmbeddingResult result;
        result.embedding = Voice( who, variant );
        result.modelId = "scripted-model";
        result.speechMs = speechMs;
        m_script.push_back( result );
    }

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }
    virtual bool Configure( const GUCEF::SPEECH::CSpeechEngineSettings&, CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void GetCapabilities( GUCEF::SPEECH::CSpeakerEmbedderCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE { capabilities.dimension = 8; capabilities.modelId = "scripted-model"; }
    virtual bool Probe( GUCEF::SPEECH::CSpeechEngineStatus& ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool Embed( const GUCEF::SPEECH::CSpeakerEmbeddingRequest&, const GUCEF::SPEECH::TSpeechCancelTokenPtr&, GUCEF::SPEECH::CSpeakerEmbeddingResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( m_lock );
        if ( m_script.empty() )
            return result.Fail( GUCEF::SPEECH::SPEECHERROR_ENGINE, "nothing scripted" );
        result = m_script.front();
        m_script.erase( m_script.begin() );
        return true;
    }

    private:

    MT::CMutex m_lock;
    std::vector< GUCEF::SPEECH::CSpeakerEmbeddingResult > m_script;
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

bool
PrepareEnvironment( void )
{
    if ( !EnsureJsonCodec() || !EnsureSpeechPlugins() )
        return false;
    CORE::CCoreGlobal::Instance();
    WEB::CWebGlobal::Instance();
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
    if ( pool.IsNULL() )
        return false;
    pool->SetDesiredMinNrOfWorkerThreads( 4 );
    pool->SetDesiredMaxTotalNrOfThreads( 4 );
    return true;
}

/** A call, started and connected: the greeting is on its way */
bool
StartAudioCall( CAudioClient& client, UInt16 port )
{
    if ( !client.Connect( port, TestToken ) )
        return false;
    WAIT_FOR( 1 == client.connects, 5000 );
    if ( 1 != client.connects )
        return false;
    client.SendStart( "JARVIS" );
    WAIT_FOR( client.Count( "started" ) > 0, 5000 );
    return client.Count( "started" ) > 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubAudioCallTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubAudioCall" );

    GUCEF_TESTFW_LONG_TESTCASE( "Test: a call over the audio socket is a call of the bot: the greeting is heard, an utterance is transcribed, answered with the tools of the account, spoken back, written in the chat and remembered with what is typed" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            SBotSettings tools = SpokenBot( CORE::CString::Empty );
            CFakeStatusTool* buildTool = AddTool( tools, "build_status", false, false );
            SCase c( tools, 39895 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );

            CAudioClient client;
            ASSERT_TRUE( StartAudioCall( client, 39895 ) );
            CORE::CDataNode started;
            ASSERT_TRUE( client.Last( "started", started ) );
            ASSERT_TRUE( started.GetAttributeValue( "sampleRate" ).AsUInt32( 0 ) == 16000 );
            ASSERT_TRUE( started.GetAttributeValue( "format" ).AsString( CORE::CString::Empty, true ) == "pcm_s16le" );
            ASSERT_TRUE( 1 == c.server->GetSessionCount() );
            ASSERT_TRUE( c.bot->IsAudioCallOpen( started.GetAttributeValue( "call" ).AsString( CORE::CString::Empty, true ) ) );

            // the greeting: one second of speech at 16 kHz, in real time, announced
            WAIT_FOR( client.audioBytes >= 30000, 15000 );
            Pump( 500 );
            ASSERT_TRUE( client.audioBytes >= 28000 && client.audioBytes <= 40000 );
            ASSERT_TRUE( client.peak > 3000 );
            ASSERT_TRUE( client.Count( "speaking" ) >= 2 && !client.IsSpeaking() );
            ASSERT_TRUE( c.backend->GetReplyCount() >= 1 && Contains( c.backend->GetReplies()[ 0 ].text, "I'm listening" ) );
            ASSERT_TRUE( "!dm:test.local" == c.backend->GetReplies()[ 0 ].target );
            const UInt32 greetingBytes = client.audioBytes;

            // an utterance: the model looks something up first
            c.services.SetToolToCall( "build_status" );
            client.SaySomething();
            WAIT_FOR( c.backend->GetReplyCount() >= 3, 15000 );
            Pump( 2500 );
            const std::vector< CFakeBackend::SReply > replies = c.backend->GetReplies();
            ASSERT_TRUE( replies.size() >= 3 );
            if ( replies.size() >= 3 )
            {
                ASSERT_TRUE( replies[ 1 ].text == "I heard: what is the weather" && "!dm:test.local" == replies[ 1 ].target && CHATSCOPE_PRIVATE == replies[ 1 ].scope );
                ASSERT_TRUE( Contains( replies[ 2 ].text, "answer" ) );
            }
            ASSERT_TRUE( 1 == buildTool->calls );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "phone call with alice" ) && Contains( c.services.LastModelBody(), "tool_call_id" ) );
            ASSERT_TRUE( client.audioBytes >= greetingBytes + 28000 );

            // the chat goes on where the call was: one memory
            c.services.SetToolToCall( CORE::CString::Empty );
            c.backend->sink->OnChatMessage( Typed( "and tomorrow?" ) );
            WAIT_FOR( c.backend->GetReplyCount() >= 4, 15000 );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "what is the weather" ) && Contains( c.services.LastModelBody(), "and tomorrow?" ) );

            // the bot does nothing about this call at the chat server; the caller ends it
            client.client.SendText( "{\"type\":\"end\"}" );
            WAIT_FOR( 0 == c.server->GetSessionCount(), 5000 );
            ASSERT_TRUE( 0 == c.server->GetSessionCount() );
            ASSERT_FALSE( c.bot->IsAudioCallOpen( started.GetAttributeValue( "call" ).AsString( CORE::CString::Empty, true ) ) );
            WAIT_FOR( client.closes > 0, 3000 );
            ASSERT_TRUE( 1 == client.closes );
            ASSERT_TRUE( 0 == c.backend->answered && 0 == c.backend->ended );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: !stop typed in the chat and an interrupt of the client both cut the speech of a call off; closing the socket ends the call" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            SCase c( SpokenBot( CORE::CString::Empty ), 39896 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );
            c.services.SetSpeechSeconds( 6 );

            CAudioClient client;
            ASSERT_TRUE( StartAudioCall( client, 39896 ) );

            // !stop while the greeting is spoken
            WAIT_FOR( client.audioBytes >= 8000, 15000 );
            ASSERT_TRUE( client.audioBytes >= 8000 && client.IsSpeaking() );
            c.backend->sink->OnChatMessage( Typed( "!stop" ) );
            WAIT_FOR( !client.IsSpeaking(), 3000 );
            ASSERT_FALSE( client.IsSpeaking() );
            Pump( 100 );
            UInt32 frozen = client.audioBytes;
            Pump( 600 );
            ASSERT_TRUE( client.audioBytes == frozen );
            bool said = false;
            for ( size_t i=0; i<c.backend->GetReplies().size(); ++i )
                said = said || "Okay." == c.backend->GetReplies()[ i ].text;
            ASSERT_TRUE( said );

            // an answer that is spoken is cut off by the interrupt of the client
            c.services.SetAnswer( "It is mild today. Take a coat for the evening." );
            client.SaySomething();
            WAIT_FOR( client.IsSpeaking(), 15000 );
            ASSERT_TRUE( client.IsSpeaking() );
            const UInt32 before = client.audioBytes;
            Pump( 600 );
            ASSERT_TRUE( client.audioBytes > before );
            client.client.SendText( "{\"type\":\"interrupt\"}" );
            WAIT_FOR( !client.IsSpeaking(), 3000 );
            ASSERT_FALSE( client.IsSpeaking() );
            Pump( 100 );
            frozen = client.audioBytes;
            Pump( 600 );
            ASSERT_TRUE( client.audioBytes == frozen );

            // the memory has the answer as it was written, not the piece that was heard; the next question tells once that it was cut
            const CORE::CString note( "They spoke over your last answer." );
            const UInt32 calls = c.services.ModelCalls();
            c.services.SetSpeechSeconds( 1 );
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls, 15000 );
            ASSERT_TRUE( c.services.ModelCalls() == calls + 1 );
            CORE::CString body = c.services.LastModelBody();
            ASSERT_TRUE( body.HasSubstr( "\"It is mild today. Take a coat for the evening.\"" ) >= 0 );
            ASSERT_TRUE( body.HasSubstr( note ) >= 0 && body.HasSubstr( "(interrupted)" ) < 0 );
            WAIT_FOR( client.IsSpeaking(), 15000 );
            WAIT_FOR( !client.IsSpeaking(), 15000 );
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls + 1, 15000 );
            ASSERT_TRUE( c.services.ModelCalls() == calls + 2 );
            body = c.services.LastModelBody();
            ASSERT_TRUE( body.HasSubstr( "\"It is mild today. Take a coat for the evening.\"" ) >= 0 && body.HasSubstr( note ) < 0 );

            // the socket closes: the call is over
            client.client.Close();
            WAIT_FOR( 0 == c.server->GetSessionCount(), 5000 );
            ASSERT_TRUE( 0 == c.server->GetSessionCount() );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the audio socket refuses a client without the token, with another token, with the token in the query or without the sub protocol" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            SCase c( SpokenBot( CORE::CString::Empty ), 39897 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );

            {
                CAudioClient client;
                client.Connect( 39897, CORE::CString::Empty );
                WAIT_FOR( client.errors + client.closes > 0, 3000 );
                ASSERT_TRUE( 0 == client.connects && client.errors + client.closes > 0 );
            }
            {
                CAudioClient client;
                client.Connect( 39897, "audio-call-test-token-9999999999" );
                WAIT_FOR( client.errors + client.closes > 0, 3000 );
                ASSERT_TRUE( 0 == client.connects && client.errors + client.closes > 0 );
            }
            {
                CAudioClient client;
                client.Connect( 39897, CORE::CString::Empty, true, CORE::CString( "?access_token=" ) + TestToken );
                WAIT_FOR( client.errors + client.closes > 0, 3000 );
                ASSERT_TRUE( 0 == client.connects && client.errors + client.closes > 0 );
            }
            {
                CAudioClient client;
                client.Connect( 39897, TestToken, false );
                WAIT_FOR( client.errors + client.closes > 0, 3000 );
                ASSERT_TRUE( 0 == client.connects && client.errors + client.closes > 0 );
            }
            ASSERT_TRUE( 0 == c.server->GetSessionCount() );

            // and the right one is let in
            CAudioClient good;
            ASSERT_TRUE( good.Connect( 39897, TestToken ) );
            WAIT_FOR( 1 == good.connects, 5000 );
            ASSERT_TRUE( 1 == good.connects );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the audio socket answers what a client does wrong: an unknown bot, audio before the start, no start at all, a call too many" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            SCase c( SpokenBot( CORE::CString::Empty ), 39898, 600 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );

            {
                CAudioClient client;
                ASSERT_TRUE( client.Connect( 39898, TestToken ) );
                WAIT_FOR( 1 == client.connects, 5000 );
                client.SendStart( "nobody" );
                WAIT_FOR( client.closes > 0, 3000 );
                ASSERT_TRUE( "unknown_bot" == client.ErrorCode() && 1 == client.closes );
            }
            {
                CAudioClient client;
                ASSERT_TRUE( client.Connect( 39898, TestToken ) );
                WAIT_FOR( 1 == client.connects, 5000 );
                UInt8 bytes[ 640 ];
                memset( bytes, 0, sizeof( bytes ) );
                client.client.SendBinary( bytes, sizeof( bytes ) );
                WAIT_FOR( client.closes > 0, 3000 );
                ASSERT_TRUE( "not_started" == client.ErrorCode() && 1 == client.closes );
            }
            {
                CAudioClient client;
                ASSERT_TRUE( client.Connect( 39898, TestToken ) );
                WAIT_FOR( client.closes > 0, 4000 );
                ASSERT_TRUE( "start_timeout" == client.ErrorCode() && 1 == client.closes );
            }
            {
                // the bot takes two calls at a time
                CAudioClient first, second, third;
                ASSERT_TRUE( StartAudioCall( first, 39898 ) );
                ASSERT_TRUE( first.client.SendText( "{\"type\":\"nonsense\"}" ) );
                CORE::CString secondId = "two";
                ASSERT_TRUE( second.Connect( 39898, TestToken ) );
                WAIT_FOR( 1 == second.connects, 5000 );
                second.SendStart( "jarvis", secondId );
                WAIT_FOR( second.Count( "started" ) > 0, 5000 );
                ASSERT_TRUE( second.Count( "started" ) > 0 );
                ASSERT_TRUE( third.Connect( 39898, TestToken ) );
                WAIT_FOR( 1 == third.connects, 5000 );
                third.SendStart( "jarvis" );
                WAIT_FOR( third.closes > 0, 3000 );
                ASSERT_TRUE( "cannot_take_call" == third.ErrorCode() && 1 == third.closes );
                ASSERT_TRUE( "unknown_type" == first.ErrorCode() );
                ASSERT_TRUE( 2 == c.server->GetSessionCount() );
            }
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the audio socket of the backend with the empty scope refuses a call of an account that looks like one of another backend" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            CORE::CString::StringVector otherScopes;
            otherScopes.push_back( "irc" );
            SCase c( SpokenBot( CORE::CString::Empty ), 39901, 10000, otherScopes );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );
            {
                // @irc/dinand:test.local would be the account irc/dinand: one of the irc backend to the rest of the hub
                CAudioClient client;
                ASSERT_TRUE( client.Connect( 39901, TestToken ) );
                WAIT_FOR( 1 == client.connects, 5000 );
                client.SendStart( "jarvis", CORE::CString::Empty, "@IRC/dinand:test.local" );
                WAIT_FOR( client.closes > 0, 3000 );
                ASSERT_TRUE( "bad_user" == client.ErrorCode() && 1 == client.closes );
                ASSERT_TRUE( 0 == client.Count( "started" ) );
            }
            {
                // an account of its own still calls
                CAudioClient client;
                ASSERT_TRUE( client.Connect( 39901, TestToken ) );
                WAIT_FOR( 1 == client.connects, 5000 );
                client.SendStart( "jarvis", CORE::CString::Empty, "@ircfan:test.local" );
                WAIT_FOR( client.Count( "started" ) > 0, 5000 );
                ASSERT_TRUE( client.Count( "started" ) > 0 );
            }
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: the rules of the tools hold in a call over the audio socket: needsVoice stays closed until a speaker is verified and typed text never opens it; privateResults keeps the answer out of the chat and the memory" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            SBotSettings tools = SpokenBot( CORE::CString::Empty );
            AddTool( tools, "build_status", false, false );
            AddTool( tools, "vault_status", true, false );
            AddTool( tools, "secret_status", false, true );
            SCase c( tools, 39899 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );

            CAudioClient client;
            ASSERT_TRUE( StartAudioCall( client, 39899 ) );
            WAIT_FOR( c.backend->GetReplyCount() >= 1, 15000 );
            Pump( 1500 );

            // a spoken turn: the plain tool is there, the one that needs a verified voice is not, and neither is it for typed text
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() >= 1, 15000 );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "\"build_status\"" ) );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );
            c.backend->sink->OnChatMessage( Typed( "typed words" ) );
            WAIT_FOR( c.services.ModelCalls() >= 2 && Contains( c.services.LastModelBody(), "typed words" ), 15000 );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 500 );

            // a verified speaker: the next spoken turn gets it, the next typed one still does not
            c.bot->NoteVoiceVerified( "alice" );
            const UInt32 calls = c.services.ModelCalls();
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls, 15000 );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );
            const UInt32 typedCalls = c.services.ModelCalls();
            c.backend->sink->OnChatMessage( Typed( "more typed words" ) );
            WAIT_FOR( c.services.ModelCalls() > typedCalls && Contains( c.services.LastModelBody(), "more typed words" ), 15000 );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 500 );

            // privateResults: the answer of a turn that used the tool is spoken, not written, and not remembered
            c.services.SetToolToCall( "secret_status" );
            c.services.SetAnswer( "zebra" );
            const UInt32 repliesBefore = c.backend->GetReplyCount();
            client.SaySomething();
            WAIT_FOR( c.services.LastModelBody().IsNULLOrEmpty() ? false : Contains( c.services.LastModelBody(), "tool_call_id" ), 15000 );
            Pump( 3500 );
            std::vector< CFakeBackend::SReply > replies = c.backend->GetReplies();
            for ( size_t i=repliesBefore; i<replies.size(); ++i )
                ASSERT_FALSE( Contains( replies[ i ].text, "zebra" ) );
            c.services.SetToolToCall( CORE::CString::Empty );
            c.services.SetAnswer( "fine" );
            const UInt32 lastCalls = c.services.ModelCalls();
            c.backend->sink->OnChatMessage( Typed( "what did you say?" ) );
            WAIT_FOR( c.services.ModelCalls() > lastCalls && Contains( c.services.LastModelBody(), "what did you say?" ), 15000 );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "zebra" ) );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), CLlmBot::PrivateAnswerPlaceholder() ) );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: a call is scored per utterance: the enrolled voice gets a source that needs voice, another voice takes it away again, and what is said while a voice is enrolled never reaches the model" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !PrepareEnvironment(), "the JSON codec or speech plugins are not next to the test application" );
            CScriptedEmbedder* embedder = GUCEF_NEW CScriptedEmbedder();
            GUCEF::SPEECH::CSpeakerVerifierSettings verifierSettings;
            GUCEF::SPEECH::CSpeakerVerifier verifier( verifierSettings );
            std::vector< GUCEF::SPEECH::CSpeakerEmbeddingResult > samples;
            for ( UInt32 i=0; i<5; ++i )
            {
                GUCEF::SPEECH::CSpeakerEmbeddingResult sample;
                sample.embedding = CScriptedEmbedder::Voice( 0, i );
                sample.modelId = "scripted-model";
                sample.speechMs = 4000;
                samples.push_back( sample );
            }
            GUCEF::SPEECH::CVoiceprint voiceprint;
            CORE::CString reason;
            ASSERT_TRUE( verifier.Enrol( "alice", samples, 1700000000, voiceprint, reason ) );
            GUCEF::SPEECH::TVoiceprintStorePtr store( GUCEF_NEW GUCEF::SPEECH::CMemoryVoiceprintStore() );
            ASSERT_TRUE( store->Store( voiceprint ) );
            TEnrolmentWindowsPtr windows( GUCEF_NEW CMemoryEnrolmentWindows() );
            TSpeakerGatePtr gate( GUCEF_NEW CSpeakerGate( GUCEF::SPEECH::CISpeakerEmbedderBackendPtr( GUCEF::CORE::CTSharedPtr< GUCEF::SPEECH::CISpeakerEmbedderBackend, GUCEF::MT::CMutex >( embedder ) ),
                                                          verifierSettings, store, windows, 6 ) );

            SBotSettings tools = SpokenBot( CORE::CString::Empty );
            AddTool( tools, "vault_status", true, false );
            tools.speaker = gate;
            SCase c( tools, 39900 );
            GUCEF_TESTFW_SKIP_IF( !c.ready, "the audio socket cannot open: the SHA-1 codec plugin is not next to the test application or the port is taken" );
            CAudioClient client;
            ASSERT_TRUE( StartAudioCall( client, 39900 ) );
            WAIT_FOR( c.backend->GetReplyCount() >= 1, 15000 );
            Pump( 1500 );

            // the enrolled voice, on enough speech: the source is offered
            embedder->Expect( 0, 5, 8000 );
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() >= 1, 15000 );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );
            // somebody else: it is not, at once
            embedder->Expect( 1, 0, 8000 );
            UInt32 calls = c.services.ModelCalls();
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls, 15000 );
            ASSERT_TRUE( c.services.ModelCalls() > calls );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );
            // the person again: back
            embedder->Expect( 0, 6, 8000 );
            calls = c.services.ModelCalls();
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls, 15000 );
            ASSERT_TRUE( c.services.ModelCalls() > calls );
            ASSERT_TRUE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );
            // an engine that fails: no pass
            calls = c.services.ModelCalls();
            client.SaySomething();
            WAIT_FOR( c.services.ModelCalls() > calls, 15000 );
            ASSERT_TRUE( c.services.ModelCalls() > calls );
            ASSERT_FALSE( Contains( c.services.LastModelBody(), "\"vault_status\"" ) );
            Pump( 3000 );

            // an open window: the turns are the enrolment, the model is not asked and the conversation does not hold them
            ASSERT_TRUE( windows->Open( "alice", 4102444800ULL ) );
            embedder->Expect( 0, 1, 4000 );
            embedder->Expect( 0, 2, 4000 );
            calls = c.services.ModelCalls();
            const UInt32 repliesBefore = c.backend->GetReplyCount();
            client.SaySomething();
            WAIT_FOR( c.backend->GetReplyCount() >= repliesBefore + 2, 15000 );
            Pump( 3000 );
            client.SaySomething();
            WAIT_FOR( c.backend->GetReplyCount() >= repliesBefore + 4, 15000 );
            Pump( 3000 );
            ASSERT_TRUE( calls == c.services.ModelCalls() );
            bool asked = false, thanked = false;
            const std::vector< CFakeBackend::SReply > replies = c.backend->GetReplies();
            for ( size_t i=repliesBefore; i<replies.size(); ++i )
            {
                asked = asked || Contains( replies[ i ].text, "ready to learn your voice" );
                thanked = thanked || Contains( replies[ i ].text, "1 of 6" );
            }
            ASSERT_TRUE( asked && thanked );
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/
