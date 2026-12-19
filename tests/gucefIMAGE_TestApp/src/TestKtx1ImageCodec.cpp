/*
 *  gucefIMAGE_TestApp: Test application for the gucefIMAGE module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#include "TestKtx1ImageCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

namespace {

const UInt32 GlUnsignedByte = 0x1401;
const UInt32 GlRgb = 0x1907;
const UInt32 GlRgba = 0x1908;
const UInt32 GlBgr = 0x80E0;
const UInt32 GlBgra = 0x80E1;

/*-------------------------------------------------------------------------*/

/** What a writer of KTX 1.1 files of these tests puts in the header */
struct SKtx1Header
{
    bool isBigEndian;
    UInt32 glType;
    UInt32 glFormat;
    UInt32 glInternalFormat;
    UInt32 width;
    UInt32 height;
    UInt32 depth;
    UInt32 arrayElements;
    UInt32 faces;
    UInt32 levels;

    SKtx1Header( void ) : isBigEndian( false ), glType( 0 ), glFormat( 0 ), glInternalFormat( 0 ), width( 1 ), height( 1 ), depth( 0 ), arrayElements( 0 ), faces( 1 ), levels( 1 ) {}
};

/*-------------------------------------------------------------------------*/

void
AppendU32( CORE::CDynamicBuffer& buffer, UInt32 value, bool isBigEndian )
{
    UInt8 bytes[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
        bytes[ i ] = (UInt8) ( value >> ( ( isBigEndian ? 3 - i : i ) * 8 ) );
    buffer.Append( bytes, 4 );
}

/*-------------------------------------------------------------------------*/

void
PutU32( CORE::CDynamicBuffer& buffer, UInt32 offset, UInt32 value, bool isBigEndian )
{
    UInt8* p = static_cast< UInt8* >( buffer.GetBufferPtr() ) + offset;
    for ( UInt32 i=0; i<4; ++i )
        p[ i ] = (UInt8) ( value >> ( ( isBigEndian ? 3 - i : i ) * 8 ) );
}

/*-------------------------------------------------------------------------*/

/** One entry of the key/value data: the size, the key, a zero byte, the value and the padding to 4 bytes */
void
AppendKeyValue( CORE::CDynamicBuffer& keyValues, const char* key, const char* value, bool isBigEndian )
{
    const UInt32 size = (UInt32) ( strlen( key ) + 1 + strlen( value ) + 1 );
    AppendU32( keyValues, size, isBigEndian );
    keyValues.Append( key, (UInt32) strlen( key ) + 1 );
    keyValues.Append( value, (UInt32) strlen( value ) + 1 );
    const UInt8 zero[ 4 ] = { 0, 0, 0, 0 };
    keyValues.Append( zero, ( 4 - ( size & 3 ) ) & 3 );
}

/*-------------------------------------------------------------------------*/

/** A file: the header, the key/value data, and each level as its byte length, its bytes and the padding to 4 bytes */
void
MakeKtx1( CORE::CDynamicBuffer& file, const SKtx1Header& header, const CORE::CDynamicBuffer& keyValues, const CORE::CDynamicBuffer* levels )
{
    const UInt8 identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x31, 0x31, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
    file.Clear();
    file.Append( identifier, 12 );
    const bool be = header.isBigEndian;
    AppendU32( file, 0x04030201, be );
    AppendU32( file, header.glType, be );
    AppendU32( file, 1, be );                                           // glTypeSize
    AppendU32( file, header.glFormat, be );
    AppendU32( file, header.glInternalFormat, be );
    AppendU32( file, header.glFormat, be );                             // glBaseInternalFormat
    AppendU32( file, header.width, be );
    AppendU32( file, header.height, be );
    AppendU32( file, header.depth, be );
    AppendU32( file, header.arrayElements, be );
    AppendU32( file, header.faces, be );
    AppendU32( file, header.levels, be );
    AppendU32( file, keyValues.GetDataSize(), be );
    file.Append( keyValues );
    for ( UInt32 level=0; level<header.levels; ++level )
    {
        AppendU32( file, levels[ level ].GetDataSize(), be );
        file.Append( levels[ level ] );
        const UInt8 zero[ 4 ] = { 0, 0, 0, 0 };
        file.Append( zero, ( 4 - ( levels[ level ].GetDataSize() & 3 ) ) & 3 );
    }
}

/*-------------------------------------------------------------------------*/

void
FillBytes( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
{
    buffer.SetDataSize( size );
    UInt8* data = static_cast< UInt8* >( buffer.GetBufferPtr() );
    UInt32 state = 4242 + seed * 7919;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (UInt8) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
LevelSide( UInt32 size, UInt32 level )
{
    return ( size >> level ) > 0 ? ( size >> level ) : 1;
}

/*-------------------------------------------------------------------------*/

bool
IsSamePicture( const IMAGE::CPixelMap& left, const IMAGE::CPixelMap& right )
{
    return left.GetWidthInPixels() == right.GetWidthInPixels() && left.GetHeightInPixels() == right.GetHeightInPixels() &&
           left.GetPixelStorageFormat() == right.GetPixelStorageFormat() && left.GetPixelComponentDataType() == right.GetPixelComponentDataType() &&
           left.GetTotalSizeInBytes() == right.GetTotalSizeInBytes() && 0 == memcmp( left.GetDataPtr(), right.GetDataPtr(), left.GetTotalSizeInBytes() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CORE::CValueList& values, const char* key )
{
    return values.GetValueAlways( key ).AsString();
}

/*-------------------------------------------------------------------------*/

bool
DecodeKtx1( const CORE::CDynamicBuffer& file, IMAGE::CImage& image )
{
    CORE::CDynamicBuffer copy( file );
    CORE::CDynamicBufferAccess access( &copy, false );
    IMAGE::CKtx1ImageCodec codec;
    return codec.Decode( access, image );
}

/*-------------------------------------------------------------------------*/

/** Whether the file is refused and an image that was there is as it was */
bool
IsRefused( const CORE::CDynamicBuffer& file )
{
    IMAGE::CImage image( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ) );
    return !DecodeKtx1( file, image ) && 1 == image.GetMipmapLevels( 0 ) && 2 == image.GetPixelMap( 0, 0 )->GetWidthInPixels();
}

/*-------------------------------------------------------------------------*/

/** Whether the image has the levels the blocks of 'levels' decode into, each flipped if 'flip' */
bool
HasBlockLevels( const IMAGE::CImage& image, IMAGE::CBlockCompression::TFormat format, UInt32 width, UInt32 height, UInt32 levelCount, const CORE::CDynamicBuffer* levels, bool flip )
{
    if ( 1 != image.GetFrameCount() || levelCount != image.GetFrame( 0 ).size() )
        return false;
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        IMAGE::TPixelMapPtr expected;
        CORE::CString problem;
        if ( !IMAGE::CBlockCompression::DecodeLevel( format, levels[ level ].GetConstBufferPtr(), levels[ level ].GetDataSize(), LevelSide( width, level ), LevelSide( height, level ), expected, problem ) )
            return false;
        if ( flip )
            expected->FlipVertical();
        if ( !IsSamePicture( *image.GetFrame( 0 )[ level ], *expected ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
ReadU32( const CORE::CDynamicBuffer& file, UInt32 offset )
{
    const UInt8* p = static_cast< const UInt8* >( file.GetConstBufferPtr() ) + offset;
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

/** Whether the header, the orientation entry and the level records of a written file are what is asked for, with nothing behind the last level */
bool
IsWrittenKtx1( const CORE::CDynamicBuffer& file, UInt32 glType, UInt32 glFormat, UInt32 glInternalFormat, UInt32 glBaseFormat,
               UInt32 width, UInt32 height, UInt32 levelCount, const CORE::CDynamicBuffer* levels )
{
    const UInt8 identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x31, 0x31, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
    const UInt32 keyValueSize = 28;
    if ( file.GetDataSize() < 64 + keyValueSize || 0 != memcmp( file.GetConstBufferPtr(), identifier, 12 ) )
        return false;
    const UInt32 expected[ 13 ] = { 0x04030201, glType, 1, glFormat, glInternalFormat, glBaseFormat, width, height, 0, 0, 1, levelCount, keyValueSize };
    for ( UInt32 i=0; i<13; ++i )
        if ( expected[ i ] != ReadU32( file, 12 + i * 4 ) )
            return false;
    const UInt8* data = static_cast< const UInt8* >( file.GetConstBufferPtr() );
    if ( 23 != ReadU32( file, 64 ) || 0 != memcmp( data + 68, "KTXorientation\0S=r,T=d\0\0", 24 ) )
        return false;
    UInt32 position = 64 + keyValueSize;
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        const UInt32 size = levels[ level ].GetDataSize();
        if ( position + 4 + size > file.GetDataSize() || size != ReadU32( file, position ) || 0 != memcmp( data + position + 4, levels[ level ].GetConstBufferPtr(), size ) )
            return false;
        position += 4 + size;
    }
    return position == file.GetDataSize();
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestKtx1BlockFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: block compressed files of both byte orders decode into the pictures of their blocks, with colour space and key/value data" )
        try
        {
            typedef IMAGE::CBlockCompression BC;
            // plain data: the rows of the table that follows, filled as an aggregate
            struct SCase { UInt32 glInternalFormat; BC::TFormat format; UInt32 blockSize; const char* colourSpace; };
            const SCase cases[] =
            {
                { 0x83F0, BC::FORMAT_BC1, 8, "linear" },            { 0x8C4D, BC::FORMAT_BC1, 8, "srgb" },
                { 0x83F2, BC::FORMAT_BC2, 16, "linear" },           { 0x8C4F, BC::FORMAT_BC3, 16, "srgb" },
                { 0x8DBB, BC::FORMAT_BC4_UNORM, 8, "linear" },      { 0x8DBE, BC::FORMAT_BC5_SNORM, 16, "linear" },
                { 0x8E8C, BC::FORMAT_BC7, 16, "linear" },           { 0x8E8D, BC::FORMAT_BC7, 16, "srgb" },
                { 0x8E8F, BC::FORMAT_BC6H_UFLOAT, 16, "linear" },   { 0x8E8E, BC::FORMAT_BC6H_SFLOAT, 16, "linear" },
                { 0x8D64, BC::FORMAT_ETC1, 8, "linear" },           { 0x9274, BC::FORMAT_ETC2_RGB8, 8, "linear" },
                { 0x9277, BC::FORMAT_ETC2_RGB8A1, 8, "srgb" },      { 0x9278, BC::FORMAT_ETC2_RGBA8, 16, "linear" },
                { 0x9270, BC::FORMAT_EAC_R11_UNORM, 8, "linear" }, { 0x9273, BC::FORMAT_EAC_RG11_SNORM, 16, "linear" }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                for ( UInt32 order=0; order<2; ++order )
                {
                    const SCase& test = cases[ c ];
                    SKtx1Header header;
                    header.isBigEndian = 1 == order;
                    header.glInternalFormat = test.glInternalFormat;
                    header.width = 9;
                    header.height = 6;
                    header.levels = 4;
                    CORE::CDynamicBuffer levels[ 4 ];
                    for ( UInt32 level=0; level<4; ++level )
                    {
                        const UInt32 size = (UInt32) BC::GetLevelSize( test.format, LevelSide( 9, level ), LevelSide( 6, level ) );
                        FillBytes( levels[ level ], size, c * 8 + level );
                        if ( BC::FORMAT_BC7 == test.format )
                            for ( UInt32 b=0; b<size; b+=16 )
                                static_cast< UInt8* >( levels[ level ].GetBufferPtr() )[ b ] |= 0x80;
                    }
                    CORE::CDynamicBuffer keyValues;
                    AppendKeyValue( keyValues, "KTXorientation", "S=r,T=d", header.isBigEndian );
                    AppendKeyValue( keyValues, "KTXwriter", "a test writer", header.isBigEndian );
                    CORE::CDynamicBuffer file;
                    MakeKtx1( file, header, keyValues, levels );

                    IMAGE::CImage image;
                    ASSERT_TRUE( DecodeKtx1( file, image ) );
                    ASSERT_TRUE( HasBlockLevels( image, test.format, 9, 6, 4, levels, false ) );
                    ASSERT_TRUE( test.colourSpace == GetText( image.GetMetaData(), "colourSpace" ) );
                    ASSERT_TRUE( "a test writer" == GetText( image.GetMetaData(), "ktx.KTXwriter" ) );
                    ASSERT_TRUE( "S=r,T=d" == GetText( image.GetMetaData(), "ktx.KTXorientation" ) );

                    // the same file stored upside down is turned over
                    CORE::CDynamicBuffer upKeyValues;
                    AppendKeyValue( upKeyValues, "KTXorientation", "S=r,T=u", header.isBigEndian );
                    CORE::CDynamicBuffer upFile;
                    MakeKtx1( upFile, header, upKeyValues, levels );
                    IMAGE::CImage flipped;
                    ASSERT_TRUE( DecodeKtx1( upFile, flipped ) );
                    ASSERT_TRUE( HasBlockLevels( flipped, test.format, 9, 6, 4, levels, true ) );

                    // the meta-data alone, and the position behind the file
                    CORE::CDynamicBuffer copy( file );
                    CORE::CDynamicBufferAccess access( &copy, false );
                    IMAGE::CKtx1ImageCodec codec;
                    CORE::CValueList metaData;
                    ASSERT_TRUE( codec.DecodeMetaData( access, metaData ) );
                    ASSERT_TRUE( test.colourSpace == GetText( metaData, "colourSpace" ) && "a test writer" == GetText( metaData, "ktx.KTXwriter" ) );
                    ASSERT_TRUE( 0 == access.Setpos( 0 ) );
                    IMAGE::CImage again;
                    ASSERT_TRUE( codec.Decode( access, again ) );
                    ASSERT_TRUE( file.GetDataSize() == access.Tell() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1Uncompressed( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: uncompressed 8 bit files with padded rows are read in the four common layouts" )
        try
        {
            // plain data: the rows of the table that follows, filled as an aggregate
            struct SCase { UInt32 glFormat; UInt32 glInternalFormat; UInt32 bytesPerPixel; IMAGE::TPixelStorageFormat format; const char* colourSpace; };
            const SCase cases[] =
            {
                { GlRgba, 0x8058, 4, IMAGE::PSF_RGBA, "linear" },
                { GlRgba, 0x8C43, 4, IMAGE::PSF_RGBA, "srgb" },
                { GlBgra, 0x8058, 4, IMAGE::PSF_BGRA, "linear" },
                { GlRgb, 0x8051, 3, IMAGE::PSF_RGBA, "linear" },
                { GlRgb, 0x8C41, 3, IMAGE::PSF_RGBA, "srgb" },
                { GlBgr, 0x8051, 3, IMAGE::PSF_BGRA, "linear" }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                for ( UInt32 order=0; order<2; ++order )
                {
                    const SCase& test = cases[ c ];
                    SKtx1Header header;
                    header.isBigEndian = 1 == order;
                    header.glType = GlUnsignedByte;
                    header.glFormat = test.glFormat;
                    header.glInternalFormat = test.glInternalFormat;
                    header.width = 5;                                       // 15 bytes a row of RGB: padded to 16
                    header.height = 3;
                    header.levels = 3;
                    CORE::CDynamicBuffer levels[ 3 ];
                    for ( UInt32 level=0; level<3; ++level )
                    {
                        const UInt32 row = ( LevelSide( 5, level ) * test.bytesPerPixel + 3 ) & ~3u;
                        FillBytes( levels[ level ], row * LevelSide( 3, level ), c * 4 + level );
                    }
                    CORE::CDynamicBuffer file;
                    MakeKtx1( file, header, CORE::CDynamicBuffer(), levels );
                    IMAGE::CImage image;
                    ASSERT_TRUE( DecodeKtx1( file, image ) );
                    ASSERT_TRUE( 1 == image.GetFrameCount() && 3 == image.GetFrame( 0 ).size() );
                    ASSERT_TRUE( test.colourSpace == GetText( image.GetMetaData(), "colourSpace" ) );
                    for ( UInt32 level=0; level<3; ++level )
                    {
                        const IMAGE::CPixelMap& picture = *image.GetFrame( 0 )[ level ];
                        const UInt32 width = LevelSide( 5, level );
                        const UInt32 height = LevelSide( 3, level );
                        ASSERT_TRUE( width == picture.GetWidthInPixels() && height == picture.GetHeightInPixels() && test.format == picture.GetPixelStorageFormat() );
                        const UInt32 row = ( width * test.bytesPerPixel + 3 ) & ~3u;
                        const UInt8* source = static_cast< const UInt8* >( levels[ level ].GetConstBufferPtr() );
                        const UInt8* data = static_cast< const UInt8* >( picture.GetDataPtr() );
                        bool same = true;
                        for ( UInt32 y=0; y<height; ++y )
                        {
                            for ( UInt32 x=0; x<width; ++x )
                            {
                                const UInt8* in = source + y * row + x * test.bytesPerPixel;
                                const UInt8* out = data + ( y * width + x ) * 4;
                                for ( UInt32 b=0; b<test.bytesPerPixel; ++b )
                                    same = same && in[ b ] == out[ b ];
                                if ( 3 == test.bytesPerPixel )
                                    same = same && 255 == out[ 3 ];
                            }
                        }
                        ASSERT_TRUE( same );
                    }
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1Refusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: what is not a readable file is refused with the image left as it was" )
        try
        {
            SKtx1Header header;
            header.glInternalFormat = 0x83F1;
            header.width = 8;
            header.height = 8;
            header.levels = 2;
            CORE::CDynamicBuffer levels[ 2 ];
            FillBytes( levels[ 0 ], 32, 1 );
            FillBytes( levels[ 1 ], 8, 2 );
            CORE::CDynamicBuffer file;
            MakeKtx1( file, header, CORE::CDynamicBuffer(), levels );
            IMAGE::CImage ok;
            ASSERT_TRUE( DecodeKtx1( file, ok ) );

            // damage in the header
            const bool be = false;
            // plain data: the rows of the table that follows, filled as an aggregate
            struct SChange { UInt32 offset; UInt32 value; };
            const SChange changes[] =
            {
                { 0, 0xAB4B5459 },          // identifier
                { 12, 0x04030202 },         // byte order marker
                { 28, 0x83F4 },             // an unknown compressed format
                { 36, 0 },                  // width 0
                { 40, 0 },                  // one dimensional
                { 44, 4 },                  // three dimensional
                { 48, 3 },                  // array
                { 52, 6 },                  // cubemap
                { 56, 9 },                  // more levels than an 8 x 8 picture has
                { 60, 0x7FFFFFF0 },         // key/value data larger than the file
                { 64, 33 }                  // the byte length of level 0 disagrees with its size
            };
            for ( UInt32 i=0; i<sizeof( changes ) / sizeof( SChange ); ++i )
            {
                CORE::CDynamicBuffer changed( file );
                PutU32( changed, changes[ i ].offset, changes[ i ].value, be );
                ASSERT_TRUE( IsRefused( changed ) );
            }

            // uncompressed formats that are not read
            SKtx1Header plain;
            plain.glType = GlUnsignedByte;
            plain.glFormat = GlRgba;
            plain.glInternalFormat = 0x8058;
            plain.width = 2;
            plain.height = 2;
            CORE::CDynamicBuffer pixels[ 1 ];
            FillBytes( pixels[ 0 ], 16, 3 );
            CORE::CDynamicBuffer plainFile;
            MakeKtx1( plainFile, plain, CORE::CDynamicBuffer(), pixels );
            IMAGE::CImage plainImage;
            ASSERT_TRUE( DecodeKtx1( plainFile, plainImage ) );
            CORE::CDynamicBuffer floats( plainFile );
            PutU32( floats, 16, 0x1406, be );                   // GL_FLOAT
            ASSERT_TRUE( IsRefused( floats ) );
            CORE::CDynamicBuffer luminance( plainFile );
            PutU32( luminance, 24, 0x1909, be );                // GL_LUMINANCE
            ASSERT_TRUE( IsRefused( luminance ) );

            // truncation anywhere
            for ( UInt32 size=0; size<file.GetDataSize(); size+=3 )
            {
                CORE::CDynamicBuffer truncated( file );
                truncated.SetDataSize( size );
                ASSERT_TRUE( IsRefused( truncated ) );
            }

            CORE::CDynamicBuffer shortByOne( file );
            shortByOne.SetDataSize( file.GetDataSize() - 1 );
            ASSERT_TRUE( IsRefused( shortByOne ) );

            // key/value entries that cannot be
            CORE::CDynamicBuffer badKeyValues;
            AppendU32( badKeyValues, 200, be );                 // an entry larger than the key/value data
            badKeyValues.Append( "abcd", 4 );
            CORE::CDynamicBuffer badFile;
            MakeKtx1( badFile, header, badKeyValues, levels );
            ASSERT_TRUE( IsRefused( badFile ) );
            CORE::CDynamicBuffer noKey;
            AppendU32( noKey, 4, be );
            noKey.Append( "\0abc", 4 );                         // an entry without a key
            MakeKtx1( badFile, header, noKey, levels );
            ASSERT_TRUE( IsRefused( badFile ) );

            // a payload that is not text is left out of the meta-data, the file is read
            CORE::CDynamicBuffer binary;
            AppendU32( binary, 8, be );
            binary.Append( "key\0\xFF\xFE\x01\x02", 8 );
            MakeKtx1( badFile, header, binary, levels );
            IMAGE::CImage withBinary;
            ASSERT_TRUE( DecodeKtx1( badFile, withBinary ) );
            ASSERT_FALSE( withBinary.GetMetaData().HasKey( "ktx.key" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1WriteBlockLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: block compressed mip chains are written with the internal formats of OpenGL and read back" )
        try
        {
            typedef IMAGE::CBlockCompression BC;
            // plain data: the rows of the table that follows, filled as an aggregate. FORMAT_UNKNOWN: not decoded by gucefIMAGE
            struct SCase { const char* name; UInt32 linear; UInt32 srgb; UInt32 base; UInt32 blockWidth; UInt32 blockHeight; UInt32 blockSize; BC::TFormat format; };
            const SCase cases[] =
            {
                { "BC1", 0x83F1, 0x8C4D, 0x1908, 4, 4, 8, BC::FORMAT_BC1 },
                { "BC2", 0x83F2, 0x8C4E, 0x1908, 4, 4, 16, BC::FORMAT_BC2 },
                { "BC3", 0x83F3, 0x8C4F, 0x1908, 4, 4, 16, BC::FORMAT_BC3 },
                { "BC4", 0x8DBB, 0, 0x1903, 4, 4, 8, BC::FORMAT_BC4_UNORM },
                { "BC4_SNORM", 0x8DBC, 0, 0x1903, 4, 4, 8, BC::FORMAT_BC4_SNORM },
                { "BC5", 0x8DBD, 0, 0x8227, 4, 4, 16, BC::FORMAT_BC5_UNORM },
                { "BC5_SNORM", 0x8DBE, 0, 0x8227, 4, 4, 16, BC::FORMAT_BC5_SNORM },
                { "BC6H", 0x8E8F, 0, 0x1907, 4, 4, 16, BC::FORMAT_BC6H_UFLOAT },
                { "BC6H_SIGNED", 0x8E8E, 0, 0x1907, 4, 4, 16, BC::FORMAT_BC6H_SFLOAT },
                { "BC7", 0x8E8C, 0x8E8D, 0x1908, 4, 4, 16, BC::FORMAT_BC7 },
                { "ETC1", 0x8D64, 0, 0x1907, 4, 4, 8, BC::FORMAT_ETC1 },
                { "ETC2_RGB", 0x9274, 0x9275, 0x1907, 4, 4, 8, BC::FORMAT_ETC2_RGB8 },
                { "ETC2_RGB_A1", 0x9276, 0x9277, 0x1908, 4, 4, 8, BC::FORMAT_ETC2_RGB8A1 },
                { "ETC2_RGBA", 0x9278, 0x9279, 0x1908, 4, 4, 16, BC::FORMAT_ETC2_RGBA8 },
                { "EAC_R11", 0x9270, 0, 0x1903, 4, 4, 8, BC::FORMAT_EAC_R11_UNORM },
                { "EAC_R11_SNORM", 0x9271, 0, 0x1903, 4, 4, 8, BC::FORMAT_EAC_R11_SNORM },
                { "EAC_RG11", 0x9272, 0, 0x8227, 4, 4, 16, BC::FORMAT_EAC_RG11_UNORM },
                { "EAC_RG11_SNORM", 0x9273, 0, 0x8227, 4, 4, 16, BC::FORMAT_EAC_RG11_SNORM },
                { "ASTC_4x4", 0x93B0, 0x93D0, 0x1908, 4, 4, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_5x4", 0x93B1, 0x93D1, 0x1908, 5, 4, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_5x5", 0x93B2, 0x93D2, 0x1908, 5, 5, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_6x5", 0x93B3, 0x93D3, 0x1908, 6, 5, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_6x6", 0x93B4, 0x93D4, 0x1908, 6, 6, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_8x5", 0x93B5, 0x93D5, 0x1908, 8, 5, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_8x6", 0x93B6, 0x93D6, 0x1908, 8, 6, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_8x8", 0x93B7, 0x93D7, 0x1908, 8, 8, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_10x5", 0x93B8, 0x93D8, 0x1908, 10, 5, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_10x6", 0x93B9, 0x93D9, 0x1908, 10, 6, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_10x8", 0x93BA, 0x93DA, 0x1908, 10, 8, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_10x10", 0x93BB, 0x93DB, 0x1908, 10, 10, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_12x10", 0x93BC, 0x93DC, 0x1908, 12, 10, 16, BC::FORMAT_UNKNOWN },
                { "ASTC_12x12", 0x93BD, 0x93DD, 0x1908, 12, 12, 16, BC::FORMAT_UNKNOWN }
            };
            const UInt32 width = 25;
            const UInt32 height = 14;
            const UInt32 levelCount = 5;                // the full chain of 25 x 14
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                const SCase& test = cases[ c ];
                CORE::CDynamicBuffer levels[ levelCount ];
                IMAGE::CKtx1ImageCodec::TLevelBufferVector levelList;
                for ( UInt32 level=0; level<levelCount; ++level )
                {
                    const UInt32 size = ( ( LevelSide( width, level ) + test.blockWidth - 1 ) / test.blockWidth ) *
                                        ( ( LevelSide( height, level ) + test.blockHeight - 1 ) / test.blockHeight ) * test.blockSize;
                    FillBytes( levels[ level ], size, c * 8 + level );
                    levelList.push_back( &levels[ level ] );
                }

                // without the parameter, then with each of the colour spaces
                const char* const colourSpaces[ 3 ] = { GUCEF_NULL, "linear", "srgb" };
                for ( UInt32 s=0; s<3; ++s )
                {
                    CORE::CValueList params;
                    if ( GUCEF_NULL != colourSpaces[ s ] )
                        params.Set( "colourSpace", CORE::CVariant( CORE::CString( colourSpaces[ s ] ) ) );
                    CORE::CDynamicBuffer file;
                    CORE::CDynamicBufferAccess access( &file, false );
                    const bool isWritten = IMAGE::CKtx1ImageCodec::WriteBlockLevels( test.name, width, height, levelList, access, params );
                    if ( 2 == s && 0 == test.srgb )
                    {
                        ASSERT_FALSE( isWritten );
                        ASSERT_TRUE( 0 == file.GetDataSize() );
                        continue;
                    }
                    const bool isSrgb = 1 != s && 0 != test.srgb;
                    ASSERT_TRUE( isWritten );
                    ASSERT_TRUE( IsWrittenKtx1( file, 0, 0, isSrgb ? test.srgb : test.linear, test.base, width, height, levelCount, levels ) );

                    if ( BC::FORMAT_UNKNOWN != test.format && BC::FORMAT_BC7 != test.format )
                    {
                        IMAGE::CImage image;
                        ASSERT_TRUE( DecodeKtx1( file, image ) );
                        ASSERT_TRUE( HasBlockLevels( image, test.format, width, height, levelCount, levels, false ) );
                        ASSERT_TRUE( ( isSrgb ? "srgb" : "linear" ) == GetText( image.GetMetaData(), "colourSpace" ) );
                    }
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1WriteRefusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: block levels that do not make a texture are refused with nothing written" )
        try
        {
            CORE::CDynamicBuffer levels[ 2 ];
            FillBytes( levels[ 0 ], 32, 1 );            // 8 x 8 of BC1
            FillBytes( levels[ 1 ], 8, 2 );
            IMAGE::CKtx1ImageCodec::TLevelBufferVector good;
            good.push_back( &levels[ 0 ] );
            good.push_back( &levels[ 1 ] );

            CORE::CDynamicBuffer file;
            CORE::CDynamicBufferAccess access( &file, false );
            const CORE::CValueList noParams;
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "DXT1", 8, 8, good, access, noParams ) );
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 0, 8, good, access, noParams ) );
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 16, 16, good, access, noParams ) );          // level sizes
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC3", 8, 8, good, access, noParams ) );            // block size
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 1, 1, good, access, noParams ) );            // more levels than the chain
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 8, 8, IMAGE::CKtx1ImageCodec::TLevelBufferVector(), access, noParams ) );
            IMAGE::CKtx1ImageCodec::TLevelBufferVector withoutLevel( good );
            withoutLevel[ 1 ] = GUCEF_NULL;
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 8, 8, withoutLevel, access, noParams ) );
            CORE::CValueList badParams;
            badParams.Set( "colourSpace", CORE::CVariant( CORE::CString( "gamma" ) ) );
            ASSERT_FALSE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 8, 8, good, access, badParams ) );
            ASSERT_TRUE( 0 == file.GetDataSize() );
            ASSERT_TRUE( IMAGE::CKtx1ImageCodec::WriteBlockLevels( "BC1", 8, 8, good, access, noParams ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1WriteUncompressed( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: a picture with its mip chain is written as RGBA 8 bit and read back" )
        try
        {
            const IMAGE::TPixelStorageFormat formats[ 4 ] = { IMAGE::PSF_RGBA, IMAGE::PSF_BGRA, IMAGE::PSF_RGB, IMAGE::PSF_BGR };
            const UInt32 levelCount = 4;                // the full chain of 13 x 6
            for ( UInt32 f=0; f<4; ++f )
            {
                const UInt32 channels = f < 2 ? 4 : 3;
                const bool isSwapped = 1 == f || 3 == f;
                IMAGE::CImage::TMipMapList pictures;
                CORE::CDynamicBuffer expected[ levelCount ];
                for ( UInt32 level=0; level<levelCount; ++level )
                {
                    const UInt32 width = LevelSide( 13, level );
                    const UInt32 height = LevelSide( 6, level );
                    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, formats[ f ], GUCEF::DATATYPE_UINT8 ) );
                    CORE::CDynamicBuffer source;
                    FillBytes( source, width * height * channels, f * 8 + level );
                    memcpy( pixels->GetDataPtr(), source.GetConstBufferPtr(), source.GetDataSize() );
                    pictures.push_back( pixels );

                    expected[ level ].SetDataSize( width * height * 4 );
                    const UInt8* in = static_cast< const UInt8* >( source.GetConstBufferPtr() );
                    UInt8* out = static_cast< UInt8* >( expected[ level ].GetBufferPtr() );
                    for ( UInt32 i=0; i<width * height; ++i, in+=channels, out+=4 )
                    {
                        out[ 0 ] = in[ isSwapped ? 2 : 0 ];
                        out[ 1 ] = in[ 1 ];
                        out[ 2 ] = in[ isSwapped ? 0 : 2 ];
                        out[ 3 ] = 4 == channels ? in[ 3 ] : 255;
                    }
                }
                IMAGE::CImage image;
                image.AddFrame( pictures );

                IMAGE::CKtx1ImageCodec codec;
                CORE::CDynamicBuffer file;
                CORE::CDynamicBufferAccess access( &file, false );
                ASSERT_TRUE( codec.Encode( image, access ) );
                ASSERT_TRUE( IsWrittenKtx1( file, GlUnsignedByte, GlRgba, 0x8C43, GlRgba, 13, 6, levelCount, expected ) );

                CORE::CValueList params;
                params.Set( "colourSpace", CORE::CVariant( CORE::CString( "linear" ) ) );
                CORE::CDynamicBuffer linearFile;
                CORE::CDynamicBufferAccess linearAccess( &linearFile, false );
                ASSERT_TRUE( codec.Encode( image, linearAccess, params ) );
                ASSERT_TRUE( IsWrittenKtx1( linearFile, GlUnsignedByte, GlRgba, 0x8058, GlRgba, 13, 6, levelCount, expected ) );

                IMAGE::CImage loaded;
                ASSERT_TRUE( DecodeKtx1( linearFile, loaded ) );
                ASSERT_TRUE( 1 == loaded.GetFrameCount() && levelCount == loaded.GetFrame( 0 ).size() );
                ASSERT_TRUE( "linear" == GetText( loaded.GetMetaData(), "colourSpace" ) );
                for ( UInt32 level=0; level<levelCount; ++level )
                    ASSERT_TRUE( 0 == memcmp( loaded.GetFrame( 0 )[ level ]->GetDataPtr(), expected[ level ].GetConstBufferPtr(), expected[ level ].GetDataSize() ) );

                // the serialized image of CIMGCodec gives the same file
                CORE::CDynamicBuffer serialized;
                CORE::CDynamicBufferAccess serializedAccess( &serialized, false );
                ASSERT_TRUE( IMAGE::CIMGCodec::SerializeImage( image, serializedAccess ) );
                ASSERT_TRUE( 0 == serializedAccess.Setpos( 0 ) );
                CORE::CDynamicBuffer fromSerialized;
                CORE::CDynamicBufferAccess fromSerializedAccess( &fromSerialized, false );
                ASSERT_TRUE( codec.Encode( serializedAccess, fromSerializedAccess, CORE::CValueList() ) );
                ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_OK == codec.GetLastStatus() );
                ASSERT_TRUE( fromSerialized.GetDataSize() == file.GetDataSize() && 0 == memcmp( fromSerialized.GetConstBufferPtr(), file.GetConstBufferPtr(), file.GetDataSize() ) );

                // saved through the image
                CORE::CDynamicBuffer saved;
                CORE::CDynamicBufferAccess savedAccess( &saved, false );
                ASSERT_TRUE( image.Save( savedAccess, "ktx" ) );
                ASSERT_TRUE( saved.GetDataSize() == file.GetDataSize() && 0 == memcmp( saved.GetConstBufferPtr(), file.GetConstBufferPtr(), file.GetDataSize() ) );
            }

            // a picture that cannot be written
            IMAGE::CImage floats( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 ) ) );
            IMAGE::CKtx1ImageCodec codec;
            CORE::CDynamicBuffer none;
            CORE::CDynamicBufferAccess noneAccess( &none, false );
            ASSERT_FALSE( codec.Encode( floats, noneAccess ) );
            ASSERT_TRUE( 0 == none.GetDataSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx1Registration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: ktx is a codec of the codec registry that the image loader and writer use" )
        try
        {
            CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
            CORE::CCodecRegistry::TICodecPtrVector providers;
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "ktx", providers ) && 1 == providers.size() );
            ASSERT_TRUE( !providers.empty() && "GUCEF::IMAGE::CKtx1ImageCodec" == providers[ 0 ]->GetClassTypeName() );
            ASSERT_TRUE( !providers.empty() && ( GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC | GUCEF_CODEC_CAPABILITY_MIP_LEVELS ) == providers[ 0 ]->GetCapabilities() );
            providers.clear();

            IMAGE::CImageCodecCapabilities::SImageCodecInfo info;
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "ktx", info ) );
            ASSERT_TRUE( info.canDecode && info.canEncode && info.mipLevels );

            // load through the image
            SKtx1Header header;
            header.glInternalFormat = 0x83F3;
            header.width = 6;
            header.height = 5;
            header.levels = 3;
            CORE::CDynamicBuffer levels[ 3 ];
            for ( UInt32 level=0; level<3; ++level )
                FillBytes( levels[ level ], (UInt32) IMAGE::CBlockCompression::GetLevelSize( IMAGE::CBlockCompression::FORMAT_BC3, LevelSide( 6, level ), LevelSide( 5, level ) ), level );
            CORE::CDynamicBuffer file;
            MakeKtx1( file, header, CORE::CDynamicBuffer(), levels );
            CORE::CDynamicBufferAccess access( &file, false );
            IMAGE::CImage loaded;
            ASSERT_TRUE( loaded.Load( access, "ktx", true, false ) );
            ASSERT_TRUE( HasBlockLevels( loaded, IMAGE::CBlockCompression::FORMAT_BC3, 6, 5, 3, levels, false ) );

            IMAGE::CKtx1ImageCodec codec;

            // a file behind some other bytes
            CORE::CDynamicBuffer embedded;
            CORE::CDynamicBufferAccess embeddedAccess( &embedded, false );
            ASSERT_TRUE( 1 == embeddedAccess.Write( "prefix!", 7, 1 ) );
            ASSERT_TRUE( 1 == embeddedAccess.Write( file.GetConstBufferPtr(), file.GetDataSize(), 1 ) );
            ASSERT_TRUE( 0 == embeddedAccess.Setpos( 7 ) );
            IMAGE::CImage fromEmbedded;
            ASSERT_TRUE( codec.Decode( embeddedAccess, fromEmbedded ) );
            ASSERT_TRUE( HasBlockLevels( fromEmbedded, IMAGE::CBlockCompression::FORMAT_BC3, 6, 5, 3, levels, false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformKtx1ImageCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.Ktx1ImageCodec" );

    TestKtx1BlockFormats();
    TestKtx1Uncompressed();
    TestKtx1Refusals();
    TestKtx1WriteBlockLevels();
    TestKtx1WriteRefusals();
    TestKtx1WriteUncompressed();
    TestKtx1Registration();
}

/*-------------------------------------------------------------------------*/
