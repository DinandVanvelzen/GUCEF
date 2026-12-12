/*
 *  assetpluginUNREAL: Converts the light components of a level to lights of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H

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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  Converts a light component (Point, Spot, Directional, Rect) to a CAssetLight on a node: intensity in the units of the component to
 *  candela (lux for directional lights), colour (temperature or colour, linear), cone angles and attenuation radius. Approximations are
 *  counted in 'counts' (children per kind with a count attribute).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLightConverter
{
    public:

    /** The light node of the component, -1 when the class is not a light or the component cannot be converted */
    static Int32 AddLight( const CUnrealObjectProperties& component, const CORE::CString& className, bool isUe5, UInt32 componentNode, ASSETCONVERTER::CAssetScene& scene, CORE::CDataNode& counts );

    /** The candela of an intensity in the given units ("Unitless", "Candelas", "Lumens"), 'approximated' set when the units were guessed */
    static Float64 ToCandela( Float64 intensity, const CORE::CString& units, const CORE::CString& className, Float64 innerDegrees, Float64 outerDegrees, Float64 widthCm, Float64 heightCm, bool& approximated );

    /** The linear colour of a light component (colour, temperature) */
    static void LightColour( const CUnrealObjectProperties& component, Float32 out[ 3 ], bool& approximated );

    /** The linear colour of a black body temperature in kelvin */
    static void TemperatureColour( Float64 kelvin, Float64 out[ 3 ] );

    private:
    CUnrealLightConverter( void );      /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H ? */
