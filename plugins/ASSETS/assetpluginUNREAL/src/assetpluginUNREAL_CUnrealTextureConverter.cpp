/*
 *  assetpluginUNREAL: Texture2D assets to image files and textures of the scene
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
#include <stdio.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CDDSIMAGEWRITER_H
#include "AssetConverterLib_CDdsImageWriter.h"
#define ASSETCONVERTERLIB_CDDSIMAGEWRITER_H
#endif /* ASSETCONVERTERLIB_CDDSIMAGEWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H
#include "assetpluginUNREAL_CUnrealCapabilities.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAPABILITIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H
#include "assetpluginUNREAL_CUnrealCompressedBuffer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYPAYLOADREADER_H
#include "assetpluginUNREAL_CUnrealLegacyPayloadReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYPAYLOADREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYPAYLOADREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDELTATEXTUREDECODER_H
#include "assetpluginUNREAL_CUnrealDeltaTextureDecoder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDELTATEXTUREDECODER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDELTATEXTUREDECODER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#include "assetpluginUNREAL_CUnrealLegacyBulkData.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#include "assetpluginUNREAL_CUnrealPngWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#include <math.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "unreal";

/*-------------------------------------------------------------------------*/

CUnrealTextureConverter::SResult::SResult( void )
    : file()
    , textureName()
    , sourceFormat()
    , width( 0 )
    , height( 0 )
    , channels( 0 )
    , bitsPerChannel( 0 )
    , fileChecksum( 0 )
    , fileSize( 0 )
    , reducedTo8Bit( false )
    , greyAsOneChannel( false )
    , halfFloat( false )
    , unsupported( false )
    , providerMissing( false )
    , cancelled( false )
    , toolCode( 0 )
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The first bytes of a block for the text of an error */
static CORE::CString
HexOfStart( const UInt8* bytes, UInt32 size )
{GUCEF_TRACE;

    const CORE::CString text = CORE::ConvertBytesToHexString( bytes, size < 8 ? size : 8, true, false );
    return text.IsNULLOrEmpty() ? CORE::CString( "nothing" ) : text;
}

/*-------------------------------------------------------------------------*/

/**
 *  Raw pixels of the source to the channels and bits of a PNG file; false for the formats that are not handled. 'encodeSrgb'
 *  applies the sRGB transfer function to the colour channels of a float source, which holds linear values
 */
static bool
ConvertRaw( const CUnrealTextureReader::STextureSource& source, const UInt8* data, bool encodeSrgb, GUCEF::vector< UInt8 >& pixels, UInt32& channels, UInt32& bits, bool& reduced )
{GUCEF_TRACE;

    const size_t count = (size_t) source.width * source.height;
    reduced = false;
    if ( "TSF_G8" == source.format )
    {
        channels = 1; bits = 8;
        pixels.assign( data, data + count );
        return true;
    }
    if ( "TSF_BGRA8" == source.format )
    {
        channels = 4; bits = 8;
        pixels.resize( count * 4 );
        for ( size_t i=0; i<count; ++i )
        {
            pixels[ i * 4 ] = data[ i * 4 + 2 ];
            pixels[ i * 4 + 1 ] = data[ i * 4 + 1 ];
            pixels[ i * 4 + 2 ] = data[ i * 4 ];
            pixels[ i * 4 + 3 ] = data[ i * 4 + 3 ];
        }
        return true;
    }
    if ( "TSF_RGBA8" == source.format )
    {
        channels = 4; bits = 8;
        pixels.assign( data, data + count * 4 );
        return true;
    }
    if ( "TSF_RGBA16" == source.format || "TSF_G16" == source.format )
    {
        channels = "TSF_G16" == source.format ? 1 : 4; bits = 8;
        reduced = true;
        const size_t values = count * channels;
        pixels.resize( values );
        for ( size_t i=0; i<values; ++i )
        {
            const UInt32 value = (UInt32) data[ i * 2 ] | ( (UInt32) data[ i * 2 + 1 ] << 8 );
            pixels[ i ] = (UInt8) ( ( value * 255 + 32767 ) / 65535 );
        }
        return true;
    }
    if ( "TSF_RGBA16F" == source.format )
    {
        // half floats, linear: values outside 0..1 (light above white) are clipped
        channels = 4; bits = 8;
        reduced = true;
        const size_t values = count * 4;
        pixels.resize( values );
        for ( size_t i=0; i<values; ++i )
        {
            const UInt16 half = (UInt16) ( (UInt32) data[ i * 2 ] | ( (UInt32) data[ i * 2 + 1 ] << 8 ) );
            Float32 value = MATH::CFloat16::FromBits( half ).ToFloat32();
            value = value > 0.0f ? ( value < 1.0f ? value : 1.0f ) : 0.0f;     // NaN is 0 too
            if ( encodeSrgb && 3 != i % 4 )
                value = MATH::LinearToSrgb( value );
            pixels[ i ] = (UInt8) ( value * 255.0f + 0.5f );
        }
        return true;
    }
    if ( "TSF_BGRE8" == source.format || "TSF_RGBE8" == source.format )
    {
        // shared exponent colours, linear: values above 1 (light above white) are clipped
        channels = 4; bits = 8;
        reduced = true;
        const bool bgr = "TSF_BGRE8" == source.format;
        pixels.resize( count * 4 );
        for ( size_t i=0; i<count; ++i )
        {
            const UInt8* in = data + i * 4;
            const Float32 scale = 0 == in[ 3 ] ? 0.0f : (Float32) ldexp( 1.0, (int) in[ 3 ] - ( 128 + 8 ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 value = (Float32) in[ bgr ? 2 - c : c ] * scale;
                pixels[ i * 4 + c ] = (UInt8) ( ( value < 1.0f ? value : 1.0f ) * 255.0f + 0.5f );
            }
            pixels[ i * 4 + 3 ] = 255;
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::DecodeRawPixels( const CUnrealTextureReader::STextureSource& source, const UInt8* data, GUCEF::vector< UInt8 >& pixels, UInt32& channels, UInt32& bitsPerChannel, bool& reducedTo8Bit )
{GUCEF_TRACE;

    return ConvertRaw( source, data, false, pixels, channels, bitsPerChannel, reducedTo8Bit );
}

/*-------------------------------------------------------------------------*/

/**
 *  The PNG file with red and blue exchanged. 'restored' stays empty when the two are equal in every pixel, or the file has no
 *  colour: the file is right as it is then. False with the reason when the file cannot be decoded or written
 */
static bool
ExchangeRedAndBlue( const CORE::CDynamicBuffer& png, CORE::CDynamicBuffer& restored, UInt32& channels, CORE::CString& problem )
{GUCEF_TRACE;

    restored.Clear( true );
    IMAGE::TPixelMapPtr picture;
    {
        CORE::CDynamicBufferAccess access( png );
        if ( !ASSETCONVERTER::CTextureBaker::DecodePicture( access, "png", picture, problem ) )
            return false;
    }
    const UInt32 stride = picture->GetNumberOfChannelsPerPixel();
    if ( stride < 3 )
        return true;
    if ( GUCEF::DATATYPE_UINT8 != picture->GetPixelComponentDataType() )
    {
        problem = "the file does not have 8 bits per channel";
        return false;
    }
    // LoadPicture() and DecodePicture() give RGB or RGBA
    UInt8* pixels = static_cast< UInt8* >( picture->GetDataPtr() );
    const size_t count = (size_t) picture->GetWidthInPixels() * picture->GetHeightInPixels();
    bool differs = false;
    for ( size_t i=0; i<count; ++i, pixels+=stride )
    {
        const UInt8 blue = pixels[ 0 ];
        differs = differs || blue != pixels[ 2 ];
        pixels[ 0 ] = pixels[ 2 ];
        pixels[ 2 ] = blue;
    }
    if ( !differs )
        return true;
    channels = stride;
    return IMAGE::CPngImageCodec::EncodePixelMap( *picture, restored, problem );
}

/*-------------------------------------------------------------------------*/

/** Four 8 bit channels whose colour channels are equal in every pixel and whose alpha is opaque become one grey channel, losslessly */
static bool
ReduceGreyToOneChannel( GUCEF::vector< UInt8 >& pixels, UInt32& channels, UInt32 bits )
{GUCEF_TRACE;

    if ( 4 != channels || 8 != bits || pixels.empty() )
        return false;
    const size_t count = pixels.size() / 4;
    for ( size_t i=0; i<count; ++i )
    {
        const UInt8* p = &pixels[ i * 4 ];
        if ( p[ 0 ] != p[ 1 ] || p[ 1 ] != p[ 2 ] || 255 != p[ 3 ] )
            return false;
    }
    for ( size_t i=0; i<count; ++i )
        pixels[ i ] = pixels[ i * 4 ];
    pixels.resize( count );
    channels = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::Convert( CUnrealPackage& package                       ,
                                  UInt32 exportIndex                            ,
                                  CIUnrealOodleProvider* provider               ,
                                  const ASSETCONVERTER::CConversionReport* cancellation ,
                                  const CORE::CString& folder                   ,
                                  SResult& result                               )
{GUCEF_TRACE;

    return ConvertSource( package, exportIndex, provider, cancellation, folder, result, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::ConvertWithPixels( CUnrealPackage& package                       ,
                                            UInt32 exportIndex                            ,
                                            CIUnrealOodleProvider* provider               ,
                                            const ASSETCONVERTER::CConversionReport* cancellation ,
                                            const CORE::CString& folder                   ,
                                            SResult& result                               ,
                                            GUCEF::vector< UInt8 >& pixels                )
{GUCEF_TRACE;

    pixels.clear();
    return ConvertSource( package, exportIndex, provider, cancellation, folder, result, &pixels );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::ReadSourceBytes( CUnrealPackage& package                       ,
                                          const CUnrealTextureReader::STextureSource& source ,
                                          CIUnrealOodleProvider* provider               ,
                                          const ASSETCONVERTER::CConversionReport* cancellation ,
                                          CORE::CDynamicBuffer& data                    ,
                                          SResult& result                               )
{GUCEF_TRACE;

    if ( !source.hasPayload || CUnrealPayloadReference::KIND_EMPTY == source.payload.kind )
    {
        result.error = "The texture holds no source data";
        return false;
    }
    if ( !source.payload.IsReadable() )
    {
        result.error = "The source data is not in this package: " + source.payload.reason;
        return false;
    }
    if ( source.isLegacyPayload )
    {
        // stored as it is, or compressed with zlib in chunks (flag 0x2 of the bulk data, as the engines up to UE 4.27 store it)
        bool codecMissing = false;
        if ( !CUnrealLegacyPayloadReader::Read( package, source.payload, data, codecMissing, result.error ) )
        {
            result.providerMissing = codecMissing;
            return false;
        }
    }
    else
    {
        CUnrealCompressedBuffer buffer( package, provider );
        buffer.SetCancellationSource( cancellation );
        if ( !buffer.Open( source.payload ) || !buffer.ReadAll( data ) )
        {
            result.error = buffer.GetError();
            result.providerMissing = buffer.IsProviderMissing();
            result.cancelled = buffer.IsCancelled();
            result.toolCode = buffer.GetToolCode();
            return false;
        }
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::ConvertSource( CUnrealPackage& package                       ,
                                        UInt32 exportIndex                            ,
                                        CIUnrealOodleProvider* provider               ,
                                        const ASSETCONVERTER::CConversionReport* cancellation ,
                                        const CORE::CString& folder                   ,
                                        SResult& result                               ,
                                        GUCEF::vector< UInt8 >* pixelsOut             )
{GUCEF_TRACE;

    result = SResult();
    CUnrealTextureReader reader;
    CUnrealTextureReader::STextureSource source;
    if ( !reader.Read( package, exportIndex, source ) )
    {
        result.error = reader.GetError();
        return false;
    }
    result.textureName = source.name;
    result.sourceFormat = source.compressionFormat + "/" + source.format;
    const bool delta = "TSCF_UEDELTA" == source.compressionFormat;
    if ( delta )
    {
        // the format and the sizes are checked before the payload is read: a source this decoder refuses costs no decompression
        UInt32 rows = 0;
        if ( !CUnrealDeltaTextureDecoder::StripRows( source.format, source.width, source.height, rows, result.error ) )
        {
            result.unsupported = 0 != source.width && 0 != source.height && source.width <= CUnrealDeltaTextureDecoder::MaxDimension && source.height <= CUnrealDeltaTextureDecoder::MaxDimension;
            return false;
        }
    }
    else
    if ( "TSCF_PNG" != source.compressionFormat && "TSCF_JPEG" != source.compressionFormat && "TSCF_None" != source.compressionFormat )
    {
        result.unsupported = true;
        result.error = "The source compression format " + source.compressionFormat + " is not known to this reader";
        return false;
    }
    // the bytes of the source
    CORE::CDynamicBuffer data;
    if ( !ReadSourceBytes( package, source, provider, cancellation, data, result ) )
        return false;

    // the file
    const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    CORE::CDynamicBuffer image;
    CORE::CString extension = "png";
    if ( "TSCF_PNG" == source.compressionFormat )
    {
        if ( !CUnrealPngWriter::ReadPngInfo( bytes, data.GetDataSize(), result.width, result.height, result.channels, result.bitsPerChannel ) )
        {
            result.error = "The source is not a PNG file (it starts with " + HexOfStart( bytes, data.GetDataSize() ) + ")";
            return false;
        }
        if ( source.HasSwappedRedAndBlue() )
        {
            CORE::CString problem;
            if ( !ExchangeRedAndBlue( data, image, result.channels, problem ) )
            {
                result.error = "The red and blue channels of the PNG source cannot be put in order: " + problem;
                return false;
            }
        }
        if ( 0 == image.GetDataSize() )
            image.CopyFrom( data.GetDataSize(), bytes );
    }
    else
    if ( "TSCF_JPEG" == source.compressionFormat )
    {
        extension = "jpg";
        result.bitsPerChannel = 8;
        if ( !CUnrealPngWriter::ReadJpegInfo( bytes, data.GetDataSize(), result.width, result.height, result.channels ) )
        {
            result.error = "The source is not a JPEG file (it starts with " + HexOfStart( bytes, data.GetDataSize() ) + ")";
            return false;
        }
        image.CopyFrom( data.GetDataSize(), bytes );
    }
    else
    {
        const UInt32 bpp = source.GetBytesPerPixel();
        if ( 0 == bpp )
        {
            result.unsupported = true;
            result.error = "The source pixel format " + source.format + " is not supported";
            return false;
        }
        const UInt64 first = (UInt64) source.width * source.height * bpp;
        if ( data.GetDataSize() < first )
        {
            result.error = "The raw source holds " + CORE::UInt32ToString( data.GetDataSize() ) + " bytes where " + CORE::UInt64ToString( first ) + " are needed for the first image";
            return false;
        }
        if ( delta && !CUnrealDeltaTextureDecoder::Decode( source.format, source.width, source.height, static_cast< UInt8* >( data.GetBufferPtr() ), data.GetDataSize(), result.error ) )
            return false;
        // the engine builds the texture as its compression settings say, whatever the source holds. A curve atlas holds values
        const bool halfFloats = "TSF_RGBA16F" == source.format;
        const bool keepsHalfFloats = halfFloats && ( !source.IsBuiltWith8Bits() || "CurveLinearColorAtlas" == package.GetClassName( package.GetExports()[ exportIndex ] ) );
        GUCEF::vector< UInt8 > pixels;
        if ( !ConvertRaw( source, bytes, halfFloats && !keepsHalfFloats && source.srgb, pixels, result.channels, result.bitsPerChannel, result.reducedTo8Bit ) )
        {
            result.unsupported = true;
            result.error = "The source pixel format " + source.format + " is not supported";
            return false;
        }
        result.width = source.width;
        result.height = source.height;
        if ( keepsHalfFloats && !folder.IsNULLOrEmpty() )
        {
            // half floats stay half floats: a half float DDS file holds every value of the source (light and curves go above 1)
            GUCEF::vector< Float32 > texels( (size_t) source.width * source.height * 4 );
            for ( size_t i=0; i<texels.size(); ++i )
                texels[ i ] = MATH::CFloat16::FromBits( (UInt16) ( (UInt32) bytes[ i * 2 ] | ( (UInt32) bytes[ i * 2 + 1 ] << 8 ) ) ).ToFloat32();
            CORE::CDynamicBuffer dds( 4096, true );
            if ( !ASSETCONVERTER::CDdsImageWriter::ToBuffer( source.width, source.height, &texels[ 0 ], dds ) )
            {
                result.error = "The DDS file cannot be made of the half float source";
                return false;
            }
            image.CopyFrom( dds.GetDataSize(), dds.GetConstBufferPtr() );
            extension = "dds";
            result.channels = 4;
            result.bitsPerChannel = 16;
            result.reducedTo8Bit = false;
            result.halfFloat = true;
        }
        else
        {
            result.greyAsOneChannel = ReduceGreyToOneChannel( pixels, result.channels, result.bitsPerChannel );
            if ( !CUnrealPngWriter::Write( &pixels[ 0 ], result.width, result.height, result.channels, result.bitsPerChannel, image ) )
            {
                result.error = "The PNG file cannot be made of the raw source";
                return false;
            }
        }
        if ( GUCEF_NULL != pixelsOut )
            pixelsOut->swap( pixels );
    }

    if ( GUCEF_NULL != pixelsOut && folder.IsNULLOrEmpty() )
        return true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( folder );
    result.file = ASSETCONVERTER::CVfsPaths::Join( folder, source.name + "." + extension );
    if ( !vfs.StoreAsFile( result.file, image, 0, true ) )
    {
        result.error = "The image file cannot be written to " + result.file;
        result.file.Clear();
        return false;
    }
    result.fileSize = image.GetDataSize();
    result.fileChecksum = CUnrealPngWriter::Crc32( static_cast< const UInt8* >( image.GetConstBufferPtr() ), image.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

static ASSETCONVERTER::TTextureUsage
UsageOf( const CUnrealTextureReader::STextureSource& source )
{GUCEF_TRACE;

    if ( source.IsNormalMap() )
        return ASSETCONVERTER::TEXTUREUSAGE_NORMAL;
    if ( !source.srgb )
        return ASSETCONVERTER::TEXTUREUSAGE_MASK;
    return ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
}

/*-------------------------------------------------------------------------*/

/** The wrap mode of a TextureAddress value (TA_Wrap, TA_Clamp, TA_Mirror; the name may carry the enum prefix); false for another value */
static bool
WrapModeOf( const CORE::CString& address, IMAGE::TWrapMode& mode )
{GUCEF_TRACE;

    const CORE::CString value = address.SubstrToChar( ':', false );     // the part after the last ':', the whole name without one
    if ( "TA_Wrap" == value )
        mode = IMAGE::WRAPMODE_REPEAT;
    else
    if ( "TA_Clamp" == value )
        mode = IMAGE::WRAPMODE_CLAMP;
    else
    if ( "TA_Mirror" == value )
        mode = IMAGE::WRAPMODE_MIRROR;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealTextureConverter::AddToScene( CUnrealPackage& package                    ,
                                     Int32 exportIndex                          ,
                                     CIUnrealOodleProvider* provider            ,
                                     const CORE::CString& folder                ,
                                     ASSETCONVERTER::CAssetScene& scene         ,
                                     ASSETCONVERTER::CConversionReport& report  ,
                                     Int32& textureIndex                        ,
                                     bool readFailureIsError                    ,
                                     UInt32* channels                          )
{GUCEF_TRACE;

    textureIndex = -1;
    if ( exportIndex < 0 )
        for ( size_t i=0; i<package.GetExports().size(); ++i )
            if ( package.GetExports()[ i ].outerIndex.IsNull() && CUnrealTextureReader::IsTextureClass( package.GetClassName( package.GetExports()[ i ] ) ) )
            {
                exportIndex = (Int32) i;
                break;
            }
    if ( exportIndex < 0 || (size_t) exportIndex >= package.GetExports().size() )
    {
        report.AddWarning( SourceName, package.GetSource().GetName(), "The package holds no Texture2D" );
        return false;
    }
    const CORE::CString name = package.GetExports()[ (size_t) exportIndex ].objectName;
    if ( folder.IsNULLOrEmpty() )
    {
        report.AddWarning( SourceName, name, "The texture is not extracted: the manifest has no intermediate folder to write the image to" );
        return false;
    }

    SResult result;
    if ( !Convert( package, (UInt32) exportIndex, provider, &report, folder, result ) )
    {
        if ( result.providerMissing )
            report.AddSkipped( SourceName, name, result.error );
        else
        if ( result.unsupported )
            report.AddSkipped( SourceName, name, "Unsupported texture source: " + result.error );
        else
        {
            const CORE::CString message = "The texture cannot be read: " + result.error + ( 0 != result.toolCode ? " (exit code " + CORE::Int32ToString( result.toolCode ) + ")" : CORE::CString::Empty );
            if ( readFailureIsError )
                report.AddError( SourceName, name, message );
            else
                report.AddWarning( SourceName, name, message );
        }
        return false;
    }
    CUnrealTextureReader reader;
    CUnrealTextureReader::STextureSource source;
    reader.Read( package, (UInt32) exportIndex, source );

    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = name;
    texture.m_sources.push_back( result.file );
    texture.m_usage = UsageOf( source );
    texture.m_wrapS = IMAGE::WRAPMODE_REPEAT;
    texture.m_wrapT = IMAGE::WRAPMODE_REPEAT;
    if ( !WrapModeOf( source.addressX, texture.m_wrapS ) )
        report.AddWarning( SourceName, name, "the texture address " + source.addressX + " (AddressX) is not TA_Wrap, TA_Clamp or TA_Mirror: the texture wraps" );
    if ( !WrapModeOf( source.addressY, texture.m_wrapT ) )
        report.AddWarning( SourceName, name, "the texture address " + source.addressY + " (AddressY) is not TA_Wrap, TA_Clamp or TA_Mirror: the texture wraps" );
    scene.m_textures.push_back( texture );
    textureIndex = (Int32) scene.m_textures.size() - 1;
    if ( GUCEF_NULL != channels )
        *channels = result.channels;
    report.AddOutputFile( result.file, CORE::CString::StringVector() );
    if ( result.reducedTo8Bit )
        report.AddApproximation( SourceName, name, "the source has 16 bits per channel; the image file has 8" );
    report.AddInfo( SourceName, name, "texture " + CORE::UInt32ToString( result.width ) + " x " + CORE::UInt32ToString( result.height ) + ", " + CORE::UInt32ToString( result.channels ) + " channels, source " + result.sourceFormat +
                    ( result.greyAsOneChannel ? " (equal colour channels and opaque alpha: written as one grey channel)" : "" ) +
                    ( result.halfFloat ? " (written as half floats, every value of the source is kept)" : "" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

const char* const CUnrealTextureConverter::MaterialGraphSlot = "materialGraph";

/*-------------------------------------------------------------------------*/

/** The textures of the materials of a scene, each converted once */
class CMaterialTextures
{
    public:

    CORE::CString::StringVector notInPack;

    CMaterialTextures( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
        : notInPack(), m_resolver( resolver ), m_provider( provider ), m_folder( folder ), m_scene( scene ), m_report( report ), m_done()
    {GUCEF_TRACE;

    }

    /** The index of the texture in the scene, -1 for one that cannot be read */
    Int32 Find( const CORE::CString& object, const CORE::CString& materialName, UInt32& channels )
    {GUCEF_TRACE;

        TObjectMap::const_iterator known = m_done.find( object );
        if ( known != m_done.end() )
        {
            channels = (*known).second.channels;
            return (*known).second.index;
        }
        CTexture texture;
        CORE::CString vfsPath;
        // a texture that is not in the pack (the shared textures of an engine are in its content, not in a package of a character) is
        // one line of the report for all of them, and no attempt to open a file that is not there
        if ( !m_resolver.ResolveReference( object, ASSETCONVERTER::CAssetReference::KindUsesTexture, vfsPath ) || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
            notInPack.push_back( object );
        else
        {
            CUnrealPackage package;
            if ( !package.Open( vfsPath ) )
                m_report.AddWarning( SourceName, materialName, "The texture package of " + object + " cannot be read: " + package.GetError() );
            else
                CUnrealTextureConverter::AddToScene( package, -1, m_provider, m_folder, m_scene, m_report, texture.index, false, &texture.channels );
        }
        m_done[ object ] = texture;
        channels = texture.channels;
        return texture.index;
    }

    /** The index of the texture the "channels" of an entry describe, made when it is not there yet; -1 when none of its textures can be read */
    Int32 Build( const CORE::CDataNode& entry, const CORE::CString& name, ASSETCONVERTER::TTextureUsage usage, const CORE::CString& materialName )
    {GUCEF_TRACE;

        const CORE::CDataNode* list = entry.FindChild( "channels" );
        ASSETCONVERTER::CAssetTexture built;
        built.m_name = name;
        built.m_usage = usage;
        built.m_wrapS = IMAGE::WRAPMODE_REPEAT;
        built.m_wrapT = IMAGE::WRAPMODE_REPEAT;
        Int32 packSources[ 4 ] = { -1, -1, -1, -1 };
        UInt32 packChannels[ 4 ] = { 0, 0, 0, 0 };
        Float32 scales[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        Float32 biases[ 4 ] = { 1.0f, 1.0f, 1.0f, 0.0f };          // no source: one in every channel (the pack gives 0, and 1 for alpha)
        for ( CORE::CDataNode::const_iterator c = list->ConstBegin(); c != list->ConstEnd(); ++c )
        {
            const UInt32 target = (*c)->GetAttributeValue( "target" ).AsUInt32( 4 );
            if ( target > 3 )
                continue;
            const Float32 bias = (*c)->GetAttributeValue( "bias" ).AsFloat32( 0.0f );
            const CORE::CString object = (*c)->GetAttributeValue( "object" ).AsString();
            if ( object.IsNULLOrEmpty() )
            {
                scales[ target ] = 0.0f;
                biases[ target ] = bias;
                continue;
            }
            UInt32 channelCount = 0;
            const Int32 index = Find( object, materialName, channelCount );
            UInt32 channel = (*c)->GetAttributeValue( "channel" ).AsUInt32( 0 );
            if ( index < 0 || m_scene.m_textures[ (size_t) index ].m_sources.empty() )
                continue;
            if ( 3 == channel && 4 != channelCount && 2 != channelCount )
            {
                // the image file has no alpha: it is one everywhere
                scales[ target ] = 0.0f;
                biases[ target ] = bias + (*c)->GetAttributeValue( "scale" ).AsFloat32( 1.0f );
                continue;
            }
            // a grey image has its colour in the first channel and its alpha in the second
            if ( channelCount < 3 )
                channel = 3 == channel ? 1 : 0;
            const ASSETCONVERTER::CAssetTexture& source = m_scene.m_textures[ (size_t) index ];
            Int32 at = -1;
            for ( size_t s=0; s<built.m_sources.size() && at < 0; ++s )
                if ( built.m_sources[ s ] == source.m_sources[ 0 ] )
                    at = (Int32) s;
            if ( at < 0 )
            {
                if ( built.m_sources.empty() )
                {
                    built.m_wrapS = source.m_wrapS;
                    built.m_wrapT = source.m_wrapT;
                }
                built.m_sources.push_back( source.m_sources[ 0 ] );
                at = (Int32) built.m_sources.size() - 1;
            }
            packSources[ target ] = at;
            packChannels[ target ] = channel;
            scales[ target ] = (*c)->GetAttributeValue( "scale" ).AsFloat32( 1.0f );
            biases[ target ] = bias;
        }
        if ( built.m_sources.empty() )
            return -1;
        built.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( packSources, packChannels ) );
        for ( UInt32 c=0; c<4; ++c )
            if ( 1.0f != scales[ c ] || 0.0f != biases[ c ] )
                built.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, scales[ c ], biases[ c ] ) );
        CORE::CString key = CORE::UInt32ToString( (UInt32) usage ) + built.GetChainKeyText();
        for ( size_t i=0; i<built.m_sources.size(); ++i )
            key += "|" + built.m_sources[ i ];
        GUCEF::map< CORE::CString, Int32 >::const_iterator known = m_built.find( key );
        if ( known != m_built.end() )
            return (*known).second;
        m_scene.m_textures.push_back( built );
        const Int32 made = (Int32) m_scene.m_textures.size() - 1;
        m_built[ key ] = made;
        return made;
    }

    private:

    class CTexture
    {
        public:

        Int32 index;
        UInt32 channels;

        CTexture( void ) : index( -1 ), channels( 0 )
        {GUCEF_TRACE;

        }
    };
    typedef GUCEF::map< CORE::CString, CTexture > TObjectMap;       // by object path

    CMaterialTextures( const CMaterialTextures& src );              // not implemented
    CMaterialTextures& operator=( const CMaterialTextures& src );   // not implemented

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    const CORE::CString& m_folder;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TObjectMap m_done;
    GUCEF::map< CORE::CString, Int32 > m_built;                     // by the text of the operations
};

/*-------------------------------------------------------------------------*/

/** Puts the texture into a slot; the strength of the slot stays */
static void
SetTexture( ASSETCONVERTER::CAssetTextureReference& reference, Int32 index )
{GUCEF_TRACE;

    const Float32 scale = reference.scale;
    reference = ASSETCONVERTER::CAssetTextureReference( index );
    reference.scale = scale;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealTextureConverter::AttachToMaterials( const CUnrealObjectPathResolver& resolver ,
                                            CIUnrealOodleProvider* provider           ,
                                            const CORE::CString& folder               ,
                                            ASSETCONVERTER::CAssetScene& scene        ,
                                            ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    CMaterialTextures textures( resolver, provider, folder, scene, report );
    UInt32 filled = 0;
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        ASSETCONVERTER::CAssetMaterial& material = scene.m_materials[ m ];
        for ( CORE::CDataNode::const_iterator t = material.m_source.textures.ConstBegin(); t != material.m_source.textures.ConstEnd(); ++t )
        {
            const CORE::CDataNode* parameter = *t;
            const CORE::CString object = parameter->GetAttributeValue( "object" ).AsString();
            const CORE::CString slot = parameter->GetAttributeValue( "slot" ).AsString();
            const bool isBuilt = GUCEF_NULL != parameter->FindChild( "channels" );
            if ( slot.IsNULLOrEmpty() || ( object.IsNULLOrEmpty() && !isBuilt ) )
                continue;
            const bool isColour = slot.HasSubstr( "baseColorTexture" ) >= 0 || slot.HasSubstr( "emissiveTexture" ) >= 0;
            UInt32 channels = 0;
            const Int32 index = isBuilt ? textures.Build( *parameter, material.m_name + "_" + slot, isColour ? ASSETCONVERTER::TEXTUREUSAGE_COLOUR : ASSETCONVERTER::TEXTUREUSAGE_MASK, material.m_name )
                                        : textures.Find( object, material.m_name, channels );
            if ( index < 0 )
                continue;
            if ( slot == MaterialGraphSlot )
            {
                CORE::CDataNode* extension = material.m_extensions.FindChild( "GUCEF_material_graph" );
                if ( GUCEF_NULL == extension )
                    continue;
                CORE::CDataNode* bindings = extension->FindChild( "textureBindings" );
                if ( GUCEF_NULL == bindings )
                    bindings = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
                CORE::CDataNode* entry = bindings->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "name", parameter->GetAttributeValue( "graphTexture" ).AsString() );
                entry->SetAttribute( "texture", index );
            }
            else
            {
                if ( slot.HasSubstr( "baseColorTexture" ) >= 0 )
                    SetTexture( material.m_baseColorTexture, index );
                if ( slot.HasSubstr( "normalTexture" ) >= 0 )
                    SetTexture( material.m_normalTexture, index );
                if ( slot.HasSubstr( "emissiveTexture" ) >= 0 )
                    SetTexture( material.m_emissiveTexture, index );
                if ( slot.HasSubstr( "occlusionTexture" ) >= 0 )
                    SetTexture( material.m_occlusionTexture, index );
                if ( slot.HasSubstr( "metallicRoughnessTexture" ) >= 0 )
                    SetTexture( material.m_metallicRoughnessTexture, index );
                if ( !isColour && slot.HasSubstr( "normalTexture" ) < 0 )
                    scene.m_textures[ (size_t) index ].m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
            }
            ++filled;
        }
    }
    if ( !textures.notInPack.empty() )
    {
        CORE::CString list;
        for ( size_t i=0; i<textures.notInPack.size() && i<3; ++i )
            list += ( 0 == i ? "" : ", " ) + ASSETCONVERTER::CVfsPaths::NameOf( textures.notInPack[ i ] );
        report.AddWarning( SourceName, "textures", CORE::UInt32ToString( (UInt32) textures.notInPack.size() ) + " textures of the materials are not in the pack, those materials have no picture for them (" + list +
                           ( textures.notInPack.size() > 3 ? " and more" : "" ) + ")" );
    }
    return filled;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
