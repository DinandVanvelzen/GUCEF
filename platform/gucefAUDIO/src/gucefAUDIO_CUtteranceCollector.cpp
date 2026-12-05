/*
 *  gucefAUDIO: GUCEF module providing audio functionality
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_AUDIO_CAUDIOBUFFER_H
#include "gucefAUDIO_CAudioBuffer.h"
#define GUCEF_AUDIO_CAUDIOBUFFER_H
#endif /* GUCEF_AUDIO_CAUDIOBUFFER_H ? */

#ifndef GUCEF_AUDIO_CWAVAUDIOCODEC_H
#include "gucefAUDIO_CWavAudioCodec.h"
#define GUCEF_AUDIO_CWAVAUDIOCODEC_H
#endif /* GUCEF_AUDIO_CWAVAUDIOCODEC_H ? */

#include "gucefAUDIO_CUtteranceCollector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Int16
ToInt16( Float32 sample )
{
    if ( sample > 1.0f )
        sample = 1.0f;
    else
    if ( sample < -1.0f )
        sample = -1.0f;
    return (Int16) ( sample * 32767.0f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUtteranceCollector::CUtteranceCollector( IUtteranceSink* sink )
    : m_sink( sink )
    , m_detector()
    , m_sampleRate( 0 )
    , m_sliceFrames( 0 )
    , m_maxUtteranceFrames( 0 )
    , m_minVoicedFrames( 0 )
    , m_preRollFrames( 0 )
    , m_pauseFrames( 0 )
    , m_silentFrames( 0 )
    , m_slice()
    , m_preRoll()
    , m_utterance()
    , m_voicedFrames( 0 )
    , m_speaking( false )
    , m_streamPosition( 0 )
    , m_utteranceStart( 0 )
{
}

/*-------------------------------------------------------------------------*/

CUtteranceCollector::~CUtteranceCollector()
{
}

/*-------------------------------------------------------------------------*/

bool
CUtteranceCollector::Initialize( UInt32 sampleRate                          ,
                                 const CVoiceActivitySettings& settings     ,
                                 UInt32 maxUtteranceInMs                    ,
                                 UInt32 minUtteranceInMs                    ,
                                 UInt32 preRollInMs                         )
{GUCEF_TRACE;

    // the pause that ends an utterance is timed here: the detector says for every frame whether there is voice in it
    CVoiceActivitySettings perFrame( settings );
    perFrame.SetHangoverInMs( 0.0f );
    m_detector.Release();
    m_detector.SetSettings( perFrame );
    if ( !m_detector.Prepare( sampleRate ) )
        return false;
    m_sampleRate = sampleRate;
    m_sliceFrames = (UInt32) ( ( (UInt64) sampleRate * 10 ) / 1000 );
    m_maxUtteranceFrames = (UInt32) ( ( (UInt64) sampleRate * maxUtteranceInMs ) / 1000 );
    m_minVoicedFrames = (UInt32) ( ( (UInt64) sampleRate * minUtteranceInMs ) / 1000 );
    m_preRollFrames = (UInt32) ( ( (UInt64) sampleRate * preRollInMs ) / 1000 );
    m_pauseFrames = (UInt32) ( ( (Float64) sampleRate * settings.GetHangoverInMs() ) / 1000.0 );
    m_silentFrames = 0;
    m_slice.clear();
    m_preRoll.clear();
    m_utterance.clear();
    m_voicedFrames = 0;
    m_speaking = false;
    m_streamPosition = 0;
    m_utteranceStart = 0;
    return m_sliceFrames > 0 && m_maxUtteranceFrames > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CUtteranceCollector::GetSampleRate( void ) const
{
    return m_sampleRate;
}

/*-------------------------------------------------------------------------*/

bool
CUtteranceCollector::IsSpeaking( void ) const
{
    return m_speaking;
}

/*-------------------------------------------------------------------------*/

UInt32
CUtteranceCollector::GetVoicedFrames( void ) const
{
    return m_speaking ? m_voicedFrames : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CUtteranceCollector::GetStreamPosition( void ) const
{
    return m_streamPosition;
}

/*-------------------------------------------------------------------------*/

void
CUtteranceCollector::Process( const Int16* mono, UInt32 frameCount )
{GUCEF_TRACE;

    if ( 0 == frameCount )
        return;

    std::vector< Float32 > converted( frameCount );
    for ( UInt32 i=0; i<frameCount; ++i )
        converted[ i ] = (Float32) mono[ i ] / 32768.0f;
    Process( &converted[ 0 ], frameCount );
}

/*-------------------------------------------------------------------------*/

void
CUtteranceCollector::Process( const Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    if ( 0 == m_sliceFrames || 0 == frameCount )
        return;

    // the detector decides per analysis frame of 10 ms: the audio is cut into slices of that size
    UInt32 offset = 0;
    while ( offset < frameCount )
    {
        const UInt32 missing = m_sliceFrames - (UInt32) m_slice.size();
        const UInt32 take = ( frameCount - offset ) < missing ? ( frameCount - offset ) : missing;
        m_slice.insert( m_slice.end(), mono + offset, mono + offset + take );
        offset += take;
        if ( m_slice.size() == m_sliceFrames )
        {
            ProcessSlice( &m_slice[ 0 ], m_sliceFrames );
            m_slice.clear();
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CUtteranceCollector::ProcessSlice( const Float32* mono, UInt32 frameCount )
{GUCEF_TRACE;

    const bool active = m_detector.Process( mono, frameCount );

    // where this slice is in the stream: the audio of the utterance started before it, the pre-roll included
    const UInt64 sliceStart = m_streamPosition;
    m_streamPosition += frameCount;

    std::vector< Int16 > samples( frameCount );
    for ( UInt32 i=0; i<frameCount; ++i )
        samples[ i ] = ToInt16( mono[ i ] );

    if ( active )
    {
        if ( !m_speaking )
        {
            // the audio from just before the voice is part of the first word
            m_speaking = true;
            m_utterance.assign( m_preRoll.begin(), m_preRoll.end() );
            m_preRoll.clear();
            m_utteranceStart = sliceStart - (UInt64) m_utterance.size();
            m_voicedFrames = 0;
        }
        m_silentFrames = 0;
        m_voicedFrames += frameCount;
        m_utterance.insert( m_utterance.end(), samples.begin(), samples.end() );
        if ( m_utterance.size() >= m_maxUtteranceFrames )
            EndUtterance();
        return;
    }

    if ( m_speaking )
    {
        // a pause belongs to the utterance; one as long as the hangover of the settings ends it
        m_utterance.insert( m_utterance.end(), samples.begin(), samples.end() );
        m_silentFrames += frameCount;
        if ( m_silentFrames >= m_pauseFrames || m_utterance.size() >= m_maxUtteranceFrames )
            EndUtterance();
        return;
    }

    m_preRoll.insert( m_preRoll.end(), samples.begin(), samples.end() );
    if ( m_preRoll.size() > m_preRollFrames )
        m_preRoll.erase( m_preRoll.begin(), m_preRoll.begin() + ( m_preRoll.size() - m_preRollFrames ) );
}

/*-------------------------------------------------------------------------*/

void
CUtteranceCollector::EndUtterance( void )
{GUCEF_TRACE;

    m_speaking = false;
    if ( m_voicedFrames >= m_minVoicedFrames && GUCEF_NULL != m_sink )
    {
        CORE::CDynamicBuffer wavFile;
        if ( MakeWavFile( wavFile ) )
            m_sink->OnUtterance( wavFile, (UInt32) ( ( (UInt64) m_utterance.size() * 1000 ) / m_sampleRate ), m_utteranceStart );
    }
    m_utterance.clear();
    m_voicedFrames = 0;
    m_silentFrames = 0;
}

/*-------------------------------------------------------------------------*/

void
CUtteranceCollector::Flush( void )
{GUCEF_TRACE;

    if ( m_speaking )
        EndUtterance();
    m_slice.clear();
    m_preRoll.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUtteranceCollector::MakeWavFile( CORE::CDynamicBuffer& wavFile ) const
{GUCEF_TRACE;

    const CAudioFormat format( m_sampleRate, 1, SAMPLETYPE_INT16 );
    CAudioBuffer audio( format, m_utterance.empty() ? GUCEF_NULL : &m_utterance[ 0 ], (UInt32) m_utterance.size() );

    CORE::CDynamicBufferAccess output( wavFile );
    CWavAudioCodec codec;
    if ( !codec.Encode( audio, output ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "UtteranceCollector: could not encode an utterance as a mono 16 bit WAV file at " <<
                         m_sampleRate << " Hz" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
