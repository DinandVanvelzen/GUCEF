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

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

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
    texture.name = name;
    texture.usage = usage;
    texture.sources.push_back( "work/textureencoder/src/" + name + ".png" );
    texture.bakedPath = texture.sources[ 0 ];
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
                const CORE::CString& format = preset.textureFormats[ u ];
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
                settings.format = FormatCases[ i ].format;
                settings.container = FormatCases[ i ].container;
                settings.colourSpace = FormatCases[ i ].channels < 3 ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
                settings.content = FormatCases[ i ].channels < 3 ? IMAGE::IMAGECONTENT_DATA : IMAGE::IMAGECONTENT_COLOUR;
                const IMAGE::TPixelMapPtr picture = MakePicture( 64, 32, 4 != FormatCases[ i ].channels );
                CORE::CDynamicBuffer file;
                CORE::CString problem;
                ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
                IMAGE::CImage image;
                ASSERT_TRUE( ReadFileOfType( file, settings.container, image ) );
                ASSERT_TRUE( 7 == image.GetMipmapLevels( 0 ) );
                const Float32 psnr = GetPsnr( *picture, *image.GetPixelMap( 0, 0 ), FormatCases[ i ].channels );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Texture encoder: " << settings.format << " in " << settings.container << ", " << file.GetDataSize() << " bytes, " << psnr << " dB" );
                ASSERT_TRUE( psnr >= FormatCases[ i ].leastPsnr );
                ASSERT_TRUE( 1 == image.GetPixelMap( 0, 6 )->GetWidthInPixels() && 1 == image.GetPixelMap( 0, 6 )->GetHeightInPixels() );

                // no mipmaps when the profile has none
                settings.generateMips = false;
                ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
                ASSERT_TRUE( ReadFileOfType( file, settings.container, image ) && 1 == image.GetMipmapLevels( 0 ) );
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
            settings.format = "BC7";
            settings.container = "dds";
            CORE::CDynamicBuffer file;
            CORE::CString problem;
            const IMAGE::TPixelMapPtr picture = MakePicture( 30, 17, true );
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 20 == ReadWord( file, 12 ) && 32 == ReadWord( file, 16 ) );
            ASSERT_TRUE( 99 == ReadWord( file, 128 ) );                                 // DXGI_FORMAT_BC7_UNORM_SRGB
            settings.colourSpace = IMAGE::COLOURSPACE_LINEAR;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 98 == ReadWord( file, 128 ) );
            settings.format = "ASTC_6x6";
            settings.container = "ktx";
            settings.colourSpace = IMAGE::COLOURSPACE_SRGB;
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 0x93B4 == ReadWord( file, 28 ) && 30 == ReadWord( file, 36 ) && 17 == ReadWord( file, 40 ) );
            settings.format = "ETC2_RGB";
            ASSERT_TRUE( CTextureEncoder::Encode( *picture, settings, file, problem ) );
            ASSERT_TRUE( 0x9274 == ReadWord( file, 28 ) );
            settings.format = "nothing";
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
            settings.format = "BC7";
            settings.container = "dds";
            settings.isAlphaOpacity = true;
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

    GUCEF_TESTFW_TESTCASE( "Texture names: a baked picture has one name whatever the asset, and a converted one does not depend on the order of the cook" )
    try
    {
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/a/first.png", *MakePicture( 16, 16, true ) ) );
        ASSERT_TRUE( CTextureBaker::SavePng( "work/textureencoder/src/b/second.png", *MakePicture( 16, 16, true ) ) );
        CAssetTexture first = MakeTexture( "a/first", TEXTUREUSAGE_MASK );
        CAssetTexture second = MakeTexture( "b/second", TEXTUREUSAGE_MASK );
        first.operations.push_back( CTextureOperation::Invert( 7 ) );
        second.operations = first.operations;
        IMAGE::TPixelMapPtr picture;
        CORE::CString firstName, secondName, problem;
        ASSERT_TRUE( CTextureBaker::BakePicture( first, picture, firstName, problem ) && CTextureBaker::BakePicture( second, picture, secondName, problem ) );
        ASSERT_TRUE( !firstName.IsNULLOrEmpty() && firstName == secondName );
        second.operations.clear();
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
        tga.sources[ 0 ] = "work/textureencoder/src/same.tga";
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
        CEncodedTextureLedger ledger;
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/colour.png", "a" ) );
        ledger.End( "work/textureencoder/src/colour.png", false );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/colour.png", "a" ) );
        ledger.End( "work/textureencoder/src/colour.png", true );
        ASSERT_TRUE( ledger.Begin( "work/textureencoder/src/colour.png", "a" ) );
        ledger.End( "work/textureencoder/src/colour.png", true );
        ASSERT_FALSE( ledger.Begin( "work/textureencoder/src/colour.png", "b" ) );
        ledger.End( "work/textureencoder/src/colour.png", true );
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
