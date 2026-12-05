/*
 *  gucefAUDIO_TestApp: tests of gucefAUDIO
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

#ifndef GUCEFAUDIO_H
#include "gucefAUDIO.h"
#define GUCEFAUDIO_H
#endif /* GUCEFAUDIO_H ? */

#ifndef GUCEF_AUDIO_CUTTERANCECOLLECTOR_H
#include "gucefAUDIO_CUtteranceCollector.h"
#define GUCEF_AUDIO_CUTTERANCECOLLECTOR_H
#endif /* GUCEF_AUDIO_CUTTERANCECOLLECTOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAudioUtteranceCollector.h"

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

/** Collects the utterances */
class CCollectingUtterances : public AUDIO::IUtteranceSink
{
    public:

    CCollectingUtterances( void ) : durations(), startFrames(), files() {}

    virtual void OnUtterance( const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs, UInt64 startFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        durations.push_back( durationInMs );
        startFrames.push_back( startFrame );
        CORE::CDynamicBuffer copy;
        copy.CopyFrom( wavFile, 0 );
        files.push_back( copy );
    }

    std::vector< UInt32 > durations;
    std::vector< UInt64 > startFrames;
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAudioUtteranceCollectorTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING AudioUtteranceCollector TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefAUDIO.UtteranceCollector" );

    GUCEF_TESTFW_TESTCASE( "AudioUtteranceCollector: The hangover is the pause that ends an utterance, also in a silent line, and the pause is not voice" )
        try
        {
            const UInt32 rate = 16000;
            AUDIO::CVoiceActivitySettings settings;
            settings.SetHangoverInMs( 700.0f );
            // a line with noise above the minimum level of the detector, and one that is digitally silent
            const Float32 floors[ 2 ] = { 0.004f, 0.0f };
            for ( int f=0; f<2; ++f )
            {
                std::vector< Float32 > stream;
                UInt32 noise = 777;
                // 0.5 s of line, a word, a 0.4 s pause, a word, 1.5 s of line, a click, 1.5 s of line
                const Float32 seconds[ 7 ] = { 0.5f, 0.5f, 0.4f, 0.5f, 1.5f, 0.03f, 1.5f };
                for ( int part=0; part<7; ++part )
                    for ( UInt32 i=0; i<(UInt32) ( seconds[ part ] * rate ); ++i )
                    {
                        noise = noise * 1103515245u + 12345u;
                        const Float32 line = ( (Float32) ( ( noise >> 16 ) & 0x7FFF ) / 32768.0f - 0.5f ) * floors[ f ];
                        const bool tone = 1 == part || 3 == part || 5 == part;
                        stream.push_back( line + ( tone ? 0.3f * (Float32) sin( 6.283185307179586 * 220.0 * i / rate ) : 0.0f ) );
                    }
                CCollectingUtterances sink;
                AUDIO::CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                collector.Process( &stream[ 0 ], (UInt32) stream.size() );
                ASSERT_FALSE( collector.IsSpeaking() );
                // the short pause is inside the utterance, the click is too little voice however long the pause after it
                ASSERT_TRUE( 1 == sink.durations.size() );
                if ( 1 == sink.durations.size() )
                    ASSERT_TRUE( sink.durations[ 0 ] > 2100 && sink.durations[ 0 ] < 2500 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioUtteranceCollector: A stream of speech is cut into utterances at the pauses, as WAV files; a click is dropped, long speech is cut at the maximum, the end of the stream ends an utterance" )
        try
        {
            const UInt32 rate = 16000;
            const UInt32 slice = rate / 100;             // one analysis frame of the detector: 10 ms
            const UInt32 preRoll = rate / 5;             // the default of 200 ms of audio from before the voice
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
                AUDIO::CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                ASSERT_TRUE( rate == collector.GetSampleRate() );
                ASSERT_TRUE( 0 == collector.GetStreamPosition() && 0 == collector.GetVoicedFrames() );
                ASSERT_FALSE( collector.IsSpeaking() );
                // blocks of an awkward size
                const std::vector< Float32 >& samples = stream.Samples();
                for ( size_t offset=0; offset<samples.size(); offset+=333 )
                {
                    const UInt32 count = (UInt32) ( samples.size() - offset < 333 ? samples.size() - offset : 333 );
                    collector.Process( &samples[ offset ], count );
                    if ( 333 == count )
                    {
                        // only whole analysis frames count, whatever the size of the blocks
                        const UInt64 fed = (UInt64) ( offset + count );
                        ASSERT_TRUE( fed - ( fed % slice ) == collector.GetStreamPosition() );
                    }
                }
                ASSERT_TRUE( samples.size() == collector.GetStreamPosition() );
                collector.Flush();
                ASSERT_TRUE( 2 == sink.durations.size() );
                ASSERT_TRUE( 0 == collector.GetVoicedFrames() && !collector.IsSpeaking() );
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
                    // the utterance starts at the audio from just before the voice, which is 200 ms of silence here
                    const UInt64 voiceStart = rate;
                    ASSERT_TRUE( sink.startFrames[ 0 ] + preRoll >= voiceStart - 3 * slice && sink.startFrames[ 0 ] <= voiceStart );
                    ASSERT_TRUE( sink.startFrames[ 0 ] + frames <= collector.GetStreamPosition() );
                    // the second phrase starts where its tone starts, minus the same pre-roll
                    const UInt64 secondTone = 4 * (UInt64) rate + 320;
                    ASSERT_TRUE( sink.startFrames[ 1 ] + preRoll >= secondTone - 3 * slice && sink.startFrames[ 1 ] <= secondTone );
                    ASSERT_TRUE( sink.startFrames[ 1 ] > sink.startFrames[ 0 ] );
                }
            }

            // speech that goes on is cut at the maximum
            {
                CTestStream stream( rate );
                stream.Silence( 0.5f );
                stream.Tone( 5.0f );
                CCollectingUtterances sink;
                AUDIO::CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings, 2000, 300, 200 ) );
                collector.Process( &stream.Samples()[ 0 ], (UInt32) stream.Samples().size() );
                ASSERT_TRUE( collector.IsSpeaking() );
                ASSERT_TRUE( collector.GetVoicedFrames() > 0 && collector.GetVoicedFrames() <= stream.Samples().size() );
                ASSERT_TRUE( sink.durations.size() >= 2 );
                for ( size_t i=0; i<sink.durations.size(); ++i )
                    ASSERT_TRUE( sink.durations[ i ] <= 2100 );
                for ( size_t i=1; i<sink.startFrames.size(); ++i )
                {
                    // an utterance that was cut at the maximum starts right after the one that was cut
                    const UInt64 frames = sink.startFrames[ i ] - sink.startFrames[ i - 1 ];
                    ASSERT_TRUE( sink.durations[ i - 1 ] == (UInt32) ( ( frames * 1000 ) / rate ) );
                }
                // the end of the stream passes on what is being said
                const size_t before = sink.durations.size();
                collector.Flush();
                ASSERT_TRUE( sink.durations.size() >= before );
                ASSERT_FALSE( collector.IsSpeaking() );
                ASSERT_TRUE( 0 == collector.GetVoicedFrames() );
            }

