/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECREGISTRY_H
#include "gucefAUDIO_CVoiceCodecRegistry.h"
#define GUCEF_AUDIO_CVOICECODECREGISTRY_H
#endif /* GUCEF_AUDIO_CVOICECODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECCONFIG_H
#include "gucefAUDIO_CVoiceCodecConfig.h"
#define GUCEF_AUDIO_CVOICECODECCONFIG_H
#endif /* GUCEF_AUDIO_CVOICECODECCONFIG_H ? */

#ifndef GUCEF_AUDIO_CVOICESENDERCONFIG_H
#include "gucefAUDIO_CVoiceSenderConfig.h"
#define GUCEF_AUDIO_CVOICESENDERCONFIG_H
#endif /* GUCEF_AUDIO_CVOICESENDERCONFIG_H ? */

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

#include "gucefChatHub_CBotCall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBotCall::CBotCall( const SChatCall& call, ICallListener* listener )
    : GUCEF::WEB::IWebRtcAudioSink()
    , m_call( call )
    , m_listener( listener )
    , m_conversation( GUCEF_NULL )
    , m_speaks( false )
    , m_decoder()
    , m_pcm()
    , m_lastSequence( 0 )
    , m_lastFrameSamples( 0 )
    , m_hasSequence( false )
    , m_sender( GUCEF_NULL )
    , m_packetCodec()
    , m_clockStartTicks( 0 )
    , m_framesMade( 0 )
    , m_sessionId( 0 )
    , m_connected( false )
    , m_stateLock()
    , m_wasConnected( false )
    , m_over( false )
    , m_overDetail()
    , m_connectedReported( false )
    , m_overReported( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBotCall::~CBotCall()
{GUCEF_TRACE;

    Close();
    GUCEF_DELETE m_sender;
}

/*-------------------------------------------------------------------------*/

bool
CBotCall::Initialize( const SPEECH::CSpokenConversationSettings& settings   ,
                      const SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                      const SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                      SPEECH::ISpokenConversationResponder* responder          ,
                      SPEECH::ISpokenConversationListener* conversationListener ,
                      CORE::CString& error                                     )
{GUCEF_TRACE;

    AUDIO::CVoiceCodecConfig config;
    config.SetCodec( "opus" );
    config.SetSampleRate( DecodeRate );
    config.SetChannels( 1 );
    if ( !AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().CreateDecoder( config, m_decoder ) || m_decoder.IsNULL() )
    {
        error = "the Opus voice codec is not available";
        return false;
    }
    m_pcm.resize( m_decoder->GetOutputRate() / 1000 * 120 );

    SPEECH::CSpokenConversationSettings conversationSettings( settings );
    conversationSettings.inputRate = m_decoder->GetOutputRate();
    conversationSettings.outputRate = SendRate;
    return StartConversation( conversationSettings, recognizer, synthesizer, responder, conversationListener, error );
}

/*-------------------------------------------------------------------------*/

bool
CBotCall::InitializeRaw( const SPEECH::CSpokenConversationSettings& settings   ,
                         const SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                         const SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                         SPEECH::ISpokenConversationResponder* responder          ,
                         SPEECH::ISpokenConversationListener* conversationListener ,
                         CORE::CString& error                                     )
{GUCEF_TRACE;

    SPEECH::CSpokenConversationSettings conversationSettings( settings );
    conversationSettings.inputRate = RawRate;
    conversationSettings.outputRate = RawRate;
    if ( !StartConversation( conversationSettings, recognizer, synthesizer, responder, conversationListener, error ) )
        return false;
    // there is no media path to wait for: the person is on the other end of the transport
    MT::CScopeMutex lock( m_stateLock );
    m_wasConnected = true;
    m_connected.Store( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBotCall::StartConversation( const SPEECH::CSpokenConversationSettings& settings   ,
                             const SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                             const SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                             SPEECH::ISpokenConversationResponder* responder          ,
                             SPEECH::ISpokenConversationListener* conversationListener ,
                             CORE::CString& error                                     )
{GUCEF_TRACE;

    m_speaks = !synthesizer.IsNULL();
    if ( GUCEF_NULL != m_conversation )
    {
        error = "the call is initialized already";
        return false;
    }
    m_conversation = GUCEF_NEW SPEECH::CSpokenConversation( settings, recognizer, synthesizer, responder, conversationListener );
    if ( !m_conversation->Start( error ) )
    {
        Close();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBotCall::PushRawInput( const Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_conversation && frameCount > 0 )
        m_conversation->ProcessInput( mono, frameCount );
}

/*-------------------------------------------------------------------------*/

UInt32
CBotCall::PullRawOutput( Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    return GUCEF_NULL != m_conversation ? m_conversation->ReadOutput( mono, frameCount ) : 0;
}

/*-------------------------------------------------------------------------*/

bool
CBotCall::IsSpeaking( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_conversation && m_conversation->IsSpeaking();
}

/*-------------------------------------------------------------------------*/

void
CBotCall::Pulse( void )
{GUCEF_TRACE;

    bool wasConnected = false;
    bool over = false;
    CORE::CString detail;
    {
        MT::CScopeMutex lock( m_stateLock );
        wasConnected = m_wasConnected;
        over = m_over;
        detail = m_overDetail;
    }
    if ( wasConnected && !m_connectedReported )
    {
        m_connectedReported = true;
        if ( GUCEF_NULL != m_listener )
            m_listener->OnCallConnected( m_call );
    }
    if ( GUCEF_NULL != m_conversation )
        m_conversation->Pulse();
    if ( over && !m_overReported )
    {
        m_overReported = true;
        if ( GUCEF_NULL != m_listener )
            m_listener->OnCallOver( m_call, wasConnected, detail );
    }
}

/*-------------------------------------------------------------------------*/

void
CBotCall::Say( const CORE::CString& text )
{GUCEF_TRACE;

    if ( m_speaks && GUCEF_NULL != m_conversation )
        m_conversation->Say( text );
}

/*-------------------------------------------------------------------------*/

void
CBotCall::Interrupt( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_conversation )
        m_conversation->Interrupt();
}

/*-------------------------------------------------------------------------*/

void
CBotCall::SetVoice( const CORE::CString& voice, const SPEECH::CISpeechSynthesizerBackendPtr& synthesizer )
{GUCEF_TRACE;

    if ( m_speaks && GUCEF_NULL != m_conversation )
        m_conversation->SetVoice( voice, synthesizer );
}

/*-------------------------------------------------------------------------*/

void
CBotCall::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_conversation )
        return;
    m_conversation->Stop();
    GUCEF_DELETE m_conversation;
    m_conversation = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const SChatCall& CBotCall::GetCall( void ) const { return m_call; }
bool CBotCall::Speaks( void ) const { return m_speaks; }
bool CBotCall::IsConnected( void ) const { return m_connected.Load(); }
UInt32 CBotCall::GetSessionId( void ) const { return m_sessionId.Load(); }

/*-------------------------------------------------------------------------*/

void
CBotCall::OnMediaStarted( WEB::CWebRtcEndpoint& endpoint, UInt32 sessionId )
{GUCEF_TRACE;

    m_sessionId.Store( sessionId );
    const UInt32 ssrc = endpoint.GetSendSsrc( sessionId );
    if ( !m_speaks || 0 == ssrc || GUCEF_NULL != m_sender )
        return;

    AUDIO::CVoiceSenderConfig config;
    AUDIO::CVoiceCodecConfig& codec = config.GetCodecConfig();
    codec.SetCodec( "opus" );
    codec.SetSampleRate( SendRate );
    codec.SetChannels( 1 );
    codec.SetFrameDurationInUs( 20000 );
    codec.SetBitrate( 24000 );
    codec.SetInbandFec( true );
    codec.SetExpectedLossPercentage( 5 );
    codec.SetPayloadType( endpoint.GetSendPayloadType( sessionId ) );
    config.SetTransmitMode( AUDIO::VOICETRANSMITMODE_VOICE_ACTIVATED );
    // what is voice is known: the frames that hold speech of the conversation, so nothing before them is needed
    config.SetPreRollFrames( 0 );
    config.SetRedundancy( 0 );
    config.SetStreamId( ssrc );

    m_sender = GUCEF_NEW AUDIO::CVoiceSender( config );
    if ( !m_sender->PrepareForCapture( AUDIO::CAudioFormat( SendRate, 1, AUDIO::SAMPLETYPE_FLOAT32 ), SendFrameSamples ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Cannot encode speech for a call: the bot stays silent in it" );
        GUCEF_DELETE m_sender;
        m_sender = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
CBotCall::OnMediaTick( WEB::CWebRtcEndpoint& endpoint )
{GUCEF_TRACE;

    if ( !m_connected.Load() || GUCEF_NULL == m_sender || GUCEF_NULL == m_conversation )
        return;

    const UInt64 now = MT::PrecisionTickCount();
    if ( 0 == m_clockStartTicks )
    {
        m_clockStartTicks = now;
        m_framesMade = 0;
    }
    const UInt64 due = (UInt64) ( MT::PrecisionTimerTicksToMs( now - m_clockStartTicks ) * ( SendRate / 1000 ) );
    bool skipped = false;
    if ( due > m_framesMade + (UInt64) MaxCatchUpFrames * SendFrameSamples )
    {
        m_framesMade = ( ( due - (UInt64) MaxCatchUpFrames * SendFrameSamples ) / SendFrameSamples ) * SendFrameSamples;
        skipped = true;
    }

    Float32 speech[ SendFrameSamples ];
    UInt8 packet[ AUDIO::CRtpVoicePacketCodec::MaxPacketSize ];
    while ( m_framesMade + SendFrameSamples <= due )
    {
        const UInt32 spoken = m_conversation->ReadOutput( speech, SendFrameSamples );
        AUDIO::IAudioCaptureConsumer::SCaptureBlockInfo info;
        info.firstFrame = m_framesMade;
        info.tickCount = now;
        info.discontinuity = skipped;
        info.voiceActive = spoken > 0;
        skipped = false;
        m_sender->OnCapturedAudio( speech, SendFrameSamples, info );
        m_framesMade += SendFrameSamples;

        AUDIO::CVoiceFrame frame;
        while ( m_sender->PopFrame( frame ) )
        {
            const Int32 size = m_packetCodec.Write( frame, packet, (UInt32) sizeof( packet ) );
            if ( size > 0 )
                endpoint.SendRtp( m_sessionId.Load(), packet, (UInt32) size );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBotCall::OnWebRtcState( UInt32 sessionId, EState state, const CORE::CString& detail )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_stateLock );
    if ( m_over )
        return;
    if ( STATE_CONNECTED == state )
    {
        m_wasConnected = true;
        m_connected.Store( true );
    }
    else
    if ( STATE_FAILED == state || STATE_CLOSED == state )
    {
        m_over = true;
        m_overDetail = detail;
        m_connected.Store( false );
    }
}

/*-------------------------------------------------------------------------*/

void
CBotCall::OnWebRtcAudio( UInt32 sessionId, UInt8 payloadType, UInt16 sequence, UInt32 timestamp, const UInt8* payload, UInt32 size )
{GUCEF_TRACE;

    if ( !m_connected.Load() || m_decoder.IsNULL() || GUCEF_NULL == m_conversation )
        return;

    // a few lost frames are concealed so the speech keeps its pace; more than that is a gap
    if ( m_hasSequence )
    {
        const UInt16 gap = (UInt16) ( sequence - m_lastSequence );
        if ( 0 == gap || gap > 0x8000 )
            return;         // a duplicate or a packet that came too late
        if ( gap > 1 && gap <= 4 && m_lastFrameSamples > 0 )
        {
            for ( UInt16 i=1; i<gap; ++i )
            {
                Int32 made = m_decoder->Conceal( &m_pcm[ 0 ], m_lastFrameSamples );
                if ( made > 0 )
                    m_conversation->ProcessInput( &m_pcm[ 0 ], (UInt32) made );
            }
        }
    }
    m_hasSequence = true;
    m_lastSequence = sequence;

    Int32 decoded = m_decoder->Decode( payload, size, &m_pcm[ 0 ], (UInt32) m_pcm.size() );
    if ( decoded <= 0 )
        return;
    m_lastFrameSamples = (UInt32) decoded;
    m_conversation->ProcessInput( &m_pcm[ 0 ], (UInt32) decoded );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
