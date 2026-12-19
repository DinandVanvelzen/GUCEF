/*
 *  gucefMATERIAL: the constants of the shaders of the atmosphere and of the sky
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

#ifndef GUCEF_MATERIAL_CSKYCONSTANTS_H
#define GUCEF_MATERIAL_CSKYCONSTANTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The constants that the shaders of the atmosphere (GucefAtmosphereCommon.glsl) and of the sky (GucefSky_ps.glsl) take, made from
 *  the sky of a look. The shaders of the atmosphere work in kilometres, the sky is in metres.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CSkyConstants
{
    public:

    typedef CSceneLookDefinition::SSky TSky;

    /** The kinds of skyParams.x of GucefSky_ps.glsl */
    enum EKind
    {
        KIND_NONE = 0,
        KIND_ATMOSPHERE,
        KIND_GRADIENT,
        KIND_CUBE,
        KIND_EQUIRECTANGULAR,
        KIND_UNITY_PROCEDURAL
    };

    static const UInt32 AtmosphereConstantCount = 9;
    static const UInt32 SkyConstantCount = 10;

    static EKind GetKind( const TSky& sky );

    /** Whether a sky needs the tables of the atmosphere: the kind "atmosphere" and the kind "sphere" with coloursFromSun */
    static bool NeedsAtmosphere( const TSky& sky );

    /** Whether the parameters of the atmosphere are finite numbers that the shaders can use; 'problem' says why not */
    static bool ValidateAtmosphere( const TSky& sky, CORE::CString& problem );

    /** The atmosphere seen from 'cameraAltitude' metres, with an aerial perspective up to 'maxDistance' metres */
    static void GetAtmosphereConstants( const TSky& sky, Float32 cameraAltitude, Float32 maxDistance, const Float32 sunDirection[ 3 ], Float32 constants[ AtmosphereConstantCount ][ 4 ] );

    static const char* GetAtmosphereConstantName( UInt32 index );

    /** 'sunIlluminance' is that above the atmosphere per colour. A texture with 8 bits per channel 'isTextureEncoded' in sRGB */
    static void GetSkyConstants( const TSky& sky, const Float32 sunDirection[ 3 ], const Float32 sunIlluminance[ 3 ], Float32 exposure, bool withSunDisc, bool isTextureEncoded,
                                 Float32 constants[ SkyConstantCount ][ 4 ] );

    static const char* GetSkyConstantName( UInt32 index );

    private:

    CSkyConstants( void );      /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CSKYCONSTANTS_H ? */
