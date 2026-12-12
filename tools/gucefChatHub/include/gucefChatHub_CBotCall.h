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

#ifndef GUCEF_CHATHUB_CBOTCALL_H
#define GUCEF_CHATHUB_CBOTCALL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_WEB_CWEBRTCENDPOINT_H
#include "gucefWEB_CWebRtcEndpoint.h"
#define GUCEF_WEB_CWEBRTCENDPOINT_H
#endif /* GUCEF_WEB_CWEBRTCENDPOINT_H ? */

#ifndef GUCEF_AUDIO_CVOICEDECODER_H
#include "gucefAUDIO_CVoiceDecoder.h"
#define GUCEF_AUDIO_CVOICEDECODER_H
#endif /* GUCEF_AUDIO_CVOICEDECODER_H ? */

#ifndef GUCEF_AUDIO_CVOICESENDER_H
#include "gucefAUDIO_CVoiceSender.h"
#define GUCEF_AUDIO_CVOICESENDER_H
#endif /* GUCEF_AUDIO_CVOICESENDER_H ? */

#ifndef GUCEF_AUDIO_CRTPVOICEPACKETCODEC_H
#include "gucefAUDIO_CRtpVoicePacketCodec.h"
#define GUCEF_AUDIO_CRTPVOICEPACKETCODEC_H
#endif /* GUCEF_AUDIO_CRTPVOICEPACKETCODEC_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_SPEECH_CSPOKENCONVERSATION_H
#include "gucefSPEECH_CSpokenConversation.h"
#define GUCEF_SPEECH_CSPOKENCONVERSATION_H
#endif /* GUCEF_SPEECH_CSPOKENCONVERSATION_H ? */

#ifndef GUCEF_CHATHUB_ICHATBACKEND_H
#include "gucefChatHub_IChatBackend.h"
#define GUCEF_CHATHUB_ICHATBACKEND_H
#endif /* GUCEF_CHATHUB_ICHATBACKEND_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a call of a person with the bot tells the bot. Called on the owner thread of the call, from Pulse() */
class ICallListener
{
    public:

    virtual ~ICallListener() {}

    /** The media path is up: the person can be heard */
    virtual void OnCallConnected( const SChatCall& call ) = 0;

