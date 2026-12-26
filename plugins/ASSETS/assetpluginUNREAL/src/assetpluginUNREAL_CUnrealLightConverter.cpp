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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H
#include "assetpluginUNREAL_CUnrealLightConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#include <math.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Adds 1 to the count attribute of the child 'kind' of 'counts'.
 */
static void
CountKind( CORE::CDataNode& counts, const char* kind )
{GUCEF_TRACE;

    CORE::CDataNode* child = counts.FindOrAddChild( CORE::CString( kind ) );
    if ( GUCEF_NULL != child )
        child->SetAttribute( "count", child->GetAttributeValue( "count" ).AsUInt32( 0, true ) + 1 );
}

/*-------------------------------------------------------------------------*/

static Float64
SrgbToLinear( Float64 c )
{GUCEF_TRACE;

    return c <= 0.04045 ? c / 12.92 : pow( ( c + 0.055 ) / 1.055, 2.4 );
}

/*-------------------------------------------------------------------------*/

static bool
IsLightClass( const CORE::CString& className, TLightType& type )
{GUCEF_TRACE;

    if ( "PointLightComponent" == className )
        type = LIGHTTYPE_POINT;
    else if ( "SpotLightComponent" == className )
        type = LIGHTTYPE_SPOT;
    else if ( "RectLightComponent" == className )
        type = LIGHTTYPE_RECT;
    else if ( "DirectionalLightComponent" == className )
        type = LIGHTTYPE_DIRECTIONAL;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealLightConverter::AddLight( const CUnrealObjectProperties& component, const CORE::CString& className, bool isUe5, UInt32 componentNode, ASSETCONVERTER::CAssetScene& scene, CORE::CDataNode& counts )
{GUCEF_TRACE;

    TLightType type = LIGHTTYPE_POINT;
    if ( !IsLightClass( className, type ) || (size_t) componentNode >= scene.m_nodes.size() )
        return -1;

    if ( component.Has( "bAffectsWorld" ) && !component.GetBool( "bAffectsWorld", true ) )
    {
        CountKind( counts, "NotAffectingWorld" );
        return -1;
    }

    const Float64 pi = 3.14159265358979323846;
    const bool directional = LIGHTTYPE_DIRECTIONAL == type;
    const Float64 innerDegrees = component.GetDouble( "InnerConeAngle", 0.0 );
    const Float64 outerDegrees = component.GetDouble( "OuterConeAngle", 44.0 );
    const Float64 widthCm = component.GetDouble( "SourceWidth", 64.0 );
    const Float64 heightCm = component.GetDouble( "SourceHeight", 64.0 );

    CAssetLight light;
    light.name = scene.m_nodes[ componentNode ].name + ".light";
    light.type = type;

    bool intensityApproximated = false;
    if ( directional )
    {
        // lux as is; the default of the intensity differs between the engine versions (UE4: 3.1415927 lux, UE5: 10 lux)
        light.intensity = (Float32) component.GetDouble( "Intensity", isUe5 ? 10.0 : 3.1415927 );
    }
    else
    {
        light.intensity = (Float32) ToCandela( component.GetDouble( "Intensity", 5000.0 ), component.GetString( "IntensityUnits" ), className, innerDegrees, outerDegrees, widthCm, heightCm, intensityApproximated );
    }

    bool colourApproximated = false;
    Float32 colour[ 3 ];
    LightColour( component, colour, colourApproximated );
    light.colour[ 0 ] = colour[ 0 ];
    light.colour[ 1 ] = colour[ 1 ];
    light.colour[ 2 ] = colour[ 2 ];

    light.range = directional ? 0.0f : (Float32) component.GetDouble( "AttenuationRadius", 1000.0 );
    if ( LIGHTTYPE_SPOT == type )
    {
        light.innerConeAngle = (Float32) ( innerDegrees * pi / 180.0 );
        light.outerConeAngle = (Float32) ( outerDegrees * pi / 180.0 );
    }
    if ( LIGHTTYPE_RECT == type )
    {
        light.sourceWidth = (Float32) widthCm;
        light.sourceHeight = (Float32) heightCm;
    }
    if ( LIGHTTYPE_POINT == type || LIGHTTYPE_SPOT == type )
        light.sourceRadius = (Float32) component.GetDouble( "SourceRadius", 0.0 );

    scene.m_lights.push_back( light );
    const Int32 lightIndex = (Int32) scene.m_lights.size() - 1;

    // the light of the engine shines along +X of the component, the one of the scene along its forward axis (-Y): a quarter turn about Z maps -Y onto +X
    const UInt32 lightNode = scene.AddNode( light.name, (Int32) componentNode );
    const Float64 half = 0.70710678118654752440;
    const Float64 noTranslation[ 3 ] = { 0.0, 0.0, 0.0 };
    const Float64 noScale[ 3 ] = { 1.0, 1.0, 1.0 };
    const Float64 quarterTurn[ 4 ] = { 0.0, 0.0, half, half };
    CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ lightNode ], noTranslation, quarterTurn, noScale );
    scene.m_nodes[ lightNode ].light = lightIndex;

    // what the light carries that the scene cannot express goes to the extras of the light node
    CORE::CDataNode& extras = scene.m_nodes[ lightNode ].extras;
    extras.SetAttribute( "unrealClass", CORE::CVariant( className ) );
    if ( component.Has( "IntensityUnits" ) )
        extras.SetAttribute( "intensityUnits", CORE::CVariant( component.GetString( "IntensityUnits" ) ) );
    if ( !component.GetBool( "CastShadows", true ) )
        extras.SetAttribute( "castShadows", false );
    if ( component.Has( "IESTexture" ) )
    {
        extras.SetAttribute( "iesTexture", CORE::CVariant( component.GetString( "IESTexture" ) ) );
        extras.SetAttribute( "useIesBrightness", component.GetBool( "bUseIESBrightness", false ) );
        extras.SetAttribute( "iesBrightnessScale", (Float32) component.GetDouble( "IESBrightnessScale", 1.0 ) );
        CountKind( counts, "IesProfile" );
    }
    if ( component.Has( "LightFunctionMaterial" ) )
    {
        extras.SetAttribute( "lightFunctionMaterial", CORE::CVariant( component.GetString( "LightFunctionMaterial" ) ) );
        CountKind( counts, "LightFunction" );
    }
    if ( component.Has( "SoftSourceRadius" ) )
        extras.SetAttribute( "softSourceRadius", (Float32) component.GetDouble( "SoftSourceRadius", 0.0 ) );
    if ( component.GetDouble( "SourceLength", 0.0 ) > 0.0 )
    {
        extras.SetAttribute( "sourceLength", (Float32) component.GetDouble( "SourceLength", 0.0 ) );
        CountKind( counts, "SourceLength" );
    }
    const bool inverseSquared = component.GetBool( "bUseInverseSquaredFalloff", component.GetBool( "InverseSquaredFalloff", true ) );
    if ( !inverseSquared && !directional )
    {
        extras.SetAttribute( "lightFalloffExponent", (Float32) component.GetDouble( "LightFalloffExponent", 8.0 ) );
        CountKind( counts, "ExponentFalloff" );
    }
    if ( LIGHTTYPE_RECT == type )
    {
        extras.SetAttribute( "barnDoorAngle", (Float32) component.GetDouble( "BarnDoorAngle", 88.0 ) );
        extras.SetAttribute( "barnDoorLength", (Float32) component.GetDouble( "BarnDoorLength", 20.0 ) );
    }
    if ( directional )
    {
        extras.SetAttribute( "lightSourceAngle", (Float32) component.GetDouble( "LightSourceAngle", 0.5357 ) );
        const bool sun = component.GetBool( "bAtmosphereSunLight", component.GetBool( "bUsedAsAtmosphereSunLight", false ) );
        if ( sun )
        {
            extras.SetAttribute( "atmosphereSunLight", true );
            extras.SetAttribute( "atmosphereSunLightIndex", component.GetInt32( "AtmosphereSunLightIndex", 0 ) );
            // an atmosphere that was added before its sun takes this light
            if ( "atmosphere" == scene.m_environment.skyKind && scene.m_environment.sunNode < 0 )
                scene.m_environment.sunNode = (Int32) lightNode;
        }
    }

    if ( intensityApproximated )
        CountKind( counts, "ApproximatedIntensity" );
    if ( colourApproximated )
        CountKind( counts, "ApproximatedColour" );
    CountKind( counts, ToString( type ).C_String() );
    return (Int32) lightNode;
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealLightConverter::ToCandela( Float64 intensity, const CORE::CString& units, const CORE::CString& className, Float64 innerDegrees, Float64 outerDegrees, Float64 widthCm, Float64 heightCm, bool& approximated )
{GUCEF_TRACE;

    approximated = false;
    const Float64 pi = 3.14159265358979323846;
    const bool spot = "SpotLightComponent" == className;
    const bool rect = "RectLightComponent" == className;
    if ( "DirectionalLightComponent" == className )
        return intensity;       // lux

    if ( units.HasSubstr( "Candelas" ) >= 0 )
        return intensity;
    if ( units.HasSubstr( "Lumens" ) >= 0 )
    {
        if ( spot )
        {
            const Float64 inner = innerDegrees * pi / 180.0;
            Float64 outer = outerDegrees * pi / 180.0;
            if ( outer < inner + 0.001 )
                outer = inner + 0.001;
            const Float64 limit = 89.0 * pi / 180.0;
            if ( outer > limit )
                outer = limit;
            return intensity / ( 2.0 * pi * ( 1.0 - cos( outer ) ) );
        }
        if ( rect )
            return intensity / pi;
        return intensity / ( 4.0 * pi );
    }
    if ( units.HasSubstr( "EV" ) >= 0 )
    {
        approximated = true;
        return pow( 2.0, intensity - 3.0 );
    }
    if ( units.HasSubstr( "Nits" ) >= 0 )
    {
        approximated = true;
        if ( rect )
            return intensity * widthCm * heightCm / 10000.0;
        return intensity / 625.0;
    }
    return intensity / 625.0;       // unitless: 625 units are one candela
}

