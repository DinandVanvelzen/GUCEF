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

#ifndef GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#define GUCEF_IMAGE_CBC6HBLOCKENCODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CBLOCKROWENCODER_H
#include "gucefIMAGE_CBlockRowEncoder.h"
#define GUCEF_IMAGE_CBLOCKROWENCODER_H
#endif /* GUCEF_IMAGE_CBLOCKROWENCODER_H ? */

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
 *  Encoder of the unsigned BC6H format, the block compression of high dynamic range colour: 16 bytes for 4 x 4 texels,
 *  which is an eighth of a texture with four 16 bit floats per texel.
 *
 *  The format holds red, green and blue in [ 0, 65504 ] and no alpha. A channel that is negative or not a number
 *  becomes 0, one that is larger becomes 65504. Errors are measured on the bits of the 16 bit float, which is close to
 *  a relative error: a dark and a bright part of a picture get the same care.
 *
 *  A quality of 0 uses the four modes with one line of colours per block. A higher quality also tries the ten modes
 *  with two lines, for a number of the 32 partitions that grows to all of them at 1, and refines the lines more often.
 *  The result of a block does not depend on the blocks next to it.
 */
class GUCEF_IMAGE_EXPORT_CPP CBc6hBlockEncoder : public CBlockRowEncoder
{
    public:

    /** @param quality 0 .. 1, a value beyond that range becomes the nearest one in it */
    explicit CBc6hBlockEncoder( Float32 quality );

    virtual ~CBc6hBlockEncoder();

    virtual UInt32 GetBlockWidth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetBlockHeight( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetBlockSize( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: the rows have 32 bit floats */
    virtual bool IsHighDynamicRange( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Encodes one block
     *
     *  @param texels 16 RGBA texels in row order, 64 floats, the alpha is not used
     *  @param block receives 16 bytes
     */
    void EncodeBlock( const Float32* texels, UInt8* block ) const;

    private:

    CBc6hBlockEncoder( const CBc6hBlockEncoder& src );
    CBc6hBlockEncoder& operator=( const CBc6hBlockEncoder& src );

    private:

    UInt32 m_partitionCount;    /**< how many of the partitions into two subsets are tried */
    UInt32 m_roundCount;        /**< how often the endpoints are fitted to the indices */
    UInt32 m_modeCount;         /**< how many modes are tried for one set of endpoints */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBC6HBLOCKENCODER_H ? */
