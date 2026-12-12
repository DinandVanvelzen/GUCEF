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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestLz4Support.h"
#include "TestLz4Frames.h"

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

static const UInt32 Lz4FrameMagic = 0x184D2204;
static const UInt32 Lz4SkippableMagicBase = 0x184D2A50;
static const UInt32 Lz4UncompressedBlockFlag = 0x80000000;

/** The descriptor bytes of the frames of these tests: independent blocks, no checksums, no content size, blocks of up to 64 KiB */
static const UInt8 FrameFlags = 0x60;
static const UInt8 FrameBlockDescriptor = 0x40;
/** The header checksum of the two bytes above: the second byte of the XXH32 hash of them */
static const UInt8 FrameHeaderChecksum = 0x82;

/*-------------------------------------------------------------------------*/

static void
AppendFrameHeader( CORE::CDynamicBuffer& frame, UInt8 headerChecksum )
{GUCEF_TRACE;

    AppendUInt32( frame, Lz4FrameMagic );
    AppendUInt8( frame, FrameFlags );
    AppendUInt8( frame, FrameBlockDescriptor );
    AppendUInt8( frame, headerChecksum );
}

/*-------------------------------------------------------------------------*/

/** A block that is stored as it is: its size with the flag, then the data */
static void
AppendUncompressedBlock( CORE::CDynamicBuffer& frame, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    AppendUInt32( frame, content.GetDataSize() | Lz4UncompressedBlockFlag );
    frame.Append( content );
}

/*-------------------------------------------------------------------------*/

/** A block in the compressed form: its size, then the sequences */
static void
AppendCompressedBlock( CORE::CDynamicBuffer& frame, const CORE::CDynamicBuffer& block )
{GUCEF_TRACE;

    AppendUInt32( frame, block.GetDataSize() );
    frame.Append( block );
}

/*-------------------------------------------------------------------------*/

static void
AppendFrameEnd( CORE::CDynamicBuffer& frame )
{GUCEF_TRACE;

    AppendUInt32( frame, 0 );
}

/*-------------------------------------------------------------------------*/

/**
 *  A block of two sequences written by hand: three literals and a match of ten bytes at an offset of three (which
 *  overlaps what it copies), then the last sequence of five literals. Gives the decoded form in 'decoded'
 */
static void
CreateHandWrittenBlock( CORE::CDynamicBuffer& block, CORE::CDynamicBuffer& decoded )
{GUCEF_TRACE;

    AppendUInt8( block, 0x36 );                     // 3 literals, a match of 6 + 4 bytes
    AppendText( block, "abc" );
    AppendUInt16( block, 3 );                       // the offset: 3 bytes back
    AppendUInt8( block, 0x50 );                     // 5 literals and the end of the block
    AppendText( block, "xyzwq" );

    AppendText( decoded, "abc" );
    for ( UInt32 i=0; i<10; ++i )
        AppendUInt8( decoded, "abc"[ i % 3 ] );
    AppendText( decoded, "xyzwq" );
}

/*-------------------------------------------------------------------------*/

static void
AppendSkippableFrame( CORE::CDynamicBuffer& stream, UInt32 kind, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    AppendUInt32( stream, Lz4SkippableMagicBase + kind );
    AppendUInt32( stream, content.GetDataSize() );
    stream.Append( content );
}

/*-------------------------------------------------------------------------*/

