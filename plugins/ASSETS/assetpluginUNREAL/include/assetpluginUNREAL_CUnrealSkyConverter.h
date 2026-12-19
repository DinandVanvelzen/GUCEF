/*
 *  assetpluginUNREAL: Converts the sky atmosphere, clouds, sky sphere and sky light components of a level to the sky of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKY_H
#include "AssetConverterLib_CAssetSky.h"
#define ASSETCONVERTERLIB_CASSETSKY_H
#endif /* ASSETCONVERTERLIB_CASSETSKY_H ? */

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
 *  Converts the sky related components of Unreal to CAssetSky. The atmosphere of Unreal is stored per kilometre: lengths
 *  become metres and coefficients per metre, so a scattering colour times its scale is divided by 1000. The values that the
 *  properties do not state are those of the SkyAtmosphere component (the Earth).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSkyConverter
{
    public:

    /**
     *  SkyAtmosphere (legacy false) or the AtmosphericFog of UE4 (legacy true). The legacy model maps to the Earth atmosphere:
     *  DensityMultiplier scales the scattering, SunMultiplier the sun disc; 'note' names what is approximated.
     */
    static void ConvertAtmosphere( const CUnrealObjectProperties& component, bool legacy, ASSETCONVERTER::CAssetSky& sky, CORE::CString& note );

    /** VolumetricCloud: the layer altitude and height; a cloud material that is not the default one is kept by name and named in 'note' */
    static void ConvertClouds( const CUnrealObjectProperties& component, ASSETCONVERTER::CAssetSky& sky, CORE::CString& note );

    /**
     *  The saved properties of a BP_Sky_Sphere actor (names with spaces). 'sunReference' receives the path of the directional light
     *  actor that the sphere follows, empty for none; 'note' names what is approximated.
     */
    static void ConvertSkySphere( const CUnrealObjectProperties& actor, ASSETCONVERTER::CAssetSky& sky, CORE::CString& sunReference, CORE::CString& note );

    /** SkyLight: the capture of the sky as ambient and reflections, and the colour of the lower hemisphere */
    static void ConvertSkyLight( const CUnrealObjectProperties& component, ASSETCONVERTER::CAssetSky& sky );

    /** Whether a Blueprint class path is the sky sphere of the engine content */
    static bool IsSkySphereClassPath( const CORE::CString& classPath );

    /** The radius in cm above which a mesh with only unlit materials is a sky mesh (a dome or sphere that surrounds the level) */
    static const Float64 SkyMeshMinRadius;

    /**
     *  Whether a static mesh placed with the world scale 'worldScale' (the largest axis scale along the node chain) is a sky mesh: the
     *  world radius of its bounds (the length of the box extent times the scale) is above SkyMeshMinRadius and every material is unlit
     */
    static bool IsSkyMesh( const Float64 boundsExtent[ 3 ], Float64 worldScale, bool allMaterialsUnlit );

    private:

    CUnrealSkyConverter( void );    /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H ? */
