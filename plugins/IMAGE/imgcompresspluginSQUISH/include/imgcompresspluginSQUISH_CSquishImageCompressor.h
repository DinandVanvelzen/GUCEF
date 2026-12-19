/*
 *  imgcompresspluginSQUISH: Image compressor "squish": BC1, BC3, BC4 and BC5 with libsquish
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

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_CSQUISHIMAGECOMPRESSOR_H
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_CSQUISHIMAGECOMPRESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#include "gucefIMAGE_CBlockImageCompressor.h"
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H
#include "imgcompresspluginSQUISH_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINSQUISH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  BC1, BC3, BC4 and BC5 (unsigned) with libsquish.
 *
 *  BC1 has one bit of alpha: pixels with an alpha below 128 become transparent black. BC4 takes the red channel, BC5 red
 *  and green. The quality selects the colour fit of BC1 and BC3: below 1/3 a range fit (fast), below 2/3 a cluster fit,
 *  from there on an iterative cluster fit. For sRGB content the errors of the colour channels are weighed by their
 *  luminance, for linear content they weigh the same.
 */
class IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP CSquishImageCompressor : public IMAGE::CBlockImageCompressor
{
    public:

    CSquishImageCompressor( void );

    virtual ~CSquishImageCompressor();

    /** The name it registers under. Not a static string: a plugin can be unloaded after the static objects are gone */
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TFormatVector GetFormats( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual IMAGE::CBlockRowEncoder* CreateRowEncoder( const CORE::CString& format      ,
                                                       Float32 quality                  ,
                                                       IMAGE::TColourSpace colourSpace  ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSquishImageCompressor( const CSquishImageCompressor& src );
    CSquishImageCompressor& operator=( const CSquishImageCompressor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINSQUISH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_CSQUISHIMAGECOMPRESSOR_H ? */
