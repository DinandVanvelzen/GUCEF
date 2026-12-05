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

#ifndef GUCEF_AUDIO_CPCMSTREAMCONVERTER_H
#include "gucefAUDIO_CPcmStreamConverter.h"
#define GUCEF_AUDIO_CPCMSTREAMCONVERTER_H
#endif /* GUCEF_AUDIO_CPCMSTREAMCONVERTER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAudioVoiceSignals.h"
#include "TestAudioPcmStreamConverter.h"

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

typedef GUCEF::vector< Float32 > TFloats;
typedef GUCEF::vector< Int16 > TInt16s;
typedef GUCEF::vector< UInt8 > TBytes;

/** The value with two decimals, for the log */
CORE::CString
Fixed( Float64 value, UInt32 decimals = 2 )
{
    Float64 scale = 1.0;
    for ( UInt32 i=0; i<decimals; ++i )
        scale *= 10.0;
    const bool negative = value < 0.0;
    const Int64 scaled = (Int64) floor( fabs( value ) * scale + 0.5 );
    CORE::CString text = CORE::Int64ToString( scaled / (Int64) scale );
    if ( decimals > 0 )
    {
        CORE::CString fraction = CORE::Int64ToString( scaled % (Int64) scale );
        while ( fraction.Length() < decimals )
            fraction = "0" + fraction;
        text += "." + fraction;
    }
    return negative ? "-" + text : text;
}

/*-------------------------------------------------------------------------*/

/** The frames that a stream of 'framesIn' input frames has at the output: the ratio applied, rounded up */
UInt64
ExpectedFramesOut( UInt64 framesIn, UInt32 inputRate, UInt32 outputRate )
{
    return ( ( framesIn * outputRate ) + inputRate - 1 ) / inputRate;
}

/*-------------------------------------------------------------------------*/

/** The samples of one channel as the interleaved bytes of a float32 mono format */
TBytes
FloatBytes( const TFloats& samples )
{
    TBytes bytes( samples.size() * sizeof( Float32 ) );
    if ( !bytes.empty() )
        memcpy( &bytes[ 0 ], &samples[ 0 ], bytes.size() );
    return bytes;
}

/*-------------------------------------------------------------------------*/

/** Two channels of int16 samples as the interleaved bytes of an int16 stereo format */
TBytes
Int16StereoBytes( const TInt16s& left, const TInt16s& right )
{
    const size_t count = ( left.size() < right.size() ? left.size() : right.size() );
    TBytes bytes( count * 2 * sizeof( Int16 ) );
    for ( size_t i=0; i<count; ++i )
    {
        const Int16 pair[ 2 ] = { left[ i ], right[ i ] };
        memcpy( &bytes[ i * 2 * sizeof( Int16 ) ], pair, sizeof( pair ) );
    }
    return bytes;
}

/*-------------------------------------------------------------------------*/

/**
 *  Converts a whole stream with a converter of its own: 'interleaved' is the stream in 'inputFormat', given a block of
 *  'blockFrames' frames at a time, the end of the stream flushed. False when the converter refuses the formats.
 */
bool
ConvertStream( const AUDIO::CAudioFormat& inputFormat, UInt32 outputRate, const TBytes& interleaved, UInt32 blockFrames, TFloats& output )
{
    AUDIO::CPcmStreamConverter converter;
    if ( !converter.Configure( inputFormat, outputRate ) )
        return false;

    const UInt32 bytesPerFrame = inputFormat.GetBytesPerFrame();
    const UInt32 frameCount = (UInt32) ( interleaved.size() / bytesPerFrame );
    UInt32 offset = 0;
    while ( offset < frameCount )
    {
        UInt32 count = frameCount - offset;
        if ( count > blockFrames )
            count = blockFrames;
        if ( !converter.Process( &interleaved[ (size_t) offset * bytesPerFrame ], count, output ) )
            return false;
        offset += count;
    }
    converter.Flush( output );
    return true;
}

/*-------------------------------------------------------------------------*/

