/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#ifndef GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#include "gucefIMAGE_CTextureContainerSource.h"
#define GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#endif /* GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#include "gucefIMAGE_CKtx2ImageCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CKtx2ImageCodec::CodecFamilyName = "ImageCodec";
const CString CKtx2ImageCodec::CodecTypeName = "ktx2";
const CString CKtx2ImageCodec::WriterName = "GUCEF gucefIMAGE CKtx2ImageCodec";
const CString CKtx2ImageCodec::MetaDataKeyPrefix = "ktx2.";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt8 Ktx2Identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x32, 0x30, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
const UInt32 Ktx2HeaderSize = 80;
const UInt32 Ktx2LevelIndexEntrySize = 24;

const UInt32 VkFormatR8G8B8A8Unorm = 37;
const UInt32 VkFormatR8G8B8A8Srgb = 43;
const UInt32 VkFormatB8G8R8A8Unorm = 44;
const UInt32 VkFormatB8G8R8A8Srgb = 50;

/** The block compressed formats of Vulkan that are read, in the order of VkFormat: BC1 RGB to BC7, ETC2 and EAC */
const UInt32 VkFormatBc1RgbUnorm = 131;
const UInt32 VkFormatEacR11G11Snorm = 156;

/** The supercompression schemes of KTX2 */
const UInt32 SupercompressionNone = 0;
const UInt32 SupercompressionBasisLz = 1;
const UInt32 SupercompressionZstd = 2;
const UInt32 SupercompressionZlib = 3;

/** The data format descriptor: its total size and one basic descriptor block with four samples */
const UInt32 DfdTotalSize = 92;
const UInt32 DfdBlockSize = 88;
const UInt32 DfdVersion = 2;
const UInt32 DfdColorModelRgbsda = 1;
const UInt32 DfdPrimariesBt709 = 1;
const UInt32 DfdTransferLinear = 1;
const UInt32 DfdTransferSrgb = 2;
const UInt32 DfdFlagAlphaPremultiplied = 1;
const UInt32 DfdChannelAlpha = 15;
const UInt32 DfdSampleDatatypeLinear = 0x10;
const UInt32 DfdMinimumParsedSize = 16;     /**< the total size and the first three words of the block */

const char* const OrientationKey = "KTXorientation";
const char* const WriterKey = "KTXwriter";
const char* const OrientationTopDown = "rd";
const char* const OrientationBottomUp = "ru";

/** What a file may claim before it is refused without looking further: a corrupt size must not become an allocation */
const UInt32 MaxDfdSize = 65536;
const UInt32 MaxKeyValueDataSize = 16777216;

/*-------------------------------------------------------------------------*/

/** What the file says, apart from its pixels */
struct SKtx2Info
{
    UInt32 width;
    UInt32 height;
    UInt32 levelCount;
    TPixelStorageFormat format;
    bool isBlockCompressed;
    CBlockCompression::TFormat blockFormat;
    UInt32 supercompression;
    bool bottomUp;
    UInt64 levelOffsets[ 32 ];
    UInt64 levelLengths[ 32 ];              /**< the bytes stored for the level */
    UInt64 levelUncompressedLengths[ 32 ];  /**< the bytes the level has after the supercompression is undone */
    CORE::CValueList metaData;
};

/*-------------------------------------------------------------------------*/

/** Reads 'size' bytes at 'offset' from the start of the file */
bool
ReadAt( CORE::CIOAccess& input, UInt64 fileStart, UInt64 offset, CORE::CDynamicBuffer& buffer, UInt32 size )
{GUCEF_TRACE;

    buffer.SetDataSize( size );
    if ( 0 == size )
        return true;
    return 0 == input.Setpos( fileStart + offset ) && 1 == input.Read( buffer.GetBufferPtr(), size, 1 );
}

/*-------------------------------------------------------------------------*/

/** Whether 'length' bytes at 'offset' lie behind the level index and within the file, when its size is known */
bool
IsRangeInFile( UInt64 offset, UInt64 length, UInt64 minimumOffset, UInt64 fileSize )
{GUCEF_TRACE;

    if ( offset < minimumOffset )
        return false;
    return 0 == fileSize || ( offset <= fileSize && length <= fileSize - offset );
}

