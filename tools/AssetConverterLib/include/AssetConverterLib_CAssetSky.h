/*
 *  AssetConverterLib: the parameters of the sky of a scene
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
#ifndef ASSETCONVERTERLIB_CASSETSKY_H
#define ASSETCONVERTERLIB_CASSETSKY_H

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

#ifndef ASSETCONVERTERLIB_CASSETCLOUDLAYER_H
#include "AssetConverterLib_CAssetCloudLayer.h"
#define ASSETCONVERTERLIB_CASSETCLOUDLAYER_H
#endif /* ASSETCONVERTERLIB_CASSETCLOUDLAYER_H ? */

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
 *  The parameters behind CAssetEnvironment::skyKind: the atmosphere (a ground sphere with Rayleigh, Mie and ozone layers, the
 *  model of Unreal SkyAtmosphere and Unity PhysicallyBasedSky), the colours of a gradient or sky sphere, the textures of
 *  a cube or equirectangular sky (the texture itself is CAssetEnvironment::skyTexture), the Unity procedural sky, the
 *  sun disc and the clouds. Lengths are metres and coefficients are per metre, so the normalisation leaves them alone.
 *  The defaults are those of the atmosphere of the Earth. A value type; Serialize() writes only the values that differ
 *  from the defaults of the constructor.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSky
{
    public:

    Float32 m_groundSphereRadius;             /**< metres */
    Float32 m_atmosphereHeight;               /**< metres */
    Float32 m_rayleighScattering[ 3 ];        /**< per metre, per colour channel */
    Float32 m_rayleighScaleHeight;            /**< metres */
    Float32 m_mieScattering[ 3 ];             /**< per metre */
    Float32 m_mieAbsorption[ 3 ];             /**< per metre */
    Float32 m_mieScaleHeight;                 /**< metres */
    Float32 m_mieAnisotropy;                  /**< -1..1 */
    Float32 m_ozoneAbsorption[ 3 ];           /**< per metre at the tip of the tent profile */
    Float32 m_ozoneTipAltitude;               /**< metres */
    Float32 m_ozoneWidth;                     /**< metres, the half width of the tent profile */
    Float32 m_groundAlbedo[ 3 ];              /**< linear */
    Float32 m_multiScattering;                /**< factor on the multiple scattering */
    Float32 m_skyLuminanceFactor[ 3 ];
    Float32 m_aerialPerspectiveScale;         /**< factor on the view distance of the aerial perspective */
    Float32 m_aerialPerspectiveStart;         /**< metres from the camera */
    Float32 m_heightFogContribution;          /**< 0..1 */
    bool m_groundSphereTopAtOrigin;           /**< the surface of the ground sphere is at the origin of the scene, otherwise at the node of the sky */
    Float32 m_sunDiscAngle;                   /**< radians, the full angle of the disc */
    Float32 m_sunDiscLuminanceScale;

    Float32 m_zenithColour[ 3 ];              /**< gradient and sphere skies, linear */
    Float32 m_horizonColour[ 3 ];
    Float32 m_groundColour[ 3 ];
    Float32 m_horizonFalloff;
    bool m_coloursFromSun;                    /**< the colours follow the height of the sun (the model of the runtime stands in for the curves of the source) */
    Float32 m_starsBrightness;
    Float32 m_textureRotation;                /**< radians about the up axis: cube and equirectangular skies */
    Float32 m_textureIntensity;               /**< nits per texel value in a physical scene, a factor in a relative scene */

    Float32 m_unityProcedural[ 6 ];           /**< sun size, sun size convergence, atmosphere thickness, exposure, sun disk mode, unused */
    Float32 m_unitySkyTint[ 3 ];
    Float32 m_unityGroundColour[ 3 ];
    Float32 m_sunElevation;                   /**< radians; used when the environment has no sun node */
    Float32 m_sunAzimuth;                     /**< radians */

    CAssetCloudLayer m_clouds;
    bool m_ambientFromSky;                    /**< the ambient light and the reflections come from the sky as it is drawn */
    Float32 m_lowerHemisphereColour[ 3 ];     /**< linear */
    bool m_lowerHemisphereBlack;
    Int32 m_skyLightCubemap;                  /**< index into CAssetScene::textures of the cube the sky light is made of instead of the sky as drawn; -1: the sky */
    Float32 m_skyLightCubemapAngle;           /**< radians about the up axis, as textureRotation */
    Float32 m_skyLightIntensity;              /**< factor on the diffuse and the reflected sky light */
    Float32 m_skyLightRecaptureAngle;         /**< radians the sun may move before the sky light is captured again */
    Float32 m_skyLightRecaptureInterval;      /**< seconds after which the sky light is captured again whatever changed; 0: only on a change */

    CAssetSky( void );

    /** Whether every value is the default: Serialize() writes nothing then */
    bool IsDefault( void ) const;

    /** Writes the values that differ from the defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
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

#endif /* ASSETCONVERTERLIB_CASSETSKY_H ? */
