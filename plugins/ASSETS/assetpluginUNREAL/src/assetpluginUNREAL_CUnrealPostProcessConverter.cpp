/*
 *  assetpluginUNREAL: Converts the PostProcessSettings of a volume, component or camera to the look settings of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H
#include "assetpluginUNREAL_CUnrealPostProcessConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSTPROCESSCONVERTER_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads the overridden settings of a PostProcessSettings struct and remembers which ones were taken */
class CSettingsReader
{
    public:

    explicit CSettingsReader( const CORE::CDataNode& settings )
        : m_settings( &settings )
        , m_values( settings )
        , m_consumed()
        , m_taken( 0 )
    {GUCEF_TRACE;
    }

    /** Whether the setting is overridden; an overridden setting counts as taken */
    bool Take( const char* name )
    {GUCEF_TRACE;

        if ( !m_values.GetBool( CORE::CString( "bOverride_" ) + name, false ) )
            return false;
        if ( m_consumed.insert( CORE::CString( name ) ).second )
            ++m_taken;
        return true;
    }

    bool IsOverridden( const char* name ) const
    {GUCEF_TRACE;

        return m_values.GetBool( CORE::CString( "bOverride_" ) + name, false );
    }

    Float64 GetDouble( const char* name, Float64 defaultValue ) const
    {GUCEF_TRACE;

        return m_values.GetDouble( name, defaultValue );
    }

    bool GetBool( const char* name, bool defaultValue ) const
    {GUCEF_TRACE;

        return m_values.GetBool( name, defaultValue );
    }

    CORE::CString GetString( const char* name, const char* defaultValue ) const
    {GUCEF_TRACE;

        return m_values.GetString( name, CORE::CString( defaultValue ) );
    }

    /** A vector4 or a colour struct: the components x, y, z, w as stored, else the defaults */
    void GetVector4( const char* name, Float32 out[ 4 ] ) const
    {GUCEF_TRACE;

        if ( !m_values.Has( name ) )
            return;
        static const char* const components[ 4 ] = { "x", "y", "z", "w" };
        for ( UInt32 c=0; c<4; ++c )
            out[ c ] = (Float32) m_values.GetComponent( name, components[ c ], out[ c ] );
    }

    /** A FLinearColor: the members r, g, b as stored, else the defaults */
    void GetColour( const char* name, Float32 out[ 3 ] ) const
    {GUCEF_TRACE;

        if ( !m_values.Has( name ) )
            return;
        static const char* const components[ 3 ] = { "r", "g", "b" };
        for ( UInt32 c=0; c<3; ++c )
            out[ c ] = (Float32) m_values.GetComponent( name, components[ c ], out[ c ] );
    }

    /** The names of the overridden settings that nobody took */
    void ListUntaken( CORE::CDataNode& node ) const
    {GUCEF_TRACE;

        for ( const CORE::CDataNode* flag = m_settings->GetFirstChild(); GUCEF_NULL != flag; flag = flag->GetNext() )
        {
            const CORE::CString& flagName = flag->GetName();
            if ( flagName.HasSubstr( "bOverride_" ) != 0 || flagName.ByteSize() <= 10 || !flag->GetValue().AsBool( false ) )
                continue;
            const CORE::CString name( flagName.C_String() + 10 );
            if ( m_consumed.find( name ) == m_consumed.end() )
                node.SetAttribute( name, (UInt32) 1 );
        }
    }

    UInt32 GetTakenCount( void ) const
    {GUCEF_TRACE;

        return m_taken;
    }

    private:

    const CORE::CDataNode* m_settings;
    CUnrealObjectProperties m_values;
    CORE::CString::StringSet m_consumed;
    UInt32 m_taken;
};

}

/*-------------------------------------------------------------------------*/

static void
ConvertExposure( CSettingsReader& reader, bool ue5, CAssetLookSettings& look )
{GUCEF_TRACE;

    const bool method = reader.Take( "AutoExposureMethod" );
    const bool bias = reader.Take( "AutoExposureBias" );
    const bool minOverridden = reader.Take( "AutoExposureMinBrightness" );
    const bool maxOverridden = reader.Take( "AutoExposureMaxBrightness" );
    const bool speedUp = reader.Take( "AutoExposureSpeedUp" );
    const bool speedDown = reader.Take( "AutoExposureSpeedDown" );
    const bool low = reader.Take( "AutoExposureLowPercent" );
    const bool high = reader.Take( "AutoExposureHighPercent" );
    const bool applyCamera = reader.Take( "AutoExposureApplyPhysicalCameraExposure" );
    const bool iso = reader.Take( "CameraISO" );
    const bool shutter = reader.Take( "CameraShutterSpeed" );
    if ( !method && !bias && !minOverridden && !maxOverridden && !speedUp && !speedDown && !low && !high && !applyCamera && !iso && !shutter )
        return;
    look.overrides |= CAssetLookSettings::OVERRIDE_EXPOSURE;

    const CORE::CString methodName = method ? reader.GetString( "AutoExposureMethod", "AEM_Histogram" ) : CORE::CString( "AEM_Histogram" );
    const bool manual = methodName.HasSubstr( "Manual" ) >= 0;
    const bool basic = methodName.HasSubstr( "Basic" ) >= 0;
    look.exposureCompensation = bias ? (Float32) reader.GetDouble( "AutoExposureBias", 1.0 ) : 0.0f;

    if ( manual )
    {
        // the exposure of the physical camera, or none
        const bool physical = applyCamera ? reader.GetBool( "AutoExposureApplyPhysicalCameraExposure", true ) : true;
        look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
        look.exposureEv100 = 0.0f;
        if ( physical )
        {
            const bool fstop = reader.Take( "DepthOfFieldFstop" );
            look.exposureEv100 = CUnrealPostProcessConverter::CameraEv100( fstop ? reader.GetDouble( "DepthOfFieldFstop", 4.0 ) : 4.0,
                                                                          shutter ? reader.GetDouble( "CameraShutterSpeed", 60.0 ) : 60.0,
                                                                          iso ? reader.GetDouble( "CameraISO", 100.0 ) : 100.0 );
        }
        return;
    }

    // the limits are EV100 in UE5 packages and luminance in UE4 packages
    const Float64 minValue = minOverridden ? reader.GetDouble( "AutoExposureMinBrightness", ue5 ? -10.0 : 0.03 ) : ( ue5 ? -10.0 : 0.03 );
    const Float64 maxValue = maxOverridden ? reader.GetDouble( "AutoExposureMaxBrightness", ue5 ? 20.0 : 2.0 ) : ( ue5 ? 20.0 : 2.0 );
    const Float32 minEv = ue5 ? (Float32) minValue : CUnrealPostProcessConverter::LuminanceToEv100( minValue );
    const Float32 maxEv = ue5 ? (Float32) maxValue : CUnrealPostProcessConverter::LuminanceToEv100( maxValue );
    look.exposureMinEv100 = minEv;
    look.exposureMaxEv100 = maxEv;
    if ( fabs( (Float64) minEv - (Float64) maxEv ) < 1.0e-6 )
    {
        look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
        look.exposureEv100 = minEv;
        return;
    }
    look.exposureMode = basic ? CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE : CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
    look.centreWeighted = basic;
    if ( speedUp )
        look.adaptationSpeedUp = (Float32) reader.GetDouble( "AutoExposureSpeedUp", 3.0 );
    if ( speedDown )
        look.adaptationSpeedDown = (Float32) reader.GetDouble( "AutoExposureSpeedDown", 1.0 );
    if ( low )
        look.histogramLowPercent = (Float32) reader.GetDouble( "AutoExposureLowPercent", 10.0 );
    if ( high )
        look.histogramHighPercent = (Float32) reader.GetDouble( "AutoExposureHighPercent", 90.0 );
}

/*-------------------------------------------------------------------------*/

static void
ConvertTonemapper( CSettingsReader& reader, CAssetLookSettings& look )
{GUCEF_TRACE;

    bool any = false;
    if ( reader.Take( "FilmSlope" ) ) { look.filmSlope = (Float32) reader.GetDouble( "FilmSlope", 0.88 ); any = true; }
    if ( reader.Take( "FilmToe" ) ) { look.filmToe = (Float32) reader.GetDouble( "FilmToe", 0.55 ); any = true; }
    if ( reader.Take( "FilmShoulder" ) ) { look.filmShoulder = (Float32) reader.GetDouble( "FilmShoulder", 0.26 ); any = true; }
    if ( reader.Take( "FilmBlackClip" ) ) { look.filmBlackClip = (Float32) reader.GetDouble( "FilmBlackClip", 0.0 ); any = true; }
    if ( reader.Take( "FilmWhiteClip" ) ) { look.filmWhiteClip = (Float32) reader.GetDouble( "FilmWhiteClip", 0.04 ); any = true; }
    if ( any )
    {
        look.overrides |= CAssetLookSettings::OVERRIDE_TONEMAP;
        look.tonemapper = CAssetLookSettings::TONEMAPPER_UNREAL_FILMIC;
    }
}

/*-------------------------------------------------------------------------*/

static void
ConvertGrading( CSettingsReader& reader, CAssetLookSettings& look )
{GUCEF_TRACE;

    bool any = false;
    if ( reader.Take( "WhiteTemp" ) ) { look.whiteTemperature = (Float32) reader.GetDouble( "WhiteTemp", 6500.0 ); any = true; }
    if ( reader.Take( "WhiteTint" ) ) { look.whiteTint = (Float32) reader.GetDouble( "WhiteTint", 0.0 ); any = true; }
    if ( reader.Take( "TemperatureType" ) )
        any = true;

    // the global vectors, then the three ranges; the value order is that of CAssetLookSettings::ERangeValue
    static const char* const values[ CAssetLookSettings::RANGEVALUE_COUNT ] = { "ColorSaturation", "ColorContrast", "ColorGamma", "ColorGain", "ColorOffset" };
    Float32* const global[ CAssetLookSettings::RANGEVALUE_COUNT ] = { look.saturation, look.contrast, look.gamma, look.gain, look.offset };
    for ( UInt32 v=0; v<CAssetLookSettings::RANGEVALUE_COUNT; ++v )
    {
        if ( reader.Take( values[ v ] ) )
        {
            reader.GetVector4( values[ v ], global[ v ] );
            any = true;
        }
        static const char* const ranges[ 3 ] = { "Shadows", "Midtones", "Highlights" };
        Float32* const targets[ 3 ] = { look.shadows[ v ], look.midtones[ v ], look.highlights[ v ] };
        for ( UInt32 r=0; r<3; ++r )
        {
            const CORE::CString name = CORE::CString( values[ v ] ) + ranges[ r ];
            if ( reader.Take( name.C_String() ) )
            {
                reader.GetVector4( name.C_String(), targets[ r ] );
                any = true;
            }
        }
    }
    if ( reader.Take( "ColorCorrectionShadowsMax" ) ) { look.shadowsMax = (Float32) reader.GetDouble( "ColorCorrectionShadowsMax", 0.09 ); any = true; }
    if ( reader.Take( "ColorCorrectionHighlightsMin" ) ) { look.highlightsMin = (Float32) reader.GetDouble( "ColorCorrectionHighlightsMin", 0.5 ); any = true; }
    if ( reader.Take( "SceneColorTint" ) )
    {
        // an FLinearColor: members r, g, b, a
        Float32 tint[ 3 ] = { 1.0f, 1.0f, 1.0f };
        reader.GetColour( "SceneColorTint", tint );
        look.colourFilter[ 0 ] = tint[ 0 ];
        look.colourFilter[ 1 ] = tint[ 1 ];
        look.colourFilter[ 2 ] = tint[ 2 ];
        any = true;
    }
    // the intensity of a grading LUT that is not converted has nothing to scale
    reader.Take( "ColorGradingIntensity" );
    if ( any )
        look.overrides |= CAssetLookSettings::OVERRIDE_GRADING;
}

/*-------------------------------------------------------------------------*/

static void
ConvertBloomAndVignette( CSettingsReader& reader, bool ue5, CAssetLookSettings& look )
{GUCEF_TRACE;

    bool bloom = false;
    if ( reader.Take( "BloomIntensity" ) ) { look.bloomIntensity = (Float32) reader.GetDouble( "BloomIntensity", 0.675 ); bloom = true; }
    if ( reader.Take( "BloomThreshold" ) ) { look.bloomThreshold = (Float32) reader.GetDouble( "BloomThreshold", ue5 ? -1.0 : 1.0 ); bloom = true; }
    if ( reader.Take( "BloomMethod" ) )
    {
        look.bloomKernel = reader.GetString( "BloomMethod", "BM_SOG" ).HasSubstr( "FFT" ) >= 0 ? 1 : 0;
        bloom = true;
    }
    if ( bloom )
        look.overrides |= CAssetLookSettings::OVERRIDE_BLOOM;
    if ( reader.Take( "VignetteIntensity" ) )
    {
        look.vignetteIntensity = (Float32) reader.GetDouble( "VignetteIntensity", 0.4 );
        look.overrides |= CAssetLookSettings::OVERRIDE_VIGNETTE;
    }
}

/** The scale of the baked indirect lighting: the colour and the intensity that multiply the lightmaps and the probes */
static void
ConvertIndirect( CSettingsReader& reader, CAssetLookSettings& look )
{GUCEF_TRACE;

    bool any = false;
    if ( reader.Take( "IndirectLightingColor" ) )
    {
        look.indirectDiffuseColour[ 0 ] = look.indirectDiffuseColour[ 1 ] = look.indirectDiffuseColour[ 2 ] = 1.0f;
        reader.GetColour( "IndirectLightingColor", look.indirectDiffuseColour );
        any = true;
    }
    if ( reader.Take( "IndirectLightingIntensity" ) ) { look.indirectDiffuseIntensity = (Float32) reader.GetDouble( "IndirectLightingIntensity", 1.0 ); any = true; }
    if ( any )
        look.overrides |= CAssetLookSettings::OVERRIDE_INDIRECT;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CUnrealPostProcessConverter::LuminanceToEv100( Float64 luminance )
{GUCEF_TRACE;

    const Float64 ln2 = MATH::CTMathConstants< Float64 >::Ln2();
    return (Float32) ( log( ( luminance > 1.0e-9 ? luminance : 1.0e-9 ) * 100.0 / 12.5 ) / ln2 );
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealPostProcessConverter::CameraEv100( Float64 fstop, Float64 shutterSpeed, Float64 iso )
{GUCEF_TRACE;

    const Float64 ln2 = MATH::CTMathConstants< Float64 >::Ln2();
    const Float64 safeFstop = fstop > 1.0e-6 ? fstop : 1.0e-6;
    const Float64 safeShutter = shutterSpeed > 1.0e-9 ? shutterSpeed : 1.0e-9;
    const Float64 safeIso = iso > 1.0e-6 ? iso : 100.0;
    return (Float32) ( ( log( safeFstop * safeFstop * safeShutter ) - log( safeIso / 100.0 ) ) / ln2 );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealPostProcessConverter::Convert( const CORE::CDataNode* settings, bool ue5, ASSETCONVERTER::CAssetLookSettings& look )
{GUCEF_TRACE;

    look = CAssetLookSettings();
    if ( GUCEF_NULL == settings )
        return 0;
    CSettingsReader reader( *settings );
    ConvertExposure( reader, ue5, look );
    ConvertTonemapper( reader, look );
    ConvertGrading( reader, look );
    ConvertBloomAndVignette( reader, ue5, look );
    ConvertIndirect( reader, look );
    reader.ListUntaken( look.notConverted );
    return reader.GetTakenCount();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