/** True when the two outputs have the same frames within 'tolerance' */
bool
SameOutput( const TFloats& a, const TFloats& b, Float64 tolerance )
{
    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
    {
        if ( fabs( (Float64) a[ i ] - (Float64) b[ i ] ) > tolerance )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The RMS of the samples from 5 ms to 5 ms before the end: away from the ends, where the resampler reaches into silence */
Float64
MiddleRms( const TFloats& x, UInt32 sampleRate )
{
    const size_t edge = (size_t) ( 0.005 * sampleRate );
    if ( x.size() <= edge * 2 )
        return TestVoiceSignals::Rms( x, 0, x.size() );
    return TestVoiceSignals::Rms( x, edge, x.size() - edge * 2 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAudioPcmStreamConverterTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING AudioPcmStreamConverter TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefAUDIO.PcmStreamConverter" );

    GUCEF_TESTFW_TESTCASE( "PcmStreamConverter: A stream of float mono at one rate comes out mono float at the other rate, its length being the input length times the ratio rounded up" )
        try
        {
            const AUDIO::CAudioFormat in44100( 44100, 1, AUDIO::SAMPLETYPE_FLOAT32 );
            const AUDIO::CAudioFormat in22050( 22050, 1, AUDIO::SAMPLETYPE_FLOAT32 );
            const AUDIO::CAudioFormat in48000( 48000, 1, AUDIO::SAMPLETYPE_FLOAT32 );

            // half a second at 44100, a length that does not go off in the ratio
            const UInt32 frames = 10000;
            TFloats tone = TestVoiceSignals::MakeTone( frames, 44100, 440.0, 0.2 );
            const TBytes stream = FloatBytes( tone );

            {
                TFloats output;
                ASSERT_TRUE( ConvertStream( in44100, 48000, stream, 1024, output ) );
                ASSERT_TRUE( output.size() == ExpectedFramesOut( frames, 44100, 48000 ) );
                if ( output.size() != ExpectedFramesOut( frames, 44100, 48000 ) )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: 44100 to 48000 gave " << (UInt64) output.size() << " frames instead of " << ExpectedFramesOut( frames, 44100, 48000 ) );
            }

            {
                // a stream of a whole second at 22050, twice as many output frames as input
                TFloats low = TestVoiceSignals::MakeTone( 20000, 22050, 400.0, 0.2 );
                TFloats output;
                ASSERT_TRUE( ConvertStream( in22050, 48000, FloatBytes( low ), 1024, output ) );
                ASSERT_TRUE( output.size() == ExpectedFramesOut( 20000, 22050, 48000 ) );
            }

            {
                // the other way: 48000 to 22050, fewer output frames than input
                TFloats high = TestVoiceSignals::MakeTone( frames, 48000, 400.0, 0.2 );
                TFloats output;
                ASSERT_TRUE( ConvertStream( in48000, 22050, FloatBytes( high ), 1024, output ) );
                ASSERT_TRUE( output.size() == ExpectedFramesOut( frames, 48000, 22050 ) );
            }

            {
                // a stream shorter than the latency of the resampler still comes out whole
                TFloats shortTone = TestVoiceSignals::MakeTone( 100, 44100, 440.0, 0.2 );
                TFloats output;
                ASSERT_TRUE( ConvertStream( in44100, 48000, FloatBytes( shortTone ), 1024, output ) );
                ASSERT_TRUE( output.size() == ExpectedFramesOut( 100, 44100, 48000 ) );

                TFloats oneFrame = TestVoiceSignals::MakeTone( 1, 44100, 440.0, 0.2 );
                TFloats shortOutput;
                ASSERT_TRUE( ConvertStream( in44100, 48000, FloatBytes( oneFrame ), 1024, shortOutput ) );
                ASSERT_TRUE( shortOutput.size() == ExpectedFramesOut( 1, 44100, 48000 ) );
            }

            {
                // the same rate: the float of the input comes out as it was, and a flush adds nothing
                const UInt32 sameFrames = 2048;
                TFloats flat = TestVoiceSignals::MakeTone( sameFrames, 44100, 440.0, 0.2 );
                TFloats output;
                AUDIO::CPcmStreamConverter converter;
                ASSERT_TRUE( converter.Configure( in44100, 44100 ) );
                ASSERT_TRUE( converter.IsConfigured() );
                ASSERT_TRUE( converter.Process( &flat[ 0 ], sameFrames, output ) );
                converter.Flush( output );
                ASSERT_TRUE( output.size() == sameFrames );
                ASSERT_TRUE( SameOutput( output, flat, 1e-9 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PcmStreamConverter: The output does not depend on how the stream is cut into blocks, whatever the sizes" )
        try
        {
            const AUDIO::CAudioFormat in44100( 44100, 1, AUDIO::SAMPLETYPE_FLOAT32 );
            const UInt32 frames = 8000;

            // a tone and noise: both have content everywhere, so a frame that went missing or came twice shows up
            TBytes streams[ 2 ];
            streams[ 0 ] = FloatBytes( TestVoiceSignals::MakeTone( frames, 44100, 1000.0, 0.25 ) );
            streams[ 1 ] = FloatBytes( TestVoiceSignals::MakeWhiteNoise( frames, 0.15, 4711 ) );

            const UInt32 whole = frames;
            const UInt32 sizes[ 3 ] = { 1, 7, 441 };

            for ( int signal=0; signal<2; ++signal )
            {
                const TBytes& stream = streams[ signal ];

                TFloats reference;
                ASSERT_TRUE( ConvertStream( in44100, 48000, stream, whole, reference ) );
                ASSERT_TRUE( reference.size() == ExpectedFramesOut( frames, 44100, 48000 ) );

                for ( UInt32 s=0; s<3; ++s )
                {
                    TFloats output;
                    ASSERT_TRUE( ConvertStream( in44100, 48000, stream, sizes[ s ], output ) );
                    const bool same = SameOutput( output, reference, 1e-5 );
                    ASSERT_TRUE( same );
                    if ( !same )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: blocks of " << sizes[ s ] << " give another output than the whole stream at once" );
                }

                // blocks of 4410 frames are a tenth of the stream but a tenth that does not go off in it, and the cuts of
                // the blocks are nowhere near the same places as those of the smaller sizes
                TFloats bigger;
                ASSERT_TRUE( ConvertStream( in44100, 48000, stream, 4410, bigger ) );
                ASSERT_TRUE( SameOutput( bigger, reference, 1e-5 ) );
            }

            // the same for a stream that is cut in blocks of a random size, the converter being reused between the streams
            {
                AUDIO::CPcmStreamConverter converter;
                ASSERT_TRUE( converter.Configure( in44100, 48000 ) );
                TestVoiceSignals::CRandom random( 31337 );
                TFloats reference;
                ASSERT_TRUE( ConvertStream( in44100, 48000, streams[ 1 ], whole, reference ) );

                TFloats output;
                UInt32 offset = 0;
                while ( offset < frames )
                {
                    const UInt32 count = 1 + (UInt32) ( random.NextUnit() * 900.0 );
                    const UInt32 taken = ( offset + count > frames ) ? frames - offset : count;
                    ASSERT_TRUE( converter.Process( &streams[ 1 ][ (size_t) offset * sizeof( Float32 ) ], taken, output ) );
                    offset += taken;
                }
                converter.Flush( output );
                const bool same = SameOutput( output, reference, 1e-5 );
                ASSERT_TRUE( same );
                if ( !same )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: blocks of a random size give another output than the whole stream at once" );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PcmStreamConverter: The channels are mixed down, the sample types converted, and a tone keeps its level through the conversion" )
        try
        {
            // int16 stereo at 48000 to mono float at 48000: the average of the channels
            {
                const AUDIO::CAudioFormat stereo48k( 48000, 2, AUDIO::SAMPLETYPE_INT16 );
                const UInt32 frames = 4096;
                TInt16s left( frames ), right( frames );
                for ( UInt32 i=0; i<frames; ++i )
                {
                    left[ i ]  = (Int16) ( 3500.0 * sin( 2.0 * TestVoiceSignals::Pi * 220.0 * i / 48000.0 ) );
                    right[ i ] = (Int16) ( -12000.0 * sin( 2.0 * TestVoiceSignals::Pi * 7000.0 * i / 48000.0 ) );
                }

                TFloats output;
                AUDIO::CPcmStreamConverter converter;
                ASSERT_TRUE( converter.Configure( stereo48k, 48000 ) );
                const TBytes stream = Int16StereoBytes( left, right );
                ASSERT_TRUE( converter.Process( &stream[ 0 ], frames, output ) );
                converter.Flush( output );
                ASSERT_TRUE( output.size() == frames );

                bool mixedDown = ( output.size() == frames );
                for ( UInt32 i=0; i<frames && mixedDown; ++i )
                {
                    const Float64 expected = 0.5 * ( (Float64) left[ i ] + (Float64) right[ i ] ) / 32768.0;
                    mixedDown = fabs( (Float64) output[ i ] - expected ) <= 1e-6;
                }
                ASSERT_TRUE( mixedDown );
            }

            // a 1 kHz tone keeps its level when the rate changes, up as well as down
            {
                const AUDIO::CAudioFormat in44100( 44100, 1, AUDIO::SAMPLETYPE_FLOAT32 );
                const AUDIO::CAudioFormat in48000( 48000, 1, AUDIO::SAMPLETYPE_FLOAT32 );
                const AUDIO::CAudioFormat in16000( 16000, 1, AUDIO::SAMPLETYPE_FLOAT32 );

                const UInt32 frames = 22050;
                const Float64 toneRms = 0.3;

                struct SRatio
                {
                    const AUDIO::CAudioFormat* inputFormat;
                    UInt32 outputRate;
                };

                const SRatio ratios[ 3 ] =
                {
                    { &in44100, 48000 },
                    { &in48000, 44100 },
                    { &in16000, 48000 }
                };

                for ( UInt32 r=0; r<3; ++r )
                {
                    const UInt32 inputRate = ratios[ r ].inputFormat->GetSampleRate();
                    TFloats tone = TestVoiceSignals::MakeTone( frames, inputRate, 1000.0, toneRms );
                    TFloats output;
                    ASSERT_TRUE( ConvertStream( *ratios[ r ].inputFormat, ratios[ r ].outputRate, FloatBytes( tone ), 997, output ) );

                    const Float64 inRms = MiddleRms( tone, inputRate );
                    const Float64 outRms = MiddleRms( output, ratios[ r ].outputRate );
                    const bool level = ( inRms > 0.0 && fabs( outRms - inRms ) < 0.05 * inRms );
                    ASSERT_TRUE( level );
                    if ( !level )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: " << inputRate << " to " << ratios[ r ].outputRate <<
                                    " Hz: the RMS of a 1 kHz tone went from " << Fixed( inRms, 5 ) << " to " << Fixed( outRms, 5 ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PcmStreamConverter: Configure refuses an invalid format and a rate of 0, and nothing is converted before it has been configured" )
        try
        {
            const AUDIO::CAudioFormat in44100( 44100, 1, AUDIO::SAMPLETYPE_FLOAT32 );

            // before it is configured the converter takes no audio
            {
                AUDIO::CPcmStreamConverter converter;
                ASSERT_FALSE( converter.IsConfigured() );
                TFloats output;
                TFloats tone = TestVoiceSignals::MakeTone( 100, 44100, 440.0, 0.2 );
                ASSERT_FALSE( converter.Process( &tone[ 0 ], 100, output ) );
                ASSERT_TRUE( output.empty() );
                converter.Flush( output );
                ASSERT_TRUE( output.empty() );
            }

            {
                AUDIO::CPcmStreamConverter converter;
                const AUDIO::CAudioFormat nothing;
                ASSERT_FALSE( converter.Configure( nothing, 48000 ) );
                const AUDIO::CAudioFormat noRate( 0, 1, AUDIO::SAMPLETYPE_FLOAT32 );
                ASSERT_FALSE( converter.Configure( noRate, 48000 ) );
                const AUDIO::CAudioFormat noChannels( 44100, 0, AUDIO::SAMPLETYPE_FLOAT32 );
                ASSERT_FALSE( converter.Configure( noChannels, 48000 ) );
                const AUDIO::CAudioFormat unknownType( 44100, 1, AUDIO::SAMPLETYPE_UNKNOWN );
                ASSERT_FALSE( converter.Configure( unknownType, 48000 ) );
                ASSERT_FALSE( converter.Configure( in44100, 0 ) );
                ASSERT_FALSE( converter.IsConfigured() );

                // a ratio the resampler does not do
                ASSERT_FALSE( converter.Configure( in44100, 1000 ) );
                ASSERT_FALSE( converter.IsConfigured() );

                TFloats output;
                TFloats tone = TestVoiceSignals::MakeTone( 100, 44100, 440.0, 0.2 );
                ASSERT_FALSE( converter.Process( &tone[ 0 ], 100, output ) );
                ASSERT_TRUE( output.empty() );

                // what is refused does not spoil the converter: after that it does what it is told
                ASSERT_TRUE( converter.Configure( in44100, 48000 ) );
                ASSERT_TRUE( converter.IsConfigured() );
                ASSERT_TRUE( converter.Process( &tone[ 0 ], 100, output ) );
                converter.Flush( output );
                ASSERT_TRUE( output.size() == ExpectedFramesOut( 100, 44100, 48000 ) );
            }

            {
                // audio without samples is allowed, a block of samples without audio is not
                AUDIO::CPcmStreamConverter converter;
                ASSERT_TRUE( converter.Configure( in44100, 48000 ) );
                TFloats output;
                ASSERT_TRUE( converter.Process( GUCEF_NULL, 0, output ) );
                ASSERT_TRUE( output.empty() );
                ASSERT_FALSE( converter.Process( GUCEF_NULL, 10, output ) );
                ASSERT_TRUE( output.empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PcmStreamConverter: A Reset starts the stream over, as if the converter were new" )
        try
        {
            const AUDIO::CAudioFormat in44100( 44100, 1, AUDIO::SAMPLETYPE_FLOAT32 );
            const UInt32 frames = 8000;
            TestVoiceSignals::TSamples noise = TestVoiceSignals::MakeWhiteNoise( frames, 0.15, 2024 );
            const TBytes stream = FloatBytes( noise );

            TFloats reference;
            ASSERT_TRUE( ConvertStream( in44100, 48000, stream, 1024, reference ) );
            ASSERT_TRUE( reference.size() == ExpectedFramesOut( frames, 44100, 48000 ) );

            AUDIO::CPcmStreamConverter converter;
            ASSERT_TRUE( converter.Configure( in44100, 48000 ) );

            // a stream that is stopped halfway, than started over: the same output as a converter of its own
            {
                TFloats half;
                ASSERT_TRUE( converter.Process( &stream[ 0 ], 3000, half ) );
                converter.Reset();

                TFloats output;
                UInt32 offset = 0;
                while ( offset < frames )
                {
                    const UInt32 count = ( frames - offset < 777 ) ? frames - offset : 777;
                    ASSERT_TRUE( converter.Process( &stream[ (size_t) offset * sizeof( Float32 ) ], count, output ) );
                    offset += count;
                }
                converter.Flush( output );
                const bool same = SameOutput( output, reference, 1e-5 );
                ASSERT_TRUE( same );
                if ( !same )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: a stream after a Reset in the middle is not the output of a new converter" );
            }

            // the stream that was flushed is over: after a Reset the converter holds nothing of it anymore
            {
                converter.Reset();
                TFloats output;
                UInt32 offset = 0;
                while ( offset < frames )
                {
                    const UInt32 count = ( frames - offset < 1024 ) ? frames - offset : 1024;
                    ASSERT_TRUE( converter.Process( &stream[ (size_t) offset * sizeof( Float32 ) ], count, output ) );
                    offset += count;
                }
                converter.Flush( output );
                const bool same = SameOutput( output, reference, 1e-5 );
                ASSERT_TRUE( same );
                if ( !same )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: a stream after a flushed stream and a Reset is not the output of a new converter" );
            }

            // Configure starts a stream over too
            {
                TFloats leftOver;
                ASSERT_TRUE( converter.Process( &stream[ 0 ], 1234, leftOver ) );
                ASSERT_TRUE( converter.Configure( in44100, 48000 ) );

                TFloats output;
                UInt32 offset = 0;
                while ( offset < frames )
                {
                    const UInt32 count = ( frames - offset < 601 ) ? frames - offset : 601;
                    ASSERT_TRUE( converter.Process( &stream[ (size_t) offset * sizeof( Float32 ) ], count, output ) );
                    offset += count;
                }
                converter.Flush( output );
                const bool same = SameOutput( output, reference, 1e-5 );
                ASSERT_TRUE( same );
                if ( !same )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PcmStreamConverter: a stream after Configure is not the output of a new converter" );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