/*-------------------------------------------------------------------------*/

/** Takes in one entry of the key/value data: the orientation, or a meta-data value when it is text */
bool
ReadKeyValue( const UInt8* data, UInt32 size, SKtx2Info& info, CString& problem )
{GUCEF_TRACE;

    const UInt8* terminator = static_cast< const UInt8* >( memchr( data, 0, size ) );
    if ( GUCEF_NULL == terminator || terminator == data )
    {
        problem = "an entry of the key/value data has no key";
        return false;
    }
    const UInt32 keySize = (UInt32) ( terminator - data );
    if ( !CORE::CUtf8String::IsValidUtf8( reinterpret_cast< const char* >( data ), keySize ) )
    {
        problem = "a key of the key/value data is not text";
        return false;
    }
    CString key;
    key.Set( reinterpret_cast< const char* >( data ), keySize );

    const UInt8* value = terminator + 1;
    const UInt32 valueSize = size - keySize - 1;

    // a text value ends with its only zero byte
    const bool isText = valueSize > 0 && value + valueSize - 1 == static_cast< const UInt8* >( memchr( value, 0, valueSize ) ) &&
                        CORE::CUtf8String::IsValidUtf8( reinterpret_cast< const char* >( value ), valueSize - 1 );
    CString text;
    if ( isText && valueSize > 1 )
        text.Set( reinterpret_cast< const char* >( value ), valueSize - 1 );

    if ( key == OrientationKey )
    {
        if ( isText && text == OrientationBottomUp )
            info.bottomUp = true;
        else
        if ( !isText || text != OrientationTopDown )
        {
            problem = "only the orientations \"rd\" and \"ru\" are read";
            return false;
        }
        return true;
    }
    if ( isText )
        info.metaData.Set( CKtx2ImageCodec::MetaDataKeyPrefix + key, CORE::CVariant( text ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The codec of the highest priority of the compression family that has this type, an empty pointer when none is loaded */
CORE::CCodecRegistry::TICodecPtr
FindCompressionCodec( const CString& type )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, type, codecs ) && !codecs.empty() )
        return codecs.front();
    return CORE::CCodecRegistry::TICodecPtr();
}

/*-------------------------------------------------------------------------*/

