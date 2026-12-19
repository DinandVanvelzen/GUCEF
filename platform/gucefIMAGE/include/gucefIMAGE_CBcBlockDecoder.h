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

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#define GUCEF_IMAGE_CBCBLOCKDECODER_H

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
 *  Decoder of the block compression formats BC1 to BC7 (the formats of Direct3D 10 and later, also known as DXT1 to
 *  DXT5, RGTC and BPTC). Every format is a 4 x 4 texel block of 8 or 16 bytes; a block decodes into 16 texels in row
 *  order (the texel at column x and row y is number y * 4 + x), the top row first.
 *
 *  The formats with 8 bit results fill 16 RGBA texels of 4 bytes: 64 bytes. BC1 has a one bit alpha: a texel of a block
 *  in the three colour mode that is selected as the transparent one is (0,0,0,0). BC4 gives its value as red with
 *  green and blue 0 and alpha 255, BC5 gives red and green with blue 0 and alpha 255. The signed variants of BC4 and BC5
 *  hold values in [ -1, 1 ] and give them mapped to [ 0, 255 ] as ( value + 1 ) / 2.
 *
 *  BC6H holds high dynamic range colour: the result is 16 RGBA texels of four 32 bit floats: 64 floats, alpha 1.
 *  The unsigned variant has values in [ 0, 65504 ], the signed one in [ -65504, 65504 ]. The block of a mode that the
 *  format does not define decodes to black.
 *
 *  The interpolation of BC1 to BC3 uses integer arithmetic, truncating: the colours between the endpoints c0 and c1
 *  are ( 2 * c0 + c1 ) / 3 and ( c0 + 2 * c1 ) / 3 for the four colour mode and ( c0 + c1 ) / 2 for the three colour mode.
 *  BC7 and BC6H follow the integer arithmetic of the format description. The functions have no state and may be
 *  called from several threads at once.
 */
class GUCEF_IMAGE_EXPORT_CPP CBcBlockDecoder
{
    public:

    /** Bytes of one 4 x 4 block of BC1 and BC4 */
    static const UInt32 SmallBlockSize;

    /** Bytes of one 4 x 4 block of BC2, BC3, BC5, BC6H and BC7 */
    static const UInt32 LargeBlockSize;

    /** The size in bytes of the output of one block of the formats that give 8 bit RGBA texels */
    static const UInt32 BlockOutputSize8Bit;

    /** The number of floats of the output of one BC6H block */
    static const UInt32 BlockOutputFloatCount;

    /** BC1: 8 bytes in, 64 bytes out */
    static void DecodeBc1( const UInt8* block, UInt8* texels );

    /** BC2: 16 bytes in, 64 bytes out; the alpha of the texels has 4 bits */
    static void DecodeBc2( const UInt8* block, UInt8* texels );

    /** BC3: 16 bytes in, 64 bytes out */
    static void DecodeBc3( const UInt8* block, UInt8* texels );

    /** BC4: 8 bytes in, 64 bytes out; 'isSigned' selects BC4_SNORM */
    static void DecodeBc4( const UInt8* block, bool isSigned, UInt8* texels );

    /** BC5: 16 bytes in, 64 bytes out; 'isSigned' selects BC5_SNORM */
    static void DecodeBc5( const UInt8* block, bool isSigned, UInt8* texels );

    /** BC7: 16 bytes in, 64 bytes out */
    static void DecodeBc7( const UInt8* block, UInt8* texels );

    /** BC6H: 16 bytes in, 64 floats out; 'isSigned' selects BC6H_SF16 */
    static void DecodeBc6h( const UInt8* block, bool isSigned, Float32* texels );

    private:

    CBcBlockDecoder( void );
    CBcBlockDecoder( const CBcBlockDecoder& src );
    CBcBlockDecoder& operator=( const CBcBlockDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */
