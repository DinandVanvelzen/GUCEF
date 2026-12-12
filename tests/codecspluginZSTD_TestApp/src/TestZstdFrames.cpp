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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestZstdSupport.h"
#include "TestZstdFrames.h"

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

static const UInt32 ZstdFrameMagic = 0xFD2FB528;
static const UInt32 ZstdSkippableMagicBase = 0x184D2A50;
static const UInt32 ZstdSeekTableMagic = 0x8F92EAB1;

/*-------------------------------------------------------------------------*/

/** The header of a block: last flag, type (0 raw, 1 run length, 2 compressed) and size, three bytes */
static void
AppendBlockHeader( CORE::CDynamicBuffer& frame, bool isLast, UInt32 type, UInt32 size )
{GUCEF_TRACE;

    const UInt32 header = ( size << 3 ) | ( type << 1 ) | ( isLast ? 1 : 0 );
    AppendUInt8( frame, (UInt8) ( header & 0xFF ) );
    AppendUInt8( frame, (UInt8) ( ( header >> 8 ) & 0xFF ) );
    AppendUInt8( frame, (UInt8) ( ( header >> 16 ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  A frame of raw blocks, written by hand: the magic number, a header with the content size in one byte (single
 *  segment), and the content in blocks of at most blockSize bytes
 */
static void
AppendRawFrameWithSmallSize( CORE::CDynamicBuffer& frame, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    AppendUInt32( frame, ZstdFrameMagic );
    AppendUInt8( frame, 0x20 );                             // single segment, 1 byte of content size, no checksum, no dictionary
    AppendUInt8( frame, (UInt8) content.GetDataSize() );
    AppendBlockHeader( frame, true, 0, content.GetDataSize() );
    frame.Append( content );
}

/*-------------------------------------------------------------------------*/

/** A frame of raw blocks with a 4 byte content size, the content cut in blocks of blockSize bytes */
static void
AppendRawFrameInBlocks( CORE::CDynamicBuffer& frame, const CORE::CDynamicBuffer& content, UInt32 blockSize )
{GUCEF_TRACE;

    AppendUInt32( frame, ZstdFrameMagic );
    AppendUInt8( frame, 0xA0 );                             // single segment, 4 bytes of content size, no checksum, no dictionary
    AppendUInt32( frame, content.GetDataSize() );

    UInt32 offset = 0;
    do
    {
        const UInt32 size = content.GetDataSize() - offset < blockSize ? content.GetDataSize() - offset : blockSize;
        AppendBlockHeader( frame, offset + size >= content.GetDataSize(), 0, size );
        frame.Append( static_cast< const UInt8* >( content.GetConstBufferPtr() ) + offset, size );
        offset += size;
    }
    while ( offset < content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** A skippable frame: the magic number of its kind, the size and what it holds */
static void
AppendSkippableFrame( CORE::CDynamicBuffer& stream, UInt32 kind, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    AppendUInt32( stream, ZstdSkippableMagicBase + kind );
    AppendUInt32( stream, content.GetDataSize() );
    stream.Append( content );
}

/*-------------------------------------------------------------------------*/

void
PerformZstdFrameTests( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec;
    if ( !GetCodec( "zstd", codec ) )
    {
        GUCEF_TESTFW_TESTCASE( "Test: The plugin provides the zstd codec for the frame tests" )
            ERRORHERE;
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Test: A frame of one raw block written by hand decodes" )
        try
        {
            CORE::CDynamicBuffer content, frame, decoded;
            AppendText( content, "raw block content of a hand written frame" );
            AppendRawFrameWithSmallSize( frame, content );
            ASSERT_TRUE( RunCodec( codec, false, frame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( content, decoded ) );

            // an empty frame
            CORE::CDynamicBuffer emptyContent, emptyFrame;
            AppendRawFrameWithSmallSize( emptyFrame, emptyContent );
            ASSERT_TRUE( RunCodec( codec, false, emptyFrame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( 0 == decoded.GetDataSize() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A frame of several raw blocks written by hand decodes" )
        try
        {
            CORE::CDynamicBuffer content, frame, decoded;
            CreateRandomTestData( content, 300000, 11 );
            AppendRawFrameInBlocks( frame, content, 100000 );
            ASSERT_TRUE( RunCodec( codec, false, frame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( content, decoded ) );

            // blocks of one byte: the decoder takes a header per byte
            CORE::CDynamicBuffer small, smallFrame;
            AppendText( small, "one byte blocks" );
            AppendRawFrameInBlocks( smallFrame, small, 1 );
            ASSERT_TRUE( RunCodec( codec, false, smallFrame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( small, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A run length block written by hand decodes" )
        try
        {
            CORE::CDynamicBuffer frame, decoded, expected;
            AppendUInt32( frame, ZstdFrameMagic );
            AppendUInt8( frame, 0x60 );                     // single segment, 2 bytes of content size (minus 256)
            AppendUInt16( frame, 1000 - 256 );
            AppendBlockHeader( frame, true, 1, 1000 );
            AppendUInt8( frame, 'z' );

            for ( UInt32 i=0; i<1000; ++i )
                AppendUInt8( expected, 'z' );
            ASSERT_TRUE( RunCodec( codec, false, frame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A frame with a window descriptor and without a content size decodes" )
        try
        {
            // no single segment: a window descriptor follows the frame header descriptor, the content size is absent
            CORE::CDynamicBuffer content, frame, decoded;
            AppendText( content, "content of a frame that does not state its size" );
            AppendUInt32( frame, ZstdFrameMagic );
            AppendUInt8( frame, 0x00 );
            AppendUInt8( frame, 0x50 );                     // exponent 10, window of 1 MiB
            AppendBlockHeader( frame, true, 0, content.GetDataSize() );
            frame.Append( content );
            ASSERT_TRUE( RunCodec( codec, false, frame, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( content, decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Frames with a skippable frame (the layout of seekable files) decode" )
        try
        {
            // two frames of the codec and a seek table in a skippable frame behind them, as seekable files have it
            CORE::CDynamicBuffer a, b, compressedA, compressedB, stream, table, decoded, expected;
            CreateCompressibleTestData( a, 150000, 21 );
            CreateCompressibleTestData( b, 90000, 22 );
            ASSERT_TRUE( RunCodec( codec, true, a, CORE::CValueList(), compressedA ) );
            ASSERT_TRUE( RunCodec( codec, true, b, CORE::CValueList(), compressedB ) );

            AppendUInt32( table, compressedA.GetDataSize() );
            AppendUInt32( table, a.GetDataSize() );
            AppendUInt32( table, compressedB.GetDataSize() );
            AppendUInt32( table, b.GetDataSize() );
            AppendUInt32( table, 2 );                       // the number of frames
            AppendUInt8( table, 0 );                        // descriptor: no checksums
            AppendUInt32( table, ZstdSeekTableMagic );

            stream.Append( compressedA );
            stream.Append( compressedB );
            AppendSkippableFrame( stream, 14, table );

            expected.Append( a );
            expected.Append( b );
            ASSERT_TRUE( RunCodec( codec, false, stream, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );

            // skippable frames in front and in between, of other kinds
            CORE::CDynamicBuffer mixed, note;
            AppendText( note, "metadata a reader of plain frames has to skip" );
            AppendSkippableFrame( mixed, 0, note );
            mixed.Append( compressedA );
            AppendSkippableFrame( mixed, 15, note );
            mixed.Append( compressedB );
            ASSERT_TRUE( RunCodec( codec, false, mixed, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( BuffersAreEqual( expected, decoded ) );

            // only a skippable frame: nothing to decode, and nothing wrong
            CORE::CDynamicBuffer onlySkippable;
            AppendSkippableFrame( onlySkippable, 3, note );
            ASSERT_TRUE( RunCodec( codec, false, onlySkippable, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( 0 == decoded.GetDataSize() );

            // a skippable frame that claims more bytes than there are
            CORE::CDynamicBuffer cutSkippable;
            AppendUInt32( cutSkippable, ZstdSkippableMagicBase + 1 );
            AppendUInt32( cutSkippable, 5000 );
            AppendText( cutSkippable, "short" );
            ASSERT_FALSE( RunCodec( codec, false, cutSkippable, CORE::CValueList(), decoded ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Hand written frames that are wrong are refused" )
        try
        {
            CORE::CDynamicBuffer decoded;

            // a reserved bit of the frame header descriptor is set
            CORE::CDynamicBuffer reserved;
            AppendUInt32( reserved, ZstdFrameMagic );
            AppendUInt8( reserved, 0x28 );
            AppendUInt8( reserved, 0x00 );
            AppendBlockHeader( reserved, true, 0, 0 );
            ASSERT_FALSE( RunCodec( codec, false, reserved, CORE::CValueList(), decoded ) );

            // a block type that does not exist
            CORE::CDynamicBuffer badBlock;
            AppendUInt32( badBlock, ZstdFrameMagic );
            AppendUInt8( badBlock, 0x20 );
            AppendUInt8( badBlock, 4 );
            AppendBlockHeader( badBlock, true, 3, 4 );
            AppendText( badBlock, "abcd" );
            ASSERT_FALSE( RunCodec( codec, false, badBlock, CORE::CValueList(), decoded ) );

            // the frame states a content size and the blocks hold another
            CORE::CDynamicBuffer wrongSize;
            AppendUInt32( wrongSize, ZstdFrameMagic );
            AppendUInt8( wrongSize, 0x20 );
            AppendUInt8( wrongSize, 9 );
            AppendBlockHeader( wrongSize, true, 0, 4 );
            AppendText( wrongSize, "abcd" );
            ASSERT_FALSE( RunCodec( codec, false, wrongSize, CORE::CValueList(), decoded ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT == codec->GetLastStatus() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
