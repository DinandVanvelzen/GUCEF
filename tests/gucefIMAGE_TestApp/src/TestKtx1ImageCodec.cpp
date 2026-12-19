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
TestKtx1Registration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX1 codec: ktx is a decode only codec of the codec registry that the image loader uses" )
        try
        {
            CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
            CORE::CCodecRegistry::TICodecPtrVector providers;
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "ktx", providers ) && 1 == providers.size() );
            ASSERT_TRUE( !providers.empty() && "GUCEF::IMAGE::CKtx1ImageCodec" == providers[ 0 ]->GetClassTypeName() );
            ASSERT_TRUE( !providers.empty() && ( GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC | GUCEF_CODEC_CAPABILITY_MIP_LEVELS ) == providers[ 0 ]->GetCapabilities() );
            providers.clear();

            IMAGE::CImageCodecCapabilities::SImageCodecInfo info;
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "ktx", info ) );
            ASSERT_TRUE( info.canDecode && !info.canEncode && info.mipLevels );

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

            // nothing is written
            IMAGE::CKtx1ImageCodec codec;
            CORE::CDynamicBuffer out;
            CORE::CDynamicBufferAccess outAccess( &out, false );
            ASSERT_FALSE( codec.Encode( loaded, outAccess ) );
            ASSERT_TRUE( 0 == out.GetDataSize() );
            CORE::CDynamicBufferAccess in( &file, false );
            ASSERT_FALSE( codec.Encode( in, outAccess, CORE::CValueList() ) );
            ASSERT_TRUE( CORE::GUCEF_CODEC_STATUS_UNSUPPORTED == codec.GetLastStatus() );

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
    TestKtx1Registration();
}

/*-------------------------------------------------------------------------*/
