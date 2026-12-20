/*
 *  imgcompresspluginETCPAK: Image compressor "etcpak": ETC2 and EAC with etcpak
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

#include <stddef.h>
#include <string.h>

#include "ProcessRGB.hpp"

#ifndef GUCEF_IMAGE_CETCBLOCKDECODER_H
#include "gucefIMAGE_CEtcBlockDecoder.h"
#define GUCEF_IMAGE_CETCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CETCBLOCKDECODER_H ? */

#include "imgcompresspluginETCPAK_CEtcpakImageCompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINETCPAK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The formats of the encoder */
enum EEtcpakFormat
{
    ETCPAKFORMAT_ETC2_RGB = 0 ,
    ETCPAKFORMAT_ETC2_RGBA    ,
    ETCPAKFORMAT_EAC_R11      ,
    ETCPAKFORMAT_EAC_RG11
};
typedef enum EEtcpakFormat TEtcpakFormat;

/*-------------------------------------------------------------------------*/

/** The squared error of the colour of an ETC2 RGB block. 'texels' has the BGRA order of the encoder. */
UInt32
GetColourError( const uint64_t& block, const UInt8* texels )
{GUCEF_TRACE;

    UInt8 decoded[ 64 ];
    IMAGE::CEtcBlockDecoder::DecodeEtc2Rgb( reinterpret_cast< const UInt8* >( &block ), decoded );
    UInt32 error = 0;
    for ( UInt32 i=0; i<16; ++i )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 difference = (Int32) decoded[ i * 4 + c ] - (Int32) texels[ i * 4 + 2 - c ];
            error += (UInt32) ( difference * difference );
        }
    }
    return error;
}

/*-------------------------------------------------------------------------*/

