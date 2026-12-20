/*
 *  imgcompresspluginASTCENC: Image compressor "astcenc": ASTC 4x4 to 12x12 with the Arm ASTC encoder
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "astcenc.h"

#include "imgcompresspluginASTCENC_CAstcImageCompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINASTCENC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes of an ASTC block, whatever its size in pixels */
const UInt32 AstcBlockSize = 16;

/** Table set up with aggregate initialisation */
struct SAstcFormat
{
    const char* name;
    UInt32 blockWidth;
    UInt32 blockHeight;
};
typedef struct SAstcFormat TAstcFormat;

const TAstcFormat AstcFormats[] =
{
    { "ASTC_4x4", 4, 4 }     , { "ASTC_5x4", 5, 4 }     , { "ASTC_5x5", 5, 5 }   , { "ASTC_6x5", 6, 5 }   , { "ASTC_6x6", 6, 6 }     ,
    { "ASTC_8x5", 8, 5 }     , { "ASTC_8x6", 8, 6 }     , { "ASTC_8x8", 8, 8 }   , { "ASTC_10x5", 10, 5 } , { "ASTC_10x6", 10, 6 }   ,
    { "ASTC_10x8", 10, 8 }   , { "ASTC_10x10", 10, 10 } , { "ASTC_12x10", 12, 10 } , { "ASTC_12x12", 12, 12 }
};
/** Follows the name of a block size for the high dynamic range profile */
const char* const HdrSuffix = "_HDR";

const UInt32 AstcFormatCount = sizeof( AstcFormats ) / sizeof( AstcFormats[ 0 ] );

const astcenc_swizzle RgbaSwizzle = { ASTCENC_SWZ_R, ASTCENC_SWZ_G, ASTCENC_SWZ_B, ASTCENC_SWZ_A };

/*-------------------------------------------------------------------------*/

/** The block size of a format name and whether it is that of the high dynamic range profile; NULL for another name */
const TAstcFormat*
FindAstcFormat( const CORE::CString& name, bool& isHdr )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<AstcFormatCount; ++i )
    {
        const CORE::CString ldrName( AstcFormats[ i ].name );
        isHdr = name == ldrName + HdrSuffix;
        if ( isHdr || name == ldrName )
            return &AstcFormats[ i ];
    }
    isHdr = false;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** A context for one thread, NULL with a message in the log when there is none */
astcenc_context*
CreateContext( const TAstcFormat& format, bool isHdr, IMAGE::TColourSpace colourSpace, float quality, unsigned int flags )
{GUCEF_TRACE;

    astcenc_config config;
    const astcenc_profile profile = isHdr ? ASTCENC_PRF_HDR_RGB_LDR_A : IMAGE::COLOURSPACE_SRGB == colourSpace ? ASTCENC_PRF_LDR_SRGB : ASTCENC_PRF_LDR;
    astcenc_context* context = GUCEF_NULL;
    astcenc_error status = astcenc_config_init( profile, format.blockWidth, format.blockHeight, 1, quality, flags, &config );
    if ( ASTCENC_SUCCESS == status )
        status = astcenc_context_alloc( &config, 1, &context, GUCEF_NULL );
    if ( ASTCENC_SUCCESS != status )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AstcImageCompressor: No context for " << format.name << ": " << astcenc_get_error_string( status ) );
        return GUCEF_NULL;
    }
    return context;
}

/*-------------------------------------------------------------------------*/

/** Encodes a row as a picture of its own; deletes the context with itself */
class CAstcRowEncoder : public IMAGE::CBlockRowEncoder
{
    public:

    CAstcRowEncoder( astcenc_context* context, const TAstcFormat& format, bool isHdr )
        : IMAGE::CBlockRowEncoder()
        , m_context( context )
        , m_format( format )
        , m_isHdr( isHdr )
    {GUCEF_TRACE;

    }

    virtual ~CAstcRowEncoder()
    {GUCEF_TRACE;

        astcenc_context_free( m_context );
    }

    virtual UInt32 GetBlockWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_format.blockWidth; }

    virtual UInt32 GetBlockHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_format.blockHeight; }

    virtual UInt32 GetBlockSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return AstcBlockSize; }

    virtual bool IsHighDynamicRange( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_isHdr; }

    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the encoder only reads the pixels, its interface has no const
        void* slice = const_cast< void* >( pixels );
        astcenc_image image;
        image.dim_x = blockCount * m_format.blockWidth;
        image.dim_y = m_format.blockHeight;
        image.dim_z = 1;
        image.data_type = m_isHdr ? ASTCENC_TYPE_F32 : ASTCENC_TYPE_U8;
        image.data = &slice;
        astcenc_error status = astcenc_compress_image( m_context, &image, &RgbaSwizzle, blocks, (size_t) blockCount * AstcBlockSize, 0 );
        if ( ASTCENC_SUCCESS == status )
            status = astcenc_compress_reset( m_context );
        if ( ASTCENC_SUCCESS != status )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AstcImageCompressor: Compressing to " << m_format.name << " failed: " << astcenc_get_error_string( status ) );
            return false;
        }
        return true;
    }

    private:

    CAstcRowEncoder( const CAstcRowEncoder& src );
    CAstcRowEncoder& operator=( const CAstcRowEncoder& src );

    private:

    astcenc_context* m_context;
    const TAstcFormat& m_format;
    bool m_isHdr;
};

/*-------------------------------------------------------------------------*/

/** Decodes a level to RGBA pixels, with floats for the high dynamic range profile and 8 bits per channel for the others */
bool
DecodePixels( const TAstcFormat& format, bool isHdr, IMAGE::TColourSpace colourSpace, const void* blocks, UInt32 blocksSize, UInt32 width, UInt32 height, void* pixels )
{GUCEF_TRACE;

    if ( GUCEF_NULL == blocks || GUCEF_NULL == pixels || 0 == width || 0 == height )
        return false;
    const UInt64 blocksAcross = ( (UInt64) width + format.blockWidth - 1 ) / format.blockWidth;
    const UInt64 blocksDown = ( (UInt64) height + format.blockHeight - 1 ) / format.blockHeight;
    if ( blocksAcross * blocksDown > blocksSize / AstcBlockSize )
        return false;

    astcenc_context* context = CreateContext( format, isHdr, colourSpace, ASTCENC_PRE_FASTEST, ASTCENC_FLG_DECOMPRESS_ONLY );
    if ( GUCEF_NULL == context )
        return false;
    void* slice = pixels;
    astcenc_image image;
    image.dim_x = width;
    image.dim_y = height;
    image.dim_z = 1;
    image.data_type = isHdr ? ASTCENC_TYPE_F32 : ASTCENC_TYPE_U8;
    image.data = &slice;
    const astcenc_error status = astcenc_decompress_image( context, static_cast< const uint8_t* >( blocks ), (size_t) ( blocksAcross * blocksDown * AstcBlockSize ), &image, &RgbaSwizzle, 0 );
    astcenc_context_free( context );
    return ASTCENC_SUCCESS == status;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAstcImageCompressor::CAstcImageCompressor( void )
    : IMAGE::CBlockImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAstcImageCompressor::~CAstcImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAstcImageCompressor::GetName( void ) const
{GUCEF_TRACE;

    return "astcenc";
}

/*-------------------------------------------------------------------------*/

CAstcImageCompressor::TFormatVector
CAstcImageCompressor::GetFormats( void ) const
{GUCEF_TRACE;

    TFormatVector formats;
    for ( UInt32 i=0; i<AstcFormatCount; ++i )
        formats.push_back( AstcFormats[ i ].name );
    for ( UInt32 i=0; i<AstcFormatCount; ++i )
        formats.push_back( CORE::CString( AstcFormats[ i ].name ) + HdrSuffix );
    return formats;
}

/*-------------------------------------------------------------------------*/

IMAGE::CBlockRowEncoder*
CAstcImageCompressor::CreateRowEncoder( const CORE::CString& format      ,
                                        Float32 quality                  ,
                                        IMAGE::TColourSpace colourSpace  ) const
{GUCEF_TRACE;

    bool isHdr = false;
    const TAstcFormat* astcFormat = FindAstcFormat( format, isHdr );
    if ( GUCEF_NULL == astcFormat )
        return GUCEF_NULL;
    astcenc_context* context = CreateContext( *astcFormat, isHdr, colourSpace, quality * ASTCENC_PRE_EXHAUSTIVE, ASTCENC_FLG_SELF_DECOMPRESS_ONLY );
    if ( GUCEF_NULL == context )
        return GUCEF_NULL;
    return GUCEF_NEW CAstcRowEncoder( context, *astcFormat, isHdr );
}

/*-------------------------------------------------------------------------*/

bool
CAstcImageCompressor::Decompress( const CORE::CString& format      ,
                                  IMAGE::TColourSpace colourSpace  ,
                                  const void* blocks               ,
                                  UInt64 blocksSize                ,
                                  UInt32 width                     ,
                                  UInt32 height                    ,
                                  IMAGE::TPixelMapPtr& level       )
{GUCEF_TRACE;

    // a level without its blocks gets no memory: the smallest format has 16 bytes for 144 pixels
    if ( 0 == width || 0 == height || GUCEF_NULL == blocks || blocksSize > GUCEF_UINT32MAX || (UInt64) width * height > blocksSize * 9 )
        return false;
    bool isHdr = false;
    const TAstcFormat* astcFormat = FindAstcFormat( format, isHdr );
    if ( GUCEF_NULL == astcFormat )
        return false;
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, isHdr ? (TBuildinDataType) GUCEF_DATATYPE_FLOAT32 : DATATYPE_UINT8 ) );
    if ( !DecodePixels( *astcFormat, isHdr, colourSpace, blocks, (UInt32) blocksSize, width, height, pixels->GetDataPtr() ) )
        return false;
    level = pixels;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAstcImageCompressor::DecompressLevel( const CORE::CString& format      ,
                                       IMAGE::TColourSpace colourSpace  ,
                                       const void* blocks               ,
                                       UInt32 blocksSize                ,
                                       UInt32 width                     ,
                                       UInt32 height                    ,
                                       UInt8* pixels                    )
{GUCEF_TRACE;

    bool isHdr = false;
    const TAstcFormat* astcFormat = FindAstcFormat( format, isHdr );
    if ( GUCEF_NULL == astcFormat || isHdr )
        return false;
    return DecodePixels( *astcFormat, false, colourSpace, blocks, blocksSize, width, height, pixels );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINASTCENC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