/** Reads the data of a level and undoes the supercompression of the file, so 'data' holds the uncompressed level. False with the reason in 'problem' */
bool
ReadLevelData( CORE::CIOAccess& input, UInt64 fileStart, const SKtx2Info& info, UInt32 level, CORE::CDynamicBuffer& data, CString& problem )
{GUCEF_TRACE;

    const UInt64 storedLength = info.levelLengths[ level ];
    const UInt64 expectedLength = info.levelUncompressedLengths[ level ];
    if ( storedLength > CTextureContainerSource::MaxLevelSize || expectedLength > CBlockCompression::MaxDecodedLevelSize )
    {
        problem = "level " + CORE::UInt32ToString( level ) + " is too large";
        return false;
    }
    CORE::CDynamicBuffer stored;
    if ( !ReadAt( input, fileStart, info.levelOffsets[ level ], stored, (UInt32) storedLength ) )
    {
        problem = "the file is truncated in level " + CORE::UInt32ToString( level );
        return false;
    }
    if ( SupercompressionNone == info.supercompression )
    {
        data = stored;
        return true;
    }

    const CString codecType = SupercompressionZstd == info.supercompression ? "zstd" : "zlib";
    CORE::CCodecRegistry::TICodecPtr codec = FindCompressionCodec( codecType );
    if ( codec.IsNULL() )
    {
        problem = "level " + CORE::UInt32ToString( level ) + " is compressed with " + codecType + " and no " + codecType + " codec is loaded (the plugin codecsplugin" +
                  ( SupercompressionZstd == info.supercompression ? "ZSTD" : "ZLIB" ) + " provides it)";
        return false;
    }
    data.Clear( true );
    data.SetBufferSize( (UInt32) expectedLength, false );
    CORE::CDynamicBufferAccess storedAccess( &stored, false );
    CORE::CDynamicBufferAccess dataAccess( &data, false );
    if ( !codec->Decode( storedAccess, dataAccess ) || data.GetDataSize() != expectedLength )
    {
        problem = "level " + CORE::UInt32ToString( level ) + " does not decompress to its " + CORE::UInt64ToString( expectedLength ) + " bytes";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The format and colour space of a Vulkan format that is read, false when it is not one of them */
bool
GetKtx2Format( UInt32 vkFormat, SKtx2Info& info, TColourSpace& colourSpace )
{GUCEF_TRACE;

    info.isBlockCompressed = false;
    info.blockFormat = CBlockCompression::FORMAT_UNKNOWN;
    switch ( vkFormat )
    {
        case VkFormatR8G8B8A8Unorm : info.format = PSF_RGBA; colourSpace = COLOURSPACE_LINEAR; return true;
        case VkFormatR8G8B8A8Srgb : info.format = PSF_RGBA; colourSpace = COLOURSPACE_SRGB; return true;
        case VkFormatB8G8R8A8Unorm : info.format = PSF_BGRA; colourSpace = COLOURSPACE_LINEAR; return true;
        case VkFormatB8G8R8A8Srgb : info.format = PSF_BGRA; colourSpace = COLOURSPACE_SRGB; return true;
        default : break;
    }
    if ( vkFormat < VkFormatBc1RgbUnorm || vkFormat > VkFormatEacR11G11Snorm )
        return false;

    // the formats BC1 RGB to EAC RG11, even numbers are linear, odd ones are sRGB where the format has both
    static const CBlockCompression::TFormat formats[] =
    {
        CBlockCompression::FORMAT_BC1, CBlockCompression::FORMAT_BC1, CBlockCompression::FORMAT_BC1, CBlockCompression::FORMAT_BC1,   /* 131 - 134 */
        CBlockCompression::FORMAT_BC2, CBlockCompression::FORMAT_BC2, CBlockCompression::FORMAT_BC3, CBlockCompression::FORMAT_BC3,   /* 135 - 138 */
        CBlockCompression::FORMAT_BC4_UNORM, CBlockCompression::FORMAT_BC4_SNORM,                                                       /* 139, 140 */
        CBlockCompression::FORMAT_BC5_UNORM, CBlockCompression::FORMAT_BC5_SNORM,                                                       /* 141, 142 */
        CBlockCompression::FORMAT_BC6H_UFLOAT, CBlockCompression::FORMAT_BC6H_SFLOAT,                                                   /* 143, 144 */
        CBlockCompression::FORMAT_BC7, CBlockCompression::FORMAT_BC7,                                                                   /* 145, 146 */
        CBlockCompression::FORMAT_ETC2_RGB8, CBlockCompression::FORMAT_ETC2_RGB8, CBlockCompression::FORMAT_ETC2_RGB8A1, CBlockCompression::FORMAT_ETC2_RGB8A1,   /* 147 - 150 */
        CBlockCompression::FORMAT_ETC2_RGBA8, CBlockCompression::FORMAT_ETC2_RGBA8,                                                     /* 151, 152 */
        CBlockCompression::FORMAT_EAC_R11_UNORM, CBlockCompression::FORMAT_EAC_R11_SNORM,                                               /* 153, 154 */
        CBlockCompression::FORMAT_EAC_RG11_UNORM, CBlockCompression::FORMAT_EAC_RG11_SNORM                                              /* 155, 156 */
    };
    info.isBlockCompressed = true;
    info.blockFormat = formats[ vkFormat - VkFormatBc1RgbUnorm ];
    info.format = PSF_RGBA;
    // sRGB: BC1 .. BC3 (even offsets: 132, 134, 136, 138 are the sRGB ones), BC7 146, ETC2 148, 150, 152
    colourSpace = COLOURSPACE_LINEAR;
    switch ( vkFormat )
    {
        case 132 : case 134 : case 136 : case 138 : case 146 : case 148 : case 150 : case 152 :
            colourSpace = COLOURSPACE_SRGB;
            break;
        default : break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the header, the level index, the data format descriptor and the key/value data. False with the reason in 'problem' */
bool
ReadKtx2Info( CORE::CIOAccess& input, UInt64 fileStart, SKtx2Info& info, CString& problem )
{GUCEF_TRACE;

    const UInt64 inputSize = input.GetSize();
    const UInt64 fileSize = inputSize > fileStart ? inputSize - fileStart : 0;

    CORE::CDynamicBuffer header;
    if ( !ReadAt( input, fileStart, 0, header, Ktx2HeaderSize ) )
    {
        problem = "the input is too short to be a KTX2 file";
        return false;
    }
    const UInt8* headerBytes = static_cast< const UInt8* >( header.GetConstBufferPtr() );
    if ( 0 != memcmp( headerBytes, Ktx2Identifier, sizeof( Ktx2Identifier ) ) )
    {
        problem = "the input is not a KTX2 file";
        return false;
    }

    CORE::CBinaryWireReader reader( headerBytes + sizeof( Ktx2Identifier ), Ktx2HeaderSize - sizeof( Ktx2Identifier ) );
    UInt32 vkFormat = 0, typeSize = 0, depth = 0, layerCount = 0, faceCount = 0, levelCount = 0, supercompression = 0;
    UInt32 dfdOffset = 0, dfdLength = 0, kvdOffset = 0, kvdLength = 0;
    reader.ReadFixed32( vkFormat );
    reader.ReadFixed32( typeSize );
    reader.ReadFixed32( info.width );
    reader.ReadFixed32( info.height );
    reader.ReadFixed32( depth );
    reader.ReadFixed32( layerCount );
    reader.ReadFixed32( faceCount );
    reader.ReadFixed32( levelCount );
    reader.ReadFixed32( supercompression );
    reader.ReadFixed32( dfdOffset );
    reader.ReadFixed32( dfdLength );
    reader.ReadFixed32( kvdOffset );
    reader.ReadFixed32( kvdLength );

    TColourSpace formatColourSpace = COLOURSPACE_SRGB;
    if ( 0 == vkFormat )
    {
        problem = "the file holds a Basis Universal texture (ETC1S or UASTC), which needs a transcoder that is not part of this reader";
        return false;
    }
    if ( !GetKtx2Format( vkFormat, info, formatColourSpace ) )
    {
        problem = "the Vulkan format " + CORE::UInt32ToString( vkFormat ) + " is not read, only RGBA and BGRA with 8 bit channels, BC1 to BC7 and ETC2 and EAC are";
        return false;
    }
    if ( SupercompressionBasisLz == supercompression )
    {
        problem = "the file uses the BasisLZ supercompression, which needs a transcoder that is not part of this reader";
        return false;
    }
    if ( SupercompressionNone != supercompression && SupercompressionZstd != supercompression && SupercompressionZlib != supercompression )
    {
        problem = "the supercompression scheme " + CORE::UInt32ToString( supercompression ) + " is not read";
        return false;
    }
    info.supercompression = supercompression;
    if ( 1 != typeSize )
    {
        problem = "the type size does not fit the format";
        return false;
    }
    if ( 0 != depth )
    {
        problem = "three dimensional textures are not read";
        return false;
    }
    if ( layerCount > 1 )
    {
        problem = "texture arrays are not read, the file has " + CORE::UInt32ToString( layerCount ) + " layers";
        return false;
    }
    if ( 1 != faceCount )
    {
        problem = "cubemaps are not read, the file has " + CORE::UInt32ToString( faceCount ) + " faces";
        return false;
    }
    info.levelCount = 0 == levelCount ? 1 : levelCount;
    if ( !CTextureContainerSource::CheckChain( info.width, info.height, info.levelCount, problem ) )
        return false;

    // the level index, level 0 first
    const UInt32 indexSize = info.levelCount * Ktx2LevelIndexEntrySize;
    const UInt64 dataMinimumOffset = (UInt64) Ktx2HeaderSize + indexSize;
    CORE::CDynamicBuffer index;
    if ( !ReadAt( input, fileStart, Ktx2HeaderSize, index, indexSize ) )
    {
        problem = "the level index is incomplete";
        return false;
    }
    CORE::CBinaryWireReader indexReader( index.GetConstBufferPtr(), indexSize );
    for ( UInt32 level=0; level<info.levelCount; ++level )
    {
        UInt64 offset = 0, length = 0, uncompressedLength = 0;
        indexReader.ReadFixed64( offset );
        indexReader.ReadFixed64( length );
        indexReader.ReadFixed64( uncompressedLength );
        const UInt32 levelWidth = CTextureContainerSource::GetLevelSide( info.width, level );
        const UInt32 levelHeight = CTextureContainerSource::GetLevelSide( info.height, level );
        const UInt64 expected = info.isBlockCompressed ? CBlockCompression::GetLevelSize( info.blockFormat, levelWidth, levelHeight ) : (UInt64) levelWidth * levelHeight * 4;
        if ( uncompressedLength != expected || ( SupercompressionNone == supercompression ? length != expected : 0 == length ) )
        {
            problem = "the byte length of level " + CORE::UInt32ToString( level ) + " disagrees with its size";
            return false;
        }
        info.levelLengths[ level ] = length;
        info.levelUncompressedLengths[ level ] = uncompressedLength;
        if ( !IsRangeInFile( offset, length, dataMinimumOffset, fileSize ) )
        {
            problem = "the data of level " + CORE::UInt32ToString( level ) + " lies outside the file";
            return false;
        }
        info.levelOffsets[ level ] = offset;
    }

    // the data format descriptor says what colour and alpha mean
    TColourSpace colourSpace = formatColourSpace;
    if ( 0 != dfdLength )
    {
        CORE::CDynamicBuffer dfd;
        if ( dfdLength < DfdMinimumParsedSize || dfdLength > MaxDfdSize || !IsRangeInFile( dfdOffset, dfdLength, dataMinimumOffset, fileSize ) ||
             !ReadAt( input, fileStart, dfdOffset, dfd, dfdLength ) )
        {
            problem = "the data format descriptor is incomplete or lies outside the file";
            return false;
        }
        CORE::CBinaryWireReader dfdReader( dfd.GetConstBufferPtr(), dfdLength );
        UInt32 totalSize = 0, vendorAndType = 0, versionAndSize = 0, model = 0;
        dfdReader.ReadFixed32( totalSize );
        dfdReader.ReadFixed32( vendorAndType );
        dfdReader.ReadFixed32( versionAndSize );
        dfdReader.ReadFixed32( model );
        if ( 0 == vendorAndType )       // the Khronos basic descriptor block
        {
            const UInt32 transfer = ( model >> 16 ) & 0xFF;
            const UInt32 flags = ( model >> 24 ) & 0xFF;
            if ( DfdTransferSrgb == transfer )
                colourSpace = COLOURSPACE_SRGB;
            else
            if ( DfdTransferLinear == transfer )
                colourSpace = COLOURSPACE_LINEAR;
            info.metaData.Set( CTextureContainerSource::AlphaModeKey,
                               CORE::CVariant( 0 != ( flags & DfdFlagAlphaPremultiplied ) ? CTextureContainerSource::AlphaModePremultiplied
                                                                                          : CTextureContainerSource::AlphaModeStraight ) );
        }
    }
    info.metaData.Set( CTextureContainerSource::ColourSpaceKey, CORE::CVariant( ToString( colourSpace ) ) );

    info.bottomUp = false;
    if ( 0 != kvdLength )
    {
        CORE::CDynamicBuffer kvd;
        if ( kvdLength > MaxKeyValueDataSize || !IsRangeInFile( kvdOffset, kvdLength, dataMinimumOffset, fileSize ) ||
             !ReadAt( input, fileStart, kvdOffset, kvd, kvdLength ) )
        {
            problem = "the key/value data is incomplete or lies outside the file";
            return false;
        }
        const UInt8* data = static_cast< const UInt8* >( kvd.GetConstBufferPtr() );
        UInt32 position = 0;
        while ( kvdLength - position >= 4 )
        {
            CORE::CBinaryWireReader lengthReader( data + position, 4 );
            UInt32 entrySize = 0;
            lengthReader.ReadFixed32( entrySize );
            position += 4;
            if ( 0 == entrySize || entrySize > kvdLength - position )
            {
                problem = "an entry of the key/value data is larger than the data";
                return false;
            }
            if ( !ReadKeyValue( data + position, entrySize, info, problem ) )
                return false;
            position += entrySize;
            const UInt32 padding = ( 4 - ( entrySize & 3 ) ) & 3;
            position += padding > kvdLength - position ? kvdLength - position : padding;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** One sample of the descriptor block: 8 bits of one channel of a texel of 4 bytes */
void
WriteDfdSample( CORE::CBinaryWireWriter& writer, UInt32 bitOffset, UInt32 channelType )
{GUCEF_TRACE;

    writer.WriteFixed32( bitOffset | ( 7u << 16 ) | ( channelType << 24 ) );    // the bit length is stored minus 1
    writer.WriteFixed32( 0 );       // sample positions
    writer.WriteFixed32( 0 );       // lower
    writer.WriteFixed32( 255 );     // upper
}

/*-------------------------------------------------------------------------*/

UInt32
GetKeyValueSize( const CString& key, const CString& value )
{GUCEF_TRACE;

    // both with their terminator
    return (UInt32) ( ( key.ByteSize() > 0 ? key.ByteSize() - 1 : 0 ) + 1 + ( value.ByteSize() > 0 ? value.ByteSize() - 1 : 0 ) + 1 );
}

/*-------------------------------------------------------------------------*/

void
WriteKeyValue( CORE::CBinaryWireWriter& writer, const CString& key, const CString& value )
{GUCEF_TRACE;

    const UInt32 keySize = key.ByteSize() > 0 ? key.ByteSize() - 1 : 0;
    const UInt32 valueSize = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
    const UInt32 entrySize = GetKeyValueSize( key, value );
    writer.WriteFixed32( entrySize );
    writer.WriteBytes( key.C_String(), keySize );
    writer.WriteUInt8( 0 );
    writer.WriteBytes( value.C_String(), valueSize );
    writer.WriteUInt8( 0 );
    for ( UInt32 i=entrySize; 0 != ( i & 3 ); ++i )
        writer.WriteUInt8( 0 );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CKtx2ImageCodec::CKtx2ImageCodec( void )
    : CIImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx2ImageCodec::CKtx2ImageCodec( const CKtx2ImageCodec& src )
    : CIImageCodec( src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx2ImageCodec::~CKtx2ImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx2ImageCodec&
CKtx2ImageCodec::operator=( const CKtx2ImageCodec& src )
{GUCEF_TRACE;

    if ( &src != this )
        CIImageCodec::operator=( src );
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Write( CTextureContainerSource& source ,
                        CORE::CIOAccess& output         ,
                        const CORE::CValueList& params  ,
                        CString& problem                )
{GUCEF_TRACE;

    TColourSpace colourSpace = COLOURSPACE_SRGB;
    CString alphaMode;
    if ( !source.GetSemantics( params, colourSpace, alphaMode, problem ) )
        return false;
    if ( source.GetFrameCount() > 1 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: A KTX2 file holds one picture: the first of the " << source.GetFrameCount() << " frames is written" );
    }

    const bool srgb = COLOURSPACE_SRGB == colourSpace;
    const bool premultiplied = CTextureContainerSource::AlphaModePremultiplied == alphaMode;
    const UInt32 levelCount = source.GetLevelCount();

    // the entries of the key/value data are sorted by their key
    const CString orientationKey( OrientationKey );
    const CString orientation( OrientationTopDown );
    const CString writerKey( WriterKey );
    const UInt32 orientationSize = GetKeyValueSize( orientationKey, orientation );
    const UInt32 writerSize = GetKeyValueSize( writerKey, WriterName );
    const UInt32 kvdLength = 4 + ( ( orientationSize + 3 ) & ~3u ) + 4 + ( ( writerSize + 3 ) & ~3u );

    const UInt32 dfdOffset = Ktx2HeaderSize + Ktx2LevelIndexEntrySize * levelCount;
    const UInt32 kvdOffset = dfdOffset + DfdTotalSize;
    const UInt32 dataStart = ( kvdOffset + kvdLength + 3 ) & ~3u;

    CORE::CDynamicBuffer head;
    CORE::CBinaryWireWriter writer( head );
    writer.WriteBytes( Ktx2Identifier, sizeof( Ktx2Identifier ) );
    writer.WriteFixed32( srgb ? VkFormatR8G8B8A8Srgb : VkFormatR8G8B8A8Unorm );
    writer.WriteFixed32( 1 );                       // type size
    writer.WriteFixed32( source.GetWidth( 0 ) );
    writer.WriteFixed32( source.GetHeight( 0 ) );
    writer.WriteFixed32( 0 );                       // depth
    writer.WriteFixed32( 0 );                       // layers
    writer.WriteFixed32( 1 );                       // faces
    writer.WriteFixed32( levelCount );
    writer.WriteFixed32( 0 );                       // supercompression
    writer.WriteFixed32( dfdOffset );
    writer.WriteFixed32( DfdTotalSize );
    writer.WriteFixed32( kvdOffset );
    writer.WriteFixed32( kvdLength );
    writer.WriteFixed64( 0 );                       // supercompression global data offset
    writer.WriteFixed64( 0 );                       // supercompression global data length

    // level index, level 0 first, while the data starts with the smallest level
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        UInt64 offset = dataStart;
        for ( UInt32 smaller=level+1; smaller<levelCount; ++smaller )
            offset += source.GetLevelSize( smaller );
        writer.WriteFixed64( offset );
        writer.WriteFixed64( source.GetLevelSize( level ) );
        writer.WriteFixed64( source.GetLevelSize( level ) );
    }

    // data format descriptor
    writer.WriteFixed32( DfdTotalSize );
    writer.WriteFixed32( 0 );                       // vendor and descriptor type: Khronos basic
    writer.WriteFixed32( DfdVersion | ( DfdBlockSize << 16 ) );
    writer.WriteFixed32( DfdColorModelRgbsda | ( DfdPrimariesBt709 << 8 ) |
                         ( ( srgb ? DfdTransferSrgb : DfdTransferLinear ) << 16 ) |
                         ( ( premultiplied ? DfdFlagAlphaPremultiplied : 0 ) << 24 ) );
    writer.WriteFixed32( 0 );                       // texel block of 1 x 1 x 1 x 1
    writer.WriteFixed32( 4 );                       // 4 bytes in plane 0
    writer.WriteFixed32( 0 );
    WriteDfdSample( writer, 0, 0 );                 // red
    WriteDfdSample( writer, 8, 1 );                 // green
    WriteDfdSample( writer, 16, 2 );                // blue
    WriteDfdSample( writer, 24, DfdChannelAlpha | ( srgb ? DfdSampleDatatypeLinear : 0 ) );

    WriteKeyValue( writer, orientationKey, orientation );
    WriteKeyValue( writer, writerKey, WriterName );
    while ( !writer.HasFailed() && writer.GetOffset() < dataStart )
        writer.WriteUInt8( 0 );

    if ( writer.HasFailed() || 1 != output.Write( head.GetConstBufferPtr(), head.GetDataSize(), 1 ) )
    {
        problem = "the header cannot be written to the output";
        return false;
    }

    // every level is a multiple of 4 bytes, so each one starts at an offset that is
    CORE::CDynamicBuffer scratch;
    for ( UInt32 level=levelCount; level>0; --level )
    {
        const UInt8* pixels = GUCEF_NULL;
        if ( !source.GetLevel( level - 1, scratch, pixels, problem ) )
            return false;
        if ( 1 != output.Write( pixels, source.GetLevelSize( level - 1 ), 1 ) )
        {
            problem = "level " + CORE::UInt32ToString( level - 1 ) + " cannot be written to the output";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput )
{GUCEF_TRACE;

    return Encode( inputImage, encodedOutput, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ,
                         const CORE::CValueList& params )
{GUCEF_TRACE;

    CTextureContainerSource source;
    CString problem;
    if ( source.Attach( inputImage, problem ) && Write( source, encodedOutput, params, problem ) )
        return true;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: The image cannot be encoded: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Decode( CORE::CIOAccess& encodedInput ,
                         CImage& outputImage           )
{GUCEF_TRACE;

    const UInt64 fileStart = encodedInput.Tell();
    SKtx2Info info;
    CString problem;
    if ( !ReadKtx2Info( encodedInput, fileStart, info, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: " << problem );
        return false;
    }

    CImage::TMipMapList levels;
    UInt64 end = 0;
    CORE::CDynamicBuffer levelData;
    for ( UInt32 level=0; level<info.levelCount; ++level )
    {
        const UInt32 width = CTextureContainerSource::GetLevelSide( info.width, level );
        const UInt32 height = CTextureContainerSource::GetLevelSide( info.height, level );
        TPixelMapPtr pixels;
        if ( info.isBlockCompressed || SupercompressionNone != info.supercompression )
        {
            if ( !ReadLevelData( encodedInput, fileStart, info, level, levelData, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: " << problem );
                return false;
            }
            if ( info.isBlockCompressed )
            {
                if ( !CBlockCompression::DecodeLevel( info.blockFormat, levelData.GetConstBufferPtr(), levelData.GetDataSize(), width, height, pixels, problem ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: Level " << level << ": " << problem );
                    return false;
                }
            }
            else
            {
                pixels = TPixelMapPtr( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, info.format, DATATYPE_UINT8 ) );
                memcpy( pixels->GetDataPtr(), levelData.GetConstBufferPtr(), width * height * 4 );
            }
        }
        else
        {
            const UInt32 levelSize = width * height * 4;
            pixels = TPixelMapPtr( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, info.format, DATATYPE_UINT8 ) );
            if ( 0 != encodedInput.Setpos( fileStart + info.levelOffsets[ level ] ) || 1 != encodedInput.Read( pixels->GetDataPtr(), levelSize, 1 ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: The file is truncated in level " << level );
                return false;
            }
        }
        if ( info.bottomUp )
            pixels->FlipVertical();
        if ( info.levelOffsets[ level ] + info.levelLengths[ level ] > end )
            end = info.levelOffsets[ level ] + info.levelLengths[ level ];
        levels.push_back( pixels );
    }
    // the input is left behind the file, as a reader that goes through it in order would
    encodedInput.Setpos( fileStart + end );

    outputImage.Clear();
    outputImage.AddFrame( levels );
    outputImage.GetMetaData() = info.metaData;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    )
{GUCEF_TRACE;

    metaData.Clear();
    SKtx2Info info;
    CString problem;
    if ( !ReadKtx2Info( encodedInput, encodedInput.Tell(), info, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: " << problem );
        return false;
    }
    metaData = info.metaData;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Encode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    return Encode( source, dest, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Decode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    CImage image;
    return Decode( source, image ) && CIMGCodec::SerializeImage( image, dest );
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Encode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   )
{GUCEF_TRACE;

    CTextureContainerSource input;
    CString problem;
    if ( input.AttachSerialized( source, problem ) && Write( input, dest, params, problem ) )
    {
        SetLastStatus( CORE::GUCEF_CODEC_STATUS_OK );
        return true;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx2ImageCodec: The image cannot be encoded: " << problem );
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, problem.C_String() );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CKtx2ImageCodec::Decode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   )
{GUCEF_TRACE;

    if ( Decode( source, dest ) )
    {
        SetLastStatus( CORE::GUCEF_CODEC_STATUS_OK );
        return true;
    }
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, "The input cannot be read as KTX2" );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CKtx2ImageCodec::GetCapabilities( void ) const
{GUCEF_TRACE;

    return GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC | GUCEF_CODEC_CAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

UInt32
CKtx2ImageCodec::GetImageCapabilities( void ) const
{GUCEF_TRACE;

    return IMAGECAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CKtx2ImageCodec::GetType( void ) const
{GUCEF_TRACE;

    return CodecTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CKtx2ImageCodec::GetFamilyName( void ) const
{GUCEF_TRACE;

    return CodecFamilyName;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CKtx2ImageCodec::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CKtx2ImageCodec( *this );
}

/*-------------------------------------------------------------------------*/

const CString&
CKtx2ImageCodec::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::IMAGE::CKtx2ImageCodec";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