            // 16 bit samples, a stream that is only silence, an unusable rate
            {
                CCollectingUtterances sink;
                AUDIO::CUtteranceCollector collector( &sink );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                std::vector< Int16 > quiet( rate, 0 );
                collector.Process( &quiet[ 0 ], rate );
                ASSERT_TRUE( rate == collector.GetStreamPosition() );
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

    GUCEF_TESTFW_TESTCASE( "AudioUtteranceCollector: The stream position and the voiced frames of the utterance being collected follow the audio that was fed" )
        try
        {
            const UInt32 rate = 8000;
            const UInt32 slice = rate / 100;
            AUDIO::CVoiceActivitySettings settings;

            // a phrase that is still being held when the audio that was fed stops
            const UInt32 quietFrames = rate / 2;
            const UInt32 voiceFrames = rate;
            const UInt32 tailFrames = rate / 20;

            CTestStream stream( rate );
            stream.Silence( 0.5f );
            stream.Tone( 1.0f );
            stream.Silence( 0.05f );
            ASSERT_TRUE( (size_t) ( quietFrames + voiceFrames + tailFrames ) == stream.Samples().size() );

            CCollectingUtterances sink;
            AUDIO::CUtteranceCollector collector( &sink );
            ASSERT_TRUE( collector.Initialize( rate, settings, 30000, 300, 200 ) );
            ASSERT_TRUE( 0 == collector.GetStreamPosition() && 0 == collector.GetVoicedFrames() );

            const std::vector< Float32 >& samples = stream.Samples();
            size_t offset = 0;
            for ( ; offset < quietFrames; offset+=slice )
                collector.Process( &samples[ offset ], slice );
            // silence so far: nothing is being collected
            ASSERT_TRUE( 0 == collector.GetVoicedFrames() && !collector.IsSpeaking() );
            ASSERT_TRUE( quietFrames == collector.GetStreamPosition() );
            ASSERT_TRUE( sink.durations.empty() );

            UInt32 voicedWhileSpeaking = 0;
            for ( ; offset < quietFrames + voiceFrames; offset+=slice )
            {
                collector.Process( &samples[ offset ], slice );
                if ( collector.IsSpeaking() )
                {
                    // every analysis frame in which voice was heard is counted, and none more than the audio that was fed
                    voicedWhileSpeaking = collector.GetVoicedFrames();
                    ASSERT_TRUE( voicedWhileSpeaking > 0 );
                    ASSERT_TRUE( (UInt64) voicedWhileSpeaking <= (UInt64) offset + slice );
                }
            }
            ASSERT_TRUE( quietFrames + voiceFrames == collector.GetStreamPosition() );
            ASSERT_TRUE( collector.IsSpeaking() );
            const UInt32 voiced = collector.GetVoicedFrames();
            ASSERT_TRUE( voiced > 0 && voiced == voicedWhileSpeaking );

            // the stream ends while the voice is being collected
            collector.Flush();
            ASSERT_TRUE( 1 == sink.durations.size() );
            ASSERT_TRUE( 1 == sink.startFrames.size() );
            // the utterance covers the voice that was counted, and the audio that was fed
            if ( 1 == sink.durations.size() )
            {
                ASSERT_TRUE( sink.durations[ 0 ] >= (UInt32) ( ( (UInt64) voiced * 1000 ) / rate ) );
                ASSERT_TRUE( sink.startFrames[ 0 ] < quietFrames );
                ASSERT_TRUE( sink.startFrames[ 0 ] + ( (UInt64) sink.durations[ 0 ] * rate ) / 1000 <= collector.GetStreamPosition() );
            }
            ASSERT_TRUE( 0 == collector.GetVoicedFrames() && !collector.IsSpeaking() );

            // the position goes on with the audio after it
            collector.Process( &samples[ offset ], tailFrames );
            ASSERT_TRUE( quietFrames + voiceFrames + tailFrames == collector.GetStreamPosition() );

            // a new stream starts the position over
            ASSERT_TRUE( collector.Initialize( rate, settings ) );
            ASSERT_TRUE( 0 == collector.GetStreamPosition() && 0 == collector.GetVoicedFrames() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AudioUtteranceCollector: Nothing is passed on without a sink, an empty block and a stream that is not collected leave the collector idle" )
        try
        {
            const UInt32 rate = 16000;
            AUDIO::CVoiceActivitySettings settings;

            {
                AUDIO::CUtteranceCollector collector( GUCEF_NULL );
                ASSERT_TRUE( collector.Initialize( rate, settings ) );
                CTestStream stream( rate );
                stream.Silence( 0.2f );
                stream.Tone( 1.0f );
                stream.Silence( 1.0f );
                collector.Process( &stream.Samples()[ 0 ], (UInt32) stream.Samples().size() );
                collector.Flush();
                ASSERT_TRUE( stream.Samples().size() == collector.GetStreamPosition() );
                ASSERT_FALSE( collector.IsSpeaking() );
            }

            CCollectingUtterances sink;
            AUDIO::CUtteranceCollector collector( &sink );
            ASSERT_TRUE( collector.Initialize( rate, settings ) );
            collector.Process( (const Float32*) GUCEF_NULL, 0 );
            collector.Process( (const Int16*) GUCEF_NULL, 0 );
            collector.Flush();
            ASSERT_TRUE( sink.durations.empty() );
            ASSERT_TRUE( 0 == collector.GetStreamPosition() );

            // a collector that was not initialized ignores the audio
            AUDIO::CUtteranceCollector idle( &sink );
            std::vector< Float32 > tone( 1000 );
            for ( size_t i=0; i<tone.size(); ++i )
                tone[ i ] = 0.5f * (Float32) sin( i * 0.05 );
            idle.Process( &tone[ 0 ], (UInt32) tone.size() );
            idle.Flush();
            ASSERT_TRUE( sink.durations.empty() && 0 == idle.GetStreamPosition() && 0 == idle.GetVoicedFrames() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
