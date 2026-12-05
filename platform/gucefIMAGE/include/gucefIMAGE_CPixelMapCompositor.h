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

#ifndef GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#define GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the colours of two pictures are mixed when one is drawn over the other */
enum EBlendPolicy
{
    BLENDPOLICY_SRGB_NAIVE = 0 ,    /**< the 8 bit values as they are, which is what browsers and design tools do (the default) */
    BLENDPOLICY_LINEAR     = 1      /**< decoded to linear light, mixed, encoded again (table driven); slower and brighter for translucent colour over dark */
};
typedef enum EBlendPolicy TBlendPolicy;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Pixel operations on pixel maps in memory: fill, copy, drawing one picture over another and drawing a colour through a
 *  coverage mask. The building blocks of vector rendering, the GUI renderer and the texture tools.
 *
 *  - Colour maps are PSF_RGBA or PSF_BGRA with 8 bit channels, with PREMULTIPLIED alpha (colour channels already multiplied by
 *    alpha, alpha in channel 3 in both formats). Colours given to the functions are premultiplied as well.
 *  - Masks (coverage) are maps with one 8 bit channel, of any single channel storage format. 255 is full coverage.
 *  - Every rectangle is clipped to the maps it touches; what is outside is ignored. An empty rectangle is not an error.
 *  - A function returns false, and changes nothing, for a map of another format or data type, or a missing map.
 *  - Mixing: the result of drawing a premultiplied colour over another is 'source + destination * ( 255 - source alpha ) / 255'
 *    with the division rounded to the nearest integer. Texels with a source alpha of 0 are skipped and an opaque source is copied.
 *  - Nothing allocates. The functions work in scan line order and are safe to call from several threads on different maps.
 */
class GUCEF_IMAGE_EXPORT_CPP CPixelMapCompositor
{
    public:

    /** Sets a rectangle of 'target' to the premultiplied colour, replacing what was there. The channels are given as red, green, blue and alpha whatever the storage order */
    static bool Fill( CPixelMap& target, Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha );

    /**
     *  Copies a rectangle without mixing. Both maps have the same storage format and data type (any format except palette indices).
     *  Source and target may be the same map, also with overlapping rectangles.
     */
    static bool CopyRect( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY );

    /**
     *  Draws a rectangle of 'source' over 'target'. 'opacity' scales the whole source (255 leaves it as it is). Source and target
     *  must be different maps.
     */
    static bool Blit( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY, UInt8 opacity = 255, TBlendPolicy policy = BLENDPOLICY_SRGB_NAIVE );

    /**
     *  Draws a premultiplied colour over a rectangle of 'target', weighted per texel by the coverage of 'mask' (the texel of the
     *  mask at ( maskX + i, maskY + j ) weights the texel of the target at ( targetX + i, targetY + j ), for i < width, j < height).
     */
    static bool FillMasked( CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt32 width, UInt32 height, UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha, TBlendPolicy policy = BLENDPOLICY_SRGB_NAIVE );

    /**
     *  Draws a rectangle of 'source' over 'target', weighted per texel by the coverage of 'mask' (the texel of the mask at
     *  ( maskX + i, maskY + j ) weights the one drawn at ( targetX + i, targetY + j ) ) and scaled by 'opacity'.
     *  Source and target must be different maps.
     */
    static bool BlitMasked( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt8 opacity = 255, TBlendPolicy policy = BLENDPOLICY_SRGB_NAIVE );

    /** Multiplies the coverage of 'target' by that of 'mask' over a rectangle: 'target = target * mask / 255', rounded. Both are masks. They may not be the same map */
    static bool MultiplyMask( CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt32 width, UInt32 height );

    private:

    CPixelMapCompositor( void );
    ~CPixelMapCompositor();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H ? */
