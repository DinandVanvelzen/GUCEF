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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECREGISTRY_H
#include "gucefAUDIO_CVoiceCodecRegistry.h"
#define GUCEF_AUDIO_CVOICECODECREGISTRY_H
#endif /* GUCEF_AUDIO_CVOICECODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CVOICEENCODER_H
#include "gucefAUDIO_CVoiceEncoder.h"
#define GUCEF_AUDIO_CVOICEENCODER_H
#endif /* GUCEF_AUDIO_CVOICEENCODER_H ? */

#ifndef GUCEF_WEB_CWEBRTCENDPOINT_H
#include "gucefWEB_CWebRtcEndpoint.h"
#define GUCEF_WEB_CWEBRTCENDPOINT_H
#endif /* GUCEF_WEB_CWEBRTCENDPOINT_H ? */

#ifndef GUCEF_WEB_CSTUNMESSAGE_H
#include "gucefWEB_CStunMessage.h"
#define GUCEF_WEB_CSTUNMESSAGE_H
#endif /* GUCEF_WEB_CSTUNMESSAGE_H ? */

#include "gucefChatHub_SpeechToText.h"
#include "gucefChatHub_CUtteranceCollector.h"
#include "gucefChatHub_LlmBot.h"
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

static const char* ThreadPoolName = "gucefChatHubVoiceTest";

/**
 *  A model API (POST /v1/chat/completions, OpenAI style) and a speech to text service (POST /v1/audio/transcriptions),
 *  both on one server. The model answers "answer <n>"; the service hears "what is the weather" unless told otherwise.
 */
class CFakeServices : public IFakeHttpHandler
{
    public:

    CFakeServices( void ) : lock(), modelBodies(), speechBodies(), speechStatus( 200 ), speechText( " what is the weather " ), modelCalls( 0 ) {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex l( lock );
        if ( Contains( request.requestUri, "/v1/chat/completions" ) )
        {
            ++modelCalls;
            modelBodies.push_back( BodyOf( request ) );
            RespondJson( response, 200, "{\"model\":\"fake-model\",\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"answer " +
                         CORE::UInt32ToString( modelCalls ) + "\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}" );
            return;
        }
        if ( Contains( request.requestUri, "/v1/audio/transcriptions" ) )
        {
            speechBodies.push_back( BodyOf( request ) );
            if ( 200 != speechStatus )
            {
                RespondJson( response, speechStatus, "{\"detail\":\"the model is not loaded\"}" );
                return;
            }
            RespondJson( response, 200, "{\"text\":\"" + speechText + "\",\"language\":\"en\"}" );
            return;
        }
        RespondJson( response, 404, "{\"error\":\"unknown\"}" );
    }

    CORE::CString LastModelBody( void ) { MT::CScopeMutex l( lock ); return modelBodies.empty() ? CORE::CString::Empty : modelBodies.back(); }
    CORE::CString LastSpeechBody( void ) { MT::CScopeMutex l( lock ); return speechBodies.empty() ? CORE::CString::Empty : speechBodies.back(); }
    UInt32 SpeechCalls( void ) { MT::CScopeMutex l( lock ); return (UInt32) speechBodies.size(); }
    void SetSpeech( int status, const CORE::CString& text ) { MT::CScopeMutex l( lock ); speechStatus = status; speechText = text; }

    MT::CMutex lock;
    std::vector< CORE::CString > modelBodies;
    std::vector< CORE::CString > speechBodies;
    int speechStatus;
    CORE::CString speechText;
    UInt32 modelCalls;
};

/*-------------------------------------------------------------------------*/

/** Collects the utterances */
class CCollectingUtterances : public IUtteranceSink
{
    public:

    CCollectingUtterances( void ) : durations(), files() {}

    virtual void OnUtterance( const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs ) GUCEF_VIRTUAL_OVERRIDE
    {
        durations.push_back( durationInMs );
        CORE::CDynamicBuffer copy;
        copy.CopyFrom( wavFile, 0 );
        files.push_back( copy );
    }

    std::vector< UInt32 > durations;
    std::vector< CORE::CDynamicBuffer > files;
};

/*-------------------------------------------------------------------------*/

/** A stream of mono audio: silence with a little noise, and sine tones, as 'seconds' long pieces */
class CTestStream
{
    public:

    CTestStream( UInt32 rate ) : m_rate( rate ), m_samples(), m_phase( 0.0 ), m_noise( 12345 ) {}

