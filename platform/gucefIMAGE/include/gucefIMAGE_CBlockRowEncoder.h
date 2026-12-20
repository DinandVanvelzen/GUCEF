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

#ifndef GUCEF_IMAGE_CBLOCKROWENCODER_H
#define GUCEF_IMAGE_CBLOCKROWENCODER_H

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
 *  Encodes rows of blocks of one level to one GPU block format. A CBlockImageCompressor makes one for each level it
 *  compresses, so an encoder can hold the settings and the working memory of that level.
 */
class GUCEF_IMAGE_EXPORT_CPP CBlockRowEncoder
{
    public:

    CBlockRowEncoder( void );

    virtual ~CBlockRowEncoder();

    /** The width of a block in pixels */
    virtual UInt32 GetBlockWidth( void ) const = 0;

    /** The height of a block in pixels */
    virtual UInt32 GetBlockHeight( void ) const = 0;

    /** The size of an encoded block in bytes */
    virtual UInt32 GetBlockSize( void ) const = 0;

    /** Whether the rows have 32 bit floats, which keep what lies beyond 0 .. 1, instead of 8 bits per channel. The default is 8 bits. */
    virtual bool IsHighDynamicRange( void ) const;

    /**
     *  Encodes one row of blocks
     *
     *  @param pixels RGBA pixels with 8 bits per channel, or Float32 channels when IsHighDynamicRange(), 'blockCount' blocks wide and one block high, without padding between the rows
     *  @param blockCount the number of blocks in the row, at least 1
     *  @param blocks receives 'blockCount' blocks
     *  @return false when the encoder failed, which ends the compression of the level
     */
    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) = 0;

    private:

    CBlockRowEncoder( const CBlockRowEncoder& src );
    CBlockRowEncoder& operator=( const CBlockRowEncoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBLOCKROWENCODER_H ? */
