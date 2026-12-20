/*
 *  the converter of the fog, sky and cloud components of a Unity volume profile into the environment of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#include "AssetConverterLib_CAssetEnvironment.h"
#define ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#endif /* ASSETCONVERTERLIB_CASSETENVIRONMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts the environment components of an HDRP volume profile into a CAssetEnvironment:
 *   - Fog: exponential height fog. The density is 1 / meanFreePath at baseHeight; above it the density falls off so that it
 *     is a thousandth at maximumHeight (the scale height of HDRP is the layer depth divided by ln( 1000 )), which is
 *     fogHeightFalloff = ln( 1000 ) / ( maximumHeight - baseHeight ) per metre. The constant colour (or the tint when the
 *     colour follows the sky), maxFogDistance, the volumetric fog settings and the colour mode are kept in
 *     environment.source.unityFog.
 *   - VisualEnvironment: skyType (1 HDRI, 3 gradient, 4 physically based; 2 is the procedural sky of old versions, not
 *     converted), cloudType (1 cloud layer, 2 volumetric clouds), skyAmbientMode (dynamic: ambient light from the sky).
 *   - HDRISky: the cubemap as an equirectangular sky texture, rotation, intensity from the intensity mode (exposure,
 *     multiplier, lux).
 *   - GradientSky: top, middle and bottom colour.
 *   - PhysicallyBasedSky: ground sphere radius, scale heights of the air and aerosols, aerosol anisotropy, ground tint, the ozone layer. The
 *     scattering coefficients of the Earth stay: HDRP's air density, aerosol density and tint parameters are artistic scales
 *     whose relation to the coefficients is not measured, and are reported.
 *   - VolumetricClouds: bottom altitude, altitude range as thickness, density, shape and erosion factors, shadows; the cloud
 *     preset gives the coverage (sparse 0.3, cloudy 0.5, overcast 0.75, stormy 0.9: not measured).
 *  What is converted replaces the environment members; the sky of a profile of a higher priority replaces that of the one below.
 *  Names and values are those of the HDRP package as documented, not measured on a project; every such stand-in is reported.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityVolumeEnvironmentConverter
{
    public:

    /** A component of a profile: its class name and its body */
    typedef std::pair< CORE::CString, const CORE::CDataNode* > TComponent;
    typedef GUCEF::vector< TComponent > TComponentVector;

    explicit CUnityVolumeEnvironmentConverter( CUnityProject& project );

    /** Whether the component class is converted here (fog, the sky and cloud settings) */
    static bool IsEnvironmentComponent( const CORE::CString& name );

    /** Applies the environment components of one profile to the environment; 'subject' names the profile in the report. True when something was set */
    bool Convert( const TComponentVector& components, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );

    private:

    void ConvertFog( const CORE::CDataNode& fog, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );
    void ConvertHdriSky( const CORE::CDataNode& sky, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );
    void ConvertGradientSky( const CORE::CDataNode& sky, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );
    void ConvertPhysicallyBasedSky( const CORE::CDataNode& sky, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );
    void ConvertClouds( const CORE::CDataNode& clouds, const CORE::CString& subject, ASSETCONVERTER::CAssetEnvironment& environment );

    /** The factor of the sky from its intensity mode: exposure 2^EV, multiplier, lux the desired over the measured upper hemisphere lux */
    static Float32 GetSkyIntensity( const CORE::CDataNode& sky );

    CUnityVolumeEnvironmentConverter( const CUnityVolumeEnvironmentConverter& src );            /**< not implemented */
    CUnityVolumeEnvironmentConverter& operator=( const CUnityVolumeEnvironmentConverter& src ); /**< not implemented */

    CUnityProject& m_project;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H ? */
