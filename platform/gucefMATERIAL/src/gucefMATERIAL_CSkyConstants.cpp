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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATERIAL_CSKYCONSTANTS_H
#include "gucefMATERIAL_CSkyConstants.h"
#define GUCEF_MATERIAL_CSKYCONSTANTS_H
#endif /* GUCEF_MATERIAL_CSKYCONSTANTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 PerKilometre = 1000.0f;

const char* const AtmosphereConstantNames[ CSkyConstants::AtmosphereConstantCount ] = { "atmoRadii", "atmoRayleigh", "atmoMieScattering", "atmoMieExtinction", "atmoOzone", "atmoOzoneShape",
                                                                                        "atmoGround", "atmoView", "atmoSun" };
const char* const SkyConstantNames[ CSkyConstants::SkyConstantCount ] = { "skyParams", "skySun", "skySunIlluminance", "skyZenith", "skyHorizon", "skyGround", "skyLuminance",
                                                                          "skyUnity0", "skyUnity1", "skyUnity2" };

/*-------------------------------------------------------------------------*/

void
Set( Float32 constant[ 4 ], Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    constant[ 0 ] = x;
    constant[ 1 ] = y;
    constant[ 2 ] = z;
    constant[ 3 ] = w;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSkyConstants::AtmosphereConstantCount;
const UInt32 CSkyConstants::SkyConstantCount;

/*-------------------------------------------------------------------------*/

CSkyConstants::EKind
CSkyConstants::GetKind( const TSky& sky )
{GUCEF_TRACE;

    if ( NeedsAtmosphere( sky ) )
        return KIND_ATMOSPHERE;
    if ( "sphere" == sky.kind || "gradient" == sky.kind )
        return KIND_GRADIENT;
    if ( "cubemap" == sky.kind )
        return KIND_CUBE;
    if ( "equirect" == sky.kind )
        return KIND_EQUIRECTANGULAR;
    return "unityProcedural" == sky.kind ? KIND_UNITY_PROCEDURAL : KIND_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CSkyConstants::NeedsAtmosphere( const TSky& sky )
{GUCEF_TRACE;

    return "atmosphere" == sky.kind || ( "sphere" == sky.kind && sky.coloursFromSun );
}

/*-------------------------------------------------------------------------*/

bool
CSkyConstants::ValidateAtmosphere( const TSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    const Float32 values[] = { sky.groundSphereRadius, sky.atmosphereHeight, sky.rayleighScaleHeight, sky.mieScaleHeight, sky.ozoneWidth,
                               sky.ozoneTipAltitude, sky.mieAnisotropy, sky.multiScattering };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( values ) / sizeof( values[ 0 ] ) ); ++i )
    {
        // the difference of a value that is not a finite number with itself is not zero
        if ( !( 0.0f == values[ i ] - values[ i ] ) )
        {
            problem = "a parameter of the atmosphere is not a finite number";
            return false;
        }
    }
    if ( !( sky.groundSphereRadius > 0.0f ) || !( sky.atmosphereHeight > 0.0f ) || !( sky.rayleighScaleHeight > 0.0f ) ||
         !( sky.mieScaleHeight > 0.0f ) || !( sky.ozoneWidth > 0.0f ) || sky.mieAnisotropy <= -1.0f || sky.mieAnisotropy >= 1.0f )
    {
        problem = "the radii, heights and the ozone width must be positive and the Mie anisotropy between -1 and 1";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CSkyConstants::GetAtmosphereConstantName( UInt32 index )
{GUCEF_TRACE;

    return index < AtmosphereConstantCount ? AtmosphereConstantNames[ index ] : "";
}

/*-------------------------------------------------------------------------*/

void
CSkyConstants::GetAtmosphereConstants( const TSky& sky, Float32 cameraAltitude, Float32 maxDistance, const Float32 sunDirection[ 3 ], Float32 constants[ AtmosphereConstantCount ][ 4 ] )
{GUCEF_TRACE;

    Set( constants[ 0 ], sky.groundSphereRadius / PerKilometre, ( sky.groundSphereRadius + sky.atmosphereHeight ) / PerKilometre, sky.rayleighScaleHeight / PerKilometre, sky.mieScaleHeight / PerKilometre );
    Set( constants[ 1 ], sky.rayleighScattering[ 0 ] * PerKilometre, sky.rayleighScattering[ 1 ] * PerKilometre, sky.rayleighScattering[ 2 ] * PerKilometre, 0.0f );
    Set( constants[ 2 ], sky.mieScattering[ 0 ] * PerKilometre, sky.mieScattering[ 1 ] * PerKilometre, sky.mieScattering[ 2 ] * PerKilometre, sky.mieAnisotropy );
    Set( constants[ 3 ], ( sky.mieScattering[ 0 ] + sky.mieAbsorption[ 0 ] ) * PerKilometre, ( sky.mieScattering[ 1 ] + sky.mieAbsorption[ 1 ] ) * PerKilometre,
         ( sky.mieScattering[ 2 ] + sky.mieAbsorption[ 2 ] ) * PerKilometre, 0.0f );
    Set( constants[ 4 ], sky.ozoneAbsorption[ 0 ] * PerKilometre, sky.ozoneAbsorption[ 1 ] * PerKilometre, sky.ozoneAbsorption[ 2 ] * PerKilometre, sky.multiScattering );
    Set( constants[ 5 ], sky.ozoneTipAltitude / PerKilometre, sky.ozoneWidth / PerKilometre, 0.0f, 0.0f );
    Set( constants[ 6 ], sky.groundAlbedo[ 0 ], sky.groundAlbedo[ 1 ], sky.groundAlbedo[ 2 ], 0.0f );
    Set( constants[ 7 ], cameraAltitude / PerKilometre, maxDistance / PerKilometre, 0.0f, 0.0f );
    Set( constants[ 8 ], sunDirection[ 0 ], sunDirection[ 1 ], sunDirection[ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

const char*
CSkyConstants::GetSkyConstantName( UInt32 index )
{GUCEF_TRACE;

    return index < SkyConstantCount ? SkyConstantNames[ index ] : "";
}

/*-------------------------------------------------------------------------*/

void
CSkyConstants::GetSkyConstants( const TSky& sky, const Float32 sunDirection[ 3 ], const Float32 sunIlluminance[ 3 ], Float32 exposure, bool withSunDisc, bool isTextureEncoded,
                                Float32 constants[ SkyConstantCount ][ 4 ] )
{GUCEF_TRACE;

    const EKind kind = GetKind( sky );
    const bool hasTexture = KIND_CUBE == kind || KIND_EQUIRECTANGULAR == kind;
    const bool hasStars = KIND_ATMOSPHERE == kind || KIND_GRADIENT == kind;
    const Float32 cosHalfDisc = sky.sunDiscAngle > 0.0f ? (Float32) cos( 0.5 * sky.sunDiscAngle ) : 1.0f;
    Set( constants[ 0 ], (Float32) kind, hasTexture ? sky.intensity * sky.textureIntensity : sky.intensity, sky.textureRotation, exposure );
    Set( constants[ 1 ], sunDirection[ 0 ], sunDirection[ 1 ], sunDirection[ 2 ], cosHalfDisc );
    Set( constants[ 2 ], sunIlluminance[ 0 ], sunIlluminance[ 1 ], sunIlluminance[ 2 ], withSunDisc ? sky.sunDiscLuminanceScale : 0.0f );
    Set( constants[ 3 ], sky.zenithColour[ 0 ], sky.zenithColour[ 1 ], sky.zenithColour[ 2 ], sky.horizonFalloff );
    Set( constants[ 4 ], sky.horizonColour[ 0 ], sky.horizonColour[ 1 ], sky.horizonColour[ 2 ], hasStars ? sky.starsBrightness : 0.0f );
    Set( constants[ 5 ], sky.groundColour[ 0 ], sky.groundColour[ 1 ], sky.groundColour[ 2 ], isTextureEncoded ? 1.0f : 0.0f );
    Set( constants[ 6 ], sky.skyLuminanceFactor[ 0 ], sky.skyLuminanceFactor[ 1 ], sky.skyLuminanceFactor[ 2 ], 0.0f );
    Set( constants[ 7 ], sky.unityProcedural[ 0 ], sky.unityProcedural[ 1 ], sky.unityProcedural[ 2 ], sky.unityProcedural[ 3 ] );
    Set( constants[ 8 ], sky.unitySkyTint[ 0 ], sky.unitySkyTint[ 1 ], sky.unitySkyTint[ 2 ], sky.unityProcedural[ 4 ] );
    Set( constants[ 9 ], sky.unityGroundColour[ 0 ], sky.unityGroundColour[ 1 ], sky.unityGroundColour[ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
