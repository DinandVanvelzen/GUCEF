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

#ifndef GUCEF_IMAGE_CNORMALVARIANCE_H
#define GUCEF_IMAGE_CNORMALVARIANCE_H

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
 *  Puts the relief that a normal map loses when it is made smaller into the roughness, so that highlights get wider instead of
 *  glittering.
 *
 *  The length r of the average of unit normals measures their spread. With alpha the square of the perceptual roughness:
 *
 *      kappa  = ( 3 r - r^3 ) / ( 1 - r^2 )
 *      alpha' = min( 1, sqrt( alpha^2 + 2 / kappa ) )
 *
 *  Above FlatLength there is no spread and the roughness stays as it is, so the rounding of 8 bit normals adds nothing.
 *
 *  Roughness is perceptual roughness from 0 to 1 everywhere in this interface.
 */
class GUCEF_IMAGE_EXPORT_CPP CNormalVariance
{
    public:

    typedef GUCEF::vector< TPixelMapPtr > TPixelMapPtrVector;

    /** The length of an average normal, 0.9999, above which the normals count as equal */
    static const Float32 FlatLength;

    /** The roughness of a surface of 'roughness' whose unit normals have an average of the length 'averageLength' */
    static Float32 GetRoughness( Float32 roughness, Float32 averageLength );

    /**
     *  Makes the roughness that belongs to a normal map at the size of a level. Always call it with the pictures of the largest size
     *  that there is, also for the first level: a level that is made of a smaller one lacks the variance of what went before.
     *
     *  Every normal is scaled and brought to unit length before the average. The average has equal weights (a box filter), the
     *  roughness is averaged as the square of alpha, and the variance of the normals is added to that. The two pictures can differ
     *  in size and have to cover the same texture coordinates.
     *
     *  @param normals red, green and blue are x, y and z. The z of a map that has none, as BC5 is decoded, follows from x and y
     *  @param normalsSigned false when the components are stored as 0 to 1, true when they are signed values
     *  @param normalScale the scale of x and y that the material has for the normal map
     *  @param roughness the picture of the roughness, GUCEF_NULL for a surface with one roughness everywhere
     *  @param roughnessChannel the channel of that picture, in its storage order
     *  @param roughnessFactor the factor of the material. It is part of the result, whose own factor is 1
     *  @param wrapMode what the filter sees beyond the edges
     *  @param result a picture of the target size with one channel (PSF_SINGLE_CHANNEL_GRAYSCALE) of DATATYPE_UINT8
     *  @param largestGain the most that the variance adds to the roughness of a texel; it tells whether a surface with one roughness
     *         needs a picture
     *  @return false, with 'result' and 'largestGain' unchanged, when a picture is not supported or a target side is 0
     */
    static bool MakeRoughness( const CPixelMap& normals    ,
                               bool normalsSigned          ,
                               Float32 normalScale         ,
                               const CPixelMap* roughness  ,
                               UInt32 roughnessChannel     ,
                               Float32 roughnessFactor     ,
                               TWrapMode wrapMode          ,
                               UInt32 targetWidth          ,
                               UInt32 targetHeight         ,
                               TPixelMapPtr& result        ,
                               Float32& largestGain        );

    /**
     *  As MakeRoughness() for a chain of mipmaps, whose sides are halved per level, rounded down and never below 1. Every level has
     *  the variance of the normals of the pictures as they come in. The levels are the same as those of a call per level, with the
     *  pictures read once.
     *
     *  @param levelCount the levels to make, that of the target size included; no more are made than CMipChainGenerator::GetLevelCount() gives
     *  @param levels the levels, the largest first
     *  @param largestGain the largest of all levels
     */
    static bool MakeRoughnessLevels( const CPixelMap& normals    ,
                                     bool normalsSigned          ,
                                     Float32 normalScale         ,
                                     const CPixelMap* roughness  ,
                                     UInt32 roughnessChannel     ,
                                     Float32 roughnessFactor     ,
                                     TWrapMode wrapMode          ,
                                     UInt32 targetWidth          ,
                                     UInt32 targetHeight         ,
                                     UInt32 levelCount           ,
                                     TPixelMapPtrVector& levels  ,
                                     Float32& largestGain        );

    private:

    CNormalVariance( void );
    ~CNormalVariance();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CNORMALVARIANCE_H ? */
