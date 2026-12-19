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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#include "gucefIMAGE_CBcBlockDecoder.h"
#define GUCEF_IMAGE_CBCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */

#ifndef GUCEF_IMAGE_CETCBLOCKDECODER_H
#include "gucefIMAGE_CEtcBlockDecoder.h"
#define GUCEF_IMAGE_CETCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CETCBLOCKDECODER_H ? */

#include "gucefIMAGE_CBlockCompression.h"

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

const UInt64 CBlockCompression::MaxDecodedLevelSize = 1073741824;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Decodes one block of an 8 bit format into 64 bytes */
void
DecodeBlock8Bit( CBlockCompression::TFormat format, const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    switch ( format )
    {
        case CBlockCompression::FORMAT_BC1 : CBcBlockDecoder::DecodeBc1( block, texels ); break;
        case CBlockCompression::FORMAT_BC2 : CBcBlockDecoder::DecodeBc2( block, texels ); break;
        case CBlockCompression::FORMAT_BC3 : CBcBlockDecoder::DecodeBc3( block, texels ); break;
        case CBlockCompression::FORMAT_BC4_UNORM : CBcBlockDecoder::DecodeBc4( block, false, texels ); break;
        case CBlockCompression::FORMAT_BC4_SNORM : CBcBlockDecoder::DecodeBc4( block, true, texels ); break;
        case CBlockCompression::FORMAT_BC5_UNORM : CBcBlockDecoder::DecodeBc5( block, false, texels ); break;
        case CBlockCompression::FORMAT_BC5_SNORM : CBcBlockDecoder::DecodeBc5( block, true, texels ); break;
        case CBlockCompression::FORMAT_BC7 : CBcBlockDecoder::DecodeBc7( block, texels ); break;
        case CBlockCompression::FORMAT_ETC1 : CEtcBlockDecoder::DecodeEtc1( block, texels ); break;
        case CBlockCompression::FORMAT_ETC2_RGB8 : CEtcBlockDecoder::DecodeEtc2Rgb( block, texels ); break;
        case CBlockCompression::FORMAT_ETC2_RGB8A1 : CEtcBlockDecoder::DecodeEtc2Rgba1( block, texels ); break;
        case CBlockCompression::FORMAT_ETC2_RGBA8 : CEtcBlockDecoder::DecodeEtc2Rgba8( block, texels ); break;
        case CBlockCompression::FORMAT_EAC_R11_UNORM : CEtcBlockDecoder::DecodeEacR11( block, false, texels ); break;
        case CBlockCompression::FORMAT_EAC_R11_SNORM : CEtcBlockDecoder::DecodeEacR11( block, true, texels ); break;
        case CBlockCompression::FORMAT_EAC_RG11_UNORM : CEtcBlockDecoder::DecodeEacRg11( block, false, texels ); break;
        case CBlockCompression::FORMAT_EAC_RG11_SNORM : CEtcBlockDecoder::DecodeEacRg11( block, true, texels ); break;
        default : memset( texels, 0, 64 ); break;
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CBlockCompression::GetBlockSize( TFormat format )
{GUCEF_TRACE;

    switch ( format )
    {
        case FORMAT_BC1 : case FORMAT_BC4_UNORM : case FORMAT_BC4_SNORM :
        case FORMAT_ETC1 : case FORMAT_ETC2_RGB8 : case FORMAT_ETC2_RGB8A1 :
        case FORMAT_EAC_R11_UNORM : case FORMAT_EAC_R11_SNORM :
            return 8;
        case FORMAT_BC2 : case FORMAT_BC3 : case FORMAT_BC5_UNORM : case FORMAT_BC5_SNORM :
        case FORMAT_BC6H_UFLOAT : case FORMAT_BC6H_SFLOAT : case FORMAT_BC7 :
        case FORMAT_ETC2_RGBA8 : case FORMAT_EAC_RG11_UNORM : case FORMAT_EAC_RG11_SNORM :
            return 16;
        default :
            return 0;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlockCompression::IsHighDynamicRange( TFormat format )
{GUCEF_TRACE;

    return FORMAT_BC6H_UFLOAT == format || FORMAT_BC6H_SFLOAT == format;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlockCompression::GetLevelSize( TFormat format, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    const UInt32 blockSize = GetBlockSize( format );
    if ( 0 == blockSize || 0 == width || 0 == height )
        return 0;
    return (UInt64) ( ( width + 3 ) / 4 ) * ( ( height + 3 ) / 4 ) * blockSize;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlockCompression::GetFormatName( TFormat format )
{GUCEF_TRACE;

    static const char* const names[ FORMAT_COUNT ] =
    {
        "unknown", "BC1", "BC2", "BC3", "BC4 unsigned", "BC4 signed", "BC5 unsigned", "BC5 signed", "BC6H unsigned float", "BC6H signed float", "BC7",
        "ETC1", "ETC2 RGB", "ETC2 RGB with punch-through alpha", "ETC2 RGBA", "EAC R11 unsigned", "EAC R11 signed", "EAC RG11 unsigned", "EAC RG11 signed"
    };
    return format >= 0 && format < FORMAT_COUNT ? names[ format ] : names[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CBlockCompression::DecodeLevel( TFormat format         ,
                                const void* blocks     ,
                                UInt64 blocksSize      ,
                                UInt32 width           ,
                                UInt32 height          ,
                                TPixelMapPtr& pixels   ,
                                CORE::CString& problem )
{GUCEF_TRACE;

    const UInt64 needed = GetLevelSize( format, width, height );
    if ( 0 == needed )
    {
        problem = "the block compressed level has an unknown format or a size of 0";
        return false;
    }
    if ( blocksSize < needed || GUCEF_NULL == blocks )
    {
        problem = "the " + GetFormatName( format ) + " level of " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) +
                  " needs " + CORE::UInt64ToString( needed ) + " bytes and " + CORE::UInt64ToString( blocksSize ) + " are there";
        return false;
    }

    const bool isHdr = IsHighDynamicRange( format );
    const UInt32 bytesPerPixel = isHdr ? 16 : 4;
    if ( (UInt64) width * height * bytesPerPixel > MaxDecodedLevelSize )
    {
        problem = "the " + GetFormatName( format ) + " level of " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) + " decodes to more than " +
                  CORE::UInt64ToString( MaxDecodedLevelSize ) + " bytes";
        return false;
    }
    pixels = TPixelMapPtr( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, PSF_RGBA, isHdr ? DATATYPE_LE_FLOAT32 : DATATYPE_UINT8 ) );
    UInt8* output = static_cast< UInt8* >( pixels->GetDataPtr() );
    const UInt8* input = static_cast< const UInt8* >( blocks );
    const UInt32 blockSize = GetBlockSize( format );
    const UInt32 blocksAcross = ( width + 3 ) / 4;
    const UInt32 blocksDown = ( height + 3 ) / 4;

    UInt8 texels8[ 64 ];
    Float32 texelsFloat[ 64 ];
    for ( UInt32 by=0; by<blocksDown; ++by )
    {
        for ( UInt32 bx=0; bx<blocksAcross; ++bx )
        {
            const UInt8* block = input + ( (UInt64) by * blocksAcross + bx ) * blockSize;
            if ( isHdr )
                CBcBlockDecoder::DecodeBc6h( block, FORMAT_BC6H_SFLOAT == format, texelsFloat );
            else
                DecodeBlock8Bit( format, block, texels8 );

            for ( UInt32 y=0; y<4 && by * 4 + y < height; ++y )
            {
                for ( UInt32 x=0; x<4 && bx * 4 + x < width; ++x )
                {
                    UInt8* destination = output + ( (UInt64) ( by * 4 + y ) * width + ( bx * 4 + x ) ) * bytesPerPixel;
                    if ( isHdr )
                        memcpy( destination, texelsFloat + ( y * 4 + x ) * 4, 16 );
                    else
                        memcpy( destination, texels8 + ( y * 4 + x ) * 4, 4 );
                }
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