/** Whether all texels of a block have the same colour, whatever their alpha */
bool
HasOneColour( const uint32_t* texels )
{GUCEF_TRACE;

    for ( UInt32 i=1; i<16; ++i )
        if ( 0 != ( ( texels[ i ] ^ texels[ 0 ] ) & 0x00FFFFFF ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Encodes a block with one colour in the planar mode of ETC2, which holds it with 6, 7 and 6 bits: an error of 2 at
 *  most. etcpak encodes such a block with 5 bits per channel, rounded down.
 */
uint64_t
EncodeOneColour( UInt32 r, UInt32 g, UInt32 b )
{GUCEF_TRACE;

    const UInt32 r6 = ( r * 63 + 127 ) / 255;
    const UInt32 g7 = ( g * 127 + 127 ) / 255;
    const UInt32 b6 = ( b * 63 + 127 ) / 255;

    // the colour of the origin, of the horizontal and of the vertical end are the same
    UInt8 block[ 8 ];
    block[ 0 ] = (UInt8) ( ( r6 << 1 ) | ( g7 >> 6 ) );
    block[ 1 ] = (UInt8) ( ( ( g7 & 63 ) << 1 ) | ( b6 >> 5 ) );
    block[ 2 ] = (UInt8) ( ( b6 & 0x18 ) | ( ( b6 >> 1 ) & 3 ) );
    block[ 3 ] = (UInt8) ( ( ( b6 & 1 ) << 7 ) | ( ( r6 >> 1 ) << 2 ) | 2 | ( r6 & 1 ) );
    block[ 4 ] = (UInt8) ( ( g7 << 1 ) | ( b6 >> 5 ) );
    block[ 5 ] = (UInt8) ( ( ( b6 & 31 ) << 3 ) | ( r6 >> 3 ) );
    block[ 6 ] = (UInt8) ( ( ( r6 & 7 ) << 5 ) | ( g7 >> 2 ) );
    block[ 7 ] = (UInt8) ( ( ( g7 & 3 ) << 6 ) | b6 );

    // The mode is planar when, read as a 5 bit base and a signed 3 bit difference, the first two bytes add up to a value
    // within 0 to 31 and the third does not: the unused bits are set to make it so
    for ( UInt32 i=0; i<2; ++i )
        if ( ( block[ i ] & 4 ) != 0 && ( block[ i ] >> 3 ) + ( block[ i ] & 3 ) < 4 )
            block[ i ] |= 0x80;
    block[ 2 ] |= ( block[ 2 ] >> 3 ) + ( block[ 2 ] & 3 ) < 4 ? 0x04 : 0xE0;

    uint64_t encoded = 0;
    memcpy( &encoded, block, 8 );
    return encoded;
}

/*-------------------------------------------------------------------------*/

/** Encodes the blocks of a row one by one */
class CEtcpakRowEncoder : public IMAGE::CBlockRowEncoder
{
    public:

    CEtcpakRowEncoder( TEtcpakFormat format, bool tryAllModes )
        : IMAGE::CBlockRowEncoder()
        , m_format( format )
        , m_tryAllModes( tryAllModes )
    {GUCEF_TRACE;

    }

    virtual ~CEtcpakRowEncoder()
    {GUCEF_TRACE;

    }

    virtual UInt32 GetBlockWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return ETCPAKFORMAT_ETC2_RGB == m_format || ETCPAKFORMAT_EAC_R11 == m_format ? 8 : 16; }

    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 blockSize = GetBlockSize();
        for ( UInt32 i=0; i<blockCount; ++i )
        {
            // etcpak takes 32 bit pixels with blue in the lowest byte
            uint32_t texels[ 16 ];
            for ( UInt32 y=0; y<4; ++y )
            {
                const UInt8* source = static_cast< const UInt8* >( pixels ) + ( (size_t) y * blockCount + i ) * 16;
                for ( UInt32 x=0; x<4; ++x, source+=4 )
                    texels[ y * 4 + x ] = (uint32_t) source[ 2 ] | ( (uint32_t) source[ 1 ] << 8 ) | ( (uint32_t) source[ 0 ] << 16 ) | ( (uint32_t) source[ 3 ] << 24 );
            }

            uint64_t encoded[ 2 ] = { 0, 0 };
            switch ( m_format )
            {
                case ETCPAKFORMAT_ETC2_RGB : CompressEtc2Rgb( texels, encoded, 1, 4, true ); break;
                case ETCPAKFORMAT_ETC2_RGBA : CompressEtc2Rgba( texels, encoded, 1, 4, true ); break;
                case ETCPAKFORMAT_EAC_R11 : CompressEacR( texels, encoded, 1, 4 ); break;
                case ETCPAKFORMAT_EAC_RG11 : CompressEacRg( texels, encoded, 1, 4 ); break;
            }

            if ( ETCPAKFORMAT_ETC2_RGB == m_format || ETCPAKFORMAT_ETC2_RGBA == m_format )
            {
                // the colour block comes after the alpha block
                uint64_t& colour = encoded[ ETCPAKFORMAT_ETC2_RGBA == m_format ? 1 : 0 ];
                if ( HasOneColour( texels ) )
                {
                    colour = EncodeOneColour( ( texels[ 0 ] >> 16 ) & 255, ( texels[ 0 ] >> 8 ) & 255, texels[ 0 ] & 255 );
                }
                else
                if ( m_tryAllModes )
                {
                    uint64_t other = 0;
                    CompressEtc2Rgb( texels, &other, 1, 4, false );
                    const UInt8* texelBytes = reinterpret_cast< const UInt8* >( texels );
                    if ( GetColourError( other, texelBytes ) < GetColourError( colour, texelBytes ) )
                        colour = other;
                }
            }
            memcpy( blocks + (size_t) i * blockSize, encoded, blockSize );
        }
        return true;
    }

    private:

    TEtcpakFormat m_format;
    bool m_tryAllModes;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEtcpakImageCompressor::CEtcpakImageCompressor( void )
    : IMAGE::CBlockImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEtcpakImageCompressor::~CEtcpakImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CEtcpakImageCompressor::GetName( void ) const
{GUCEF_TRACE;

    return "etcpak";
}

/*-------------------------------------------------------------------------*/

CEtcpakImageCompressor::TFormatVector
CEtcpakImageCompressor::GetFormats( void ) const
{GUCEF_TRACE;

    TFormatVector formats;
    formats.push_back( "ETC2_RGB" );
    formats.push_back( "ETC2_RGBA" );
    formats.push_back( "EAC_R11" );
    formats.push_back( "EAC_RG11" );
    return formats;
}

/*-------------------------------------------------------------------------*/

IMAGE::CBlockRowEncoder*
CEtcpakImageCompressor::CreateRowEncoder( const CORE::CString& format      ,
                                          Float32 quality                  ,
                                          IMAGE::TColourSpace colourSpace  ) const
{GUCEF_TRACE;

    const bool tryAllModes = quality >= 0.5f;
    if ( "ETC2_RGB" == format )
        return GUCEF_NEW CEtcpakRowEncoder( ETCPAKFORMAT_ETC2_RGB, tryAllModes );
    if ( "ETC2_RGBA" == format )
        return GUCEF_NEW CEtcpakRowEncoder( ETCPAKFORMAT_ETC2_RGBA, tryAllModes );
    if ( "EAC_R11" == format )
        return GUCEF_NEW CEtcpakRowEncoder( ETCPAKFORMAT_EAC_R11, tryAllModes );
    if ( "EAC_RG11" == format )
        return GUCEF_NEW CEtcpakRowEncoder( ETCPAKFORMAT_EAC_RG11, tryAllModes );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINETCPAK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