    /** The call is over (failed, the person left or went silent): nothing more will be heard */
    virtual void OnCallOver( const SChatCall& call, bool wasConnected, const GUCEF::CORE::CString& detail ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  One call: the audio the WebRTC endpoint receives is Opus decoded into a spoken conversation
 *  (SPEECH::CSpokenConversation), and what the conversation says is Opus encoded and sent back.
 *
 *  Two threads use a call. The owner makes it, calls Pulse() and Close() and gets every callback of the listeners.
 *  The media thread (CCallMedia) is the thread of the endpoint: it calls OnMediaStarted(), OnMediaTick() and the sink.
 *  A call is taken from the media thread (CCallMedia::EndCall()) before it is closed.
 */
class CBotCall : public GUCEF::WEB::IWebRtcAudioSink
{
    public:

    /** The sample rate the voice is decoded and analyzed at */
    static const GUCEF::UInt32 DecodeRate = 16000;
    static const GUCEF::UInt32 RawRate = 16000;                /**< the rate of the audio of a raw call, see InitializeRaw() */
    static const GUCEF::UInt32 SendRate = 48000;
    static const GUCEF::UInt32 SendFrameSamples = 960;         /**< 20 ms */
    static const GUCEF::UInt32 MaxCatchUpFrames = 3;           /**< frames made up after the media thread was held up */

    CBotCall( const SChatCall& call, ICallListener* listener );

    virtual ~CBotCall() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Owner: makes the decoder (needs the Opus voice codec plugin) and starts the conversation. False with the reason
     *  in error. @param synthesizer  NULL: the bot does not speak in this call
     */
    bool Initialize( const GUCEF::SPEECH::CSpokenConversationSettings& settings   ,
                     const GUCEF::SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                     const GUCEF::SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                     GUCEF::SPEECH::ISpokenConversationResponder* responder          ,
                     GUCEF::SPEECH::ISpokenConversationListener* conversationListener ,
                     GUCEF::CORE::CString& error                                     );

    /**
     *  Owner: as Initialize(), for a call whose audio is raw mono PCM at RawRate in both directions that a transport
     *  other than WebRTC moves (CAudioCallServer): there is no codec, the audio goes in with PushRawInput() and comes
     *  out with PullRawOutput(), and the call is connected at once. The conversation is the same one.
     */
    bool InitializeRaw( const GUCEF::SPEECH::CSpokenConversationSettings& settings   ,
                        const GUCEF::SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                        const GUCEF::SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                        GUCEF::SPEECH::ISpokenConversationResponder* responder          ,
                        GUCEF::SPEECH::ISpokenConversationListener* conversationListener ,
                        GUCEF::CORE::CString& error                                     );

    /** Any thread, raw calls: what the person said, 'frameCount' samples at RawRate */
    void PushRawInput( const GUCEF::Float32* mono, GUCEF::UInt32 frameCount );

    /** Any thread, raw calls: up to 'frameCount' samples of what the bot says at RawRate; the number made, 0 when it is silent */
    GUCEF::UInt32 PullRawOutput( GUCEF::Float32* mono, GUCEF::UInt32 frameCount );

    /** Any thread: the bot is saying something that was not heard to its end yet */
    bool IsSpeaking( void ) const;

    /** Owner: delivers what happened. Call it every 20 to 200 ms */
    void Pulse( void );

    /** Owner: speaks a text, when the bot speaks in this call */
    void Say( const GUCEF::CORE::CString& text );

    /** Any thread: stops the current answer */
    void Interrupt( void );

    /** Any thread: the voice of what the bot says next, see CSpokenConversation::SetVoice() */
    void SetVoice( const GUCEF::CORE::CString& voice, const GUCEF::SPEECH::CISpeechSynthesizerBackendPtr& synthesizer );

    /** Owner: ends the conversation; returns once nothing uses its responder and listener anymore */
    void Close( void );

    const SChatCall& GetCall( void ) const;

    bool Speaks( void ) const;

    /** Any thread */
    bool IsConnected( void ) const;

    GUCEF::UInt32 GetSessionId( void ) const;

    /** Media thread: the endpoint took the call as the given session */
    void OnMediaStarted( GUCEF::WEB::CWebRtcEndpoint& endpoint, GUCEF::UInt32 sessionId );

    /** Media thread, every few milliseconds: sends the speech that is due by the clock */
    void OnMediaTick( GUCEF::WEB::CWebRtcEndpoint& endpoint );

    virtual void OnWebRtcState( GUCEF::UInt32 sessionId, EState state, const GUCEF::CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnWebRtcAudio( GUCEF::UInt32 sessionId, GUCEF::UInt8 payloadType, GUCEF::UInt16 sequence, GUCEF::UInt32 timestamp,
                                const GUCEF::UInt8* payload, GUCEF::UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool StartConversation( const GUCEF::SPEECH::CSpokenConversationSettings& settings   ,
                            const GUCEF::SPEECH::CISpeechRecognizerBackendPtr& recognizer   ,
                            const GUCEF::SPEECH::CISpeechSynthesizerBackendPtr& synthesizer ,
                            GUCEF::SPEECH::ISpokenConversationResponder* responder          ,
                            GUCEF::SPEECH::ISpokenConversationListener* conversationListener ,
                            GUCEF::CORE::CString& error                                     );

    CBotCall( const CBotCall& src );
    CBotCall& operator=( const CBotCall& src );

    private:

    SChatCall m_call;
    ICallListener* m_listener;
    GUCEF::SPEECH::CSpokenConversation* m_conversation;
    bool m_speaks;
    GUCEF::AUDIO::TVoiceDecoderPtr m_decoder;
    std::vector< GUCEF::Float32 > m_pcm;                    /**< media thread */
    GUCEF::UInt16 m_lastSequence;                           /**< media thread */
    GUCEF::UInt32 m_lastFrameSamples;                       /**< media thread */
    bool m_hasSequence;                                     /**< media thread */
    GUCEF::AUDIO::CVoiceSender* m_sender;                   /**< media thread */
    GUCEF::AUDIO::CRtpVoicePacketCodec m_packetCodec;       /**< media thread */
    GUCEF::UInt64 m_clockStartTicks;                        /**< media thread: 0 until connected */
    GUCEF::UInt64 m_framesMade;                             /**< media thread: samples at SendRate since the clock started */
    GUCEF::MT::CTAtomic< GUCEF::UInt32 > m_sessionId;
    GUCEF::MT::CTAtomic< bool > m_connected;
    mutable GUCEF::MT::CMutex m_stateLock;
    bool m_wasConnected;                                    /**< under m_stateLock, as the ones below */
    bool m_over;
    GUCEF::CORE::CString m_overDetail;
    bool m_connectedReported;                               /**< owner */
    bool m_overReported;                                    /**< owner */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CBOTCALL_H ? */
