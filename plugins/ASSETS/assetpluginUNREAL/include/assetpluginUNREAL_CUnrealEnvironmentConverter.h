/*
 *  assetpluginUNREAL: Converts the sky, fog and post process components of a level to the environment of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts SkyLight, ExponentialHeightFog, AtmosphericFog, SkyAtmosphere, VolumetricCloud and PostProcessVolume components to the
 *  environment of the scene (CAssetScene::environment). The settings that the environment cannot express are kept in its source
 *  node and named in 'note'.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealEnvironmentConverter
{
    public:

    /**
     *  True when the component was taken into the environment; 'note' names what was approximated.
     *
     *  @param ue5 true for a UE5 package: the units of the exposure limits, the defaults of the fog and of the post process
     *  @param volumeSize the full size in cm of the brush of a PostProcessVolume with bounds (scaled by the actor), NULL for none: the
     *         volume then stays with its node as data only, else it also becomes a look volume of the scene
     *  @param notConverted receives the names of the overridden post process settings that nothing applies
     */
    static bool Add( const CUnrealObjectProperties& component, const CORE::CString& className, const Float64 worldTranslation[ 3 ], Int32 node, ASSETCONVERTER::CAssetScene& scene, CORE::CString& note,
                     bool ue5 = true, const Float64* volumeSize = GUCEF_NULL, CORE::CString::StringVector* notConverted = GUCEF_NULL );

    /**
     *  The sky of a BP_Sky_Sphere actor of the engine content (its instance values) as the sky of the environment, kind "sphere".
     *  'sunReference' receives the object path of the directional light actor the sphere names, empty for none.
     */
    static void AddSkySphere( const CUnrealObjectProperties& actor, ASSETCONVERTER::CAssetScene& scene, CORE::CString& sunReference, CORE::CString& note );

    /** Whether a class is a post process volume or component */
    static bool IsPostProcessClass( const CORE::CString& className );

    /**
     *  Completes the environment when the scene is built: the sun of the atmosphere or sky sphere when it was not known yet (the
     *  directional light with the atmosphere flag, else the brightest one) and the disc of the sun from the light of the sun
     */
    static void Finish( ASSETCONVERTER::CAssetScene& scene );

    private:
    CUnrealEnvironmentConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H ? */
