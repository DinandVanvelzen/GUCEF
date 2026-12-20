/*
 *  imgcompresspluginASTCENC: Image compressor "astcenc": ASTC 4x4 to 12x12 with the Arm ASTC encoder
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

#ifndef GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H
#define GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#include "gucefIMAGE_CBlockImageCompressor.h"
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H
#include "imgcompresspluginASTCENC_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINASTCENC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ASTC with the Arm ASTC encoder: the 14 two dimensional block sizes, RGBA, in low dynamic range and, with "_HDR" behind the
 *  name of the format, in high dynamic range with a low dynamic range alpha.
 *
 *  The quality times 100 is the quality of the encoder, whose presets are 10 (fast), 60 (medium), 98 (thorough) and
 *  100 (exhaustive, many times slower than thorough). The colour space selects the sRGB or the linear profile of the
 *  blocks: the texture has to be used with the matching sRGB or UNORM format.
 */
class IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP CAstcImageCompressor : public IMAGE::CBlockImageCompressor
{
    public:

    CAstcImageCompressor( void );

    virtual ~CAstcImageCompressor();

    /** The name it registers under. Not a static string: a plugin can be unloaded after the static objects are gone */
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TFormatVector GetFormats( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Decodes a level of any of GetFormats(): floats for the high dynamic range formats, 8 bits per channel for the others */
    virtual bool Decompress( const CORE::CString& format      ,
                             IMAGE::TColourSpace colourSpace  ,
                             const void* blocks               ,
                             UInt64 blocksSize                ,
                             UInt32 width                     ,
                             UInt32 height                    ,
                             IMAGE::TPixelMapPtr& level       ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Decodes a level into 8 bit RGBA pixels with the decoder of the ASTC encoder, to look at a result or to check it
     *
     *  @param format one of GetFormats() that is not a high dynamic range format
     *  @param blocks the blocks in row order
     *  @param blocksSize the number of bytes at 'blocks', more than the level takes is not an error
     *  @param pixels receives width x height x 4 bytes
     *  @return false for another format, a size of 0, too few blocks or blocks that cannot be decoded
     */
    static bool DecompressLevel( const CORE::CString& format      ,
                                 IMAGE::TColourSpace colourSpace  ,
                                 const void* blocks               ,
                                 UInt32 blocksSize                ,
                                 UInt32 width                     ,
                                 UInt32 height                    ,
                                 UInt8* pixels                    );

    protected:

    virtual IMAGE::CBlockRowEncoder* CreateRowEncoder( const CORE::CString& format      ,
                                                       Float32 quality                  ,
                                                       IMAGE::TColourSpace colourSpace  ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAstcImageCompressor( const CAstcImageCompressor& src );
    CAstcImageCompressor& operator=( const CAstcImageCompressor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINASTCENC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H ? */
