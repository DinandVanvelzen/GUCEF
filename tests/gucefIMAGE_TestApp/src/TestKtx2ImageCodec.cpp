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

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#include "TestKtx2ImageCodec.h"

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

/*-------------------------------------------------------------------------*/

/** A picture of which every byte differs from its neighbours and from the same byte of other levels */
IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format, UInt32 seed )
{
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, format, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    UInt32 state = 12345 + seed * 7919;
    for ( UInt32 i=0; i<pixels->GetTotalSizeInBytes(); ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (UInt8) ( state >> 24 );
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

/** The levels of a full chain, each with its own content */
IMAGE::CImage::TMipMapList
MakeChain( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format )
{
    IMAGE::CImage::TMipMapList levels;
    const UInt32 count = IMAGE::CMipChainGenerator::GetLevelCount( width, height, 1 );
    for ( UInt32 level=0; level<count; ++level )
    {
        const UInt32 levelWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 levelHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        levels.push_back( MakePicture( levelWidth, levelHeight, format, level ) );
    }
    return levels;
}

/*-------------------------------------------------------------------------*/

bool
IsSamePicture( const IMAGE::CPixelMap& left, const IMAGE::CPixelMap& right )
{
    return left.GetWidthInPixels() == right.GetWidthInPixels() && left.GetHeightInPixels() == right.GetHeightInPixels() &&
           left.GetPixelStorageFormat() == right.GetPixelStorageFormat() && left.GetTotalSizeInBytes() == right.GetTotalSizeInBytes() &&
           0 == memcmp( left.GetDataPtr(), right.GetDataPtr(), left.GetTotalSizeInBytes() );
}

/*-------------------------------------------------------------------------*/

bool
HasSameLevels( const IMAGE::CImage& image, const IMAGE::CImage::TMipMapList& levels )
{
    if ( 1 != image.GetFrameCount() || levels.size() != image.GetFrame( 0 ).size() )
        return false;
    for ( size_t i=0; i<levels.size(); ++i )
    {
        if ( !IsSamePicture( *image.GetFrame( 0 )[ i ], *levels[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CORE::CValueList& values, const char* key )
{
    return values.GetValueAlways( key ).AsString();
}

/*-------------------------------------------------------------------------*/

UInt32
ReadU32( const CORE::CDynamicBuffer& buffer, UInt32 offset )
{
    const UInt8* p = static_cast< const UInt8* >( buffer.GetConstBufferPtr() ) + offset;
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

void
PutU32( CORE::CDynamicBuffer& buffer, UInt32 offset, UInt32 value )
{
    UInt8* p = static_cast< UInt8* >( buffer.GetBufferPtr() ) + offset;
    p[ 0 ] = (UInt8) value;
    p[ 1 ] = (UInt8) ( value >> 8 );
    p[ 2 ] = (UInt8) ( value >> 16 );
    p[ 3 ] = (UInt8) ( value >> 24 );
}

/*-------------------------------------------------------------------------*/

UInt64
ReadU64( const CORE::CDynamicBuffer& buffer, UInt32 offset )
{
    return (UInt64) ReadU32( buffer, offset ) | ( (UInt64) ReadU32( buffer, offset + 4 ) << 32 );
}

/*-------------------------------------------------------------------------*/

bool
EncodeKtx2( const IMAGE::CImage& image, const CORE::CValueList& params, CORE::CDynamicBuffer& file )
{
    file.Clear();
    CORE::CDynamicBufferAccess access( &file, false );
    IMAGE::CKtx2ImageCodec codec;
    return codec.Encode( image, access, params );
}

/*-------------------------------------------------------------------------*/

bool
DecodeKtx2( const CORE::CDynamicBuffer& file, IMAGE::CImage& image )
{
    CORE::CDynamicBuffer copy( file );
    CORE::CDynamicBufferAccess access( &copy, false );
    IMAGE::CKtx2ImageCodec codec;
    return codec.Decode( access, image );
}

/*-------------------------------------------------------------------------*/

/** Whether a file with one 32 bit value changed is refused, the image it was to be read into staying as it was */
bool
IsRefusedWith( const CORE::CDynamicBuffer& file, UInt32 offset, UInt32 value )
{
    CORE::CDynamicBuffer changed( file );
    PutU32( changed, offset, value );
    IMAGE::CImage image;
    return !DecodeKtx2( changed, image ) && !image.HasFrames();
}

/*-------------------------------------------------------------------------*/

/** The 92 bytes of the data format descriptor the layout asks for */
bool
HasDfd( const CORE::CDynamicBuffer& file, UInt32 offset, bool srgb, bool premultiplied )
{
    UInt32 expected[ 23 ] =
    {
        92, 0, 0x00580002, 0, 0, 4, 0,
        0x00070000, 0, 0, 255,
        0x01070008, 0, 0, 255,
        0x02070010, 0, 0, 255,
        0x0F070018, 0, 0, 255
    };
    expected[ 3 ] = 0x00000101u | ( ( srgb ? 2u : 1u ) << 16 ) | ( ( premultiplied ? 1u : 0u ) << 24 );
    if ( srgb )
        expected[ 19 ] = 0x1F070018;     // alpha is linear in an sRGB texture
    if ( file.GetDataSize() < offset + 92 )
        return false;
    for ( UInt32 i=0; i<23; ++i )
    {
        if ( expected[ i ] != ReadU32( file, offset + i * 4 ) )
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
TestKtx2RoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: a full mipmap chain, its colour space and its alpha mode are read back exactly" )
        try
        {
            const UInt32 sizes[ 3 ][ 3 ] = { { 64, 64, 7 }, { 37, 5, 6 }, { 1, 1, 1 } };
            for ( UInt32 i=0; i<3; ++i )
            {
                IMAGE::CImage::TMipMapList levels = MakeChain( sizes[ i ][ 0 ], sizes[ i ][ 1 ], IMAGE::PSF_RGBA );
                ASSERT_TRUE( sizes[ i ][ 2 ] == levels.size() );
                IMAGE::CImage image( levels );

                CORE::CDynamicBuffer file;
                ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), file ) );
                IMAGE::CImage decoded;
                ASSERT_TRUE( DecodeKtx2( file, decoded ) );
                ASSERT_TRUE( HasSameLevels( decoded, levels ) );
                ASSERT_TRUE( "srgb" == GetText( decoded.GetMetaData(), "colourSpace" ) );
                ASSERT_TRUE( "straight" == GetText( decoded.GetMetaData(), "alphaMode" ) );
                ASSERT_TRUE( IMAGE::CKtx2ImageCodec::WriterName == GetText( decoded.GetMetaData(), "ktx2.KTXwriter" ) );
                ASSERT_TRUE( 3 == decoded.GetMetaData().GetKeyCount() );

                CORE::CDynamicBuffer again;
                ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), again ) );
                ASSERT_TRUE( again.GetDataSize() == file.GetDataSize() && 0 == memcmp( again.GetConstBufferPtr(), file.GetConstBufferPtr(), file.GetDataSize() ) );
            }

            // the meta-data of an image survives the round trip, also read without the pixels
            IMAGE::CImage::TMipMapList levels = MakeChain( 6, 3, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            image.GetMetaData().Set( "colourSpace", CORE::CVariant( "linear" ) );
            image.GetMetaData().Set( "alphaMode", CORE::CVariant( "premultiplied" ) );
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), file ) );
            IMAGE::CImage decoded;
            ASSERT_TRUE( DecodeKtx2( file, decoded ) );
            ASSERT_TRUE( "linear" == GetText( decoded.GetMetaData(), "colourSpace" ) && "premultiplied" == GetText( decoded.GetMetaData(), "alphaMode" ) );
            CORE::CDynamicBufferAccess access( &file, false );
            IMAGE::CKtx2ImageCodec codec;
            CORE::CValueList metaData;
            ASSERT_TRUE( codec.DecodeMetaData( access, metaData ) );
            ASSERT_TRUE( "linear" == GetText( metaData, "colourSpace" ) && "premultiplied" == GetText( metaData, "alphaMode" ) );
            // nothing behind the key/value data was read
            ASSERT_TRUE( ReadU32( file, 56 ) + ReadU32( file, 60 ) == access.Tell() );

            // a file that does not start at the start of the input
            CORE::CDynamicBuffer embedded;
            CORE::CDynamicBufferAccess embeddedAccess( &embedded, false );
            ASSERT_TRUE( 1 == embeddedAccess.Write( "prefix!", 7, 1 ) );
            ASSERT_TRUE( 1 == embeddedAccess.Write( file.GetConstBufferPtr(), file.GetDataSize(), 1 ) );
            ASSERT_TRUE( 0 == embeddedAccess.Setpos( 7 ) );
            IMAGE::CImage fromEmbedded;
            ASSERT_TRUE( codec.Decode( embeddedAccess, fromEmbedded ) );
            ASSERT_TRUE( HasSameLevels( fromEmbedded, levels ) );
            ASSERT_TRUE( embedded.GetDataSize() == embeddedAccess.Tell() );

            // BGRA and RGB input
            IMAGE::CImage rgb( MakePicture( 3, 2, IMAGE::PSF_RGB, 4 ) );
            ASSERT_TRUE( EncodeKtx2( rgb, CORE::CValueList(), file ) );
            ASSERT_TRUE( DecodeKtx2( file, decoded ) );
            const UInt8* in = static_cast< const UInt8* >( rgb.GetPixelMap( 0, 0 )->GetDataPtr() );
            const UInt8* out = static_cast< const UInt8* >( decoded.GetPixelMap( 0, 0 )->GetDataPtr() );
            bool same = IMAGE::PSF_RGBA == decoded.GetPixelMap( 0, 0 )->GetPixelStorageFormat();
            for ( UInt32 p=0; same && p<6; ++p, in+=3, out+=4 )
                same = in[ 0 ] == out[ 0 ] && in[ 1 ] == out[ 1 ] && in[ 2 ] == out[ 2 ] && 255 == out[ 3 ];
            ASSERT_TRUE( same );
            // the format has no word for "opaque"
            ASSERT_TRUE( "straight" == GetText( decoded.GetMetaData(), "alphaMode" ) );

            IMAGE::CImage bgra( MakePicture( 3, 2, IMAGE::PSF_BGRA, 5 ) );
            ASSERT_TRUE( EncodeKtx2( bgra, CORE::CValueList(), file ) );
            ASSERT_TRUE( DecodeKtx2( file, decoded ) );
            in = static_cast< const UInt8* >( bgra.GetPixelMap( 0, 0 )->GetDataPtr() );
            out = static_cast< const UInt8* >( decoded.GetPixelMap( 0, 0 )->GetDataPtr() );
            same = true;
            for ( UInt32 p=0; same && p<6; ++p, in+=4, out+=4 )
                same = in[ 2 ] == out[ 0 ] && in[ 1 ] == out[ 1 ] && in[ 0 ] == out[ 2 ] && in[ 3 ] == out[ 3 ];
            ASSERT_TRUE( same );

            IMAGE::CImage hsv( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 4, 4, IMAGE::PSF_HSV, GUCEF::DATATYPE_UINT8 ) ) );
            ASSERT_FALSE( EncodeKtx2( hsv, CORE::CValueList(), file ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx2Structure( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: the identifier, the header, the data format descriptor, the key/value data and the order of the levels" )
        try
        {
            IMAGE::CImage::TMipMapList levels = MakeChain( 4, 2, IMAGE::PSF_RGBA );
            ASSERT_TRUE( 3 == levels.size() );
            IMAGE::CImage image( levels );
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), file ) );

            const UInt8 identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x32, 0x30, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
            ASSERT_TRUE( 0 == memcmp( file.GetConstBufferPtr(), identifier, 12 ) );
            const UInt32 dfdOffset = 80 + 24 * 3;
            const UInt32 kvdOffset = dfdOffset + 92;
            const UInt32 header[ 13 ] = { 43, 1, 4, 2, 0, 0, 1, 3, 0, dfdOffset, 92, kvdOffset, 72 };
            for ( UInt32 i=0; i<13; ++i )
                ASSERT_TRUE( header[ i ] == ReadU32( file, 12 + i * 4 ) );
            ASSERT_TRUE( 0 == ReadU64( file, 64 ) && 0 == ReadU64( file, 72 ) );
            ASSERT_TRUE( HasDfd( file, dfdOffset, true, false ) );

            // sorted by key, each entry padded to a multiple of 4
            const char keyValues[ 73 ] = "\x12\0\0\0KTXorientation\0rd\0\0\0"
                                         "\x2B\0\0\0KTXwriter\0GUCEF gucefIMAGE CKtx2ImageCodec\0\0";
            ASSERT_TRUE( 0 == memcmp( static_cast< const UInt8* >( file.GetConstBufferPtr() ) + kvdOffset, keyValues, 72 ) );

            // the smallest level comes first in the file, the index lists level 0 first
            const UInt32 dataStart = kvdOffset + 72;
            const UInt32 offsets[ 3 ] = { dataStart + 4 + 8, dataStart + 4, dataStart };
            for ( UInt32 l=0; l<3; ++l )
            {
                const UInt32 size = levels[ l ]->GetTotalSizeInBytes();
                ASSERT_TRUE( offsets[ l ] == ReadU64( file, 80 + 24 * l ) );
                ASSERT_TRUE( size == ReadU64( file, 80 + 24 * l + 8 ) && size == ReadU64( file, 80 + 24 * l + 16 ) );
                ASSERT_TRUE( 0 == offsets[ l ] % 4 );
                ASSERT_TRUE( 0 == memcmp( static_cast< const UInt8* >( file.GetConstBufferPtr() ) + offsets[ l ], levels[ l ]->GetDataPtr(), size ) );
            }
            ASSERT_TRUE( dataStart + 32 + 8 + 4 == file.GetDataSize() );

            CORE::CValueList linear;
            linear.Set( "colourSpace", CORE::CVariant( "linear" ) );
            linear.Set( "alphaMode", CORE::CVariant( "premultiplied" ) );
            ASSERT_TRUE( EncodeKtx2( image, linear, file ) );
            ASSERT_TRUE( 37 == ReadU32( file, 12 ) );
            ASSERT_TRUE( HasDfd( file, dfdOffset, false, true ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx2ReaderScope( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: the reader turns bottom up files over, keeps unknown keys and refuses what it does not read" )
        try
        {
            IMAGE::CImage::TMipMapList levels = MakeChain( 4, 4, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), file ) );
            const UInt32 kvdOffset = ReadU32( file, 56 );
            IMAGE::CImage decoded;

            // no level count: one level
            IMAGE::CImage single( levels[ 0 ] );
            CORE::CDynamicBuffer singleFile;
            ASSERT_TRUE( EncodeKtx2( single, CORE::CValueList(), singleFile ) );
            PutU32( singleFile, 40, 0 );
            ASSERT_TRUE( DecodeKtx2( singleFile, decoded ) );
            ASSERT_TRUE( 1 == decoded.GetMipmapLevels( 0 ) && IsSamePicture( *decoded.GetPixelMap( 0, 0 ), *levels[ 0 ] ) );

            // rows from the bottom up: "rd" becomes "ru". The value follows the length and "KTXorientation" with its zero
            CORE::CDynamicBuffer bottomUp( file );
            static_cast< UInt8* >( bottomUp.GetBufferPtr() )[ kvdOffset + 4 + 15 + 1 ] = 'u';
            ASSERT_TRUE( DecodeKtx2( bottomUp, decoded ) );
            const UInt8* in = static_cast< const UInt8* >( levels[ 0 ]->GetDataPtr() );
            const UInt8* out = static_cast< const UInt8* >( decoded.GetPixelMap( 0, 0 )->GetDataPtr() );
            for ( UInt32 y=0; y<4; ++y )
                ASSERT_TRUE( 0 == memcmp( out + y * 16, in + ( 3 - y ) * 16, 16 ) );
            ASSERT_TRUE( 3 == decoded.GetMetaData().GetKeyCount() );
            // columns from the right are not read
            CORE::CDynamicBuffer rightToLeft( file );
            static_cast< UInt8* >( rightToLeft.GetBufferPtr() )[ kvdOffset + 4 + 15 ] = 'l';
            ASSERT_FALSE( DecodeKtx2( rightToLeft, decoded ) );

            // a key the reader does not know is kept as meta-data: the writer key, renamed to one of the same length
            CORE::CDynamicBuffer renamed( file );
            memcpy( static_cast< UInt8* >( renamed.GetBufferPtr() ) + kvdOffset + 24 + 4, "MyOwnKey!", 9 );
            ASSERT_TRUE( DecodeKtx2( renamed, decoded ) );
            ASSERT_TRUE( IMAGE::CKtx2ImageCodec::WriterName == GetText( decoded.GetMetaData(), "ktx2.MyOwnKey!" ) );

            // the other formats that are read; the descriptor says what the colour means
            const UInt32 formats[ 3 ] = { 37, 44, 50 };
            for ( UInt32 i=0; i<3; ++i )
            {
                CORE::CDynamicBuffer variant( file );
                PutU32( variant, 12, formats[ i ] );
                ASSERT_TRUE( DecodeKtx2( variant, decoded ) );
                ASSERT_TRUE( ( 37 == formats[ i ] ? IMAGE::PSF_RGBA : IMAGE::PSF_BGRA ) == decoded.GetPixelMap( 0, 0 )->GetPixelStorageFormat() );
                ASSERT_TRUE( "srgb" == GetText( decoded.GetMetaData(), "colourSpace" ) );
            }

            ASSERT_TRUE( IsRefusedWith( file, 0, 0 ) );             // identifier
            ASSERT_TRUE( IsRefusedWith( file, 12, 23 ) );           // another format
            ASSERT_TRUE( IsRefusedWith( file, 24, 0 ) );            // one dimensional
            ASSERT_TRUE( IsRefusedWith( file, 28, 4 ) );            // three dimensional
            ASSERT_TRUE( IsRefusedWith( file, 32, 2 ) );            // array
            ASSERT_TRUE( IsRefusedWith( file, 36, 6 ) );            // cubemap
            ASSERT_TRUE( IsRefusedWith( file, 40, 9 ) );            // more levels than the size has
            ASSERT_TRUE( IsRefusedWith( file, 44, 1 ) );            // BasisLZ
            ASSERT_TRUE( IsRefusedWith( file, 44, 2 ) );            // Zstandard: the data of the file is not a Zstandard stream
            ASSERT_TRUE( IsRefusedWith( file, 44, 3 ) );            // zlib: the data of the file is not a zlib stream
            ASSERT_TRUE( IsRefusedWith( file, 44, 4 ) );            // a scheme that does not exist
            ASSERT_TRUE( IsRefusedWith( file, 88, 60 ) );           // the byte length of level 0
            ASSERT_TRUE( IsRefusedWith( file, 96, 60 ) );           // the uncompressed byte length of level 0
            ASSERT_TRUE( IsRefusedWith( file, 80, file.GetDataSize() - 32 ) );     // a level beyond the end
            ASSERT_TRUE( IsRefusedWith( file, 84, 0x80000000 ) );   // an offset far beyond the end
            ASSERT_TRUE( IsRefusedWith( file, 48, file.GetDataSize() - 4 ) );      // the descriptor beyond the end
            ASSERT_TRUE( IsRefusedWith( file, 60, 0x00FFFFFF ) );   // key/value data larger than the file
            ASSERT_TRUE( IsRefusedWith( file, kvdOffset, 1000 ) );  // an entry larger than the key/value data

            CORE::CDynamicBuffer truncated( file );
            truncated.SetDataSize( file.GetDataSize() - 1 );
            ASSERT_FALSE( DecodeKtx2( truncated, decoded ) );
            truncated.SetDataSize( 60 );
            ASSERT_FALSE( DecodeKtx2( truncated, decoded ) );
            truncated.SetDataSize( 0 );
            ASSERT_FALSE( DecodeKtx2( truncated, decoded ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestKtx2Registration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: CImage saves and loads ktx2 through the built-in codec" )
        try
        {
            CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
            CORE::CCodecRegistry::TICodecPtrVector providers;
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "ktx2", providers ) && 1 == providers.size() );
            ASSERT_TRUE( !providers.empty() && "GUCEF::IMAGE::CKtx2ImageCodec" == providers[ 0 ]->GetClassTypeName() );
            providers.clear();

            IMAGE::CImageCodecCapabilities::SImageCodecInfo info;
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "ktx2", info ) );
            ASSERT_TRUE( info.canEncode && info.canDecode && info.mipLevels && !info.multipleFrames );
            // a codec without the capability does not hold levels
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "png", info ) && !info.mipLevels );

            IMAGE::CImage::TMipMapList levels = MakeChain( 12, 6, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            CORE::CDynamicBuffer saved;
            CORE::CDynamicBufferAccess savedAccess( &saved, false );
            ASSERT_TRUE( image.Save( savedAccess, "ktx2" ) );
            CORE::CDynamicBuffer direct;
            ASSERT_TRUE( EncodeKtx2( image, CORE::CValueList(), direct ) );
            ASSERT_TRUE( direct.GetDataSize() == saved.GetDataSize() && 0 == memcmp( direct.GetConstBufferPtr(), saved.GetConstBufferPtr(), saved.GetDataSize() ) );

            ASSERT_TRUE( 0 == savedAccess.Setpos( 0 ) );
            IMAGE::CImage loaded;
            ASSERT_TRUE( loaded.Load( savedAccess, "ktx2", true, false ) );
            ASSERT_TRUE( HasSameLevels( loaded, levels ) );

            // pictures of 3 bytes per pixel are widened while the levels are asked for from the smallest up
            IMAGE::CImage::TMipMapList rgbLevels = MakeChain( 7, 5, IMAGE::PSF_RGB );
            IMAGE::CImage rgbImage( rgbLevels );
            CORE::CDynamicBuffer rgbSaved;
            CORE::CDynamicBufferAccess rgbAccess( &rgbSaved, false );
            ASSERT_TRUE( rgbImage.Save( rgbAccess, "ktx2" ) );
            CORE::CDynamicBuffer rgbDirect;
            ASSERT_TRUE( EncodeKtx2( rgbImage, CORE::CValueList(), rgbDirect ) );
            ASSERT_TRUE( rgbDirect.GetDataSize() == rgbSaved.GetDataSize() && 0 == memcmp( rgbDirect.GetConstBufferPtr(), rgbSaved.GetConstBufferPtr(), rgbSaved.GetDataSize() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static const char* const Ktx2PluginGroup = "ktx2imagecodectests";

/*-------------------------------------------------------------------------*/

static bool
LoadCompressionPlugin( const char* name )
{GUCEF_TRACE;

    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetPluginType( "GucefStandardCodecPlugin" );
    metaData.SetModuleFilename( name );
    CORE::CPluginControl& plugins = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( plugins.AddPluginMetaData( metaData, Ktx2PluginGroup, true ) )
        return true;
    metaData.SetModuleFilename( CORE::CString( name ) + "_d" );
    return plugins.AddPluginMetaData( metaData, Ktx2PluginGroup, true );
}

/*-------------------------------------------------------------------------*/

static void
AppendU32( CORE::CDynamicBuffer& buffer, UInt32 value )
{GUCEF_TRACE;

    UInt8 bytes[ 4 ] = { (UInt8) value, (UInt8) ( value >> 8 ), (UInt8) ( value >> 16 ), (UInt8) ( value >> 24 ) };
    buffer.Append( bytes, 4 );
}

/*-------------------------------------------------------------------------*/

static void
AppendU64( CORE::CDynamicBuffer& buffer, UInt64 value )
{GUCEF_TRACE;

    AppendU32( buffer, (UInt32) value );
    AppendU32( buffer, (UInt32) ( value >> 32 ) );
}

/*-------------------------------------------------------------------------*/

static void
FillBytes( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
{GUCEF_TRACE;

    buffer.SetDataSize( size );
    UInt8* data = static_cast< UInt8* >( buffer.GetBufferPtr() );
    UInt32 state = 31337 + seed * 7919;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (UInt8) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  A file without a data format descriptor and without key/value data: the header, the level index and the level data.
 *  'stored' holds the bytes of every level as they are in the file ( level 0 first ), 'uncompressedSizes' what they have
 *  after the supercompression. The data of the levels is written smallest level first, as the format has it.
 */
static void
MakeKtx2Blocks( CORE::CDynamicBuffer& file, UInt32 vkFormat, UInt32 width, UInt32 height, UInt32 levelCount, UInt32 scheme, const CORE::CDynamicBuffer* stored, const UInt32* uncompressedSizes )
{GUCEF_TRACE;

    const UInt8 identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x32, 0x30, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
    file.Clear();
    file.Append( identifier, 12 );
    AppendU32( file, vkFormat );
    AppendU32( file, 1 );                       // type size
    AppendU32( file, width );
    AppendU32( file, height );
    AppendU32( file, 0 );                       // depth
    AppendU32( file, 0 );                       // layers
    AppendU32( file, 1 );                       // faces
    AppendU32( file, levelCount );
    AppendU32( file, scheme );
    AppendU32( file, 0 );                       // data format descriptor
    AppendU32( file, 0 );
    AppendU32( file, 0 );                       // key/value data
    AppendU32( file, 0 );
    AppendU64( file, 0 );                       // supercompression global data
    AppendU64( file, 0 );
    UInt64 offsets[ 16 ];
    UInt64 position = 80 + 24 * levelCount;
    for ( UInt32 i=levelCount; i>0; --i )
    {
        position = ( position + 7 ) & ~(UInt64) 7;
        offsets[ i - 1 ] = position;
        position += stored[ i - 1 ].GetDataSize();
    }
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        AppendU64( file, offsets[ level ] );
        AppendU64( file, stored[ level ].GetDataSize() );
        AppendU64( file, uncompressedSizes[ level ] );
    }
    for ( UInt32 i=levelCount; i>0; --i )
    {
        const UInt8 zero[ 8 ] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        file.Append( zero, (UInt32) ( offsets[ i - 1 ] - file.GetDataSize() ) );
        file.Append( stored[ i - 1 ] );
    }
}

/*-------------------------------------------------------------------------*/

static bool
HasBlockLevels( const IMAGE::CImage& image, IMAGE::CBlockCompression::TFormat format, UInt32 width, UInt32 height, UInt32 levelCount, const CORE::CDynamicBuffer* levels )
{GUCEF_TRACE;

    if ( 1 != image.GetFrameCount() || levelCount != image.GetFrame( 0 ).size() )
        return false;
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        IMAGE::TPixelMapPtr expected;
        CORE::CString problem;
        const UInt32 w = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 h = ( height >> level ) > 0 ? ( height >> level ) : 1;
        if ( !IMAGE::CBlockCompression::DecodeLevel( format, levels[ level ].GetConstBufferPtr(), levels[ level ].GetDataSize(), w, h, expected, problem ) )
            return false;
        if ( !IsSamePicture( *image.GetFrame( 0 )[ level ], *expected ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestKtx2BlockFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: files of the BC and ETC2 and EAC formats decode into the pictures of their blocks, with their colour space" )
        try
        {
            typedef IMAGE::CBlockCompression BC;
            // plain data: the rows of the table that follows, filled as an aggregate
            struct SCase { UInt32 vkFormat; BC::TFormat format; const char* colourSpace; };
            const SCase cases[] =
            {
                { 131, BC::FORMAT_BC1, "linear" }, { 132, BC::FORMAT_BC1, "srgb" }, { 133, BC::FORMAT_BC1, "linear" }, { 134, BC::FORMAT_BC1, "srgb" },
                { 135, BC::FORMAT_BC2, "linear" }, { 136, BC::FORMAT_BC2, "srgb" }, { 137, BC::FORMAT_BC3, "linear" }, { 138, BC::FORMAT_BC3, "srgb" },
                { 139, BC::FORMAT_BC4_UNORM, "linear" }, { 140, BC::FORMAT_BC4_SNORM, "linear" }, { 141, BC::FORMAT_BC5_UNORM, "linear" }, { 142, BC::FORMAT_BC5_SNORM, "linear" },
                { 143, BC::FORMAT_BC6H_UFLOAT, "linear" }, { 144, BC::FORMAT_BC6H_SFLOAT, "linear" }, { 145, BC::FORMAT_BC7, "linear" }, { 146, BC::FORMAT_BC7, "srgb" },
                { 147, BC::FORMAT_ETC2_RGB8, "linear" }, { 148, BC::FORMAT_ETC2_RGB8, "srgb" }, { 149, BC::FORMAT_ETC2_RGB8A1, "linear" }, { 150, BC::FORMAT_ETC2_RGB8A1, "srgb" },
                { 151, BC::FORMAT_ETC2_RGBA8, "linear" }, { 152, BC::FORMAT_ETC2_RGBA8, "srgb" }, { 153, BC::FORMAT_EAC_R11_UNORM, "linear" }, { 154, BC::FORMAT_EAC_R11_SNORM, "linear" },
                { 155, BC::FORMAT_EAC_RG11_UNORM, "linear" }, { 156, BC::FORMAT_EAC_RG11_SNORM, "linear" }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                const SCase& test = cases[ c ];
                CORE::CDynamicBuffer levels[ 4 ];
                UInt32 sizes[ 4 ];
                for ( UInt32 level=0; level<4; ++level )
                {
                    sizes[ level ] = (UInt32) BC::GetLevelSize( test.format, ( 10 >> level ) > 0 ? ( 10 >> level ) : 1, ( 7 >> level ) > 0 ? ( 7 >> level ) : 1 );
                    FillBytes( levels[ level ], sizes[ level ], c * 4 + level );
                    if ( BC::FORMAT_BC7 == test.format )
                        for ( UInt32 b=0; b<sizes[ level ]; b+=16 )
                            static_cast< UInt8* >( levels[ level ].GetBufferPtr() )[ b ] |= 0x40;
                }
                CORE::CDynamicBuffer file;
                MakeKtx2Blocks( file, test.vkFormat, 10, 7, 4, 0, levels, sizes );
                IMAGE::CImage image;
                ASSERT_TRUE( DecodeKtx2( file, image ) );
                ASSERT_TRUE( HasBlockLevels( image, test.format, 10, 7, 4, levels ) );
                ASSERT_TRUE( test.colourSpace == GetText( image.GetMetaData(), "colourSpace" ) );

                // a level whose length is not that of its size, or lies outside the file
                CORE::CDynamicBuffer changed( file );
                PutU32( changed, 88, sizes[ 0 ] + 8 );
                IMAGE::CImage untouched( MakePicture( 2, 2, IMAGE::PSF_RGBA, 3 ) );
                ASSERT_FALSE( DecodeKtx2( changed, untouched ) );
                ASSERT_TRUE( 1 == untouched.GetMipmapLevels( 0 ) && 2 == untouched.GetPixelMap( 0, 0 )->GetWidthInPixels() );
                CORE::CDynamicBuffer truncated( file );
                truncated.SetDataSize( file.GetDataSize() - 1 );
                ASSERT_FALSE( DecodeKtx2( truncated, untouched ) );
            }

            // the formats of the Vulkan that are not read: a compressed one the module has no decoder for ( ASTC 4x4 ), the undefined format of Basis Universal
            CORE::CDynamicBuffer level[ 1 ];
            FillBytes( level[ 0 ], 16, 1 );
            const UInt32 size = 16;
            CORE::CDynamicBuffer file;
            IMAGE::CImage image;
            MakeKtx2Blocks( file, 157, 4, 4, 1, 0, level, &size );
            ASSERT_FALSE( DecodeKtx2( file, image ) );
            MakeKtx2Blocks( file, 0, 4, 4, 1, 0, level, &size );
            ASSERT_FALSE( DecodeKtx2( file, image ) );
            MakeKtx2Blocks( file, 137, 4, 4, 1, 1, level, &size );          // BasisLZ
            ASSERT_FALSE( DecodeKtx2( file, image ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Compresses with the codec of the compression family of the registry */
static bool
Compress( const char* type, const CORE::CDynamicBuffer& data, CORE::CDynamicBuffer& compressed )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, type, codecs ) || codecs.empty() )
        return false;
    CORE::CDynamicBuffer copy( data );
    CORE::CDynamicBufferAccess source( &copy, false );
    compressed.Clear( true );
    CORE::CDynamicBufferAccess destination( &compressed, false );
    return codecs.front()->Encode( source, destination );
}

/*-------------------------------------------------------------------------*/

static void
TestKtx2Supercompression( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "KTX2 codec: levels supercompressed with Zstandard and zlib are decompressed, a missing or failing codec refuses the file" )
        try
        {
            typedef IMAGE::CBlockCompression BC;
            ASSERT_TRUE( LoadCompressionPlugin( "codecspluginZSTD" ) );
            ASSERT_TRUE( LoadCompressionPlugin( "codecspluginZLIB" ) );

            // streams of independent compressors ( the zstd command line tool 1.5.5, python zlib ) of four equal red BC1 blocks
            static const UInt8 zstdStream[ 23 ] = { 0x28, 0xB5, 0x2F, 0xFD, 0x00, 0x68, 0x75, 0x00, 0x00, 0x40, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0xC1, 0xCB, 0x05 };
            static const UInt8 zlibStream[ 14 ] = { 0x78, 0xDA, 0x63, 0xF8, 0xC1, 0x00, 0x01, 0x38, 0x68, 0x00, 0x49, 0xC0, 0x03, 0xE1 };
            const UInt8 redBlock[ 8 ] = { 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
            CORE::CDynamicBuffer redLevel;
            for ( UInt32 i=0; i<4; ++i )
                redLevel.Append( redBlock, 8 );
            const UInt32 redSize = 32;
            for ( UInt32 scheme=2; scheme<=3; ++scheme )
            {
                CORE::CDynamicBuffer stored[ 1 ];
                stored[ 0 ].Append( 2 == scheme ? zstdStream : zlibStream, 2 == scheme ? 23 : 14 );
                CORE::CDynamicBuffer file;
                MakeKtx2Blocks( file, 133, 8, 8, 1, scheme, stored, &redSize );
                IMAGE::CImage image;
                ASSERT_TRUE( DecodeKtx2( file, image ) );
                ASSERT_TRUE( HasBlockLevels( image, BC::FORMAT_BC1, 8, 8, 1, &redLevel ) );
                const UInt8* data = static_cast< const UInt8* >( image.GetPixelMap( 0, 0 )->GetDataPtr() );
                ASSERT_TRUE( 255 == data[ 0 ] && 0 == data[ 1 ] && 0 == data[ 2 ] && 255 == data[ 3 ] );

                // a stream that is not what the length of the level says, and one that is cut off
                CORE::CDynamicBuffer wrongSize( file );
                const UInt32 tooBig = 40;
                MakeKtx2Blocks( wrongSize, 133, 8, 8, 1, scheme, stored, &tooBig );
                IMAGE::CImage untouched( MakePicture( 2, 2, IMAGE::PSF_RGBA, 3 ) );
                ASSERT_FALSE( DecodeKtx2( wrongSize, untouched ) );
                ASSERT_TRUE( 1 == untouched.GetMipmapLevels( 0 ) && 2 == untouched.GetPixelMap( 0, 0 )->GetWidthInPixels() );
                CORE::CDynamicBuffer cut[ 1 ];
                cut[ 0 ].Append( stored[ 0 ].GetConstBufferPtr(), stored[ 0 ].GetDataSize() - 6 );
                MakeKtx2Blocks( wrongSize, 133, 8, 8, 1, scheme, cut, &redSize );
                ASSERT_FALSE( DecodeKtx2( wrongSize, untouched ) );
            }

            // a chain of levels compressed by the codecs of the registry, uncompressed levels of the same file for comparison
            for ( UInt32 scheme=2; scheme<=3; ++scheme )
            {
                CORE::CDynamicBuffer levels[ 4 ];
                CORE::CDynamicBuffer stored[ 4 ];
                UInt32 sizes[ 4 ];
                for ( UInt32 level=0; level<4; ++level )
                {
                    sizes[ level ] = (UInt32) BC::GetLevelSize( BC::FORMAT_BC3, ( 16 >> level ), ( 8 >> level ) > 0 ? ( 8 >> level ) : 1 );
                    FillBytes( levels[ level ], sizes[ level ], scheme * 5 + level );
                    // blocks that repeat compress to less than their size
                    if ( level < 2 )
                        for ( UInt32 b=16; b<sizes[ level ]; ++b )
                            static_cast< UInt8* >( levels[ level ].GetBufferPtr() )[ b ] = static_cast< UInt8* >( levels[ level ].GetBufferPtr() )[ b % 16 ];
                    ASSERT_TRUE( Compress( 2 == scheme ? "zstd" : "zlib", levels[ level ], stored[ level ] ) );
                }
                ASSERT_TRUE( stored[ 0 ].GetDataSize() < sizes[ 0 ] );
                CORE::CDynamicBuffer file;
                MakeKtx2Blocks( file, 137, 16, 8, 4, scheme, stored, sizes );
                IMAGE::CImage image;
                ASSERT_TRUE( DecodeKtx2( file, image ) );
                ASSERT_TRUE( HasBlockLevels( image, BC::FORMAT_BC3, 16, 8, 4, levels ) );

                // the level of one of the schemes with a length of 0 is not a stream
                CORE::CDynamicBuffer empty[ 4 ];
                MakeKtx2Blocks( file, 137, 16, 8, 4, scheme, empty, sizes );
                ASSERT_FALSE( DecodeKtx2( file, image ) );
            }

            // an uncompressed level of an uncompressed format in a supercompressed file
            CORE::CDynamicBuffer pictureLevel;
            FillBytes( pictureLevel, 4 * 4 * 4, 77 );
            CORE::CDynamicBuffer compressedPicture[ 1 ];
            ASSERT_TRUE( Compress( "zstd", pictureLevel, compressedPicture[ 0 ] ) );
            const UInt32 pictureSize = 64;
            CORE::CDynamicBuffer pictureFile;
            MakeKtx2Blocks( pictureFile, 37, 4, 4, 1, 2, compressedPicture, &pictureSize );
            IMAGE::CImage picture;
            ASSERT_TRUE( DecodeKtx2( pictureFile, picture ) );
            ASSERT_TRUE( 0 == memcmp( picture.GetPixelMap( 0, 0 )->GetDataPtr(), pictureLevel.GetConstBufferPtr(), 64 ) );

            // without the plugins there is no codec: the file is refused and says why
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( Ktx2PluginGroup ) );
            ASSERT_FALSE( DecodeKtx2( pictureFile, picture ) );
            CORE::CDynamicBuffer stored2[ 1 ];
            stored2[ 0 ].Append( zlibStream, 14 );
            CORE::CDynamicBuffer zlibFile;
            MakeKtx2Blocks( zlibFile, 133, 8, 8, 1, 3, stored2, &redSize );
            IMAGE::CImage nothing;
            ASSERT_FALSE( DecodeKtx2( zlibFile, nothing ) );
            ASSERT_FALSE( nothing.HasFrames() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformKtx2ImageCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.Ktx2ImageCodec" );

    TestKtx2RoundTrip();
    TestKtx2Structure();
    TestKtx2ReaderScope();
    TestKtx2BlockFormats();
    TestKtx2Supercompression();
    TestKtx2Registration();
}

/*-------------------------------------------------------------------------*/
