/*
 *  AssetWorkbenchLib: coverage and premultiplied colour from a render over black and one over white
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

#ifndef ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H
#define ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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
 *  Difference matting: the same scene rendered over a clear of black (C0) and of white (C1). For every blend that is linear in
 *  the destination colour C_B = F + ( 1 - a ) * B, so the premultiplied contribution of the model is F = C0 and its coverage
 *  a = 1 - ( C1 - C0 ). The coverage is computed per colour channel and averaged (blending that transmits colour, modulate,
 *  differs per channel), clamped to [0, 1]. The alpha of the render texture is not used.
 *
 *  Additive light (src_alpha one) adds colour without coverage: a = 0 with F > 0, which straight alpha cannot hold. Such
 *  pixels are counted as glow; by default the glow is dropped, with keepGlow a := max( a, max( F.r, F.g, F.b ) ), which keeps
 *  it visible over dark backgrounds and darkens light ones. The renders are half float (COgreStageCaptureTarget), so the render
 *  over white does not saturate and the rule works on exact values.
 *
 *  The result is a premultiplied pair ( F, a ) per pixel in the stored (display) space, as RGBA Float32.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CDifferenceMatte
{
    public:

    /** Below this coverage a pixel counts as not covered; with colour above it the pixel is glow */
    static const Float32 GlowThreshold;

    /**
     *  The matte of two renders of the same size (any RGB or RGBA format the channel access of gucefIMAGE reads) as RGBA Float32
     *  in 'matte'. 'glowPixels' receives the number of pixels with light but no coverage. False when the renders do not match
     */
    static bool Solve( const IMAGE::CPixelMap& overBlack ,
                       const IMAGE::CPixelMap& overWhite ,
                       bool keepGlow                     ,
                       IMAGE::TPixelMapPtr& matte        ,
                       UInt32& glowPixels                );

    /** The same on interleaved RGBA values, in place in 'overBlack': 'pixelCount' pixels of four values each */
    static void Solve( Float32* overBlack, const Float32* overWhite, UInt32 pixelCount, bool keepGlow, UInt32& glowPixels );

    /** A render over an opaque colour as the matte of an opaque picture: F is the render, a = 1, as RGBA Float32 */
    static bool FromOpaque( const IMAGE::CPixelMap& render, IMAGE::TPixelMapPtr& matte );

    private:

    CDifferenceMatte( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CDIFFERENCEMATTE_H ? */
