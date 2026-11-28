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
    , IUtteranceSink()
    , m_call( call )
    , m_listener( listener )
    , m_sessionId( 0 )
    , m_decoder()
    , m_collector( this )
    , m_pcm()
    , m_lastSequence( 0 )
    , m_lastFrameSamples( 0 )
    , m_hasSequence( false )
    , m_connected( false )
    , m_over( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBotCall::~CBotCall()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CBotCall::Initialize( CORE::CString& error )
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
    if ( !m_collector.Initialize( m_decoder->GetOutputRate(), AUDIO::CVoiceActivitySettings() ) )
    {
        error = "cannot prepare the speech detector";
        return false;
    }
    m_pcm.resize( m_decoder->GetOutputRate() / 1000 * 120 );
    return true;
}

/*-------------------------------------------------------------------------*/

const SChatCall& CBotCall::GetCall( void ) const { return m_call; }
void CBotCall::SetSessionId( UInt32 sessionId ) { m_sessionId = sessionId; }
UInt32 CBotCall::GetSessionId( void ) const { return m_sessionId; }
bool CBotCall::IsConnected( void ) const { return m_connected; }
bool CBotCall::IsOver( void ) const { return m_over; }

/*-------------------------------------------------------------------------*/

void
CBotCall::OnWebRtcState( UInt32 sessionId, EState state, const CORE::CString& detail )
{GUCEF_TRACE;

    if ( m_over )
        return;
    if ( STATE_CONNECTED == state )
    {
        m_connected = true;
        if ( GUCEF_NULL != m_listener )
            m_listener->OnCallConnected( m_call );
    }
    else
    if ( STATE_FAILED == state || STATE_CLOSED == state )
    {
        const bool wasConnected = m_connected;
        m_connected = false;
        m_over = true;
        // what was being said when the call ended still counts
        m_collector.Flush();
        if ( GUCEF_NULL != m_listener )
            m_listener->OnCallOver( m_call, wasConnected, detail );
    }
}

/*-------------------------------------------------------------------------*/

void
CBotCall::OnWebRtcAudio( UInt32 sessionId, UInt8 payloadType, UInt16 sequence, UInt32 timestamp, const UInt8* payload, UInt32 size )
{GUCEF_TRACE;

    if ( m_over || m_decoder.IsNULL() )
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
                    m_collector.Process( &m_pcm[ 0 ], (UInt32) made );
            }
        }
    }
    m_hasSequence = true;
    m_lastSequence = sequence;

    Int32 decoded = m_decoder->Decode( payload, size, &m_pcm[ 0 ], (UInt32) m_pcm.size() );
    if ( decoded <= 0 )
        return;
    m_lastFrameSamples = (UInt32) decoded;
    m_collector.Process( &m_pcm[ 0 ], (UInt32) decoded );
}

/*-------------------------------------------------------------------------*/

void
CBotCall::OnUtterance( const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
        m_listener->OnCallSpeech( m_call, wavFile, durationInMs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
