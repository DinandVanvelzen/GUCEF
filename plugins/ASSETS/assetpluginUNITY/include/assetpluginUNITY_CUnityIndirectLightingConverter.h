/*
 *  the converter of the scale of the indirect lighting of Unity: the reflection intensity of the scene and the HDRP indirect lighting controller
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H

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

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#include "AssetConverterLib_CAssetLookSettings.h"
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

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
 *  Fills the indirect lighting scale of a CAssetLookSettings (OVERRIDE_INDIRECT, indirectDiffuseIntensity,
 *  reflectionIntensity) from the two places where Unity keeps it:
 *   - the RenderSettings of a scene: m_ReflectionIntensity scales the reflections of the skybox or the custom reflection
 *     cubemap. A value of 1 is the default and sets nothing.
 *   - the IndirectLightingController of an HDRP volume profile. Its parameters are VolumeParameters, mappings with
 *     m_OverrideState and m_Value, and only an overridden parameter counts. The diffuse scale is read from
 *     indirectDiffuseLightingMultiplier, else from indirectDiffuseIntensity; the reflection scale from
 *     reflectionLightingMultiplier, else from indirectSpecularIntensity. The names are those of the HDRP versions that
 *     the converter knows from their documentation, not measured on a project.
 *  Unity has no colour for the indirect lighting: indirectDiffuseColour is left at white. What has no counterpart goes in
 *  look.notConverted: reflectionProbeIntensityMultiplier (the scale of the reflection probes alone) and the lighting
 *  layer masks (indirectDiffuseLightingLayers, reflectionLightingLayers) that an overridden parameter sets.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityIndirectLightingConverter
{
    public:

    /** The RenderSettings document body of a scene; true when it set a scale */
    static bool ConvertRenderSettings( const CORE::CDataNode& renderSettings, ASSETCONVERTER::CAssetLookSettings& look );

    /** The body of a volume component document (a MonoBehaviour of a profile); true when it holds an overridden indirect lighting parameter */
    static bool ConvertVolumeComponent( const CORE::CDataNode& component, ASSETCONVERTER::CAssetLookSettings& look );

    private:

    CUnityIndirectLightingConverter( void );
    ~CUnityIndirectLightingConverter();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H ? */
