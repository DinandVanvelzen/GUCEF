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

#ifndef GUCEF_IMAGE_CCONTENTRESAMPLER_H
#define GUCEF_IMAGE_CCONTENTRESAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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
 *  Scales a pixel map to any size by what its pixels mean, with the filtering of CMipChainGenerator::Resize():
 *
 *  - CONTENT_COLOUR: the colour channels are filtered in linear light when the colour space is sRGB, an alpha channel as it is.
 *  - CONTENT_COLOUR_WITH_OPACITY: the same, with the colour multiplied by the alpha before the filter and divided by the filtered
 *    alpha after it, so the colour of invisible texels does not reach the visible ones. A texel whose filtered alpha is 0 has the
 *    plain average of the colour, so that a sampler finds no black beside an edge.
 *  - CONTENT_NORMAL: red, green and blue are x, y and z. The vectors are filtered and brought back to unit length; an alpha channel is
 *    filtered as it is. A map without z, as BC5 is decoded, gets one. What the shortening of the average says about the roughness is for CNormalVariance.
 *  - CONTENT_ROUGHNESS: every channel is a perceptual roughness. Its fourth power is filtered, which is the square of the alpha of the
 *    micro surface, and the fourth root is stored.
 *  - CONTENT_DATA: every channel is filtered as it is (masks, metalness, occlusion).
 *
 *  Roughness and data never get ringing: for them a filter with negative weights (Kaiser, Lanczos) is taken as the triangle filter.
 *  The colour space counts for the two kinds of colour only.
 *
 *  The formats and data types are those of CPixelMapResampler; the result has those of the source. A target of the size of the source
 *  gives a copy with the same bytes.
 */
class GUCEF_IMAGE_EXPORT_CPP CContentResampler
{
    public:

    /** What the pixels mean */
    enum EContent
    {
        CONTENT_COLOUR = 0,
        CONTENT_COLOUR_WITH_OPACITY,
        CONTENT_NORMAL,
        CONTENT_ROUGHNESS,
        CONTENT_DATA
    };
    typedef enum EContent TContent;

    /**
     *  Scales 'source' to the target size.
     *
     *  @param colourSpace the colour space that the colour channels are stored in
     *  @param wrapMode what the filter sees beyond the edges
     *  @param normalsSigned for CONTENT_NORMAL: false when the components are stored as 0 to 1, true when they are signed values
     *  @return false, with 'result' unchanged, when the source is not supported, a target side is 0, or the content needs channels that
     *          the source does not have (x, y and z for normals, an alpha for the opacity)
     */
    static bool Resample( const CPixelMap& source  ,
                          UInt32 targetWidth       ,
                          UInt32 targetHeight      ,
                          TContent content         ,
                          TResampleFilter filter   ,
                          TColourSpace colourSpace ,
                          TWrapMode wrapMode       ,
                          bool normalsSigned       ,
                          TPixelMapPtr& result     );

    private:

    CContentResampler( void );
    ~CContentResampler();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CCONTENTRESAMPLER_H ? */
