/*
 *  imgcompresspluginBC7ENC: Image compressor "bc7enc": BC7 with bc7enc, BC6H with the encoder of gucefIMAGE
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

#include "bc7enc.h"

#ifndef GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#include "gucefIMAGE_CBc6hBlockEncoder.h"
#define GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#endif /* GUCEF_IMAGE_CBC6HBLOCKENCODER_H ? */

#include "imgcompresspluginBC7ENC_CBc7encImageCompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINBC7ENC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Encodes the blocks of a row one by one */
class CBc7encRowEncoder : public IMAGE::CBlockRowEncoder
{
    public:

    CBc7encRowEncoder( Float32 quality, IMAGE::TColourSpace colourSpace )
        : IMAGE::CBlockRowEncoder()
        , m_params()
    {GUCEF_TRACE;

        bc7enc_compress_block_params_init( &m_params );
        if ( IMAGE::COLOURSPACE_SRGB == colourSpace )
            bc7enc_compress_block_params_init_perceptual_weights( &m_params );
        else
            bc7enc_compress_block_params_init_linear_weights( &m_params );
        m_params.m_max_partitions = (uint32_t) ( quality * BC7ENC_MAX_PARTITIONS + 0.5f );
        m_params.m_uber_level = (uint32_t) ( quality * BC7ENC_MAX_UBER_LEVEL + 0.5f );
    }

    virtual ~CBc7encRowEncoder()
    {GUCEF_TRACE;

    }

    virtual UInt32 GetBlockWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return BC7ENC_BLOCK_SIZE; }

    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt8* source = static_cast< const UInt8* >( pixels );
        UInt8 texels[ 64 ];
        for ( UInt32 i=0; i<blockCount; ++i )
        {
            for ( UInt32 y=0; y<4; ++y )
                memcpy( texels + y * 16, source + ( (size_t) y * blockCount + i ) * 16, 16 );
            // the result tells whether the block has alpha, there is no failure
            bc7enc_compress_block( blocks + (size_t) i * BC7ENC_BLOCK_SIZE, texels, &m_params );
        }
        return true;
    }

    private:

    bc7enc_compress_block_params m_params;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBc7encImageCompressor::CBc7encImageCompressor( void )
    : IMAGE::CBlockImageCompressor()
{GUCEF_TRACE;

    // fills the global tables of the encoder, which are only read from there on
    bc7enc_compress_block_init();
}

/*-------------------------------------------------------------------------*/

CBc7encImageCompressor::~CBc7encImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBc7encImageCompressor::GetName( void ) const
{GUCEF_TRACE;

    return "bc7enc";
}

/*-------------------------------------------------------------------------*/

CBc7encImageCompressor::TFormatVector
CBc7encImageCompressor::GetFormats( void ) const
{GUCEF_TRACE;

    TFormatVector formats;
    formats.push_back( "BC7" );
    formats.push_back( "BC6H" );
    return formats;
}

/*-------------------------------------------------------------------------*/

IMAGE::CBlockRowEncoder*
CBc7encImageCompressor::CreateRowEncoder( const CORE::CString& format      ,
                                          Float32 quality                  ,
                                          IMAGE::TColourSpace colourSpace  ) const
{GUCEF_TRACE;

    if ( "BC7" == format )
        return GUCEF_NEW CBc7encRowEncoder( quality, colourSpace );
    if ( "BC6H" == format )
        return GUCEF_NEW IMAGE::CBc6hBlockEncoder( quality );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINBC7ENC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
