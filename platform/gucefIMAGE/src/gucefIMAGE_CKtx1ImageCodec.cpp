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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#include "gucefIMAGE_CImageCompressor.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#include "gucefIMAGE_CKtx1ImageCodec.h"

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

const CString CKtx1ImageCodec::CodecFamilyName = "ImageCodec";
const CString CKtx1ImageCodec::CodecTypeName = "ktx";
const CString CKtx1ImageCodec::MetaDataKeyPrefix = "ktx.";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt8 Ktx1Identifier[ 12 ] = { 0xAB, 0x4B, 0x54, 0x58, 0x20, 0x31, 0x31, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A };
const UInt32 Ktx1HeaderSize = 64;
const UInt32 Ktx1EndiannessLittle = 0x04030201;
const UInt32 Ktx1EndiannessBig = 0x01020304;

const UInt32 GlUnsignedByte = 0x1401;
const UInt32 GlRed = 0x1903;
const UInt32 GlRg = 0x8227;
const UInt32 GlRgba8 = 0x8058;
const UInt32 GlSrgb8Alpha8 = 0x8C43;
const UInt32 GlRgb = 0x1907;
const UInt32 GlRgba = 0x1908;
const UInt32 GlBgr = 0x80E0;
const UInt32 GlBgra = 0x80E1;

const char* const OrientationKey = "KTXorientation";
const UInt32 MaxKeyValueDataSize = 16777216;

/*-------------------------------------------------------------------------*/

/** A format of the OpenGL internal formats that is read as block compressed. A struct as the rows of a constant table that the compiler initialises as an aggregate */
struct SKtx1BlockFormat
{
    UInt32 glInternalFormat;
    CBlockCompression::TFormat format;
    bool isSrgb;
};

const SKtx1BlockFormat Ktx1BlockFormats[] =
{
    { 0x83F0, CBlockCompression::FORMAT_BC1, false },           /* COMPRESSED_RGB_S3TC_DXT1_EXT */
    { 0x83F1, CBlockCompression::FORMAT_BC1, false },           /* COMPRESSED_RGBA_S3TC_DXT1_EXT */
    { 0x83F2, CBlockCompression::FORMAT_BC2, false },           /* COMPRESSED_RGBA_S3TC_DXT3_EXT */
    { 0x83F3, CBlockCompression::FORMAT_BC3, false },           /* COMPRESSED_RGBA_S3TC_DXT5_EXT */
    { 0x8C4C, CBlockCompression::FORMAT_BC1, true },            /* COMPRESSED_SRGB_S3TC_DXT1_EXT */
    { 0x8C4D, CBlockCompression::FORMAT_BC1, true },            /* COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT */
    { 0x8C4E, CBlockCompression::FORMAT_BC2, true },            /* COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT */
    { 0x8C4F, CBlockCompression::FORMAT_BC3, true },            /* COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT */
    { 0x8DBB, CBlockCompression::FORMAT_BC4_UNORM, false },     /* COMPRESSED_RED_RGTC1 */
    { 0x8DBC, CBlockCompression::FORMAT_BC4_SNORM, false },     /* COMPRESSED_SIGNED_RED_RGTC1 */
    { 0x8DBD, CBlockCompression::FORMAT_BC5_UNORM, false },     /* COMPRESSED_RG_RGTC2 */
    { 0x8DBE, CBlockCompression::FORMAT_BC5_SNORM, false },     /* COMPRESSED_SIGNED_RG_RGTC2 */
    { 0x8E8C, CBlockCompression::FORMAT_BC7, false },           /* COMPRESSED_RGBA_BPTC_UNORM */
    { 0x8E8D, CBlockCompression::FORMAT_BC7, true },            /* COMPRESSED_SRGB_ALPHA_BPTC_UNORM */
    { 0x8E8E, CBlockCompression::FORMAT_BC6H_SFLOAT, false },   /* COMPRESSED_RGB_BPTC_SIGNED_FLOAT */
    { 0x8E8F, CBlockCompression::FORMAT_BC6H_UFLOAT, false },   /* COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT */
    { 0x8D64, CBlockCompression::FORMAT_ETC1, false },          /* ETC1_RGB8_OES */
    { 0x9274, CBlockCompression::FORMAT_ETC2_RGB8, false },     /* COMPRESSED_RGB8_ETC2 */
    { 0x9275, CBlockCompression::FORMAT_ETC2_RGB8, true },      /* COMPRESSED_SRGB8_ETC2 */
    { 0x9276, CBlockCompression::FORMAT_ETC2_RGB8A1, false },   /* COMPRESSED_RGB8_PUNCHTHROUGH_ALPHA1_ETC2 */
    { 0x9277, CBlockCompression::FORMAT_ETC2_RGB8A1, true },    /* COMPRESSED_SRGB8_PUNCHTHROUGH_ALPHA1_ETC2 */
    { 0x9278, CBlockCompression::FORMAT_ETC2_RGBA8, false },    /* COMPRESSED_RGBA8_ETC2_EAC */
    { 0x9279, CBlockCompression::FORMAT_ETC2_RGBA8, true },     /* COMPRESSED_SRGB8_ALPHA8_ETC2_EAC */
    { 0x9270, CBlockCompression::FORMAT_EAC_R11_UNORM, false }, /* COMPRESSED_R11_EAC */
    { 0x9271, CBlockCompression::FORMAT_EAC_R11_SNORM, false }, /* COMPRESSED_SIGNED_R11_EAC */
    { 0x9272, CBlockCompression::FORMAT_EAC_RG11_UNORM, false },/* COMPRESSED_RG11_EAC */
    { 0x9273, CBlockCompression::FORMAT_EAC_RG11_SNORM, false } /* COMPRESSED_SIGNED_RG11_EAC */
};

