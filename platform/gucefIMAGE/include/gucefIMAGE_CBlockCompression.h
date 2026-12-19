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

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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
 *  The block compressed texture formats that gucefIMAGE decodes (BC1 to BC7 through CBcBlockDecoder, ETC1, ETC2 and EAC
 *  through CEtcBlockDecoder) and the decoding of a whole level of blocks into a picture.
 *
 *  A level of a format is the blocks of 4 x 4 texels in row order, the top row of blocks first, each width rounded up
 *  to whole blocks; the pixels beyond the size of the level are dropped. A decoded level is an RGBA picture with 8 bit
 *  unsigned channels (PSF_RGBA, DATATYPE_UINT8), or with 32 bit floats (DATATYPE_LE_FLOAT32) for the BC6H formats.
 *  The formats BC1 to BC5, BC7 and the ETC and EAC formats have an sRGB variant in the container formats, which holds
 *  the same bytes; the colour space is a matter of the container and not of this class.
 */
class GUCEF_IMAGE_EXPORT_CPP CBlockCompression
{
    public:

    enum EFormat
    {
        FORMAT_UNKNOWN = 0  ,
        FORMAT_BC1          ,
        FORMAT_BC2          ,
        FORMAT_BC3          ,
        FORMAT_BC4_UNORM    ,
        FORMAT_BC4_SNORM    ,
        FORMAT_BC5_UNORM    ,
        FORMAT_BC5_SNORM    ,
        FORMAT_BC6H_UFLOAT  ,
        FORMAT_BC6H_SFLOAT  ,
        FORMAT_BC7          ,
        FORMAT_ETC1         ,
        FORMAT_ETC2_RGB8    ,
        FORMAT_ETC2_RGB8A1  ,
        FORMAT_ETC2_RGBA8   ,
        FORMAT_EAC_R11_UNORM  ,
        FORMAT_EAC_R11_SNORM  ,
        FORMAT_EAC_RG11_UNORM ,
        FORMAT_EAC_RG11_SNORM ,
        FORMAT_COUNT
    };
    typedef enum EFormat TFormat;

    /** The most bytes a decoded level may have, larger ones are refused */
    static const UInt64 MaxDecodedLevelSize;

    /** Bytes of one block of the format, 0 for FORMAT_UNKNOWN */
    static UInt32 GetBlockSize( TFormat format );

    /** Whether the decoded picture has floating point channels */
    static bool IsHighDynamicRange( TFormat format );

    /** The blocks of a level of this size in bytes, 0 for FORMAT_UNKNOWN and sizes of 0 */
    static UInt64 GetLevelSize( TFormat format, UInt32 width, UInt32 height );

    /** A name of the format for messages */
    static CORE::CString GetFormatName( TFormat format );

    /**
     *  Decodes a level into a new picture of width x height pixels. False with the reason in 'problem' for an unknown
     *  format, a size of 0 or less data than the blocks of the level take; more data is not an error.
     */
    static bool DecodeLevel( TFormat format         ,
                             const void* blocks     ,
                             UInt64 blocksSize      ,
                             UInt32 width           ,
                             UInt32 height          ,
                             TPixelMapPtr& pixels   ,
                             CORE::CString& problem );

    private:

    CBlockCompression( void );
    CBlockCompression( const CBlockCompression& src );
    CBlockCompression& operator=( const CBlockCompression& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */
