/*
 *  AssetWorkbenchLib: the processing of a render tile of a photo into output pixels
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

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H
#define ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#include "AssetWorkbenchLib_CPhotoTilePlan.h"
#define ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H ? */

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
 *  Turns the renders of a tile into output pixels; it holds no state and runs on any thread:
 *
 *    1. the difference matte ( F, a ) of the render over black and over white (CDifferenceMatte), or the render over an opaque
 *       colour with a = 1;
 *    2. premultiplied linear colour: straight c = F / a, linearised with the exact sRGB transfer function, times a; pixels with
 *       a = 0 hold ( 0, 0, 0, 0 );
 *    3. with supersampling, a Kaiser filter of the premultiplied linear values down to output resolution (the anti-aliasing of
 *       coverage and colour together);
 *    4. the guard band cropped: the output tile as RGBA Float32, premultiplied linear.
 *
 *  WriteOutput() is the conversion of an output tile to the stored picture: straight alpha, sRGB encoded, 8 bit, or composited
 *  over an opaque colour in the stored space, so that it equals a direct render over that colour. It is the short form of
 *  CPhotoBackgroundCompositor for those two backgrounds.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoTileProcessor
{
    public:

    /**
     *  Processes the renders of a tile. 'overWhite' NULL means that 'overBlack' is a render over an opaque colour. The renders
     *  have the size of the render rectangle of the tile. 'glowPixels' receives the number of pixels of light without coverage
     */
    static bool Process( const IMAGE::CPixelMap& overBlack          ,
                         const IMAGE::CPixelMap* overWhite          ,
                         const CPhotoTilePlan::STile& tile          ,
                         UInt32 supersample                         ,
                         bool keepGlow                              ,
                         IMAGE::TPixelMapPtr& outputTile            ,
                         UInt32& glowPixels                         );

    /** Step 2 in place on interleaved RGBA values: premultiplied display values to premultiplied linear values */
    static void ToPremultipliedLinear( Float32* rgba, UInt32 pixelCount );

    /**
     *  Writes an output tile (RGBA Float32, premultiplied linear) into the picture at ( x, y ). An RGBA UInt8 picture gets straight
     *  sRGB colour with alpha, colour 0 where alpha is 0; an RGB UInt8 picture gets the tile over the opaque 'background' colour
     *  (sRGB values 0 to 1), composited as F + ( 1 - a ) * B in the stored space. False for other pictures or a tile that does
     *  not fit
     */
    static bool WriteOutput( const IMAGE::CPixelMap& outputTile, const Float32 background[ 3 ], IMAGE::CPixelMap& picture, UInt32 x, UInt32 y );

    private:

    CPhotoTileProcessor( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H ? */
