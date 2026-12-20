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

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CIMAGECONVERTER_H
#include "gucefIMAGE_CImageConverter.h"
#define GUCEF_IMAGE_CIMAGECONVERTER_H
#endif /* GUCEF_IMAGE_CIMAGECONVERTER_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#include "TestDdsImageCodec.h"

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

/** The plugin group of the tests, so unloading it touches nothing else */
const char* DdsTestPluginGroup = "ddsimagecodectests";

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

bool
EncodeDds( const IMAGE::CImage& image, const CORE::CValueList& params, CORE::CDynamicBuffer& file )
{
    file.Clear();
    CORE::CDynamicBufferAccess access( &file, false );
    IMAGE::CDdsImageCodec codec;
    return codec.Encode( image, access, params );
}

/*-------------------------------------------------------------------------*/

bool
DecodeDds( const CORE::CDynamicBuffer& file, IMAGE::CImage& image )
{
    CORE::CDynamicBuffer copy( file );
    CORE::CDynamicBufferAccess access( &copy, false );
    IMAGE::CDdsImageCodec codec;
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
    return !DecodeDds( changed, image ) && !image.HasFrames();
}

/*-------------------------------------------------------------------------*/

/** Checks the 124 byte header behind the magic against the values the layout asks for */
bool
HasDdsHeader( const CORE::CDynamicBuffer& file, UInt32 flags, UInt32 height, UInt32 width, UInt32 levels, const UInt32 pixelFormat[ 8 ], UInt32 caps )
{
    if ( file.GetDataSize() < 128 || 0 != memcmp( file.GetConstBufferPtr(), "DDS ", 4 ) )
        return false;
    UInt32 expected[ 31 ];
    memset( expected, 0, sizeof( expected ) );
    expected[ 0 ] = 124;
    expected[ 1 ] = flags;
    expected[ 2 ] = height;
    expected[ 3 ] = width;
    expected[ 4 ] = width * 4;
    expected[ 6 ] = levels;
    for ( UInt32 i=0; i<8; ++i )
        expected[ 18 + i ] = pixelFormat[ i ];
    expected[ 26 ] = caps;
    for ( UInt32 i=0; i<31; ++i )
    {
        if ( expected[ i ] != ReadU32( file, 4 + i * 4 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
HasDx10Header( const CORE::CDynamicBuffer& file, UInt32 dxgiFormat, UInt32 alphaMode )
{
    return file.GetDataSize() >= 148 && dxgiFormat == ReadU32( file, 128 ) && 3 == ReadU32( file, 132 ) &&
           0 == ReadU32( file, 136 ) && 1 == ReadU32( file, 140 ) && alphaMode == ReadU32( file, 144 );
}

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const CORE::CString& pluginName )
{
    CORE::CPluginMetaData pluginMetaData;
    pluginMetaData.SetPluginType( "GucefImageCodecPlugin" );
    pluginMetaData.SetFullModulePath( "$MODULEDIR$" );
    pluginMetaData.SetModuleFilename( pluginName );
    pluginMetaData.SetAltModuleFilename( pluginName + "_d" );
    pluginMetaData.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData, DdsTestPluginGroup, true, true );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestDdsRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: a full mipmap chain of an RGBA picture is read back exactly" )
        try
        {
            const UInt32 sizes[ 3 ][ 3 ] = { { 64, 64, 7 }, { 37, 5, 6 }, { 1, 1, 1 } };
            for ( UInt32 i=0; i<3; ++i )
            {
                IMAGE::CImage::TMipMapList levels = MakeChain( sizes[ i ][ 0 ], sizes[ i ][ 1 ], IMAGE::PSF_RGBA );
                ASSERT_TRUE( sizes[ i ][ 2 ] == levels.size() );
                IMAGE::CImage image( levels );

                CORE::CDynamicBuffer file;
                ASSERT_TRUE( EncodeDds( image, CORE::CValueList(), file ) );
                IMAGE::CImage decoded;
                ASSERT_TRUE( DecodeDds( file, decoded ) );
                ASSERT_TRUE( HasSameLevels( decoded, levels ) );
                ASSERT_TRUE( "srgb" == GetText( decoded.GetMetaData(), "colourSpace" ) );
                ASSERT_TRUE( "straight" == GetText( decoded.GetMetaData(), "alphaMode" ) );

                // the same input and parameters give the same bytes
                CORE::CDynamicBuffer again;
                ASSERT_TRUE( EncodeDds( image, CORE::CValueList(), again ) );
                ASSERT_TRUE( again.GetDataSize() == file.GetDataSize() && 0 == memcmp( again.GetConstBufferPtr(), file.GetConstBufferPtr(), file.GetDataSize() ) );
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
TestDdsInputFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: BGRA and RGB pictures are written as RGBA, what cannot be written is refused" )
        try
        {
            const IMAGE::TPixelStorageFormat formats[ 3 ] = { IMAGE::PSF_BGRA, IMAGE::PSF_RGB, IMAGE::PSF_BGR };
            for ( UInt32 f=0; f<3; ++f )
            {
                IMAGE::CImage::TMipMapList levels = MakeChain( 6, 3, formats[ f ] );
                IMAGE::CImage image( levels );
                CORE::CDynamicBuffer file;
                ASSERT_TRUE( EncodeDds( image, CORE::CValueList(), file ) );
                IMAGE::CImage decoded;
                ASSERT_TRUE( DecodeDds( file, decoded ) );
                ASSERT_TRUE( levels.size() == decoded.GetMipmapLevels( 0 ) );

                const bool hasAlpha = IMAGE::PSF_BGRA == formats[ f ];
                const bool swapped = IMAGE::PSF_RGB != formats[ f ];
                const UInt32 channels = hasAlpha ? 4 : 3;
                bool same = true;
                for ( UInt32 l=0; l<decoded.GetMipmapLevels( 0 ) && l<levels.size(); ++l )
                {
                    const IMAGE::TPixelMapPtr result = decoded.GetPixelMap( 0, l );
                    same = same && IMAGE::PSF_RGBA == result->GetPixelStorageFormat() && result->GetPixelCount() == levels[ l ]->GetPixelCount();
                    const UInt8* in = static_cast< const UInt8* >( levels[ l ]->GetDataPtr() );
                    const UInt8* out = static_cast< const UInt8* >( result->GetDataPtr() );
                    for ( UInt32 p=0; same && p<result->GetPixelCount(); ++p, in+=channels, out+=4 )
                    {
                        same = out[ 0 ] == in[ swapped ? 2 : 0 ] && out[ 1 ] == in[ 1 ] && out[ 2 ] == in[ swapped ? 0 : 2 ] &&
                               out[ 3 ] == ( hasAlpha ? in[ 3 ] : 255 );
                    }
                }
                ASSERT_TRUE( same );
                ASSERT_TRUE( ( hasAlpha ? "straight" : "opaque" ) == GetText( decoded.GetMetaData(), "alphaMode" ) );
                ASSERT_TRUE( HasDx10Header( file, 29, hasAlpha ? 1 : 3 ) );
            }

            CORE::CDynamicBuffer file;
            IMAGE::CImage hsv( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 4, 4, IMAGE::PSF_HSV, GUCEF::DATATYPE_UINT8 ) ) );
            ASSERT_FALSE( EncodeDds( hsv, CORE::CValueList(), file ) );
            IMAGE::CImage deep( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 4, 4, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_UINT16 ) ) );
            ASSERT_FALSE( EncodeDds( deep, CORE::CValueList(), file ) );
            IMAGE::CImage empty;
            ASSERT_FALSE( EncodeDds( empty, CORE::CValueList(), file ) );

            // a second level that is not half the first one
            IMAGE::CImage::TMipMapList wrong;
            wrong.push_back( MakePicture( 8, 8, IMAGE::PSF_RGBA, 1 ) );
            wrong.push_back( MakePicture( 3, 4, IMAGE::PSF_RGBA, 2 ) );
            IMAGE::CImage wrongImage( wrong );
            ASSERT_FALSE( EncodeDds( wrongImage, CORE::CValueList(), file ) );
            // more levels than the size can have
            IMAGE::CImage::TMipMapList tooMany;
            tooMany.push_back( MakePicture( 1, 1, IMAGE::PSF_RGBA, 1 ) );
            tooMany.push_back( MakePicture( 1, 1, IMAGE::PSF_RGBA, 2 ) );
            IMAGE::CImage tooManyImage( tooMany );
            ASSERT_FALSE( EncodeDds( tooManyImage, CORE::CValueList(), file ) );

            IMAGE::CImage plain( MakePicture( 2, 2, IMAGE::PSF_RGBA, 1 ) );
            const char* const unknown[ 3 ][ 2 ] = { { "header", "dx9" }, { "colourSpace", "gamma" }, { "alphaMode", "keyed" } };
            for ( UInt32 i=0; i<3; ++i )
            {
                CORE::CValueList params;
                params.Set( unknown[ i ][ 0 ], CORE::CVariant( unknown[ i ][ 1 ] ) );
                ASSERT_FALSE( EncodeDds( plain, params, file ) );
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
TestDdsHeaderBytes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: the bytes of the headers, with the DX10 extension and without it" )
        try
        {
            const UInt32 dx10Format[ 8 ] = { 32, 0x4, 0x30315844, 0, 0, 0, 0, 0 };
            const UInt32 legacyFormat[ 8 ] = { 32, 0x41, 0, 32, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000 };

            IMAGE::CImage::TMipMapList levels = MakeChain( 4, 2, IMAGE::PSF_RGBA );
            ASSERT_TRUE( 3 == levels.size() );
            IMAGE::CImage chain( levels );
            const UInt32 pixelBytes = 32 + 8 + 4;

            CORE::CDynamicBuffer file;
            ASSERT_TRUE( EncodeDds( chain, CORE::CValueList(), file ) );
            ASSERT_TRUE( HasDdsHeader( file, 0x2100F, 2, 4, 3, dx10Format, 0x401008 ) );
            ASSERT_TRUE( HasDx10Header( file, 29, 1 ) );
            ASSERT_TRUE( 4 + 124 + 20 + pixelBytes == file.GetDataSize() );
            // level 0 first, each level directly after the previous one
            const UInt8* data = static_cast< const UInt8* >( file.GetConstBufferPtr() );
            ASSERT_TRUE( 0 == memcmp( data + 148, levels[ 0 ]->GetDataPtr(), 32 ) );
            ASSERT_TRUE( 0 == memcmp( data + 180, levels[ 1 ]->GetDataPtr(), 8 ) );
            ASSERT_TRUE( 0 == memcmp( data + 188, levels[ 2 ]->GetDataPtr(), 4 ) );

            CORE::CValueList linear;
            linear.Set( "colourSpace", CORE::CVariant( "linear" ) );
            linear.Set( "alphaMode", CORE::CVariant( "premultiplied" ) );
            ASSERT_TRUE( EncodeDds( chain, linear, file ) );
            ASSERT_TRUE( HasDdsHeader( file, 0x2100F, 2, 4, 3, dx10Format, 0x401008 ) );
            ASSERT_TRUE( HasDx10Header( file, 28, 2 ) );

            // the meta-data of the image says it when the parameters do not, the parameters come first
            chain.GetMetaData().Set( "colourSpace", CORE::CVariant( "linear" ) );
            chain.GetMetaData().Set( "alphaMode", CORE::CVariant( "premultiplied" ) );
            ASSERT_TRUE( EncodeDds( chain, CORE::CValueList(), file ) );
            ASSERT_TRUE( HasDx10Header( file, 28, 2 ) );
            CORE::CValueList opaque;
            opaque.Set( "alphaMode", CORE::CVariant( "opaque" ) );
            opaque.Set( "colourSpace", CORE::CVariant( "srgb" ) );
            ASSERT_TRUE( EncodeDds( chain, opaque, file ) );
            ASSERT_TRUE( HasDx10Header( file, 29, 3 ) );

            CORE::CValueList legacy;
            legacy.Set( "header", CORE::CVariant( "legacy" ) );
            ASSERT_TRUE( EncodeDds( chain, legacy, file ) );
            ASSERT_TRUE( HasDdsHeader( file, 0x2100F, 2, 4, 3, legacyFormat, 0x401008 ) );
            ASSERT_TRUE( 4 + 124 + pixelBytes == file.GetDataSize() );
            IMAGE::CImage decoded;
            ASSERT_TRUE( DecodeDds( file, decoded ) );
            ASSERT_TRUE( HasSameLevels( decoded, levels ) );
            ASSERT_TRUE( 0 == decoded.GetMetaData().GetKeyCount() );

            // without levels neither the mipmap count flag nor the mipmap caps are there
            IMAGE::CImage single( levels[ 0 ] );
            ASSERT_TRUE( EncodeDds( single, CORE::CValueList(), file ) );
            ASSERT_TRUE( HasDdsHeader( file, 0x100F, 2, 4, 1, dx10Format, 0x1000 ) );
            ASSERT_TRUE( 4 + 124 + 20 + 32 == file.GetDataSize() );

            // of an image with more frames the first one is written
            IMAGE::CImage animated( levels[ 0 ] );
            IMAGE::TPixelMapPtr second = MakePicture( 4, 2, IMAGE::PSF_RGBA, 9 );
            animated.AddFrame( second, 10 );
            CORE::CDynamicBuffer firstFrame;
            ASSERT_TRUE( EncodeDds( animated, CORE::CValueList(), firstFrame ) );
            ASSERT_TRUE( firstFrame.GetDataSize() == file.GetDataSize() && 0 == memcmp( firstFrame.GetConstBufferPtr(), file.GetConstBufferPtr(), file.GetDataSize() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDdsReaderScope( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: the reader takes the common uncompressed 32 bit variants and refuses the formats it does not know" )
        try
        {
            IMAGE::CImage::TMipMapList levels = MakeChain( 4, 4, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            CORE::CDynamicBuffer dx10;
            ASSERT_TRUE( EncodeDds( image, CORE::CValueList(), dx10 ) );
            CORE::CValueList legacyParams;
            legacyParams.Set( "header", CORE::CVariant( "legacy" ) );
            CORE::CDynamicBuffer legacy;
            ASSERT_TRUE( EncodeDds( image, legacyParams, legacy ) );
            const UInt8* level0 = static_cast< const UInt8* >( levels[ 0 ]->GetDataPtr() );

            // legacy BGRA masks
            CORE::CDynamicBuffer bgra( legacy );
            PutU32( bgra, 92, 0x00FF0000 );
            PutU32( bgra, 100, 0x000000FF );
            IMAGE::CImage decoded;
            ASSERT_TRUE( DecodeDds( bgra, decoded ) );
            ASSERT_TRUE( IMAGE::PSF_BGRA == decoded.GetPixelMap( 0, 0 )->GetPixelStorageFormat() );
            ASSERT_TRUE( 0 == memcmp( decoded.GetPixelMap( 0, 0 )->GetDataPtr(), level0, 64 ) );
            ASSERT_TRUE( 3 == decoded.GetMipmapLevels( 0 ) );

            // legacy 32 bit RGB without alpha: the fourth byte holds nothing
            CORE::CDynamicBuffer noAlpha( legacy );
            PutU32( noAlpha, 80, 0x40 );
            PutU32( noAlpha, 104, 0 );
            ASSERT_TRUE( DecodeDds( noAlpha, decoded ) );
            const UInt8* opaqueData = static_cast< const UInt8* >( decoded.GetPixelMap( 0, 0 )->GetDataPtr() );
            bool opaque = true;
            for ( UInt32 p=0; p<16; ++p )
                opaque = opaque && opaqueData[ p * 4 ] == level0[ p * 4 ] && 255 == opaqueData[ p * 4 + 3 ];
            ASSERT_TRUE( opaque );
            ASSERT_TRUE( "opaque" == GetText( decoded.GetMetaData(), "alphaMode" ) );

            // the BGRA formats of DX10
            const UInt32 formats[ 3 ] = { 87, 91, 28 };
            for ( UInt32 i=0; i<3; ++i )
            {
                CORE::CDynamicBuffer variant( dx10 );
                PutU32( variant, 128, formats[ i ] );
                ASSERT_TRUE( DecodeDds( variant, decoded ) );
                ASSERT_TRUE( ( 28 == formats[ i ] ? IMAGE::PSF_RGBA : IMAGE::PSF_BGRA ) == decoded.GetPixelMap( 0, 0 )->GetPixelStorageFormat() );
                ASSERT_TRUE( ( 91 == formats[ i ] ? "srgb" : "linear" ) == GetText( decoded.GetMetaData(), "colourSpace" ) );
            }

            // refused
            ASSERT_TRUE( IsRefusedWith( legacy, 0, 0x20534444 + 1 ) );       // magic
            CORE::CDynamicBuffer unknownFourCC( legacy );
            PutU32( unknownFourCC, 80, 0x4 );
            ASSERT_TRUE( IsRefusedWith( unknownFourCC, 84, 0x44434241 ) );    // FourCC "ABCD"
            ASSERT_TRUE( IsRefusedWith( dx10, 128, 2 ) );                     // 32 bit float RGBA through DX10
            ASSERT_TRUE( IsRefusedWith( dx10, 128, 1 ) );                     // typeless
            ASSERT_TRUE( IsRefusedWith( legacy, 112, 0x200 | 0x400 ) );       // cubemap bits
            ASSERT_TRUE( IsRefusedWith( legacy, 112, 0x200000 ) );            // volume
            ASSERT_TRUE( IsRefusedWith( dx10, 136, 0x4 ) );                   // cubemap through DX10
            ASSERT_TRUE( IsRefusedWith( dx10, 132, 4 ) );                     // three dimensional resource
            ASSERT_TRUE( IsRefusedWith( dx10, 140, 2 ) );                     // array
            ASSERT_TRUE( IsRefusedWith( legacy, 88, 24 ) );                   // another bit count
            ASSERT_TRUE( IsRefusedWith( legacy, 92, 0x0000F800 ) );           // other masks
            ASSERT_TRUE( IsRefusedWith( legacy, 28, 12 ) );                   // more levels than the size has
            ASSERT_TRUE( IsRefusedWith( legacy, 16, 0x40000000 ) );           // a width whose level size overflows
            ASSERT_TRUE( IsRefusedWith( legacy, 12, 16000 ) );                // a height the data is far too small for

            // truncated data
            CORE::CDynamicBuffer truncated( dx10 );
            truncated.SetDataSize( dx10.GetDataSize() - 1 );
            IMAGE::CImage untouched( levels[ 2 ] );
            ASSERT_FALSE( DecodeDds( truncated, untouched ) );
            ASSERT_TRUE( 1 == untouched.GetMipmapLevels( 0 ) && IsSamePicture( *untouched.GetPixelMap( 0, 0 ), *levels[ 2 ] ) );
            truncated.SetDataSize( 100 );
            ASSERT_FALSE( DecodeDds( truncated, untouched ) );
            truncated.SetDataSize( 0 );
            ASSERT_FALSE( DecodeDds( truncated, untouched ) );

            // the meta-data is read from the headers alone
            CORE::CDynamicBuffer headersOnly( dx10 );
            headersOnly.SetDataSize( 148 );
            CORE::CDynamicBufferAccess headersAccess( &headersOnly, false );
            IMAGE::CDdsImageCodec codec;
            CORE::CValueList metaData;
            ASSERT_TRUE( codec.DecodeMetaData( headersAccess, metaData ) );
            ASSERT_TRUE( 148 == headersAccess.Tell() );
            ASSERT_TRUE( "srgb" == GetText( metaData, "colourSpace" ) && "straight" == GetText( metaData, "alphaMode" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDdsRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: CImage saves and loads dds through the built-in codec, which the plugin of FreeImage leaves alone" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
            CORE::CCodecRegistry::TICodecPtrVector providers;
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "dds", providers ) && 1 == providers.size() );
            ASSERT_TRUE( !providers.empty() && "GUCEF::IMAGE::CDdsImageCodec" == providers[ 0 ]->GetClassTypeName() );
            ASSERT_TRUE( !providers.empty() && ( GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC |
                                                 GUCEF_CODEC_CAPABILITY_MIP_LEVELS ) == providers[ 0 ]->GetCapabilities() );
            providers.clear();
            IMAGE::CDdsImageCodec codec;
            ASSERT_TRUE( IMAGE::CIImageCodec::IMAGECAPABILITY_MIP_LEVELS == codec.GetImageCapabilities() );

            IMAGE::CImageCodecCapabilities::SImageCodecInfo info;
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "dds", info ) );
            ASSERT_TRUE( info.canEncode && info.canDecode && info.mipLevels && !info.multipleFrames );

            IMAGE::CImage::TMipMapList levels = MakeChain( 12, 6, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            CORE::CDynamicBuffer saved;
            CORE::CDynamicBufferAccess savedAccess( &saved, false );
            ASSERT_TRUE( image.Save( savedAccess, "dds" ) );
            CORE::CDynamicBuffer direct;
            ASSERT_TRUE( EncodeDds( image, CORE::CValueList(), direct ) );
            ASSERT_TRUE( direct.GetDataSize() == saved.GetDataSize() && 0 == memcmp( direct.GetConstBufferPtr(), saved.GetConstBufferPtr(), saved.GetDataSize() ) );

            ASSERT_TRUE( 0 == savedAccess.Setpos( 0 ) );
            IMAGE::CImage loaded;
            ASSERT_TRUE( loaded.Load( savedAccess, "dds", true, false ) );
            ASSERT_TRUE( HasSameLevels( loaded, levels ) );

            // pictures of 3 bytes per pixel take the same way
            IMAGE::CImage::TMipMapList bgrLevels = MakeChain( 5, 3, IMAGE::PSF_BGR );
            IMAGE::CImage bgrImage( bgrLevels );
            CORE::CDynamicBuffer bgrSaved;
            CORE::CDynamicBufferAccess bgrAccess( &bgrSaved, false );
            ASSERT_TRUE( bgrImage.Save( bgrAccess, "dds" ) );
            CORE::CDynamicBuffer bgrDirect;
            ASSERT_TRUE( EncodeDds( bgrImage, CORE::CValueList(), bgrDirect ) );
            ASSERT_TRUE( bgrDirect.GetDataSize() == bgrSaved.GetDataSize() && 0 == memcmp( bgrDirect.GetConstBufferPtr(), bgrSaved.GetConstBufferPtr(), bgrSaved.GetDataSize() ) );

            // the converter keeps the levels for a format that holds them
            CORE::CDynamicBuffer native;
            CORE::CDynamicBufferAccess nativeAccess( &native, false );
            ASSERT_TRUE( image.Save( nativeAccess, "gupimg" ) );
            ASSERT_TRUE( 0 == nativeAccess.Setpos( 0 ) );
            CORE::CDynamicBuffer converted;
            CORE::CDynamicBufferAccess convertedAccess( &converted, false );
            IMAGE::CImageConverter converter;
            IMAGE::CImageConversionResult result;
            ASSERT_TRUE( converter.Convert( nativeAccess, "gupimg", convertedAccess, "dds", IMAGE::CImageConversionSettings(), result ) );
            IMAGE::CImage fromConverter;
            ASSERT_TRUE( DecodeDds( converted, fromConverter ) );
            ASSERT_TRUE( HasSameLevels( fromConverter, levels ) );

            // the image plugin of FreeImage leaves dds to the built-in codec, which reads the block compressed formats it does not
            ASSERT_TRUE( LoadTestPlugin( "imgpluginFreeImage" ) );
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "dds", providers ) && 1 == providers.size() );
            ASSERT_TRUE( 1 == providers.size() && "GUCEF::IMAGE::CDdsImageCodec" == providers[ 0 ]->GetClassTypeName() );
            providers.clear();  // a codec that is held keeps its plugin from unloading

            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( DdsTestPluginGroup ) );
            ASSERT_TRUE( codecRegistry.GetCodecs( "ImageCodec", "dds", providers ) && 1 == providers.size() );
            providers.clear();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
FillBlocks( CORE::CDynamicBuffer& blocks, UInt32 count, UInt32 blockSize, UInt32 seed )
{GUCEF_TRACE;

    blocks.SetDataSize( count * blockSize );
    UInt8* data = static_cast< UInt8* >( blocks.GetBufferPtr() );
    UInt32 state = 777 + seed * 104729;
    for ( UInt32 i=0; i<count * blockSize; ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (UInt8) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

/** The 128 bytes of a file with the DX10 extension of 148 bytes when 'dxgiFormat' is not 0, or a legacy FourCC header otherwise */
static void
MakeBlockFile( CORE::CDynamicBuffer& file, UInt32 width, UInt32 height, UInt32 levels, UInt32 dxgiFormat, UInt32 fourCC, const CORE::CDynamicBuffer& blocks )
{GUCEF_TRACE;

    const UInt32 headerSize = 0 != dxgiFormat ? 148 : 128;
    file.SetDataSize( headerSize + blocks.GetDataSize() );
    memset( file.GetBufferPtr(), 0, headerSize );
    PutU32( file, 0, 0x20534444 );
    PutU32( file, 4, 124 );
    PutU32( file, 8, 0x1 | 0x2 | 0x4 | 0x1000 | 0x80000 | ( levels > 1 ? 0x20000 : 0 ) );
    PutU32( file, 12, height );
    PutU32( file, 16, width );
    PutU32( file, 28, levels );
    PutU32( file, 76, 32 );
    PutU32( file, 80, 0x4 );
    PutU32( file, 84, 0 != dxgiFormat ? 0x30315844 : fourCC );
    PutU32( file, 108, 0x1000 | ( levels > 1 ? 0x400008 : 0 ) );
    if ( 0 != dxgiFormat )
    {
        PutU32( file, 128, dxgiFormat );
        PutU32( file, 132, 3 );
        PutU32( file, 140, 1 );
    }
    memcpy( static_cast< UInt8* >( file.GetBufferPtr() ) + headerSize, blocks.GetConstBufferPtr(), blocks.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** Whether every level of the image is what the blocks of that level decode into */
static bool
HasBlockLevels( const IMAGE::CImage& image, IMAGE::CBlockCompression::TFormat format, UInt32 width, UInt32 height, UInt32 levels, const CORE::CDynamicBuffer& blocks )
{GUCEF_TRACE;

    if ( 1 != image.GetFrameCount() || levels != image.GetFrame( 0 ).size() )
        return false;
    UInt64 offset = 0;
    for ( UInt32 level=0; level<levels; ++level )
    {
        const UInt32 levelWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 levelHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        IMAGE::TPixelMapPtr expected;
        CORE::CString problem;
        if ( !IMAGE::CBlockCompression::DecodeLevel( format, static_cast< const UInt8* >( blocks.GetConstBufferPtr() ) + offset, blocks.GetDataSize() - offset, levelWidth, levelHeight, expected, problem ) )
            return false;
        if ( !IsSamePicture( *image.GetFrame( 0 )[ level ], *expected ) )
            return false;
        offset += IMAGE::CBlockCompression::GetLevelSize( format, levelWidth, levelHeight );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestDdsBlockFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: block compressed files decode into the pictures their blocks stand for, with their colour space" )
        try
        {
            typedef IMAGE::CBlockCompression BC;

            // formats of the legacy header and of the DX10 header: width, height, levels, DXGI format (0: legacy), FourCC, format, block size, colour space
            struct SCase { UInt32 width; UInt32 height; UInt32 levels; UInt32 dxgi; UInt32 fourCC; BC::TFormat format; UInt32 blockSize; const char* colourSpace; };
            const SCase cases[] =
            {
                {  8,  8, 4,  0, 0x31545844, BC::FORMAT_BC1, 8, "linear" },          // DXT1
                { 10,  6, 4,  0, 0x33545844, BC::FORMAT_BC2, 16, "linear" },         // DXT3
                {  7,  9, 4,  0, 0x35545844, BC::FORMAT_BC3, 16, "linear" },         // DXT5
                {  4,  4, 1,  0, 0x31495441, BC::FORMAT_BC4_UNORM, 8, "linear" },    // ATI1
                {  5,  5, 3,  0, 0x32495441, BC::FORMAT_BC5_UNORM, 16, "linear" },   // ATI2
                { 12,  8, 4, 71, 0, BC::FORMAT_BC1, 8, "linear" },
                { 12,  8, 4, 72, 0, BC::FORMAT_BC1, 8, "srgb" },
                { 16, 16, 5, 99, 0, BC::FORMAT_BC7, 16, "srgb" },
                { 13,  7, 4, 98, 0, BC::FORMAT_BC7, 16, "linear" },
                { 12,  8, 4, 80, 0, BC::FORMAT_BC4_UNORM, 8, "linear" },
                {  6,  6, 3, 83, 0, BC::FORMAT_BC5_UNORM, 16, "linear" },
                { 11,  5, 3, 95, 0, BC::FORMAT_BC6H_UFLOAT, 16, "linear" }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                const SCase& test = cases[ c ];
                UInt32 blockCount = 0;
                for ( UInt32 level=0; level<test.levels; ++level )
                {
                    const UInt32 w = ( test.width >> level ) > 0 ? ( test.width >> level ) : 1;
                    const UInt32 h = ( test.height >> level ) > 0 ? ( test.height >> level ) : 1;
                    blockCount += ( ( w + 3 ) / 4 ) * ( ( h + 3 ) / 4 );
                }
                CORE::CDynamicBuffer blocks;
                FillBlocks( blocks, blockCount, test.blockSize, c );
                if ( BC::FORMAT_BC7 == test.format )
                {
                    // a mode of the format in every block
                    for ( UInt32 b=0; b<blockCount; ++b )
                        static_cast< UInt8* >( blocks.GetBufferPtr() )[ b * 16 ] |= 0x1;
                }
                CORE::CDynamicBuffer file;
                MakeBlockFile( file, test.width, test.height, test.levels, test.dxgi, test.fourCC, blocks );
                IMAGE::CImage decoded;
                ASSERT_TRUE( DecodeDds( file, decoded ) );
                ASSERT_TRUE( HasBlockLevels( decoded, test.format, test.width, test.height, test.levels, blocks ) );
                ASSERT_TRUE( test.colourSpace == GetText( decoded.GetMetaData(), "colourSpace" ) );
                ASSERT_TRUE( ( BC::FORMAT_BC6H_UFLOAT == test.format ? GUCEF::DATATYPE_LE_FLOAT32 : GUCEF::DATATYPE_UINT8 ) == decoded.GetPixelMap( 0, 0 )->GetPixelComponentDataType() );

                // the meta-data alone
                CORE::CDynamicBuffer copy( file );
                CORE::CDynamicBufferAccess access( &copy, false );
                IMAGE::CDdsImageCodec codec;
                CORE::CValueList metaData;
                ASSERT_TRUE( codec.DecodeMetaData( access, metaData ) );
                ASSERT_TRUE( test.colourSpace == GetText( metaData, "colourSpace" ) );

                // a file that lacks the last block is refused and leaves the image as it was
                CORE::CDynamicBuffer truncated( file );
                truncated.SetDataSize( file.GetDataSize() - 1 );
                IMAGE::CImage untouched( MakePicture( 2, 2, IMAGE::PSF_RGBA, 1 ) );
                ASSERT_FALSE( DecodeDds( truncated, untouched ) );
                ASSERT_TRUE( 1 == untouched.GetMipmapLevels( 0 ) && 2 == untouched.GetPixelMap( 0, 0 )->GetWidthInPixels() );
            }

            // a format that is not known
            CORE::CDynamicBuffer blocks;
            FillBlocks( blocks, 1, 8, 99 );
            CORE::CDynamicBuffer file;
            MakeBlockFile( file, 4, 4, 1, 71, 0, blocks );
            IMAGE::CImage decoded;
            ASSERT_TRUE( DecodeDds( file, decoded ) );
            PutU32( file, 128, 0xFFFF );
            ASSERT_FALSE( DecodeDds( file, decoded ) );

            // an array of block compressed textures and a cubemap are refused
            PutU32( file, 128, 71 );
            PutU32( file, 140, 2 );
            ASSERT_FALSE( DecodeDds( file, decoded ) );
            PutU32( file, 140, 1 );
            PutU32( file, 136, 0x4 );
            ASSERT_FALSE( DecodeDds( file, decoded ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDdsFloatFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DDS codec: half float and float files decode into pictures of 32 bit floats that hold every value, the formats without a pixel map are refused by name" )
        try
        {
            // half floats: 1, 10, 65504 (the largest), -2.5, 0.5, 0, the smallest subnormal and 2048
            const UInt16 halves[ 8 ] = { 0x3C00, 0x4900, 0x7BFF, 0xC100, 0x3800, 0x0000, 0x0001, 0x6800 };
            const Float32 expected[ 8 ] = { 1.0f, 10.0f, 65504.0f, -2.5f, 0.5f, 0.0f, 5.9604645e-8f, 2048.0f };
            IMAGE::CDdsFile half;
            ASSERT_TRUE( half.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 4, 2, 1, 2, 1, false ) );
            // level 0: 8 pixels of 4 half floats, level 1: 2 x 1 pixels
            GUCEF::vector< UInt16 > level0( 32 );
            for ( UInt32 i=0; i<32; ++i )
                level0[ i ] = halves[ i % 8 ];
            ASSERT_TRUE( half.SetLevelData( 0, 0, &level0[ 0 ], 64 ) );
            GUCEF::vector< UInt16 > level1( 8 );
            for ( UInt32 i=0; i<8; ++i )
                level1[ i ] = halves[ 7 - i ];
            ASSERT_TRUE( half.SetLevelData( 0, 1, &level1[ 0 ], 16 ) );
            CORE::CDynamicBuffer halfFile;
            {
                CORE::CDynamicBufferAccess access( &halfFile, false );
                ASSERT_TRUE( half.Save( access ) );
            }
            IMAGE::CImage decoded;
            ASSERT_TRUE( DecodeDds( halfFile, decoded ) );
            ASSERT_TRUE( 2 == decoded.GetMipmapLevels( 0 ) );
            const IMAGE::TPixelMapPtr picture = decoded.GetPixelMap( 0, 0 );
            ASSERT_TRUE( !picture.IsNULL() && IMAGE::PSF_RGBA == picture->GetPixelStorageFormat() && GUCEF::DATATYPE_LE_FLOAT32 == picture->GetPixelComponentDataType() );
            if ( !picture.IsNULL() )
            {
                ASSERT_TRUE( 4 == picture->GetWidthInPixels() && 2 == picture->GetHeightInPixels() );
                const Float32* values = static_cast< const Float32* >( picture->GetDataPtr() );
                bool exact = true;
                for ( UInt32 i=0; i<32; ++i )
                    exact = exact && values[ i ] == expected[ i % 8 ];
                ASSERT_TRUE( exact );
            }
            const IMAGE::TPixelMapPtr second = decoded.GetPixelMap( 0, 1 );
            ASSERT_TRUE( !second.IsNULL() && 2 == second->GetWidthInPixels() && 1 == second->GetHeightInPixels() );
            if ( !second.IsNULL() )
            {
                const Float32* values = static_cast< const Float32* >( second->GetDataPtr() );
                bool exact = true;
                for ( UInt32 i=0; i<8; ++i )
                    exact = exact && values[ i ] == expected[ 7 - i ];
                ASSERT_TRUE( exact );
            }
            ASSERT_TRUE( "linear" == GetText( decoded.GetMetaData(), "colourSpace" ) );

            // one channel of 32 bit floats
            IMAGE::CDdsFile single;
            ASSERT_TRUE( single.Create( IMAGE::CDdsFile::FORMAT_R32F, 3, 3, 1, 1, 1, false ) );
            Float32 singles[ 9 ];
            for ( UInt32 i=0; i<9; ++i )
                singles[ i ] = (Float32) i * 1000.5f - 3.25f;
            ASSERT_TRUE( single.SetLevelData( 0, 0, singles, sizeof( singles ) ) );
            CORE::CDynamicBuffer singleFile;
            {
                CORE::CDynamicBufferAccess access( &singleFile, false );
                ASSERT_TRUE( single.Save( access ) );
            }
            IMAGE::CImage decodedSingle;
            ASSERT_TRUE( DecodeDds( singleFile, decodedSingle ) );
            const IMAGE::TPixelMapPtr grey = decodedSingle.GetPixelMap( 0, 0 );
            ASSERT_TRUE( !grey.IsNULL() && IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE == grey->GetPixelStorageFormat() && GUCEF::DATATYPE_LE_FLOAT32 == grey->GetPixelComponentDataType() );
            if ( !grey.IsNULL() )
                ASSERT_TRUE( 0 == memcmp( grey->GetDataPtr(), singles, sizeof( singles ) ) );

            // the meta-data is read without the pixels
            CORE::CDynamicBuffer headersOnly( halfFile );
            CORE::CDynamicBufferAccess headersAccess( &headersOnly, false );
            IMAGE::CDdsImageCodec codec;
            CORE::CValueList metaData;
            ASSERT_TRUE( codec.DecodeMetaData( headersAccess, metaData ) );
            ASSERT_TRUE( "linear" == GetText( metaData, "colourSpace" ) );

            // a file whose data is cut short is refused, and so is a format that has no pixel map
            CORE::CDynamicBuffer truncated( halfFile );
            truncated.SetDataSize( halfFile.GetDataSize() - 1 );
            IMAGE::CImage untouched;
            ASSERT_FALSE( DecodeDds( truncated, untouched ) );
            ASSERT_FALSE( untouched.HasFrames() );
            IMAGE::CDdsFile twoChannel;
            ASSERT_TRUE( twoChannel.Create( IMAGE::CDdsFile::FORMAT_RG16F, 2, 2, 1, 1, 1, false ) );
            CORE::CDynamicBuffer twoChannelFile;
            {
                CORE::CDynamicBufferAccess access( &twoChannelFile, false );
                ASSERT_TRUE( twoChannel.Save( access ) );
            }
            ASSERT_FALSE( DecodeDds( twoChannelFile, untouched ) );
            ASSERT_FALSE( untouched.HasFrames() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDdsImageCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.DdsImageCodec" );

    TestDdsRoundTrip();
    TestDdsInputFormats();
    TestDdsHeaderBytes();
    TestDdsReaderScope();
    TestDdsBlockFormats();
    TestDdsFloatFormats();
    TestDdsRegistration();
}

/*-------------------------------------------------------------------------*/