    void Silence( Float32 seconds ) { Add( seconds, 0.0f ); }
    void Tone( Float32 seconds ) { Add( seconds, 0.3f ); }

    const std::vector< Float32 >& Samples( void ) const { return m_samples; }

    private:

    void Add( Float32 seconds, Float32 amplitude )
    {
        const UInt32 count = (UInt32) ( seconds * m_rate );
        for ( UInt32 i=0; i<count; ++i )
        {
            m_noise = m_noise * 1103515245u + 12345u;
            const Float32 noise = ( (Float32) ( ( m_noise >> 16 ) & 0x7FFF ) / 32768.0f - 0.5f ) * 0.0002f;
            m_phase += 6.283185307179586 * 220.0 / m_rate;
            m_samples.push_back( amplitude * (Float32) sin( m_phase ) + noise );
        }
    }

    UInt32 m_rate;
    std::vector< Float32 > m_samples;
    double m_phase;
    UInt32 m_noise;
};

/*-------------------------------------------------------------------------*/

UInt32
ReadLE( const CORE::CDynamicBuffer& file, UInt32 offset, int bytes )
{
    UInt32 value = 0;
    const unsigned char* data = (const unsigned char*) file.GetConstBufferPtr();
    for ( int i=0; i<bytes; ++i )
        value |= (UInt32) data[ offset + i ] << ( 8 * i );
    return value;
}


/*-------------------------------------------------------------------------*/

/** A backend that takes calls: remembers the answer and what was ended */
class CFakeCallBackend : public CFakeBackend
{
    public:

    CFakeCallBackend( void ) : CFakeBackend(), answerSdp(), answered( 0 ), ended( 0 ), endedAnswered( false ), endReason() {}

    virtual bool SupportsCalls( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual void AnswerCall( const SChatCall& call, const CORE::CString& sdp ) GUCEF_VIRTUAL_OVERRIDE
    {
        answerSdp = sdp;
        ++answered;
    }

    virtual void EndCall( const SChatCall& call, bool wasAnswered, const CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++ended;
        endedAnswered = wasAnswered;
        endReason = reason;
    }

    CORE::CString answerSdp;
    UInt32 answered;
    UInt32 ended;
    bool endedAnswered;
    CORE::CString endReason;
};

/*-------------------------------------------------------------------------*/

/**
 *  A stand in for the Matrix client of a person who calls: offers a call, does the connectivity checks, answers the
 *  DTLS handshake as the server and sends the speech as Opus in SRTP, over a real UDP socket
 */
class CTestCaller : public CORE::CObservingNotifier
{
    public:

    COMCORE::CUDPSocket socket;
    WEB::CWebRtcDtlsContext* dtlsContext;
    WEB::CWebRtcDtlsTransport* dtls;
    WEB::CSrtpContext sending;
    WEB::CSrtpContext receiving;
    CORE::CString answerUfrag;
    CORE::CString answerPwd;
    COMCORE::CIPv4Address endpoint;
    UInt32 checksAnswered;
    bool established;
    UInt16 sequence;
    UInt32 timestamp;
    UInt16 endpointPort;
    UInt16 callerPort;

    CTestCaller( const COMCORE::COpenSslTlsProvider& provider, UInt16 endpointPort_, UInt16 callerPort_ )
        : CORE::CObservingNotifier()
        , socket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false )
        , dtlsContext( GUCEF_NULL ), dtls( GUCEF_NULL ), sending(), receiving()
        , endpoint( "127.0.0.1", endpointPort_ )
        , checksAnswered( 0 ), established( false ), sequence( 500 ), timestamp( 96000 )
        , endpointPort( endpointPort_ ), callerPort( callerPort_ )
    {
        CORE::CString error;
        dtlsContext = WEB::CWebRtcDtlsContext::Create( provider, error );
        SubscribeTo( &socket );
    }

    virtual ~CTestCaller()
    {
        GUCEF_DELETE dtls;
        GUCEF_DELETE dtlsContext;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CTestCaller";
        return name;
    }

    bool Open( void ) { return GUCEF_NULL != dtlsContext && socket.Open( callerPort ); }

