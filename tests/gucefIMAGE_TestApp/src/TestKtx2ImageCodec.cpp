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
            ASSERT_TRUE( IsRefusedWith( file, 44, 2 ) );            // Zstandard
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

void
PerformKtx2ImageCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.Ktx2ImageCodec" );

    TestKtx2RoundTrip();
    TestKtx2Structure();
    TestKtx2ReaderScope();
    TestKtx2Registration();
}

/*-------------------------------------------------------------------------*/