/*-------------------------------------------------------------------------*/

/** A block format that is written; 'srgbFormat' is 0 where OpenGL has none. A struct as the rows of a constant table that the compiler initialises as an aggregate */
struct SKtx1WriteFormat
{
    const char* name;
    UInt32 linearFormat;
    UInt32 srgbFormat;
    UInt32 baseFormat;
    UInt32 blockWidth;
    UInt32 blockHeight;
    UInt32 blockSize;
};

const SKtx1WriteFormat Ktx1WriteFormats[] =
{
    { "BC1", 0x83F1, 0x8C4D, GlRgba, 4, 4, 8 },
    { "BC2", 0x83F2, 0x8C4E, GlRgba, 4, 4, 16 },
    { "BC3", 0x83F3, 0x8C4F, GlRgba, 4, 4, 16 },
    { "BC4", 0x8DBB, 0, GlRed, 4, 4, 8 },
    { "BC4_SNORM", 0x8DBC, 0, GlRed, 4, 4, 8 },
    { "BC5", 0x8DBD, 0, GlRg, 4, 4, 16 },
    { "BC5_SNORM", 0x8DBE, 0, GlRg, 4, 4, 16 },
    { "BC6H", 0x8E8F, 0, GlRgb, 4, 4, 16 },
    { "BC6H_SIGNED", 0x8E8E, 0, GlRgb, 4, 4, 16 },
    { "BC7", 0x8E8C, 0x8E8D, GlRgba, 4, 4, 16 },
    { "ETC1", 0x8D64, 0, GlRgb, 4, 4, 8 },
    { "ETC2_RGB", 0x9274, 0x9275, GlRgb, 4, 4, 8 },
    { "ETC2_RGB_A1", 0x9276, 0x9277, GlRgba, 4, 4, 8 },
    { "ETC2_RGBA", 0x9278, 0x9279, GlRgba, 4, 4, 16 },
    { "EAC_R11", 0x9270, 0, GlRed, 4, 4, 8 },
    { "EAC_R11_SNORM", 0x9271, 0, GlRed, 4, 4, 8 },
    { "EAC_RG11", 0x9272, 0, GlRg, 4, 4, 16 },
    { "EAC_RG11_SNORM", 0x9273, 0, GlRg, 4, 4, 16 },
    { "ASTC_4x4", 0x93B0, 0x93D0, GlRgba, 4, 4, 16 },
    { "ASTC_5x4", 0x93B1, 0x93D1, GlRgba, 5, 4, 16 },
    { "ASTC_5x5", 0x93B2, 0x93D2, GlRgba, 5, 5, 16 },
    { "ASTC_6x5", 0x93B3, 0x93D3, GlRgba, 6, 5, 16 },
    { "ASTC_6x6", 0x93B4, 0x93D4, GlRgba, 6, 6, 16 },
    { "ASTC_8x5", 0x93B5, 0x93D5, GlRgba, 8, 5, 16 },
    { "ASTC_8x6", 0x93B6, 0x93D6, GlRgba, 8, 6, 16 },
    { "ASTC_8x8", 0x93B7, 0x93D7, GlRgba, 8, 8, 16 },
    { "ASTC_10x5", 0x93B8, 0x93D8, GlRgba, 10, 5, 16 },
    { "ASTC_10x6", 0x93B9, 0x93D9, GlRgba, 10, 6, 16 },
    { "ASTC_10x8", 0x93BA, 0x93DA, GlRgba, 10, 8, 16 },
    { "ASTC_10x10", 0x93BB, 0x93DB, GlRgba, 10, 10, 16 },
    { "ASTC_12x10", 0x93BC, 0x93DC, GlRgba, 12, 10, 16 },
    { "ASTC_12x12", 0x93BD, 0x93DD, GlRgba, 12, 12, 16 }
};