    CORE::CString BuildOffer( void ) const
    {
        CORE::CString sdp = "v=0\r\no=- 4611731400430051336 2 IN IP4 127.0.0.1\r\ns=-\r\nt=0 0\r\na=group:BUNDLE 0\r\na=msid-semantic: WMS\r\n";
        sdp += "m=audio 9 UDP/TLS/RTP/SAVPF 111 63\r\nc=IN IP4 0.0.0.0\r\na=ice-ufrag:call\r\na=ice-pwd:callpasswordcallpassword\r\n";
        sdp += "a=fingerprint:sha-256 " + dtlsContext->GetFingerprint() + "\r\na=setup:actpass\r\na=mid:0\r\na=sendrecv\r\na=rtcp-mux\r\na=rtpmap:111 opus/48000/2\r\n";
        return sdp;
    }

    bool ApplyAnswer( const CORE::CString& answer )
    {
        WEB::SWebRtcSdp sdp;
        if ( !WEB::CWebRtcSdp::Parse( answer, sdp ) || sdp.media.empty() )
            return false;
        answerUfrag = sdp.EffectiveUfrag( sdp.media[ 0 ] );
        answerPwd = sdp.EffectivePwd( sdp.media[ 0 ] );
        dtls = GUCEF_NEW WEB::CWebRtcDtlsTransport( *dtlsContext, false );
        dtls->SetExpectedRemoteFingerprint( sdp.EffectiveFingerprint( sdp.media[ 0 ] ) );
        return dtls->Start();
    }

    void SendCheck( void )
    {
        UInt8 tid[ 12 ];
        for ( int i=0; i<12; ++i )
            tid[ i ] = (UInt8) ( 50 + i );
        UInt8 out[ 256 ];
        UInt32 n = WEB::CStunMessage::BuildBindingRequest( tid, answerUfrag + ":call", answerPwd, 1845501695, true, out, sizeof( out ) );
        socket.SendPacketTo( endpoint, out, (UInt16) n );
    }

    /** Sends 20 ms frames of the stream as Opus */
    bool SendSpeech( const std::vector< Float32 >& samples48k )
    {
        AUDIO::CVoiceCodecConfig config;
        config.SetCodec( "opus" );
        config.SetSampleRate( 48000 );
        config.SetChannels( 1 );
        config.SetFrameDurationInUs( 20000 );
        AUDIO::TVoiceEncoderPtr encoder;
        if ( !AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().CreateEncoder( config, encoder ) || encoder.IsNULL() )
            return false;
        const UInt32 frame = encoder->GetFrameSizeInFrames();
        for ( size_t pos=0; pos+frame<=samples48k.size(); pos+=frame )
        {
            UInt8 packet[ 1500 ];
            memset( packet, 0, 12 );
            packet[ 0 ] = 0x80;
            packet[ 1 ] = 111;
            packet[ 2 ] = (UInt8) ( sequence >> 8 ); packet[ 3 ] = (UInt8) sequence;
            packet[ 4 ] = (UInt8) ( timestamp >> 24 ); packet[ 5 ] = (UInt8) ( timestamp >> 16 ); packet[ 6 ] = (UInt8) ( timestamp >> 8 ); packet[ 7 ] = (UInt8) timestamp;
            packet[ 11 ] = 77;
            Int32 n = encoder->Encode( &samples48k[ pos ], packet + 12, 1200 );
            if ( n <= 0 )
                return false;
            UInt32 size = 12 + (UInt32) n;
            if ( !sending.Protect( packet, size ) )
                return false;
            socket.SendPacketTo( endpoint, packet, (UInt16) size );
            ++sequence;
            timestamp += frame;
            // the packets of a short stretch go out together, the pulse generator lets the receiver keep up
            if ( 0 == ( sequence % 10 ) )
                CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        }
        return true;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( notifier != &socket || COMCORE::CUDPSocket::UDPPacketsRecievedEvent != eventId || GUCEF_NULL == eventData )
            return;
        const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
        for ( UInt32 i=0; i<data.packetsReceived; ++i )
        {
            const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
            const UInt8* bytes = (const UInt8*) buffer.GetConstBufferPtr();
            const UInt32 size = buffer.GetDataSize();
            if ( size < 2 )
                continue;
            if ( bytes[ 0 ] <= 3 )
            {
                WEB::CStunMessage response;
                if ( response.Read( bytes, size ) && WEB::CStunMessage::BindingSuccessResponse == response.GetType() && response.HasValidIntegrity( answerPwd ) )
                    ++checksAnswered;
            }
            else
            if ( bytes[ 0 ] >= 20 && bytes[ 0 ] <= 63 && GUCEF_NULL != dtls )
            {
                dtls->FeedDatagram( bytes, size );
                GUCEF::vector< GUCEF::vector< UInt8 > > datagrams;
                dtls->TakeDatagrams( datagrams );
                for ( size_t d=0; d<datagrams.size(); ++d )
                    socket.SendPacketTo( endpoint, &datagrams[ d ][ 0 ], (UInt16) datagrams[ d ].size() );
                if ( !established && dtls->IsEstablished() )
                    established = dtls->GetSrtpContexts( sending, receiving );
            }
        }
    }
};

