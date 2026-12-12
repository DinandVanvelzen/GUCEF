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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H
#include "assetpluginUNREAL_CUnrealEnvironmentConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H ? */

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

static Float64
SrgbToLinear( Float64 c )
{GUCEF_TRACE;

    return c <= 0.04045 ? c / 12.92 : pow( ( c + 0.055 ) / 1.055, 2.4 );
}

/*-------------------------------------------------------------------------*/

/** The linear colour of an FColor (sRGB bytes) property, white when absent */
static void
ReadFColor( const CUnrealObjectProperties& props, const char* path, Float64 out[ 3 ] )
{GUCEF_TRACE;

    out[ 0 ] = out[ 1 ] = out[ 2 ] = 1.0;
    if ( !props.Has( path ) )
        return;
    out[ 0 ] = SrgbToLinear( props.GetComponent( path, "r", 255.0 ) / 255.0 );
    out[ 1 ] = SrgbToLinear( props.GetComponent( path, "g", 255.0 ) / 255.0 );
    out[ 2 ] = SrgbToLinear( props.GetComponent( path, "b", 255.0 ) / 255.0 );
}

/*-------------------------------------------------------------------------*/

/** The sun of an atmosphere: the directional light with the sun flag of the lowest index, else the brightest directional light; the light node or -1 */
static Int32
FindSunNode( const CAssetScene& scene )
{GUCEF_TRACE;

    Int32 sun = -1;
    Int32 sunIndex = 0;
    Int32 brightest = -1;
    Float32 brightestIntensity = 0.0f;
    for ( size_t i=0; i<scene.nodes.size(); ++i )
    {
        const Int32 lightIndex = scene.nodes[ i ].light;
        if ( lightIndex < 0 || (size_t) lightIndex >= scene.lights.size() || LIGHTTYPE_DIRECTIONAL != scene.lights[ lightIndex ].type )
            continue;
        const CORE::CDataNode& extras = scene.nodes[ i ].extras;
        if ( extras.GetAttributeValue( "atmosphereSunLight" ).AsBool( false ) )
        {
            const Int32 index = extras.GetAttributeValue( "atmosphereSunLightIndex" ).AsInt32( 0, true );
            if ( sun < 0 || index < sunIndex )
            {
                sun = (Int32) i;
                sunIndex = index;
            }
        }
        if ( brightest < 0 || scene.lights[ lightIndex ].intensity > brightestIntensity )
        {
            brightest = (Int32) i;
            brightestIntensity = scene.lights[ lightIndex ].intensity;
        }
    }
    return sun >= 0 ? sun : brightest;
}

/*-------------------------------------------------------------------------*/

static void
SetColourAttributes( CORE::CDataNode& node, const char* name, const CUnrealObjectProperties& props, const char* path, const Float64 defaults[ 3 ] )
{GUCEF_TRACE;

    const CORE::CString base( name );
    node.SetAttribute( base + "R", (Float32) props.GetComponent( path, "r", defaults[ 0 ] ) );
    node.SetAttribute( base + "G", (Float32) props.GetComponent( path, "g", defaults[ 1 ] ) );
    node.SetAttribute( base + "B", (Float32) props.GetComponent( path, "b", defaults[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

/** Takes a setting of a PostProcessSettings struct over: scalars as attributes of 'target', structs as child nodes */
static void
CopySetting( const CORE::CDataNode& value, CORE::CDataNode& target )
{GUCEF_TRACE;

    if ( value.GetValue().IsInitialized() )
        target.SetAttribute( value.GetName(), value.GetValue() );
    else
    {
        CORE::CDataNode* copy = target.AddChild( value );
        if ( GUCEF_NULL != copy )
            copy->SetName( value.GetName() );
    }
}

/*-------------------------------------------------------------------------*/

static bool
AddPostProcess( const CUnrealObjectProperties& component, Int32 node, CAssetScene& scene, CORE::CString& note )
{GUCEF_TRACE;

    const CORE::CDataNode* settings = component.Find( "Settings" );
    const Float64 priority = component.GetDouble( "Priority", 0.0 );
    const bool unbound = component.GetBool( "bUnbound", false );

    CORE::CDataNode data( "postProcess", GUCEF_DATATYPE_OBJECT );
    data.SetAttribute( "Priority", (Float32) priority );
    data.SetAttribute( "BlendWeight", (Float32) component.GetDouble( "BlendWeight", 1.0 ) );
    data.SetAttribute( "bUnbound", unbound );
    UInt32 overrides = 0;
    if ( GUCEF_NULL != settings )
    {
        for ( const CORE::CDataNode* flag = settings->GetFirstChild(); GUCEF_NULL != flag; flag = flag->GetNext() )
        {
            const CORE::CString& flagName = flag->GetName();
            if ( flagName.HasSubstr( "bOverride_" ) != 0 || flagName.ByteSize() <= 11 || !flag->GetValue().AsBool( false ) )
                continue;
            const CORE::CDataNode* value = settings->FindChild( CORE::CString( flagName.C_String() + 10 ) );
            if ( GUCEF_NULL != value )
            {
                CopySetting( *value, data );
                ++overrides;
            }
        }
    }

    if ( !unbound )
    {
        // a volume with bounds applies where it is: it stays with the node it belongs to
        if ( node >= 0 && (size_t) node < scene.nodes.size() )
        {
            CORE::CDataNode* extras = scene.nodes[ node ].extras.FindOrAddChild( "postProcess" );
            if ( GUCEF_NULL != extras )
            {
                extras->Clear();
                *extras = data;
                extras->SetName( "postProcess" );
            }
        }
        note = "post process volume with bounds kept as data of its node";
        return true;
    }

    CORE::CDataNode* existing = scene.environment.source.FindChild( "postProcess" );
    if ( GUCEF_NULL != existing )
    {
        if ( priority <= existing->GetAttributeValue( "Priority" ).AsFloat64( 0.0 ) )
        {
            note = "unbound post process volume of a lower or equal priority than the first one: left out";
            return false;
        }
        scene.environment.source.DelChild( "postProcess" );
        note = "unbound post process volume replaces one of a lower priority; ";
    }
    CORE::CDataNode* stored = scene.environment.source.AddChild( data );
    if ( GUCEF_NULL != stored )
        stored->SetName( "postProcess" );
    note += "post process settings kept as data (" + CORE::UInt32ToString( overrides ) + " overridden values)";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEnvironmentConverter::Add( const CUnrealObjectProperties& component, const CORE::CString& className, const Float64 worldTranslation[ 3 ], Int32 node, ASSETCONVERTER::CAssetScene& scene, CORE::CString& note )
{GUCEF_TRACE;

    note.Clear();
    CAssetEnvironment& env = scene.environment;

    if ( "SkyLightComponent" == className || "SkyLight" == className )
    {
        if ( env.hasAmbient )
        {
            note = "second sky light left out: the first one is kept";
            return false;
        }
        const Float64 intensity = component.GetDouble( "Intensity", 1.0 );
        Float64 colour[ 3 ];
        ReadFColor( component, "LightColor", colour );
        env.hasAmbient = true;
        for ( UInt32 c=0; c<3; ++c )
            env.ambientColour[ c ] = (Float32) ( colour[ c ] * intensity );
        env.skyIntensity = (Float32) intensity;
        CORE::CDataNode* data = env.source.FindOrAddChild( "skyLight" );
        if ( GUCEF_NULL != data )
        {
            data->SetAttribute( "intensity", (Float32) intensity );
            data->SetAttribute( "sourceType", CORE::CVariant( component.GetString( "SourceType", "SLS_CapturedScene" ) ) );
            if ( component.GetBool( "bLowerHemisphereIsBlack", true ) )
                data->SetAttribute( "lowerHemisphereIsBlack", true );
            else
            {
                Float64 lower[ 3 ];
                ReadFColor( component, "LowerHemisphereColor", lower );
                data->SetAttribute( "lowerHemisphereR", (Float32) lower[ 0 ] );
                data->SetAttribute( "lowerHemisphereG", (Float32) lower[ 1 ] );
                data->SetAttribute( "lowerHemisphereB", (Float32) lower[ 2 ] );
            }
        }
        if ( component.GetString( "SourceType" ).HasSubstr( "SpecifiedCubemap" ) >= 0 )
        {
            const CORE::CString cubemap = component.GetString( "Cubemap" );
            if ( env.skyKind.IsNULLOrEmpty() )
                env.skyKind = "cubemap";
            if ( GUCEF_NULL != data )
                data->SetAttribute( "cubemap", CORE::CVariant( cubemap ) );
            note = "sky light cubemap '" + cubemap + "' is kept as a path: the sky texture is wired by the level conversion";
        }
        else
            note = "sky light captured from the scene: only its colour and intensity are taken as ambient";
        return true;
    }

    if ( "ExponentialHeightFogComponent" == className || "ExponentialHeightFog" == className )
    {
        if ( env.source.FindChild( "fog" ) != GUCEF_NULL )
        {
            note = "second exponential height fog left out: the first one is kept";
            return false;
        }
        const Float64 density = component.GetDouble( "FogDensity", 0.02 );
        const Float64 falloff = component.GetDouble( "FogHeightFalloff", 0.2 );
        const Float64 ln2 = 0.69314718055994530942;
        env.fogMode = CAssetEnvironment::FOGMODE_EXP;
        // density per cm = FogDensity / 1000, the transmittance along a ray is 2^(-density x distance): the exponent base of the scene is e
        env.fogDensity = (Float32) ( density / 1000.0 * 100.0 * ln2 );
        env.fogStart = (Float32) ( component.GetDouble( "StartDistance", 0.0 ) / 100.0 );
        env.fogEnd = (Float32) ( component.GetDouble( "FogCutoffDistance", 0.0 ) / 100.0 );
        env.fogHeight = (Float32) ( ( GUCEF_NULL != worldTranslation ? worldTranslation[ 2 ] : 0.0 ) / 100.0 );
        env.fogHeightFalloff = (Float32) ( falloff / 1000.0 * 100.0 );
        env.fogMaxOpacity = (Float32) component.GetDouble( "FogMaxOpacity", 1.0 );
        const Float64 defaultColour[ 3 ] = { 0.447, 0.638, 1.0 };
        const char* colourPath = component.Has( "FogInscatteringLuminance" ) ? "FogInscatteringLuminance" : "FogInscatteringColor";
        env.fogColour[ 0 ] = (Float32) component.GetComponent( colourPath, "r", defaultColour[ 0 ] );
        env.fogColour[ 1 ] = (Float32) component.GetComponent( colourPath, "g", defaultColour[ 1 ] );
        env.fogColour[ 2 ] = (Float32) component.GetComponent( colourPath, "b", defaultColour[ 2 ] );
        CORE::CDataNode* data = env.source.FindOrAddChild( "fog" );
        if ( GUCEF_NULL != data )
        {
            data->SetAttribute( "unrealClass", CORE::CVariant( className ) );
            data->SetAttribute( "FogDensity", (Float32) density );
            data->SetAttribute( "FogHeightFalloff", (Float32) falloff );
            data->SetAttribute( "FogMaxOpacity", env.fogMaxOpacity );
            data->SetAttribute( "StartDistance", (Float32) component.GetDouble( "StartDistance", 0.0 ) );
            data->SetAttribute( "FogCutoffDistance", (Float32) component.GetDouble( "FogCutoffDistance", 0.0 ) );
            data->SetAttribute( "bEnableVolumetricFog", component.GetBool( "bEnableVolumetricFog", false ) );
            if ( component.Has( "SecondFogData" ) )
                data->SetAttribute( "hasSecondFogData", true );
            SetColourAttributes( *data, "inscattering", component, colourPath, defaultColour );
        }
        note = "height falloff, max opacity and volumetric fog are data only (the fog of the target is not height based)";
        return true;
    }

    if ( "AtmosphericFogComponent" == className || "AtmosphericFog" == className || "SkyAtmosphereComponent" == className || "SkyAtmosphere" == className )
    {
        const bool legacy = "AtmosphericFogComponent" == className || "AtmosphericFog" == className;
        if ( env.source.FindChild( "atmosphere" ) != GUCEF_NULL )
        {
            note = "second atmosphere left out: the first one is kept";
            return false;
        }
        env.skyKind = "atmosphere";
        CORE::CDataNode* data = env.source.FindOrAddChild( "atmosphere" );
        if ( GUCEF_NULL != data )
        {
            data->SetAttribute( "unrealClass", CORE::CVariant( className ) );
            if ( legacy )
            {
                data->SetAttribute( "SunMultiplier", (Float32) component.GetDouble( "SunMultiplier", 1.0 ) );
                data->SetAttribute( "FogMultiplier", (Float32) component.GetDouble( "FogMultiplier", 1.0 ) );
                data->SetAttribute( "DensityMultiplier", (Float32) component.GetDouble( "DensityMultiplier", 1.0 ) );
                data->SetAttribute( "DefaultBrightness", (Float32) component.GetDouble( "DefaultBrightness", 50.0 ) );
                const Float64 white[ 3 ] = { 1.0, 1.0, 1.0 };
                SetColourAttributes( *data, "defaultLightColor", component, "DefaultLightColor", white );
            }
            else
            {
                data->SetAttribute( "BottomRadius", (Float32) component.GetDouble( "BottomRadius", 6360.0 ) );
                data->SetAttribute( "AtmosphereHeight", (Float32) component.GetDouble( "AtmosphereHeight", 60.0 ) );
                if ( component.Has( "RayleighScattering" ) )
                {
                    const Float64 none[ 3 ] = { 0.0, 0.0, 0.0 };
                    SetColourAttributes( *data, "rayleighScattering", component, "RayleighScattering", none );
                }
                if ( component.Has( "MieScattering" ) )
                {
                    const Float64 none[ 3 ] = { 0.0, 0.0, 0.0 };
                    SetColourAttributes( *data, "mieScattering", component, "MieScattering", none );
                }
            }
        }
        env.sunNode = FindSunNode( scene );
        note = legacy ? "atmospheric fog kept as data" : "sky atmosphere kept as data";
        return true;
    }

    if ( "VolumetricCloudComponent" == className || "VolumetricCloud" == className )
    {
        if ( env.source.FindChild( "clouds" ) != GUCEF_NULL )
        {
            note = "second volumetric cloud left out: the first one is kept";
            return false;
        }
        CORE::CDataNode* data = env.source.FindOrAddChild( "clouds" );
        if ( GUCEF_NULL != data )
        {
            data->SetAttribute( "unrealClass", CORE::CVariant( className ) );
            data->SetAttribute( "LayerBottomAltitude", (Float32) component.GetDouble( "LayerBottomAltitude", 5.0 ) );
            data->SetAttribute( "LayerHeight", (Float32) component.GetDouble( "LayerHeight", 10.0 ) );
        }
        note = "volumetric clouds kept as data";
        return true;
    }

    if ( "PostProcessVolume" == className || "PostProcessComponent" == className )
        return AddPostProcess( component, node, scene, note );

    note = "Class " + className + " is not an environment class";
    return false;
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
