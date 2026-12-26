/*
 *  AssetConverterLib_TestApp: tests of the block compressed texture files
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
#include <algorithm>

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetTextureEncoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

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

const char* const CompressorPluginGroup = "textureencodertests";

/** A format with the least quality its test picture has to keep and the channels that count. A struct as the rows of a constant table that the compiler initialises as an aggregate */
struct SFormatCase
{
    const char* format;
    const char* container;
    UInt32 channels;
    Float32 leastPsnr;
};

const SFormatCase FormatCases[] =
{
    { "BC1", "dds", 3, 32.0f }, { "BC3", "dds", 4, 32.0f }, { "BC4", "dds", 1, 40.0f }, { "BC5", "dds", 2, 40.0f }, { "BC7", "dds", 4, 38.0f },
    { "ETC2_RGB", "ktx", 3, 30.0f }, { "ETC2_RGBA", "ktx", 4, 30.0f }, { "ASTC_4x4", "ktx", 4, 36.0f }, { "ASTC_5x5", "ktx", 4, 34.0f }, { "ASTC_6x6", "ktx", 4, 32.0f }
};
const UInt32 FormatCaseCount = (UInt32) ( sizeof( FormatCases ) / sizeof( FormatCases[ 0 ] ) );

/*-------------------------------------------------------------------------*/

bool
LoadCompressors( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[ 4 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "imgcompresspluginETCPAK", "imgcompresspluginASTCENC" };
    bool isLoaded = true;
    for ( UInt32 i=0; i<4; ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        isLoaded = ( pluginControl.AddPluginFromDir( path + "_d", CompressorPluginGroup, true ) || pluginControl.AddPluginFromDir( path, CompressorPluginGroup, true ) ) && isLoaded;
    }
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

/** Smooth colours with an alpha that is not opaque */
IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height, bool isOpaque )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x, texel += 4 )
        {
            texel[ 0 ] = (UInt8) ( 128.0f + 100.0f * sinf( x * 0.12f ) );
            texel[ 1 ] = (UInt8) ( 128.0f + 90.0f * sinf( x * 0.12f + 0.4f ) );
            texel[ 2 ] = (UInt8) ( 128.0f + 80.0f * sinf( x * 0.12f + 0.8f ) );
            texel[ 3 ] = isOpaque ? 255 : (UInt8) ( 60 + ( y * 180 ) / height );
        }
    }
    return picture;
}

/*-------------------------------------------------------------------------*/

Float32
GetPsnr( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b, UInt32 channels )
{GUCEF_TRACE;

    if ( a.GetWidthInPixels() != b.GetWidthInPixels() || a.GetHeightInPixels() != b.GetHeightInPixels() )
        return 0.0f;
    const UInt8* first = static_cast< const UInt8* >( a.GetDataPtr() );
    const UInt8* second = static_cast< const UInt8* >( b.GetDataPtr() );
    const UInt32 count = a.GetWidthInPixels() * a.GetHeightInPixels();
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<count; ++i )
        for ( UInt32 c=0; c<channels; ++c )
        {
            const Float64 difference = (Float64) first[ i * 4 + c ] - (Float64) second[ i * 4 + c ];
            sum += difference * difference;
        }
    const Float64 mean = sum / ( (Float64) count * channels );
    return mean > 0.0 ? (Float32) ( 10.0 * log10( 255.0 * 255.0 / mean ) ) : 100.0f;
}

/*-------------------------------------------------------------------------*/

bool
ReadFileOfType( CORE::CDynamicBuffer& file, const CORE::CString& type, IMAGE::CImage& image )
{GUCEF_TRACE;

    CORE::CDynamicBufferAccess access( file );
    return image.Load( access, type, true, false ) && 0 < image.GetFrameCount();
}

/*-------------------------------------------------------------------------*/

UInt32
ReadWord( const CORE::CDynamicBuffer& file, UInt32 offset )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( file.GetConstBufferPtr() ) + offset;
    return (UInt32) data[ 0 ] | ( (UInt32) data[ 1 ] << 8 ) | ( (UInt32) data[ 2 ] << 16 ) | ( (UInt32) data[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

CAssetTexture
MakeTexture( const CORE::CString& name, TTextureUsage usage )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.m_name = name;
    texture.m_usage = usage;
    texture.m_sources.push_back( "work/textureencoder/src/" + name + ".png" );
    texture.m_bakedPath = texture.m_sources[ 0 ];
    return texture;
}

/*-------------------------------------------------------------------------*/

bool
EndsWith( const CORE::CString& text, const CORE::CString& end )
{GUCEF_TRACE;

    return text.Length() >= end.Length() && text.SubstrFromRange( text.Length() - end.Length(), text.Length() ) == end;
}

/*-------------------------------------------------------------------------*/

bool
HasInfo( const CConversionReport& report, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDataNode document;
    report.Serialize( document );
    return 0 <= CCanonicalJson::ToJson( document ).HasSubstr( text );
}

/** Writes a Radiance picture, whose texels have 8 bits per channel and an exponent */
bool
WriteRadiance( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const GUCEF::vector< Float32 >& rgba )
{GUCEF_TRACE;

    const CORE::CString header = "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " + CORE::UInt32ToString( height ) + " +X " + CORE::UInt32ToString( width ) + "\n";
    GUCEF::vector< UInt8 > file( header.C_String(), header.C_String() + header.ByteSize() - 1 );
    for ( size_t t=0; t+3<rgba.size(); t+=4 )
    {
        int exponent = 0;
        frexp( std::max( rgba[ t ], std::max( rgba[ t + 1 ], rgba[ t + 2 ] ) ), &exponent );
        for ( UInt32 c=0; c<3; ++c )
            file.push_back( (UInt8) ( ldexp( rgba[ t + c ], 8 - exponent ) ) );
        file.push_back( (UInt8) ( exponent + 128 ) );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( (UInt32) file.size(), &file[ 0 ] );
    return vfs.StoreAsFile( vfsPath, bytes, 0, true );
}

/*-------------------------------------------------------------------------*/

/** Texels of light from 1/64 to 256 times 'scale' */
GUCEF::vector< Float32 >
MakeLight( UInt32 width, UInt32 height, Float32 scale )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > rgba( (size_t) width * height * 4, 1.0f );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            Float32* texel = &rgba[ ( (size_t) y * width + x ) * 4 ];
            texel[ 0 ] = scale * ( 1.0f + 0.125f * x );
            texel[ 1 ] = scale * ( 0.5f + 0.0625f * x );
            texel[ 2 ] = scale * ( 0.25f + 0.03125f * x );
        }
    return rgba;
}

/*-------------------------------------------------------------------------*/

bool
LoadDds( const CORE::CString& vfsPath, IMAGE::CDdsFile& dds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return dds.Load( access );
}

/*-------------------------------------------------------------------------*/