/*-------------------------------------------------------------------------*/

SBotSettings
VoiceBot( bool hearVoice )
{
    SBotSettings bot;
    bot.nick = "bot";
    bot.password = "pw";
    bot.displayName = "Bot";
    bot.room = "botroom";
    bot.llm.vendor = "llamacpp";
    bot.llm.timeoutInMs = 10000;
    bot.hearVoice = hearVoice;
    return bot;
}

/*-------------------------------------------------------------------------*/

SChatMessage
Typed( const CORE::CString& who, EChatScope scope, const CORE::CString& text )
{
    SChatMessage m;
    m.text = text;
    m.senderName = who;
    m.accountId = who;
    m.scope = scope;
    m.replyTarget = CHATSCOPE_PRIVATE == scope ? CORE::CString( "!dm" ) : CORE::CString( "!room" );
    m.conversationKey = CHATSCOPE_PRIVATE == scope ? "private:" + who : CORE::CString( "!room" );
    m.roomName = CHATSCOPE_PRIVATE == scope ? CORE::CString::Empty : CORE::CString( "#botroom" );
    return m;
}

/*-------------------------------------------------------------------------*/

SChatMessage
Spoken( const CORE::CString& who, EChatScope scope )
{
    SChatMessage m = Typed( who, scope, CORE::CString::Empty );
    m.hasAudio = true;
    m.audio.source = "mxc://test.local/voice1";
    m.audio.mimeType = "audio/ogg";
    m.audio.fileName = "voice.ogg";
    return m;
}

/*-------------------------------------------------------------------------*/

