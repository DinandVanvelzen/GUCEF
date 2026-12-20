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

#ifndef GUCEF_IMAGE_CBC6HFORMAT_H
#define GUCEF_IMAGE_CBC6HFORMAT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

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
 *  The constants of the BC6H block format, for the decoder and the encoder: how the bits of each mode are laid out and
 *  the partitions of the blocks with two subsets, which BC7 has as well.
 *
 *  A block has the bits of its mode, the endpoints, the number of the partition for a mode with two subsets and the
 *  indices, from the least significant bit of the first byte on.
 */
class GUCEF_IMAGE_EXPORT_CPP CBc6hFormat
{
    public:

    /** The fields of a block: a channel times 4 plus an endpoint (0 and 1 of the first subset, 2 and 3 of the second) */
    enum EField
    {
        FIELD_PARTITION = 12 ,
        FIELD_END
    };

    /** Bits of one field: 'first' is the first bit in the block, the bits go on to 'last', up or down. A struct as the rows of a constant table that the compiler initialises as an aggregate */
    struct SBits
    {
        UInt8 field;
        UInt8 first;
        UInt8 last;
    };

    /** What a mode holds. A struct as the rows of a constant table that the compiler initialises as an aggregate */
    struct SMode
    {
        UInt8 modeBits;             /**< the value of the mode bits */
        UInt8 modeBitCount;         /**< 2 or 5 */
        UInt8 subsetCount;          /**< 1 with indices of 4 bits or 2 with indices of 3 bits */
        UInt8 isTransformed;        /**< the endpoints after the first are deltas of the first */
        UInt8 endpointBits;         /**< the precision of the endpoints */
        UInt8 deltaBits[ 3 ];       /**< the width of the endpoints after the first for the red, green and blue channels */
        const SBits* layout;        /**< ends with FIELD_END */
    };

    static const UInt32 ModeCount;

    /** The modes with two subsets come first, then the four with one */
    static const SMode Modes[ 14 ];

    /** The shapes of the partitions into two subsets: bit i of an entry tells the subset of texel i. BC6H uses the first 32 entries, BC7 all */
    static const UInt16 Partitions[ 64 ];

    /** The texel of the second subset of each partition whose index has one bit less; that of the first subset is texel 0 */
    static const UInt8 Anchors[ 64 ];

    /** Interpolation weights of the indices of 3 and 4 bits, out of 64 */
    static const UInt8 Weights3[ 8 ];
    static const UInt8 Weights4[ 16 ];

    /** An endpoint of 'bitCount' bits as the value that is interpolated: 0 .. 65535, or -32767 .. 32767 for the signed format */
    static Int32 Unquantize( Int32 value, UInt32 bitCount, bool isSigned );

    private:

    CBc6hFormat( void );
    CBc6hFormat( const CBc6hFormat& src );
    CBc6hFormat& operator=( const CBc6hFormat& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBC6HFORMAT_H ? */
