/*
 *  AssetConverterLib: the size that a texture needs for the surface it is on and the view of the product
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

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The size of a texture from the surface that it is on and the nearest view of it:
 *
 *      side = texelsPerPixel * sqrt( surface / cover ) / pixelSize
 *
 *  to the power of two whose ratio to it is the smallest: 366 gives 512 and 360 gives 256. The surface is in square metres, the cover is the part of the
 *  texture that the surface uses, and the size of a pixel is that on a surface which faces the camera at its nearest, in metres
 *  (CCookProfile::pixelSizeAtNearest). A profile for a smaller screen has a CCookProfile::textureScale below 1.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTextureSizeRule
{
    public:

    static const Float32 CoverOfNewLayout;      /**< the part of a texture that the islands of a layout cover that is made for it */
    static const UInt32 LeastSide = 4;          /**< the smallest size that the rule gives: a block of the compressed formats */
    static const UInt32 LeastScaledSide = 64;   /**< the scale of a profile makes no texture smaller than this: palettes and ramps have a meaning per texel */

    /** The side as the formula has it; 0 when a value is not above 0 */
    static Float64 GetExactSide( Float64 surface, Float64 cover, Float64 pixelSize, Float64 texelsPerPixel );

    /** The power of two whose ratio to the side is the smallest, at least LeastSide */
    static UInt32 ToPowerOfTwo( Float64 side );

    /** The side for a surface as a power of two, 0 when a value is not above 0 */
    static UInt32 GetSide( Float64 surface, Float64 cover, Float64 pixelSize, Float64 texelsPerPixel );

    /**
     *  The largest side that a picture gets in a cook
     *  @param side that of the picture: it is never made larger
     *  @param neededSide what the texture needs without the scale of the profile (CAssetTexture::maxSize), 0 when that is not known. The scale is for the
     *         needed size, so a picture that has less than that already is not made smaller. Of a texture without one the scale makes the picture smaller
     */
    static UInt32 FitSide( UInt32 side, UInt32 neededSide, const CCookProfile& profile );

    /** The texels per metre of a surface */
    static Float64 GetTexelsPerMetre( UInt32 side, Float64 surface, Float64 cover );

    /**
     *  Gives the textures of a scene the size that they need (CAssetTexture::maxSize) and reports the largest one with its texels per metre.
     *  Nothing happens for a profile without a pixelSizeAtNearest.
     *
     *  The surface and the cover of a texture are measured on every mesh that a node or an instance batch shows, at the size it has there; the place where the
     *  texture needs the most counts. A layout that repeats or overlaps covers its texture more than once. A texture keeps its size
     *  when something other than the slots of the materials of meshes uses it (terrain layers, decals, particles, material graphs,
     *  detail maps, the environment), when a mesh has no texture coordinates for it, and when it has a size already.
     *
     *  @return the count of textures that got a size
     */
    static UInt32 Apply( CAssetScene& scene, const CCookProfile& profile, const CORE::CString& reportSource, const CORE::CString& subject, CConversionReport& report );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */
