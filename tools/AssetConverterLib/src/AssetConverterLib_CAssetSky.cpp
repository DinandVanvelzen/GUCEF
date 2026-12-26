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
    : m_groundSphereRadius( 6360000.0f )
    , m_atmosphereHeight( 60000.0f )
    , m_rayleighScaleHeight( 8000.0f )
    , m_mieScaleHeight( 1200.0f )
    , m_mieAnisotropy( 0.8f )
    , m_ozoneTipAltitude( 25000.0f )
    , m_ozoneWidth( 15000.0f )
    , m_multiScattering( 1.0f )
    , m_aerialPerspectiveScale( 1.0f )
    , m_aerialPerspectiveStart( 100.0f )
    , m_heightFogContribution( 1.0f )
    , m_groundSphereTopAtOrigin( true )
    , m_sunDiscAngle( 0.00934992f )
    , m_sunDiscLuminanceScale( 1.0f )
    , m_horizonFalloff( 3.0f )
    , m_coloursFromSun( false )
    , m_starsBrightness( 0.1f )
    , m_textureRotation( 0.0f )
    , m_textureIntensity( 1.0f )
    , m_sunElevation( 0.785398163f )
    , m_sunAzimuth( 0.0f )
    , m_clouds()
    , m_ambientFromSky( false )
    , m_lowerHemisphereBlack( false )
    , m_skyLightCubemap( -1 )
    , m_skyLightCubemapAngle( 0.0f )
    , m_skyLightIntensity( 1.0f )
    , m_skyLightRecaptureAngle( 0.0174532925f )
    , m_skyLightRecaptureInterval( 0.0f )
{GUCEF_TRACE;

    // the atmosphere of the Earth (Hillaire 2020), per metre
    m_rayleighScattering[ 0 ] = 5.8055e-6f; m_rayleighScattering[ 1 ] = 1.3558e-5f; m_rayleighScattering[ 2 ] = 3.31e-5f;
    m_mieScattering[ 0 ] = m_mieScattering[ 1 ] = m_mieScattering[ 2 ] = 3.996e-6f;
    m_mieAbsorption[ 0 ] = m_mieAbsorption[ 1 ] = m_mieAbsorption[ 2 ] = 4.44e-7f;
    m_ozoneAbsorption[ 0 ] = 6.5e-7f; m_ozoneAbsorption[ 1 ] = 1.881e-6f; m_ozoneAbsorption[ 2 ] = 8.5e-8f;
    m_groundAlbedo[ 0 ] = m_groundAlbedo[ 1 ] = m_groundAlbedo[ 2 ] = 0.402f;
    m_skyLuminanceFactor[ 0 ] = m_skyLuminanceFactor[ 1 ] = m_skyLuminanceFactor[ 2 ] = 1.0f;

    m_zenithColour[ 0 ] = 0.1f; m_zenithColour[ 1 ] = 0.3f; m_zenithColour[ 2 ] = 0.9f;
    m_horizonColour[ 0 ] = 0.5f; m_horizonColour[ 1 ] = 0.6f; m_horizonColour[ 2 ] = 0.7f;
    m_groundColour[ 0 ] = m_groundColour[ 1 ] = m_groundColour[ 2 ] = 0.2f;

    // the defaults of the procedural skybox of Unity
    m_unityProcedural[ 0 ] = 0.04f; m_unityProcedural[ 1 ] = 5.0f; m_unityProcedural[ 2 ] = 1.0f;
    m_unityProcedural[ 3 ] = 1.3f; m_unityProcedural[ 4 ] = 2.0f; m_unityProcedural[ 5 ] = 0.0f;
    m_unitySkyTint[ 0 ] = m_unitySkyTint[ 1 ] = m_unitySkyTint[ 2 ] = 0.5f;
    m_unityGroundColour[ 0 ] = 0.369f; m_unityGroundColour[ 1 ] = 0.349f; m_unityGroundColour[ 2 ] = 0.341f;

    m_lowerHemisphereColour[ 0 ] = m_lowerHemisphereColour[ 1 ] = m_lowerHemisphereColour[ 2 ] = 0.0f;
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

    C::WriteFloat( node, "groundSphereRadius", m_groundSphereRadius, d.m_groundSphereRadius );
    C::WriteFloat( node, "atmosphereHeight", m_atmosphereHeight, d.m_atmosphereHeight );
    C::WriteFloats( node, "rayleighScattering", m_rayleighScattering, d.m_rayleighScattering, 3 );
    C::WriteFloat( node, "rayleighScaleHeight", m_rayleighScaleHeight, d.m_rayleighScaleHeight );
    C::WriteFloats( node, "mieScattering", m_mieScattering, d.m_mieScattering, 3 );
    C::WriteFloats( node, "mieAbsorption", m_mieAbsorption, d.m_mieAbsorption, 3 );
    C::WriteFloat( node, "mieScaleHeight", m_mieScaleHeight, d.m_mieScaleHeight );
    C::WriteFloat( node, "mieAnisotropy", m_mieAnisotropy, d.m_mieAnisotropy );
    C::WriteFloats( node, "ozoneAbsorption", m_ozoneAbsorption, d.m_ozoneAbsorption, 3 );
    C::WriteFloat( node, "ozoneTipAltitude", m_ozoneTipAltitude, d.m_ozoneTipAltitude );
    C::WriteFloat( node, "ozoneWidth", m_ozoneWidth, d.m_ozoneWidth );
    C::WriteFloats( node, "groundAlbedo", m_groundAlbedo, d.m_groundAlbedo, 3 );
    C::WriteFloat( node, "multiScattering", m_multiScattering, d.m_multiScattering );
    C::WriteFloats( node, "skyLuminanceFactor", m_skyLuminanceFactor, d.m_skyLuminanceFactor, 3 );
    C::WriteFloat( node, "aerialPerspectiveScale", m_aerialPerspectiveScale, d.m_aerialPerspectiveScale );
    C::WriteFloat( node, "aerialPerspectiveStart", m_aerialPerspectiveStart, d.m_aerialPerspectiveStart );
    C::WriteFloat( node, "heightFogContribution", m_heightFogContribution, d.m_heightFogContribution );
    C::WriteBool( node, "groundSphereTopAtOrigin", m_groundSphereTopAtOrigin, d.m_groundSphereTopAtOrigin );
    C::WriteFloat( node, "sunDiscAngle", m_sunDiscAngle, d.m_sunDiscAngle );
    C::WriteFloat( node, "sunDiscLuminanceScale", m_sunDiscLuminanceScale, d.m_sunDiscLuminanceScale );

    C::WriteFloats( node, "zenithColour", m_zenithColour, d.m_zenithColour, 3 );
    C::WriteFloats( node, "horizonColour", m_horizonColour, d.m_horizonColour, 3 );
    C::WriteFloats( node, "groundColour", m_groundColour, d.m_groundColour, 3 );
    C::WriteFloat( node, "horizonFalloff", m_horizonFalloff, d.m_horizonFalloff );
    C::WriteBool( node, "coloursFromSun", m_coloursFromSun, d.m_coloursFromSun );
    C::WriteFloat( node, "starsBrightness", m_starsBrightness, d.m_starsBrightness );
    C::WriteFloat( node, "textureRotation", m_textureRotation, d.m_textureRotation );
    C::WriteFloat( node, "textureIntensity", m_textureIntensity, d.m_textureIntensity );

    C::WriteFloats( node, "unityProcedural", m_unityProcedural, d.m_unityProcedural, 6 );
    C::WriteFloats( node, "unitySkyTint", m_unitySkyTint, d.m_unitySkyTint, 3 );
    C::WriteFloats( node, "unityGroundColour", m_unityGroundColour, d.m_unityGroundColour, 3 );
    C::WriteFloat( node, "sunElevation", m_sunElevation, d.m_sunElevation );
    C::WriteFloat( node, "sunAzimuth", m_sunAzimuth, d.m_sunAzimuth );

    if ( !m_clouds.IsDefault() )
    {
        CORE::CDataNode* child = node.AddChild( "clouds", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == child || !m_clouds.Serialize( *child ) )
            return false;
    }
    C::WriteBool( node, "ambientFromSky", m_ambientFromSky, d.m_ambientFromSky );
    C::WriteFloats( node, "lowerHemisphereColour", m_lowerHemisphereColour, d.m_lowerHemisphereColour, 3 );
    C::WriteBool( node, "lowerHemisphereBlack", m_lowerHemisphereBlack, d.m_lowerHemisphereBlack );
    C::WriteInt32( node, "skyLightCubemap", m_skyLightCubemap, d.m_skyLightCubemap );
    C::WriteFloat( node, "skyLightCubemapAngle", m_skyLightCubemapAngle, d.m_skyLightCubemapAngle );
    C::WriteFloat( node, "skyLightIntensity", m_skyLightIntensity, d.m_skyLightIntensity );
    C::WriteFloat( node, "skyLightRecaptureAngle", m_skyLightRecaptureAngle, d.m_skyLightRecaptureAngle );
    C::WriteFloat( node, "skyLightRecaptureInterval", m_skyLightRecaptureInterval, d.m_skyLightRecaptureInterval );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSky::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetSky d;
    typedef CAssetValueCodec C;
    *this = d;

    m_groundSphereRadius = C::ReadFloat( node, "groundSphereRadius", d.m_groundSphereRadius );
    m_atmosphereHeight = C::ReadFloat( node, "atmosphereHeight", d.m_atmosphereHeight );
    C::ReadFloats( node, "rayleighScattering", m_rayleighScattering, d.m_rayleighScattering, 3 );
    m_rayleighScaleHeight = C::ReadFloat( node, "rayleighScaleHeight", d.m_rayleighScaleHeight );
    C::ReadFloats( node, "mieScattering", m_mieScattering, d.m_mieScattering, 3 );
    C::ReadFloats( node, "mieAbsorption", m_mieAbsorption, d.m_mieAbsorption, 3 );
    m_mieScaleHeight = C::ReadFloat( node, "mieScaleHeight", d.m_mieScaleHeight );
    m_mieAnisotropy = C::ReadFloat( node, "mieAnisotropy", d.m_mieAnisotropy );
    C::ReadFloats( node, "ozoneAbsorption", m_ozoneAbsorption, d.m_ozoneAbsorption, 3 );
    m_ozoneTipAltitude = C::ReadFloat( node, "ozoneTipAltitude", d.m_ozoneTipAltitude );
    m_ozoneWidth = C::ReadFloat( node, "ozoneWidth", d.m_ozoneWidth );
    C::ReadFloats( node, "groundAlbedo", m_groundAlbedo, d.m_groundAlbedo, 3 );
    m_multiScattering = C::ReadFloat( node, "multiScattering", d.m_multiScattering );
    C::ReadFloats( node, "skyLuminanceFactor", m_skyLuminanceFactor, d.m_skyLuminanceFactor, 3 );
    m_aerialPerspectiveScale = C::ReadFloat( node, "aerialPerspectiveScale", d.m_aerialPerspectiveScale );
    m_aerialPerspectiveStart = C::ReadFloat( node, "aerialPerspectiveStart", d.m_aerialPerspectiveStart );
    m_heightFogContribution = C::ReadFloat( node, "heightFogContribution", d.m_heightFogContribution );
    m_groundSphereTopAtOrigin = C::ReadBool( node, "groundSphereTopAtOrigin", d.m_groundSphereTopAtOrigin );
    m_sunDiscAngle = C::ReadFloat( node, "sunDiscAngle", d.m_sunDiscAngle );
    m_sunDiscLuminanceScale = C::ReadFloat( node, "sunDiscLuminanceScale", d.m_sunDiscLuminanceScale );

    C::ReadFloats( node, "zenithColour", m_zenithColour, d.m_zenithColour, 3 );
    C::ReadFloats( node, "horizonColour", m_horizonColour, d.m_horizonColour, 3 );
    C::ReadFloats( node, "groundColour", m_groundColour, d.m_groundColour, 3 );
    m_horizonFalloff = C::ReadFloat( node, "horizonFalloff", d.m_horizonFalloff );
    m_coloursFromSun = C::ReadBool( node, "coloursFromSun", d.m_coloursFromSun );
    m_starsBrightness = C::ReadFloat( node, "starsBrightness", d.m_starsBrightness );
    m_textureRotation = C::ReadFloat( node, "textureRotation", d.m_textureRotation );
    m_textureIntensity = C::ReadFloat( node, "textureIntensity", d.m_textureIntensity );

    C::ReadFloats( node, "unityProcedural", m_unityProcedural, d.m_unityProcedural, 6 );
    C::ReadFloats( node, "unitySkyTint", m_unitySkyTint, d.m_unitySkyTint, 3 );
    C::ReadFloats( node, "unityGroundColour", m_unityGroundColour, d.m_unityGroundColour, 3 );
    m_sunElevation = C::ReadFloat( node, "sunElevation", d.m_sunElevation );
    m_sunAzimuth = C::ReadFloat( node, "sunAzimuth", d.m_sunAzimuth );

    const CORE::CDataNode* cloudNode = node.FindChild( "clouds" );
    if ( GUCEF_NULL != cloudNode && !m_clouds.Deserialize( *cloudNode ) )
        return false;
    m_ambientFromSky = C::ReadBool( node, "ambientFromSky", d.m_ambientFromSky );
    C::ReadFloats( node, "lowerHemisphereColour", m_lowerHemisphereColour, d.m_lowerHemisphereColour, 3 );
    m_lowerHemisphereBlack = C::ReadBool( node, "lowerHemisphereBlack", d.m_lowerHemisphereBlack );
    m_skyLightCubemap = C::ReadInt32( node, "skyLightCubemap", d.m_skyLightCubemap );
    m_skyLightCubemapAngle = C::ReadFloat( node, "skyLightCubemapAngle", d.m_skyLightCubemapAngle );
    m_skyLightIntensity = C::ReadFloat( node, "skyLightIntensity", d.m_skyLightIntensity );
    m_skyLightRecaptureAngle = C::ReadFloat( node, "skyLightRecaptureAngle", d.m_skyLightRecaptureAngle );
    m_skyLightRecaptureInterval = C::ReadFloat( node, "skyLightRecaptureInterval", d.m_skyLightRecaptureInterval );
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