/*-------------------------------------------------------------------------*/

void
CUnrealLightConverter::LightColour( const CUnrealObjectProperties& component, Float32 out[ 3 ], bool& approximated )
{GUCEF_TRACE;

    approximated = false;
    Float64 colour[ 3 ] = { 1.0, 1.0, 1.0 };
    if ( component.Has( "LightColor" ) )
    {
        colour[ 0 ] = SrgbToLinear( component.GetComponent( "LightColor", "r", 255.0 ) / 255.0 );
        colour[ 1 ] = SrgbToLinear( component.GetComponent( "LightColor", "g", 255.0 ) / 255.0 );
        colour[ 2 ] = SrgbToLinear( component.GetComponent( "LightColor", "b", 255.0 ) / 255.0 );
    }
    if ( component.GetBool( "bUseTemperature", false ) )
    {
        Float64 temperature[ 3 ];
        TemperatureColour( component.GetDouble( "Temperature", 6500.0 ), temperature );
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] *= temperature[ c ] < 0.0 ? 0.0 : temperature[ c ];
        approximated = true;
    }
    for ( UInt32 c=0; c<3; ++c )
        out[ c ] = (Float32) colour[ c ];
}

/*-------------------------------------------------------------------------*/

void
CUnrealLightConverter::TemperatureColour( Float64 kelvin, Float64 out[ 3 ] )
{GUCEF_TRACE;

    // FLinearColor::MakeFromColorTemperature: the clamp, the Planckian locus approximation in CIE 1960 UCS and the XYZ to linear sRGB matrix
    const Float64 t = kelvin < 1000.0 ? 1000.0 : ( kelvin > 15000.0 ? 15000.0 : kelvin );
    const Float64 t2 = t * t;
    const Float64 u = ( 0.860117757 + 1.54118254e-4 * t + 1.28641212e-7 * t2 ) / ( 1.0 + 8.42420235e-4 * t + 7.08145163e-7 * t2 );
    const Float64 v = ( 0.317398726 + 4.22806245e-5 * t + 4.20481691e-8 * t2 ) / ( 1.0 - 2.89741816e-5 * t + 1.61456053e-7 * t2 );
    const Float64 divisor = 2.0 * u - 8.0 * v + 4.0;
    const Float64 x = 3.0 * u / divisor;
    const Float64 y = 2.0 * v / divisor;
    const Float64 z = 1.0 - x - y;
    const Float64 bigX = x / y;
    const Float64 bigZ = z / y;
    out[ 0 ] = 3.2404542 * bigX - 1.5371385 - 0.4985314 * bigZ;
    out[ 1 ] = -0.9692660 * bigX + 1.8760108 + 0.0415560 * bigZ;
    out[ 2 ] = 0.0556434 * bigX - 0.2040259 + 1.0572252 * bigZ;
}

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
