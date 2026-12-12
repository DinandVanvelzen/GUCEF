/*
 *  codecspluginZSTD_TestApp: tests of the Zstd codec plugin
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

#include "TestZstdSupport.h"
#include "TestZstdCodec.h"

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
using namespace ZSTDTEST;

/*-------------------------------------------------------------------------*/

/** Encodes and decodes through partial write outputs, the decoded data must be the original */
static void
CheckRoundTrip( CORE::CCodecRegistry::TICodecPtr& codec ,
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
    const bool isDecoded = codec->Decode( compressedAccess, decompressedAccess );
    if ( !isDecoded )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Decode of " << original.GetDataSize() << " bytes compressed to " << compressed.GetDataSize() << " failed: " << codec->GetLastErrorMessage() );
    ASSERT_TRUE( isDecoded );
    ASSERT_TRUE( BuffersAreEqual( original, decompressed ) );

    if ( maxBytesPerWrite < original.GetDataSize() )
    {
        // the test exercised partial writes of the decoder output
        ASSERT_TRUE( decompressedAccess.GetPartialWriteCount() > 0 );
    }
}

/*-------------------------------------------------------------------------*/

void
PerformZstdCodecTests( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec;
    if ( !GetCodec( "zstd", codec ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "zstd codec plugin TESTS skipped: codecspluginZSTD is not available" );
        GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the zstd codec" )
            ERRORHERE;
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the zstd codec with its parameters" )
        try
        {
            ASSERT_TRUE( "zstd" == codec->GetType() );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_ENCODE ) );
            ASSERT_TRUE( 0 != ( codec->GetCapabilities() & GUCEF_CODEC_CAPABILITY_DECODE ) );

            CORE::CCodecParameterInfoList info;
            codec->GetParameterInfo( info );
            ASSERT_TRUE( 2 == info.size() );
            if ( 2 == info.size() )
            {
                ASSERT_TRUE( "level" == info[ 0 ].GetName() && !info[ 0 ].GetIsRequired() );
                ASSERT_TRUE( "windowLogMax" == info[ 1 ].GetName() && !info[ 1 ].GetIsRequired() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Data of many sizes survives a round trip" )
        try
        {
            static const UInt32 sizes[] = { 0, 1, 2, 100, 4095, 131071, 131072, 131073, 262144, 1000000, 4 * 1024 * 1024, 3 * 1024 * 1024 + 11 };
            for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++i )
            {
                CORE::CDynamicBuffer original;
                CreateCompressibleTestData( original, sizes[ i ], i );
                CheckRoundTrip( codec, original, 0xFFFFFFFF );
                CheckRoundTrip( codec, original, 1000 );
            }

            // data that does not compress is stored in raw blocks and must come back as it went in
            CORE::CDynamicBuffer random;
            CreateRandomTestData( random, 600000, 3 );
            CheckRoundTrip( codec, random, 4097 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Compressible data gets smaller and compression is deterministic" )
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

    GUCEF_TESTFW_TESTCASE( "Test: Compression levels reach the plugin" )
        try
        {
            CORE::CDynamicBuffer original;
            CreateCompressibleTestData( original, 1500000, 9 );

            static const Int32 levels[] = { -7, -1, 1, 3, 9, 19 };
            CORE::CDynamicBuffer sizesByLevel[ 6 ];
            CORE::CDynamicBuffer defaultOutput, decoded;
            for ( UInt32 i=0; i<sizeof( levels ) / sizeof( levels[ 0 ] ); ++i )
            {
                CORE::CValueList params;
                params.Set( "level", CORE::CVariant( levels[ i ] ) );
                ASSERT_TRUE( RunCodec( codec, true, original, params, sizesByLevel[ i ] ) );
                ASSERT_TRUE( RunCodec( codec, false, sizesByLevel[ i ], CORE::CValueList(), decoded ) );
                ASSERT_TRUE( BuffersAreEqual( original, decoded ) );
            }

            // a high level gives smaller output than the fastest one
            ASSERT_TRUE( sizesByLevel[ 5 ].GetDataSize() <= sizesByLevel[ 0 ].GetDataSize() );
            ASSERT_TRUE( sizesByLevel[ 5 ].GetDataSize() <= sizesByLevel[ 2 ].GetDataSize() );

            // the default is level 3
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), defaultOutput ) );
            ASSERT_TRUE( BuffersAreEqual( defaultOutput, sizesByLevel[ 3 ] ) );

            // a level as text, and as an unsigned number
            CORE::CValueList asText;
            asText.Set( "level", CORE::CVariant( "9" ) );
            CORE::CValueList asUnsigned;
            asUnsigned.Set( "level", CORE::CVariant( (UInt32) 9 ) );
            CORE::CDynamicBuffer textOutput, unsignedOutput;
            ASSERT_TRUE( RunCodec( codec, true, original, asText, textOutput ) );
            ASSERT_TRUE( RunCodec( codec, true, original, asUnsigned, unsignedOutput ) );
            ASSERT_TRUE( BuffersAreEqual( textOutput, sizesByLevel[ 4 ] ) );
            ASSERT_TRUE( BuffersAreEqual( unsignedOutput, sizesByLevel[ 4 ] ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A level or window zstd does not have is refused" )
        try
        {
            CORE::CDynamicBuffer original, output;
            CreateCompressibleTestData( original, 1000, 1 );

            CORE::CValueList tooHigh;
            tooHigh.Set( "level", CORE::CVariant( (Int32) 23 ) );
            ASSERT_FALSE( RunCodec( codec, true, original, tooHigh, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            CORE::CValueList tooLow;
            tooLow.Set( "level", CORE::CVariant( (Int32) -100000000 ) );
            ASSERT_FALSE( RunCodec( codec, true, original, tooLow, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            CORE::CValueList notANumber;
            notANumber.Set( "level", CORE::CVariant( "fast" ) );
            ASSERT_FALSE( RunCodec( codec, true, original, notANumber, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            CORE::CDynamicBuffer compressed;
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );
            CORE::CValueList badWindow;
            badWindow.Set( "windowLogMax", CORE::CVariant( (Int32) 3 ) );
            ASSERT_FALSE( RunCodec( codec, false, compressed, badWindow, output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_PARAMETER == codec->GetLastStatus() );

            // parameters that other codecs have are ignored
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

    GUCEF_TESTFW_TESTCASE( "Test: windowLogMax limits the window a frame may ask for" )
        try
        {
            // the default level uses a window of 2 MiB or more for this much data
            CORE::CDynamicBuffer original, compressed, decoded;
            CreateCompressibleTestData( original, 4 * 1024 * 1024, 2 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );

            CORE::CValueList small;
            small.Set( "windowLogMax", CORE::CVariant( (Int32) 10 ) );
            ASSERT_FALSE( RunCodec( codec, false, compressed, small, decoded ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );

            CORE::CValueList large;
            large.Set( "windowLogMax", CORE::CVariant( (Int32) 27 ) );
            ASSERT_TRUE( RunCodec( codec, false, compressed, large, decoded ) );
            if ( CORE::GUCEF_CODEC_STATUS_OK != codec->GetLastStatus() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "windowLogMax test: " << codec->GetLastErrorMessage() );
            ASSERT_TRUE( BuffersAreEqual( original, decoded ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: Truncated, damaged and foreign input is refused" )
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
            AppendText( text, "this is definitely not a zstd frame, not at all, not even close to one" );
            ASSERT_FALSE( RunCodec( codec, false, text, CORE::CValueList(), output ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            ASSERT_FALSE( codec->GetLastErrorMessage().IsNULLOrEmpty() );

            // a frame followed by something that is not a frame
            CORE::CDynamicBuffer trailing( compressed );
            AppendText( trailing, "trailing bytes" );
            ASSERT_FALSE( RunCodec( codec, false, trailing, CORE::CValueList(), output ) );

            // the magic number of a frame and nothing else
            CORE::CDynamicBuffer magicOnly;
            AppendUInt32( magicOnly, 0xFD2FB528 );
            ASSERT_FALSE( RunCodec( codec, false, magicOnly, CORE::CValueList(), output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Flipped bytes never crash the decoder" )
        try
        {
            CORE::CDynamicBuffer original, compressed, output;
            CreateCompressibleTestData( original, 200000, 6 );
            ASSERT_TRUE( RunCodec( codec, true, original, CORE::CValueList(), compressed ) );

            // the magic number of the frame
            for ( UInt32 position=0; position<4; ++position )
            {
                CORE::CDynamicBuffer damaged( compressed );
                damaged.AsTypePtr< UInt8 >()[ position ] ^= 0x01;
                ASSERT_FALSE( RunCodec( codec, false, damaged, CORE::CValueList(), output ) );
                ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
            }

            // anywhere in the frame: without a checksum a flipped literal still decodes, so the outcome is open and
            // only a crash or a hang would be wrong
            UInt32 state = 4242;
            for ( UInt32 i=0; i<300; ++i )
            {
                state = state * 1664525 + 1013904223;
                CORE::CDynamicBuffer damaged( compressed );
                UInt32 position = ( state >> 8 ) % damaged.GetDataSize();
                damaged.AsTypePtr< UInt8 >()[ position ] ^= (UInt8) ( 1 + ( state & 0x7F ) );
                RunCodec( codec, false, damaged, CORE::CValueList(), output );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
