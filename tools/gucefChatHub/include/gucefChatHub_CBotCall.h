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

#ifndef GUCEF_CHATHUB_ICHATBACKEND_H
#include "gucefChatHub_IChatBackend.h"
#define GUCEF_CHATHUB_ICHATBACKEND_H
#endif /* GUCEF_CHATHUB_ICHATBACKEND_H ? */

#ifndef GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H
#include "gucefChatHub_CUtteranceCollector.h"
#define GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H
#endif /* GUCEF_CHATHUB_CUTTERANCECOLLECTOR_H ? */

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

/** What a call of a person with the bot tells the bot */
class ICallListener
{
    public:

    virtual ~ICallListener() {}

    /** The media path is up: the person can be heard */
    virtual void OnCallConnected( const SChatCall& call ) = 0;

    /** The call is over (failed, the person left or went silent): nothing more will be heard */
    virtual void OnCallOver( const SChatCall& call, bool wasConnected, const GUCEF::CORE::CString& detail ) = 0;

    /** What the person said, as a mono 16 bit WAV file */
    virtual void OnCallSpeech( const SChatCall& call, const GUCEF::CORE::CDynamicBuffer& wavFile, GUCEF::UInt32 durationInMs ) = 0;
};

/**
 *  One call: takes the Opus audio the WebRTC endpoint receives, decodes it and cuts it into what was said
 *  (CUtteranceCollector), which goes to the listener. The decoder and the collector run on the thread of the pulse
 *  generator of the endpoint.
 */
class CBotCall : public GUCEF::WEB::IWebRtcAudioSink ,
                 public IUtteranceSink
{
    public:

    /** The sample rate the voice is decoded and analyzed at */
    static const GUCEF::UInt32 DecodeRate = 16000;

    CBotCall( const SChatCall& call, ICallListener* listener );

    virtual ~CBotCall() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the decoder (needs the Opus voice codec plugin) and the collector. False with the reason in error */
    bool Initialize( GUCEF::CORE::CString& error );

    const SChatCall& GetCall( void ) const;

    void SetSessionId( GUCEF::UInt32 sessionId );
    GUCEF::UInt32 GetSessionId( void ) const;

    bool IsConnected( void ) const;
    bool IsOver( void ) const;

    virtual void OnWebRtcState( GUCEF::UInt32 sessionId, EState state, const GUCEF::CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnWebRtcAudio( GUCEF::UInt32 sessionId, GUCEF::UInt8 payloadType, GUCEF::UInt16 sequence, GUCEF::UInt32 timestamp,
                                const GUCEF::UInt8* payload, GUCEF::UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUtterance( const GUCEF::CORE::CDynamicBuffer& wavFile, GUCEF::UInt32 durationInMs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBotCall( const CBotCall& src );
    CBotCall& operator=( const CBotCall& src );

    private:

    SChatCall m_call;
    ICallListener* m_listener;
    GUCEF::UInt32 m_sessionId;
    GUCEF::AUDIO::TVoiceDecoderPtr m_decoder;
    CUtteranceCollector m_collector;
    std::vector< GUCEF::Float32 > m_pcm;
    GUCEF::UInt16 m_lastSequence;
    GUCEF::UInt32 m_lastFrameSamples;
    bool m_hasSequence;
    bool m_connected;
    bool m_over;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CBOTCALL_H ? */