void
PerformLz4FrameTests( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr frameCodec;
    CORE::CCodecRegistry::TICodecPtr blockCodec;
    if ( !GetCodec( "lz4", frameCodec ) || !GetCodec( "lz4-block", blockCodec ) )
    {
        GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the codecs for the hand written frame tests" )
            ERRORHERE;
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Test: A block written by hand decodes, with a match that overlaps its own output" )
        try
        {
            CORE::CDynamicBuffer block, expected, decoded;
            CreateHandWrittenBlock( block, expected );
            CORE::CValueList params;
            params.Set( "decodedSize", CORE::CVariant( expected.GetDataSize() ) );
            ASSERT_TRUE( RunCodec( blockCodec, false, block, params, decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );

            // a block of literals only
            CORE::CDynamicBuffer literals, literalsDecoded;
            AppendUInt8( literals, 0x50 );
            AppendText( literals, "hello" );
            CORE::CValueList literalParams;
            literalParams.Set( "decodedSize", CORE::CVariant( (UInt32) 5 ) );
            ASSERT_TRUE( RunCodec( blockCodec, false, literals, literalParams, literalsDecoded ) );
            ASSERT_TRUE( 5 == literalsDecoded.GetDataSize() && 0 == memcmp( literalsDecoded.GetConstBufferPtr(), "hello", 5 ) );

            // a literal run longer than 15 bytes carries its length in extra bytes
            CORE::CDynamicBuffer longRun, longRunDecoded, longRunExpected;
            AppendUInt8( longRun, 0xF0 );
            AppendUInt8( longRun, 10 );                 // 15 + 10 literals
            for ( UInt32 i=0; i<25; ++i )
            {
                AppendUInt8( longRun, (UInt8) ( 'a' + i ) );
                AppendUInt8( longRunExpected, (UInt8) ( 'a' + i ) );
            }
            CORE::CValueList longParams;
            longParams.Set( "decodedSize", CORE::CVariant( (UInt32) 25 ) );
            ASSERT_TRUE( RunCodec( blockCodec, false, longRun, longParams, longRunDecoded ) );
            ASSERT_TRUE( BuffersAreEqual( longRunExpected, longRunDecoded ) );

            // an offset of zero is not one the format has: whatever the decoder makes of it, it reads no memory that was not written
            CORE::CDynamicBuffer zeroOffset( block );
            zeroOffset.AsTypePtr< UInt8 >()[ 4 ] = 0;
            zeroOffset.AsTypePtr< UInt8 >()[ 5 ] = 0;
            CORE::CDynamicBuffer zeroOffsetDecoded;
            if ( RunCodec( blockCodec, false, zeroOffset, params, zeroOffsetDecoded ) )
            {
                ASSERT_TRUE( 18 == zeroOffsetDecoded.GetDataSize() );
                ASSERT_TRUE( 0 == memcmp( zeroOffsetDecoded.GetConstBufferPtr(), "abc", 3 ) );
                for ( UInt32 i=3; i<13; ++i )
                    ASSERT_TRUE( 0 == zeroOffsetDecoded.AsConstType< UInt8 >( i ) );
            }

            // an offset that reaches before the start of the output
            CORE::CDynamicBuffer farOffset( block );
            farOffset.AsTypePtr< UInt8 >()[ 4 ] = 200;
            ASSERT_FALSE( RunCodec( blockCodec, false, farOffset, params, decoded ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == blockCodec->GetLastStatus() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A frame with an uncompressed block written by hand decodes" )
        try
        {
            CORE::CDynamicBuffer content, frame, decoded;
            AppendText( content, "stored block content of a hand written frame" );
            AppendFrameHeader( frame, FrameHeaderChecksum );
            AppendUncompressedBlock( frame, content );
            AppendFrameEnd( frame );
            ASSERT_TRUE( RunCodec( frameCodec, false, frame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( content, decoded ) );

            // a frame without blocks
            CORE::CDynamicBuffer emptyFrame;
            AppendFrameHeader( emptyFrame, FrameHeaderChecksum );
            AppendFrameEnd( emptyFrame );
            ASSERT_TRUE( RunCodec( frameCodec, false, emptyFrame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( 0 == decoded.GetDataSize() );

            // several blocks, stored and compressed ones mixed
            CORE::CDynamicBuffer block, blockDecoded, mixed, mixedExpected;
            CreateHandWrittenBlock( block, blockDecoded );
            AppendFrameHeader( mixed, FrameHeaderChecksum );
            AppendUncompressedBlock( mixed, content );
            AppendCompressedBlock( mixed, block );
            AppendUncompressedBlock( mixed, content );
            AppendCompressedBlock( mixed, block );
            AppendFrameEnd( mixed );
            mixedExpected.Append( content );
            mixedExpected.Append( blockDecoded );
            mixedExpected.Append( content );
            mixedExpected.Append( blockDecoded );
            ASSERT_TRUE( RunCodec( frameCodec, false, mixed, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( mixedExpected, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Frames with skippable frames in between decode" )
        try
        {
            CORE::CDynamicBuffer a, b, compressedA, compressedB, note, stream, decoded, expected;
            CreateCompressibleTestData( a, 150000, 21 );
            CreateCompressibleTestData( b, 90000, 22 );
            ASSERT_TRUE( RunCodec( frameCodec, true, a, CORE::CValueList(), compressedA ) );
            ASSERT_TRUE( RunCodec( frameCodec, true, b, CORE::CValueList(), compressedB ) );
            AppendText( note, "metadata a reader of plain frames has to skip" );

            AppendSkippableFrame( stream, 0, note );
            stream.Append( compressedA );
            AppendSkippableFrame( stream, 15, note );
            stream.Append( compressedB );
            AppendSkippableFrame( stream, 7, note );

            expected.Append( a );
            expected.Append( b );
            ASSERT_TRUE( RunCodec( frameCodec, false, stream, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );

            // only a skippable frame: nothing to decode, and nothing wrong
            CORE::CDynamicBuffer onlySkippable;
            AppendSkippableFrame( onlySkippable, 3, note );
            ASSERT_TRUE( RunCodec( frameCodec, false, onlySkippable, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( 0 == decoded.GetDataSize() );

            // a skippable frame that claims more bytes than there are
            CORE::CDynamicBuffer cutSkippable;
            AppendUInt32( cutSkippable, Lz4SkippableMagicBase + 1 );
            AppendUInt32( cutSkippable, 5000 );
            AppendText( cutSkippable, "short" );
            ASSERT_FALSE( RunCodec( frameCodec, false, cutSkippable, CORE::CValueList(), decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Hand written frames that are wrong are refused" )
        try
        {
            CORE::CDynamicBuffer content, decoded;
            AppendText( content, "some content" );

            // the checksum of the header does not match
            CORE::CDynamicBuffer badHeader;
            AppendFrameHeader( badHeader, (UInt8) ( FrameHeaderChecksum ^ 0xFF ) );
            AppendUncompressedBlock( badHeader, content );
            AppendFrameEnd( badHeader );
            ASSERT_FALSE( RunCodec( frameCodec, false, badHeader, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == frameCodec->GetLastStatus() );

            // the end mark is missing: the frame is not complete
            CORE::CDynamicBuffer noEnd;
            AppendFrameHeader( noEnd, FrameHeaderChecksum );
            AppendUncompressedBlock( noEnd, content );
            ASSERT_FALSE( RunCodec( frameCodec, false, noEnd, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == frameCodec->GetLastStatus() );

            // a block that claims more bytes than the frame holds
            CORE::CDynamicBuffer shortBlock;
            AppendFrameHeader( shortBlock, FrameHeaderChecksum );
            AppendUInt32( shortBlock, 5000 | Lz4UncompressedBlockFlag );
            AppendText( shortBlock, "short" );
            ASSERT_FALSE( RunCodec( frameCodec, false, shortBlock, CORE::CValueList(), decoded ) );

            // a block that is larger than the block size of the frame
            CORE::CDynamicBuffer largeBlock;
            AppendFrameHeader( largeBlock, FrameHeaderChecksum );
            AppendUInt32( largeBlock, 70000 | Lz4UncompressedBlockFlag );
            CORE::CDynamicBuffer filler;
            CreateRandomTestData( filler, 70000, 1 );
            largeBlock.Append( filler );
            AppendFrameEnd( largeBlock );
            ASSERT_FALSE( RunCodec( frameCodec, false, largeBlock, CORE::CValueList(), decoded ) );

            // a version of the format that does not exist
            CORE::CDynamicBuffer badVersion;
            AppendUInt32( badVersion, Lz4FrameMagic );
            AppendUInt8( badVersion, 0xA0 );
            AppendUInt8( badVersion, FrameBlockDescriptor );
            AppendUInt8( badVersion, FrameHeaderChecksum );
            AppendFrameEnd( badVersion );
            ASSERT_FALSE( RunCodec( frameCodec, false, badVersion, CORE::CValueList(), decoded ) );

            // the magic number of a frame and nothing else
            CORE::CDynamicBuffer magicOnly;
            AppendUInt32( magicOnly, Lz4FrameMagic );
            ASSERT_FALSE( RunCodec( frameCodec, false, magicOnly, CORE::CValueList(), decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