/*-------------------------------------------------------------------------*/

/** What the file says, apart from its pixels. A struct as plain data that the reader fills field by field, as SKtx2Info of the KTX2 reader */
struct SKtx1Info
{
    bool isBigEndian;
    UInt32 width;
    UInt32 height;
    UInt32 levelCount;
    bool isBlockCompressed;
    CBlockCompression::TFormat blockFormat;
    const SKtx1WriteFormat* pluginFormat;   /**< a format whose decoder is an image compressor (ASTC), NULL for the others */
    UInt32 bytesPerPixel;           /**< of the uncompressed formats */
    bool hasAlpha;
    bool isSwapped;                 /**< the uncompressed bytes are blue, green, red */
    bool isSrgb;
    bool isBottomUp;
    UInt64 dataOffset;              /**< where the level data starts, counted from the start of the file */
    CORE::CValueList metaData;
};

/*-------------------------------------------------------------------------*/

inline UInt32
ReadUInt32( const UInt8* data, bool isBigEndian )
{
    if ( isBigEndian )
        return ( (UInt32) data[ 0 ] << 24 ) | ( (UInt32) data[ 1 ] << 16 ) | ( (UInt32) data[ 2 ] << 8 ) | (UInt32) data[ 3 ];
    return ( (UInt32) data[ 3 ] << 24 ) | ( (UInt32) data[ 2 ] << 16 ) | ( (UInt32) data[ 1 ] << 8 ) | (UInt32) data[ 0 ];
}

/*-------------------------------------------------------------------------*/