bool
WaitForReplies( CFakeBackend* backend, UInt32 count, UInt32 timeoutInMs )
{
    UInt32 waitedInMs = 0;
    while ( waitedInMs < timeoutInMs )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        if ( backend->GetReplyCount() >= count )
            return true;
        MT::ThreadDelay( 25 );
        waitedInMs += 25;
    }
    return backend->GetReplyCount() >= count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubVoiceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubVoice" );

    GUCEF_TESTFW_TESTCASE( "Test: a multipart body holds the text fields and the file with the boundaries around them" )
        try
        {
            CORE::CString::StringMap fields;
            fields[ "model" ] = "whisper-small";
            fields[ "language" ] = "nl";
            CORE::CDynamicBuffer file;
            file.Append( "AB\0CD", 5 );
            CORE::CDynamicBuffer body;
            BuildMultipartBody( fields, "file", "voice \"1\".ogg", "audio/ogg", file, "XYZ", body );
            const CORE::CString text( std::string( (const char*) body.GetConstBufferPtr(), body.GetDataSize() ) );
            ASSERT_TRUE( Contains( text, "--XYZ\r\nContent-Disposition: form-data; name=\"language\"\r\n\r\nnl\r\n" ) );
            ASSERT_TRUE( Contains( text, "name=\"model\"\r\n\r\nwhisper-small\r\n" ) );
            ASSERT_TRUE( Contains( text, "name=\"file\"; filename=\"voice 1.ogg\"\r\nContent-Type: audio/ogg\r\n\r\nAB" ) );
            ASSERT_TRUE( Contains( text, "\r\n--XYZ--\r\n" ) );
            // the bytes of the file are in the body as they are, also the zero
            bool found = false;
            const char* data = (const char*) body.GetConstBufferPtr();
            for ( UInt32 i=0; i+5<=body.GetDataSize(); ++i )
            {
                if ( 0 == memcmp( data + i, "AB\0CD", 5 ) )
                    found = true;
            }
            ASSERT_TRUE( found );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a recording is sent to the speech to text service and what was said comes back trimmed; a failing service, an empty recording and a recording that is too large give a reason" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CFakeServices services;
            CFakeHttpServer http( &services );
            ASSERT_TRUE( http.Start() );

            SSttSettings stt;
            stt.baseUrl = http.GetUrl() + "/v1";
            stt.model = "Systran/faster-whisper-small";
            stt.language = "en";
            stt.timeoutInMs = 10000;
            stt.maxAudioBytes = 1000;
            ASSERT_TRUE( stt.IsEnabled() );

            CORE::CDynamicBuffer audio;
            audio.Append( "OggS-voice-bytes", 16 );
            SSttResult result;
            ASSERT_TRUE( Transcribe( stt, audio, "voice.ogg", "audio/ogg", result ) );
            ASSERT_TRUE( result.text == "what is the weather" && result.language == "en" );
            const CORE::CString sent = services.LastSpeechBody();
            ASSERT_TRUE( Contains( sent, "name=\"model\"\r\n\r\nSystran/faster-whisper-small" ) && Contains( sent, "name=\"language\"\r\n\r\nen" ) );
            ASSERT_TRUE( Contains( sent, "filename=\"voice.ogg\"" ) && Contains( sent, "OggS-voice-bytes" ) );

            services.SetSpeech( 500, "" );
            SSttResult failed;
            ASSERT_FALSE( Transcribe( stt, audio, "voice.ogg", "audio/ogg", failed ) );
            ASSERT_TRUE( Contains( failed.error, "500" ) && Contains( failed.error, "the model is not loaded" ) );

            services.SetSpeech( 200, " " );
            SSttResult silent;
            ASSERT_TRUE( Transcribe( stt, audio, "voice.ogg", "audio/ogg", silent ) && silent.text.IsNULLOrEmpty() );

            CORE::CDynamicBuffer empty;
            SSttResult none;
            ASSERT_FALSE( Transcribe( stt, empty, "voice.ogg", "audio/ogg", none ) );
            ASSERT_FALSE( none.error.IsNULLOrEmpty() );
            CORE::CDynamicBuffer large;
            for ( int i=0; i<200; ++i )
                large.Append( "0123456789", 10 );
            SSttResult tooLarge;
            ASSERT_FALSE( Transcribe( stt, large, "voice.ogg", "audio/ogg", tooLarge ) );
            ASSERT_TRUE( Contains( tooLarge.error, "too large" ) );
            SSttSettings disabled;
            SSttResult off;
            ASSERT_FALSE( disabled.IsEnabled() || Transcribe( disabled, audio, "voice.ogg", "audio/ogg", off ) );
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a stream of speech is cut into utterances at the pauses, as WAV files; a click is dropped, long speech is cut at the maximum, the end of the stream ends an utterance" )
        try
        {
            const UInt32 rate = 16000;
            AUDIO::CVoiceActivitySettings settings;

            // two phrases with a pause between them, and a click that is no speech
            {
                CTestStream stream( rate );
                stream.Silence( 1.0f );
                stream.Tone( 1.0f );
                stream.Silence( 1.0f );
                stream.Tone( 0.02f );
                stream.Silence( 1.0f );
                stream.Tone( 0.6f );
                stream.Silence( 1.0f );

                CCollectingUtterances sink;
                CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                ASSERT_TRUE( rate == collector.GetSampleRate() );
                // blocks of an awkward size
                const std::vector< Float32 >& samples = stream.Samples();
                for ( size_t offset=0; offset<samples.size(); offset+=333 )
                {
                    const UInt32 count = (UInt32) ( samples.size() - offset < 333 ? samples.size() - offset : 333 );
                    collector.Process( &samples[ offset ], count );
                }
                collector.Flush();
                ASSERT_TRUE( 2 == sink.durations.size() );
                if ( 2 == sink.durations.size() )
                {
                    // the voice, the audio before it and the pause that ended it
                    ASSERT_TRUE( sink.durations[ 0 ] > 1000 && sink.durations[ 0 ] < 1800 );
                    ASSERT_TRUE( sink.durations[ 1 ] > 600 && sink.durations[ 1 ] < 1400 );
                    const CORE::CDynamicBuffer& file = sink.files[ 0 ];
                    ASSERT_TRUE( file.GetDataSize() > 44 && 0 == memcmp( file.GetConstBufferPtr(), "RIFF", 4 ) );
                    ASSERT_TRUE( 0 == memcmp( (const char*) file.GetConstBufferPtr() + 8, "WAVEfmt ", 8 ) && 0 == memcmp( (const char*) file.GetConstBufferPtr() + 36, "data", 4 ) );
                    ASSERT_TRUE( 1 == ReadLE( file, 22, 2 ) && rate == ReadLE( file, 24, 4 ) && 16 == ReadLE( file, 34, 2 ) );
                    ASSERT_TRUE( ReadLE( file, 40, 4 ) == file.GetDataSize() - 44 && ReadLE( file, 4, 4 ) == file.GetDataSize() - 8 );
                    // 16 bit samples: two bytes per frame, the frames the duration says
                    const UInt32 frames = ( file.GetDataSize() - 44 ) / 2;
                    ASSERT_TRUE( sink.durations[ 0 ] == (UInt32) ( ( (UInt64) frames * 1000 ) / rate ) );
                }
            }

            // speech that goes on is cut at the maximum
            {
                CTestStream stream( rate );
                stream.Silence( 0.5f );
                stream.Tone( 5.0f );
                CCollectingUtterances sink;
                CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings, 2000, 300, 200 ) );
                collector.Process( &stream.Samples()[ 0 ], (UInt32) stream.Samples().size() );
                ASSERT_TRUE( collector.IsSpeaking() );
                ASSERT_TRUE( sink.durations.size() >= 2 );
                for ( size_t i=0; i<sink.durations.size(); ++i )
                    ASSERT_TRUE( sink.durations[ i ] <= 2100 );
                // the end of the stream passes on what is being said
                const size_t before = sink.durations.size();
                collector.Flush();
                ASSERT_TRUE( sink.durations.size() >= before );
                ASSERT_FALSE( collector.IsSpeaking() );
            }

            // 16 bit samples, a stream that is only silence, an unusable rate
            {
                CCollectingUtterances sink;
                CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                std::vector< Int16 > quiet( rate, 0 );
                collector.Process( &quiet[ 0 ], rate );
                collector.Flush();
                ASSERT_TRUE( sink.durations.empty() );
                ASSERT_FALSE( collector.Initialize( 100, settings ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the bot answers what is typed; what is said in a voice message is transcribed, shown as heard and answered; it says why when it cannot listen" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeServices services;
            CFakeHttpServer http( &services );
            ASSERT_TRUE( http.Start() );

            SBotSettings settings = VoiceBot( true );
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            SSttSettings stt;
            stt.baseUrl = http.GetUrl() + "/v1";
            stt.model = "small";
            stt.timeoutInMs = 10000;

            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            backend->SetAudio( "OggS-voice-bytes", CORE::CString::Empty );
            CLlmBot bot( settings, backend, stt, ThreadPoolName );
            ASSERT_TRUE( bot.Start() );
            ASSERT_TRUE( GUCEF_NULL != backend->sink );

            // typed, in a chat of two
            backend->sink->OnChatMessage( Typed( "alice", CHATSCOPE_PRIVATE, "hello bot" ) );
            ASSERT_TRUE( WaitForReplies( backend, 1, 15000 ) );
            std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
            ASSERT_TRUE( 1 == replies.size() && replies[ 0 ].text == "answer 1" && CHATSCOPE_PRIVATE == replies[ 0 ].scope && replies[ 0 ].target == "!dm" );
            ASSERT_TRUE( replies[ 0 ].addressee.IsNULLOrEmpty() );
            ASSERT_TRUE( Contains( services.LastModelBody(), "hello bot" ) );
            ASSERT_TRUE( 0 == services.SpeechCalls() );

            // said, in the room of the bot: heard, shown, answered with the name of the speaker in it
            backend->sink->OnChatMessage( Spoken( "alice", CHATSCOPE_OWN_ROOM ) );
            ASSERT_TRUE( WaitForReplies( backend, 3, 15000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( 3 == replies.size() );
            if ( 3 == replies.size() )
            {
                ASSERT_TRUE( replies[ 1 ].text == "I heard: what is the weather" && replies[ 1 ].addressee == "alice" && CHATSCOPE_OWN_ROOM == replies[ 1 ].scope );
                ASSERT_TRUE( replies[ 2 ].text == "answer 2" && replies[ 2 ].addressee == "alice" );
            }
            ASSERT_TRUE( backend->GetAudioSource() == "mxc://test.local/voice1" );
            ASSERT_TRUE( Contains( services.LastSpeechBody(), "OggS-voice-bytes" ) );
            ASSERT_TRUE( Contains( services.LastModelBody(), "alice: what is the weather" ) );

            // what was heard is what the conversation remembers: the next typed message sees it
            backend->sink->OnChatMessage( Typed( "alice", CHATSCOPE_OWN_ROOM, "and tomorrow?" ) );
            ASSERT_TRUE( WaitForReplies( backend, 4, 15000 ) );
            ASSERT_TRUE( Contains( services.LastModelBody(), "what is the weather" ) && Contains( services.LastModelBody(), "and tomorrow?" ) );

            // the service fails: the person is told, and the conversation goes on
            services.SetSpeech( 500, "" );
            backend->sink->OnChatMessage( Spoken( "bob", CHATSCOPE_PRIVATE ) );
            ASSERT_TRUE( WaitForReplies( backend, 5, 15000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( replies.size() >= 5 && Contains( replies[ 4 ].text, "I could not understand the recording" ) );

            // nothing was said
            services.SetSpeech( 200, "" );
            backend->sink->OnChatMessage( Spoken( "bob", CHATSCOPE_PRIVATE ) );
            ASSERT_TRUE( WaitForReplies( backend, 6, 15000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( replies.size() >= 6 && Contains( replies[ 5 ].text, "could not hear anything" ) );

            // the recording cannot be fetched
            backend->SetAudio( "", "HTTP status 404" );
            backend->sink->OnChatMessage( Spoken( "bob", CHATSCOPE_PRIVATE ) );
            ASSERT_TRUE( WaitForReplies( backend, 7, 15000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( replies.size() >= 7 && Contains( replies[ 6 ].text, "I could not get the recording: HTTP status 404" ) );

            // commands and the bare address
            backend->sink->OnChatMessage( Typed( "bob", CHATSCOPE_PRIVATE, "!help" ) );
            backend->sink->OnChatMessage( Typed( "bob", CHATSCOPE_SHARED_ROOM, "" ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( replies.size() >= 9 );
            if ( replies.size() >= 9 )
            {
                ASSERT_TRUE( Contains( replies[ 7 ].text, "room botroom" ) && Contains( replies[ 7 ].text, "voice message" ) );
                ASSERT_TRUE( Contains( replies[ 8 ].text, "Yes?" ) );
            }
            bot.Stop( 5000 );
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a bot that is told not to listen, or that has no speech to text service, says it cannot listen to a voice message" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeServices services;
            CFakeHttpServer http( &services );
            ASSERT_TRUE( http.Start() );

            SSttSettings configured;
            configured.baseUrl = http.GetUrl() + "/v1";
            SSttSettings missing;
            const bool hear[ 2 ] = { false, true };
            const SSttSettings* stt[ 2 ] = { &configured, &missing };
            for ( int i=0; i<2; ++i )
            {
                SBotSettings settings = VoiceBot( hear[ i ] );
                settings.llm.baseUrl = http.GetUrl() + "/v1";
                CFakeBackend* backend = GUCEF_NEW CFakeBackend();
                CLlmBot bot( settings, backend, *stt[ i ], ThreadPoolName );
                ASSERT_TRUE( bot.Start() );
                backend->sink->OnChatMessage( Spoken( "alice", CHATSCOPE_PRIVATE ) );
                const std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
                ASSERT_TRUE( 1 == replies.size() && Contains( replies[ 0 ].text, "can't listen to voice messages" ) );
                ASSERT_TRUE( 0 == services.SpeechCalls() );
                bot.Stop( 1000 );
            }
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a person calls the bot: the offer is answered, the speech is cut out of the call, transcribed, shown as heard and answered in the chat; the call is refused when the bot cannot listen" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            GUCEF_TESTFW_SKIP_IF( !EnsureOpusCodec(), "the Opus voice codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            COMCORE::COpenSslTlsProvider tlsProvider;
            CORE::CString dtlsError;
            WEB::CWebRtcDtlsContext* probe = WEB::CWebRtcDtlsContext::Create( tlsProvider, dtlsError );
            GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == probe, "WebRTC needs OpenSSL 3" );
            GUCEF_DELETE probe;

            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeServices services;
            CFakeHttpServer http( &services );
            ASSERT_TRUE( http.Start() );

            SBotSettings settings = VoiceBot( true );
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            SSttSettings stt;
            stt.baseUrl = http.GetUrl() + "/v1";
            stt.model = "small";
            stt.timeoutInMs = 10000;

            WEB::CWebRtcEndpoint endpoint( tlsProvider, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CORE::CString error;
            ASSERT_TRUE( endpoint.Open( 39880, "127.0.0.1", error ) );

            CFakeCallBackend* backend = GUCEF_NEW CFakeCallBackend();
            CLlmBot bot( settings, backend, stt, ThreadPoolName );
            bot.SetCallEndpoint( &endpoint );
            ASSERT_TRUE( bot.Start() );

            CTestCaller caller( tlsProvider, 39880, 39881 );
            ASSERT_TRUE( caller.Open() );

            SChatCall call;
            call.callId = "call1";
            call.partyId = "caller-device";
            call.callVersion = "1";
            call.offerSdp = caller.BuildOffer();
            call.senderName = "alice";
            call.accountId = "alice";
            call.conversationKey = "private:alice";
            call.replyTarget = "!dm";
            backend->sink->OnChatCall( call );
            ASSERT_TRUE( 1 == backend->answered && 0 == backend->ended );
            ASSERT_TRUE( Contains( backend->answerSdp, "a=ice-lite" ) && Contains( backend->answerSdp, "m=audio 39880 " ) );
            ASSERT_TRUE( caller.ApplyAnswer( backend->answerSdp ) );

            // the connectivity check and the handshake, after which the bot says it listens
            caller.SendCheck();
            ASSERT_TRUE( WaitForReplies( backend, 1, 15000 ) );
            ASSERT_TRUE( caller.established && caller.checksAnswered >= 1 );
            std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
            ASSERT_TRUE( Contains( replies[ 0 ].text, "I'm listening" ) && replies[ 0 ].target == "!dm" );

            // half a second of silence, a sentence, and a pause that ends it
            CTestStream stream( 48000 );
            stream.Silence( 0.5f );
            stream.Tone( 1.5f );
            stream.Silence( 1.5f );
            ASSERT_TRUE( caller.SendSpeech( stream.Samples() ) );
            ASSERT_TRUE( WaitForReplies( backend, 3, 15000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( 3 == replies.size() );
            if ( 3 == replies.size() )
            {
                ASSERT_TRUE( replies[ 1 ].text == "I heard: what is the weather" && replies[ 1 ].target == "!dm" && CHATSCOPE_PRIVATE == replies[ 1 ].scope );
                ASSERT_TRUE( replies[ 2 ].text == "answer 1" );
            }
            ASSERT_TRUE( 1 == services.SpeechCalls() );
            ASSERT_TRUE( Contains( services.LastSpeechBody(), "RIFF" ) && Contains( services.LastSpeechBody(), "WAVE" ) );
            ASSERT_TRUE( Contains( services.LastModelBody(), "what is the weather" ) );

            // the caller hangs up
            backend->sink->OnChatCallEnded( "call1" );
            ASSERT_TRUE( 0 == endpoint.GetSessionCount() );

            // a call is refused when the bot cannot listen: no speech to text service
            {
                CFakeCallBackend* deafBackend = GUCEF_NEW CFakeCallBackend();
                SSttSettings noStt;
                CLlmBot deafBot( settings, deafBackend, noStt, ThreadPoolName );
                deafBot.SetCallEndpoint( &endpoint );
                ASSERT_TRUE( deafBot.Start() );
                SChatCall second = call;
                second.callId = "call2";
                deafBackend->sink->OnChatCall( second );
                ASSERT_TRUE( 0 == deafBackend->answered && 1 == deafBackend->ended && !deafBackend->endedAnswered );
                ASSERT_TRUE( 1 == deafBackend->GetReplyCount() && Contains( deafBackend->GetReplies()[ 0 ].text, "can't take calls" ) );
                deafBot.Stop( 5000 );
            }

            // an offer that cannot be answered (no Opus) is refused with the reason
            {
                SChatCall third = call;
                third.callId = "call3";
                third.offerSdp = "v=0\r\nm=audio 9 UDP/TLS/RTP/SAVPF 0\r\na=mid:0\r\na=rtpmap:0 PCMU/8000\r\n";
                backend->sink->OnChatCall( third );
                ASSERT_TRUE( 1 == backend->answered && 1 == backend->ended && !backend->endedAnswered );
                replies = backend->GetReplies();
                ASSERT_TRUE( Contains( replies.back().text, "could not take that call" ) );
            }

            bot.Stop( 5000 );
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/
