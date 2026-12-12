/*
 *  pluginglueOGRE: the noise volumes of the volumetric clouds, made on the CPU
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The 3D noise textures that the cloud shader reads: a shape volume of Perlin-Worley noise with the Worley noise at
 *  different frequencies in the other channels, and a detail volume of Worley noise. Made once on the CPU with a seed,
 *  so the same seed gives the same texels on every machine, and tileable on all three axes. The texels are 8 bit
 *  RGBA, red fastest, then green, then blue (depth) after each other, ready for a 3D texture.
 *
 *  The shape volume has the Perlin-Worley noise in the red channel (the mean of a Perlin fbm and the Worley fbm of the
 *  green channel) and Worley fbm of increasing frequency in the other three; the detail volume has Worley fbm of four
 *  different frequency sets. A Worley value is one minus the distance to the closest feature point in cell units, so a
 *  texel is high near a feature point.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CCloudNoise
{
    public:

    typedef GUCEF::vector< UInt8 > TByteVector;

    static const UInt32 DefaultShapeSize = 128;     /**< the texels per side of the shape volume */
    static const UInt32 DefaultDetailSize = 32;     /**< the texels per side of the detail volume */

    /** A shape volume of 'size' texels per side: size^3 x 4 bytes */
    static bool GenerateShapeVolume( UInt32 seed, UInt32 size, TByteVector& texels, CORE::CString& problem );

    /** A detail volume of 'size' texels per side: size^3 x 4 bytes */
    static bool GenerateDetailVolume( UInt32 seed, UInt32 size, TByteVector& texels, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H ? */
