/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H
#define GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The general compression of the crate format (the fast compression of the USD sources): a first byte with the number
 *  of chunks; 0 means one raw LZ4 block follows, else each chunk is a 32-bit size followed by one raw LZ4 block. The
 *  blocks are decoded by the "lz4-block" codec of the codec registry (codecspluginLZ4). A raw block does not hold its
 *  decoded size, the codec needs it: it is found by walking the sequences of the block.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdFastDecompressor
{
    public:

    /** The codec family "CompressionCodec", type "lz4-block" */
    static const char* const BlockCodecName;

    /** True when a codec for raw LZ4 blocks is loaded */
    static bool IsCodecAvailable( void );

    /**
     *  Decompresses the data into 'out'. 'expectedSize' is the size the data must decode to, 0 when it is not known.
     *  'maxSize' bounds the decoded size. 'codecMissing' tells that only the codec of the blocks is missing.
     */
    static bool Decompress( const UInt8* data         ,
                            UInt64 size               ,
                            UInt64 expectedSize       ,
                            UInt64 maxSize            ,
                            GUCEF::vector< UInt8 >& out ,
                            bool& codecMissing        ,
                            CORE::CString& error      );

    /** The decoded size of one raw LZ4 block, found without decoding it; false when the block is malformed or decodes to more than 'maxSize' */
    static bool GetBlockDecodedSize( const UInt8* block, UInt64 size, UInt64 maxSize, UInt64& decodedSize );

    private:

    CUsdFastDecompressor( void );       /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H ? */
