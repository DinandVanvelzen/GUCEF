/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreImageCodec2.h"
#include "OgrePixelFormatGpu.h"

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#include "OgreNextCodec_GucefIMAGE_macros.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Conversion between the images of gucefIMAGE and the image data of OgreNext.
 *
 *  The pixel formats are the ones of the GPU: the 24 bit formats of OgreNext cannot be sampled, so data of three
 *  channels is expanded to four channels with the maximum alpha. The data is linear (_UNORM): the texture decides
 *  whether it is read as sRGB. Rows are aligned to four bytes, a cube map is six slices, and the mipmap levels are
 *  stored one after the other, every level with all its slices.
 */
class GUCEF_OGRENEXTCODEC_GUCEFIMAGE_EXPORT_CPP CGucefImageNextConverter
{
    public:

    /**
     *  The pixel format of the GPU that holds the pixels of the storage format and component type of gucefIMAGE.
     *  PFG_UNKNOWN when there is none: the pixels have to be converted to 8 bit RGBA first.
     *  @param isExpanded set to true when the format has more channels than the source, the extra channel is alpha
     */
    static Ogre::PixelFormatGpu ToPixelFormatGpu( IMAGE::TPixelStorageFormat storageFormat ,
                                                  TBuildinDataType componentDataType       ,
                                                  bool& isExpanded                         );

    /** The storage format and component type of gucefIMAGE for a pixel format of the GPU, false when there is none */
    static bool FromPixelFormatGpu( Ogre::PixelFormatGpu format                 ,
                                    IMAGE::TPixelStorageFormat& storageFormat   ,
                                    TBuildinDataType& componentDataType         );

    /**
     *  Fills the image data with the pixels of the image: the box, the texture type, the format and the number of
     *  mipmap levels. The pixel memory is allocated for the image data, which frees it. Returns false with the reason
     *  in 'problem' when the image cannot be used by OgreNext.
     */
    static bool ToImageData( const IMAGE::CImage& source                 ,
                             Ogre::ImageCodec2::ImageData2& target       ,
                             Ogre::String& problem                       );

    /** Makes an image of gucefIMAGE of the first mipmap level of the image data, the slices are not carried over */
    static bool FromImageData( const Ogre::ImageCodec2::ImageData2& source ,
                               IMAGE::CImage& target                       ,
                               Ogre::String& problem                       );

    private:

    CGucefImageNextConverter( void );    /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H ? */
