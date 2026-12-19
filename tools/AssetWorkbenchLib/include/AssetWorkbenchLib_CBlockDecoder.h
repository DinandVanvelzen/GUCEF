/*
 *  AssetWorkbenchLib: decoder of the block compressed texture formats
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

#ifndef ASSETWORKBENCHLIB_CBLOCKDECODER_H
#define ASSETWORKBENCHLIB_CBLOCKDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H
#include "AssetWorkbenchLib_EStageBlockFormat.h"
#define ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H
#endif /* ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes RGBA pictures of the block compressed formats: BC1 (DXT1), BC2 (DXT2 and DXT3), BC3 (DXT4 and DXT5), BC4 (as grey),
 *  BC5 (as red and green, blue 0), BC7, ETC1 and ETC2 (with the decoder of gucefIMAGE), and ASTC while an image compressor that
 *  decodes it is registered (the plugin imgcompresspluginASTCENC). The other compressed formats (BC6H, EAC, PVRTC) are not decoded:
 *  the texture view shows their format and size only.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CBlockDecoder
{
    public:

    /** Whether the format is one this class decodes */
    static bool CanDecode( EStageBlockFormat format );

    /** The rows of blocks of a picture of this height; 0 for a format that is not known here */
    static UInt32 GetBlockRowCount( EStageBlockFormat format, UInt32 height );

    /** The ASTC format with blocks of this size, OTHER when there is none */
    static EStageBlockFormat GetAstcFormat( UInt32 blockWidth, UInt32 blockHeight );

    /** The bytes the blocks of a picture of this size take in this format */
    static UInt32 GetBlocksSize( EStageBlockFormat format, UInt32 width, UInt32 height );

    /**
     *  Decodes the blocks of a picture of width x height pixels into 'rgba' (width * height * 4 bytes, the top row first);
     *  false for a format that is not decoded
     */
    static bool Decode( EStageBlockFormat format, const void* blocks, UInt32 width, UInt32 height, UInt8* rgba );

    private:

    CBlockDecoder( void );
    CBlockDecoder( const CBlockDecoder& src );
    CBlockDecoder& operator=( const CBlockDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CBLOCKDECODER_H ? */
