/*
 *  assetpluginUNREAL: Converts the PostProcessSettings of a volume, component or camera to the look settings of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#include "AssetConverterLib_CAssetLookSettings.h"
#define ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKSETTINGS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a PostProcessSettings struct (the bOverride_X flags and the values) into CAssetLookSettings. Only the settings
 *  with their override flag set count; an overridden setting without a stored value has the default value of the engine.
 *
 *  Exposure: Min and Max brightness are EV100 in UE5 packages and luminance in cd/m2 in UE4 packages (EV100 = log2( L x 100 /
 *  12.5 )); equal limits are a fixed exposure; the Manual method is the EV100 of the physical camera (aperture, shutter speed,
 *  ISO) when AutoExposureApplyPhysicalCameraExposure holds, else 0; AutoExposureBias is the compensation in EV. Film*,
 *  white balance, the colour grading vectors, scene colour tint, bloom intensity, threshold and method and the vignette
 *  intensity are taken over with the semantics of the engine. IndirectLightingColor and IndirectLightingIntensity scale the
 *  baked indirect diffuse lighting (lightmaps, volumetric lightmap probes) and become indirectDiffuseColour and
 *  indirectDiffuseIntensity with OVERRIDE_INDIRECT. The overridden settings that nothing applies are listed by
 *  name in CAssetLookSettings::notConverted.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealPostProcessConverter
{
    public:

    /**
     *  @param settings the PostProcessSettings struct node of a property tree, NULL for none
     *  @param ue5 true for a UE5 package
     *  @param look receives the look; on return 'overrides' says which groups were set
     *  @return the number of overridden settings that were taken into the look
     */
    static UInt32 Convert( const CORE::CDataNode* settings, bool ue5, ASSETCONVERTER::CAssetLookSettings& look );

    /** EV100 of a physical camera: log2( N^2 / t ) - log2( ISO / 100 ), with the shutter speed given in 1 / t */
    static Float32 CameraEv100( Float64 fstop, Float64 shutterSpeed, Float64 iso );

    /** EV100 of an average luminance in cd/m2: log2( L x 100 / 12.5 ) */
    static Float32 LuminanceToEv100( Float64 luminance );

    private:

    CUnrealPostProcessConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H ? */
