/*
 *  imgcompresspluginBC7ENC: Image compressor "bc7enc": BC7 with bc7enc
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

#ifndef GUCEF_IMGCOMPRESSPLUGINBC7ENC_CBC7ENCIMAGECOMPRESSOR_H
#define GUCEF_IMGCOMPRESSPLUGINBC7ENC_CBC7ENCIMAGECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#include "gucefIMAGE_CBlockImageCompressor.h"
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H
#include "imgcompresspluginBC7ENC_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINBC7ENC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  BC7 with the portable encoder of bc7enc_rdo, which uses the modes 1, 5, 6 and 7 of the format.
 *
 *  The quality sets how many partitions of a block are tried and how far the endpoints are refined. For sRGB content the
 *  errors are measured in luminance and chrominance, for linear content every channel weighs the same.
 *
 *  BC6H, for high dynamic range colour, with CBc6hBlockEncoder of gucefIMAGE: the unsigned variant of the format.
 */
class IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP CBc7encImageCompressor : public IMAGE::CBlockImageCompressor
{
    public:

    CBc7encImageCompressor( void );

    virtual ~CBc7encImageCompressor();

    /** The name it registers under. Not a static string: a plugin can be unloaded after the static objects are gone */
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TFormatVector GetFormats( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual IMAGE::CBlockRowEncoder* CreateRowEncoder( const CORE::CString& format      ,
                                                       Float32 quality                  ,
                                                       IMAGE::TColourSpace colourSpace  ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBc7encImageCompressor( const CBc7encImageCompressor& src );
    CBc7encImageCompressor& operator=( const CBc7encImageCompressor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINBC7ENC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMGCOMPRESSPLUGINBC7ENC_CBC7ENCIMAGECOMPRESSOR_H ? */
