/*
 *  the converter of the post process components of a Unity volume profile into the look settings of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H
#include "assetpluginUNITY_CUnityIndirectLightingConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYINDIRECTLIGHTINGCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#include "assetpluginUNITY_CUnityVolumeParameters.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H ? */

#include "assetpluginUNITY_CUnityPostProcessConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnityVolumeParameters P;

/** The components that nothing applies: the name and what is lost with it */
const char* const NotConvertedComponents[] =
{
    "ChannelMixer", "ColorCurves", "LiftGammaGain", "SplitToning", "FilmGrain", "ChromaticAberration", "DepthOfField", "MotionBlur",
    "LensDistortion", "PaniniProjection", "ScreenSpaceAmbientOcclusion", "AmbientOcclusion", "ScreenSpaceReflection", "ScreenSpaceRefraction",
    "ContactShadows", "MicroShadowing", "ScreenSpaceLensFlare", "LensFlareScreenSpace", "DepthOfFieldModeParameter", "MotionBlurSettings", "AutoExposure",
    "ShadowsMidtonesHighlightsLegacy", "ScreenSpaceGlobalIllumination", "PathTracing", "RecursiveRendering", "SubSurfaceScattering", "TemporalAntialiasing",
    "Fog_Legacy", "ColorLookup", "LimitlessSky", GUCEF_NULL
};

const char* const LookComponents[] =
{
    "Exposure", "Tonemapping", "ColorAdjustments", "WhiteBalance", "ShadowsMidtonesHighlights", "Bloom", "Vignette",
    "IndirectLightingController", "ColorGrading", GUCEF_NULL
};

bool
IsListed( const char* const* list, const CORE::CString& name )
{
    for ( ; GUCEF_NULL != *list; ++list )
        if ( name == *list )
            return true;
    return false;
}

/** Switches the grading group to the white balance model of Unity; the temperature and tint of the model are 0 when no override sets them */
void
BeginUnityGrading( CAssetLookSettings& look )
{
    if ( CAssetLookSettings::WHITEBALANCE_UNITY != look.whiteBalanceModel )
    {
        look.whiteBalanceModel = CAssetLookSettings::WHITEBALANCE_UNITY;
        look.whiteTemperature = 0.0f;
        look.whiteTint = 0.0f;
    }
    look.overrides |= CAssetLookSettings::OVERRIDE_GRADING;
}

/** The vector of a shadows, midtones or highlights parameter as a gain: the colour with the weight of the fourth value added to its channels */
void
SetRangeGain( const CORE::CDataNode& component, const char* name, Float32* gain )
{
    Float32 vector[ 4 ] = { 1.0f, 1.0f, 1.0f, 0.0f };
    P::GetVector( component, name, "xyzw", vector );
    const Float32 weight = vector[ 3 ] * ( vector[ 3 ] < 0.0f ? 1.0f : 4.0f );
    for ( UInt32 c=0; c<3; ++c )
        gain[ c ] = vector[ c ] + weight > 0.0f ? vector[ c ] + weight : 0.0f;
    gain[ 3 ] = 1.0f;
}

void
ConvertExposure( const CORE::CDataNode& c, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    static const char* const names[] = { "mode", "fixedExposure", "limitMin", "limitMax", "compensation", "meteringMode", "adaptationMode",
                                         "adaptationSpeedDarkToLight", "adaptationSpeedLightToDark", "histogramPercentages", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    look.overrides |= CAssetLookSettings::OVERRIDE_EXPOSURE;

    // the modes of HDRP: 0 fixed, 1 automatic, 2 use physical camera, 3 curve mapping, 4 automatic histogram
    const Int32 mode = P::GetInt( c, "mode", 1 );
    look.exposureEv100 = P::GetFloat( c, "fixedExposure", 0.0f );
    look.exposureMinEv100 = P::GetFloat( c, "limitMin", -1.0f );
    look.exposureMaxEv100 = P::GetFloat( c, "limitMax", 14.0f );
    look.exposureCompensation = P::GetFloat( c, "compensation", 0.0f ) + look.exposureCompensation;
    switch ( mode )
    {
        case 0:
            look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
            break;
        case 4:
            look.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
            break;
        case 2:
            notes.push_back( "the exposure mode Use Physical Camera takes the exposure from the ISO, aperture and shutter of a camera: the automatic mode stands in" );
            look.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE;
            break;
        case 3:
            notes.push_back( "the exposure mode Curve Mapping is not converted: the automatic mode stands in" );
            look.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE;
            break;
        default:
            look.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE;
            break;
    }
    // metering: 0 average, 1 spot, 2 centre weighted, 3 procedural mask, 4 mask texture
    const Int32 metering = P::GetInt( c, "meteringMode", 2 );
    look.centreWeighted = 2 == metering;
    if ( metering > 2 )
        notes.push_back( "the metering mode with a mask is not converted" );
    else
    if ( 1 == metering )
        notes.push_back( "the spot metering mode is not converted: the average metering stands in" );

    // adaptation: 0 fast (immediate), 1 progressive with a speed for each direction
    if ( 1 == P::GetInt( c, "adaptationMode", 1 ) )
    {
        look.adaptationSpeedUp = P::GetFloat( c, "adaptationSpeedDarkToLight", 3.0f );
        look.adaptationSpeedDown = P::GetFloat( c, "adaptationSpeedLightToDark", 1.0f );
        notes.push_back( "the progressive adaptation speeds of the exposure are used as EV per second" );
    }
    else
    {
        look.adaptationSpeedUp = look.adaptationSpeedDown = 0.0f;
    }
    Float32 percentages[ 2 ] = { 40.0f, 90.0f };
    P::GetVector( c, "histogramPercentages", "xy", percentages );
    look.histogramLowPercent = percentages[ 0 ];
    look.histogramHighPercent = percentages[ 1 ];
}

void
ConvertTonemapping( const CORE::CDataNode& c, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    static const char* const names[] = { "mode", "toeStrength", "toeLength", "shoulderStrength", "shoulderLength", "shoulderAngle", "gamma", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    look.overrides |= CAssetLookSettings::OVERRIDE_TONEMAP;
    // 0 none, 1 neutral, 2 ACES, 3 custom (HDRP), 4 external (HDRP)
    switch ( P::GetInt( c, "mode", 0 ) )
    {
        case 1:
            look.tonemapper = CAssetLookSettings::TONEMAPPER_NEUTRAL;
            break;
        case 2:
            look.tonemapper = CAssetLookSettings::TONEMAPPER_ACES;
            break;
        case 3:
            // the slots of CAssetLookSettings: toe strength filmToe, toe length filmSlope, shoulder strength filmShoulder,
            // shoulder length filmBlackClip, shoulder angle filmWhiteClip, gamma customCurveGamma
            look.tonemapper = CAssetLookSettings::TONEMAPPER_CUSTOM;
            look.filmToe = P::GetFloat( c, "toeStrength", 0.0f );
            look.filmSlope = P::GetFloat( c, "toeLength", 0.5f );
            look.filmShoulder = P::GetFloat( c, "shoulderStrength", 0.0f );
            look.filmBlackClip = P::GetFloat( c, "shoulderLength", 0.5f );
            look.filmWhiteClip = P::GetFloat( c, "shoulderAngle", 0.0f );
            look.customCurveGamma = P::GetFloat( c, "gamma", 1.0f );
            break;
        case 4:
            look.tonemapper = CAssetLookSettings::TONEMAPPER_NONE;
            look.notConverted.SetAttribute( "TonemappingExternal", 1 );
            notes.push_back( "the external tonemapping mode uses a lookup table made elsewhere: no tonemapper is applied" );
            break;
        default:
            look.tonemapper = CAssetLookSettings::TONEMAPPER_NONE;
            break;
    }
}

void
ConvertColorAdjustments( const CORE::CDataNode& c, CAssetLookSettings& look )
{
    static const char* const names[] = { "postExposure", "contrast", "colorFilter", "hueShift", "saturation", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    BeginUnityGrading( look );
    // contrast and saturation are -100..100 around 0; the contrast of Unity is a scale in the log space about mid grey, a power about 0.18 in the linear space
    look.contrast[ 3 ] = 1.0f + P::GetFloat( c, "contrast", 0.0f ) / 100.0f;
    look.saturation[ 3 ] = 1.0f + P::GetFloat( c, "saturation", 0.0f ) / 100.0f;
    look.hueShift = P::GetFloat( c, "hueShift", 0.0f );
    look.colourFilter[ 0 ] = look.colourFilter[ 1 ] = look.colourFilter[ 2 ] = 1.0f;
    P::GetLinearColour( c, "colorFilter", look.colourFilter );
    // the post exposure scales the colours before the grading, like the compensation does
    const Float32 postExposure = P::GetFloat( c, "postExposure", 0.0f );
    if ( 0.0f != postExposure )
    {
        look.exposureCompensation += postExposure;
        look.overrides |= CAssetLookSettings::OVERRIDE_EXPOSURE;
    }
}

void
ConvertWhiteBalance( const CORE::CDataNode& c, CAssetLookSettings& look )
{
    static const char* const names[] = { "temperature", "tint", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    BeginUnityGrading( look );
    look.whiteTemperature = P::GetFloat( c, "temperature", 0.0f );
    look.whiteTint = P::GetFloat( c, "tint", 0.0f );
}

void
ConvertShadowsMidtonesHighlights( const CORE::CDataNode& c, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    static const char* const names[] = { "shadows", "midtones", "highlights", "shadowsStart", "shadowsEnd", "highlightsStart", "highlightsEnd", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    BeginUnityGrading( look );
    SetRangeGain( c, "shadows", look.shadows[ CAssetLookSettings::RANGEVALUE_GAIN ] );
    SetRangeGain( c, "midtones", look.midtones[ CAssetLookSettings::RANGEVALUE_GAIN ] );
    SetRangeGain( c, "highlights", look.highlights[ CAssetLookSettings::RANGEVALUE_GAIN ] );
    // the weights of the ranges are 1 - smoothstep( start, end, luma ) for the shadows and smoothstep( start, end, luma ) for the highlights, the midtones the rest
    look.shadowsMax = P::GetFloat( c, "shadowsEnd", 0.3f );
    look.highlightsMin = P::GetFloat( c, "highlightsStart", 0.55f );
    look.highlightsMax = P::GetFloat( c, "highlightsEnd", 1.0f );
    if ( P::GetFloat( c, "shadowsStart", 0.0f ) > 0.0f )
    {
        look.notConverted.SetAttribute( "shadowsStart", P::GetFloat( c, "shadowsStart", 0.0f ) );
        notes.push_back( "the start of the shadows range above 0 has no counterpart: the shadows range starts at 0" );
    }
}

void
ConvertBloom( const CORE::CDataNode& c, CUnityPostProcessConverter::EPipeline pipeline, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    static const char* const names[] = { "intensity", "threshold", "scatter", "tint", "softKnee", "diffusion", "color", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    look.overrides |= CAssetLookSettings::OVERRIDE_BLOOM;
    const bool hdrp = CUnityPostProcessConverter::PIPELINE_HDRP == pipeline;
    look.bloomIntensity = P::GetFloat( c, "intensity", hdrp ? 0.3f : 0.0f );
    // the threshold is a value in gamma space in all three packages
    const Float32 threshold = P::GetFloat( c, "threshold", hdrp ? 0.0f : ( CUnityPostProcessConverter::PIPELINE_URP == pipeline ? 0.9f : 1.0f ) );
    look.bloomThreshold = CUnityMaterialReader::SrgbToLinear( threshold );
    look.bloomScatter = P::GetFloat( c, "scatter", 0.7f );
    look.bloomTint[ 0 ] = look.bloomTint[ 1 ] = look.bloomTint[ 2 ] = 1.0f;
    if ( !P::GetLinearColour( c, "tint", look.bloomTint ) )
        P::GetLinearColour( c, "color", look.bloomTint );
    if ( P::IsOverridden( c, "dirtTexture" ) && !P::GetReference( c, "dirtTexture" ).IsNull() )
        notes.push_back( "the lens dirt texture of the bloom is not converted" );
}

void
ConvertVignette( const CORE::CDataNode& c, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    static const char* const names[] = { "intensity", "smoothness", "color", "roundness", "center", "rounded", "mask", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    look.overrides |= CAssetLookSettings::OVERRIDE_VIGNETTE;
    look.vignetteIntensity = P::GetFloat( c, "intensity", 0.0f );
    look.vignetteSmoothness = P::GetFloat( c, "smoothness", 0.2f );
    look.vignetteColour[ 0 ] = look.vignetteColour[ 1 ] = look.vignetteColour[ 2 ] = 0.0f;
    P::GetLinearColour( c, "color", look.vignetteColour );
    if ( P::IsOverridden( c, "roundness" ) || P::IsOverridden( c, "center" ) || P::IsOverridden( c, "rounded" ) )
    {
        look.notConverted.SetAttribute( "VignetteShape", 1 );
        notes.push_back( "the centre, roundness and rounding of the vignette are not converted: it is centred and follows the aspect of the image" );
    }
}

/** The grading of Post Processing v2: the settings class ColorGrading holds the tonemapper and the grading parameters in one component */
void
ConvertColorGrading( const CORE::CDataNode& c, CAssetLookSettings& look )
{
    static const char* const names[] = { "tonemapper", "temperature", "tint", "postExposure", "contrast", "saturation", "hueShift", "colorFilter", GUCEF_NULL };
    if ( !P::IsAnyOverridden( c, names ) )
        return;
    if ( P::IsOverridden( c, "tonemapper" ) )
    {
        look.overrides |= CAssetLookSettings::OVERRIDE_TONEMAP;
        // 0 none, 1 neutral, 2 ACES, 3 custom (a curve of its own that is not converted)
        const Int32 mode = P::GetInt( c, "tonemapper", 0 );
        look.tonemapper = 1 == mode ? CAssetLookSettings::TONEMAPPER_NEUTRAL : ( 2 == mode ? CAssetLookSettings::TONEMAPPER_ACES : CAssetLookSettings::TONEMAPPER_NONE );
        if ( 3 == mode )
            look.notConverted.SetAttribute( "ColorGradingCustomTonemapper", 1 );
    }
    ConvertWhiteBalance( c, look );
    ConvertColorAdjustments( c, look );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityPostProcessConverter::EPipeline
CUnityPostProcessConverter::GetPipeline( const CORE::CDataNode& component )
{GUCEF_TRACE;

    const CORE::CString identifier = CUnityYamlReader::GetString( component, "m_EditorClassIdentifier" );
    if ( identifier.HasSubstr( "HighDefinition" ) >= 0 )
        return PIPELINE_HDRP;
    if ( identifier.HasSubstr( "Universal" ) >= 0 )
        return PIPELINE_URP;
    if ( identifier.HasSubstr( "PostProcessing" ) >= 0 )
        return PIPELINE_POSTPROCESSING_V2;
    return PIPELINE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityPostProcessConverter::GetComponentName( const CORE::CDataNode& component )
{GUCEF_TRACE;

    CORE::CString identifier = CUnityYamlReader::GetString( component, "m_EditorClassIdentifier" );
    if ( !identifier.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector parts = identifier.ParseElements( '.', false );
        if ( !parts.empty() )
            return parts.back();
    }
    const CORE::CString::StringVector words = CUnityYamlReader::GetString( component, "m_Name" ).ParseElements( ' ', false );
    return words.empty() ? CORE::CString::Empty : words.front();
}

/*-------------------------------------------------------------------------*/

bool
CUnityPostProcessConverter::IsLookComponent( const CORE::CString& name )
{GUCEF_TRACE;

    return IsListed( LookComponents, name ) || IsListed( NotConvertedComponents, name );
}

/*-------------------------------------------------------------------------*/

bool
CUnityPostProcessConverter::Convert( const CORE::CString& name, const CORE::CDataNode& component, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( !IsLookComponent( name ) || !P::IsActive( component ) )
        return false;
    const EPipeline pipeline = GetPipeline( component );
    if ( IsListed( NotConvertedComponents, name ) )
    {
        // listed when it overrides something: a component with nothing overridden has no effect in Unity either
        bool overridden = false;
        for ( const CORE::CDataNode* child = component.GetFirstChild(); GUCEF_NULL != child && !overridden; child = child->GetNext() )
            overridden = !child->GetName().IsNULLOrEmpty() && P::IsOverridden( component, child->GetName() );
        if ( overridden )
            look.notConverted.SetAttribute( name, 1 );
        return true;
    }
    if ( "Exposure" == name )
        ConvertExposure( component, look, notes );
    else
    if ( "Tonemapping" == name )
        ConvertTonemapping( component, look, notes );
    else
    if ( "ColorAdjustments" == name )
        ConvertColorAdjustments( component, look );
    else
    if ( "WhiteBalance" == name )
        ConvertWhiteBalance( component, look );
    else
    if ( "ShadowsMidtonesHighlights" == name )
        ConvertShadowsMidtonesHighlights( component, look, notes );
    else
    if ( "Bloom" == name )
        ConvertBloom( component, pipeline, look, notes );
    else
    if ( "Vignette" == name )
        ConvertVignette( component, look, notes );
    else
    if ( "ColorGrading" == name )
        ConvertColorGrading( component, look );
    else
    if ( "IndirectLightingController" == name )
        CUnityIndirectLightingConverter::ConvertVolumeComponent( component, look );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityPostProcessConverter::MergeGroups( const CAssetLookSettings& higher, CAssetLookSettings& target )
{GUCEF_TRACE;

    const UInt32 groups = higher.overrides;
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_EXPOSURE ) )
    {
        target.exposureMode = higher.exposureMode;
        target.exposureEv100 = higher.exposureEv100;
        target.exposureMinEv100 = higher.exposureMinEv100;
        target.exposureMaxEv100 = higher.exposureMaxEv100;
        target.exposureCompensation = higher.exposureCompensation;
        target.adaptationSpeedUp = higher.adaptationSpeedUp;
        target.adaptationSpeedDown = higher.adaptationSpeedDown;
        target.histogramLowPercent = higher.histogramLowPercent;
        target.histogramHighPercent = higher.histogramHighPercent;
        target.centreWeighted = higher.centreWeighted;
    }
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_GRADING ) )
    {
        target.whiteBalanceModel = higher.whiteBalanceModel;
        target.whiteTemperature = higher.whiteTemperature;
        target.whiteTint = higher.whiteTint;
        for ( UInt32 i=0; i<4; ++i )
        {
            target.saturation[ i ] = higher.saturation[ i ];
            target.contrast[ i ] = higher.contrast[ i ];
            target.gamma[ i ] = higher.gamma[ i ];
            target.gain[ i ] = higher.gain[ i ];
            target.offset[ i ] = higher.offset[ i ];
            for ( UInt32 v=0; v<CAssetLookSettings::RANGEVALUE_COUNT; ++v )
            {
                target.shadows[ v ][ i ] = higher.shadows[ v ][ i ];
                target.midtones[ v ][ i ] = higher.midtones[ v ][ i ];
                target.highlights[ v ][ i ] = higher.highlights[ v ][ i ];
            }
        }
        target.shadowsMax = higher.shadowsMax;
        target.highlightsMin = higher.highlightsMin;
        target.highlightsMax = higher.highlightsMax;
        for ( UInt32 i=0; i<3; ++i )
            target.colourFilter[ i ] = higher.colourFilter[ i ];
        target.hueShift = higher.hueShift;
        target.gradingLut = higher.gradingLut;
        target.gradingLutIntensity = higher.gradingLutIntensity;
    }
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_TONEMAP ) )
    {
        target.tonemapper = higher.tonemapper;
        target.filmSlope = higher.filmSlope;
        target.filmToe = higher.filmToe;
        target.filmShoulder = higher.filmShoulder;
        target.filmBlackClip = higher.filmBlackClip;
        target.filmWhiteClip = higher.filmWhiteClip;
        target.customCurveGamma = higher.customCurveGamma;
        target.blueCorrection = higher.blueCorrection;
        target.expandGamut = higher.expandGamut;
    }
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_BLOOM ) )
    {
        target.bloomIntensity = higher.bloomIntensity;
        target.bloomThreshold = higher.bloomThreshold;
        target.bloomScatter = higher.bloomScatter;
        for ( UInt32 i=0; i<3; ++i )
            target.bloomTint[ i ] = higher.bloomTint[ i ];
        target.bloomKernel = higher.bloomKernel;
    }
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_VIGNETTE ) )
    {
        target.vignetteIntensity = higher.vignetteIntensity;
        target.vignetteSmoothness = higher.vignetteSmoothness;
        for ( UInt32 i=0; i<3; ++i )
            target.vignetteColour[ i ] = higher.vignetteColour[ i ];
    }
    if ( 0 != ( groups & CAssetLookSettings::OVERRIDE_INDIRECT ) )
    {
        for ( UInt32 i=0; i<3; ++i )
            target.indirectDiffuseColour[ i ] = higher.indirectDiffuseColour[ i ];
        target.indirectDiffuseIntensity = higher.indirectDiffuseIntensity;
        target.reflectionIntensity = higher.reflectionIntensity;
    }
    target.overrides |= groups;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = higher.notConverted.AttributeBegin(); a != higher.notConverted.AttributeEnd(); ++a )
        target.notConverted.SetAttribute( (*a).first, (*a).second );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
