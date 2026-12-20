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
/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetSky.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetSky::CAssetSky( void )
    : groundSphereRadius( 6360000.0f )
    , atmosphereHeight( 60000.0f )
    , rayleighScaleHeight( 8000.0f )
    , mieScaleHeight( 1200.0f )
    , mieAnisotropy( 0.8f )
    , ozoneTipAltitude( 25000.0f )
    , ozoneWidth( 15000.0f )
    , multiScattering( 1.0f )
    , aerialPerspectiveScale( 1.0f )
    , aerialPerspectiveStart( 100.0f )
    , heightFogContribution( 1.0f )
    , groundSphereTopAtOrigin( true )
    , sunDiscAngle( 0.00934992f )
    , sunDiscLuminanceScale( 1.0f )
    , horizonFalloff( 3.0f )
    , coloursFromSun( false )
    , starsBrightness( 0.1f )
    , textureRotation( 0.0f )
    , textureIntensity( 1.0f )
    , sunElevation( 0.785398163f )
    , sunAzimuth( 0.0f )
    , clouds()
    , ambientFromSky( false )
    , lowerHemisphereBlack( false )
    , skyLightCubemap( -1 )
    , skyLightCubemapAngle( 0.0f )
    , skyLightIntensity( 1.0f )
    , skyLightRecaptureAngle( 0.0174532925f )
    , skyLightRecaptureInterval( 0.0f )
{GUCEF_TRACE;

    // the atmosphere of the Earth (Hillaire 2020), per metre
    rayleighScattering[ 0 ] = 5.8055e-6f; rayleighScattering[ 1 ] = 1.3558e-5f; rayleighScattering[ 2 ] = 3.31e-5f;
    mieScattering[ 0 ] = mieScattering[ 1 ] = mieScattering[ 2 ] = 3.996e-6f;
    mieAbsorption[ 0 ] = mieAbsorption[ 1 ] = mieAbsorption[ 2 ] = 4.44e-7f;
    ozoneAbsorption[ 0 ] = 6.5e-7f; ozoneAbsorption[ 1 ] = 1.881e-6f; ozoneAbsorption[ 2 ] = 8.5e-8f;
    groundAlbedo[ 0 ] = groundAlbedo[ 1 ] = groundAlbedo[ 2 ] = 0.402f;
    skyLuminanceFactor[ 0 ] = skyLuminanceFactor[ 1 ] = skyLuminanceFactor[ 2 ] = 1.0f;

    zenithColour[ 0 ] = 0.1f; zenithColour[ 1 ] = 0.3f; zenithColour[ 2 ] = 0.9f;
    horizonColour[ 0 ] = 0.5f; horizonColour[ 1 ] = 0.6f; horizonColour[ 2 ] = 0.7f;
    groundColour[ 0 ] = groundColour[ 1 ] = groundColour[ 2 ] = 0.2f;

    // the defaults of the procedural skybox of Unity
    unityProcedural[ 0 ] = 0.04f; unityProcedural[ 1 ] = 5.0f; unityProcedural[ 2 ] = 1.0f;
    unityProcedural[ 3 ] = 1.3f; unityProcedural[ 4 ] = 2.0f; unityProcedural[ 5 ] = 0.0f;
    unitySkyTint[ 0 ] = unitySkyTint[ 1 ] = unitySkyTint[ 2 ] = 0.5f;
    unityGroundColour[ 0 ] = 0.369f; unityGroundColour[ 1 ] = 0.349f; unityGroundColour[ 2 ] = 0.341f;

    lowerHemisphereColour[ 0 ] = lowerHemisphereColour[ 1 ] = lowerHemisphereColour[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSky::IsDefault( void ) const
{GUCEF_TRACE;

    CORE::CDataNode node( "sky", GUCEF_DATATYPE_OBJECT );
    Serialize( node );
    return CAssetValueCodec::IsEmptyNode( node );
}

/*-------------------------------------------------------------------------*/

bool
CAssetSky::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetSky d;
    typedef CAssetValueCodec C;

    C::WriteFloat( node, "groundSphereRadius", groundSphereRadius, d.groundSphereRadius );
    C::WriteFloat( node, "atmosphereHeight", atmosphereHeight, d.atmosphereHeight );
    C::WriteFloats( node, "rayleighScattering", rayleighScattering, d.rayleighScattering, 3 );
    C::WriteFloat( node, "rayleighScaleHeight", rayleighScaleHeight, d.rayleighScaleHeight );
    C::WriteFloats( node, "mieScattering", mieScattering, d.mieScattering, 3 );
    C::WriteFloats( node, "mieAbsorption", mieAbsorption, d.mieAbsorption, 3 );
    C::WriteFloat( node, "mieScaleHeight", mieScaleHeight, d.mieScaleHeight );
    C::WriteFloat( node, "mieAnisotropy", mieAnisotropy, d.mieAnisotropy );
    C::WriteFloats( node, "ozoneAbsorption", ozoneAbsorption, d.ozoneAbsorption, 3 );
    C::WriteFloat( node, "ozoneTipAltitude", ozoneTipAltitude, d.ozoneTipAltitude );
    C::WriteFloat( node, "ozoneWidth", ozoneWidth, d.ozoneWidth );
    C::WriteFloats( node, "groundAlbedo", groundAlbedo, d.groundAlbedo, 3 );
    C::WriteFloat( node, "multiScattering", multiScattering, d.multiScattering );
    C::WriteFloats( node, "skyLuminanceFactor", skyLuminanceFactor, d.skyLuminanceFactor, 3 );
    C::WriteFloat( node, "aerialPerspectiveScale", aerialPerspectiveScale, d.aerialPerspectiveScale );
    C::WriteFloat( node, "aerialPerspectiveStart", aerialPerspectiveStart, d.aerialPerspectiveStart );
    C::WriteFloat( node, "heightFogContribution", heightFogContribution, d.heightFogContribution );
    C::WriteBool( node, "groundSphereTopAtOrigin", groundSphereTopAtOrigin, d.groundSphereTopAtOrigin );
    C::WriteFloat( node, "sunDiscAngle", sunDiscAngle, d.sunDiscAngle );
    C::WriteFloat( node, "sunDiscLuminanceScale", sunDiscLuminanceScale, d.sunDiscLuminanceScale );

    C::WriteFloats( node, "zenithColour", zenithColour, d.zenithColour, 3 );
    C::WriteFloats( node, "horizonColour", horizonColour, d.horizonColour, 3 );
    C::WriteFloats( node, "groundColour", groundColour, d.groundColour, 3 );
    C::WriteFloat( node, "horizonFalloff", horizonFalloff, d.horizonFalloff );
    C::WriteBool( node, "coloursFromSun", coloursFromSun, d.coloursFromSun );
    C::WriteFloat( node, "starsBrightness", starsBrightness, d.starsBrightness );
    C::WriteFloat( node, "textureRotation", textureRotation, d.textureRotation );
    C::WriteFloat( node, "textureIntensity", textureIntensity, d.textureIntensity );

    C::WriteFloats( node, "unityProcedural", unityProcedural, d.unityProcedural, 6 );
    C::WriteFloats( node, "unitySkyTint", unitySkyTint, d.unitySkyTint, 3 );
    C::WriteFloats( node, "unityGroundColour", unityGroundColour, d.unityGroundColour, 3 );
    C::WriteFloat( node, "sunElevation", sunElevation, d.sunElevation );
    C::WriteFloat( node, "sunAzimuth", sunAzimuth, d.sunAzimuth );

    if ( !clouds.IsDefault() )
    {
        CORE::CDataNode* child = node.AddChild( "clouds", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == child || !clouds.Serialize( *child ) )
            return false;
    }
    C::WriteBool( node, "ambientFromSky", ambientFromSky, d.ambientFromSky );
    C::WriteFloats( node, "lowerHemisphereColour", lowerHemisphereColour, d.lowerHemisphereColour, 3 );
    C::WriteBool( node, "lowerHemisphereBlack", lowerHemisphereBlack, d.lowerHemisphereBlack );
    C::WriteInt32( node, "skyLightCubemap", skyLightCubemap, d.skyLightCubemap );
    C::WriteFloat( node, "skyLightCubemapAngle", skyLightCubemapAngle, d.skyLightCubemapAngle );
    C::WriteFloat( node, "skyLightIntensity", skyLightIntensity, d.skyLightIntensity );
    C::WriteFloat( node, "skyLightRecaptureAngle", skyLightRecaptureAngle, d.skyLightRecaptureAngle );
    C::WriteFloat( node, "skyLightRecaptureInterval", skyLightRecaptureInterval, d.skyLightRecaptureInterval );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSky::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetSky d;
    typedef CAssetValueCodec C;
    *this = d;

    groundSphereRadius = C::ReadFloat( node, "groundSphereRadius", d.groundSphereRadius );
    atmosphereHeight = C::ReadFloat( node, "atmosphereHeight", d.atmosphereHeight );
    C::ReadFloats( node, "rayleighScattering", rayleighScattering, d.rayleighScattering, 3 );
    rayleighScaleHeight = C::ReadFloat( node, "rayleighScaleHeight", d.rayleighScaleHeight );
    C::ReadFloats( node, "mieScattering", mieScattering, d.mieScattering, 3 );
    C::ReadFloats( node, "mieAbsorption", mieAbsorption, d.mieAbsorption, 3 );
    mieScaleHeight = C::ReadFloat( node, "mieScaleHeight", d.mieScaleHeight );
    mieAnisotropy = C::ReadFloat( node, "mieAnisotropy", d.mieAnisotropy );
    C::ReadFloats( node, "ozoneAbsorption", ozoneAbsorption, d.ozoneAbsorption, 3 );
    ozoneTipAltitude = C::ReadFloat( node, "ozoneTipAltitude", d.ozoneTipAltitude );
    ozoneWidth = C::ReadFloat( node, "ozoneWidth", d.ozoneWidth );
    C::ReadFloats( node, "groundAlbedo", groundAlbedo, d.groundAlbedo, 3 );
    multiScattering = C::ReadFloat( node, "multiScattering", d.multiScattering );
    C::ReadFloats( node, "skyLuminanceFactor", skyLuminanceFactor, d.skyLuminanceFactor, 3 );
    aerialPerspectiveScale = C::ReadFloat( node, "aerialPerspectiveScale", d.aerialPerspectiveScale );
    aerialPerspectiveStart = C::ReadFloat( node, "aerialPerspectiveStart", d.aerialPerspectiveStart );
    heightFogContribution = C::ReadFloat( node, "heightFogContribution", d.heightFogContribution );
    groundSphereTopAtOrigin = C::ReadBool( node, "groundSphereTopAtOrigin", d.groundSphereTopAtOrigin );
    sunDiscAngle = C::ReadFloat( node, "sunDiscAngle", d.sunDiscAngle );
    sunDiscLuminanceScale = C::ReadFloat( node, "sunDiscLuminanceScale", d.sunDiscLuminanceScale );

    C::ReadFloats( node, "zenithColour", zenithColour, d.zenithColour, 3 );
    C::ReadFloats( node, "horizonColour", horizonColour, d.horizonColour, 3 );
    C::ReadFloats( node, "groundColour", groundColour, d.groundColour, 3 );
    horizonFalloff = C::ReadFloat( node, "horizonFalloff", d.horizonFalloff );
    coloursFromSun = C::ReadBool( node, "coloursFromSun", d.coloursFromSun );
    starsBrightness = C::ReadFloat( node, "starsBrightness", d.starsBrightness );
    textureRotation = C::ReadFloat( node, "textureRotation", d.textureRotation );
    textureIntensity = C::ReadFloat( node, "textureIntensity", d.textureIntensity );

    C::ReadFloats( node, "unityProcedural", unityProcedural, d.unityProcedural, 6 );
    C::ReadFloats( node, "unitySkyTint", unitySkyTint, d.unitySkyTint, 3 );
    C::ReadFloats( node, "unityGroundColour", unityGroundColour, d.unityGroundColour, 3 );
    sunElevation = C::ReadFloat( node, "sunElevation", d.sunElevation );
    sunAzimuth = C::ReadFloat( node, "sunAzimuth", d.sunAzimuth );

    const CORE::CDataNode* cloudNode = node.FindChild( "clouds" );
    if ( GUCEF_NULL != cloudNode && !clouds.Deserialize( *cloudNode ) )
        return false;
    ambientFromSky = C::ReadBool( node, "ambientFromSky", d.ambientFromSky );
    C::ReadFloats( node, "lowerHemisphereColour", lowerHemisphereColour, d.lowerHemisphereColour, 3 );
    lowerHemisphereBlack = C::ReadBool( node, "lowerHemisphereBlack", d.lowerHemisphereBlack );
    skyLightCubemap = C::ReadInt32( node, "skyLightCubemap", d.skyLightCubemap );
    skyLightCubemapAngle = C::ReadFloat( node, "skyLightCubemapAngle", d.skyLightCubemapAngle );
    skyLightIntensity = C::ReadFloat( node, "skyLightIntensity", d.skyLightIntensity );
    skyLightRecaptureAngle = C::ReadFloat( node, "skyLightRecaptureAngle", d.skyLightRecaptureAngle );
    skyLightRecaptureInterval = C::ReadFloat( node, "skyLightRecaptureInterval", d.skyLightRecaptureInterval );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
