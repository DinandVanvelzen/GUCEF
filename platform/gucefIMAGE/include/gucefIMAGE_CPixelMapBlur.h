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

#ifndef GUCEF_IMAGE_CPIXELMAPBLUR_H
#define GUCEF_IMAGE_CPIXELMAPBLUR_H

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

/** What a blur sees beyond the edge of the picture */
enum EBlurEdgePolicy
{
    BLUREDGE_TRANSPARENT = 0 ,  /**< nothing: values beyond the edge are 0 (shadows and glows, whose caller leaves room around the shape) */
    BLUREDGE_CLAMP       = 1    /**< the value of the nearest texel at the edge (a picture that must keep its edge colour) */
};
typedef enum EBlurEdgePolicy TBlurEdgePolicy;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Box blur of pixel maps with 8 bit channels, in place. Several passes of a box blur approximate a gaussian blur (three passes
 *  come within about 3 percent of it); the radius for a wanted sigma is given by GetBoxRadiusForSigma().
 *
 *  - Every channel is blurred on its own, so a premultiplied colour map and a coverage mask both come out right (a straight alpha
 *    map must be premultiplied first). Palette indices are refused.
 *  - A pass blurs the rows with a window of 2 * radiusX + 1 texels and then the columns with 2 * radiusY + 1 texels, by running sums, so
 *    the cost does not depend on the radius. A radius of 0 leaves that direction alone.
 *  - The result of a pass is rounded to the nearest 8 bit value, so the sum of all values can change by about half a level per texel
 *    and pass.
 *  - An instance keeps the line buffer it needs and reuses it: after the first call for a size nothing allocates. Use one instance per
 *    thread.
 */
class GUCEF_IMAGE_EXPORT_CPP CPixelMapBlur
{
    public:

    CPixelMapBlur( void );

    ~CPixelMapBlur();

    /** Returns false, and changes nothing, for a map that is not 8 bit or has palette indices */
    bool BoxBlur( CPixelMap& map, UInt32 radiusX, UInt32 radiusY, UInt32 passes = 3, TBlurEdgePolicy edge = BLUREDGE_TRANSPARENT );

    /**
     *  As BoxBlur() for a rectangle of the map only: the texels outside it are not read and not changed, and what lies beyond its
     *  edges is as the edge policy says. The rectangle is cut to the map.
     */
    bool BoxBlurRect( CPixelMap& map, UInt32 left, UInt32 top, UInt32 width, UInt32 height, UInt32 radiusX, UInt32 radiusY, UInt32 passes = 3, TBlurEdgePolicy edge = BLUREDGE_TRANSPARENT );

    /** The radius of the window of 'passes' box blurs that approximates a gaussian of the given standard deviation in texels; 0 for sigma 0 */
    static UInt32 GetBoxRadiusForSigma( Float32 sigma, UInt32 passes = 3 );

    private:

    CPixelMapBlur( const CPixelMapBlur& src );
    CPixelMapBlur& operator=( const CPixelMapBlur& src );

    void BlurLine( UInt8* data, UInt32 count, size_t step, UInt32 radius, TBlurEdgePolicy edge );

    private:

    GUCEF::vector< UInt8 > m_line;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CPIXELMAPBLUR_H ? */