/** The largest relative difference of the colours of a level of a BC6H file to 'rgba'; 1000 for another size */
Float32
GetLightDifference( IMAGE::CDdsFile& dds, UInt32 face, UInt32 level, UInt32 width, UInt32 height, const GUCEF::vector< Float32 >& rgba )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr decoded;
    CORE::CString problem;
    if ( !IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC6H_UFLOAT, dds.GetLevelData( face, level ), dds.GetLevelSize( level ), width, height, decoded, problem ) || decoded.IsNULL() ||
         rgba.size() != (size_t) width * height * 4 )
        return 1000.0f;
    const Float32* texels = static_cast< const Float32* >( decoded->GetDataPtr() );
    Float32 largest = 0.0f;
    for ( size_t i=0; i<rgba.size(); ++i )
        largest = std::max( largest, fabsf( texels[ i ] - rgba[ i ] ) / rgba[ i ] );
    return largest;
}

/*-------------------------------------------------------------------------*/

/** The blocks of a level that several threads made are those of the level compressed in one go, in every format */
void
TestPieces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture encoder: a large level is compressed in pieces by several threads, to the same blocks as in one go" )
    try
    {
        const char* const formats[ 8 ] = { "BC1", "BC3", "BC5", "BC7", "ETC2_RGB", "ETC2_RGBA", "ASTC_6x6", "ASTC_5x5" };
        for ( UInt32 f=0; f<8; ++f )
        {
            const CORE::CString format( formats[ f ] );
            CTextureEncodeSettings settings;
            settings.m_format = format;
            settings.m_container = CTextureEncoder::GetContainer( format, "dds" );
            settings.m_quality = 0.1f;
            // 516 rows are no whole number of pieces, nor of the blocks of ASTC
            IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
            levels.push_back( MakePicture( 772, 516, 4 != f && 0 != f ) );
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            ASSERT_TRUE( CTextureEncoder::EncodeLevels( levels, settings, file, problem ) );
            IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( format );
            ASSERT_TRUE( GUCEF_NULL != compressor );
            CORE::CDynamicBuffer whole;
            ASSERT_TRUE( GUCEF_NULL != compressor && compressor->Compress( *levels[ 0 ], format, settings.m_quality, settings.m_colourSpace, whole, GUCEF_NULL ) );
            // the blocks end the file
            ASSERT_TRUE( 0 < whole.GetDataSize() && whole.GetDataSize() < file.GetDataSize() );
            if ( whole.GetDataSize() < file.GetDataSize() )
                ASSERT_TRUE( 0 == memcmp( static_cast< const UInt8* >( file.GetConstBufferPtr() ) + file.GetDataSize() - whole.GetDataSize(), whole.GetConstBufferPtr(), whole.GetDataSize() ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A cube of pictures: one file with all faces where the format has a DDS file, else six files of blocks or six pictures */
void
TestCubeCooking( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a cube of pictures is one DDS file with every face, six files in a format without DDS, and six pictures for an engine that does not find those" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/cube" );
        CAssetTexture cube;
        cube.m_name = "Room";
        cube.m_shape = TEXTURESHAPE_CUBE;
        cube.m_usage = TEXTUREUSAGE_COLOUR;
        GUCEF::vector< IMAGE::TPixelMapPtr > pictures;
        for ( UInt32 f=0; f<6; ++f )
        {
            pictures.push_back( MakePicture( 16, 16, true ) );
            UInt8* texel = static_cast< UInt8* >( pictures[ f ]->GetDataPtr() );
            for ( UInt32 t=0; t<256; ++t )
                texel[ t * 4 + 1 ] = (UInt8) ( 40 * ( f + 1 ) );
            cube.m_faceFiles.push_back( folder + "/src/face" + CORE::UInt32ToString( f ) + ".png" );
            VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
            ASSERT_TRUE( CTextureBaker::SavePng( cube.m_faceFiles[ f ], *pictures[ f ] ) );
        }
        for ( UInt32 p=0; p<3; ++p )
        {
            const CORE::CString preset( 0 == p ? "desktop" : "mobile" );
            CTextureCooker cooker( folder + "/out" + CORE::UInt32ToString( p ) + "/pack", "pack", folder + "/inter", folder + "/src", CCookProfile( preset ), "test" );
            cooker.SetCompressedFaceFiles( 2 != p );
            CConversionReport report;
            report.SelectAsset( "asset" );
            CORE::CString name;
            CORE::CString::StringVector files;
            ASSERT_TRUE( cooker.Cook( cube, name, report, CTextureCooker::READER_ALL_CHANNELS ) );
            CTextureCooker::GetCubeFaceNames( name, files );
            ASSERT_TRUE( ( 0 == p ? "pack/Room.cube.dds" : ( 1 == p ? "pack/Room.ktx" : "pack/Room.png" ) ) == name && ( 0 == p ? 1u : 6u ) == files.size() );
            for ( size_t f=0; f<files.size(); ++f )
                ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( cooker.ToVfsPath( files[ f ] ) ) );
            ASSERT_TRUE( ( 2 == p ) == cooker.GetBlockFormat( name ).IsNULLOrEmpty() );
            const UInt32 written = cooker.GetWrittenCount();
            ASSERT_TRUE( cooker.Cook( cube, name, report, CTextureCooker::READER_ALL_CHANNELS ) && written == cooker.GetWrittenCount() );
            if ( 0 != p )
                continue;
            IMAGE::CDdsFile dds;
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), dds ) && dds.IsCube() && IMAGE::CDdsFile::FORMAT_BC7_SRGB == dds.GetFormat() && 16 == dds.GetWidth() && 5 == dds.GetMipCount() );
            for ( UInt32 f=0; f<6 && dds.IsCube(); ++f )
            {
                IMAGE::TPixelMapPtr decoded;
                CORE::CString problem;
                ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC7, dds.GetLevelData( f, 0 ), dds.GetLevelSize( 0 ), 16, 16, decoded, problem ) );
                ASSERT_TRUE( !decoded.IsNULL() && 35.0f < GetPsnr( *decoded, *pictures[ f ], 3 ) );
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