/** The ASTC format with the internal format, linear or sRGB; NULL when it is none */
const SKtx1WriteFormat*
FindAstcFormat( UInt32 glInternalFormat, bool& isSrgb )
{GUCEF_TRACE;

    const UInt32 formatCount = (UInt32) ( sizeof( Ktx1WriteFormats ) / sizeof( Ktx1WriteFormats[ 0 ] ) );
    for ( UInt32 i=0; i<formatCount; ++i )
    {
        const SKtx1WriteFormat& format = Ktx1WriteFormats[ i ];
        if ( 0 != strncmp( format.name, "ASTC_", 5 ) )
            continue;
        if ( format.linearFormat == glInternalFormat || format.srgbFormat == glInternalFormat )
        {
            isSrgb = format.srgbFormat == glInternalFormat;
            return &format;
        }
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The bytes of a level of an ASTC format */
UInt64
GetAstcLevelSize( const SKtx1WriteFormat& format, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    const UInt64 across = ( (UInt64) width + format.blockWidth - 1 ) / format.blockWidth;
    const UInt64 down = ( (UInt64) height + format.blockHeight - 1 ) / format.blockHeight;
    return across * down * format.blockSize;
}

/*-------------------------------------------------------------------------*/

/** Decodes an ASTC level with the image compressor that has the format */
bool
DecodeAstcLevel( const SKtx1Info& info, const CORE::CDynamicBuffer& blocks, UInt32 width, UInt32 height, TPixelMapPtr& pixels, CString& problem )
{GUCEF_TRACE;

    const CString format( info.pluginFormat->name );
    CImageCompressor* decoder = CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( format );
    if ( GUCEF_NULL == decoder )
    {
        problem = "no image compressor is registered that decodes " + format;
        return false;
    }
    if ( !decoder->Decompress( format, info.isSrgb ? COLOURSPACE_SRGB : COLOURSPACE_LINEAR, blocks.GetConstBufferPtr(), blocks.GetDataSize(), width, height, pixels ) )
    {
        problem = "the image compressor " + decoder->GetName() + " cannot decode the blocks of " + format;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Takes in one entry of the key/value data: the orientation, or a meta-data value when it is text */
bool
ReadKeyValue( const UInt8* data, UInt32 size, SKtx1Info& info, CString& problem )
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

    // a text value ends with a zero byte, which some writers leave out
    UInt32 textSize = valueSize;
    if ( textSize > 0 && 0 == value[ textSize - 1 ] )
        --textSize;
    const bool isText = textSize == valueSize || textSize + 1 == valueSize;
    CString text;
    const bool isValidText = isText && 0 == memchr( value, 0, textSize ) && CORE::CUtf8String::IsValidUtf8( reinterpret_cast< const char* >( value ), textSize );
    if ( isValidText && textSize > 0 )
        text.Set( reinterpret_cast< const char* >( value ), textSize );

    if ( key == OrientationKey && isValidText && text.Length() >= 3 )
    {
        // "S=r,T=d": the T part is the vertical direction
        const CString::StringVector parts = text.ParseElements( ',', false );
        for ( UInt32 i=0; i<parts.size(); ++i )
            if ( parts[ i ].Equals( "T=u", false ) )
                info.isBottomUp = true;
    }
    if ( isValidText )
        info.metaData.Set( CKtx1ImageCodec::MetaDataKeyPrefix + key, CORE::CVariant( text ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the header and the key/value data. False with the reason in 'problem' */
bool
ReadKtx1Info( CORE::CIOAccess& input, UInt64 fileStart, SKtx1Info& info, CString& problem )
{GUCEF_TRACE;

    const UInt64 inputSize = input.GetSize();
    const UInt64 fileSize = inputSize > fileStart ? inputSize - fileStart : 0;

    UInt8 header[ Ktx1HeaderSize ];
    if ( 0 != input.Setpos( fileStart ) || 1 != input.Read( header, Ktx1HeaderSize, 1 ) )
    {
        problem = "the input is too short to be a KTX file";
        return false;
    }
    if ( 0 != memcmp( header, Ktx1Identifier, sizeof( Ktx1Identifier ) ) )
    {
        problem = "the input is not a KTX 1.1 file";
        return false;
    }
    const UInt32 endianness = ReadUInt32( header + 12, false );
    if ( Ktx1EndiannessLittle == endianness )
        info.isBigEndian = false;
    else
    if ( Ktx1EndiannessBig == endianness )
        info.isBigEndian = true;
    else
    {
        problem = "the endianness field of the file has the value " + CORE::UInt32ToString( endianness );
        return false;
    }
    const bool isBigEndian = info.isBigEndian;
    const UInt32 glType = ReadUInt32( header + 16, isBigEndian );
    const UInt32 glFormat = ReadUInt32( header + 24, isBigEndian );
    const UInt32 glInternalFormat = ReadUInt32( header + 28, isBigEndian );
    info.width = ReadUInt32( header + 36, isBigEndian );
    info.height = ReadUInt32( header + 40, isBigEndian );
    const UInt32 depth = ReadUInt32( header + 44, isBigEndian );
    const UInt32 arrayElements = ReadUInt32( header + 48, isBigEndian );
    const UInt32 faces = ReadUInt32( header + 52, isBigEndian );
    const UInt32 mipLevels = ReadUInt32( header + 56, isBigEndian );
    const UInt32 keyValueSize = ReadUInt32( header + 60, isBigEndian );

    if ( 0 == info.height )
    {
        problem = "one dimensional textures are not read";
        return false;
    }
    if ( depth > 1 )
    {
        problem = "three dimensional textures are not read";
        return false;
    }
    if ( arrayElements > 1 )
    {
        problem = "texture arrays are not read, the file has " + CORE::UInt32ToString( arrayElements ) + " elements";
        return false;
    }
    if ( faces > 1 )
    {
        problem = "cubemaps are not read, the file has " + CORE::UInt32ToString( faces ) + " faces";
        return false;
    }

    info.isBlockCompressed = false;
    info.blockFormat = CBlockCompression::FORMAT_UNKNOWN;
    info.pluginFormat = GUCEF_NULL;
    info.isSrgb = false;
    info.hasAlpha = true;
    info.isSwapped = false;
    info.bytesPerPixel = 0;
    if ( 0 == glType && 0 == glFormat )
    {
        const UInt32 formatCount = (UInt32) ( sizeof( Ktx1BlockFormats ) / sizeof( Ktx1BlockFormats[ 0 ] ) );
        UInt32 i = 0;
        while ( i < formatCount && Ktx1BlockFormats[ i ].glInternalFormat != glInternalFormat )
            ++i;
        info.isBlockCompressed = true;
        if ( i < formatCount )
        {
            info.blockFormat = Ktx1BlockFormats[ i ].format;
            info.isSrgb = Ktx1BlockFormats[ i ].isSrgb;
        }
        else
        {
            info.pluginFormat = FindAstcFormat( glInternalFormat, info.isSrgb );
            if ( GUCEF_NULL == info.pluginFormat )
            {
                problem = "the compressed format " + CORE::UInt32ToString( glInternalFormat ) + " is not read";
                return false;
            }
        }
    }
    else
    {
        if ( GlUnsignedByte != glType )
        {
            problem = "the pixel type " + CORE::UInt32ToString( glType ) + " is not read, only 8 bit unsigned channels are";
            return false;
        }
        switch ( glFormat )
        {
            case GlRgba : info.bytesPerPixel = 4; break;
            case GlBgra : info.bytesPerPixel = 4; info.isSwapped = true; break;
            case GlRgb : info.bytesPerPixel = 3; info.hasAlpha = false; break;
            case GlBgr : info.bytesPerPixel = 3; info.hasAlpha = false; info.isSwapped = true; break;
            default :
            {
                problem = "the pixel format " + CORE::UInt32ToString( glFormat ) + " is not read, only RGBA, BGRA, RGB and BGR are";
                return false;
            }
        }
        // the sRGB internal formats of the 8 bit pictures
        info.isSrgb = 0x8C43 == glInternalFormat || 0x8C41 == glInternalFormat;
    }

    info.levelCount = 0 == mipLevels ? 1 : mipLevels;
    if ( !CTextureContainerSource::CheckChain( info.width, info.height, info.levelCount, problem ) )
        return false;

    if ( keyValueSize > MaxKeyValueDataSize || Ktx1HeaderSize + (UInt64) keyValueSize > fileSize )
    {
        problem = "the key/value data is larger than the file";
        return false;
    }
    info.isBottomUp = false;
    if ( keyValueSize > 0 )
    {
        CORE::CDynamicBuffer kvd;
        kvd.SetDataSize( keyValueSize );
        if ( 1 != input.Read( kvd.GetBufferPtr(), keyValueSize, 1 ) )
        {
            problem = "the key/value data is incomplete";
            return false;
        }
        const UInt8* data = static_cast< const UInt8* >( kvd.GetConstBufferPtr() );
        UInt32 position = 0;
        while ( keyValueSize - position >= 4 )
        {
            const UInt32 entrySize = ReadUInt32( data + position, isBigEndian );
            position += 4;
            if ( 0 == entrySize || entrySize > keyValueSize - position )
            {
                problem = "an entry of the key/value data is larger than the data";
                return false;
            }
            if ( !ReadKeyValue( data + position, entrySize, info, problem ) )
                return false;
            position += entrySize;
            const UInt32 padding = ( 4 - ( entrySize & 3 ) ) & 3;
            position += padding > keyValueSize - position ? keyValueSize - position : padding;
        }
    }
    info.dataOffset = Ktx1HeaderSize + (UInt64) keyValueSize;
    info.metaData.Set( CTextureContainerSource::ColourSpaceKey, CORE::CVariant( ToString( info.isSrgb ? COLOURSPACE_SRGB : COLOURSPACE_LINEAR ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The bytes a level of an uncompressed format takes, with the rows padded to 4 bytes */
UInt64
GetUncompressedLevelSize( const SKtx1Info& info, UInt32 width, UInt32 height )
{
    const UInt64 rowSize = ( (UInt64) width * info.bytesPerPixel + 3 ) & ~(UInt64) 3;
    return rowSize * height;
}

/*-------------------------------------------------------------------------*/

/**
 *  Writes the identifier, the header and the key/value data with the orientation. 'glType' and 'glFormat' are 0 for the
 *  block compressed formats. Every level that follows is its byte length, a multiple of 4, and its bytes
 */
bool
WriteKtx1Head( CORE::CIOAccess& output ,
               UInt32 glType           ,
               UInt32 glFormat         ,
               UInt32 glInternalFormat ,
               UInt32 glBaseFormat     ,
               UInt32 width            ,
               UInt32 height           ,
               UInt32 levelCount       )
{GUCEF_TRACE;

    static const char orientationValue[] = "S=r,T=d";
    const UInt32 keySize = (UInt32) strlen( OrientationKey ) + 1;
    const UInt32 entrySize = keySize + (UInt32) sizeof( orientationValue );
    const UInt32 padding = ( 4 - ( entrySize & 3 ) ) & 3;
    const UInt8 zero[ 4 ] = { 0, 0, 0, 0 };

    CORE::CDynamicBuffer head;
    CORE::CBinaryWireWriter writer( head );
    writer.WriteBytes( Ktx1Identifier, sizeof( Ktx1Identifier ) );
    writer.WriteFixed32( Ktx1EndiannessLittle );
    writer.WriteFixed32( glType );
    writer.WriteFixed32( 1 );                       // type size
    writer.WriteFixed32( glFormat );
    writer.WriteFixed32( glInternalFormat );
    writer.WriteFixed32( glBaseFormat );
    writer.WriteFixed32( width );
    writer.WriteFixed32( height );
    writer.WriteFixed32( 0 );                       // depth
    writer.WriteFixed32( 0 );                       // array elements
    writer.WriteFixed32( 1 );                       // faces
    writer.WriteFixed32( levelCount );
    writer.WriteFixed32( 4 + entrySize + padding );
    writer.WriteFixed32( entrySize );
    writer.WriteBytes( OrientationKey, keySize );
    writer.WriteBytes( orientationValue, (UInt32) sizeof( orientationValue ) );
    writer.WriteBytes( zero, padding );
    return !writer.HasFailed() && 1 == output.Write( head.GetConstBufferPtr(), head.GetDataSize(), 1 );
}

/*-------------------------------------------------------------------------*/

/** Writes the byte length of a level and its bytes, 'size' being a multiple of 4 */
bool
WriteKtx1Level( CORE::CIOAccess& output, const void* data, UInt32 size )
{GUCEF_TRACE;

    const UInt8 sizeBytes[ 4 ] = { (UInt8) size, (UInt8) ( size >> 8 ), (UInt8) ( size >> 16 ), (UInt8) ( size >> 24 ) };
    return 1 == output.Write( sizeBytes, 4, 1 ) && 1 == output.Write( data, size, 1 );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CKtx1ImageCodec::CKtx1ImageCodec( void )
    : CIImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx1ImageCodec::CKtx1ImageCodec( const CKtx1ImageCodec& src )
    : CIImageCodec( src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx1ImageCodec::~CKtx1ImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKtx1ImageCodec&
CKtx1ImageCodec::operator=( const CKtx1ImageCodec& src )
{GUCEF_TRACE;

    if ( &src != this )
        CIImageCodec::operator=( src );
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Write( CTextureContainerSource& source ,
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
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: A KTX 1.1 file holds one picture: the first of the " << source.GetFrameCount() << " frames is written" );
    }

    const UInt32 levelCount = source.GetLevelCount();
    if ( !WriteKtx1Head( output, GlUnsignedByte, GlRgba, COLOURSPACE_SRGB == colourSpace ? GlSrgb8Alpha8 : GlRgba8, GlRgba,
                         source.GetWidth( 0 ), source.GetHeight( 0 ), levelCount ) )
    {
        problem = "the header cannot be written to the output";
        return false;
    }

    // rows of 4 byte pixels need no padding
    CORE::CDynamicBuffer scratch;
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        const UInt8* pixels = GUCEF_NULL;
        if ( !source.GetLevel( level, scratch, pixels, problem ) )
            return false;
        if ( !WriteKtx1Level( output, pixels, source.GetLevelSize( level ) ) )
        {
            problem = "level " + CORE::UInt32ToString( level ) + " cannot be written to the output";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::WriteBlockLevels( const CString& format            ,
                                   UInt32 width                     ,
                                   UInt32 height                    ,
                                   const TLevelBufferVector& levels ,
                                   CORE::CIOAccess& output          ,
                                   const CORE::CValueList& params   )
{GUCEF_TRACE;

    const UInt32 formatCount = (UInt32) ( sizeof( Ktx1WriteFormats ) / sizeof( Ktx1WriteFormats[ 0 ] ) );
    UInt32 formatIndex = 0;
    while ( formatIndex < formatCount && !( format == Ktx1WriteFormats[ formatIndex ].name ) )
        ++formatIndex;
    if ( formatIndex >= formatCount )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: \"" << format << "\" is not a block format that is written" );
        return false;
    }
    const SKtx1WriteFormat& blockFormat = Ktx1WriteFormats[ formatIndex ];

    TColourSpace colourSpace = 0 != blockFormat.srgbFormat ? COLOURSPACE_SRGB : COLOURSPACE_LINEAR;
    CORE::CVariant value;
    if ( params.TryGetValue( CTextureContainerSource::ColourSpaceKey, value ) && !FromString( value.AsString(), colourSpace ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: \"" << value.AsString() << "\" is not a colour space, it is \"srgb\" or \"linear\"" );
        return false;
    }
    if ( COLOURSPACE_SRGB == colourSpace && 0 == blockFormat.srgbFormat )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The format " << format << " has no sRGB internal format" );
        return false;
    }

    const UInt32 levelCount = (UInt32) levels.size();
    CString problem;
    if ( !CTextureContainerSource::CheckChain( width, height, levelCount, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: " << problem );
        return false;
    }
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        const UInt64 columns = ( CTextureContainerSource::GetLevelSide( width, level ) + blockFormat.blockWidth - 1 ) / blockFormat.blockWidth;
        const UInt64 rows = ( CTextureContainerSource::GetLevelSide( height, level ) + blockFormat.blockHeight - 1 ) / blockFormat.blockHeight;
        const UInt64 expected = columns * rows * blockFormat.blockSize;
        if ( GUCEF_NULL == levels[ level ] || levels[ level ]->GetDataSize() != expected )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: Level " << level << " of format " << format << " has to hold " << expected << " bytes" );
            return false;
        }
    }

    bool isWritten = WriteKtx1Head( output, 0, 0, COLOURSPACE_SRGB == colourSpace ? blockFormat.srgbFormat : blockFormat.linearFormat,
                                    blockFormat.baseFormat, width, height, levelCount );
    for ( UInt32 level=0; isWritten && level<levelCount; ++level )
        isWritten = WriteKtx1Level( output, levels[ level ]->GetConstBufferPtr(), levels[ level ]->GetDataSize() );
    if ( !isWritten )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The file cannot be written to the output" );
    }
    return isWritten;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput )
{GUCEF_TRACE;

    return Encode( inputImage, encodedOutput, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Encode( const CImage& inputImage       ,
                         CORE::CIOAccess& encodedOutput ,
                         const CORE::CValueList& params )
{GUCEF_TRACE;

    CTextureContainerSource source;
    CString problem;
    if ( source.Attach( inputImage, problem ) && Write( source, encodedOutput, params, problem ) )
        return true;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The image cannot be encoded: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Decode( CORE::CIOAccess& encodedInput ,
                         CImage& outputImage           )
{GUCEF_TRACE;

    const UInt64 fileStart = encodedInput.Tell();
    SKtx1Info info;
    CString problem;
    if ( !ReadKtx1Info( encodedInput, fileStart, info, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: " << problem );
        return false;
    }

    const UInt64 inputSize = encodedInput.GetSize();
    const UInt64 fileSize = inputSize > fileStart ? inputSize - fileStart : 0;
    UInt64 position = info.dataOffset;
    CImage::TMipMapList levels;
    CORE::CDynamicBuffer levelData;
    for ( UInt32 level=0; level<info.levelCount; ++level )
    {
        const UInt32 width = CTextureContainerSource::GetLevelSide( info.width, level );
        const UInt32 height = CTextureContainerSource::GetLevelSide( info.height, level );

        UInt8 sizeBytes[ 4 ];
        if ( 0 != encodedInput.Setpos( fileStart + position ) || 1 != encodedInput.Read( sizeBytes, 4, 1 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The file is truncated before level " << level );
            return false;
        }
        const UInt64 imageSize = ReadUInt32( sizeBytes, info.isBigEndian );
        position += 4;
        const UInt64 expected = GUCEF_NULL != info.pluginFormat ? GetAstcLevelSize( *info.pluginFormat, width, height )
                              : info.isBlockCompressed ? CBlockCompression::GetLevelSize( info.blockFormat, width, height ) : GetUncompressedLevelSize( info, width, height );
        if ( imageSize != expected )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The byte length of level " << level << " disagrees with its size" );
            return false;
        }
        if ( position > fileSize || imageSize > fileSize - position )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The file is truncated in level " << level );
            return false;
        }
        levelData.SetDataSize( (UInt32) imageSize );
        if ( 0 != encodedInput.Setpos( fileStart + position ) || 1 != encodedInput.Read( levelData.GetBufferPtr(), (UInt32) imageSize, 1 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The file is truncated in level " << level );
            return false;
        }
        position += ( imageSize + 3 ) & ~(UInt64) 3;

        TPixelMapPtr pixels;
        if ( GUCEF_NULL != info.pluginFormat )
        {
            if ( !DecodeAstcLevel( info, levelData, width, height, pixels, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: Level " << level << ": " << problem );
                return false;
            }
        }
        else
        if ( info.isBlockCompressed )
        {
            if ( !CBlockCompression::DecodeLevel( info.blockFormat, levelData.GetConstBufferPtr(), levelData.GetDataSize(), width, height, pixels, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: Level " << level << ": " << problem );
                return false;
            }
        }
        else
        {
            pixels = TPixelMapPtr( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, info.isSwapped ? PSF_BGRA : PSF_RGBA, DATATYPE_UINT8 ) );
            const UInt8* source = static_cast< const UInt8* >( levelData.GetConstBufferPtr() );
            UInt8* destination = static_cast< UInt8* >( pixels->GetDataPtr() );
            const UInt64 rowSize = ( (UInt64) width * info.bytesPerPixel + 3 ) & ~(UInt64) 3;
            for ( UInt32 y=0; y<height; ++y )
            {
                const UInt8* row = source + y * rowSize;
                for ( UInt32 x=0; x<width; ++x )
                {
                    UInt8* texel = destination + ( (UInt64) y * width + x ) * 4;
                    memcpy( texel, row + x * info.bytesPerPixel, info.bytesPerPixel );
                    if ( 3 == info.bytesPerPixel )
                        texel[ 3 ] = 255;
                }
            }
        }
        if ( info.isBottomUp )
            pixels->FlipVertical();
        levels.push_back( pixels );
    }
    // the input is left behind the file, as a reader that goes through it in order would
    encodedInput.Setpos( fileStart + position );

    outputImage.Clear();
    outputImage.AddFrame( levels );
    outputImage.GetMetaData() = info.metaData;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                 CORE::CValueList& metaData    )
{GUCEF_TRACE;

    metaData.Clear();
    SKtx1Info info;
    CString problem;
    if ( !ReadKtx1Info( encodedInput, encodedInput.Tell(), info, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: " << problem );
        return false;
    }
    metaData = info.metaData;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Encode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    return Encode( source, dest, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Decode( CORE::CIOAccess& source ,
                         CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    CImage image;
    return Decode( source, image ) && CIMGCodec::SerializeImage( image, dest );
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Encode( CORE::CIOAccess& source          ,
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

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Ktx1ImageCodec: The image cannot be encoded: " << problem );
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, problem.C_String() );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CKtx1ImageCodec::Decode( CORE::CIOAccess& source          ,
                         CORE::CIOAccess& dest            ,
                         const CORE::CValueList& params   )
{GUCEF_TRACE;

    if ( Decode( source, dest ) )
    {
        SetLastStatus( CORE::GUCEF_CODEC_STATUS_OK );
        return true;
    }
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, "The input cannot be read as KTX" );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CKtx1ImageCodec::GetCapabilities( void ) const
{GUCEF_TRACE;

    return GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC | GUCEF_CODEC_CAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

UInt32
CKtx1ImageCodec::GetImageCapabilities( void ) const
{GUCEF_TRACE;

    return IMAGECAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CKtx1ImageCodec::GetType( void ) const
{GUCEF_TRACE;

    return CodecTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CKtx1ImageCodec::GetFamilyName( void ) const
{GUCEF_TRACE;

    return CodecFamilyName;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CKtx1ImageCodec::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CKtx1ImageCodec( *this );
}

/*-------------------------------------------------------------------------*/

const CString&
CKtx1ImageCodec::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::IMAGE::CKtx1ImageCodec";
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
