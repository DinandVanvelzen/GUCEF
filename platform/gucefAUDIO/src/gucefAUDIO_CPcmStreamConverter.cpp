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

#ifndef GUCEF_AUDIO_CAUDIOCONVERTER_H
#include "gucefAUDIO_CAudioConverter.h"
#define GUCEF_AUDIO_CAUDIOCONVERTER_H
#endif /* GUCEF_AUDIO_CAUDIOCONVERTER_H ? */

#include "gucefAUDIO_CPcmStreamConverter.h"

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

/** The frames of output a stream of 'framesIn' input frames has at the end: never more than this is given out */
static UInt64
TargetFramesOut( UInt64 framesIn, UInt32 inputRate, UInt32 outputRate )
{
    return ( ( framesIn * outputRate ) + inputRate - 1 ) / inputRate;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPcmStreamConverter::CPcmStreamConverter( void )
    : m_inputFormat()
    , m_outputRate( 0 )
    , m_resampler()
    , m_matrix()
    , m_samples()
    , m_mono()
    , m_pending()
    , m_framesIn( 0 )
    , m_framesOut( 0 )
    , m_configured( false )
{
}

/*-------------------------------------------------------------------------*/

CPcmStreamConverter::~CPcmStreamConverter()
{
}

/*-------------------------------------------------------------------------*/

bool
CPcmStreamConverter::Configure( const CAudioFormat& inputFormat, UInt32 outputRate )
{GUCEF_TRACE;

    m_configured = false;
    m_pending.clear();
    m_framesIn = 0;
    m_framesOut = 0;

    if ( !inputFormat.IsValid() || 0 == outputRate )
        return false;

    m_inputFormat = inputFormat;
    m_outputRate = outputRate;

    // the channels of the input go to one channel of mono float
    const CAudioFormat mono( inputFormat.GetSampleRate(), 1, SAMPLETYPE_FLOAT32 );
    if ( !CAudioConverter::BuildChannelMatrix( inputFormat, mono, m_matrix ) )
        return false;

    if ( inputFormat.GetSampleRate() != outputRate && !m_resampler.Configure( 1, (Float64) inputFormat.GetSampleRate(), (Float64) outputRate ) )
        return false;
    m_resampler.Reset();
    m_configured = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPcmStreamConverter::IsConfigured( void ) const
{
    return m_configured;
}

/*-------------------------------------------------------------------------*/

bool
CPcmStreamConverter::Process( const void* interleaved, UInt32 frameCount, GUCEF::vector< Float32 >& output )
{GUCEF_TRACE;

    if ( !m_configured || ( GUCEF_NULL == interleaved && frameCount > 0 ) )
        return false;
    if ( 0 == frameCount )
        return true;

    const UInt32 channels = m_inputFormat.GetChannelCount();
    const UInt64 sampleCount = (UInt64) frameCount * channels;

    m_samples.resize( (size_t) sampleCount );
    CAudioConverter::ConvertToFloat32( interleaved, m_inputFormat.GetSampleType(), &m_samples[ 0 ], sampleCount );

    const Float32* mono = &m_samples[ 0 ];
    if ( channels > 1 )
    {
        m_mono.resize( (size_t) frameCount );
        CAudioConverter::RemixChannels( &m_samples[ 0 ], channels, &m_mono[ 0 ], 1, frameCount, m_matrix );
        mono = &m_mono[ 0 ];
    }

    m_framesIn += frameCount;

    if ( m_inputFormat.GetSampleRate() == m_outputRate )
    {
        output.insert( output.end(), mono, mono + frameCount );
        m_framesOut += frameCount;
    }
    else
        Resample( mono, frameCount, output );

    return true;
}

/*-------------------------------------------------------------------------*/

void
CPcmStreamConverter::Resample( const Float32* mono, UInt32 frameCount, GUCEF::vector< Float32 >& output )
{GUCEF_TRACE;

    // the resampler keeps what it needs of the input itself: only the frames it did not take stay between the blocks
    m_pending.insert( m_pending.end(), mono, mono + frameCount );

    const UInt64 target = TargetFramesOut( m_framesIn, m_inputFormat.GetSampleRate(), m_outputRate );
    const Float64 step = m_resampler.GetStep();

    GUCEF::vector< Float32 > made;
    while ( !m_pending.empty() && m_framesOut < target )
    {
        // room for everything the frames that are there can make, and never more than the stream has frames left
        UInt32 capacity = (UInt32) ( (Float64) m_pending.size() / step ) + 2;
        if ( (UInt64) capacity > target - m_framesOut )
            capacity = (UInt32) ( target - m_framesOut );

        made.resize( (size_t) capacity );
        UInt32 consumed = 0;
        UInt32 produced = 0;
        m_resampler.Process( &m_pending[ 0 ], (UInt32) m_pending.size(), consumed, &made[ 0 ], capacity, produced );

        m_pending.erase( m_pending.begin(), m_pending.begin() + consumed );
        output.insert( output.end(), made.begin(), made.begin() + produced );
        m_framesOut += produced;

        if ( 0 == consumed && 0 == produced )
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CPcmStreamConverter::Flush( GUCEF::vector< Float32 >& output )
{GUCEF_TRACE;

    if ( !m_configured || m_inputFormat.GetSampleRate() == m_outputRate )
        return;

    // the resampler needs the frames around the last output positions before it can make them: silence stands in for
    // the audio that does not come anymore, and the frames beyond the length the stream has are left out
    const UInt64 target = TargetFramesOut( m_framesIn, m_inputFormat.GetSampleRate(), m_outputRate );
    if ( m_framesOut < target )
    {
        const UInt32 blockFrames = 256;
        GUCEF::vector< Float32 > silence( blockFrames, 0.0f );
        UInt64 rounds = ( target - m_framesOut ) + 64;
        while ( m_framesOut < target && rounds > 0 )
        {
            Resample( &silence[ 0 ], blockFrames, output );
            --rounds;
        }
    }
    m_pending.clear();
}

/*-------------------------------------------------------------------------*/

void
CPcmStreamConverter::Reset( void )
{GUCEF_TRACE;

    m_resampler.Reset();
    m_pending.clear();
    m_framesIn = 0;
    m_framesOut = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