/** Whether the blocks of the levels are those of the other file from its level 'first' on */
bool
HasSameBlocks( const IMAGE::CDdsFile& cooked, UInt32 slice, const IMAGE::CDdsFile& source, UInt32 first )
{GUCEF_TRACE;

    if ( cooked.GetMipCount() + first != source.GetMipCount() )
        return false;
    for ( UInt32 l=0; l<cooked.GetMipCount(); ++l )
        if ( cooked.GetLevelSize( l ) != source.GetLevelSize( l + first ) ||
             0 != memcmp( cooked.GetLevelData( slice, l ), source.GetLevelData( 0, l + first ), (size_t) cooked.GetLevelSize( l ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Sources that are block compressed: their blocks are copied where they fit the profile and encoded again elsewhere */
void
TestBlockSources( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture cooker: the blocks of a block compressed source are copied as they are, not encoded a second time" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/blocks" );
        const char* const names[ 5 ] = { "one", "three", "seven", "short", "odd" };
        const char* const formats[ 5 ] = { "BC1", "BC3", "BC7", "BC1", "BC1" };
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
        for ( UInt32 i=0; i<5; ++i )
        {
            CTextureEncodeSettings settings;
            settings.m_format = formats[ i ];
            settings.m_container = "dds";
            settings.m_generateMips = 3 != i;
            settings.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;   // most files do not say that they are sRGB
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            const IMAGE::TPixelMapPtr picture = MakePicture( 64, 4 == i ? 40 : 32, 1 == i );
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( folder + "/src/" + names[ i ] + ".dds", file, 0, true ) );
        }
        CCookProfile full( "desktop" );
        full.m_maxTextureSize = 0;
        CCookProfile small( "desktop" );
        small.m_maxTextureSize = 16;
        for ( UInt32 p=0; p<2; ++p )
        {
            const CORE::CString out( folder + ( 0 == p ? "/full" : "/small" ) );
            CTextureCooker cooker( out + "/pack", "pack", folder + "/inter", folder + "/src", 0 == p ? full : small, "test" );
            for ( UInt32 i=0; i<5; ++i )
            {
                CAssetTexture texture;
                texture.m_name = names[ i ];
                texture.m_usage = TEXTUREUSAGE_COLOUR;
                texture.m_sources.push_back( folder + "/src/" + names[ i ] + ".dds" );
                CConversionReport report;
                report.SelectAsset( "asset" );
                CORE::CString name;
                ASSERT_TRUE( cooker.Cook( texture, name, report, CTextureCooker::READER_ALL_CHANNELS ) );
                IMAGE::CDdsFile cooked;
                IMAGE::CDdsFile source;
                ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), cooked ) && LoadDds( texture.m_sources[ 0 ], source ) );
                // no mipmaps, or a level of the size that is no whole number of blocks: made again in the format of the profile
                const bool isCopied = i < 3 || ( 4 == i && 0 == p );
                ASSERT_TRUE( ( isCopied ? CORE::CString( formats[ i ] ) : CORE::CString( "BC7" ) ) == cooker.GetBlockFormat( name ) );
                ASSERT_TRUE( ( 0 == p ? 64u : 16u ) == cooked.GetWidth() );
                ASSERT_TRUE( cooked.GetMipCount() == ( 0 == p ? 7u : 5u ) );
                ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_BC1_SRGB == cooked.GetFormat() || IMAGE::CDdsFile::FORMAT_BC3_SRGB == cooked.GetFormat() || IMAGE::CDdsFile::FORMAT_BC7_SRGB == cooked.GetFormat() );
                if ( isCopied )
                    ASSERT_TRUE( HasSameBlocks( cooked, 0, source, 0 == p ? 0 : 2 ) );
            }
        }

        // the faces of a cube
        CAssetTexture cube;
        cube.m_name = "Room";
        cube.m_shape = TEXTURESHAPE_CUBE;
        cube.m_usage = TEXTUREUSAGE_COLOUR;
        for ( UInt32 f=0; f<6; ++f )
        {
            IMAGE::TPixelMapPtr picture = MakePicture( 16, 16, false );
            memset( picture->GetDataPtr(), (int) ( 30 * f ), 64 );
            CTextureEncodeSettings settings;
            settings.m_format = "BC1";
            settings.m_container = "dds";
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            cube.m_faceFiles.push_back( folder + "/src/face" + CORE::UInt32ToString( f ) + ".dds" );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( cube.m_faceFiles[ f ], file, 0, true ) );
        }
        CTextureCooker cooker( folder + "/full/pack", "pack", folder + "/inter", folder + "/src", full, "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CORE::CString name;
        IMAGE::CDdsFile cooked;
        ASSERT_TRUE( cooker.Cook( cube, name, report, CTextureCooker::READER_ALL_CHANNELS ) && LoadDds( cooker.ToVfsPath( name ), cooked ) );
        ASSERT_TRUE( "BC1" == cooker.GetBlockFormat( name ) && cooked.IsCube() );
        for ( UInt32 f=0; f<6 && cooked.IsCube(); ++f )
        {
            IMAGE::CDdsFile source;
            ASSERT_TRUE( LoadDds( cube.m_faceFiles[ f ], source ) && HasSameBlocks( cooked, f, source, 0 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Normals that lean 'slope' to the four sides in turn, a texel each: as an average they are flat */
IMAGE::TPixelMapPtr
MakeRelief( UInt32 side, Float32 slope )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    const Float32 z = 1.0f / sqrtf( 1.0f + 2.0f * slope * slope );
    for ( UInt32 y=0; y<side; ++y )
        for ( UInt32 x=0; x<side; ++x, texel+=4 )
        {
            texel[ 0 ] = (UInt8) ( 128.0f + 127.0f * ( 0 == x % 2 ? slope : -slope ) * z );
            texel[ 1 ] = (UInt8) ( 128.0f + 127.0f * ( 0 == y % 2 ? slope : -slope ) * z );
            texel[ 2 ] = (UInt8) ( 128.0f + 127.0f * z );
            texel[ 3 ] = 255;
        }
    return picture;
}

/*-------------------------------------------------------------------------*/

/** The red of the first texel of a level of a file in BC4 from 0 to 1; -1 when there is none */
Float32
GetRedOfLevel( IMAGE::CDdsFile& dds, UInt32 level )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr decoded;
    CORE::CString problem;
    if ( level >= dds.GetMipCount() ||
         !IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC4_UNORM, dds.GetLevelData( 0, level ), dds.GetLevelSize( level ), std::max( 1u, dds.GetWidth() >> level ), std::max( 1u, dds.GetHeight() >> level ), decoded, problem ) ||
         decoded.IsNULL() )
        return -1.0f;
    return static_cast< const UInt8* >( decoded->GetDataPtr() )[ 0 ] / 255.0f;
}

/*-------------------------------------------------------------------------*/

bool
StoreBlocks( const CORE::CString& vfsPath, const IMAGE::CPixelMap& picture, const char* format, IMAGE::TImageContent content )
{GUCEF_TRACE;

    CTextureEncodeSettings settings;
    settings.m_format = format;
    settings.m_container = "dds";
    settings.m_content = content;
    settings.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;
    CORE::CDynamicBuffer file;
    CORE::CString problem;
    return CTextureEncoder::Encode( picture, settings, file, problem ) && VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, file, 0, true );
}

/*-------------------------------------------------------------------------*/

