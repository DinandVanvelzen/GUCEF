/*
 *  reads the RenderSettings of a Unity scene (fog, ambient light, skybox, reflections, sun) into the environment of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#include "assetpluginUNITY_CUnityPostProcessConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPOSTPROCESSCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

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
 *  Converts the RenderSettings document of a scene into the environment of the scene:
 *
 *   - the fog (m_Fog, m_FogMode 1 linear, 2 exponential, 3 exponential squared, m_FogDensity, m_LinearFogStart, m_LinearFogEnd,
 *     m_FogColor): the densities carry over, Unity measures the distance in metres and the formulas are those of the
 *     intermediate;
 *   - the ambient light (m_AmbientMode): 0 the sky (the sky of the scene lights the scene, scaled by m_AmbientIntensity), 1 a
 *     gradient of sky, equator and ground colour (the mean of the three, the gradient is lost), 3 a flat colour, 4 a custom
 *     probe (the baked probe of the lighting data). The intensity applies to the sky mode only;
 *   - the skybox material (m_SkyboxMaterial): Skybox/Procedural (built-in 106, also the default skybox 10304) with its sun
 *     and atmosphere parameters, Skybox/Cubemap (103) and Skybox/Panoramic (108) as an equirectangular sky texture with its
 *     rotation and exposure (the cubemap asset is read as the latitude-longitude picture it was made from); the 6 sided
 *     skybox (104) and other shaders are reported;
 *   - the custom reflection (m_DefaultReflectionMode 1 with m_CustomReflection) as the cube of the sky light;
 *   - the sun (m_Sun, else the brightest directional light when the scene has a sky).
 *
 *  The reflection intensity is CUnityIndirectLightingConverter's. The fog, the sky and the ambient light of a volume (HDRP)
 *  win over the settings, and HDRP does not use the fog, the skybox and the ambient light of the settings at all: they stay
 *  in the source record of the environment, not applied.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityRenderSettingsReader
{
    public:

    /** The node of every object of the file by its file ID, as CUnityPrefabReader gives it */
    typedef GUCEF::map< Int64, Int32 > TObjectNodeMap;

    explicit CUnityRenderSettingsReader( CUnityProject& project );

    /** Converts the body of the RenderSettings document into the environment of the scene of the project. True when the environment changed */
    bool Convert( const CORE::CDataNode& renderSettings, const TObjectNodeMap& objectNodes, CUnityPostProcessConverter::EPipeline pipeline );

    /** The index in the scene of the texture of a file as the sky picture of 'usage'; made when it is not there yet */
    static Int32 FindOrAddSkyTexture( CUnityProject& project, const CORE::CString& vfsPath, ASSETCONVERTER::TTextureUsage usage, const CORE::CString& name );

    private:

    typedef GUCEF::map< CORE::CString, Float32 > TFloatMap;
    typedef GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > TColourMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TTextureMap;

    void ConvertFog( const CORE::CDataNode& renderSettings );
    void ConvertSkybox( const CORE::CDataNode& renderSettings, const CORE::CString& subject );
    void ConvertAmbient( const CORE::CDataNode& renderSettings );
    void ConvertReflection( const CORE::CDataNode& renderSettings );
    void ConvertSun( const CORE::CDataNode& renderSettings, const TObjectNodeMap& objectNodes );

    /** The shader (a built-in file ID) and the properties of the skybox material; false when the material is not in the package */
    bool ReadSkyMaterial( const CUnityReference& material, Int64& shaderId, CORE::CString& materialName, TFloatMap& floats, TColourMap& colours, TTextureMap& textures );

    CUnityRenderSettingsReader( const CUnityRenderSettingsReader& src );            /**< not implemented */
    CUnityRenderSettingsReader& operator=( const CUnityRenderSettingsReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H ? */
