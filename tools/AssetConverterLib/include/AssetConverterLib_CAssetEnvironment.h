/*
 *  AssetConverterLib: the environment of a scene: ambient light, background, fog and sky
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

#ifndef ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#define ASSETCONVERTERLIB_CASSETENVIRONMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#include "AssetConverterLib_CAssetLookSettings.h"
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKY_H
#include "AssetConverterLib_CAssetSky.h"
#define ASSETCONVERTERLIB_CASSETSKY_H
#endif /* ASSETCONVERTERLIB_CASSETSKY_H ? */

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

/**
 *  The environment of a scene: ambient colour, background colour, fog, the sun, the sky and the look (exposure,
 *  tonemapping, grading). Lengths are metres and densities are per metre, along the up axis of the scene, so the
 *  normalisation leaves the values alone. Colours are linear; in a scene with physical lighting units the fog colour is
 *  the inscattering luminance in nits. 'source' holds the settings of the source as they were read (fog, atmosphere,
 *  clouds, sky light, post process) for the sidecar. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetEnvironment
{
    public:

    enum EFogMode
    {
        FOGMODE_NONE = 0,
        FOGMODE_EXP     ,
        FOGMODE_EXP2    ,
        FOGMODE_LINEAR
    };

    bool hasAmbient;
    Float32 ambientColour[ 3 ];     /**< linear, the intensity applied */
    bool hasAmbientSH;              /**< the baked ambient probe of the source (Unity LightingData) is known */
    Float32 ambientSH[ 27 ];        /**< the ambient probe: spherical harmonics irradiance, red 9, green 9, blue 9, in the axes of the source */
    bool hasBackground;
    Float32 backgroundColour[ 3 ];  /**< linear */
    EFogMode fogMode;
    Float32 fogColour[ 3 ];         /**< linear */
    Float32 fogDensity;             /**< per metre, natural exponent (exp, exp2) */
    Float32 fogStart;               /**< metres (linear and exp) */
    Float32 fogEnd;                 /**< metres (linear) */
    Float32 fogHeight;              /**< metres along the up axis of the scene, relative to the scene origin */
    Float32 fogHeightFalloff;       /**< per metre; 0: not height based */
    Float32 fogMaxOpacity;          /**< 0..1 */
    Float32 fogDirectionalInscattering[ 3 ];   /**< the inscattering towards the sun, linear; zero: none */
    Float32 fogDirectionalExponent;            /**< the sharpness of the lobe towards the sun */
    Float32 fogDirectionalStart;               /**< metres from the camera where the directional inscattering starts */
    Float32 fogSecondDensity;                  /**< the second exponential height fog layer, per metre; 0: none */
    Float32 fogSecondHeightFalloff;            /**< per metre */
    Float32 fogSecondHeightOffset;             /**< metres from fogHeight */
    Int32 sunNode;                  /**< the node of the directional light that is the sun; -1: none */
    CORE::CString skyKind;          /**< "", "atmosphere", "cubemap", "sphere", "gradient", "equirect", "unityProcedural" or "mesh" (the sky is a mesh of the scene) */
    Int32 skyTexture;               /**< index into CAssetScene::textures; -1: none */
    Float32 skyIntensity;
    CORE::CString lightingUnits;    /**< "physical" (lights in candela and lux, emissive in nits, an exposure applies) or "relative"; "": relative */
    CAssetLookSettings look;        /**< the look that applies without a volume, only the groups the source set */
    CAssetSky sky;                  /**< the parameters behind skyKind */
    CORE::CDataNode source;         /**< the settings of the source as they were read */

    CAssetEnvironment( void );

    /** Whether nothing is set (the look, the sky and the added fog values at their defaults too): the sidecar writes an environment only when it is not empty */
    bool IsEmpty( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; absent entries keep their value */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETENVIRONMENT_H ? */
