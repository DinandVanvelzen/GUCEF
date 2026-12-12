/*
 *  codecspluginLZ4_TestApp: tests of the Lz4 codec plugin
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestLz4Support.h"
#include "TestLz4Codec.h"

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

using namespace GUCEF;
using namespace LZ4TEST;

/*-------------------------------------------------------------------------*/

/** Encodes and decodes the frame format through partial write outputs, the decoded data must be the original */
static void
CheckFrameRoundTrip( CORE::CCodecRegistry::TICodecPtr& codec ,
                     const CORE::CDynamicBuffer& original    ,
                     UInt32 maxBytesPerWrite                 )
{GUCEF_TRACE;

    CORE::CDynamicBuffer inputBuffer( original );
    CORE::CDynamicBufferAccess input( inputBuffer );

    CORE::CDynamicBuffer compressed;
    CPartialWriteBufferAccess compressedAccess( compressed, maxBytesPerWrite );
    ASSERT_TRUE( codec->Encode( input, compressedAccess ) );
    ASSERT_TRUE( compressed.GetDataSize() > 0 );

    compressedAccess.Setpos( 0 );
    CORE::CDynamicBuffer decompressed;
    CPartialWriteBufferAccess decompressedAccess( decompressed, maxBytesPerWrite );
    ASSERT_TRUE( codec->Decode( compressedAccess, decompressedAccess ) );
    ASSERT_TRUE( BuffersAreEqual( original, decompressed ) );

    if ( maxBytesPerWrite < original.GetDataSize() )
    {
        // the test exercised partial writes of the decoder output
        ASSERT_TRUE( decompressedAccess.GetPartialWriteCount() > 0 );
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CValueList
BlockDecodeParams( UInt32 decodedSize )
{GUCEF_TRACE;

    CORE::CValueList params;
    params.Set( "decodedSize", CORE::CVariant( decodedSize ) );
    return params;
}

/*-------------------------------------------------------------------------*/

static void
PerformLz4FrameCodecTests( CORE::CCodecRegistry::TICodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the lz4 frame codec with its parameters" )
        try
        {
            ASSERT_TRUE( "lz4" == codec->GetType() );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_ENCODE ) );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_DECODE ) );

            CORE::CCodecParameterInfoList info;
            codec->GetParameterInfo( info );
            ASSERT_TRUE( 1 == info.size() );
            if ( 1 == info.size() )
                ASSERT_TRUE( "level" == info[ 0 ].GetName() && !info[ 0 ].GetIsRequired() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Data of many sizes survives a frame round trip" )
        try
        {
            static const UInt32 sizes[] = { 0, 1, 2, 100, 4095, 65535, 65536, 65537, 262143, 262144, 262145, 524288, 1000000, 3 * 1024 * 1024 + 11 };
            for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++i )
            {
                CORE::CDynamicBuffer original;
                CreateCompressibleTestData( original, sizes[ i ], i );
                CheckFrameRoundTrip( codec, original, 0xFFFFFFFF );
                CheckFrameRoundTrip( codec, original, 1000 );
            }

            // data that does not compress is stored in uncompressed blocks and must come back as it went in
            CORE::CDynamicBuffer random;
            CreateRandomTestData( random, 600000, 3 );
            CheckFrameRoundTrip( codec, random, 4097 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Compressible data gets smaller and frame compression is deterministic" )
        try
        {
            CORE::CDynamicBuffer original;
            CreateCompressibleTestData( original, 1000000, 5 );
            CORE::CDynamicBuffer first, second, decoded;
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), first ) );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), second ) );
            ASSERT_TRUE( first.GetDataSize() < original.GetDataSize() );
            ASSERT_TRUE( BuffersAreEqual( first, second ) );
            ASSERT_TRUE( RunCodec( codec, false, first, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( original, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Frame compression levels reach the plugin" )
        try
        {
            CORE::CDynamicBuffer original;
            CreateCompressibleTestData( original, 1500000, 9 );

            static const Int32 levels[] = { -20, -1, 0, 1, 9, 12 };
            CORE::CDynamicBuffer outputByLevel[ 6 ];
            CORE::CDynamicBuffer defaultOutput, decoded;
            for ( UInt32 i=0; i<sizeof( levels ) / sizeof( levels[ 0 ] ); ++i )
            {
                CORE::CValueList params;
                params.Set( "level", CORE::CVariant( levels[ i ] ) );
                ASSERT_TRUE( RunCodec( codec, true, original, params, outputByLevel[ i ] ) );
                ASSERT_TRUE( RunCodec( codec, false, outputByLevel[ i ], CORE::CValueList(), decoded ) );
                ASSERT_TRUE( BuffersAreEqual( original, decoded ) );
            }

            // a high compression level gives smaller output than the fast mode
            ASSERT_TRUE( outputByLevel[ 5 ].GetDataSize() <= outputByLevel[ 2 ].GetDataSize() );
            ASSERT_TRUE( outputByLevel[ 4 ].GetDataSize() <= outputByLevel[ 2 ].GetDataSize() );

            // the default is level 0
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), defaultOutput ) );
            ASSERT_TRUE( BuffersAreEqual( defaultOutput, outputByLevel[ 2 ] ) );

            // a level as text, and as an unsigned number
            CORE::CValueList asText;
            asText.Set( "level", CORE::CVariant( "9" ) );
            CORE::CValueList asUnsigned;
            asUnsigned.Set( "level", CORE::CVariant( (UInt32) 9 ) );
            CORE::CDynamicBuffer textOutput, unsignedOutput;
            ASSERT_TRUE( RunCodec( codec, true, original, asText, textOutput ) );
            ASSERT_TRUE( RunCodec( codec, true, original, asUnsigned, unsignedOutput ) );
            ASSERT_TRUE( BuffersAreEqual( textOutput, outputByLevel[ 4 ] ) );
            ASSERT_TRUE( BuffersAreEqual( unsignedOutput, outputByLevel[ 4 ] ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A level LZ4 does not have is refused" )
        try
        {
            CORE::CDynamicBuffer original, output;
            CreateCompressibleTestData( original, 1000, 1 );

            CORE::CValueList tooHigh;
            tooHigh.Set( "level", CORE::CVariant( (Int32) 13 ) );
            ASSERT_FALSE( RunCodec( codec, true, original, tooHigh, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            CORE::CValueList tooLow;
            tooLow.Set( "level", CORE::CVariant( (Int32) -70000 ) );
            ASSERT_FALSE( RunCodec( codec, true, original, tooLow, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            CORE::CValueList notANumber;
            notANumber.Set( "level", CORE::CVariant( "fast" ) );
            ASSERT_FALSE( RunCodec( codec, true, original, notANumber, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            // parameters that other codecs have are ignored
            CORE::CDynamicBuffer compressed;
            CORE::CValueList unknown;
            unknown.Set( "key", CORE::CVariant( "value" ) );
            ASSERT_TRUE( RunCodec( codec, true, original, unknown, compressed ) );
            ASSERT_TRUE( RunCodec( codec, false, compressed, unknown, output ) );
            ASSERT_TRUE( BuffersAreEqual( original, output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Frames written one after the other decode as one stream" )
        try
        {
            CORE::CDynamicBuffer a, b, c, compressedA, compressedB, compressedC, joined, expected, decoded;
            CreateCompressibleTestData( a, 300000, 1 );
            CreateCompressibleTestData( b, 0, 2 );
            CreateRandomTestData( c, 70000, 3 );
            ASSERT_TRUE( RunCodec( codec, true, a, CORE::CValueList(), compressedA ) );
            ASSERT_TRUE( RunCodec( codec, true, b, CORE::CValueList(), compressedB ) );
            ASSERT_TRUE( RunCodec( codec, true, c, CORE::CValueList(), compressedC ) );

            joined.Append( compressedA );
            joined.Append( compressedB );
            joined.Append( compressedC );
            expected.Append( a );
            expected.Append( c );

            ASSERT_TRUE( RunCodec( codec, false, joined, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Truncated, damaged and foreign frame input is refused" )
        try
        {
            CORE::CDynamicBuffer original, compressed, output;
            CreateCompressibleTestData( original, 400000, 4 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );
            const UInt32 compressedSize = compressed.GetDataSize();
            ASSERT_TRUE( compressedSize > 100 );

            // no input at all: there is no frame
            CORE::CDynamicBuffer empty;
            ASSERT_FALSE( RunCodec( codec, false, empty, CORE::CValueList(), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );

            // every shortened form of the frame ends too early
            for ( UInt32 cut = 1; cut < compressedSize; cut += ( compressedSize / 40 ) + 1 )
            {
                CORE::CDynamicBuffer truncated;
                truncated.CopyFrom( cut, compressed.GetConstBufferPtr() );
                ASSERT_FALSE( RunCodec( codec, false, truncated, CORE::CValueList(), output ) );
                ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            }
            CORE::CDynamicBuffer oneByteShort;
            oneByteShort.CopyFrom( compressedSize - 1, compressed.GetConstBufferPtr() );
            ASSERT_FALSE( RunCodec( codec, false, oneByteShort, CORE::CValueList(), output ) );

            // not a frame
            CORE::CDynamicBuffer text;
            AppendText( text, "this is definitely not an lz4 frame, not at all, not even close to one" );
            ASSERT_FALSE( RunCodec( codec, false, text, CORE::CValueList(), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            // a frame followed by something that is not a frame
            CORE::CDynamicBuffer trailing( compressed );
            AppendText( trailing, "trailing bytes" );
            ASSERT_FALSE( RunCodec( codec, false, trailing, CORE::CValueList(), output ) );

            // the checksum of the content is the last four bytes before nothing: a flipped bit there is caught
            CORE::CDynamicBuffer badChecksum( compressed );
            badChecksum.AsTypePtr< UInt8 >()[ compressedSize - 1 ] ^= 0x01;
            ASSERT_FALSE( RunCodec( codec, false, badChecksum, CORE::CValueList(), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );

            // a flipped bit in the middle of the compressed data is caught by the checksum, or by the format
            CORE::CDynamicBuffer badData( compressed );
            badData.AsTypePtr< UInt8 >()[ compressedSize / 2 ] ^= 0x10;
            ASSERT_FALSE( RunCodec( codec, false, badData, CORE::CValueList(), output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Flipped bytes never crash the frame decoder" )
        try
        {
            CORE::CDynamicBuffer original, compressed, output;
            CreateCompressibleTestData( original, 200000, 6 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );

            UInt32 refused = 0;
            UInt32 state = 4242;
            for ( UInt32 i=0; i<300; ++i )
            {
                state = state * 1664525 + 1013904223;
                CORE::CDynamicBuffer damaged( compressed );
                UInt32 position = ( state >> 8 ) % damaged.GetDataSize();
                damaged.AsTypePtr< UInt8 >()[ position ] ^= (UInt8) ( 1 + ( state & 0x7F ) );
                // the frame has a content checksum: a flip anywhere is refused
                if ( !RunCodec( codec, false, damaged, CORE::CValueList(), output ) )
                    ++refused;
            }
            ASSERT_TRUE( 300 == refused );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformLz4BlockCodecTests( CORE::CCodecRegistry::TICodecPtr& codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the lz4-block codec with its parameters" )
        try
        {
            ASSERT_TRUE( "lz4-block" == codec->GetType() );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_ENCODE ) );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_DECODE ) );

            CORE::CCodecParameterInfoList info;
            codec->GetParameterInfo( info );
            ASSERT_TRUE( 2 == info.size() );
            if ( 2 == info.size() )
            {
                ASSERT_TRUE( "level" == info[ 0 ].GetName() && !info[ 0 ].GetIsRequired() );
                ASSERT_TRUE( "decodedSize" == info[ 1 ].GetName() && info[ 1 ].GetIsRequired() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Data of many sizes survives a block round trip at every level" )
        try
        {
            static const UInt32 sizes[] = { 0, 1, 2, 12, 13, 100, 4095, 65536, 1000000, 3 * 1024 * 1024 + 11 };
            static const Int32 levels[] = { -9, 0, 1, 9, 12 };
            for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++i )
            {
                CORE::CDynamicBuffer original;
                CreateCompressibleTestData( original, sizes[ i ], i );
                for ( UInt32 l=0; l<sizeof( levels ) / sizeof( levels[ 0 ] ); ++l )
                {
                    // the high compression levels are slow: the largest input only gets the fast modes
                    if ( sizes[ i ] > 1000000 && levels[ l ] > 1 )
                        continue;

                    CORE::CValueList params;
                    params.Set( "level", CORE::CVariant( levels[ l ] ) );
                    CORE::CDynamicBuffer compressed, decoded;
                    ASSERT_TRUE( RunCodec( codec, true, original, params, compressed ) );
                    ASSERT_TRUE( compressed.GetDataSize() > 0 );
                    ASSERT_TRUE( RunCodec( codec, false, compressed, BlockDecodeParams( sizes[ i ] ), decoded ) );
                    ASSERT_TRUE( BuffersAreEqual( original, decoded ) );
                    if ( sizes[ i ] >= 1000000 )
                        ASSERT_TRUE( compressed.GetDataSize() < original.GetDataSize() );
                }
            }

            // data that does not compress comes back as it went in
            CORE::CDynamicBuffer random, compressed, decoded;
            CreateRandomTestData( random, 300000, 3 );
            ASSERT_TRUE( RunCodec( codec, true, random, CORE::CValueList(), compressed ) );
            ASSERT_TRUE( RunCodec( codec, false, compressed, BlockDecodeParams( 300000 ), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( random, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Block compression is deterministic and a high level is not larger than the fast mode" )
        try
        {
            CORE::CDynamicBuffer original, first, second, fast, high;
            CreateCompressibleTestData( original, 800000, 5 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), first ) );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), second ) );
            ASSERT_TRUE( BuffersAreEqual( first, second ) );

            CORE::CValueList highParams;
            highParams.Set( "level", CORE::CVariant( (Int32) 9 ) );
            ASSERT_TRUE( RunCodec( codec, true, original, highParams, high ) );
            ASSERT_TRUE( high.GetDataSize() <= first.GetDataSize() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A block needs its decoded size and is refused when it does not match" )
        try
        {
            CORE::CDynamicBuffer original, compressed, output;
            CreateCompressibleTestData( original, 50000, 8 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );

            // no decodedSize
            ASSERT_FALSE( RunCodec( codec, false, compressed, CORE::CValueList(), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_MISSING_PARAMETER == codec->GetLastStatus() );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            // too small, too large, zero
            ASSERT_FALSE( RunCodec( codec, false, compressed, BlockDecodeParams( 49999 ), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            ASSERT_FALSE( RunCodec( codec, false, compressed, BlockDecodeParams( 50001 ), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            ASSERT_FALSE( RunCodec( codec, false, compressed, BlockDecodeParams( 0 ), output ) );

            // a size that is not a size
            CORE::CValueList negative;
            negative.Set( "decodedSize", CORE::CVariant( (Int32) -5 ) );
            ASSERT_FALSE( RunCodec( codec, false, compressed, negative, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );
            CORE::CValueList huge;
            huge.Set( "decodedSize", CORE::CVariant( (UInt64) 5000000000ULL ) );
            ASSERT_FALSE( RunCodec( codec, false, compressed, huge, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );
            CORE::CValueList text;
            text.Set( "decodedSize", CORE::CVariant( "many" ) );
            ASSERT_FALSE( RunCodec( codec, false, compressed, text, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            // as text and as a 64 bit number
            CORE::CValueList asText;
            asText.Set( "decodedSize", CORE::CVariant( "50000" ) );
            ASSERT_TRUE( RunCodec( codec, false, compressed, asText, output ) );
            ASSERT_TRUE( BuffersAreEqual( original, output ) );
            CORE::CValueList as64;
            as64.Set( "decodedSize", CORE::CVariant( (UInt64) 50000 ) );
            ASSERT_TRUE( RunCodec( codec, false, compressed, as64, output ) );
            ASSERT_TRUE( BuffersAreEqual( original, output ) );

            // encoding does not need it
            CORE::CDynamicBuffer again;
            ASSERT_TRUE( RunCodec( codec, true, original, BlockDecodeParams( 3 ), again ) );
            ASSERT_TRUE( BuffersAreEqual( compressed, again ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Truncated, damaged and foreign block input is refused" )
        try
        {
            CORE::CDynamicBuffer original, compressed, output;
            CreateCompressibleTestData( original, 300000, 4 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );
            const UInt32 compressedSize = compressed.GetDataSize();
            ASSERT_TRUE( compressedSize > 100 );

            // no input, but a size to produce
            CORE::CDynamicBuffer empty;
            ASSERT_FALSE( RunCodec( codec, false, empty, BlockDecodeParams( 300000 ), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );

            // a shortened block gives less than what the size says
            for ( UInt32 cut = 1; cut < compressedSize; cut += ( compressedSize / 40 ) + 1 )
            {
                CORE::CDynamicBuffer truncated;
                truncated.CopyFrom( cut, compressed.GetConstBufferPtr() );
                ASSERT_FALSE( RunCodec( codec, false, truncated, BlockDecodeParams( 300000 ), output ) );
                ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            }

            // text is not a block that gives that many bytes
            CORE::CDynamicBuffer text;
            AppendText( text, "this is definitely not an lz4 block, not at all, not even close to one" );
            ASSERT_FALSE( RunCodec( codec, false, text, BlockDecodeParams( 300000 ), output ) );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            // flipped bytes: the outcome is open (a flipped literal still decodes), only a crash or a hang would be wrong
            UInt32 refused = 0;
            UInt32 state = 4242;
            for ( UInt32 i=0; i<300; ++i )
            {
                state = state * 1664525 + 1013904223;
                CORE::CDynamicBuffer damaged( compressed );
                UInt32 position = ( state >> 8 ) % damaged.GetDataSize();
                damaged.AsTypePtr< UInt8 >()[ position ] ^= (UInt8) ( 1 + ( state & 0x7F ) );
                if ( !RunCodec( codec, false, damaged, BlockDecodeParams( 300000 ), output ) )
                    ++refused;
            }
            ASSERT_TRUE( refused > 0 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformLz4CodecTests( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr frameCodec;
    CORE::CCodecRegistry::TICodecPtr blockCodec;
    if ( !GetCodec( "lz4", frameCodec ) || !GetCodec( "lz4-block", blockCodec ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "lz4 codec plugin TESTS skipped: codecspluginLZ4 is not available" );
        GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the lz4 and lz4-block codecs" )
            ERRORHERE;
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    PerformLz4FrameCodecTests( frameCodec );
    PerformLz4BlockCodecTests( blockCodec );
}

/*-------------------------------------------------------------------------*/