/** The roughness of a surface has the relief that its normal map loses, in a texture for each pair of the two */
void
TestRoughnessWithRelief( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a roughness has the relief that the levels of its normal map lose, in one texture for each normal map" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/relief" );
        const UInt32 side = 64;
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
        IMAGE::TPixelMapPtr smooth( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* texel = static_cast< UInt8* >( smooth->GetDataPtr() );
        for ( UInt32 t=0; t<side*side; ++t, texel+=4 )
        {
            texel[ 0 ] = texel[ 1 ] = texel[ 2 ] = 77;
            texel[ 3 ] = 255;
        }
        ASSERT_TRUE( CTextureBaker::SavePng( folder + "/src/smooth.png", *smooth ) );
        ASSERT_TRUE( CTextureBaker::SavePng( folder + "/src/even.png", *MakeRelief( side, 0.0f ) ) );
        ASSERT_TRUE( CTextureBaker::SavePng( folder + "/src/rough.png", *MakeRelief( side, 0.5f ) ) );

        CAssetTexture surface;
        surface.m_name = "surface";
        surface.m_usage = TEXTUREUSAGE_MASK;
        surface.m_sources.push_back( folder + "/src/smooth.png" );
        CAssetTexture normals[ 2 ];
        const char* const names[ 2 ] = { "even", "rough" };
        for ( UInt32 n=0; n<2; ++n )
        {
            normals[ n ].m_name = names[ n ];
            normals[ n ].m_usage = TEXTUREUSAGE_NORMAL;
            normals[ n ].m_sources.push_back( folder + "/src/" + names[ n ] + ".png" );
        }

        // the largest size of the second profile leaves a quarter of the texels of a side
        for ( UInt32 p=0; p<2; ++p )
        {
            CCookProfile profile( "desktop" );
            profile.m_maxTextureSize = 0 == p ? 0 : 16;
            CTextureCooker cooker( folder + ( 0 == p ? "/full/pack" : "/small/pack" ), "pack", folder + "/inter", folder + "/src", profile, "test" );
            CConversionReport report;
            report.SelectAsset( "asset" );
            CORE::CString cooked[ 2 ];
            IMAGE::CDdsFile files[ 2 ];
            for ( UInt32 n=0; n<2; ++n )
            {
                ASSERT_TRUE( cooker.CookRoughness( surface, GUCEF_NULL, 0, normals[ n ], 1.0f, CTextureCooker::READER_ROUGHNESS, cooked[ n ], report ) );
                ASSERT_TRUE( EndsWith( cooked[ n ], ".roughness.dds" ) && "BC4" == cooker.GetBlockFormat( cooked[ n ] ) );
                ASSERT_TRUE( LoadDds( cooker.ToVfsPath( cooked[ n ] ), files[ n ] ) );
                ASSERT_TRUE( ( 0 == p ? 64u : 16u ) == files[ n ].GetWidth() && ( 0 == p ? 7u : 5u ) == files[ n ].GetMipCount() );
            }
            ASSERT_TRUE( cooked[ 0 ] != cooked[ 1 ] );
            for ( UInt32 l=0; l<files[ 0 ].GetMipCount(); ++l )
                ASSERT_TRUE( fabsf( GetRedOfLevel( files[ 0 ], l ) - 0.302f ) < 0.02f );
            // the first level of the full size lacks nothing; every smaller one has all of the relief
            const Float32 first = GetRedOfLevel( files[ 1 ], 0 );
            const Float32 second = GetRedOfLevel( files[ 1 ], 1 );
            ASSERT_TRUE( 0 == p ? fabsf( first - 0.302f ) < 0.02f : first > 0.6f );
            ASSERT_TRUE( second > 0.6f && fabsf( second - GetRedOfLevel( files[ 1 ], files[ 1 ].GetMipCount() - 1 ) ) < 0.02f );

            // the same pair is there already, another scale of the normals is another texture
            const UInt32 written = cooker.GetWrittenCount();
            CORE::CString again;
            ASSERT_TRUE( cooker.CookRoughness( surface, GUCEF_NULL, 0, normals[ 1 ], 1.0f, CTextureCooker::READER_ROUGHNESS, again, report ) && again == cooked[ 1 ] && written == cooker.GetWrittenCount() );
            ASSERT_TRUE( cooker.CookRoughness( surface, GUCEF_NULL, 0, normals[ 1 ], 0.5f, CTextureCooker::READER_ROUGHNESS, again, report ) && again != cooked[ 1 ] );

            // the normal map itself keeps its length when it is made smaller
            CORE::CString picture;
            IMAGE::TPixelMapPtr normal;
            ASSERT_TRUE( cooker.Cook( normals[ 1 ], picture, report ) && CTextureBaker::LoadPicture( cooker.ToVfsPath( picture ), normal ) && !normal.IsNULL() );
            if ( !normal.IsNULL() )
            {
                const UInt8* value = static_cast< const UInt8* >( normal->GetDataPtr() );
                const Float32 x = ( value[ 0 ] - 127.5f ) / 127.5f, y = ( value[ 1 ] - 127.5f ) / 127.5f, z = ( value[ 2 ] - 127.5f ) / 127.5f;
                ASSERT_TRUE( fabsf( sqrtf( x * x + y * y + z * z ) - 1.0f ) < 0.02f );
            }
            ASSERT_FALSE( report.HasFailures() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: block compressed sources of a roughness and its normal map are made again, not copied" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/reliefblocks" );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
        const Float32 grey[ 4 ] = { 0.3f, 0.3f, 0.3f, 1.0f };
        IMAGE::CPixelMap small( grey, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 );
        IMAGE::TPixelMapPtr smooth;
        CTextureEncodeSettings data;
        data.m_content = IMAGE::IMAGECONTENT_DATA;
        data.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;
        ASSERT_TRUE( CTextureEncoder::Resize( small, 64, 64, data, smooth ) );
        ASSERT_TRUE( StoreBlocks( folder + "/src/smooth.dds", *smooth, "BC4", IMAGE::IMAGECONTENT_DATA ) );
        ASSERT_TRUE( StoreBlocks( folder + "/src/rough.dds", *MakeRelief( 64, 0.5f ), "BC5", IMAGE::IMAGECONTENT_NORMALMAP ) );
        CAssetTexture surface;
        surface.m_name = "surface";
        surface.m_usage = TEXTUREUSAGE_MASK;
        surface.m_sources.push_back( folder + "/src/smooth.dds" );
        CAssetTexture normals;
        normals.m_name = "rough";
        normals.m_usage = TEXTUREUSAGE_NORMAL;
        normals.m_sources.push_back( folder + "/src/rough.dds" );
        CCookProfile profile( "desktop" );
        profile.m_maxTextureSize = 0;
        CTextureCooker cooker( folder + "/out/pack", "pack", folder + "/inter", folder + "/src", profile, "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CORE::CString alone, pair;
        IMAGE::CDdsFile source, copied, made;
        ASSERT_TRUE( cooker.Cook( surface, alone, report, CTextureCooker::READER_ROUGHNESS ) );
        ASSERT_TRUE( cooker.CookRoughness( surface, GUCEF_NULL, 0, normals, 1.0f, CTextureCooker::READER_ROUGHNESS, pair, report ) );
        ASSERT_TRUE( LoadDds( surface.m_sources[ 0 ], source ) && LoadDds( cooker.ToVfsPath( alone ), copied ) && LoadDds( cooker.ToVfsPath( pair ), made ) );
        ASSERT_TRUE( HasSameBlocks( copied, 0, source, 0 ) );
        ASSERT_FALSE( HasSameBlocks( made, 0, source, 0 ) );
        ASSERT_TRUE( GetRedOfLevel( source, 3 ) > 0.0f && GetRedOfLevel( made, 3 ) > GetRedOfLevel( source, 3 ) + 0.2f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: one roughness everywhere gets a texture only for a relief that adds enough" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/reliefflat" );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
        CTextureCooker cooker( folder + "/out/pack", "pack", folder + "/inter", folder + "/src", CCookProfile( "desktop" ), "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CAssetTexture surface;
        surface.m_name = "surface";
        surface.m_usage = TEXTUREUSAGE_MASK;
        surface.m_operations.push_back( CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
        // the relief, the roughness, and whether that is worth a texture
        const Float32 slopes[ 3 ] = { 0.05f, 0.5f, 0.5f };
        const Float32 values[ 3 ] = { 0.6f, 0.4f, 1.0f };
        for ( UInt32 i=0; i<3; ++i )
        {
            CAssetTexture normals;
            normals.m_name = "normals" + CORE::UInt32ToString( i );
            normals.m_usage = TEXTUREUSAGE_NORMAL;
            normals.m_sources.push_back( folder + "/src/" + normals.m_name + ".png" );
            ASSERT_TRUE( CTextureBaker::SavePng( normals.m_sources[ 0 ], *MakeRelief( 32, slopes[ i ] ) ) );
            const Float32 flat[ 4 ] = { values[ i ], values[ i ], values[ i ], 1.0f };
            CORE::CString name( "unchanged" );
            for ( UInt32 again=0; again<2; ++again )
                ASSERT_TRUE( ( 1 == i ) == cooker.CookRoughness( surface, flat, 0, normals, 1.0f, CTextureCooker::READER_ROUGHNESS, name, report ) );
            ASSERT_TRUE( ( 1 == i ) == ( "unchanged" != name ) );
            IMAGE::CDdsFile dds;
            if ( 1 == i )
                ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), dds ) && 32 == dds.GetWidth() && fabsf( GetRedOfLevel( dds, 0 ) - 0.4f ) < 0.02f && GetRedOfLevel( dds, 2 ) > 0.6f );
        }
        ASSERT_TRUE( 1 == cooker.GetWrittenCount() && !report.HasFailures() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture encoder: a mask that is made smaller stays between its values" )
    try
    {
        IMAGE::TPixelMapPtr mask( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 64, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* texel = static_cast< UInt8* >( mask->GetDataPtr() );
        for ( UInt32 t=0; t<64*64; ++t, texel+=4 )
        {
            texel[ 0 ] = texel[ 1 ] = texel[ 2 ] = 0 == ( ( t % 64 ) / 8 ) % 2 ? 64 : 192;
            texel[ 3 ] = 255;
        }
        CTextureEncodeSettings settings;
        settings.m_content = IMAGE::IMAGECONTENT_DATA;
        settings.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;
        IMAGE::TPixelMapPtr resized;
        ASSERT_TRUE( CTextureEncoder::Resize( *mask, 24, 24, settings, resized ) && 24 == resized->GetWidthInPixels() );
        const UInt8* value = resized.IsNULL() ? GUCEF_NULL : static_cast< const UInt8* >( resized->GetDataPtr() );
        UInt32 outside = 0;
        for ( UInt32 t=0; t<24*24 && GUCEF_NULL != value; ++t )
            if ( value[ t * 4 ] < 64 || value[ t * 4 ] > 192 )
                ++outside;
        ASSERT_TRUE( 0 == outside );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Normals in BC3 with x in the blocks of alpha are nearer to the picture than with x in red, for a stage that takes x = red * alpha */
void
TestNormalsInAlpha( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a normal map for a stage that takes x from red times alpha has x in the alpha of BC3, which keeps it better" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/normals" );
        const UInt32 side = 128;
        IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
        for ( UInt32 y=0; y<side; ++y )
            for ( UInt32 x=0; x<side; ++x, texel+=4 )
            {
                const Float32 slope[ 2 ] = { 0.5f * sinf( x * 6.2832f / 64.0f ), 0.5f * cosf( ( x + y ) * 6.2832f / 128.0f ) };
                texel[ 0 ] = (UInt8) ( 128.0f + 127.0f * slope[ 0 ] );
                texel[ 1 ] = (UInt8) ( 128.0f + 127.0f * slope[ 1 ] );
                texel[ 2 ] = (UInt8) ( 128.0f + 127.0f * sqrtf( 1.0f - slope[ 0 ] * slope[ 0 ] - slope[ 1 ] * slope[ 1 ] ) );
                texel[ 3 ] = 255;
            }
        CAssetTexture texture;
        texture.m_name = "bumps";
        texture.m_usage = TEXTUREUSAGE_NORMAL;
        texture.m_sources.push_back( folder + "/src/bumps.png" );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( folder + "/src" );
        ASSERT_TRUE( CTextureBaker::SavePng( texture.m_sources[ 0 ], *picture ) );

        CTextureCooker cooker( folder + "/out/pack", "pack", folder + "/inter", folder + "/src", CCookProfile( "web" ), "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        Float64 errors[ 2 ] = { 0.0, 0.0 };
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CString name;
            ASSERT_TRUE( cooker.Cook( texture, name, report, 0 == r ? CTextureCooker::READER_NORMAL_XY : CTextureCooker::READER_NORMAL_XA_Y ) );
            ASSERT_TRUE( ( 0 == r ? "pack/bumps.normalxyz.dds" : "pack/bumps.normalag.dds" ) == name && "BC3" == cooker.GetBlockFormat( name ) );
            ASSERT_TRUE( ( 1 == r ) == cooker.IsNormalInAlpha( name ) );
            IMAGE::CDdsFile dds;
            IMAGE::TPixelMapPtr decoded;
            CORE::CString problem;
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), dds ) && IMAGE::CDdsFile::FORMAT_BC3 == dds.GetFormat() );
            ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC3, dds.GetLevelData( 0, 0 ), dds.GetLevelSize( 0 ), side, side, decoded, problem ) );
            ASSERT_FALSE( decoded.IsNULL() );
            const UInt8* before = static_cast< const UInt8* >( picture->GetDataPtr() );
            const UInt8* after = decoded.IsNULL() ? GUCEF_NULL : static_cast< const UInt8* >( decoded->GetDataPtr() );
            for ( UInt32 t=0; t<side*side && GUCEF_NULL != after; ++t )
            {
                const Float64 dx = before[ t * 4 ] - after[ t * 4 ] * after[ t * 4 + 3 ] / 255.0;
                const Float64 dy = (Float64) before[ t * 4 + 1 ] - after[ t * 4 + 1 ];
                errors[ r ] += dx * dx + dy * dy;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Texture encoder: the squared error of normals in BC3 is " << errors[ 0 ] << " with x in red and " << errors[ 1 ] << " with x in alpha" );
        ASSERT_TRUE( errors[ 1 ] * 2.0 < errors[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLightCooking( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture cooker: light keeps its range in the format of the profile, a cube of six faces becomes one file" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString folder( "work/textureencoder/light" );
        CAssetTexture cube;
        cube.m_name = "Sky";
        cube.m_shape = TEXTURESHAPE_CUBE;
        cube.m_usage = TEXTUREUSAGE_COLOUR;
        for ( UInt32 f=0; f<6; ++f )
        {
            cube.m_faceFiles.push_back( folder + "/src/face" + CORE::UInt32ToString( f ) + ".hdr" );
            ASSERT_TRUE( WriteRadiance( cube.m_faceFiles[ f ], 8, 8, MakeLight( 8, 8, (Float32) ( 1 << ( f * 2 ) ) / 64.0f ) ) );
        }
        ASSERT_TRUE( WriteRadiance( folder + "/src/panorama.hdr", 8, 4, MakeLight( 8, 4, 16.0f ) ) );
        ASSERT_TRUE( WriteRadiance( folder + "/src/odd.hdr", 6, 4, MakeLight( 6, 4, 16.0f ) ) );
        CAssetTexture panorama;
        panorama.m_name = "Panorama";
        panorama.m_usage = TEXTUREUSAGE_HDR;
        panorama.m_sources.push_back( folder + "/src/panorama.hdr" );
        CAssetTexture odd( panorama );
        odd.m_sources[ 0 ] = folder + "/src/odd.hdr";

        const char* const presets[ 3 ] = { "desktop", "desktop-legacy", "mobile" };
        const IMAGE::CDdsFile::TFormat formats[ 3 ] = { IMAGE::CDdsFile::FORMAT_BC6H, IMAGE::CDdsFile::FORMAT_RGBA16F, IMAGE::CDdsFile::FORMAT_R11G11B10F };
        for ( UInt32 p=0; p<3; ++p )
        {
            CTextureCooker cooker( folder + "/out/" + presets[ p ] + "/pack", "pack", folder + "/inter", folder + "/src", CCookProfile( presets[ p ] ), "test" );
            CConversionReport report;
            report.SelectAsset( "asset" );
            CORE::CString name;
            CORE::CString::StringVector files;
            ASSERT_TRUE( cooker.Cook( cube, name, report ) && "pack/Sky.cube.dds" == name );
            CTextureCooker::GetCubeFaceNames( name, files );
            ASSERT_TRUE( 1 == files.size() && files[ 0 ] == name );
            IMAGE::CDdsFile dds;
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), dds ) && dds.IsCube() && formats[ p ] == dds.GetFormat() && 8 == dds.GetWidth() && 4 == dds.GetMipCount() );
            if ( 0 == p )
            {
                for ( UInt32 f=0; f<6; ++f )
                {
                    const Float32 scale = (Float32) ( 1 << ( f * 2 ) ) / 64.0f;
                    ASSERT_TRUE( GetLightDifference( dds, f, 0, 8, 8, MakeLight( 8, 8, scale ) ) < 0.02f );
                    // the average of 1 + x / 8 for x from 0 to 7
                    GUCEF::vector< Float32 > average( 4, 1.0f );
                    average[ 0 ] = scale * 1.4375f;
                    average[ 1 ] = average[ 0 ] / 2.0f;
                    average[ 2 ] = average[ 0 ] / 4.0f;
                    ASSERT_TRUE( GetLightDifference( dds, f, 3, 1, 1, average ) < 0.02f );
                }
            }
            // cooked once
            const UInt32 written = cooker.GetWrittenCount();
            ASSERT_TRUE( cooker.Cook( cube, name, report ) && cooker.GetWrittenCount() == written );

            CORE::CString panoramaName, oddName, maskName;
            ASSERT_TRUE( cooker.Cook( panorama, panoramaName, report ) );
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( panoramaName ), dds ) && !dds.IsCube() && formats[ p ] == dds.GetFormat() && 8 == dds.GetWidth() && 4 == dds.GetHeight() && 4 == dds.GetMipCount() );
            ASSERT_TRUE( 0 != p || GetLightDifference( dds, 0, 0, 8, 4, MakeLight( 8, 4, 16.0f ) ) < 0.02f );

            // a size without whole blocks is not resampled: half floats
            ASSERT_TRUE( cooker.Cook( odd, oddName, report ) );
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( oddName ), dds ) && 6 == dds.GetWidth() && ( 0 == p ? IMAGE::CDdsFile::FORMAT_RGBA16F : formats[ p ] ) == dds.GetFormat() );

            // values that are no light stay as they are
            CAssetTexture mask( panorama );
            mask.m_usage = TEXTUREUSAGE_MASK;
            ASSERT_TRUE( cooker.Cook( mask, maskName, report ) && maskName != panoramaName );
            ASSERT_TRUE( LoadDds( cooker.ToVfsPath( maskName ), dds ) && IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat() && 1 == dds.GetMipCount() );
            ASSERT_FALSE( report.HasFailures() );
        }

        // the largest size of the profile holds for a cube, whose name can already have the end of that of one file
        CCookProfile small( "desktop" );
        small.m_maxTextureSize = 4;
        CTextureCooker cooker( folder + "/out/small/pack", "pack", folder + "/inter", folder + "/src", small, "test" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CORE::CString name;
        IMAGE::CDdsFile dds;
        ASSERT_TRUE( cooker.Cook( cube, name, report ) );
        ASSERT_TRUE( LoadDds( cooker.ToVfsPath( name ), dds ) && 4 == dds.GetWidth() && IMAGE::CDdsFile::FORMAT_BC6H == dds.GetFormat() );

        // light that a format cannot hold
        const CCookProfile desktop( "desktop" ), web( "web" );
        GUCEF::vector< Float32 > texels( 8, 1.0f );
        ASSERT_TRUE( "BC6H" == CTextureCooker::GetLightFormat( desktop, texels, 4, 8 ) && "R11G11B10F" == CTextureCooker::GetLightFormat( web, texels, 5, 5 ) );
        ASSERT_TRUE( "RGBA16F" == CTextureCooker::GetLightFormat( desktop, texels, 5, 8 ) && "RGBA16F" == CTextureCooker::GetLightFormat( desktop, texels, 8, 2 ) );
        texels[ 7 ] = 0.5f;
        ASSERT_TRUE( "RGBA16F" == CTextureCooker::GetLightFormat( desktop, texels, 4, 4 ) && "RGBA16F" == CTextureCooker::GetLightFormat( web, texels, 4, 4 ) );
        ASSERT_TRUE( "BC6H" == CTextureCooker::CombineLightFormats( "", "BC6H" ) && "BC6H" == CTextureCooker::CombineLightFormats( "BC6H", "BC6H" ) && "RGBA16F" == CTextureCooker::CombineLightFormats( "BC6H", "RGBA16F" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetTextureEncoderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.TextureEncoder" );

    bool isLoaded = false;
    GUCEF_TESTFW_TESTCASE( "Texture cooker: without a compressor the picture is a PNG and the report names the plugin that is missing" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "textureencoder" );
        CORE::CreateDirs( WorkDiskPath( "textureencoder/src" ) );
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/colour.png", *MakePicture( 32, 16, true ) ) );
        ASSERT_FALSE( CTextureEncoder::IsAvailable( "BC7" ) );
        CTextureCooker cooker( "work/textureencoder/plain", "site/pack", "work/textureencoder/inter", "work/textureencoder/src", CCookProfile(), "somecooker" );
        CConversionReport report;
        report.SelectAsset( "asset" );
        CORE::CString name;
        ASSERT_TRUE( cooker.Cook( MakeTexture( "colour", TEXTUREUSAGE_COLOUR ), name, report, CTextureCooker::READER_ALL_CHANNELS ) );
        ASSERT_TRUE( EndsWith( name, ".png" ) && cooker.GetBlockFormat( name ).IsNULLOrEmpty() );
        ASSERT_TRUE( HasInfo( report, "imgcompresspluginBC7ENC" ) && !report.HasFailures() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture encoder: the compressor plugins have the formats of the presets" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( 7 == CTextureEncoder::GetCacheVersion( 7 ) );
        isLoaded = LoadCompressors();
        ASSERT_TRUE( isLoaded );
        // what was cooked without the compressors is not up to date with them
        ASSERT_TRUE( 7 != CTextureEncoder::GetCacheVersion( 7 ) && CTextureEncoder::GetCacheVersion( 7 ) != CTextureEncoder::GetCacheVersion( 8 ) );
        for ( UInt32 i=0; i<FormatCaseCount; ++i )
        {
            const CORE::CString format( FormatCases[ i ].format );
            ASSERT_TRUE( CTextureEncoder::IsBlockFormat( format ) && CTextureEncoder::IsAvailable( format ) );
            ASSERT_TRUE( FormatCases[ i ].channels <= CTextureEncoder::GetChannelCount( format ) );
            ASSERT_TRUE( CTextureEncoder::GetContainer( format, "dds" ) == FormatCases[ i ].container );
        }
        const CORE::CString::StringVector presets = CCookProfile::GetPresetNames();
        for ( size_t p=0; p<presets.size(); ++p )
        {
            const CCookProfile preset( presets[ p ] );
            for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
            {
                const CORE::CString& format = preset.m_textureFormats[ u ];
                ASSERT_TRUE( !CTextureEncoder::IsBlockFormat( format ) || CTextureEncoder::IsAvailable( format ) );
            }
        }
        ASSERT_FALSE( CTextureEncoder::IsBlockFormat( "png" ) || CTextureEncoder::IsBlockFormat( "RGBA16F" ) || CTextureEncoder::IsBlockFormat( CORE::CString::Empty ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( isLoaded )
    {
        for ( UInt32 i=0; i<FormatCaseCount; ++i )
        {
            const CORE::CString title = CORE::CString( "Texture encoder: a picture as " ) + FormatCases[ i ].format + " has its mipmaps and is read again";
            GUCEF_TESTFW_TESTCASE( title.C_String() )
            try
            {
                CTextureEncodeSettings settings;
                settings.m_format = FormatCases[ i ].format;
                settings.m_container = FormatCases[ i ].container;
                settings.m_colourSpace = FormatCases[ i ].channels < 3 ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
                settings.m_content = FormatCases[ i ].channels < 3 ? IMAGE::IMAGECONTENT_DATA : IMAGE::IMAGECONTENT_COLOUR;
                const IMAGE::TPixelMapPtr picture = MakePicture( 64, 32, 4 != FormatCases[ i ].channels );
                CORE::CDynamicBuffer file;
                CORE::CString problem;
                ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
                IMAGE::CImage image;
                ASSERT_TRUE( ReadFileOfType( file, settings.m_container, image ) );
                ASSERT_TRUE( 7 == image.GetMipmapLevels( 0 ) );
                const Float32 psnr = GetPsnr( *picture, *image.GetPixelMap( 0, 0 ), FormatCases[ i ].channels );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Texture encoder: " << settings.m_format << " in " << settings.m_container << ", " << file.GetDataSize() << " bytes, " << psnr << " dB" );
                ASSERT_TRUE( psnr >= FormatCases[ i ].leastPsnr );
                ASSERT_TRUE( 1 == image.GetPixelMap( 0, 6 )->GetWidthInPixels() && 1 == image.GetPixelMap( 0, 6 )->GetHeightInPixels() );

                // no mipmaps when the profile has none
                settings.m_generateMips = false;
                ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
                ASSERT_TRUE( ReadFileOfType( file, settings.m_container, image ) && 1 == image.GetMipmapLevels( 0 ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            GUCEF_TESTFW_TESTCASE_END
        }

        GUCEF_TESTFW_TESTCASE( "Texture encoder: a DDS file names the sRGB format, a KTX file the linear one, and sides become a multiple of the blocks of BC" )
        try
        {
            CTextureEncodeSettings settings;
            settings.m_format = "BC7";
            settings.m_container = "dds";
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            const IMAGE::TPixelMapPtr picture = MakePicture( 30, 17, true );
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 20 == ReadWord( file, 12 ) && 32 == ReadWord( file, 16 ) );
            ASSERT_TRUE( 99 == ReadWord( file, 128 ) );                                 // DXGI_FORMAT_BC7_UNORM_SRGB
            settings.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 98 == ReadWord( file, 128 ) );
            settings.m_format = "ASTC_6x6";
            settings.m_container = "ktx";
            settings.m_colourSpace = IMAGE::COLOURSPACE_SRGB;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 0x93B4 == ReadWord( file, 28 ) && 30 == ReadWord( file, 36 ) && 17 == ReadWord( file, 40 ) );
            settings.m_format = "ETC2_RGB";
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 0x9274 == ReadWord( file, 28 ) );
            settings.m_format = "nothing";
            ASSERT_FALSE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Texture encoder: the mipmaps of a cut out keep the colour of what is visible" )
        try
        {
            // white where it is opaque, black where it is not
            IMAGE::TPixelMapPtr picture = MakePicture( 32, 32, true );
            UInt8* texels = static_cast< UInt8* >( picture->GetDataPtr() );
            for ( UInt32 t=0; t<32*32; ++t )
                texels[ t * 4 ] = texels[ t * 4 + 1 ] = texels[ t * 4 + 2 ] = texels[ t * 4 + 3 ] = 0 == t % 2 ? 255 : 0;
            CTextureEncodeSettings settings;
            settings.m_format = "BC7";
            settings.m_container = "dds";
            settings.m_isAlphaOpacity = true;
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            IMAGE::CImage image;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) && ReadFileOfType( file, "dds", image ) );
            const UInt8* small = static_cast< const UInt8* >( image.GetPixelMap( 0, 2 )->GetDataPtr() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Texture encoder: the cut out in a mipmap is " << (UInt32) small[ 0 ] << " with an alpha of " << (UInt32) small[ 3 ] );
            ASSERT_TRUE( 245 < small[ 0 ] && 100 < small[ 3 ] && small[ 3 ] < 156 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Texture cooker: the format follows the usage, the reader and the alpha of a texture, and code that reads pixels gets a picture" )
        try
        {
            const CORE::CString source( "work/textureencoder/src/" );
            ASSERT_TRUE( CTextureBaker::SavePng( source + "glass.png", *MakePicture( 32, 16, false ) ) && CTextureBaker::SavePng( source + "normal.png", *MakePicture( 32, 16, true ) ) &&
                         CTextureBaker::SavePng( source + "mask.png", *MakePicture( 32, 16, true ) ) );
            const CCookProfile legacy( "desktop-legacy" );
            CTextureCooker cooker( "work/textureencoder/legacy", "site/pack", "work/textureencoder/inter", "work/textureencoder/src", legacy, "somecooker" );
            CConversionReport report;
            report.SelectAsset( "asset" );
            CORE::CString name;
            ASSERT_TRUE( cooker.Cook( MakeTexture( "colour", TEXTUREUSAGE_COLOUR ), name, report, CTextureCooker::READER_ALL_CHANNELS ) );
            ASSERT_TRUE( EndsWith( name, "colour.dds" ) && "BC1" == cooker.GetBlockFormat( name ) && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( cooker.ToVfsPath( name ) ) );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "colour", TEXTUREUSAGE_COLOUR ), name, report ) );
            ASSERT_TRUE( EndsWith( name, "colour.png" ) && cooker.GetBlockFormat( name ).IsNULLOrEmpty() );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "glass", TEXTUREUSAGE_COLOUR ), name, report, CTextureCooker::READER_OPACITY ) );
            ASSERT_TRUE( EndsWith( name, "glass.opacity.dds" ) && "BC3" == cooker.GetBlockFormat( name ) );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "normal", TEXTUREUSAGE_NORMAL ), name, report, CTextureCooker::READER_NORMAL_XY ) );
            ASSERT_TRUE( EndsWith( name, "normal.normal.dds" ) && "BC5" == cooker.GetBlockFormat( name ) );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "normal", TEXTUREUSAGE_NORMAL ), name, report, CTextureCooker::READER_ALL_CHANNELS ) );
            ASSERT_TRUE( EndsWith( name, "normal.normalxyz.dds" ) && "BC3" == cooker.GetBlockFormat( name ) );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "mask", TEXTUREUSAGE_MASK ), name, report, CTextureCooker::READER_RED ) );
            ASSERT_TRUE( EndsWith( name, "mask.red.dds" ) && "BC4" == cooker.GetBlockFormat( name ) );
            ASSERT_TRUE( cooker.Cook( MakeTexture( "mask", TEXTUREUSAGE_MASK ), name, report, CTextureCooker::READER_ALL_CHANNELS ) );
            ASSERT_TRUE( EndsWith( name, "mask.mask.dds" ) && "BC1" == cooker.GetBlockFormat( name ) );
            ASSERT_FALSE( report.HasFailures() );

            const CCookProfile phone( "mobile" );
            CTextureCooker phoneCooker( "work/textureencoder/phone", "site/pack", "work/textureencoder/inter", "work/textureencoder/src", phone, "somecooker" );
            ASSERT_TRUE( phoneCooker.Cook( MakeTexture( "normal", TEXTUREUSAGE_NORMAL ), name, report, CTextureCooker::READER_NORMAL_XY ) );
            ASSERT_TRUE( EndsWith( name, ".ktx" ) && "ASTC_4x4" == phoneCooker.GetBlockFormat( name ) );
            CORE::CDynamicBuffer file;
            IMAGE::CImage image;
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, phoneCooker.ToVfsPath( name ), "rb" ) && ReadFileOfType( file, "ktx", image ) );
            ASSERT_TRUE( 32 == image.GetPixelMap( 0, 0 )->GetWidthInPixels() && 6 == image.GetMipmapLevels( 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isLoaded )
        TestPieces();
    TestCubeCooking();
    TestBlockSources();
    TestRoughnessWithRelief();
    TestNormalsInAlpha();
    TestLightCooking();

    GUCEF_TESTFW_TESTCASE( "Texture names: a baked picture has one name whatever the asset, and a converted one does not depend on the order of the cook" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/a/first.png", *MakePicture( 16, 16, true ) ) );
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/b/second.png", *MakePicture( 16, 16, true ) ) );
        CAssetTexture first = MakeTexture( "a/first", TEXTUREUSAGE_MASK );
        CAssetTexture second = MakeTexture( "b/second", TEXTUREUSAGE_MASK );
        first.m_operations.push_back( CTextureOperation::Invert( 7 ) );
        second.m_operations = first.m_operations;
        IMAGE::TPixelMapPtr picture;
        CORE::CString firstName, secondName, problem;
        ASSERT_TRUE( CTextureBaker::BakePicture( first, picture, firstName, problem ) && CTextureBaker::BakePicture( second, picture, secondName, problem ) );
        ASSERT_TRUE( !firstName.IsNULLOrEmpty() && firstName == secondName );
        second.m_operations.clear();
        ASSERT_TRUE( CTextureBaker::BakePicture( second, picture, secondName, problem ) && firstName != secondName );

        // the names of two sources that differ in their extension, one of which is written as another type
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/same.png", *MakePicture( 16, 16, true ) ) );
        IMAGE::CImage image( MakePicture( 32, 32, true ) );
        CORE::CDynamicBuffer bytes;
        CORE::CDynamicBufferAccess access( &bytes, false );
        CORE::CString codec( "tga" );
        ASSERT_TRUE( image.Save( access, codec ) );
        access.Close();
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/textureencoder/src/same.tga", bytes, 0, true ) );
        CAssetTexture png = MakeTexture( "same", TEXTUREUSAGE_COLOUR );
        CAssetTexture tga = png;
        tga.m_sources[ 0 ] = "work/textureencoder/src/same.tga";
        CORE::CString names[ 2 ][ 2 ];
        for ( UInt32 order=0; order<2; ++order )
        {
            CTextureCooker cooker( "work/textureencoder/names" + CORE::UInt32ToString( order ), "site/pack", "work/textureencoder/inter", "work/textureencoder/src", CCookProfile(), "somecooker" );
            CConversionReport report;
            report.SelectAsset( "asset" );
            for ( UInt32 n=0; n<2; ++n )
            {
                const UInt32 which = 0 == order ? n : 1 - n;
                ASSERT_TRUE( cooker.Cook( 0 == which ? png : tga, names[ order ][ which ], report ) );
            }
            ASSERT_TRUE( names[ order ][ 0 ] != names[ order ][ 1 ] && !report.HasFailures() );
        }
        ASSERT_TRUE( names[ 0 ][ 0 ] == names[ 1 ][ 0 ] && names[ 0 ][ 1 ] == names[ 1 ][ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Encoded texture ledger: a file is made once per key, again for another key and after a failure" )
    try
    {
        // the ledger only looks whether the file is there
        CORE::CDynamicBuffer ledgerFile;
        ledgerFile.Append( "ledger", 6 );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/textureencoder/src/ledger.png", ledgerFile, 0, true ) );
        CEncodedTextureLedger ledger;
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/ledger.png", "a" ) );
        ledger.End( "work/textureencoder/src/ledger.png", false );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/ledger.png", "a" ) );
        ledger.End( "work/textureencoder/src/ledger.png", true );
        ASSERT_TRUE( ledger.Begin( "work/textureencoder/src/ledger.png", "a" ) );
        ledger.End( "work/textureencoder/src/ledger.png", true );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/ledger.png", "b" ) );
        ledger.End( "work/textureencoder/src/ledger.png", true );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/gone.png", "a" ) );
        ledger.End( "work/textureencoder/src/gone.png", true );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/gone.png", "a" ) );
        ledger.End( "work/textureencoder/src/gone.png", true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CompressorPluginGroup );
}

/*-------------------------------------------------------------------------*/
