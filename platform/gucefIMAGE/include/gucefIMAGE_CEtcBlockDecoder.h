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

#ifndef GUCEF_IMAGE_CETCBLOCKDECODER_H
#define GUCEF_IMAGE_CETCBLOCKDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Decoder of the block compression formats ETC1, ETC2 and EAC of OpenGL ES 3 and Vulkan. Every format is a 4 x 4
 *  texel block of 8 or 16 bytes; a block decodes into 16 RGBA texels of 4 bytes in row order (the texel at column x
 *  and row y is number y * 4 + x), the top row first: 64 bytes.
 *
 *  - ETC1: 8 bytes, RGB, alpha 255. A differential block whose base colour plus delta leaves 0 to 31 is read with the
 *    sum clamped, ETC1 has no other meaning for it.
 *  - ETC2 RGB: 8 bytes, ETC1 plus the T, H and planar modes that the differential overflow of ETC1 signals.
 *  - ETC2 RGB with punch-through alpha: 8 bytes, the texels the block marks as transparent are (0,0,0,0).
 *  - ETC2 RGBA: 16 bytes, an EAC alpha block of 8 bytes followed by an ETC2 RGB block.
 *  - EAC R11 (unsigned and signed): 8 bytes, the 11 bit value is given as red, rounded to 8 bits, green and blue 0
 *    and alpha 255; the signed values in [ -1, 1 ] are mapped to [ 0, 255 ] as ( value + 1 ) / 2.
 *  - EAC RG11 (unsigned and signed): 16 bytes, two EAC blocks, red and green.
 *
 *  The functions have no state and may be called from several threads at once.
 */
class GUCEF_IMAGE_EXPORT_CPP CEtcBlockDecoder
{
    public:

    /** Bytes of one 4 x 4 block of ETC1, ETC2 RGB, ETC2 with punch-through alpha and EAC R11 */
    static const UInt32 SmallBlockSize;

    /** Bytes of one 4 x 4 block of ETC2 RGBA and EAC RG11 */
    static const UInt32 LargeBlockSize;

    /** The size in bytes of the output of one block */
    static const UInt32 BlockOutputSize;

    /** ETC1: 8 bytes in, 64 bytes out */
    static void DecodeEtc1( const UInt8* block, UInt8* texels );

    /** ETC2 RGB: 8 bytes in, 64 bytes out */
    static void DecodeEtc2Rgb( const UInt8* block, UInt8* texels );

    /** ETC2 RGB with punch-through alpha: 8 bytes in, 64 bytes out */
    static void DecodeEtc2Rgba1( const UInt8* block, UInt8* texels );

    /** ETC2 RGBA: 16 bytes in, 64 bytes out */
    static void DecodeEtc2Rgba8( const UInt8* block, UInt8* texels );

    /** EAC R11: 8 bytes in, 64 bytes out */
    static void DecodeEacR11( const UInt8* block, bool isSigned, UInt8* texels );

    /** EAC RG11: 16 bytes in, 64 bytes out */
    static void DecodeEacRg11( const UInt8* block, bool isSigned, UInt8* texels );

    private:

    CEtcBlockDecoder( void );
    CEtcBlockDecoder( const CEtcBlockDecoder& src );
    CEtcBlockDecoder& operator=( const CEtcBlockDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CETCBLOCKDECODER_H ? */
