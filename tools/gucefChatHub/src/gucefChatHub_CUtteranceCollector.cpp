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

#include <string.h>

#include "gucefChatHub_CUtteranceCollector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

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

/*-------------------------------------------------------------------------*/

static void
AppendLittleEndian( std::string& out, UInt32 value, int bytes )
{
    for ( int i=0; i<bytes; ++i )
        out += (char) ( ( value >> ( 8 * i ) ) & 0xFF );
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
    , m_slice()
    , m_preRoll()
    , m_utterance()
    , m_voicedFrames( 0 )
    , m_speaking( false )
{
}

/*-------------------------------------------------------------------------*/

CUtteranceCollector::~CUtteranceCollector()
{
}

/*-------------------------------------------------------------------------*/

bool
CUtteranceCollector::Initialize( UInt32 sampleRate                                  ,
                                 const AUDIO::CVoiceActivitySettings& settings      ,
                                 UInt32 maxUtteranceInMs                            ,
                                 UInt32 minUtteranceInMs                            ,
                                 UInt32 preRollInMs                                 )
{GUCEF_TRACE;

    m_detector.Release();
    m_detector.SetSettings( settings );
    if ( !m_detector.Prepare( sampleRate ) )
        return false;
    m_sampleRate = sampleRate;
    m_sliceFrames = (UInt32) ( ( (UInt64) sampleRate * 10 ) / 1000 );
    m_maxUtteranceFrames = (UInt32) ( ( (UInt64) sampleRate * maxUtteranceInMs ) / 1000 );
    m_minVoicedFrames = (UInt32) ( ( (UInt64) sampleRate * minUtteranceInMs ) / 1000 );
    m_preRollFrames = (UInt32) ( ( (UInt64) sampleRate * preRollInMs ) / 1000 );
    m_slice.clear();
    m_preRoll.clear();
    m_utterance.clear();
    m_voicedFrames = 0;
    m_speaking = false;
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

void
CUtteranceCollector::Process( const Int16* mono, UInt32 frameCount )
{GUCEF_TRACE;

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
            m_voicedFrames = 0;
        }
        m_voicedFrames += frameCount;
        m_utterance.insert( m_utterance.end(), samples.begin(), samples.end() );
        if ( m_utterance.size() >= m_maxUtteranceFrames )
            EndUtterance();
        return;
    }

    if ( m_speaking )
    {
        // the voice stopped (the detector held on for its hangover): the pause belongs to the utterance as its end
        m_utterance.insert( m_utterance.end(), samples.begin(), samples.end() );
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
        MakeWavFile( m_utterance, m_sampleRate, wavFile );
        m_sink->OnUtterance( wavFile, (UInt32) ( ( (UInt64) m_utterance.size() * 1000 ) / m_sampleRate ) );
    }
    m_utterance.clear();
    m_voicedFrames = 0;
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

void
CUtteranceCollector::MakeWavFile( const std::vector< Int16 >& samples, UInt32 sampleRate, CORE::CDynamicBuffer& wavFile )
{GUCEF_TRACE;

    const UInt32 dataBytes = (UInt32) ( samples.size() * 2 );
    std::string header = "RIFF";
    AppendLittleEndian( header, 36 + dataBytes, 4 );
    header += "WAVEfmt ";
    AppendLittleEndian( header, 16, 4 );                // size of the format chunk
    AppendLittleEndian( header, 1, 2 );                 // PCM
    AppendLittleEndian( header, 1, 2 );                 // mono
    AppendLittleEndian( header, sampleRate, 4 );
    AppendLittleEndian( header, sampleRate * 2, 4 );    // bytes per second
    AppendLittleEndian( header, 2, 2 );                 // bytes per frame
    AppendLittleEndian( header, 16, 2 );                // bits per sample
    header += "data";
    AppendLittleEndian( header, dataBytes, 4 );

    wavFile.Clear( false );
    wavFile.Append( header.data(), (UInt32) header.size() );
    for ( size_t i=0; i<samples.size(); ++i )
    {
        const UInt16 sample = (UInt16) samples[ i ];
        const char bytes[ 2 ] = { (char) ( sample & 0xFF ), (char) ( ( sample >> 8 ) & 0xFF ) };
        wavFile.Append( bytes, 2 );
    }
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
